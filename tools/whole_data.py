#!/usr/bin/env python3
"""The game's data inside the game's own objects, for the whole-exe link.

    inject(objs, exe_bytes, names, ranges) -> report dict          (tools/plain_link.py --whole calls it)

The plain link took the game's data from one extra object holding a copy of the exe's whole .rdata and .data. That
gives every function its address but not the file: the libraries bring their own data, and the compiler writes
some data itself (vtables, type descriptors), so the data stood twice and none of it at its original address.

Here the data is copied from the player's own game/loco.exe at build time (game data is never in the repo) INTO
the compiled game objects, as extra sections between the ones the compiler wrote, so that LINK's own rule (objects
in command-line order, each object's sections in order) puts every byte at its original address:

1. Where the compiler's own data stands in the original is read from the code: each matched function's
   relocations name a symbol, and the original's bytes at that place hold its address. The same goes on through
   the EH handlers and tables. Nothing is assumed about names.
2. Per data section of the exe, the game's part (config/whole_data.tsv: from the section's first game byte to the
   first library byte) is cut at the compiler-made items. Each run of bytes between two of them becomes one new
   section (1-byte aligned, the exe's bytes, no relocations) placed right after the item it follows, in that
   item's object; a run before the first item goes in front of it. With no item at all (.bss) the run goes into the
   first game object. WHICH OBJECT a run belongs to is not known (ten borders in .data are proven
   only): the choice here is a stand-in of the "file border without evidence" kind, listed in INFERRED.md.
   The compiler's own sections are not touched.
3. Every data name the objects use (`g_<addr>_<type>`, `a_<addr>`) is defined at its place in the section that
   carries its address, in that section's object.

Addresses and sizes only; the bytes come from the exe when the build runs."""
import os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

KIND = {".rdata": 0x40000040, ".data": 0xC0000040, ".bss": 0xC0000080}


def align_flag(a):
    """a run's section alignment: 4 bytes, the compiler's own for plain data, or less where the run's original
    address is odd. Not more: LINK starts a section's part at the largest alignment found in it, and the
    original's read-only data starts at an address that is a multiple of 8 only (004773e8)."""
    return 0x00300000 if a % 4 == 0 else 0x00200000 if a % 2 == 0 else 0x00100000


