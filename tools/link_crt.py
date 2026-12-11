#!/usr/bin/env python3
"""LINK 5.10 with VC5's own C runtime (msvcrt) instead of Wine's or Windows': build/linkcrt.

    python3 tools/link_crt.py        # prints the folder; tools/vc.py runs LINK.EXE from it

Why: identical-COMDAT folding (/OPT:REF turns ICF on) keeps the copy that comes FIRST after LINK sorts its list of
folding candidates with the C runtime's qsort (LINK.EXE imports qsort from MSVCRT.dll; the list and the sort are
at 00431fb0 in LINK.EXE). Under CrossOver the import resolves to Wine's builtin msvcrt, whose
qsort is a different algorithm, so the survivors differ from a link on Windows. Wine always loads its builtin
msvcrt for a DLL of that name, so the copy here imports "MSVCR5.dll" (same length: a 1-byte change of the import
name, nothing else) and MSVCR5.DLL is VC5's redistributable MSVCRT.DLL (reference/msvc50sp3/VC/REDIST),
whose qsort is VC5's CRT/SRC/QSORT.C. MSPDB50.DLL, MSDIS100.DLL and MSVCP50.DLL (which LINK loads) are copied
beside it. Everything comes from reference/ and the folder is made again whenever a source file is newer.
On Windows the same folder is used: Windows loads a program's DLLs from its own folder first.
"""
import os, shutil, sys

ROOT = os.environ.get("DECOMP_ROOT") or os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def folder(root=ROOT):
    out = os.path.join(root, "build", "linkcrt")
    ref = os.path.join(root, "reference")
    vc = os.path.join(ref, "msvc50sp3", "VC")
    src = {"LINK.EXE": os.path.join(vc, "BIN", "LINK.EXE"),
           "MSPDB50.DLL": os.path.join(vc, "BIN", "MSPDB50.DLL"),
           "MSDIS100.DLL": os.path.join(vc, "BIN", "MSDIS100.DLL"),
           "MSVCP50.DLL": os.path.join(vc, "REDIST", "MSVCP50.DLL"),
           "MSVCR5.DLL": os.path.join(vc, "REDIST", "MSVCRT.DLL")}
    os.makedirs(out, exist_ok=True)
    for name, path in src.items():
        dst = os.path.join(out, name)
        if os.path.exists(dst) and os.path.getmtime(dst) >= os.path.getmtime(path):
            continue
        data = bytearray(open(path, "rb").read())
        if name == "LINK.EXE":
            i = data.find(b"MSVCRT.dll\0")
            if i < 0 or data.find(b"MSVCRT.dll\0", i + 1) >= 0:
                raise SystemExit("link_crt: LINK.EXE does not import MSVCRT.dll exactly once")
            data[i:i + 10] = b"MSVCR5.dll"
        open(dst + ".tmp", "wb").write(data)
        os.chmod(dst + ".tmp", 0o644)
        os.replace(dst + ".tmp", dst)
    return out


if __name__ == "__main__":
    print(folder())
