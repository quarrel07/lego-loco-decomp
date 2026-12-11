#!/usr/bin/env python3
"""Make native arm64 builds of your own Visual C++ 5.0 SP3's CL (with C1.DLL and C1XX.DLL), C2, LINK and CVTRES, for
tools/vcnative.sh (LINK starts CVTRES for the resources). LINK's build also holds MSVCRT.DLL's code (from VC/REDIST),
for the C++ names in its /VERBOSE report.

Usage: setup.py [new folder]        (default: build/native)
       setup.py --redo link[,msvcrt] [folder]   translate only those parts again in a build, then rebuild
       setup.py --runtime [folder]   after a change in src/ only (the stand-ins for Windows): compile those files again
                                     and link bin/ from the objects already there (seconds; Ghidra and the translated
                                     code are not touched, so it also works in a build made in another checkout)
Needs: an arm64 Mac with Apple's command line tools (clang++), Python 3.9 or later, CMake 3.20 or later, Ninja, and
Ghidra 12.1 (tested: 12.1.3) with the Java it needs. It finds cmake, ninja, clang++ and java in PATH, and Ghidra in GHIDRA_INSTALL_DIR
(the folder that has support/analyzeHeadless), or analyzeHeadless in PATH. No other Python packages.
Visual C++ 5.0 SP3 goes in reference/msvc50sp3 (the README says where it comes from): each part must have its SHA-1 in
config/toolfiles.sha1.

Ghidra (its memory limit is GHIDRA_HEADLESS_MAXMEM, 3G if it isn't set) reads each program's machine code. The scripts here
turn it into C++ (recomp.py), which is built with the stand-ins for Windows in src/. Each Ghidra pass can show code that
only a table or a pointer reaches. That goes into the next pass, until there is nothing new.
The result is Microsoft's code in another form: keep it on your own computer, and never commit or share it.

It only writes in the new folder, which must not exist yet. bin/ is made last, so a build that stopped halfway is
never used. To try again, give another folder, or move the old one away first. To use a build in another folder, set
NATIVE_DIR. When setup.py is stopped in any way, all of its programs stop too. Every step runs with kernel limits
(STEP_CPU seconds of CPU, STEP_FILE_MB per file). The compile runs half as many jobs as the Mac has cores
(NATIVE_JOBS: another number).
"""
import os
import shutil
import signal
import subprocess
import sys
import threading
import time

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(HERE)
ROOT = os.path.dirname(TOOLS)
BIN = os.path.join(ROOT, 'reference/msvc50sp3/VC/BIN')
PROGRAMS = ['cl', 'c1', 'c1xx', 'c2', 'link', 'msvcrt', 'cvtres']
# msvcrt: Visual C++ 5.0's C runtime DLL; LINK's /VERBOSE report writes C++ names the way its __unDName does
FILES = {'cl': 'BIN/CL.EXE', 'c1': 'BIN/C1.DLL', 'c1xx': 'BIN/C1XX.DLL', 'c2': 'BIN/C2.EXE', 'link': 'BIN/LINK.EXE',
         'msvcrt': 'REDIST/MSVCRT.DLL', 'cvtres': 'BIN/CVTRES.EXE'}
VC = os.path.join(ROOT, 'reference/msvc50sp3/VC')
ORDER = ['c1xx', 'link', 'c1', 'c2', 'msvcrt', 'cl', 'cvtres']   # longest translation first
STEP_CPU = 3600         # kernel limits on every step and what it starts: seconds of CPU, and the size of any one file
STEP_FILE_MB = 4096
MAX_PASSES = 6


def fail(text):
    sys.exit('setup.py: ' + text)


def supervise(command):
    """Run one command, and stop it and everything it started when setup.py is gone (its end of stdin closes)"""
    def watch():
        os.read(0, 1)
        os.killpg(os.getpgrp(), signal.SIGKILL)
    p = subprocess.Popen(command, stdin=subprocess.DEVNULL)
    threading.Thread(target=watch, daemon=True).start()
    code = p.wait()
    sys.stdout.flush()
    os._exit(code if 0 <= code < 256 else 1)


def supervised(command, out, errors=subprocess.STDOUT, env=None):
    """Run a command in a process group of its own, and give its exit status"""
    sys.path.insert(0, TOOLS)
    import procguard
    command = procguard.limited([sys.executable, '-I', '-B', os.path.abspath(__file__), '--supervise', *command],
                                STEP_CPU, STEP_FILE_MB)
    p = subprocess.Popen(command, stdin=subprocess.PIPE,
                         stdout=out, stderr=errors, start_new_session=True, env=dict(os.environ, **(env or {})))
    code = p.wait()
    p.stdin.close()
    return code


