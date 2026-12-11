#!/usr/bin/env python3
"""Lists the cases of every switch jump table in a program's code.

A switch compiles to `jmp dword ptr [reg*4 + table]`; Ghidra sometimes doesn't
recover the table, and then the cases are never disassembled. For each such
jump at a known instruction this prints "jump_address case_address" lines, read
by FixFlowGaps.java, which adds the cases to the function that owns the jump.

Usage: switch_tables.py <exe> <instruction address list> > switch_targets.txt
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from program import Program, table_jump  # noqa: E402


def main():
    p = Program(sys.argv[1])
    insns = sorted(int(x, 16) for x in open(sys.argv[2]))
    known = set(insns)
    n_tables = n_cases = 0
    for a in insns:
        i = p.decode(a)
        if i is None:
            continue
        table = table_jump(p, i)
        if table is None:
            continue
        n_tables += 1
        for k in range(1024):
            at = table + 4 * k
            if k and at in known:  # code starts: the table has ended
                break
            try:
                t = p.dword(at)
            except Exception:
                break
            if not p.in_text(t):
                break
            print("%x %x" % (a, t))
            n_cases += 1
    print("switch tables %d, cases %d" % (n_tables, n_cases), file=sys.stderr)


if __name__ == "__main__":
    main()
