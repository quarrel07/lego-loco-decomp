#!/usr/bin/env python3
"""Checks the stand-in functions: code that takes the place of functions the original's linker dropped (INFERRED.md).

    DECOMP_ROOT=<root> python3 -I tools/standins.py [--map MAP] [--objs DIR] [--list]

The original's linker left out functions nothing used. Their instructions are lost, but they changed the order of
the library members and imports and which of several identical functions the linker kept. A stand-in is a function
in src that the plain link drops again, written only for that effect. Two kinds, told apart by the name:
  Dropped_<address>...   the exe shows that code stood there (a library member or an import name in a place no
                         surviving code explains); only what it was is inferred
  StandIn_<address>...   made up by search to give the original's result; other sets work as well
The rules this tool checks (exit status 1 on a problem):
- Each one stands in a block `#ifndef __clang__  // context only (VC5)...` whose comment above says STAND-IN and,
  for a StandIn_ function, starts `// STAND-IN FUNCTION <name>: INFERRED`. A marker without its function and a
  Dropped_/StandIn_ function without a marker are both errors; so is a name used twice.
- With --objs (default <root>/build/plain/obj when it exists): every stand-in is in exactly one linked object (it
  is real code the linker sees), and no object has a Dropped_/StandIn_ function the source does not mark.
- With --map (default <root>/build/plain/loco.map when it exists): no stand-in is in the linked exe. The map must
  name _WinMain@16, so that another file cannot pass.
Prints the number of each kind and, with --list, the names with their files. <root> is the tree whose src is
linked: LOCO/ for tools/plain_link.py (which runs this check itself)."""
import glob, os, re, struct, sys

ROOT = os.environ.get("DECOMP_ROOT") or os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAME = re.compile(r"\b((?:Dropped|StandIn)_\w+)\s*\(")
MARK = re.compile(r"^// STAND-IN FUNCTION (\w+):( INFERRED)?", re.M)


def plain(symbol):
    """the C++ name in a linker symbol: ?f@@YAXXZ -> f"""
    return symbol[1:].split("@")[0] if symbol.startswith("?") else re.sub(r"@\d+$", "", symbol.lstrip("_"))


def scan(src):
    """[(name, file, problem or None)] for every stand-in function defined in LOCO/*.cpp, and loose problems"""
    found, bad = [], []
    for path in sorted(glob.glob(os.path.join(src, "*.cpp"))):
        lines, base = open(path, encoding="utf-8", errors="replace").read().split("\n"), os.path.basename(path)
        marks = {}
        for i, ln in enumerate(lines):
            m = MARK.match(ln)
            if m:
                marks[m.group(1)] = i
                if not m.group(2):
                    bad.append("%s:%d: the marker of %s does not say INFERRED" % (base, i + 1, m.group(1)))
        defs = {}
        for i, ln in enumerate(lines):
            m = NAME.search(ln)
            if not m or ln.lstrip().startswith("//") or ln[:1] in " \t" or "{" not in ln[m.end():]:
                continue   # a definition: at the start of a line, with its opening brace on the line
            name = m.group(1)
            if name in defs:
                bad.append("%s: %s is defined twice" % (base, name))
            defs[name] = i
            # the block: `#ifndef __clang__  // context only` above the function, and the comment above that
            k = i
            while k > 0 and not lines[k].startswith(("#ifndef __clang__", "#endif")):
                k -= 1
            block = lines[k] if lines[k].startswith("#ifndef __clang__") else ""
            c = k - 1
            while c >= 0 and lines[c].startswith("//"):
                c -= 1
            comment = "\n".join(lines[c + 1:k])
            if "context only" not in block:
                bad.append("%s:%d: %s is not in a `#ifndef __clang__  // context only` block" % (base, i + 1, name))
            elif "STAND-IN" not in comment:
                bad.append("%s:%d: the comment above %s's block does not say STAND-IN" % (base, i + 1, name))
            elif name.startswith("StandIn_") and not (name in marks and c + 1 <= marks[name] < k):
                bad.append("%s:%d: %s has no `// STAND-IN FUNCTION %s: INFERRED` marker above its block" % (base, i + 1, name, name))
            found.append((name, base))
        bad += ["%s:%d: the marker names %s, which is not defined in this file" % (base, i + 1, n)
                for n, i in marks.items() if n not in defs]
    names = [n for n, _ in found]
    bad += ["%s: two stand-ins have this name" % n for n in sorted({n for n in names if names.count(n) > 1})]
    return found, bad