class Coff:
    """A COFF object that can be changed and written again: sections added, symbols added or defined."""

    def __init__(self, d):
        (self.machine, nsec, self.time, symp, nsym, opt, self.flags) = struct.unpack_from("<HHIIIHH", d, 0)
        assert opt == 0
        self.secs = []
        for i in range(nsec):
            nm, vs, va, rs, rp, relp, lp, nrel, nline, ch = struct.unpack_from("<8sIIIIIIHHI", d, 20 + 40 * i)
            assert nline == 0, "line numbers"
            data = None if ch & 0x80 or rp == 0 else bytes(d[rp:rp + rs])
            rel = [struct.unpack_from("<IIH", d, relp + 10 * k) for k in range(nrel)]
            self.secs.append(dict(name=nm, vs=vs, va=va, size=rs, data=data, rel=rel, ch=ch))
        self.syms = [bytearray(d[symp + 18 * i:symp + 18 * i + 18]) for i in range(nsym)]
        strt = symp + 18 * nsym
        self.strs = bytearray(d[strt:strt + struct.unpack_from("<I", d, strt)[0]])
        assert strt + len(self.strs) == len(d), "string table is not the end of the object"
        self.primary = []          # indexes of the symbols that are not aux records
        i = 0
        while i < nsym:
            self.primary.append(i)
            i += 1 + self.syms[i][17]
        self.by_name = {self.name(i): i for i in self.primary if self.sym(i)[3] == 2}

    def name(self, i):
        raw = bytes(self.syms[i][:8])
        if raw[:4] == b"\0\0\0\0":
            o = struct.unpack_from("<I", raw, 4)[0]
            return bytes(self.strs[o:self.strs.index(b"\0", o)]).decode("latin-1")
        return raw.rstrip(b"\0").decode("latin-1")

    def sym(self, i):
        """-> (value, section, type, class, aux count)"""
        return struct.unpack_from("<IhHBB", self.syms[i], 8)

    def secname(self, k):
        return self.secs[k - 1]["name"].rstrip(b"\0").decode("latin-1")

    def define(self, name, sec, value):
        """the external `name` defined at sec:value (an undefined entry is filled in; else a new symbol)"""
        i = self.by_name.get(name)
        if i is not None:
            v, s, t, c, n = self.sym(i)
            assert s == 0 and v == 0, "%s is already defined" % name
            struct.pack_into("<Ih", self.syms[i], 8, value, sec)
            return
        rec = bytearray(18)
        b = name.encode("latin-1")
        if len(b) <= 8:
            rec[:len(b)] = b
        else:
            struct.pack_into("<II", rec, 0, 0, len(self.strs))
            self.strs += b + b"\0"
        struct.pack_into("<IhHBB", rec, 8, value, sec, 0, 2, 0)
        self.by_name[name] = len(self.syms)
        self.primary.append(len(self.syms))
        self.syms.append(rec)

    def weak(self, name, target):
        """`name` as a weak external that falls back on `target` (an alias), as tools/coff.py's write_coff
        makes them"""
        assert name not in self.by_name, name
        if target not in self.by_name:
            self.define_undefined(target)
        aux = bytearray(18)
        struct.pack_into("<II", aux, 0, self.by_name[target], 3)      # IMAGE_WEAK_EXTERN_SEARCH_ALIAS
        self.by_name[name] = len(self.syms)
        self.primary.append(len(self.syms))
        self.syms.append(self.record(name, 0, 0, 105, 1))
        self.syms.append(aux)

    def record(self, name, value, sec, cls, naux):
        rec = bytearray(18)
        b = name.encode("latin-1")
        if len(b) <= 8:
            rec[:len(b)] = b
        else:
            struct.pack_into("<II", rec, 0, 0, len(self.strs))
            self.strs += b + b"\0"
        struct.pack_into("<IhHBB", rec, 8, value, sec, 0, cls, naux)
        return rec

    def define_undefined(self, name):
        self.by_name[name] = len(self.syms)
        self.primary.append(len(self.syms))
        self.syms.append(self.record(name, 0, 0, 2, 0))

    def insert(self, new):
        """new: [(k, section dict)]: each section goes in front of the present section number k (1-based;
        len+1 = at the end), several with the same k in the order given. -> {tag: new section number}; every
        symbol's section number and every associative COMDAT's link follow."""
        old = len(self.secs)
        out, where, tags = [], {}, {}
        for k in range(1, old + 2):
            for kk, s in new:
                if kk == k:
                    out.append(s)
                    tags[s["tag"]] = len(out)
            if k <= old:
                out.append(self.secs[k - 1])
                where[k] = len(out)
        self.secs = out
        for i in self.primary:
            v, s, t, c, n = self.sym(i)
            if s > 0:
                struct.pack_into("<h", self.syms[i], 12, where[s])
            if c == 3 and n >= 1 and v == 0 and self.name(i).startswith("."):
                num = struct.unpack_from("<H", self.syms[i + 1], 12)[0]     # section definition: associated section
                if num:
                    struct.pack_into("<H", self.syms[i + 1], 12, where[num])
        return tags

    def write(self):
        n = len(self.secs)
        o = 20 + 40 * n
        heads, body = [], bytearray()
        for s in self.secs:
            rp = relp = 0
            if s["data"] is not None:
                rp = o + len(body)
                body += s["data"]
            if s["rel"]:
                relp = o + len(body)
                for r in s["rel"]:
                    body += struct.pack("<IIH", *r)
            heads.append(struct.pack("<8sIIIIIIHHI", s["name"], s["vs"], s["va"], s["size"], rp, relp, 0,
                                     len(s["rel"]), 0, s["ch"]))
        struct.pack_into("<I", self.strs, 0, len(self.strs))
        symp = o + len(body)
        return (struct.pack("<HHIIIHH", self.machine, n, self.time, symp, len(self.syms), 0, self.flags)
                + b"".join(heads) + bytes(body) + b"".join(bytes(s) for s in self.syms) + bytes(self.strs))


def original_places(c, at, function_address, extent):
    """Where each section of a compiled object stands in the original, read from the matched functions outward.
    -> ({section number: original address of its start}, {symbol index: original address}, conflicts)"""
    base, symaddr, bad, todo = {}, {}, [], []
    for i in c.primary:
        v, s, t, cl, n = c.sym(i)
        if cl == 2 and s > 0:
            a = function_address(c.name(i))
            if a is not None and a in extent and s not in base and c.secs[s - 1]["ch"] & 0x20:
                base[s] = a - v
                todo.append(s)
    while todo:
        k = todo.pop()
        sec = c.secs[k - 1]
        if sec["data"] is None:
            continue
        for va, si, ty in sec["rel"]:
            inplace = struct.unpack_from("<I", sec["data"], va)[0]
            orig = struct.unpack("<I", at(base[k] + va, 4))[0]
            if ty == 6:
                t = (orig - inplace) & 0xffffffff
            elif ty == 0x14:
                t = (base[k] + va + 4 + orig - inplace) & 0xffffffff
            else:
                continue
            if symaddr.setdefault(si, t) != t:
                bad.append((c.name(si), symaddr[si], t))
                continue
            v, s, _, cl, n = c.sym(si)
            if s > 0:
                if s not in base:
                    base[s] = t - v
                    todo.append(s)
                elif base[s] != t - v:
                    bad.append((c.name(si), base[s] + v, t))
    return base, symaddr, bad


