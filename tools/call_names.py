#!/usr/bin/env python3
"""Calls by name in LOCO/*.cpp, and the calls by address the matching build compiles in their place.

The source calls the game's functions, the C library and Windows by name, as any C++ program does:
`Shower_Show(self, id)`, `crt_rand()`, `GetCapture()`. Visual C++ 5.0 must see each call where the original
makes it, through the callee's address, so before tools/decomp_match.py reads a file, to_addresses() writes
every such call as the address helper it stands for (decomp.h):
  - a game function (any `DECOMP_...(addr, Name)` mark in LOCO/): `call_this(addr, ...)` for member functions
    (the object first), `rt_call(addr, ...)` for the others; config/call_forms.tsv lists the few called another
    way than their mark says (`call_fn`, or `call_this` for an argument-less __cdecl function);
  - the C library and the iostream classes: their address; Windows: `call_import(slot, ...)` with the slot of
    its import (config/library_calls.tsv);
  - a cast written right before a call, `(u8)Name(...)`, is the result type the original reads:
    `call_this<u8>(addr, ...)`; without one the callee's own result type; a call that is a whole statement
    takes none;
  - `fn_ptr(Name)` and `fn_addr(Name)`, a function's number stored as data: `0x<addr>u` and `0x<addr>`; a
    function's bare name (the argument of new_object, base_ctor, ...) its address;
  - `// DECOMP_NAME Name = 0x...;`: the original's source declared a constant of that name there (each name
    declared counts for the order of operands): `static const u32 Name = 0x...;` again, and a Windows function
    of that name is called through it, `call_import(Name, ...)`;
  - a member function whose object goes unused (config/call_members.tsv): defined as the original's source
    did, without the object and with its own convention (`__stdcall`, `__cdecl`);
  - `#include "game/functions.h"` (the game's declarations of all its functions) is decomp.h alone;
  - each game function's definition is `static` again (the original's functions are all local to their
    object; the source leaves the keyword out so the game's own header can declare them for every file).
Usage: tools/call_names.py [--check] [file...]   prints the rewritten text, or with --check the number of calls
by name in each file."""
import glob
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
MARK = re.compile(r"^DECOMP_(\w+)\((0x[0-9a-fA-F]+), *(\w+)\)", re.M)
SCALAR = {"u8", "s8", "u16", "s16", "u32", "s32", "int", "bool", "char", "BOOL", "DWORD", "UINT", "LONG", "void"}
_names = {}


def _table(path):
    return [l.rstrip("\n").split("\t") for l in open(path).read().splitlines()[1:] if l.strip() and not l.startswith("#")]


def names(root=ROOT):
    """name -> (address, form, result type, game function?) for every function the source calls by name"""
    if root in _names:
        return _names[root]
    t = {}
    forms = {}
    p = os.path.join(root, "config/call_forms.tsv")
    if os.path.exists(p):
        forms = {r[1]: r[2] for r in _table(p)}
    p = os.path.join(root, "config/library_calls.tsv")
    if os.path.exists(p):
        for n, a, form, ret in _table(p):
            t[n] = (int(a, 16), form, ret, False)
    for f in sorted(glob.glob(os.path.join(root, "LOCO/*.cpp"))):
        s = open(f).read()
        for m in MARK.finditer(s):
            n = m.group(3)
            d = re.search(r"^(?:static\s+|inline\s+)*([A-Za-z_][\w<>:\* ]*?)[ \t]*\b%s\(" % n, s, re.M)
            ret = re.sub(r"^(static\s+|inline\s+)+", "", d.group(1)).strip() if d else "u32"
            form = forms.get(n) or ("rt_call" if m.group(1) in ("CDECL", "STDCALL") else "call_this")
            t[n] = (int(m.group(2), 16), form, re.sub(r"^struct\s+", "", ret), True)
    _names[root] = t
    return t


def members(root=ROOT):
    """address -> convention (stdcall, cdecl) of the member functions whose object goes unused
    (config/call_members.tsv): the original declares them without it, with that convention"""
    p = os.path.join(root, "config/call_members.tsv")
    return {int(r[0], 16): r[1].upper() for r in _table(p)} if os.path.exists(p) else {}


TOKEN = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'|^DECOMP_\w+\([^\n]*"
                   r"|\bfn_(ptr|addr)\(\s*(\w+)\s*\)|\b([A-Za-z_]\w*)\b", re.S | re.M)
CAST = re.compile(r"\(\s*((?:struct\s+)?[A-Za-z_]\w*(?:\s*<[^()]*>)?\s*[\*&]*)\s*\)\s*$")
DEF_LINE = re.compile(r"^(?:static\s+|inline\s+)*[A-Za-z_][\w<>:\*&,\s]*[\s\*&]$")


def _code(text):
    return re.sub(r"\\\n", "\n", re.sub(r"//[^\n]*|/\*.*?\*/|^[ \t]*#[^\n]*", "", text, flags=re.M | re.S))


def _close(s, i):
    """index of the parenthesis closing the one at s[i]"""
    dep = 0
    while i < len(s):
        c = s[i]
        if c in "\"'":
            i += 1
            while s[i] != c:
                i += 2 if s[i] == "\\" else 1
        elif s.startswith("//", i):
            i = s.index("\n", i)
        elif s.startswith("/*", i):
            i = s.index("*/", i) + 1
        elif c == "(":
            dep += 1
        elif c == ")":
            dep -= 1
            if dep == 0:
                return i
        i += 1
    return -1