def run(what, command, log, env=None):
    """Run one step, and stop when it fails"""
    print(f'{time.strftime("%I:%M:%S %p")}  {what}', flush=True)
    start = time.time()
    with open(log, 'x') as out:
        code = supervised(command, out, env=env)
    print(f'{time.strftime("%I:%M:%S %p")}  {what}: {time.time() - start:.1f} s', flush=True)
    if code:
        fail(f'that step failed (status {code}). See {log}')


def lines(path):
    with open(path) as f:
        return f.read().splitlines()


def write(path, text):
    with open(path, 'x') as f:
        f.write(text)


def find_tools():
    missing = []
    for name in ('cmake', 'ninja', 'clang++', 'java'):
        if not shutil.which(name):
            missing.append(f'{name} is not in PATH')
    ghidra = os.environ.get('GHIDRA_INSTALL_DIR')
    headless = os.path.join(ghidra, 'support/analyzeHeadless') if ghidra else shutil.which('analyzeHeadless')
    if not headless or not os.access(headless, os.X_OK):
        missing.append('Ghidra was not found: set GHIDRA_INSTALL_DIR to the folder that has support/analyzeHeadless')
    if sys.platform != 'darwin' or os.uname().machine != 'arm64':
        missing.append('this only works on an arm64 Mac')
    if missing:
        fail('these are missing:\n  ' + '\n  '.join(missing))
    return headless


def check_programs():
    import hashlib
    with open(os.path.join(ROOT, 'config/toolfiles.sha1')) as f:
        needed = {line.split()[1]: line.split()[0] for line in f if line.strip() and not line.startswith('#')}
    bad = []
    for m in PROGRAMS:
        name = 'reference/msvc50sp3/VC/' + FILES[m]
        path = os.path.join(VC, FILES[m])
        if not os.path.exists(path):
            bad.append(f'{name}: not there')
            continue
        with open(path, 'rb') as f:
            got = hashlib.sha1(f.read()).hexdigest()
        if got != needed[name]:
            bad.append(f'{name}: SHA-1 {got}, it must be {needed[name]}')
    if bad:
        fail('these are not the right Visual C++ 5.0 SP3 files:\n  ' + '\n  '.join(bad))


def script(folder, name, *args):
    """Run one of the scripts here, and give its output lines (kept in the folder)"""
    path = os.path.join(folder, name[:-3] + '.txt')
    with open(path, 'x') as out, open(path[:-4] + '.log', 'x') as errors:
        if supervised([sys.executable, '-I', '-B', os.path.join(HERE, name), *args], out, errors):
            fail(f'{name} failed. See {errors.name}')
    return lines(path)


