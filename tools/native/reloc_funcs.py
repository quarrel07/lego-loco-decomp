#!/usr/bin/env python3
"""Code addresses a DLL stores as pointers (every one is listed in its relocation table)
that are not yet function starts: candidates for extra function starts (startup tables,
callback tables, pointers in data).

Switch tables also live in .text and are relocated, so each pointer's use decides:
- stored in a data section, or as an instruction's immediate value (push / mov imm): a
  code pointer, kept;
- an instruction's memory displacement (jmp [eax*4+T], movzx eax, byte [eax+T]): a table,
  skipped. So is any address that itself holds a relocated pointer, and any candidate that
  some instruction uses as a displacement.
Usage: reloc_funcs.py <exe_or_dll> <func_starts.txt> <insn_addrs.txt>
"""
import bisect
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from program import Program  # noqa: E402


def main():
    p = Program(sys.argv[1])
    starts = {int(x, 16) for x in open(sys.argv[2])}
    insns = sorted(int(x, 16) for x in open(sys.argv[3]))
    rel = set(p.pe.relocs)

    def use_of(at):
        """'imm', 'mem' or None for a relocated field at `at` inside .text"""
        k = bisect.bisect_right(insns, at) - 1
        if k < 0:
            return None
        i = p.decode(insns[k])
        if i is None or not (insns[k] <= at < insns[k] + i.size):
            return None
        off = at - p.lo
        if i.disp == off:
            return 'mem'
        if i.imm == off:
            return 'imm'
        return None

    displacements = set()  # addresses some instruction uses as a memory operand
    for a in insns:
        i = p.decode(a)
        if i is not None and i.disp is not None:
            displacements.add(p.value(i.disp))
    found = {}
    for at in p.pe.relocs:
        v = p.dword(at)
        if not p.in_text(v) or v in starts or v in rel or v in displacements:
            continue
        if p.in_text(at) and use_of(at) != 'imm':
            continue
        found.setdefault(v, at)
    for v, at in sorted(found.items()):
        print('%x  # pointer at %x' % (v, at))


if __name__ == '__main__':
    main()
