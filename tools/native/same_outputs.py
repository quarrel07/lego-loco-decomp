#!/usr/bin/env python3
"""Compares what two builds made (one through CrossOver, one with the native tools), file by file.

    python3 -I tools/native/same_outputs.py save FOLDER     copy this checkout's build outputs into FOLDER
    python3 -I tools/native/same_outputs.py compare A B     compare two saved sets

The outputs: every object the game's build compiles (build/match/funcs_*.obj), the screensaver's objects
(build/scr/obj/*.obj) and both links' programs, maps and /VERBOSE reports (build/plain/loco.exe, loco.map and
link.log, build/scr/link/scr.exe, scr.map and link.log). Objects are compared without the COFF header's time stamp, programs without the PE header's time stamp, maps
without their "Timestamp is" line: those hold the time of the build. Everything else must be the same byte for byte.
Exit status 0 only when every file is the same and both sets have the same files."""
import os, shutil, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SETS = [('match', 'build/match', '.obj'), ('scr_obj', 'build/scr/obj', '.obj'),
        ('loco', 'build/plain', ('loco.exe', 'loco.map', 'link.log')), ('scr', 'build/scr/link', ('scr.exe', 'scr.map', 'link.log'))]


def files(folder, want):
    if not os.path.isdir(folder):
        return []
    if isinstance(want, str):
        return sorted(f for f in os.listdir(folder) if f.endswith(want))
    return [f for f in want if os.path.isfile(os.path.join(folder, f))]


def save(dest):
    if os.path.exists(dest):
        sys.exit('same_outputs: %s is already there' % dest)
    n = 0
    for name, folder, want in SETS:
        os.makedirs(os.path.join(dest, name))
        for f in files(os.path.join(ROOT, folder), want):
            shutil.copy2(os.path.join(ROOT, folder, f), os.path.join(dest, name, f))
            n += 1
    print('same_outputs: %d files saved in %s' % (n, dest))


def without_time(name, data):
    b = bytearray(data)
    if name.lower().endswith('.obj') and len(b) >= 8:
        b[4:8] = bytes(4)
    elif name.lower().endswith('.exe') and len(b) >= 0x40:
        pe = struct.unpack_from('<I', b, 0x3c)[0]
        b[pe + 8:pe + 12] = bytes(4)
    elif name.lower().endswith('.map'):
        b = bytearray(b'\n'.join(l for l in bytes(b).split(b'\n') if b'Timestamp is' not in l))
    return bytes(b)


def compare(a, b):
    bad = 0
    for name, _, _ in SETS:
        fa = set(os.listdir(os.path.join(a, name)))
        fb = set(os.listdir(os.path.join(b, name)))
        same = 0
        for f in sorted(fa ^ fb):
            print('  %s/%s: only in %s' % (name, f, a if f in fa else b))
            bad += 1
        for f in sorted(fa & fb):
            x = without_time(f, open(os.path.join(a, name, f), 'rb').read())
            y = without_time(f, open(os.path.join(b, name, f), 'rb').read())
            if x == y:
                same += 1
                continue
            bad += 1
            first = next((i for i in range(min(len(x), len(y))) if x[i] != y[i]), min(len(x), len(y)))
            print('  %s/%s: DIFFERENT (%d and %d bytes, first difference at %#x)' % (name, f, len(x), len(y), first))
        print('%-8s %d of %d the same' % (name, same, len(fa | fb)))
    print('same_outputs: ' + ('all the same' if not bad else '%d files differ or are missing' % bad))
    return 1 if bad else 0


if __name__ == '__main__':
    args = sys.argv[1:]
    if args[:1] == ['save'] and len(args) == 2:
        save(os.path.abspath(args[1]))
    elif args[:1] == ['compare'] and len(args) == 3:
        sys.exit(compare(*args[1:]))
    else:
        sys.exit(__doc__)
