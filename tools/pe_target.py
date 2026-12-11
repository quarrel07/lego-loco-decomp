#!/usr/bin/env python3
"""Reads game/loco.exe and records the target: config/target.json.

Usage: python3 tools/pe_target.py [--program scr] [--check] [exe]
  --program scr  the screensaver (game/LEGO LOCO.scr): config/scr/target.json (tools/program.py)
  (no flag)  check the SHA-1, then write config/target.json
  --check    compare the exe with the committed config/target.json, field by field;
             exit 1 on the first difference (no files written)
Python 3 standard library only. Records addresses, sizes, names and counts, no game bytes.
"""
import hashlib, json, os, struct, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import program


def use(prog):
    """point EXE, SHA1, SIZE and JSON at one program's files (tools/program.py)"""
    global PROG, EXE, SHA1, SIZE, JSON
    PROG = prog
    EXE = os.path.join(ROOT, prog['exe'])
    SHA1, SIZE = prog['sha1'], prog['size']
    JSON = os.path.join(ROOT, prog['config'], 'target.json')


use(program.select())

OPT_FIELDS = ('Magic MajorLinkerVersion MinorLinkerVersion SizeOfCode SizeOfInitializedData '
              'SizeOfUninitializedData AddressOfEntryPoint BaseOfCode BaseOfData ImageBase SectionAlignment '
              'FileAlignment MajorOperatingSystemVersion MinorOperatingSystemVersion MajorImageVersion '
              'MinorImageVersion MajorSubsystemVersion MinorSubsystemVersion Win32VersionValue SizeOfImage '
              'SizeOfHeaders CheckSum Subsystem DllCharacteristics SizeOfStackReserve SizeOfStackCommit '
              'SizeOfHeapReserve SizeOfHeapCommit LoaderFlags NumberOfRvaAndSizes').split()
DIR_NAMES = ['export', 'import', 'resource', 'exception', 'security', 'basereloc', 'debug', 'copyright',
             'globalptr', 'tls', 'load_config', 'bound_import', 'iat', 'delay_import', 'com', 'reserved']
RT = {1: 'CURSOR', 2: 'BITMAP', 3: 'ICON', 4: 'MENU', 5: 'DIALOG', 6: 'STRING', 7: 'FONTDIR', 8: 'FONT',
      9: 'ACCELERATOR', 10: 'RCDATA', 11: 'MESSAGETABLE', 12: 'GROUP_CURSOR', 14: 'GROUP_ICON',
      16: 'VERSION', 24: 'MANIFEST'}


def u16(d, o): return struct.unpack_from('<H', d, o)[0]
def u32(d, o): return struct.unpack_from('<I', d, o)[0]


def cstr(d, o):
    e = d.index(b'\0', o)
    return d[o:e].decode('latin-1')