def read_ranges(root):
    """config/whole_data.tsv -> {section: (start, end)}; rows `name <symbol> <address>` under the key "names" """
    out = {"names": []}
    from program import table
    for l in table(os.path.join(root, "config", "whole_data.tsv")):
        f = l.split()
        if len(f) >= 3 and not l.startswith("#"):
            if f[0] == "name":
                out["names"].append((f[1], int(f[2], 16)))
            else:
                out[f[0]] = (int(f[1], 16), int(f[2], 16))
    return out


def inject(paths, exe, names, ranges, function_address, extent, data_address):
    """paths: the game objects in link order (rewritten in place). names: the data names to define.
    -> dict(placed=[names], left=[names], items=n, runs=n, copied={kind: bytes}, made={kind: bytes}, notes=[...])"""
    from coff import orig_reader
    _, at = orig_reader(exe)
    objs = [Coff(open(p, "rb").read()) for p in paths]
    ranges = dict(ranges)
    extra_names = ranges.pop("names", [])
    tables = {k: ranges.pop(k) for k in list(ranges) if k not in KIND}     # .CRT$XCU: a table of the game's own
    notes, items = [], {k: [] for k in ranges}
    code = []                  # (start, end, object) of every placed code section
    known = {}                 # external name -> original address, from every object's code
    seen = set()               # external names already defined by an earlier object: LINK keeps the first COMDAT
    for oi, c in enumerate(objs):
        base, symaddr, bad = original_places(c, at, function_address, extent)
        later = set()          # sections of this object that LINK discards as second definitions
        for i in c.primary:
            v, s, t, cl, n = c.sym(i)
            if cl == 2 and s > 0:
                if c.name(i) in seen and c.secs[s - 1]["ch"] & 0x1000:
                    later.add(s)
                seen.add(c.name(i))
        for b in bad[:5]:
            notes.append("%s: %s read at two places, %08x and %08x" % (os.path.basename(paths[oi]), b[0], b[1], b[2]))
        for si, a in symaddr.items():
            if c.sym(si)[3] == 2:
                known.setdefault(c.name(si), a)
        for k, s in enumerate(c.secs, 1):
            nm = c.secname(k)
            if k in base and s["ch"] & 0x20 and k not in later:
                code.append((base[k], base[k] + s["size"], oi))
            if nm in ranges and nm != ".bss" and s["size"] and k not in later:
                if k in base:
                    items[nm].append((oi, k, base[k], s["size"], s["data"] if not s["rel"] else None))
                else:
                    notes.append("%s: a %s section of %d bytes that no matched code names (left as it is)"
                                 % (os.path.basename(paths[oi]), nm, s["size"]))
    # the runs between the compiler-made items
    new = {oi: [] for oi in range(len(objs))}       # object -> [(in front of section k, section dict)]
    carriers = []                                   # (start, end, object, tag or section number, is new)
    copied, made = {}, {}
    for kind, (lo, hi) in ranges.items():
        its = items.get(kind, [])
        made[kind] = sum(i[3] for i in its)
        copied[kind] = 0
        pos = lo
        runs = []                                    # (start, end, object, in front of section k)
        for n, (oi, k, a, size, raw) in enumerate(its):
            if a < pos and raw is not None and not objs[oi].secs[k - 1]["ch"] & 0x1000:
                # a constant of this object whose only users are second copies of COMDAT functions (LINK keeps
                # the first object's copy, which uses that object's constant): the address read from the code
                # is the other object's. It still stands in this object: at the next place with its bytes.
                al = 1 << (((objs[oi].secs[k - 1]["ch"] >> 20) & 15) - 1)
                nxt = next((x[2] for x in its[n + 1:] if x[2] > pos), hi)
                f = next((x for x in range((pos + al - 1) // al * al, nxt - size + 1, al) if at(x, size) == raw), None)
                if f is not None:
                    notes.append("%s: a %d-byte constant only second COMDAT copies use, placed at %08x (the code "
                                 "names the first copy's, %08x)" % (os.path.basename(paths[oi]), size, f, a))
                    a = f
                    its[n] = (oi, k, a, size, raw)
            if a < pos or a + size > hi:
                notes.append("%s: the %s item at %08x (%d bytes) is out of order or outside %08x..%08x"
                             % (os.path.basename(paths[oi]), kind, a, size, lo, hi))
                continue
            if a > pos:
                # after the item before it, in that item's object; in front of the first one
                runs.append((pos, a) + ((its[n - 1][0], its[n - 1][1] + 1) if n else (oi, k)))
            carriers.append((a, a + size, oi, k, False))
            pos = a + size
        if pos < hi:
            runs.append((pos, hi) + ((its[-1][0], its[-1][1] + 1) if its else (0, len(objs[0].secs) + 1)))
        for a, b, oi, k in runs:
            tag = "%s_%08x" % (kind, a)
            sec = dict(name=kind.encode().ljust(8, b"\0"), vs=0, va=0, size=b - a, rel=[], tag=tag,
                       ch=KIND[kind] | align_flag(a),
                       data=None if kind == ".bss" else at(a, b - a))
            new[oi].append((k, sec))
            carriers.append((a, b, oi, tag, True))
            copied[kind] += b - a
    for kind, (lo, hi) in tables.items():
        # a table of pointers to this build's own functions (.CRT$XCU: the start-up calls of global objects): one
        # run, in the object that holds the function its first entry names
        first = struct.unpack("<I", at(lo, 4))[0]
        oi = next((c[2] for c in code if c[0] <= first < c[1]), None)
        if oi is None:
            notes.append("%s: no object holds %08x, the table's first entry" % (kind, first))
            continue
        tag = "%s_%08x" % (kind, lo)
        new[oi].append((len(objs[oi].secs) + 1, dict(name=kind.encode().ljust(8, b"\0"), vs=0, va=0, size=hi - lo,
                                                     rel=[], ch=0xC0300040, tag=tag, data=at(lo, hi - lo))))
        carriers.append((lo, hi, oi, tag, True))
        copied[kind] = hi - lo
    tags = {oi: objs[oi].insert(new[oi]) for oi in new if new[oi]}
    # insert() moved the compiler's sections: find the items' new numbers through their symbols is not needed for
    # the new sections (tags); for a name inside a compiler-made item, look the section up again by its place
    moved = {}
    for oi, c in enumerate(objs):
        if oi in tags:
            ins = sorted(k for k, _ in new[oi])
            moved[oi] = lambda k, ins=ins: k + sum(1 for x in ins if x <= k)
    placed, left = [], []
    carriers.sort()
    extra = dict(extra_names)
    for name in sorted(set(names) | set(extra)):
        a = extra[name] if name in extra else data_address(name)
        hit = next((c for c in carriers if c[0] <= a < c[1]), None)
        if hit is None:
            left.append(name)
            continue
        lo, hi, oi, ref, isnew = hit
        sec = tags[oi][ref] if isnew else moved.get(oi, lambda k: k)(ref)
        objs[oi].define(name, sec, a - lo)
        placed.append(name)
    for p, c in zip(paths, objs):
        open(p, "wb").write(c.write())
    table = ["%s\t%08x\t%d\t%s\t%s" % (kind, a, size, os.path.basename(paths[oi]), k)
             for kind in items for oi, k, a, size, _ in items[kind]]
    table += ["%s\t%08x\t%d\t%s\tcopied run" % (c[3].rsplit("_", 1)[0], c[0], c[1] - c[0], os.path.basename(paths[c[2]]))
              for c in carriers if c[4]]
    return dict(table=sorted(table, key=lambda l: l.split("\t")[1]), placed=placed, left=left, items=sum(len(v) for v in items.values()),
                runs=sum(len(v) for v in new.values()), copied=copied, made=made, notes=notes, known=known)


def add_aliases(paths, aliases):
    """The weak aliases (tools/plain_link.py: WinMain's name for the C runtime, the helper names) written into
    the game's objects instead of an object of their own: each into the last object that does not use the alias's
    name itself. -> {alias: object}"""
    objs = {}
    where = {}
    for name, target in sorted(aliases.items()):
        for p in reversed(paths):
            c = objs.get(p) or objs.setdefault(p, Coff(open(p, "rb").read()))
            if name not in c.by_name:
                c.weak(name, target)
                where[name] = os.path.basename(p)
                break
        else:
            raise SystemExit("whole_data: every object uses the name %s" % name)
    for p, c in objs.items():
        open(p, "wb").write(c.write())
    return where
