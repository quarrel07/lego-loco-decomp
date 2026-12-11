#!/usr/bin/env python3
"""Import libraries made at build time from the player's own game/loco.exe: a STAND-IN for the Windows import
libraries loco.exe was linked with (a Platform SDK between Visual C++ 5.0 SP3 and 6.0, 1997-98, which we don't
have; Visual C++ 5.0's own differ in every hint). Nothing this writes is ever committed: the libraries go to
build/out/implib (git-ignored).

    python3 -I tools/implib.py [--orig FILE] [--out DIR] [--tables]

For each Windows DLL in the exe's import directory (not the DirectX ones: the DirectX 6.0 SDK's ddraw.lib,
dsound.lib and dplayx.lib are the right ones and stay), one library with a member per function the exe imports,
carrying the exe's hint and name. The format is that of Visual C++ 5.0's own import libraries (long-format COFF
members, as its LIB wrote them; LINK 5.10 counts short-format import objects as a Rich header entry of their own,
"1.0", which loco.exe doesn't have): per DLL an import descriptor (__IMPORT_DESCRIPTOR_x: .idata$2 and the DLL name in
.idata$6), __NULL_IMPORT_DESCRIPTOR (.idata$3), the null thunk (\\x7fx_NULL_THUNK_DATA: .idata$5 and .idata$4),
then one member per function: the jump thunk (.text COMDAT), its IAT slot (.idata$5, __imp_ name), its lookup
entry (.idata$4) and its hint/name entry (.idata$6), the last three associated with the slot. Members sorted by
name as in Visual C++ 5.0's libraries. The library file names are Visual C++ 5.0's (LINK takes the DLL order from
the libraries' order on its command line, and the build sorts them by file name).

Late functions (hint/name entries after every DLL name in the exe: KERNEL32's C runtime imports, which the original's
LINK pulled in a second pass for LIBC.LIB) go in LATE_<name>.LIB, for the end of LINK's command line.
--tables (a layout STAND-IN): each DLL's hint/name entries in the exe's order in the
descriptor member's .idata$6, before the DLL name (the late ones in LATE_<name>.LIB's one member), each with a symbol
the function's slot and lookup entry point at; the slots' order then depends only on the order LINK meets the
__imp_ names.

The exe has no C decoration (the @N of a __stdcall name): those come from Visual C++ 5.0's library of the same
name, the names the compiled objects already use. Not carried (the exe doesn't record them): the libraries'
other exports, member time stamps, and the .debug$S records naming the tool that made the members."""
import os, re, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VC_LIB = os.path.join(ROOT, 'reference', 'msvc50sp3', 'VC', 'LIB')
# DLL (lower case) -> Visual C++ 5.0's library of the same exports
LIBS = {'advapi32.dll': 'ADVAPI32.LIB', 'comdlg32.dll': 'COMDLG32.LIB', 'gdi32.dll': 'GDI32.LIB',
        'kernel32.dll': 'KERNEL32.LIB', 'ole32.dll': 'OLE32.LIB', 'shell32.dll': 'SHELL32.LIB',
        'user32.dll': 'USER32.LIB', 'version.dll': 'VERSION.LIB', 'msvfw32.dll': 'VFW32.LIB', 'winmm.dll': 'WINMM.LIB'}

IMAGE_REL_I386_DIR32, IMAGE_REL_I386_DIR32NB = 6, 7
HINT_NAME_PREFIX = '__hint_name_'
CH_TEXT = 0x60201020      # code, COMDAT, align 2, execute/read
CH_IDATA4 = 0xC0301040    # data, COMDAT, align 4, read/write
CH_IDATA6 = 0xC0201040    # data, COMDAT, align 2
CH_IDATA2 = 0xC0100040    # align 1
CH_IDATA6_NAME = 0xC0200040
CH_NULL = 0xC0300040


def read_imports(exe):
    """-> [(dll name, [(name or None, hint or ordinal, hint/name rva or None)], dll name rva)] in the exe's import
    directory order, each DLL's functions in slot order"""
    pe = struct.unpack_from('<I', exe, 0x3c)[0]
    nsec = struct.unpack_from('<H', exe, pe + 6)[0]
    opt = pe + 24
    st = opt + struct.unpack_from('<H', exe, pe + 20)[0]
    secs = [struct.unpack_from('<8sIIII', exe, st + 40 * k) for k in range(nsec)]

    def off(rva):
        for n, vs, va, rs, rp in secs:
            if va <= rva < va + max(vs, rs):
                return rp + rva - va
        raise ValueError('rva %x outside the sections' % rva)

    def cstr(o):
        return exe[o:exe.index(b'\0', o)].decode('latin-1')
    o = off(struct.unpack_from('<I', exe, opt + 96 + 8)[0])
    out = []
    while True:
        ilt, ts, fc, name, iat = struct.unpack_from('<5I', exe, o)
        o += 20
        if not ilt and not iat:
            return out
        fs, k = [], 0
        while True:
            e = struct.unpack_from('<I', exe, off(ilt or iat) + 4 * k)[0]
            if not e:
                break
            if e & 0x80000000:
                fs.append((None, e & 0xffff, None))
            else:
                fs.append((cstr(off(e) + 2), struct.unpack_from('<H', exe, off(e))[0], e))
            k += 1
        out.append((cstr(off(name)), fs, name))


