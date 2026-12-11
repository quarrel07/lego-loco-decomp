#!/usr/bin/env python3
"""Compares a built loco.exe with the player's game/loco.exe byte for byte.

    DECOMP_ROOT=<root> python3 -I tools/whole_check.py [--program scr] [BUILT.exe] [--ranges N] [--stamp]

BUILT.exe: default <root>/build/plain/loco.exe (tools/plain_link.py --whole). Prints the file sizes, the SHA-1 of
both, the Rich header of both, and every range of the file whose bytes differ, with the part of the file it lies
in (header field, section, address). --ranges N: at most N ranges per part (default 12). --stamp: first set the
link time stamp in a copy (BUILT.stamped.exe) to the original's (config/target.json: the one
value a link cannot make) and compare that copy. Exit status 0 only when the files are the same.
--program scr: the screensaver (game/LEGO LOCO.scr, config/scr/target.json, default build/scr/link/scr.exe).
Prints addresses and counts, never the game's bytes."""
import hashlib, json, os, struct, sys

ROOT = os.environ.get("DECOMP_ROOT") or os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import program


def layout(d):
    pe = struct.unpack_from("<I", d, 0x3c)[0]
    n = struct.unpack_from("<H", d, pe + 6)[0]
    st = pe + 24 + struct.unpack_from("<H", d, pe + 20)[0]
    secs = []
    for i in range(n):
        name, vs, va, rs, rp = struct.unpack_from("<8sIIII", d, st + 40 * i)
        secs.append((name.rstrip(b"\0").decode(), va, vs, rp, rs))
    return pe, st, secs


def rich(d):
    pe = struct.unpack_from("<I", d, 0x3c)[0]
    i = d.find(b"Rich", 0x40, pe)
    if i < 0:
        return None, []
    key = struct.unpack_from("<I", d, i + 4)[0]
    vals = [struct.unpack_from("<I", d, j)[0] ^ key for j in range(0x80, i, 4)]
    return key, [(vals[k] >> 16, vals[k] & 0xffff, vals[k + 1]) for k in range(4, len(vals) - 1, 2)]


def where(d, off):
    pe, st, secs = layout(d)
    if off < 0x40:
        return "DOS header"
    if off < 0x80:
        return "DOS stub"
    if off < pe:
        return "Rich header"
    if off < pe + 24:
        return "PE header" + (" (time stamp)" if pe + 8 <= off < pe + 12 else "")
    if off < st:
        return "optional header +0x%x" % (off - pe - 24)
    if off < st + 40 * len(secs):
        return "section table (%s)" % secs[(off - st) // 40][0]
    for name, va, vs, rp, rs in secs:
        if rp <= off < rp + rs:
            return "%s %08x" % (name, 0x400000 + va + off - rp)
    return "padding"


def main(argv):
    argv = list(argv)
    prog = program.select(argv)
    args = [a for a in argv if not a.startswith("--") and not a.isdigit()]
    default = os.path.join(ROOT, "build", "plain", "loco.exe") if prog["name"] == "loco" else \
        os.path.join(ROOT, "build", "scr", "link", prog["out"])
    built = args[0] if args else default
    cap = int(argv[argv.index("--ranges") + 1]) if "--ranges" in argv else 12
    a = bytearray(open(built, "rb").read())
    b = open(os.path.join(ROOT, prog["exe"]), "rb").read()
    if "--stamp" in argv:
        t = json.load(open(os.path.join(ROOT, prog["config"], "target.json")))
        stamp = int(t["file_header"]["TimeDateStamp"])
        pe = struct.unpack_from("<I", a, 0x3c)[0]
        struct.pack_into("<I", a, pe + 8, stamp)
        built = os.path.splitext(built)[0] + ".stamped.exe"
        open(built, "wb").write(a)
        print("whole_check: time stamp set to 0x%08x in %s" % (stamp, os.path.basename(built)))
    print("whole_check: built %d bytes, SHA-1 %s" % (len(a), hashlib.sha1(a).hexdigest()))
    print("whole_check: orig  %d bytes, SHA-1 %s" % (len(b), hashlib.sha1(b).hexdigest()))
    for tag, d in (("built", a), ("orig ", b)):
        key, ent = rich(d)
        print("whole_check: Rich %s key %s: %s" % (tag, "0x%08x" % key if key is not None else "none",
                                                   ", ".join("%d.%d x%d" % e for e in ent)))
    n = min(len(a), len(b))
    ranges, i = [], 0
    while i < n:
        if a[i] != b[i]:
            j = i
            last = i
            while j < n and j - last <= 4:        # a range goes on over up to 4 equal bytes
                if a[j] != b[j]:
                    last = j
                j += 1
            ranges.append((i, last + 1, sum(a[k] != b[k] for k in range(i, last + 1))))
            i = last + 1
        else:
            i += 1
    total = sum(r[2] for r in ranges) + abs(len(a) - len(b))
    parts = {}
    for s, e, c in ranges:
        w = where(b, s)
        key = w.split(" ")[0] if w[0] == "." else w
        parts.setdefault(key, []).append((s, e, c, w))
    print("whole_check: %d bytes differ in %d ranges%s" % (total, len(ranges),
          "; the built file is %+d bytes longer" % (len(a) - len(b)) if len(a) != len(b) else ""))
    for key, rs in parts.items():
        print("  %s: %d bytes in %d ranges" % (key, sum(r[2] for r in rs), len(rs)))
        for s, e, c, w in rs[:cap]:
            print("    file 0x%06x..0x%06x  %d differ  %s" % (s, e, c, w))
        if len(rs) > cap:
            print("    ... %d more ranges" % (len(rs) - cap))
    return 0 if total == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