def parse(d):
    """Everything the target record and the byte map need, from the file's own structures."""
    t = {'size': len(d), 'sha1': hashlib.sha1(d).hexdigest()}
    e_lfanew = u32(d, 0x3c)
    t['dos'] = {'e_magic': d[0:2].decode(), 'e_cblp': u16(d, 2), 'e_cp': u16(d, 4), 'e_lfanew': e_lfanew}
    # Rich header: 'DanS' ^ key ... 'Rich' key, between the DOS stub and the PE header
    ri = d.find(b'Rich', 0x40, e_lfanew)
    key = u32(d, ri + 4)
    s = ri - 4
    while u32(d, s) ^ key != 0x536e6144:  # 'DanS'
        s -= 4
    ents = []
    for o in range(s + 16, ri, 8):
        comp, cnt = u32(d, o) ^ key, u32(d, o + 4) ^ key
        ents.append({'prodid': comp >> 16, 'build': comp & 0xffff, 'count': cnt})
    # checksum the way the linker makes it (Rich key = sum over DOS header without e_lfanew, + rol(compid, count))
    ck = s
    for i in range(s):
        if 0x3c <= i < 0x40:
            continue
        ck = (ck + ((d[i] << (i % 32)) | (d[i] >> (32 - i % 32)))) & 0xffffffff
    for en in ents:
        comp = (en['prodid'] << 16) | en['build']
        r = en['count'] % 32
        ck = (ck + (((comp << r) | (comp >> (32 - r))) & 0xffffffff if r else comp)) & 0xffffffff
    t['rich'] = {'start': s, 'end': ri + 8, 'key': '%08x' % key, 'key_recomputed': '%08x' % ck,
                 'entries': ents}
    t['dos_stub'] = {'start': 0x40, 'end': s}
    # PE header
    pe = e_lfanew
    mach, nsec, ts, psym, nsym, osz, chars = struct.unpack_from('<HHIIIHH', d, pe + 4)
    t['file_header'] = {'offset': pe, 'Machine': mach, 'NumberOfSections': nsec, 'TimeDateStamp': ts,
                        'TimeDateStamp_utc': time.strftime('%Y-%m-%d %H:%M:%S', time.gmtime(ts)),
                        'PointerToSymbolTable': psym, 'NumberOfSymbols': nsym,
                        'SizeOfOptionalHeader': osz, 'Characteristics': chars}
    oh = pe + 24
    vals = struct.unpack_from('<HBBIIIIIIIIIHHHHHHIIIIHHIIIIII', d, oh)
    t['optional_header'] = dict(zip(OPT_FIELDS, vals))
    t['optional_header']['offset'] = oh
    ib = t['optional_header']['ImageBase']
    dirs = []
    for i in range(t['optional_header']['NumberOfRvaAndSizes']):
        rva, sz = struct.unpack_from('<II', d, oh + 96 + 8 * i)
        dirs.append({'name': DIR_NAMES[i], 'rva': rva, 'size': sz})
    t['data_directories'] = dirs
    so = oh + osz
    secs = []
    for i in range(nsec):
        o = so + 40 * i
        nm = d[o:o + 8].rstrip(b'\0').decode()
        vs, va, rs, rp, prel, pln, nrel, nln, ch = struct.unpack_from('<IIIIIIHHI', d, o + 8)
        secs.append({'name': nm, 'VirtualSize': vs, 'VirtualAddress': va, 'SizeOfRawData': rs,
                     'PointerToRawData': rp, 'PointerToRelocations': prel, 'PointerToLinenumbers': pln,
                     'NumberOfRelocations': nrel, 'NumberOfLinenumbers': nln, 'Characteristics': ch})
    t['sections'] = secs
    t['section_table'] = {'start': so, 'end': so + 40 * nsec}

    def off(rva):
        for sc in secs:
            if sc['VirtualAddress'] <= rva < sc['VirtualAddress'] + max(sc['VirtualSize'], sc['SizeOfRawData']):
                return rva - sc['VirtualAddress'] + sc['PointerToRawData']
        raise ValueError('rva %x outside sections' % rva)
    t['_off'] = off

    # imports
    imp = dirs[1]
    o = off(imp['rva'])
    dlls = []
    while True:
        ilt, its, fwd, name, iat = struct.unpack_from('<IIIII', d, o)
        if not (ilt or name or iat):
            break
        ent = {'name': cstr(d, off(name)), 'name_rva': name, 'ilt_rva': ilt, 'iat_rva': iat,
               'TimeDateStamp': its, 'ForwarderChain': fwd, 'functions': []}
        k = 0
        while True:
            v = u32(d, off(ilt) + 4 * k)
            if v == 0:
                break
            if v & 0x80000000:
                ent['functions'].append({'slot_va': ib + iat + 4 * k, 'ordinal': v & 0xffff})
            else:
                ent['functions'].append({'slot_va': ib + iat + 4 * k, 'hint': u16(d, off(v)),
                                         'name': cstr(d, off(v) + 2), 'hintname_rva': v})
            if u32(d, off(iat) + 4 * k) != v:
                ent['iat_differs_from_ilt'] = True
            k += 1
        dlls.append(ent)
        o += 20
    t['imports'] = {'directory_rva': imp['rva'], 'directory_size': imp['size'], 'dlls': dlls,
                    'iat_rva': dirs[12]['rva'], 'iat_size': dirs[12]['size']}

    # resources
    rs = dirs[2]['rva']
    rbase = off(rs)
    res, rdirs, rnames, rdes = [], [], [], []

    def rname(v):
        if v & 0x80000000:
            p = rbase + (v & 0x7fffffff)
            n = u16(d, p)
            rnames.append((p, 2 + 2 * n))
            return d[p + 2:p + 2 + 2 * n].decode('utf-16-le')
        return v

    def walk(o, path):
        nn, ni = u16(d, o + 12), u16(d, o + 14)
        rdirs.append((o, 16 + 8 * (nn + ni)))
        for i in range(nn + ni):
            nv, ov = struct.unpack_from('<II', d, o + 16 + 8 * i)
            p = path + [rname(nv)]
            if ov & 0x80000000:
                walk(rbase + (ov & 0x7fffffff), p)
            else:
                de = rbase + ov
                rdes.append((de, 16))
                drva, dsz, cp, _ = struct.unpack_from('<IIII', d, de)
                typ = RT.get(p[0], p[0]) if isinstance(p[0], int) else p[0]
                res.append({'type': typ, 'name': p[1], 'lang': p[2], 'rva': drva, 'size': dsz,
                            'codepage': cp, 'offset': off(drva)})
    walk(rbase, [])
    t['resources'] = res
    t['_rsrc_struct'] = {'dirs': rdirs, 'names': rnames, 'data_entries': rdes}
    t['relocations'] = {'basereloc_dir': dirs[5], 'relocs_stripped': bool(chars & 1),
                        'reloc_section': any(sc['name'] == '.reloc' for sc in secs)}
    return t


