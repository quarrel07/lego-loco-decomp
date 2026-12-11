#!/usr/bin/env python3
"""Code addresses a program only reaches through pointers written into its instructions
(push 0x401d5e / mov [x], 0x401d5e / mov reg, 0x401d5e): candidates for extra function
starts. Prints those that are not yet function starts.
Usage: imm_funcs.py <exe> <func_starts.txt> <insn_addrs.txt>
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from program import Program  # noqa: E402


def main():
    p = Program(sys.argv[1])
    starts = {int(x, 16) for x in open(sys.argv[2])}
    insns = {int(x, 16) for x in open(sys.argv[3])}
    found = {}
    for a in sorted(insns):  # only instructions Ghidra agrees are code
        i = p.decode(a)
        if i is None or i.imm is None or not (i.op in (0x68, 0xc7) or 0xb8 <= i.op <= 0xbf):
            continue  # push, mov [x] and mov reg, with a 4-byte value
        v = p.value(i.imm)
        if p.in_text(v) and v not in starts:
            found.setdefault(v, a)
    for v, a in sorted(found.items()):
        print('%x  # pointer at %x%s' % (v, a, '' if v in insns else ' (not disassembled)'))


if __name__ == '__main__':
    main()