def lib_members(path):
    d = open(path, 'rb').read()
    o = 8
    while o < len(d):
        size = int(d[o + 48:o + 58].decode().strip())
        yield d[o:o + 16], d[o + 60:o + 60 + size]
        o += 60 + size + (size & 1)


def decorated(path):
    """undecorated name -> decorated C name (_Sleep@4, _wsprintfA) from a library's __imp_ symbols"""
    out = {}
    for name, body in lib_members(path):
        for s in re.findall(rb'__imp_(_?[A-Za-z0-9_?@$]+)\0', body):
            s = s.decode('latin-1')
            base = re.sub(r'^_', '', s).split('@')[0]
            out.setdefault(base, s)
    return out


def coff(sections, symbols):
    """sections: [(name, characteristics, data, [(offset, symbol index, type)])];
    symbols: [(name, value, section number, type, class, aux bytes or b'')] -> object bytes"""
    strtab = bytearray()
    hdr_end = 20 + 40 * len(sections)
    raw, sh = bytearray(), bytearray()
    pos = hdr_end
    for name, ch, data, rel in sections:
        dptr = pos if data else 0
        pos += len(data)
        rptr = pos if rel else 0
        pos += 10 * len(rel)
        sh += struct.pack('<8sIIIIIIHHI', name.encode(), 0, 0, len(data), dptr, rptr, 0, len(rel), 0, ch)
        raw += data
        for r in rel:
            raw += struct.pack('<IIH', *r)
    nsym = 0
    st = bytearray()
    for name, value, sec, typ, cls, aux in symbols:
        n = name.encode('latin-1')
        if len(n) <= 8:
            nf = n.ljust(8, b'\0')
        else:
            nf = struct.pack('<II', 0, 4 + len(strtab))
            strtab += n + b'\0'
        st += nf + struct.pack('<IhHBB', value, sec, typ, cls, len(aux) // 18) + aux
        nsym += 1 + len(aux) // 18
    head = struct.pack('<HHIIIHH', 0x14c, len(sections), 0, hdr_end + len(raw), nsym, 0, 0)
    return bytes(head + sh + raw + st + struct.pack('<I', 4 + len(strtab)) + strtab)


def secaux(length, nrel, number=0, sel=0):
    return struct.pack('<IHHIHBxxx', length, nrel, 0, 0, number, sel)


def hint_name(name, hint):
    hn = struct.pack('<H', hint) + name.encode() + b'\0'
    return hn + b'\0' * (len(hn) & 1)


def c_name(dll, name, hint, deco):
    if name is None:
        raise SystemExit('implib: %s imports by ordinal (%d): not supported' % (dll, hint))
    sym = deco.get(name)
    if not sym:
        raise SystemExit('implib: no C name for %s %s (not in Visual C++ 5.0\'s library)' % (dll, name))
    return sym


def table(entries, deco, dll):
    """the .idata$6 bytes and symbols of a hint/name table: entries [(name, hint, rva)] in the exe's order"""
    data, syms = bytearray(), []
    for name, hint, rva in entries:
        syms.append((HINT_NAME_PREFIX + c_name(dll, name, hint, deco), len(data)))
        data += hint_name(name, hint)
    return bytes(data), syms


def members_for(dll, funcs, deco, late=(), tables=False):
    """-> ([(member bytes, [public names])] for one DLL, the late member or None)

    tables=False: Visual C++ 5.0's layout, each function's hint/name entry in its own member (LINK lays the entries
    out in the order it pulls the members). tables=True (a layout STAND-IN): the hint/name entries in the exe's order
    in the descriptor member's .idata$6, before the DLL name, each with a symbol (HINT_NAME_PREFIX + C name) that the
    function member's slot and lookup entry point at, and the late functions' entries (`late`: names) in a member of
    their own; the slots' order then depends only on the order LINK meets the __imp_ names."""
    mod = os.path.splitext(dll)[0]
    desc, nullthunk = '__IMPORT_DESCRIPTOR_' + mod, '\x7f' + mod + '_NULL_THUNK_DATA'
    dname = dll.encode() + b'\0'
    dname += b'\0' * (len(dname) & 1)
    hn_data, hn_syms = b'', []
    if tables:
        hn_data, hn_syms = table(sorted((f for f in funcs if f[0] not in late), key=lambda f: f[2]), deco, dll)
    # symbols: 0 descriptor, 1 .idata$2, 2 .idata$6, 3 .idata$4, 4 .idata$5, 5 __NULL_IMPORT_DESCRIPTOR, 6 null thunk,
    # 7 the DLL name (tables only), then the hint/name entries
    syms = [(desc, 0, 1, 0, 2, b''), ('.idata$2', 0xC0000040, 1, 0, 0x68, b''), ('.idata$6', 0, 2, 0, 3, b''),
            ('.idata$4', 0xC0000040, 0, 0, 0x68, b''), ('.idata$5', 0xC0000040, 0, 0, 0x68, b''),
            ('__NULL_IMPORT_DESCRIPTOR', 0, 0, 0, 2, b''), (nullthunk, 0, 0, 0, 2, b'')]
    if tables:
        syms += [('$dllname', len(hn_data), 2, 0, 3, b'')] + [(n, off, 2, 0, 2, b'') for n, off in hn_syms]
    out = [(coff([('.idata$2', CH_IDATA2, bytes(20), [(12, 7 if tables else 2, IMAGE_REL_I386_DIR32NB),
                                                       (0, 3, IMAGE_REL_I386_DIR32NB), (16, 4, IMAGE_REL_I386_DIR32NB)]),
                  ('.idata$6', CH_IDATA6_NAME, hn_data + dname, [])], syms), [desc] + [n for n, off in hn_syms]),
           (coff([('.idata$3', CH_IDATA2, bytes(20), [])], [('__NULL_IMPORT_DESCRIPTOR', 0, 1, 0, 2, b'')]),
            ['__NULL_IMPORT_DESCRIPTOR']),
           (coff([('.idata$5', CH_NULL, bytes(4), []), ('.idata$4', CH_NULL, bytes(4), [])],
                 [(nullthunk, 0, 1, 0, 2, b'')]), [nullthunk])]
    late_member = None
    if tables and late:
        data, ls = table(sorted((f for f in funcs if f[0] in late), key=lambda f: f[2]), deco, dll)
        late_member = (coff([('.idata$6', CH_IDATA6_NAME, data, [])], [(n, off, 1, 0, 2, b'') for n, off in ls]),
                       [n for n, off in ls])
    fm = []
    for name, hint, rva in funcs:
        sym = c_name(dll, name, hint, deco)
        if tables:
            # symbols: 0 .text (+aux), 2 thunk, 3 .idata$5 (+aux), 5 __imp_, 6 .idata$4 (+aux), 8 descriptor, 9 entry
            obj = coff([('.text', CH_TEXT, b'\xff\x25\0\0\0\0', [(2, 5, IMAGE_REL_I386_DIR32)]),
                        ('.idata$5', CH_IDATA4, bytes(4), [(0, 9, IMAGE_REL_I386_DIR32NB)]),
                        ('.idata$4', CH_IDATA4, bytes(4), [(0, 9, IMAGE_REL_I386_DIR32NB)])],
                       [('.text', 0, 1, 0, 3, secaux(6, 1, 0, 1)), (sym, 0, 1, 0x20, 2, b''),
                        ('.idata$5', 0, 2, 0, 3, secaux(4, 1, 0, 1)), ('__imp_' + sym, 0, 2, 0, 2, b''),
                        ('.idata$4', 0, 3, 0, 3, secaux(4, 1, 2, 5)), (desc, 0, 0, 0, 2, b''),
                        (HINT_NAME_PREFIX + sym, 0, 0, 0, 2, b'')])
        else:
            hn = hint_name(name, hint)
            # symbols: 0 .text (+aux), 2 thunk, 3 .idata$5 (+aux), 5 __imp_, 6 .idata$4 (+aux), 8 .idata$6 (+aux), 10 descriptor
            obj = coff([('.text', CH_TEXT, b'\xff\x25\0\0\0\0', [(2, 5, IMAGE_REL_I386_DIR32)]),
                        ('.idata$5', CH_IDATA4, bytes(4), [(0, 8, IMAGE_REL_I386_DIR32NB)]),
                        ('.idata$4', CH_IDATA4, bytes(4), [(0, 8, IMAGE_REL_I386_DIR32NB)]),
                        ('.idata$6', CH_IDATA6, hn, [])],
                       [('.text', 0, 1, 0, 3, secaux(6, 1, 0, 1)), (sym, 0, 1, 0x20, 2, b''),
                        ('.idata$5', 0, 2, 0, 3, secaux(4, 1, 0, 1)), ('__imp_' + sym, 0, 2, 0, 2, b''),
                        ('.idata$4', 0, 3, 0, 3, secaux(4, 1, 2, 5)), ('.idata$6', 0, 4, 0, 3, secaux(len(hn), 0, 2, 5)),
                        (desc, 0, 0, 0, 2, b'')])
        fm.append((sym, obj, [sym, '__imp_' + sym]))
    out += [(obj, pub) for sym, obj, pub in sorted(fm)]
    return out, late_member


def archive(member_name, members):
    """an import library: both linker members, then the members (all named member_name)"""
    def header(name, size):
        return b'%-16s%-12d%-6s%-6s%-8s%-10d`\n' % (name, 0, b'', b'', b'0', size)
    syms = [(n, k) for k, (obj, pub) in enumerate(members) for n in pub]
    names1 = b''.join(n.encode('latin-1') + b'\0' for n, k in syms)
    srt = sorted(syms, key=lambda s: s[0].encode('latin-1'))
    names2 = b''.join(n.encode('latin-1') + b'\0' for n, k in srt)
    size1 = 4 + 4 * len(syms) + len(names1)
    size2 = 4 + 4 * len(members) + 4 + 2 * len(syms) + len(names2)
    pos = 8 + 60 + size1 + (size1 & 1) + 60 + size2 + (size2 & 1)
    offs = []
    for obj, pub in members:
        offs.append(pos)
        pos += 60 + len(obj) + (len(obj) & 1)
    first = struct.pack('>I', len(syms)) + b''.join(struct.pack('>I', offs[k]) for n, k in syms) + names1
    second = (struct.pack('<I', len(members)) + b''.join(struct.pack('<I', x) for x in offs) +
              struct.pack('<I', len(srt)) + b''.join(struct.pack('<H', k + 1) for n, k in srt) + names2)
    out = bytearray(b'!<arch>\n')
    for name, body in ((b'/', first), (b'/', second)) + tuple((member_name, obj) for obj, pub in members):
        out += header(name, len(body)) + body + (b'\n' if len(body) & 1 else b'')
    return bytes(out)


def make(orig, outdir, split=False):
    """writes the libraries; -> ({library file name: path}, [paths of the late libraries])

    Late functions: those whose hint/name entries the exe has after every DLL name (KERNEL32's C runtime imports in
    loco.exe). LINK lays the hint/name entries out in the order it pulls the members, and the original pulled these in
    a second pass over the libraries, for the C runtime's objects (LIBC.LIB, searched last). They go in a library of
    their own, LATE_<name>, to be put after all the others on the command line: a layout stand-in for that pass."""
    exe = open(orig, 'rb').read()
    os.makedirs(outdir, exist_ok=True)
    made, late = {}, []
    imports = read_imports(exe)
    last_name = max(name for dll, funcs, name in imports)

    def write(path, data):
        if not os.path.exists(path) or open(path, 'rb').read() != data:
            open(path, 'wb').write(data)
    for dll, funcs, name in imports:
        lib = LIBS.get(dll.lower())
        if not lib:
            continue   # the DirectX DLLs: the SDK's libraries
        deco = decorated(os.path.join(VC_LIB, lib))
        early = [f for f in funcs if not (f[2] and f[2] > last_name)]
        lt = [f for f in funcs if f[2] and f[2] > last_name]
        path = os.path.join(outdir, lib)
        if split:
            mem, lm = members_for(dll, funcs, deco, {f[0] for f in lt}, tables=True)
            lt_mem = [lm] if lm else []
        else:
            mem = members_for(dll, early, deco)[0]
            # only the functions: the descriptor and the null thunk come from the first library
            lt_mem = members_for(dll, lt, deco)[0][3:] if lt else []
        write(path, archive(dll.encode() + b'/', mem))
        made[lib] = path
        if lt_mem:
            path = os.path.join(outdir, 'LATE_' + lib)
            write(path, archive(dll.encode() + b'/', lt_mem))
            late.append(path)
    missing = sorted(set(LIBS.values()) - set(made))
    if missing:
        raise SystemExit('implib: the exe imports nothing from %s' % ', '.join(missing))
    return made, late


def main(argv):
    orig = os.path.join(ROOT, 'game', 'loco.exe')
    out = os.path.join(ROOT, 'build', 'out', 'implib')
    if '--orig' in argv:
        orig = argv[argv.index('--orig') + 1]
    if '--out' in argv:
        out = argv[argv.index('--out') + 1]
    made, late = make(orig, out, split='--tables' in argv)
    print('implib: %d import libraries (%d late) made from %s into %s (a stand-in for the missing Platform SDK '
          'libraries)' % (len(made), len(late), os.path.relpath(orig, ROOT), os.path.relpath(out, ROOT)))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