def to_addresses(s, root=ROOT):
    """The text the matching build compiles: every call by name written as the call by address."""
    tab = names(root)
    # `// DECOMP_NAME OffsetRect = 0x00477374;`: a constant the original's source declared at this line (every
    # name declared counts for the order of operands), here a Windows function's import slot by its name
    named = dict((n, int(v, 16)) for n, v in re.findall(r"^[ \t]*// DECOMP_NAME (\w+) = 0x([0-9a-fA-F]+)", s, re.M))
    s = re.sub(r"^([ \t]*)// DECOMP_NAME (\w+ = 0x[0-9a-fA-F]+u?;)", r"\1static const u32 \2", s, flags=re.M)
    out = []
    i = 0
    edits = []   # (start, end, replacement) in s
    for m in TOKEN.finditer(s):
        if m.group(1):
            n = m.group(2)
            if n in tab and tab[n][3]:
                edits.append((m.start(), m.end(), "0x%08x%s" % (tab[n][0], "u" if m.group(1) == "ptr" else "")))
            continue
        n = m.group(3)
        if not n or n not in tab:
            continue
        a, form, ret, game = tab[n]
        st = m.start()
        before = s[:st]
        if re.search(r"(\.|->|::|\bstruct\s+|\bclass\s+|~)\s*$", before[-40:]):
            continue
        j = m.end()
        while j < len(s) and s[j] in " \t":
            j += 1
        line = before[before.rfind("\n") + 1:]
        if j < len(s) and s[j] == "(":
            if DEF_LINE.match(line) and not line.startswith((" ", "\t")):
                # the definition (or a declaration) of the function: the original's `static`
                if game and not re.search(r"\bstatic\b", line) and re.search(r"^DECOMP_\w+\(0x%08x," % a, s, re.M):
                    p = len(line) - len(line.lstrip())
                    k = st - len(line) + (len("inline ") if line.startswith("inline ") else 0)
                    edits.append((k, k, "static "))
                continue
            cl = _close(s, j)
            stmt = bool(re.search(r"(^|[;{}:]|\belse|\))\s*$", _code(before[-300:]))) and re.match(r"\s*;", s[cl + 1:])
            k = st
            tmpl = None
            c = CAST.search(before[-80:])
            if c:
                head = before[:len(before) - len(c.group(0))]
                # `(T)` right before the call is a cast, unless it is the condition of if / while / for / switch
                # (`if (ok) Name(...)`) or the parameter list of a macro (`#define F(x) Name(x)`)
                word = re.search(r"(\w*)\s*$", head).group(1)
                word = "" if word in ("return", "case", "else", "do") else word
                ty = re.sub(r"^struct\s+", "", c.group(1).strip())
                base = re.match(r"\w+", ty).group(0)
                if word == "" and base not in ("sizeof", "return"):
                    tmpl = c.group(1).strip()
                    k = st - len(c.group(0))
            if tmpl is None and not stmt and ret not in ("u32", "void"):
                tmpl = ret
            if tmpl in ("u32",):
                tmpl = None
            if tmpl and tmpl.endswith(">"):
                tmpl += " "
            empty = re.match(r"\(\s*\)", s[j:])
            target = "0x%08x" % a
            if form == "call_import" and named.get(n) == a:
                target = n   # by the constant's name, as the original's source
            rep = "%s%s(%s%s" % (form, "<%s>" % tmpl if tmpl else "", target, "" if empty else ", ")
            edits.append((k, j + 1, rep))
        elif game:
            if DEF_LINE.match(line) and not line.startswith((" ", "\t")):
                continue
            edits.append((st, m.end(), "0x%08x" % a))
    for k, e, rep in sorted(edits, reverse=True):
        s = s[:k] + rep + s[e:]
    # a member function whose object goes unused: its definition as the original's (no object, its own convention)
    for a, conv in members(root).items():
        m = re.search(r"^DECOMP_THISCALL\(0x%08x, *(\w+)\)" % a, s, re.M)
        if not m:
            continue
        s = s[:m.start()] + "DECOMP_%s(0x%08x, %s)" % (conv, a, m.group(1)) + s[m.end():]
        s = re.sub(r"^((?:static\s+|inline\s+)*[\w<>:\* ]+?[ \*&]%s\()u32 \w+(?:, *|(?=\)))" % m.group(1), r"\1", s, count=1, flags=re.M)
    return re.sub(r'^#include "game/functions\.h"', '#include "decomp/decomp.h"', s, flags=re.M)


if __name__ == "__main__":
    args = sys.argv[1:]
    check = "--check" in args
    files = [a for a in args if a != "--check"] or sorted(glob.glob(os.path.join(ROOT, "LOCO/*.cpp")))
    for f in files:
        t = open(f).read()
        r = to_addresses(t)
        if check:
            print("%s: %d calls by address" % (os.path.basename(f), len(re.findall(r"\b(call_this|rt_call|call_fn|call_import)\b", r))
                                               - len(re.findall(r"\b(call_this|rt_call|call_fn|call_import)\b", t))))
        else:
            sys.stdout.write(r)
