#!/usr/bin/env python3
"""The game's data as an object, made at build time from the player's own game/loco.exe (game data is never in the
repo): its .rdata and .data copied, .data's uninitialized tail as .bss, and every data name the compiled objects use
(`g_<addr>_<type>` globals, `a_<addr>` address names) defined at its original place.
Whole sections for now; a later step could keep only the game's part (the libraries bring their own data).

    make(exe_bytes, names, path) -> (placed names, names it could not place)"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from coff import orig_reader, write_coff, ALIGN

NAME = re.compile(r'^(?:\?g_|_a_)([0-9a-f]{8})(?:_|$)')


def data_address(name):
    m = NAME.match(name)
    return int(m.group(1), 16) if m else None


def make(exe, names, path):
    secs, at = orig_reader(exe)
    parts = []   # (section name, characteristics, start, initialized size, total size)
    for name, va, vs, rp, rs in secs:
        if name == '.rdata':
            parts.append(('.rdata', 0x40000040, va, max(vs, rs), max(vs, rs)))
        elif name == '.data':
            parts.append(('.data', 0xc0000040, va, min(vs, rs), max(vs, rs)))
    sections, placed, left = [], [], []
    syms = {i: [] for i in range(len(parts) * 2)}
    for n in sorted(names):
        a = data_address(n)
        for i, (sect, ch, va, init, total) in enumerate(parts):
            if va <= a < va + init:
                syms[2 * i].append((n, a - va, False)); placed.append(n); break
            if va + init <= a < va + total:
                syms[2 * i + 1].append((n, a - va - init, False)); placed.append(n); break
        else:
            left.append(n)
    for i, (sect, ch, va, init, total) in enumerate(parts):
        sections.append(dict(name=sect, ch=ch | ALIGN[16], data=at(va, init), syms=syms[2 * i]))
        if total > init:
            sections.append(dict(name='.bss', ch=0xc0000080 | ALIGN[16], bss=total - init, syms=syms[2 * i + 1]))
    write_coff(path, sections, [], {})
    return placed, left
