#!/usr/bin/env python3
"""Finds library code in loco.exe: every code section of every object in the given .LIB files is
searched in .text with its relocated fields masked. Prints what matched where.

Usage: python3 -I tools/libmatch.py [--program scr] [--tsv OUT] LIB...
  e.g. python3 -I tools/libmatch.py reference/msvc50sp3/VC/LIB/LIBCI.LIB reference/msvc50sp3/VC/LIB/LIBC.LIB
A section matches only if its bytes, outside relocated fields, are found exactly; sections of fewer
than 16 bytes are skipped (too many chance matches). Writes nothing from the game; names come from the .LIB.
"""
import os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import pe_target  # noqa: E402

RELOC_SIZE = {6: 4, 7: 4, 20: 4, 10: 2, 11: 4}  # i386: DIR32, DIR32NB, REL32, SECTION, SECREL


def members(path):
    d = open(path, 'rb').read()
    assert d[:8] == b'!<arch>\n', path
    o = 8
    longnames = b''
    while o + 60 <= len(d):
        h = d[o:o + 60]
        name = h[:16].decode('latin-1').strip()
        size = int(h[48:58].decode().strip())
        body = d[o + 60:o + 60 + size]
        if name == '//':
            longnames = body
        elif name != '/':
            if name.startswith('/') and name[1:].isdigit():
                i = int(name[1:])
                name = longnames[i:longnames.index(b'\0', i) if b'\0' in longnames[i:] else len(longnames)].decode('latin-1')
            yield name.rstrip('/'), body
        o += 60 + size + (size & 1)


def code_sections(obj):
    if len(obj) < 20:
        return
    mach, ns, _, psym, nsym, ohs, _ = struct.unpack_from('<HHIIIHH', obj, 0)
    if mach != 0x14c:
        return
    strtab = psym + 18 * nsym
    syms = {}
    i = 0
    while i < nsym:
        o = psym + 18 * i
        raw = obj[o:o + 8]
        if raw[:4] == b'\0\0\0\0':
            so = strtab + struct.unpack_from('<I', raw, 4)[0]
            nm = obj[so:obj.index(b'\0', so)].decode('latin-1')
        else:
            nm = raw.rstrip(b'\0').decode('latin-1')
        val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', obj, o + 8)
        if cls in (2, 3) and sec > 0 and (typ & 0x20 or cls == 2):
            syms.setdefault(sec, []).append((val, nm, cls))
        i += 1 + naux
    for k in range(ns):
        o = 20 + ohs + 40 * k
        name = obj[o:o + 8].rstrip(b'\0').decode('latin-1')
        vs, va, rs, praw, prel, pln, nrel, nln, ch = struct.unpack_from('<IIIIIIHHI', obj, o + 8)
        if not (ch & 0x20) or rs == 0 or praw == 0:
            continue
        data = bytearray(obj[praw:praw + rs])
        mask = bytearray(b'\1' * rs)
        for r in range(nrel):
            rva, si, typ = struct.unpack_from('<IIH', obj, prel + 10 * r)
            for b in range(RELOC_SIZE.get(typ, 4)):
                if rva + b < rs:
                    mask[rva + b] = 0
        yield name, bytes(data), bytes(mask), sorted(syms.get(k + 1, []))


def main():
    a = sys.argv[1:]
    pe_target.use(pe_target.program.select(a))
    tsv = None
    if '--tsv' in a:
        i = a.index('--tsv')
        tsv = a[i + 1]
        del a[i:i + 2]
    d = open(pe_target.EXE, 'rb').read()
    t = pe_target.parse(d)
    ts = t['sections'][0]
    text = d[ts['PointerToRawData']:ts['PointerToRawData'] + ts['VirtualSize']]
    base = t['optional_header']['ImageBase'] + ts['VirtualAddress']
    found = []
    for lib in a:
        nobj = nsec = nmatch = 0
        for mname, obj in members(lib):
            nobj += 1
            for sname, data, mask, syms in code_sections(obj):
                if len(data) < 16:
                    continue
                nsec += 1
                pat = b''.join(re.escape(bytes([c])) if m else b'.' for c, m in zip(data, mask))
                hits = [m.start() for m in re.finditer(pat, text, re.S)]
                if not hits:
                    continue
                nmatch += 1
                for h in hits:
                    names = [n for v, n, c in syms if c == 2] or [n for v, n, c in syms]
                    found.append((base + h, len(data), os.path.basename(lib), mname, names[0] if names else sname, len(hits)))
        print('%s: %d objects, %d code sections of 16+ bytes, %d found' % (os.path.basename(lib), nobj, nsec, nmatch))
    found.sort()
    out = open(tsv, 'w') if tsv else None
    if out:
        out.write('# va\tsize\tlibrary\tobject\tsymbol\thits\n')
    for f in found:
        line = '%08x\t%d\t%s\t%s\t%s\t%d' % f
        if out:
            out.write(line + '\n')
    if out:
        out.close()
    return found


if __name__ == '__main__':
    f = main()
    print('%d matches' % len(f))
