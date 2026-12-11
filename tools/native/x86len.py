"""A small x86 (32-bit) instruction reader: lengths, branch targets and where the 4-byte operands are.

decode(code, pos) -> Insn, or None for a byte sequence this reader does not know (callers treat that as a
failure, never as data). It needs no extra Python package (first written for another decomp, where it was checked
against llvm-objdump over every game function)."""
import os
import struct
import sys
from collections import namedtuple

# kind: 'call', 'jmp', 'jcc' (relative), 'ret', 'ijmp', 'icall' (through memory or a register), or ''
# rel: offset of the relative operand's bytes and its size; disp, imm: offsets of 4-byte operands (or None)
# mem: True when the disp is a plain [address] or [address + register]; modrm: the ModRM byte (or None)
Insn = namedtuple('Insn', 'pos size op kind rel relsize disp imm modrm')

NONE, MODRM = 0, 1
_one = {}


def _set(codes, modrm, imm):
    for c in codes:
        _one[c] = (modrm, imm)


for base in range(0, 0x40, 8):                       # add or adc sbb and sub xor cmp
    _set(range(base, base + 4), MODRM, 0)
    _set([base + 4], NONE, 1)
    _set([base + 5], NONE, 'z')
_set([0x27, 0x2f, 0x37, 0x3f, 0x60, 0x61, *range(0x40, 0x60)], NONE, 0)
_set([0x68], NONE, 'z'); _set([0x6a], NONE, 1); _set([0x69], MODRM, 'z'); _set([0x6b], MODRM, 1)
_set(range(0x70, 0x80), NONE, 'rel1')
_set([0x80, 0x83, 0xc0, 0xc1, 0xc6], MODRM, 1); _set([0x81, 0xc7], MODRM, 'z')
_set([*range(0x84, 0x90), 0xd0, 0xd1, 0xd2, 0xd3, *range(0xd8, 0xe0), 0xfe, 0xff, 0x63], MODRM, 0)
_set([*range(0x90, 0x9a), *range(0x9b, 0xa0), *range(0xa4, 0xa8), *range(0xaa, 0xb0), 0xc3, 0xc9, 0xcc, 0xf4, 0xf5,
      *range(0xf8, 0xfe)], NONE, 0)
_set(range(0xa0, 0xa4), NONE, 'moffs'); _set([0xa8], NONE, 1); _set([0xa9], NONE, 'z')
_set(range(0xb0, 0xb8), NONE, 1); _set(range(0xb8, 0xc0), NONE, 'z')
_set([0xc2], NONE, 2); _set([0xcd], NONE, 1); _set([0xc8], NONE, 3)
_set(range(0xe0, 0xe4), NONE, 'rel1'); _set([0xe8, 0xe9], NONE, 'rel4'); _set([0xeb], NONE, 'rel1')
_set([0xf6, 0xf7], MODRM, 'test')
_two = {c: (MODRM, 0) for c in [0xa3, 0xa5, 0xab, 0xad, 0xaf, 0xb6, 0xb7, 0xbe, 0xbf, 0xb3, 0xbb, 0xbc, 0xbd, 0xc0, 0xc1,
                                *range(0x90, 0xa0)]}
_two.update({c: (MODRM, 1) for c in (0xa4, 0xac, 0xba)})
_two.update({c: (NONE, 0) for c in (0x31, 0xa2, *range(0xc8, 0xd0))})
_two.update({c: (NONE, 'rel4') for c in range(0x80, 0x90)})


def decode(b, start):
    n, p, size16 = len(b), start, False
    try:
        while b[p] in (0x66, 0xf2, 0xf3, 0x64, 0x65, 0x26, 0x2e, 0x36, 0x3e, 0xf0):
            size16 |= b[p] == 0x66
            p += 1
            if p - start > 4:
                return None
        op = b[p]
        p += 1
        if op == 0x0f:
            op = 0x0f00 | b[p]
            p += 1
            row = _two.get(op & 0xff)
        else:
            row = _one.get(op)
        if row is None:
            return None
        has, imm = row
        modrm = disp = immoff = rel = None
        relsize, kind = 0, ''
        if has:
            modrm = b[p]
            p += 1
            mod, rm = modrm >> 6, modrm & 7
            if mod != 3:
                if rm == 4:
                    sib = b[p]
                    p += 1
                    if sib & 7 == 5 and mod == 0:
                        disp = p
                elif rm == 5 and mod == 0:
                    disp = p
                if mod == 2:
                    disp = p
                if disp is not None:
                    p += 4
                elif mod == 1:
                    p += 1
        if imm == 'test':
            imm = (1 if op == 0xf6 else 'z') if (modrm >> 3) & 7 < 2 else 0
        if imm == 'z':
            if size16:
                p += 2
            else:
                immoff = p
                p += 4
        elif imm == 'moffs':
            disp = p
            p += 4
        elif imm in ('rel1', 'rel4'):
            if size16:
                return None
            rel, relsize = p, int(imm[3])
            p += relsize
            kind = 'call' if op == 0xe8 else 'jmp' if op in (0xe9, 0xeb) else 'jcc'
        else:
            p += imm
        if op in (0xc3, 0xc2):
            kind = 'ret'
        elif op == 0xff and (modrm >> 3) & 7 in (2, 4):
            kind = 'icall' if (modrm >> 3) & 7 == 2 else 'ijmp'
        elif op == 0xff and (modrm >> 3) & 7 in (3, 5, 7):
            return None
        if p > n:
            return None
        return Insn(start, p - start, op, kind, rel, relsize, disp, immoff, modrm)
    except IndexError:
        return None


def target(b, i, va):
    """the address a relative branch goes to; va: the address of b[0]"""
    v = struct.unpack_from('<i' if i.relsize == 4 else '<b', b, i.rel)[0]
    return (va + i.pos + i.size + v) & 0xffffffff


def sweep(b, start, end):
    """the instructions from start up to end exactly; None in the list's place when one is unknown or crosses end"""
    out, p = [], start
    while p < end:
        i = decode(b, p)
        if i is None or p + i.size > end:
            return out, p
        out.append(i)
        p += i.size
    return out, None
