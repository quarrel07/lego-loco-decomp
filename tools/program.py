#!/usr/bin/env python3
"""Which program a tool works on: loco.exe (the default) or the screensaver, LEGO LOCO.scr.

    python3 tools/<tool>.py --program scr ...      or      DECOMP_PROGRAM=scr python3 tools/<tool>.py ...

A tool calls program.select(argv): it removes `--program NAME` from argv, and returns the program's record.
Paths in the record are relative to the repository: loco.exe's source is LOCO/ and its tables config/; the
screensaver's are SCR/ and config/scr/.
"""
import os

PROGRAMS = {
    'loco': {'name': 'loco', 'exe': 'game/loco.exe', 'sha1': '00f9168f0382253259abc92dba0a5a5eb01e6c6f',
             'size': 1117696, 'config': 'config', 'out': 'loco.exe'},
    'scr': {'name': 'scr', 'exe': 'game/LEGO LOCO.scr', 'sha1': '90dda946bcb5a7ac70b2d58523a1a4080f08ff58',
            'size': 173568, 'config': 'config/scr', 'out': 'scr.exe'},
}


def select(argv=None):
    """the program named by --program NAME in argv (removed from it) or $DECOMP_PROGRAM; default loco"""
    name = os.environ.get('DECOMP_PROGRAM') or 'loco'
    if argv is not None and '--program' in argv:
        i = argv.index('--program')
        name = argv[i + 1]
        del argv[i:i + 2]
    if name not in PROGRAMS:
        raise SystemExit('unknown program %r (known: %s)' % (name, ', '.join(sorted(PROGRAMS))))
    return PROGRAMS[name]


def table(path):
    """the lines of a .tsv file of config/ after its header row"""
    f = open(path)
    next(f, None)
    return f


def path(root, rel):
    return os.path.join(root, rel)
