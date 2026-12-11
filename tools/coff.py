#!/usr/bin/env python3
"""Reading and writing the file formats of the build: a PE file's sections (orig_reader), COFF objects (write_coff,
coff_symbols), libraries (lib_symbols) and the resources as a .res file (write_res)."""
import struct

IMAGE_BASE = 0x400000
ALIGN = {1: 0x00100000, 2: 0x00200000, 4: 0x00300000, 8: 0x00400000, 16: 0x00500000}


def coff_symbols(path):
    """(defined external names, undefined external names) of a COFF object"""
    d = open(path, 'rb').read()
    machine, nsec, _, symptr, nsym = struct.unpack_from('<HHIII', d, 0)
    strtab = symptr + 18 * nsym
    defined, undefined = set(), set()
    i = 0
    while i < nsym:
        o = symptr + 18 * i
        raw = d[o:o + 8]
        if raw[:4] == b'\0\0\0\0':
            so = strtab + struct.unpack_from('<I', raw, 4)[0]
            name = d[so:d.index(b'\0', so)].decode('latin-1')
        else:
            name = raw.rstrip(b'\0').decode('latin-1')
        value, secnum, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        if cls == 2:   # external
            if secnum == 0 and value == 0:
                undefined.add(name)
            else:
                defined.add(name)   # a section, or a COMMON (section 0, value = size)
        i += 1 + naux
    return defined, undefined


def lib_symbols(path):
    """every public symbol of a .LIB (its first linker member)"""
    d = open(path, 'rb').read()
    if d[:8] != b'!<arch>\n':
        raise ValueError('%s is not a library' % path)
    o = 8
    name = d[o:o + 16]
    size = int(d[o + 48:o + 58].decode().strip())
    if name.rstrip() != b'/':
        raise ValueError('%s has no linker member' % path)
    m = d[o + 60:o + 60 + size]
    n = struct.unpack_from('>I', m, 0)[0]
    names = m[4 + 4 * n:].split(b'\0')[:n]
    return {x.decode('latin-1') for x in names}


def orig_reader(exe):
    pe = struct.unpack_from('<I', exe, 0x3c)[0]
    nsec = struct.unpack_from('<H', exe, pe + 6)[0]
    st = pe + 24 + struct.unpack_from('<H', exe, pe + 20)[0]
    secs = []
    for i in range(nsec):
        name, vs, va, rs, rp = struct.unpack_from('<8sIIII', exe, st + 40 * i)
        secs.append((name.rstrip(b'\0').decode(), IMAGE_BASE + va, vs, rp, rs))

    def at(va, n):
        for name, sva, vs, rp, rs in secs:
            if sva <= va and va + n <= sva + max(vs, rs):
                o = va - sva
                b = exe[rp + o:rp + min(o + n, rs)] if o < rs else b''
                return b + b'\0' * (n - len(b))
        raise KeyError('%08x' % va)
    return secs, at


# ---- writing a COFF object ----

