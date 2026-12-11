#!/usr/bin/env python3
"""Checks every compiler program, header and library the build uses by SHA-1, against config/toolfiles.sha1.

    python3 tools/toolfiles.py check [--headers]   every listed file has its SHA-1 (what the build runs); --headers:
                                                   also every header compiling LOCO/funcs_*.cpp reads (CL /E) is on
                                                   the list (one compiler run per file, minutes through CrossOver)
    python3 tools/toolfiles.py used FILE.cpp... the files one compile reads, as the list names them
    python3 tools/toolfiles.py write            makes config/toolfiles.sha1 again (programs, libraries,
                                                   and the headers CL /E finds)
Options: --list FILE (another list), --compiler PROGRAM (default: tools/vc.py's route), --flags "..." (the
build's flags, default those of tools/decomp_match.py: /O2 /Gy).

A file a compile reads is allowed if it is on the list (path and SHA-1) or committed in this repository
(git ls-files, e.g. include/vc5). Anything else (a header from build/, a changed copy in reference/) makes
`check` fail, and so does a listed file that is missing or has another SHA-1. Paths in the list are relative
to the repository.
--program scr: the screensaver's list (config/scr/toolfiles.sha1), libraries, sources (SCR/*.cpp), flags
(config/scr/flags.txt).
Exit status: 0 all good, 1 a file differs, is missing or is not on the list, 2 the check could not run."""
import hashlib, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import procguard, program, vc
PROG = program.select(sys.argv)
LIST = os.path.join(ROOT, 'config', 'toolfiles.sha1')
VC = 'reference/msvc50sp3/VC'
DX = 'reference/dx6sdk'
PROGRAMS = ['%s/BIN/%s' % (VC, f) for f in
            ('CL.EXE', 'C1.DLL', 'C1XX.DLL', 'C2.EXE',               # compile
             'LINK.EXE', 'MSPDB50.DLL', 'MSDIS100.DLL', 'CVTRES.EXE')]  # link (LINK loads these; CVTRES for the .res)
# tools/plain_link.py's link: the 1997 Platform SDK's import libraries, the DirectX 6.0 SDK's, Visual C++ 5.0's
# C runtime; and the C runtime DLL LINK runs with (tools/link_crt.py)
LIBRARIES = ['reference/psdk1997/lib/%s' % f for f in
             ('KERNEL32.LIB', 'USER32.LIB', 'GDI32.LIB', 'ADVAPI32.LIB', 'COMDLG32.LIB', 'OLE32.LIB', 'SHELL32.LIB',
              'VERSION.LIB', 'VFW32.LIB', 'WINMM.LIB')] + \
            ['%s/lib/%s' % (DX, f) for f in ('ddraw.lib', 'dsound.lib', 'dplayx.lib')] + \
            ['%s/LIB/%s' % (VC, f) for f in ('LIBCIMT.LIB', 'LIBCMT.LIB', 'OLDNAMES.LIB')] + \
            ['%s/REDIST/MSVCRT.DLL' % VC, '%s/REDIST/MSVCP50.DLL' % VC]
DEFAULT_FLAGS = '/O2 /MT /Gy'
SOURCES = None   # None: LOCO/funcs_*.cpp
if PROG['name'] == 'scr':
    LIST = os.path.join(ROOT, 'config', 'scr', 'toolfiles.sha1')
    PROGRAMS = ['%s/BIN/%s' % (VC, f) for f in ('CL.EXE', 'C1.DLL', 'C1XX.DLL', 'C2.EXE', 'LINK.EXE', 'MSPDB50.DLL',
                                                'MSDIS100.DLL', 'CVTRES.EXE')]
    # tools/scr_build.py's link: the 1997 Platform SDK's import libraries, Visual C++ 6.0's SCRNSAVE.LIB
    # Visual C++ 5.0's single-threaded C runtime
    LIBRARIES = ['reference/psdk1997/lib/%s' % f for f in ('KERNEL32.LIB', 'USER32.LIB', 'GDI32.LIB', 'ADVAPI32.LIB')] + \
                ['reference/msvc60/SCRNSAVE.LIB'] + ['%s/LIB/%s' % (VC, f) for f in ('LIBC.LIB', 'OLDNAMES.LIB')] + \
                ['%s/REDIST/MSVCRT.DLL' % VC, '%s/REDIST/MSVCP50.DLL' % VC]
    DEFAULT_FLAGS = open(os.path.join(ROOT, 'config', 'scr', 'flags.txt')).read().strip()
    SOURCES = 'SCR'


