#!/usr/bin/env python3
"""Compiles the screensaver's source and compares every game function with the original (program scr).
    python3 -I tools/scr_match.py [-v SYMBOL|ADDR] [--no-compile] [--only FILE.cpp]
Each SCR/*.cpp is compiled with Visual C++ 5.0 (tools/vc5.sh) and the flags of config/scr/flags.txt into
build/scr/obj. Every code section of the objects is looked up in config/scr/functions.tsv by its symbol (the
.text$x funclet by its owner) and compared with game/LEGO LOCO.scr at the table's address: MATCH = same size
and every byte the same outside the relocated fields. The whole link (tools/scr_build.py) checks the fields.
Prints one line per function and the total; exit 0 only when every function in the table matches.
Prints addresses, sizes and counts, never the game's bytes (with -v: both disassemblies of one function)."""
import os, struct, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.environ.get("DECOMP_ROOT") or os.path.dirname(HERE)
sys.path.insert(0, HERE)
import libmatch, procguard, program, vc

PROG = program.PROGRAMS['scr']
SRC = os.path.join(ROOT, 'SCR')
OBJ = os.path.join(ROOT, 'build', 'scr', 'obj')


def table():
    rows = []
    for l in program.table(os.path.join(ROOT, PROG['config'], 'functions.tsv')):
        if l.startswith('#') or not l.strip():
            continue
        a, s, sym, f = l.rstrip('\n').split('\t')
        rows.append((int(a, 16), int(s), sym, f))
    return rows


def flags():
    return open(os.path.join(ROOT, PROG['config'], 'flags.txt')).read().split()


def compile_all(only=None):
    os.makedirs(OBJ, exist_ok=True)
    ok = True
    for f in sorted(os.listdir(SRC)):
        if not f.endswith('.cpp') or (only and f != only):
            continue
        r = procguard.run(vc.command('CL.EXE', *flags(), '/Fo' + f[:-4] + '.obj', vc.winpath(os.path.join(SRC, f))), 300,
                          cwd=OBJ, env=vc.env(), text=True, cpu=300, file_mb=256)
        out = [l for l in (r.stdout + r.stderr).splitlines() if l.strip() and l.strip() != f]
        for l in out:
            print('  ' + l[:200])
        if r.returncode:
            print('scr_match: %s does not compile' % f)
            ok = False
    return ok


def orig_text():
    d = open(os.path.join(ROOT, PROG['exe']), 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    st = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
    _, vs, va, rs, rp = struct.unpack_from('<8sIIII', d, st)
    return 0x400000 + va, d[rp:rp + vs]


def main(argv):
    verbose = argv[argv.index('-v') + 1] if '-v' in argv else None
    if '--no-compile' not in argv and not compile_all(argv[argv.index('--only') + 1] if '--only' in argv else None):
        return 2
    base, text = orig_text()
    rows = table()
    by_sym = {r[2]: r for r in rows}
    seen = {}
    for f in sorted(os.listdir(OBJ)):
        if not f.endswith('.obj') or not os.path.exists(os.path.join(SRC, f[:-4] + '.cpp')):
            continue
        last = None
        for sname, data, mask, syms in libmatch.code_sections(open(os.path.join(OBJ, f), 'rb').read()):
            pub = [n for v, n, c in syms if c == 2] or [n for v, n, c in syms]
            sym = pub[0] if pub else ('%s of %s' % (sname, last) if last else sname)
            last = pub[0] if pub else last
            r = by_sym.get(sym)
            if not r:
                if 'StandIn_' not in sym:   # stand-ins (INFERRED.md) are not in the original; scr_build checks they are dropped
                    print('scr_match: %s in %s is not in functions.tsv' % (sym, f))
                continue
            a, size = r[0], r[1]
            o = text[a - base:a - base + size]
            diff = sum(1 for i in range(min(len(data), size)) if mask[i] and data[i] != o[i])
            same = len(data) == size and diff == 0
            if sym in seen:
                print('scr_match: %s is defined twice (again in %s)' % (sym, f))
                same = False
            seen[sym] = same
            print('%08x %5d %5d %s %s' % (a, size, len(data), 'MATCH   ' if same else 'differs %d' % (diff + abs(len(data) - size)), sym))
            if verbose and verbose in (sym, '%08x' % a):
                show(sym, os.path.join(OBJ, f), a, size)
    good = sum(1 for r in rows if seen.get(r[2]))
    missing = [r for r in rows if r[2] not in seen]
    for r in missing:
        print('%08x %5d     - missing  %s' % (r[0], r[1], r[2]))
    nbytes = sum(r[1] for r in rows)
    mbytes = sum(r[1] for r in rows if seen.get(r[2]))
    print('scr_match: %d of %d functions match (%d of %d bytes)' % (good, len(rows), mbytes, nbytes))
    return 0 if good == len(rows) else 1


def show(sym, obj, addr, size):
    """both disassemblies, side by side (objdump: the original's range, the object's symbol)"""
    def dis(args):
        try:
            r = subprocess.run(['objdump', '-d', '--no-show-raw-insn', '--x86-asm-syntax=intel'] + args,
                               capture_output=True, text=True)
        except OSError:     # no objdump (Windows): no listing
            return []
        return [l.split(':', 1)[1].strip() for l in r.stdout.splitlines() if ':' in l and l.startswith(' ')]
    o = dis(['--start-address=0x%x' % addr, '--stop-address=0x%x' % (addr + size), os.path.join(ROOT, PROG['exe'])])
    m = dis(['--disassemble-symbols=' + sym, obj])
    import difflib, re

    def norm(x):   # jump and call targets and relocated fields differ by place only
        x = re.sub(r'<[^>]*>', '', x)
        x = re.sub(r'\b(j[a-z]+|call)\s+0x[0-9a-f]+', r'\1 T', x)
        return re.sub(r'\b0x(4[0-9a-f]{5}|0)\b', 'A', x).strip()
    no, nm = [norm(x) for x in o], [norm(x) for x in m]
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, no, nm, autojunk=False).get_opcodes():
        if op == 'equal':
            continue
        print('--- %s at instruction %d (orig) / %d (ours)' % (op, i1, j1))
        for i in range(max(i2 - i1, j2 - j1)):
            x = o[i1 + i] if i1 + i < i2 else ''
            y = m[j1 + i] if j1 + i < j2 else ''
            print('  %-48s | %s' % (x[:48], y[:60]))


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