def write_coff(path, sections, undefined, weak, absolute=()):
    """sections: [dict(name, ch, data or bss size, comdat=(symbol, selection) or None, syms=[(name, offset, is_func)])];
    undefined: names; weak: {alias: target}"""
    strtab = bytearray(b'\0\0\0\0')

    def sname(n):
        b = n.encode('latin-1')
        if len(b) <= 8:
            return b.ljust(8, b'\0')
        o = len(strtab)
        strtab.extend(b + b'\0')
        return b'\0\0\0\0' + struct.pack('<I', o)

    symtab = []   # 18-byte records
    index = {}

    def add(name, value, sec, typ, cls, aux=b''):
        index.setdefault(name, len(symtab))
        symtab.append(sname(name) + struct.pack('<IhHBB', value, sec, typ, cls, 1 if aux else 0))
        if aux:
            symtab.append(aux.ljust(18, b'\0'))

    nsec = len(sections)
    hdr_end = 20 + 40 * nsec
    raw = bytearray()
    sechdr = bytearray()
    for i, s in enumerate(sections, 1):
        bss = s.get('bss')
        size = bss if bss is not None else len(s['data'])
        ptr = 0 if bss is not None else hdr_end + len(raw)
        if bss is None:
            raw.extend(s['data'])
        sechdr += s['name'].encode().ljust(8, b'\0') + struct.pack('<IIIIIIHHI', 0, 0, size, ptr, 0, 0, 0, 0, s['ch'])
        sel = s['comdat'][1] if s.get('comdat') else 0
        add(s['name'], 0, i, 0, 3, struct.pack('<IHHIHB', size, 0, 0, 0, 0, sel))
        if s.get('comdat'):
            add(s['comdat'][0], 0, i, 0x20 if s['name'].startswith('.text') else 0, 2)
        for n, off, fn in s.get('syms', []):
            if s.get('comdat') and n == s['comdat'][0]:
                continue
            add(n, off, i, 0x20 if fn else 0, 2)
    for n, v in absolute:
        add(n, v, -1, 0, 2)
    for n in list(undefined) + sorted(set(weak.values()) - set(undefined)):
        if n not in index:
            add(n, 0, 0, 0, 2)
    for a, t in sorted(weak.items()):
        add(a, 0, 0, 0, 105, struct.pack('<II', index[t], 3))   # IMAGE_WEAK_EXTERN_SEARCH_ALIAS
    symptr = hdr_end + len(raw)
    struct.pack_into('<I', strtab, 0, len(strtab))
    out = struct.pack('<HHIIIHH', 0x14c, nsec, 0, symptr, len(symtab), 0, 0) + bytes(sechdr) + bytes(raw) + b''.join(symtab) + bytes(strtab)
    open(path, 'wb').write(out)


# ---- the resources as a .res file ----

def write_res(exe, at, path):
    """orig's resource tree as a 32-bit .res, in the order of the resources' data"""
    pe = struct.unpack_from('<I', exe, 0x3c)[0]
    rva, size = struct.unpack_from('<II', exe, pe + 24 + 96 + 8 * 2)
    base = IMAGE_BASE + rva
    tree = at(base, size)

    def entries(off):
        nn, ni = struct.unpack_from('<HH', tree, off + 12)
        for k in range(nn + ni):
            name, ptr = struct.unpack_from('<II', tree, off + 16 + 8 * k)
            if name & 0x80000000:
                o = name & 0x7fffffff
                ln = struct.unpack_from('<H', tree, o)[0]
                key = tree[o + 2:o + 2 + 2 * ln].decode('utf-16-le')
            else:
                key = name
            yield key, ptr

    items = []
    for t, p1 in entries(0):
        for n, p2 in entries(p1 & 0x7fffffff):
            for lang, p3 in entries(p2 & 0x7fffffff):
                drva, dsize, cp, _ = struct.unpack_from('<IIII', tree, p3)
                items.append((drva, t, n, lang, at(IMAGE_BASE + drva, dsize)))
    items.sort()

    def idname(k):
        return struct.pack('<HH', 0xffff, k) if isinstance(k, int) else (k.upper() if False else k).encode('utf-16-le') + b'\0\0'
    out = bytearray(struct.pack('<IIHHHHIHHII', 0, 32, 0xffff, 0, 0xffff, 0, 0, 0, 0, 0, 0))
    for drva, t, n, lang, data in items:
        h = idname(t) + idname(n)
        if len(h) % 4:
            h += b'\0\0'
        # DataVersion, MemoryFlags (moveable, pure, discardable as RC writes for most), LanguageId, Version, Characteristics
        flags = 0x1030 if t not in (5,) else 0x1030
        h += struct.pack('<IHHII', 0, flags, lang, 0, 0)
        out += struct.pack('<II', len(data), 8 + len(h)) + h + data
        while len(out) % 4:
            out += b'\0'
    open(path, 'wb').write(out)
    return len(items)
