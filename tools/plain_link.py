#!/usr/bin/env python3
"""The plain link: every compiled object in file order, LINK's own layout.

    DECOMP_ROOT=<root> python3 -I tools/plain_link.py [OBJDIR] [--order FILE]

OBJDIR (default <root>/build/match): the objects tools/decomp_match.py made (one per src file; functions that
don't compile are left out of them). They go to LINK 5.10 in file order (their names sorted: the files are named
funcs_objNN_<first function>), then the game's data object (tools/data_object.py, from game/loco.exe), then
the Platform SDK 2.0's import libraries (reference/psdk1997; --made-implibs: the STAND-INS made from the exe,
tools/implib.py), DirectX's, and
LIBCIMT.LIB, LIBCMT.LIB, OLDNAMES.LIB. No /ORDER, no gap or fill objects, no forced placement: /FORCE only so a
missing name (a function that doesn't compile yet) still gives an exe and a map. /OPT:REF with identical-COMDAT
folding, as the original was linked; --noicf
leaves it out. Which copy of identical code survives depends on the C runtime's qsort:
LINK runs with VC5's own msvcrt (tools/link_crt.py), as on Windows; --wine-crt: with Wine's builtin one. --verbose:
LINK's /VERBOSE report in link.log . Output in <root>/build/plain:
loco.exe, loco.map, link.log, placed.tsv (each game function: original address, linked address, symbol, object).
Measure: game functions at their original address."""
import os, re, struct, subprocess, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

ROOT = os.environ.get("DECOMP_ROOT") or os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "build", "plain")


from vc import winpath


def read_library_data():
    p = os.path.join(ROOT, "config", "library_data.tsv")
    out = {}
    for l in (open(p) if os.path.exists(p) else []):
        f = l.rstrip("\n").split("\t")
        if len(f) >= 2 and re.match(r"[0-9a-f]{8}$", f[0]):
            out[int(f[0], 16)] = f[1]
    return out


def bind_names(d, libdata):
    """An object with each undefined external `g_<addr>_<type>` of a listed address renamed to the library's
    symbol (appended to the string table; the symbol keeps its index). -> (bytes, symbols renamed)"""
    import data_object
    symp, nsym = struct.unpack_from("<II", d, 8)
    strt = symp + 18 * nsym
    assert strt + struct.unpack_from("<I", d, strt)[0] == len(d), "string table is not the end of the object"
    d, n, i = bytearray(d), 0, 0
    while i < nsym:
        o = symp + 18 * i
        raw = bytes(d[o:o + 8])
        if raw[:4] == b"\0\0\0\0":
            so = strt + struct.unpack_from("<I", raw, 4)[0]
            name = bytes(d[so:d.index(b"\0", so)]).decode("latin-1")
        else:
            name = raw.rstrip(b"\0").decode("latin-1")
        value, sec, _, cls, naux = struct.unpack_from("<IhHBB", d, o + 8)
        a = data_object.data_address(name)
        if cls == 2 and sec == 0 and value == 0 and a in libdata:
            struct.pack_into("<II", d, o, 0, len(d) - strt)
            d += libdata[a].encode("latin-1") + b"\0"
            n += 1
        i += 1 + naux
    struct.pack_into("<I", d, strt, len(d) - strt)
    return bytes(d), n


