"""The code of one 32-bit program, for the scripts here. It uses tools/x86len.py to read instructions."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(1, os.path.dirname(HERE))
import x86len  # noqa: E402
from pe import PE  # noqa: E402


class Program:
    def __init__(self, path):
        self.pe = PE(path)
        self.text = next(s for s in self.pe.sections if s.name == '.text')
        self.lo = self.pe.image_base + self.text.va
        self.hi = self.lo + self.text.vsize
        self.code = self.pe.read(self.text.va, self.text.vsize)

    def in_text(self, a):
        return self.lo <= a < self.hi

    def decode(self, a):
        """The instruction at an address, or None when it's outside .text or not one we know"""
        return x86len.decode(self.code, a - self.lo) if self.in_text(a) else None

    def dword(self, a):
        return self.pe.u32(a - self.pe.image_base)

    def value(self, offset):
        """The 4 bytes at an operand's offset in .text (what x86len gives)"""
        return int.from_bytes(self.code[offset:offset + 4], 'little')

    def inside(self, a, known):
        """Is this address inside a known instruction, but not at its start?"""
        for b in range(a - 1, a - 16, -1):
            if b in known:
                i = self.decode(b)
                return bool(i and b + i.size > a)
        return False


def table_jump(p, i):
    """jmp dword ptr [reg*4 + table]: the table's address, else None"""
    if i.op != 0xff or i.kind != 'ijmp' or i.modrm >> 6 or i.modrm & 7 != 4:
        return None
    sib = p.code[i.disp - 1] if i.disp is not None else 0
    if sib >> 6 != 2 or sib & 7 != 5 or (sib >> 3) & 7 == 4:
        return None
    return p.value(i.disp)