class CannotRun(Exception):
    pass


def sha1(path):
    h = hashlib.sha1()
    with open(path, 'rb') as f:
        for block in iter(lambda: f.read(1 << 20), b''):
            h.update(block)
    return h.hexdigest()


def read_list(path):
    """{path relative to the repo: sha1}; a malformed line is an error"""
    out = {}
    with open(path) as f:
        for n, line in enumerate(f, 1):
            if not line.strip() or line.startswith('#'):
                continue
            m = re.match(r'^([0-9a-f]{40})  (\S.*)$', line.rstrip('\n'))
            if not m:
                raise CannotRun('%s line %d is not "<sha1>  <path>"' % (path, n))
            if m.group(2) in out:
                raise CannotRun('%s line %d: %s is listed twice' % (path, n, m.group(2)))
            out[m.group(2)] = m.group(1)
    return out


def check_listed(listed, root=ROOT):
    """problems with the listed files themselves"""
    bad = []
    for p, h in sorted(listed.items()):
        full = os.path.join(root, p)
        if not os.path.isfile(full):
            bad.append('missing: %s' % p)
        elif sha1(full) != h:
            bad.append('another SHA-1: %s is %s, the list says %s' % (p, sha1(full), h))
    return bad


def tracked(root=ROOT):
    r = subprocess.run(['git', 'ls-files', '-z'], cwd=root, capture_output=True)
    if r.returncode:
        raise CannotRun('git ls-files failed: %s' % r.stderr.decode(errors='replace').strip())
    return {p.decode() for p in r.stdout.split(b'\0') if p}


def compiler_default():
    return None     # tools/vc.py: CrossOver on macOS, the tools themselves on Windows


def win_to_posix(p, cwd):
    p = p.replace('\\\\', '\\')
    if os.name == 'nt':
        return os.path.normpath(os.path.join(cwd, p))
    if re.match(r'^[Zz]:\\', p):
        return '/' + p[3:].replace('\\', '/')
    if re.match(r'^[A-Za-z]:', p):
        raise CannotRun('a file outside the Z: drive was read: %s' % p)
    return os.path.normpath(os.path.join(cwd, p.replace('\\', '/')))


def rel(p, root=ROOT):
    """the repo-relative name, without resolving the reference/ link (the list names reference/...)"""
    r = os.path.relpath(os.path.normpath(p), root)
    return r


def used_by(src, compiler, flags, root=ROOT):
    """every file the compile of src reads (CL /E's #line directives), repo-relative"""
    inc = vc.winpath(os.path.join(root, 'include', 'vc5'))
    args = ['/nologo', '/E'] + flags.split() + ([] if SOURCES else ['/I' + inc]) + [src]
    cmd = [compiler, 'CL.EXE'] + args if compiler else vc.command('CL.EXE', *args)
    r = procguard.run(cmd, 300, cwd=root, env=vc.env(), text=True, cpu=300, file_mb=256)
    if r.returncode:
        raise CannotRun('%s failed (%d): %s' % (' '.join(cmd), r.returncode, (r.stderr or r.stdout)[-800:].strip()))
    files = set()
    for m in re.finditer(r'^#line \d+ "(.*)"\s*$', r.stdout, re.M):
        files.add(rel(win_to_posix(m.group(1), root), root))
    if not files:
        raise CannotRun('CL /E of %s gave no #line directives' % src)
    return files


