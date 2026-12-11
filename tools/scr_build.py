#!/usr/bin/env python3
"""One command: the screensaver, LEGO LOCO.scr, from SCR and the player's own game/LEGO LOCO.scr.

    python3 tools/scr_build.py [--no-compile]

1. Inputs: game/LEGO LOCO.scr must be the target (tools/program.py: SHA-1), and every compiler program,
   library and header the build uses must have its listed SHA-1 (tools/toolfiles.py --program scr).
2. tools/scr_match.py: SCR/*.cpp compiled with Visual C++ 5.0 (config/scr/flags.txt), every game function
   compared with the original (config/scr/functions.tsv).
3. LINK 5.10: the objects in file order (the file column of functions.tsv), then the Platform SDK's import
   libraries, VC 6.0's SCRNSAVE.LIB (the screensaver framework), VC5's LIBC.LIB and
   OLDNAMES.LIB, and last the resources (a .res made from the player's file at build time). No /ORDER, no
   gap objects, nothing placed by force. Output in build/scr/link (scr.exe, scr.map, link.log).
4. tools/whole_check.py --program scr --stamp: the link time stamp set (the one value a link cannot make),
   then the file compared with the original byte for byte.
Prints `scr_build: IDENTICAL` or what differs, and the game functions at their original address.
Exit 0 only when the file is the original byte for byte. Never commit build/scr: the .res and the exe hold
the game's resources."""
import hashlib, os, re, struct, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.environ.get("DECOMP_ROOT") or os.path.dirname(HERE)
sys.path.insert(0, HERE)
import procguard, program

PROG = program.PROGRAMS['scr']
OUT = os.path.join(ROOT, 'build', 'scr', 'link')
VC5LIB = 'reference/msvc50sp3/VC/LIB'
LIBS = ['reference/psdk1997/lib/%s' % f for f in ('KERNEL32.LIB', 'USER32.LIB', 'GDI32.LIB', 'ADVAPI32.LIB')] + \
       ['reference/msvc60/SCRNSAVE.LIB', VC5LIB + '/LIBC.LIB', VC5LIB + '/OLDNAMES.LIB']
LINK_FLAGS = ['/nologo', '/SUBSYSTEM:WINDOWS', '/FIXED', '/OPT:REF', '/VERBOSE']


from vc import winpath


def step(name, cmd, timeout, env=None):
    t0 = time.time()
    r = procguard.run(cmd, timeout, cwd=ROOT, env=env, text=True, cpu=600, file_mb=256)
    print('scr_build: %s: exit %d, %.0f s' % (name, r.returncode, time.time() - t0))
    return r


def file_order():
    files = []
    for l in program.table(os.path.join(ROOT, PROG['config'], 'functions.tsv')):
        if l.startswith('#') or not l.strip():
            continue
        f = l.rstrip('\n').split('\t')[3]
        if f not in files:
            files.append(f)
    return files