def functions(path):
    """names of the functions an object defines"""
    d = open(path, "rb").read()
    _, nsec, _, symp, nsym, opt, _ = struct.unpack_from("<HHIIIHH", d, 0)
    code = [struct.unpack_from("<I", d, 20 + opt + 40 * i + 36)[0] & 0x20 for i in range(nsec)]
    strt, out, i = symp + 18 * nsym, set(), 0
    while i < nsym:
        o = symp + 18 * i
        raw = d[o:o + 8]
        if raw[:4] == b"\0\0\0\0":
            so = struct.unpack_from("<I", raw, 4)[0]
            nm = d[strt + so:d.index(b"\0", strt + so)].decode("latin1")
        else:
            nm = raw.rstrip(b"\0").decode("latin1")
        _, sec, typ, _, naux = struct.unpack_from("<IhHBB", d, o + 8)
        if sec > 0 and code[sec - 1] and typ & 0x20:
            out.add(nm)
        i += 1 + naux
    return out


def check(root, mapfile=None, objdir=None):
    """(found, problems, linked?): the whole check for one tree"""
    found, bad = scan(os.path.join(root, "LOCO"))
    names = {n for n, _ in found}
    if objdir is None and os.path.isdir(os.path.join(root, "build", "plain", "obj")):
        objdir = os.path.join(root, "build", "plain", "obj")
    if objdir:
        have = {}
        for o in sorted(glob.glob(os.path.join(objdir, "funcs_*.obj"))):
            for s in functions(o):
                if plain(s).startswith(("Dropped_", "StandIn_")):
                    have.setdefault(plain(s), []).append(os.path.basename(o))
        bad += ["%s is in src but in no linked object" % n for n in sorted(names - set(have))]
        bad += ["%s (%s) is in a linked object but not marked in src" % (n, have[n][0]) for n in sorted(set(have) - names)]
        bad += ["%s is in %d objects" % (n, len(v)) for n, v in sorted(have.items()) if len(v) > 1]
    if mapfile is None and os.path.exists(os.path.join(root, "build", "plain", "loco.map")):
        mapfile = os.path.join(root, "build", "plain", "loco.map")
    if mapfile:
        syms = set(re.findall(r"^ [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+[0-9a-f]{8}\b", open(mapfile, encoding="latin1").read(), re.M))
        if "_WinMain@16" not in syms:
            bad.append("%s does not name _WinMain@16" % mapfile)
        inexe = {plain(s) for s in syms}
        bad += ["the stand-in %s is in the exe" % n for n in sorted(names & inexe)]
    return found, bad, bool(mapfile)


def report(found, linked):
    d = sum(1 for n, _ in found if n.startswith("Dropped_"))
    return "standins: %d stand-in functions (%d Dropped_: the exe shows code stood there; %d StandIn_: made up by search)%s" % (
        len(found), d, len(found) - d, ", none of them in the exe" if linked else "; not checked against a link")


def main(argv):
    opt = lambda k: argv[argv.index(k) + 1] if k in argv else None
    found, bad, linked = check(ROOT, opt("--map"), opt("--objs"))
    if bad:
        print("standins: " + "\n          ".join(bad[:40]))
        return 1
    print(report(found, linked))
    if "--list" in argv:
        for n, f in found:
            print("  %-34s %s" % (n, f))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
