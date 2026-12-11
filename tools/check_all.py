#!/usr/bin/env python3
"""Builds both programs of the game and checks each one against your own file.

    python3 tools/check_all.py [--game-only] [--log FOLDER] [--tools native|crossover|windows]     (Windows: py tools\\check_all.py)

    loco.exe        tools/whole_build.py: every function compiled and compared, the link, the byte compare
    LEGO LOCO.scr   tools/scr_build.py: the same for the screensaver

Your files: game/loco.exe and game/LEGO LOCO.scr (both in the game disc's Exe folder). The compiler and libraries go
in reference/ (the README says which); tools/toolfiles.py checks each one by SHA-1 before the build starts.
The builds run one after the other (they share the compiler's CrossOver bottle on macOS). --tools (or LOCO_TOOLS)
chooses how the compiler runs (tools/vc.py): on a Mac, native uses the arm64 programs tools/native/setup.py makes. Each build's whole output
goes to build/check_all/<tool>.txt (or --log FOLDER). The table at the end is worked out from the built files
themselves (size, SHA-1, differing bytes against your file). --game-only builds loco.exe alone: it needs neither
LEGO LOCO.scr nor the files only the screensaver uses (Visual C++ 6.0's SCRNSAVE.LIB).

Exit status: 0 every file built is identical to yours; 1 another result (a function or a byte differs, or a build
stopped); 2 an input is missing or isn't the expected file (the message names it)."""
import hashlib, os, signal, subprocess, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import procguard, program

STEP_SECONDS = 1800      # a build that takes longer is stopped (its whole process group)

# name, record, built file, build command
PROGRAMS = [
    ('loco.exe', program.PROGRAMS['loco'], 'build/plain/loco.stamped.exe', ['tools/whole_build.py']),
    ('LEGO LOCO.scr', program.PROGRAMS['scr'], 'build/scr/link/scr.stamped.exe', ['tools/scr_build.py']),
]


def inputs(programs):
    """the first missing or wrong input, in plain words, or None"""
    for name, prog, _, _ in programs:
        path = os.path.join(ROOT, prog['exe'])
        if not os.path.isfile(path):
            return ('%s is missing: copy %s from the game disc\'s Exe folder into the game folder (%s)'
                    % (prog['exe'], name, os.path.join(ROOT, 'game')))
        data = open(path, 'rb').read()
        if hashlib.sha1(data).hexdigest() != prog['sha1']:
            return ('%s is not the expected file (it should be %s bytes with SHA-1 %s; this one is %s bytes with SHA-1 %s)'
                    % (prog['exe'], '{:,}'.format(prog['size']), prog['sha1'], '{:,}'.format(len(data)),
                       hashlib.sha1(data).hexdigest()))
    import toolfiles
    for _, prog, _, _ in programs:
        lst = os.path.join(ROOT, prog['config'], 'toolfiles.sha1')
        for path, want in toolfiles.read_list(lst).items():
            full = os.path.join(ROOT, path)
            if not os.path.isfile(full):
                return '%s is missing (the README says which disc it comes from)' % path
            if toolfiles.sha1(full) != want:
                return '%s is not the expected file (SHA-1 %s, expected %s)' % (path, toolfiles.sha1(full), want)
    import vc
    if vc.TOOLS == 'native':
        r = subprocess.run([os.path.join(ROOT, 'tools', 'vcnative.sh'), '--where'], capture_output=True, text=True)
        if r.returncode:
            return r.stderr.strip()
    elif vc.TOOLS == 'crossover':
        cx = vc.crossover()
        if not cx:
            return 'CrossOver was not found (looked in /Applications, /Applications/CrossOver and ~/Applications; set LOCO_CROSSOVER to its place)'
        if not os.path.isdir(vc.bottle()):
            return 'the CrossOver bottle "%s" is missing: create it with  "%s/cxbottle" --bottle "%s" --create --template win10_64' % (
                vc.BOTTLE, cx, vc.BOTTLE)
    return None


def main():
    args = sys.argv[1:]
    logs = os.path.join(ROOT, 'build', 'check_all')
    if '--log' in args:
        k = args.index('--log')
        logs = os.path.abspath(args[k + 1])
        del args[k:k + 2]
    if '--tools' in args:
        k = args.index('--tools')
        os.environ['LOCO_TOOLS'] = args[k + 1] if k + 1 < len(args) else ''
        del args[k:k + 2]
    programs = PROGRAMS
    if '--game-only' in args:
        args.remove('--game-only')
        programs = PROGRAMS[:1]
    if args:
        raise SystemExit(__doc__)
    signal.signal(signal.SIGTERM, lambda n, f: sys.exit('check_all.py: stopped (signal %d)' % n))
    bad = inputs(programs)
    if bad and programs is PROGRAMS and inputs(PROGRAMS[:1]) is None:
        bad += '. Only the screensaver needs it: to build loco.exe alone, add --game-only'
    if bad:
        print('check_all.py: ' + bad)
        sys.exit(2)
    os.makedirs(logs, exist_ok=True)
    py = [sys.executable, '-E'] + (['-X', 'utf8'] if os.name == 'nt' else [])
    rows, t0, missing = [], time.time(), False
    for name, prog, built, build in programs:
        log = os.path.join(logs, os.path.basename(build[0])[:-3] + '.txt')
        start = time.time()
        with open(log, 'w') as f:
            try:
                code = procguard.run(py + [os.path.join(ROOT, build[0])] + build[1:], STEP_SECONDS, cwd=ROOT, text=True,
                                     cpu=STEP_SECONDS, file_mb=2048, stdout=f).returncode
            except procguard.subprocess.TimeoutExpired:
                code = 'stopped after %d s' % STEP_SECONDS
        seconds = time.time() - start
        missing = missing or code == 2
        path = os.path.join(ROOT, built)
        want = open(os.path.join(ROOT, prog['exe']), 'rb').read()
        if os.path.exists(path) and os.path.getmtime(path) >= start - 1:
            have = open(path, 'rb').read()
            differ = sum(a != b for a, b in zip(have, want)) + abs(len(have) - len(want))
            result = 'IDENTICAL' if have == want else '%d bytes differ' % differ
            if (have == want) != (code == 0):
                result += ' (but the build said otherwise: exit %s)' % code
            size, sha1 = '{:,}'.format(len(have)), hashlib.sha1(have).hexdigest()
        else:
            result, size, sha1 = 'NOT BUILT (exit %s)' % code, '', ''
        print('%-14s %6.1f s  %s' % (name, seconds, result), flush=True)
        rows.append((name, size, sha1, result, seconds))
    print('\n%-14s %9s  %-40s  %-10s %7s' % ('file', 'bytes', 'SHA-1', 'result', 'seconds'))
    for name, size, sha1, result, seconds in rows:
        print('%-14s %9s  %-40s  %-10s %7.1f' % (name, size, sha1, result, seconds))
    good = sum(r[3] == 'IDENTICAL' for r in rows)
    took, where = time.time() - t0, os.path.relpath(logs, ROOT)
    if good == len(rows):
        print('\n%d of %d files match byte for byte, built with the stand-ins listed in INFERRED.md (%.0f s; logs in %s)'
              % (good, len(rows), took, where))
        sys.exit(0)
    print('\n%d of %d files match byte for byte; see the table above and the logs in %s (%.0f s)' % (good, len(rows), where, took))
    sys.exit(2 if missing else 1)


if __name__ == '__main__':
    main()
