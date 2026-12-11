#!/usr/bin/env python3
"""Finds class methods Ghidra missed: entries of vtables (runs of code pointers
in .rdata right after an RTTI locator pointer, or of two or more with a known
function among them) that are
neither a known function nor inside a known instruction.

Usage: vtable_funcs.py <exe> <function starts> <instruction addresses>  (prints hex addresses)
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from program import Program  # noqa: E402


def main():
    p = Program(sys.argv[1])
    starts = {int(x, 16) for x in open(sys.argv[2])}
    insns = sorted(int(x, 16) for x in open(sys.argv[3]))
    known = set(insns)
    rd = next((s for s in p.pe.sections if s.name == ".rdata"), None)
    if rd is None:  # constants kept in .text (the VC++ runtime DLLs): no vtable runs to scan
        print("vtable methods missing: 0 (no .rdata)", file=sys.stderr)
        return
    raw = p.pe.read(rd.va, min(rd.vsize, rd.raw_size))
    vals = [struct.unpack_from("<I", raw, o)[0] for o in range(0, len(raw) - 3, 4)]
    rd_lo = p.pe.image_base + rd.va
    rd_hi = rd_lo + rd.vsize

    out = set()
    i = 0
    while i < len(vals):
        j = i
        while j < len(vals) and p.in_text(vals[j]):
            j += 1
        run = vals[i:j]
        # MSVC puts a pointer to the class's RTTI locator (in .rdata) just before its vtable
        rtti = i > 0 and rd_lo <= vals[i - 1] < rd_hi
        if run and (rtti or (len(run) >= 2 and any(v in starts for v in run))):
            for v in run:
                if v not in starts and v not in known and not p.inside(v, known) and p.decode(v):
                    out.add(v)
        i = j + 1 if j == i else j
    for v in sorted(out):
        print("%x" % v)
    print("vtable methods missing: %d" % len(out), file=sys.stderr)


if __name__ == "__main__":
    main()