def translate(m, headless, dest):
    exe = os.path.join(VC, FILES[m])
    config = os.path.join(HERE, 'config', f'extra_funcs_{m}.txt')
    fixed = lines(config) if os.path.exists(config) else []     # starts that only pointers in the code or startup tables reach
    found, cases = set(), []                                    # what the passes showed: function starts and switch cases
    for k in ('settings', 'cache', 'temp'):                      # Ghidra's own folders, away from your normal ones
        os.makedirs(os.path.join(dest, 'ghidra', m, k), exist_ok=True)   # (one set per program: two run at a time)
    java = ' '.join(f'-Dapplication.{k}dir={dest}/ghidra/{m}/{k}' for k in ('settings', 'cache', 'temp'))
    env = {'GHIDRA_HEADLESS_MAXMEM': os.environ.get('GHIDRA_HEADLESS_MAXMEM', '3G'),
           'GHIDRA_HEADLESS_JAVA_OPTIONS': (os.environ.get('GHIDRA_HEADLESS_JAVA_OPTIONS', '') + ' ' + java).strip()}
    for n in range(1, MAX_PASSES + 1):
        d = os.path.join(dest, 'analysis', m, f'pass{n}')
        for sub in ('project', 'pcode'):
            os.makedirs(os.path.join(d, sub))
        extra, switches = os.path.join(d, 'extra_funcs.txt'), os.path.join(d, 'switch_targets.txt')
        write(extra, ''.join(x + '\n' for x in fixed + sorted(found)))
        write(switches, ''.join(x + '\n' for x in cases))
        log = os.path.join(d, 'ghidra.log')
        run(f'{m.upper()}: Ghidra, pass {n}', [
            headless, os.path.join(d, 'project'), m, '-import', exe, '-scriptPath', os.path.join(HERE, 'ghidra_scripts'),
            '-postScript', 'DataRefFuncs.java', '-postScript', 'ExtraFuncs.java', extra, '-postScript', 'FixNoReturn.java',
            '-postScript', 'FixFallIntoData.java', '-postScript', 'FixFlowGaps.java', switches,
            '-postScript', 'ExportPcode.java', os.path.join(d, 'pcode')], log, env)
        done = [x for x in lines(log) if 'PCODE DONE' in x]      # Ghidra's exit status is 0 when a script fails
        if len(done) != 1:
            fail(f'Ghidra did not finish its scripts. See {log}')
        print(f'             {m.upper()}: ' + done[0].split('PCODE DONE ')[1].split(' (')[0], flush=True)
        pcode = [x.split()[:2] for x in lines(os.path.join(d, 'pcode/pcode.txt')) if x[:2] in ('I ', 'F ')]
        starts, insns = os.path.join(d, 'func_starts.txt'), os.path.join(d, 'insn_addrs.txt')
        write(starts, ''.join(a + '\n' for kind, a in pcode if kind == 'F'))
        write(insns, ''.join(a + '\n' for kind, a in pcode if kind == 'I'))
        new_cases = script(d, 'switch_tables.py', exe, insns)
        new_found = found | set(script(d, 'vtable_funcs.py', exe, starts, insns)) | set(script(d, 'pushed_funcs.py', exe, starts, insns))
        new_found |= {x.split()[0] for x in script(d, 'reloc_funcs.py', exe, starts, insns)}  # DLLs: pointers in their relocation table
        if new_cases == cases and new_found == found:
            break
        cases, found = new_cases, new_found
    else:
        fail(f'{m.upper()} still shows new code after {MAX_PASSES} passes')
    left = script(d, 'imm_funcs.py', exe, starts, insns)
    print(f'             {m.upper()}: {n} passes, {len(found)} extra function starts and {len(cases)} switch cases found, '
          f'{len(left)} other code pointers', flush=True)
    from pe import PE
    slot = [va for _, name, va in PE(exe).imports if name == '_setjmp3']
    seh = [va for _, name, va in PE(exe).imports if name == '_except_handler3']
    gen = os.path.join(dest, 'gen/recomp', f'gen_{m}')
    run(f'{m.upper()}: make the C++', [sys.executable, '-I', '-B', os.path.join(HERE, 'recomp.py'), os.path.join(d, 'pcode'), exe, gen],
        os.path.join(dest, 'analysis', m, 'recomp.log'),
        {'RECOMP_MODULE': m, 'RECOMP_CXX_HANDLER': '0', 'RECOMP_SETJMP_IAT': f'{slot[0]:08x}' if slot else '',
         'RECOMP_SEH_IAT': f'{seh[0]:08x}' if seh else ''})
    problems = lines(os.path.join(gen, 'problems.txt'))
    if problems:
        fail(f'{m.upper()} has {len(problems)} instructions that recomp.py does not know. See {gen}/problems.txt')


def translate_all(parts, headless, dest):
    """Two translations at a time (each Ghidra run uses about two cores), the longest ones first"""
    import concurrent.futures
    order = sorted(parts, key=lambda m: ORDER.index(m))
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        for f in concurrent.futures.as_completed([pool.submit(translate, m, headless, dest) for m in order]):
            try:
                f.result()
            except SystemExit as e:                     # fail(): stop now; the other translation's programs stop with us
                print(e.code, file=sys.stderr, flush=True)
                os._exit(1)