def unlisted(files, listed, tracked_files, sources):
    """files read that are neither on the list nor committed (case-insensitive, like the file system)"""
    lower_listed = {p.lower() for p in listed}
    lower_tracked = {p.lower() for p in tracked_files}
    out = []
    for f in sorted(files):
        if f in sources or (SOURCES and f.startswith(SOURCES + '/')) or f.lower() in lower_listed or f.lower() in lower_tracked:
            continue
        out.append(f)
    return out


def sources(root=ROOT):
    if SOURCES:
        return sorted(SOURCES + '/' + f for f in os.listdir(os.path.join(root, SOURCES)) if f.endswith('.cpp'))
    d = os.path.join(root, 'LOCO')
    return sorted('LOCO/' + f for f in os.listdir(d) if re.match(r'funcs_.*\.cpp$', f))


def opts(argv):
    o = dict(list=LIST, compiler=compiler_default(), flags=DEFAULT_FLAGS)
    rest = []
    i = 0
    while i < len(argv):
        a = argv[i]
        if a in ('--list', '--compiler', '--flags'):
            o[a[2:]] = argv[i + 1]
            i += 2
            continue
        rest.append(a)
        i += 1
    return o, rest


def check(o, files_to_compile, headers=True):
    listed = read_list(o['list'])
    bad = check_listed(listed)
    if not headers:
        return listed, set(), bad
    tr = tracked()
    reads = set()
    for src in files_to_compile:
        reads |= used_by(src, o['compiler'], o['flags'])
    srcs = set(files_to_compile)
    for f in unlisted(reads, listed, tr, srcs):
        bad.append('not on the list: %s (read by the compile; add it with `toolfiles.py write` only if it belongs)' % f)
    return listed, reads, bad


def main(argv):
    o, rest = opts(argv)
    if not rest or rest[0] not in ('check', 'used', 'write'):
        print(__doc__.strip())
        return 2
    try:
        if rest[0] == 'used':
            for src in rest[1:]:
                for f in sorted(used_by(src, o['compiler'], o['flags'])):
                    print(f)
            return 0
        if rest[0] == 'write':
            files = set(PROGRAMS) | set(LIBRARIES)
            tr = tracked()
            for src in sources():
                for f in used_by(src, o['compiler'], o['flags']):
                    if f.startswith('reference/'):
                        files.add(f)
                    elif f not in tr and f != src and not (SOURCES and f.startswith(SOURCES + '/')):
                        raise CannotRun('%s reads %s, which is neither in reference/ nor committed' % (src, f))
            missing = [f for f in files if not os.path.isfile(os.path.join(ROOT, f))]
            if missing:
                raise CannotRun('missing: %s' % ', '.join(sorted(missing)))
            with open(o['list'], 'w') as f:
                f.write('# Every compiler program, library and header the build uses (tools/toolfiles.py write).\n')
                f.write('# Headers: what CL /E of %s reads. Libraries: what the link uses.\n' % ('SCR/*.cpp' if SOURCES else 'LOCO/funcs_*.cpp'))
                for p in sorted(files, key=lambda p: (p.split('/')[:-1], p)):
                    f.write('%s  %s\n' % (sha1(os.path.join(ROOT, p)), p))
            print('%s: %d files' % (os.path.relpath(o['list'], ROOT), len(files)))
            return 0
        headers = '--headers' in rest
        rest = [a for a in rest if a != '--headers']
        srcs = rest[1:] or sources()
        listed, reads, bad = check(o, srcs, headers)
        if not headers:
            srcs = []
    except (CannotRun, OSError) as e:
        print('toolfiles: cannot check: %s' % e)
        return 2
    if bad:
        for b in bad:
            print('toolfiles: ' + b)
        print('toolfiles: FAILED (%d problems; %d files listed, %d files read by %d compiles)' % (len(bad), len(listed), len(reads), len(srcs)))
        return 1
    print('toolfiles: OK (%d files listed, all with their SHA-1; %d compiles read %d files, all listed or committed)'
          % (len(listed), len(srcs), len(reads)))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