def link():
    import coff
    os.makedirs(OUT, exist_ok=True)
    orig = open(os.path.join(ROOT, PROG['exe']), 'rb').read()
    res = os.path.join(OUT, 'scr.res')
    coff.write_res(orig, coff.orig_reader(orig)[1], res)
    exe, mp = os.path.join(OUT, PROG['out']), os.path.join(OUT, 'scr.map')
    for p in (exe, mp):
        if os.path.exists(p):
            os.remove(p)
    objs = [os.path.join(ROOT, 'build', 'scr', 'obj', f + '.obj') for f in file_order()]
    rsp = os.path.join(OUT, 'link.rsp')
    open(rsp, 'w').write('\n'.join(LINK_FLAGS + ['/MAP:' + winpath(mp), '/OUT:' + winpath(exe)] +
                                   [winpath(o) for o in objs] + [winpath(os.path.join(ROOT, l)) for l in LIBS] +
                                   [winpath(res)]) + '\n')
    t0 = time.time()
    import link_crt   # LINK with VC5's own C runtime beside it, as on Windows (its qsort orders LINK's lists)
    import vc
    crt = link_crt.folder(ROOT)
    r = procguard.run(vc.command('LINK.EXE', '@' + winpath(rsp), tool_dir=crt), 300, cwd=OUT, env=vc.env(crt),
                      text=True, cpu=300, file_mb=256)
    log = r.stdout + r.stderr
    open(os.path.join(OUT, 'link.log'), 'w').write(log)
    msgs = {}
    for l in log.splitlines():
        m = re.search(r'(error|warning) (LNK\d+)', l)
        if m:
            msgs[m.group(2)] = msgs.get(m.group(2), 0) + 1
    print('scr_build: link: %d objects, LINK 5.10 exit %d, %.0f s, %s' % (
        len(objs), r.returncode, time.time() - t0, ', '.join('%s x%d' % kv for kv in sorted(msgs.items())) or 'no messages'))
    if r.returncode:
        for l in log.splitlines():
            if 'error' in l:
                print('  ' + l.strip()[:200])
    return r.returncode == 0 and os.path.exists(exe)


def placed():
    """game functions at their original address: the map's address of each symbol of functions.tsv"""
    mp = open(os.path.join(OUT, 'scr.map'), errors='replace').read()
    at = {}
    for m in re.finditer(r'^\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})', mp, re.M):
        at.setdefault(m.group(1), int(m.group(2), 16))
    rows = [l.rstrip('\n').split('\t') for l in program.table(os.path.join(ROOT, PROG['config'], 'functions.tsv'))
            if not l.startswith('#') and l.strip()]
    ok, bad = 0, []
    named = [r for r in rows if not r[2].startswith('.text$x')]
    for r in named:
        if at.get(r[2]) == int(r[0], 16):
            ok += 1
        else:
            bad.append('%s at %s' % (r[0], '%08x' % at[r[2]] if r[2] in at else 'nowhere'))
    print('scr_build: %d of %d named game functions at their original address%s' % (
        ok, len(named), (' (first off: %s)' % ', '.join(bad[:4])) if bad else ''))
    kept = sorted(n for n in at if 'StandIn_' in n)
    if kept:
        print('scr_build: STAND-IN in the output (it must be dropped by the link): %s' % ', '.join(kept))
    return ok == len(named) and not kept


def main(argv):
    orig = os.path.join(ROOT, PROG['exe'])
    if not os.path.exists(orig) or hashlib.sha1(open(orig, 'rb').read()).hexdigest() != PROG['sha1']:
        print('scr_build: %s is missing or is not the target (SHA-1 %s)' % (PROG['exe'], PROG['sha1']))
        return 2
    py = [sys.executable, '-E'] + (['-X', 'utf8'] if os.name == 'nt' else [])
    if '--no-toolcheck' not in argv:
        r = step('tool files', py + [os.path.join(HERE, 'toolfiles.py'), '--program', 'scr', 'check'], 300)
        print('\n'.join('  ' + l for l in (r.stdout + r.stderr).splitlines() if l.startswith('toolfiles'))[:2000])
        if r.returncode:
            return 2
    r = step('compile and compare', py + [os.path.join(HERE, 'scr_match.py')] + (['--no-compile'] if '--no-compile' in argv else []), 600)
    lines = (r.stdout + r.stderr).splitlines()
    for l in lines:
        if not l[:8].strip() or 'MATCH' not in l:
            print('  ' + l)
    if r.returncode == 2:
        return 1
    if not link():
        return 1
    placed()
    r = step('compare', py + [os.path.join(HERE, 'whole_check.py'), '--program', 'scr', '--stamp'], 120)
    print('\n'.join('  ' + l for l in (r.stdout + r.stderr).splitlines()))
    print('scr_build: ' + ('IDENTICAL to %s' % PROG['exe'] if r.returncode == 0 else 'NOT identical yet: see the ranges above'))
    return r.returncode


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
