"""A minimal PE32 reader: headers, sections, imports, relocations.

Only what a 32-bit Windows executable needs to be loaded and translated.
"""
import struct
import sys


class Section:
    def __init__(self, name, va, vsize, raw_off, raw_size, flags):
        self.name, self.va, self.vsize = name, va, vsize
        self.raw_off, self.raw_size, self.flags = raw_off, raw_size, flags

    @property
    def executable(self):
        return bool(self.flags & 0x20000000)

    def __repr__(self):
        return f"{self.name:8} va={self.va:08x} vsize={self.vsize:08x} raw={self.raw_size:08x} flags={self.flags:08x}"


class PE:
    def __init__(self, path):
        self.path = path
        self.data = open(path, "rb").read()
        d = self.data
        if d[:2] != b"MZ":
            raise ValueError("not an MZ file")
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        if d[pe:pe + 4] != b"PE\0\0":
            raise ValueError("not a PE file")
        machine, nsec, _, _, _, opt_size, chars = struct.unpack_from("<HHIIIHH", d, pe + 4)
        if machine != 0x14C:
            raise ValueError("not i386")
        opt = pe + 24
        if struct.unpack_from("<H", d, opt)[0] != 0x10B:
            raise ValueError("not PE32")
        self.entry_rva = struct.unpack_from("<I", d, opt + 16)[0]
        self.image_base = struct.unpack_from("<I", d, opt + 28)[0]
        self.size_of_image = struct.unpack_from("<I", d, opt + 56)[0]
        self.size_of_headers = struct.unpack_from("<I", d, opt + 60)[0]
        self.subsystem = struct.unpack_from("<H", d, opt + 68)[0]
        self.stack_reserve = struct.unpack_from("<I", d, opt + 72)[0]
        ndirs = struct.unpack_from("<I", d, opt + 92)[0]
        self.dirs = [struct.unpack_from("<II", d, opt + 96 + 8 * i) for i in range(ndirs)]
        sec = opt + opt_size
        self.sections = []
        for i in range(nsec):
            name = d[sec + 40 * i:sec + 40 * i + 8].rstrip(b"\0").decode("latin-1")
            vsize, va, raw_size, raw_off = struct.unpack_from("<IIII", d, sec + 40 * i + 8)
            flags = struct.unpack_from("<I", d, sec + 40 * i + 36)[0]
            self.sections.append(Section(name, va, vsize, raw_off, raw_size, flags))
        self.imports = self._imports()
        self.relocs = self._relocs()

    @property
    def entry(self):
        return self.image_base + self.entry_rva

    def rva_to_off(self, rva):
        for s in self.sections:
            if s.va <= rva < s.va + max(s.vsize, s.raw_size):
                off = rva - s.va
                return s.raw_off + off if off < s.raw_size else None
        return rva if rva < self.size_of_headers else None

    def read(self, rva, n):
        off = self.rva_to_off(rva)
        return self.data[off:off + n] if off is not None else b"\0" * n

    def u32(self, rva):
        return struct.unpack("<I", self.read(rva, 4))[0]

    def cstr(self, rva):
        off = self.rva_to_off(rva)
        end = self.data.index(b"\0", off)
        return self.data[off:end].decode("latin-1")

    def _imports(self):
        """[(dll, name-or-#ordinal, iat_va)]"""
        rva, size = self.dirs[1] if len(self.dirs) > 1 else (0, 0)
        out = []
        while rva and size:
            ilt, _, _, name_rva, iat = struct.unpack("<IIIII", self.read(rva, 20))
            if not name_rva:
                break
            dll = self.cstr(name_rva).lower()
            thunk = ilt or iat
            i = 0
            while True:
                v = self.u32(thunk + 4 * i)
                if not v:
                    break
                sym = f"#{v & 0xFFFF}" if v & 0x80000000 else self.cstr(v + 2)
                out.append((dll, sym, self.image_base + iat + 4 * i))
                i += 1
            rva += 20
        return out

    def _relocs(self):
        """Virtual addresses of every HIGHLOW fixup."""
        rva, size = self.dirs[5] if len(self.dirs) > 5 else (0, 0)
        out, end = [], rva + size
        while rva and rva < end:
            page, block = struct.unpack("<II", self.read(rva, 8))
            if block < 8:
                break
            for i in range((block - 8) // 2):
                e = struct.unpack("<H", self.read(rva + 8 + 2 * i, 2))[0]
                if e >> 12 == 3:
                    out.append(self.image_base + page + (e & 0xFFF))
            rva += block
        return out


if __name__ == "__main__":
    p = PE(sys.argv[1])
    print(f"base={p.image_base:08x} entry={p.entry:08x} image={p.size_of_image:08x} "
          f"subsystem={p.subsystem} relocs={len(p.relocs)}")
    for s in p.sections:
        print(" ", s)
    by_dll = {}
    for dll, sym, _ in p.imports:
        by_dll.setdefault(dll, []).append(sym)
    for dll, syms in by_dll.items():
        print(f"{dll} ({len(syms)}): {' '.join(syms)}")