def main(argv):
    t0 = time.time()
    args = [a for a in argv if not a.startswith("--")]
    objdir = os.path.abspath(args[0]) if args else os.path.join(ROOT, "build", "match")
    os.makedirs(OUT, exist_ok=True)
    sys.argv[1:] = []   # decomp_match reads its own arguments at import
    import decomp_match as dm
    from coff import coff_symbols, lib_symbols
    import data_object, implib
    objs = sorted(os.path.join(objdir, f) for f in os.listdir(objdir) if f.startswith("funcs_") and f.endswith(".obj"))
    if "--order" in argv:
        order = [l.strip() for l in open(argv[argv.index("--order") + 1]) if l.strip()]
        objs = [os.path.join(objdir, o) for o in order]
    # the library's variables src reads by address, by their real names (config/library_data.tsv; --no-libdata: off)
    libdata = {} if "--no-libdata" in argv else read_library_data()
    if libdata:
        os.makedirs(os.path.join(OUT, "obj"), exist_ok=True)
        renamed, objs2 = 0, []
        for o in objs:
            d, n = bind_names(open(o, "rb").read(), libdata)
            renamed += n
            objs2.append(os.path.join(OUT, "obj", os.path.basename(o)))
            open(objs2[-1], "wb").write(d)
        objs = objs2
        print("plain: %d references to %d library variables bound to their real names (config/library_data.tsv)"
              % (renamed, len(libdata)))
    defined, used = set(), set()
    for o in objs:
        d, u = coff_symbols(o)
        defined |= d
        used |= u
    VC = os.path.join(ROOT, "reference", "msvc50sp3", "VC", "LIB")
    DX = os.path.join(ROOT, "reference", "dx6sdk", "lib")
    win = ("KERNEL32.LIB", "USER32.LIB", "GDI32.LIB", "ADVAPI32.LIB", "COMDLG32.LIB",
           "OLE32.LIB", "SHELL32.LIB", "VERSION.LIB", "VFW32.LIB", "WINMM.LIB")
    if "--made-implibs" in argv:
        # the STAND-INS made from the exe (tools/implib.py), as before the real ones were found
        made, late = implib.make(os.path.join(ROOT, "game", "loco.exe"), os.path.join(OUT, "implib"), split=False)
        libs = [made[f] for f in win]
    else:
        # the Platform SDK 2.0's (1997-12-11; reference/psdk1997, every hint the original's)
        libs, late = [os.path.join(ROOT, "reference", "psdk1997", "lib", f) for f in win], []
    libs += [os.path.join(DX, f) for f in ("ddraw.lib", "dsound.lib", "dplayx.lib")]
    libs.sort(key=lambda p: os.path.basename(p).lower())
    libs += late
    libs += [os.path.join(VC, f) for f in ("LIBCIMT.LIB", "LIBCMT.LIB", "OLDNAMES.LIB")]
    libsyms = set()
    for l in libs:
        libsyms |= lib_symbols(l)
    want = sorted(s for s in used if s not in defined and s not in libsyms and data_object.data_address(s) is not None)
    whole = "--whole" in argv
    if whole:
        # the game's data copied into the game's own objects (tools/whole_data.py), no data object; the
        # resources as a .res made from the exe (CVTRES makes the object, as in the original link)
        import whole_data
        from coff import orig_reader, write_res
        exe_bytes = open(os.path.join(ROOT, "game", "loco.exe"), "rb").read()
        assert libdata, "--whole needs the objects' copies in build/plain/obj (config/library_data.tsv)"
        rep = whole_data.inject(objs, exe_bytes, want, whole_data.read_ranges(ROOT), dm.function_address, dm.extent,
                                data_object.data_address)
        placed, unplaced = rep["placed"], rep["left"]
        print("whole: %d compiler-made data items kept, %d runs of copied bytes put between them (copied: %s; "
              "compiler-made: %s); %d data names defined in the objects, %d not in the game's ranges"
              % (rep["items"], rep["runs"], ", ".join("%s %d" % kv for kv in rep["copied"].items()),
                 ", ".join("%s %d" % kv for kv in rep["made"].items()), len(placed), len(unplaced)))
        for n in rep["notes"][:12] + (["... %d more" % (len(rep["notes"]) - 12)] if len(rep["notes"]) > 12 else []):
            print("whole: NOTE " + n)
        open(os.path.join(OUT, "whole_data.tsv"), "w").write(
            "# section\toriginal address\tbytes\tobject\tcompiler-made section number, or a copied run\n"
            + "\n".join(rep["table"]) + "\n" + "".join("# not placed\t%s\n" % n for n in unplaced))
        write_res(exe_bytes, orig_reader(exe_bytes)[1], os.path.join(OUT, "loco.res"))
    else:
        placed, unplaced = data_object.make(open(os.path.join(ROOT, "game", "loco.exe"), "rb").read(), want,
                                            os.path.join(OUT, "data.obj"))
    undefined = sorted(s for s in used if s not in defined and s not in libsyms and s not in set(placed))
    # the C runtime's entry calls WinMain: the game's (0x00462e90) is exported as M_00462e90; a weak alias names it
    from coff import write_coff
    aliases = {"_WinMain@16": "_M_00462e90@16"}
    # STAND-IN (name binding only, no placement): a call the source makes by address through a made-up helper
    # class (C_<addr>_..::f, N_<ctor>_.., L_<ctor>_<dtor>_.., E_<ctor>_<dtor>_..) whose callee is exported under its
    # own name in another object of LOCO/: a weak alias to that function's symbol (--no-helper-alias: none)
    if "--no-helper-alias" not in argv:
        by_addr = {}
        for n in sorted(defined):
            a = dm.function_address(n)
            if a is not None:
                by_addr.setdefault(a, n)
        for n in undefined:
            m = re.match(r"\?(\?[01]|f@)([CNLE])_([0-9a-f]{8})(?:_([0-9a-f]{8}))?", n)
            if not m:
                continue
            kind, cls, a1, a2 = m.group(1), m.group(2), int(m.group(3), 16), m.group(4)
            a = int(a2, 16) if kind == "?1" and cls in "LE" and a2 else a1
            if a and a in by_addr:
                aliases[n] = by_addr[a]
        # the container templates' record-independent virtual functions (config/template_slots.tsv, STAND-IN)
        tsl = os.path.join(ROOT, "config", "template_slots.tsv")
        for l in (open(tsl) if os.path.exists(tsl) else []):
            if l.strip() and not l.startswith("#"):
                n, a = l.split()[:2]
                if n in undefined and int(a, 16) in by_addr:
                    aliases[n] = by_addr[int(a, 16)]
        undefined = [n for n in undefined if n not in aliases]
    if whole:
        whole_data.add_aliases(objs, aliases)     # no object of their own: the link has the game's objects only
    else:
        write_coff(os.path.join(OUT, "alias.obj"), [], [], aliases)
    # --keep-game: /OPT:REF, and every game function kept by name (/INCLUDE; STAND-IN for the references the copied
    # data's vtables and callback tables make by number). The DECOMP_FUNCS stand-in functions then drop out.
    report = os.path.join(objdir, "report.txt")
    game_set = {int(l[:8], 16) for l in open(report) if re.match(r"[0-9a-f]{8} ", l)}
    keep = sorted(n for n in defined if dm.function_address(n) in game_set) if "--keep-game" in argv else []
    rsp = os.path.join(OUT, "link.rsp")
    exe = os.path.join(OUT, "loco.exe")
    mp = os.path.join(OUT, "loco.map")
    for p in (exe, mp):
        if os.path.exists(p):
            os.remove(p)
    with open(rsp, "w") as f:
        f.write("\n".join(["/nologo", "/SUBSYSTEM:WINDOWS", "/FIXED", "/OPT:NOREF" if "--noref" in argv else "/OPT:REF"] + (["/OPT:NOICF"] if "--noicf" in argv else []) +
                          (["/VERBOSE"] if "--verbose" in argv else []) + ["/FORCE",
                           "/MAP:" + winpath(mp), "/OUT:" + winpath(exe)] + ["/INCLUDE:" + n for n in keep] +
                          [winpath(o) for o in objs] +
                          ([] if whole else [winpath(os.path.join(OUT, "data.obj")), winpath(os.path.join(OUT, "alias.obj"))]) +
                          [winpath(l) for l in libs] +
                          # the resources last: LINK lists the Rich header's tools in the original's order (the
                          # resource converter after the objects without a stamp) only with the .res after the libraries
                          ([winpath(os.path.join(OUT, "loco.res"))] if whole else [])) + "\n")
    t1 = time.time()
    import link_crt, procguard, vc
    crt = None if "--wine-crt" in argv else link_crt.folder()
    r = procguard.run(vc.command("LINK.EXE", "@" + winpath(rsp), tool_dir=crt), 300, cwd=OUT, env=vc.env(crt), text=True,
                      cpu=300, file_mb=256)
    log = r.stdout + r.stderr
    open(os.path.join(OUT, "link.log"), "w").write(log)
    kinds = {}
    for l in log.splitlines():
        m = re.search(r"(error|warning) (LNK\d+)", l)
        if m:
            kinds[m.group(2)] = kinds.get(m.group(2), 0) + 1
    print("plain: %d objects, %d data names placed, %d names undefined before the link (%d helper names aliased); LINK 5.10 exit %d, %.1f s, %s%s"
          % (len(objs), len(placed), len(undefined), len(aliases) - 1, r.returncode, time.time() - t1,
             ", ".join("%s x%d" % kv for kv in sorted(kinds.items())) or "no messages",
             "" if os.path.exists(exe) else "; NO EXE"))
    if not os.path.exists(mp):
        return 1
    # the map: each game function's symbol and where LINK put it
    at = {}
    for l in open(mp, errors="replace"):
        m = re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f\s+)?(i\s+)?(\S+)\s*$", l)
        if not m:
            continue
        a = dm.function_address(m.group(1))
        if a is not None and a in dm.extent:
            at.setdefault(a, (int(m.group(2), 16), m.group(1), m.group(5) or ""))
    game = sorted(int(l[:8], 16) for l in open(os.path.join(objdir, "report.txt")) if re.match(r"[0-9a-f]{8} ", l))
    matched = {int(l[:8], 16) for l in open(os.path.join(objdir, "report.txt")) if re.match(r"[0-9a-f]{8} .* MATCH ", l)}
    ok = [a for a in game if a in at and at[a][0] == a]
    with open(os.path.join(OUT, "placed.tsv"), "w") as f:
        f.write("# original\tlinked\tsymbol\tobject\n")
        for a in game:
            v = at.get(a)
            f.write("%08x\t%s\t%s\t%s\n" % (a, "%08x" % v[0] if v else "-", v[1] if v else "", v[2] if v else ""))
    # drift-free measure: a function whose distance from the previous game function is the original's (both linked)
    rel = [b for a, b in zip(game, game[1:]) if a in at and b in at and at[b][0] - at[a][0] == b - a]
    print("plain: %d functions at the original distance from the previous one (both linked)" % len(rel))
    # the first function out of place, and the drift
    # compiler-made functions in the game's objects (scalar deleting destructors, inline classes' destructors, the
    # DECOMP_FUNCS stand-ins): code the original has elsewhere or as a game function of src
    extra = []
    for l in open(mp, errors="replace"):
        m = re.match(r"\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f\s+)?(i\s+)?(funcs_\S+)\s*$", l)
        if m and dm.function_address(m.group(1)) not in game_set and m.group(1) not in aliases:
            extra.append(m.group(1))
    print("plain: %d other functions from the game's objects (%d DecompFn stand-ins, %d ??_G/??_E, %d other)" % (
        len(extra), sum("DecompFn" in n for n in extra), sum(n.startswith(("??_G", "??_E")) for n in extra),
        sum(not ("DecompFn" in n or n.startswith(("??_G", "??_E"))) for n in extra)))
    first = next((a for a in game if a in at and at[a][0] != a), None)
    print("plain: %d of %d game functions in the map; %d at their original address (%d not; %d of the %d that MATCH); "
          "first out of place: %s; %.1f s in all" % (len(at), len(game), len(ok), len(game) - len(ok),
                             len([a for a in ok if a in matched]), len(matched),
                             "%08x at %08x" % (first, at[first][0]) if first else "none", time.time() - t0))
    # the stand-ins for code the original's linker dropped (INFERRED.md): all marked, all linked, none in the exe
    import standins
    found, bad, _ = standins.check(ROOT, mp, os.path.join(OUT, "obj"))
    print("plain: " + ("STAND-IN CHECK FAILED: " + "; ".join(bad[:10]) if bad else standins.report(found, True)[10:]))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