def runtime(dest):
    """--runtime: the stand-ins in src/ compiled again (from this checkout) and both programs linked again, with the
    commands CMake wrote in the build's build.ninja; bin/ is replaced only when everything succeeded"""
    cmake = os.path.join(dest, 'cmake')
    ninja = os.path.join(cmake, 'build.ninja')
    if not os.path.isfile(ninja) or not os.path.isdir(os.path.join(dest, 'bin')):
        fail(f'--runtime needs a finished build in {dest}')
    stmts, cur = [], None
    for line in open(ninja).read().split('\n'):
        if line.startswith('build '):
            cur = {'line': line[6:]}
            stmts.append(cur)
        elif line.startswith('  ') and cur is not None and ' = ' in line:
            k, v = line.strip().split(' = ', 1)
            cur[k] = v
        elif not line.strip():
            cur = None
    old_src = None
    for line in open(os.path.join(cmake, 'CMakeCache.txt')):
        if line.startswith('CMAKE_HOME_DIRECTORY:INTERNAL='):
            old_src = line.split('=', 1)[1].strip()
    if not old_src:
        fail('--runtime: the build has no CMAKE_HOME_DIRECTORY in its CMakeCache.txt')
    start = time.time()
    links = []
    for st in stmts:
        out, rest = st['line'].split(':', 1)
        rule, *ins = rest.split('|')[0].split()
        if rule.startswith('CXX_COMPILER_') and ins and ins[0].startswith(old_src + '/src/'):
            src = os.path.join(HERE, ins[0][len(old_src) + 1:])
            inc = st.get('INCLUDES', '').replace(old_src, HERE)
            cmd = ' '.join(['/usr/bin/clang++', st.get('DEFINES', ''), inc, st.get('FLAGS', ''), '-o', out, '-c', src])
            if subprocess.run(cmd, shell=True, cwd=cmake).returncode:
                fail(f'--runtime: {src} does not compile')
        elif rule.startswith('CXX_EXECUTABLE_LINKER_') and out.startswith('bin/'):
            links.append((out, ins, st))
    tmp = os.path.join(cmake, 'bin-runtime')
    shutil.rmtree(tmp, ignore_errors=True)
    os.makedirs(tmp)
    for out, ins, st in links:
        cmd = ' '.join(['/usr/bin/clang++', st.get('FLAGS', ''), st.get('LINK_FLAGS', ''), *ins, '-o',
                        os.path.join('bin-runtime', os.path.basename(out)), st.get('LINK_PATH', ''), st.get('LINK_LIBRARIES', '')])
        if subprocess.run(cmd, shell=True, cwd=cmake).returncode:
            fail(f'--runtime: {out} does not link')
    for out, ins, st in links:
        os.replace(os.path.join(tmp, os.path.basename(out)), os.path.join(dest, out))
    os.rmdir(tmp)
    print(f'{time.strftime("%I:%M:%S %p")}  Done in {time.time() - start:.0f} s: {dest}/bin ({len(links)} programs linked again)')


def main():
    args = sys.argv[1:]
    if args[:1] == ['--runtime']:
        if len(args) > 2:
            sys.exit(__doc__)
        return runtime(os.path.abspath(args[1] if args[1:] else os.path.join(ROOT, 'build/native')))
    redo = []
    if args[:1] == ['--redo']:                                  # --redo c1xx[,c2] [folder]: translate only those parts again
        if len(args) < 2:
            sys.exit(__doc__)
        redo = args[1].split(',')
        args = args[2:]
        if any(m not in PROGRAMS for m in redo):
            fail('--redo takes parts from: ' + ', '.join(PROGRAMS))
    if len(args) > 1 or args and args[0].startswith('-'):
        sys.exit(__doc__)
    dest = os.path.abspath(args[0] if args else os.path.join(ROOT, 'build/native'))
    if ' ' in dest + ROOT:
        fail('the path has a space in it. Visual C++ 5.0 and Ghidra\'s settings need a path without one')
    if redo and not os.path.isdir(os.path.join(dest, 'gen/recomp')):
        fail(f'--redo needs a build in {dest}')
    if not redo and os.path.lexists(dest):
        fail(f'{dest} is already there, and nothing in it was changed. Give a new folder, or move this one away first')
    headless = find_tools()
    check_programs()
    sys.path.insert(0, HERE)
    start = time.time()
    if redo:
        for m in redo:                                          # only what these parts' translation wrote
            shutil.rmtree(os.path.join(dest, 'analysis', m), ignore_errors=True)
            shutil.rmtree(os.path.join(dest, 'gen/recomp', f'gen_{m}'), ignore_errors=True)
        translate_all(redo, headless, dest)
    else:
        os.makedirs(dest)
        translate_all(PROGRAMS, headless, dest)
    cmake = os.path.join(dest, 'cmake')
    for name in ('cmake.log', 'ninja.log'):
        if redo and os.path.exists(os.path.join(dest, name)):
            os.remove(os.path.join(dest, name))
    run('CMake', ['cmake', '-G', 'Ninja', '-S', HERE, '-B', cmake, '-DCMAKE_BUILD_TYPE=Release', '-DCMAKE_CXX_COMPILER=clang++',
                  f'-DGEN={dest}/gen', f'-DVC_BIN={BIN}'], os.path.join(dest, 'cmake.log'))
    jobs = os.environ.get('NATIVE_JOBS') or str(max(1, (os.cpu_count() or 2) // 2))
    run(f'Compile the {len(PROGRAMS) - 3} programs', ['nice', '-n', '10', 'ninja', '-C', cmake, '-j' + jobs],
        os.path.join(dest, 'ninja.log'))
    if redo:
        shutil.rmtree(os.path.join(dest, 'bin'), ignore_errors=True)
    os.rename(os.path.join(cmake, 'bin'), os.path.join(dest, 'bin'))
    print(f'{time.strftime("%I:%M:%S %p")}  Done in {time.time() - start:.0f} s: {dest}/bin')


if __name__ == '__main__':
    if sys.argv[1:2] == ['--supervise']:
        supervise(sys.argv[2:])
    main()
