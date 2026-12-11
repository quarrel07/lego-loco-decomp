#!/usr/bin/env python3
"""Planted-fault tests for the byte compare (tools/whole_check.py) and the target record (tools/pe_target.py). They need
only your own game/loco.exe and game/LEGO LOCO.scr, no compiler. Changed copies go to build/whole_check_test/ (deleted
when every test passes).

    python3 tools/whole_check_test.py [test name ...]

Exit status 0: every test passed."""
import os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'build', 'whole_check_test')
TESTS = {}


def test(f):
    TESTS[f.__name__] = f
    return f


def changed_copy(name, at, xor):
    d = bytearray(open(os.path.join(ROOT, 'game', name), 'rb').read())
    d[at] ^= xor
    os.makedirs(OUT, exist_ok=True)
    p = os.path.join(OUT, name)
    open(p, 'wb').write(d)
    return p


# each test returns (tool, arguments, regexes that must be in the output, regexes that must not, exit status)

@test
def same_file(_):
    """whole_check on the target itself: no difference, exit 0, the Rich header's three entries read"""
    return ('whole_check.py', ['game/loco.exe'], [r'^whole_check: 0 bytes differ in 0 ranges$',
            r'^whole_check: Rich built key 0x99071d88: 19\.8034 x11, 0\.0 x546, 6\.1668 x1$'], ['Traceback', 'file 0x'], 0)


@test
def object_count(_):
    """a copy whose Rich header counts 524 objects without a stamp (22 game files too few): exactly that byte, exit 1"""
    p = changed_copy('loco.exe', 0x9c, (546 ^ 524) & 0xff)
    return ('whole_check.py', [p], [r'^whole_check: 1 bytes differ in 1 ranges$', r'^    file 0x00009c\.\.0x00009d  1 differ  Rich header$',
            r'^whole_check: Rich built key 0x99071d88: 19\.8034 x11, 0\.0 x524, 6\.1668 x1$'], ['Traceback'], 1)


@test
def target_facts(_):
    """loco.exe's facts (config/target.json) are what pe_target reads from the file"""
    return ('pe_target.py', ['--check'], [r'same as config/target\.json'], ['Traceback'], 0)


@test
def scr_same_file(_):
    """the screensaver: whole_check on the target itself, no difference, its Rich header read"""
    return ('whole_check.py', ['--program', 'scr', 'game/LEGO LOCO.scr'], [r'^whole_check: 0 bytes differ in 0 ranges$',
            r'^whole_check: Rich built key 0x000c0d88: 0\.0 x204, 6\.1668 x1$'], ['Traceback', 'file 0x'], 0)


@test
def scr_object_count(_):
    """a copy of the screensaver whose Rich header counts 203 objects (one game file too few): that byte, exit 1"""
    p = changed_copy('LEGO LOCO.scr', 0x94, 204 ^ 203)
    return ('whole_check.py', ['--program', 'scr', p], [r'^whole_check: 1 bytes differ in 1 ranges$',
            r'^    file 0x000094\.\.0x000095  1 differ  Rich header$', r'^whole_check: Rich built key 0x000c0d88: 0\.0 x203, 6\.1668 x1$'],
            ['Traceback'], 1)


@test
def scr_target_facts(_):
    """the screensaver's facts (config/scr/target.json) are what pe_target reads from the file"""
    return ('pe_target.py', ['--program', 'scr', '--check'], [r'same as config/scr/target\.json'], ['Traceback'], 0)


def main(argv):
    names = argv or list(TESTS)
    failed = 0
    for n in names:
        shutil.rmtree(OUT, ignore_errors=True)
        tool, args, want, no, status = TESTS[n](None)
        r = subprocess.run([sys.executable, '-E', os.path.join(ROOT, 'tools', tool)] + args, cwd=ROOT, capture_output=True,
                           text=True, timeout=120)
        out = r.stdout + r.stderr
        bad = [] if r.returncode == status else ['exit status %d, wanted %d' % (r.returncode, status)]
        bad += ['missing: ' + w for w in want if not re.search(w, out, re.M)]
        bad += ['should not be there: ' + w for w in no if re.search(w, out, re.M)]
        print('%-18s %s' % (n, 'pass' if not bad else 'FAIL'))
        if bad:
            failed += 1
            print('    ' + '\n    '.join(bad))
            print('    ' + out.strip().replace('\n', '\n    '))
    if not failed:
        shutil.rmtree(OUT, ignore_errors=True)
    print('%d of %d pass' % (len(names) - failed, len(names)))
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