def public(t):
    return {k: v for k, v in t.items() if not k.startswith('_')}


def hexs(v): return '0x%x' % v


def main():
    args = sys.argv[1:]
    use(program.select(args))
    check = '--check' in args
    args = [a for a in args if a != '--check']
    path = args[0] if args else EXE
    d = open(path, 'rb').read()
    t = parse(d)
    if check:
        ref = json.load(open(JSON))
        cur = json.loads(json.dumps(public(t)))

        def cmp(a, b, p):
            if type(a) != type(b):
                return p
            if isinstance(a, dict):
                for k in sorted(set(a) | set(b)):
                    if k not in a or k not in b:
                        return p + '.' + k
                    r = cmp(a[k], b[k], p + '.' + k)
                    if r:
                        return r
            elif isinstance(a, list):
                if len(a) != len(b):
                    return p + ' (length %d, expected %d)' % (len(b), len(a))
                for i, (x, y) in enumerate(zip(a, b)):
                    r = cmp(x, y, '%s[%d]' % (p, i))
                    if r:
                        return r
            elif a != b:
                return p
            return None
        r = cmp(ref, cur, 'target')
        if r:
            print('DIFFERS at', r)
            sys.exit(1)
        print('same as %s' % os.path.relpath(JSON, ROOT))
        return
    if t['sha1'] != SHA1 or t['size'] != SIZE:
        print('wrong exe: SHA-1 %s, %d bytes (expected %s, %d)' % (t['sha1'], t['size'], SHA1, SIZE))
        sys.exit(1)
    os.makedirs(os.path.dirname(JSON), exist_ok=True)
    with open(JSON, 'w') as f:
        json.dump(public(t), f, indent=1)
        f.write('\n')
    print('wrote %s' % os.path.relpath(JSON, ROOT))


if __name__ == '__main__':
    main()
