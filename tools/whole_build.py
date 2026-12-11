#!/usr/bin/env python3
"""Builds loco.exe from LOCO/ and the player's own game/loco.exe, and compares it with that file byte for byte.

    python3 tools/whole_build.py

1. Inputs: game/loco.exe must be the target (config/target.json: SHA-1), and every compiler program, library and
   header the build uses must have its listed SHA-1 (tools/toolfiles.py check).
2. tools/decomp_match.py: every LOCO/funcs_*.cpp (one file per object of the original, 86 files) compiled with
   Visual C++ 5.0, every function compared with the original. All of them must match.
3. tools/plain_link.py --keep-game --whole: LINK 5.10 on the objects in file order, the libraries and the
   resources. No /ORDER, no gap objects, nothing placed by force. The game's data and the resources are copied
   from game/loco.exe at this point (tools/whole_data.py, a .res file); everything else comes from the link.
4. tools/whole_check.py --stamp: sets the link time stamp (the one value a link cannot make) and compares the
   file with the original byte for byte.
Prints each step's result lines and, last, `whole_build: IDENTICAL` or what differs. The exe is
build/plain/loco.stamped.exe (never commit it: it holds the game's data). "Identical" holds only together with the
stand-ins that INFERRED.md lists.
Exit status: 0 the exe is the original byte for byte, 1 another result, 2 an input is missing or differs."""
import hashlib, json, os, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import procguard


def step(name, cmd, timeout, keep=()):
    t0 = time.time()
    env = dict(os.environ, DECOMP_JOBS=os.environ.get("DECOMP_JOBS", "2"))   # at most two compiles at once
    r = procguard.run(cmd, timeout, cwd=ROOT, env=env, text=True, cpu=1800, file_mb=1024)
    lines = [l for l in (r.stdout + r.stderr).splitlines() if l.strip()]
    for l in lines:
        if not keep or l.startswith(keep):
            print("  " + l[:300])
    print("whole_build: %s: exit %d, %.0f s" % (name, r.returncode, time.time() - t0), flush=True)
    return r.returncode, lines


def main(argv):
    t = json.load(open(os.path.join(ROOT, "config", "target.json")))
    orig = os.path.join(ROOT, "game", "loco.exe")
    if not os.path.exists(orig) or hashlib.sha1(open(orig, "rb").read()).hexdigest() != t["sha1"]:
        print("whole_build: game/loco.exe is missing or is not the target (SHA-1 %s)" % t["sha1"])
        return 2
    py = [sys.executable, "-E"] + (["-X", "utf8"] if os.name == "nt" else [])
    tool = lambda n: os.path.join(ROOT, "tools", n)
    rc, _ = step("tool files", py + [tool("toolfiles.py"), "check"], 300, keep=("toolfiles",))
    if rc:
        return 2
    # objects of source files that are no longer there must not reach the link: plain_link.py takes every
    # funcs_*.obj of the folder
    have = {f[:-4] for f in os.listdir(os.path.join(ROOT, "LOCO")) if f.endswith(".cpp")}
    for d in (os.path.join(ROOT, "build", "match"), os.path.join(ROOT, "build", "plain", "obj")):
        for f in (os.listdir(d) if os.path.isdir(d) else []):
            if f.startswith("funcs_") and os.path.splitext(f)[0] not in have:
                os.remove(os.path.join(d, f))
    rc, _ = step("compile and compare", py + [tool("decomp_match.py")], 1800, keep=("MATCH", "Total", "total"))
    rep = os.path.join(ROOT, "build", "match", "report.txt")
    rows = [l for l in open(rep) if l[:8].strip() and all(c in "0123456789abcdef" for c in l[:8])] if os.path.exists(rep) else []
    ok = sum(" MATCH " in l for l in rows)
    print("whole_build: %d of %d functions match" % (ok, len(rows)))
    if not rows or ok != len(rows):
        return 1
    rc, _ = step("link", py + [tool("plain_link.py"), "--keep-game", "--verbose", "--whole"], 600, keep=("plain:", "whole:"))
    if rc:
        return 1
    rc, lines = step("compare", py + [tool("whole_check.py"), "--stamp"], 300)
    print("whole_build: " + ("IDENTICAL to game/loco.exe (with the stand-ins of INFERRED.md)" if rc == 0
                             else "NOT identical yet: see the ranges above"))
    return 0 if rc == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
