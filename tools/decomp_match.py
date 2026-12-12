#!/usr/bin/env python3
"""Per-function byte comparison.

Compiles every readable function in LOCO/funcs_*.cpp with Visual C++ 5.0
(tools/vc5.sh) and compares the result with the original's bytes in loco.exe.

How the readable source reaches the old compiler: the files are compiled as they
are, with include/vc5/decomp/decomp.h standing in for decomp.h (P<T> becomes
a real pointer). This script rewrites only what C++ 5.0 can't express:
  - each registered function becomes an exported function named after its
    address (M_00436a10), with the original's calling convention; a thiscall
    function becomes a member function whose `this` is the first parameter;
  - G<T>(addr) becomes the variable at that fixed address (exact bytes, as the
    original was linked there); a constant in a pointer form (P<T>(K), str_ptr,
    a call's object ...) becomes the name a_<addr> (rewrite_addresses);
  - calls by address (call_this, rt_call, call_import, call_virtual) become calls
    to declared functions named after the target (F_/C_<addr>), so the check
    can see that each call goes where the original's does.
A function the old compiler rejects (lambdas, `auto`, ...) is reported with its
first error and counted as not matching; the rest of its file still compiles.

Comparison: byte for byte, except the 4 bytes a relocation fills in (call
targets, globals by symbol, strings, jump tables). Those are checked where the
target is known (calls named by address, jump tables inside the function) and
masked otherwise. A function matches when every byte agrees and it has the same
length; otherwise the report gives the share of identical instructions.

Usage: decomp_match.py [-v] [--flags "/O2 /MT"] [addr...]
Writes build/match_results.tsv and
build/match/report.txt; -v prints both disassemblies for each listed address.
"""
import difflib
import glob
import multiprocessing
import os
import re
import struct
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

# DECOMP_ROOT: compare another checkout (e.g. a second working copy) with this copy of the tool
ROOT = os.environ.get("DECOMP_ROOT") or os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.environ.get("DECOMP_OUT") or os.path.join(ROOT, "build/match")   # DECOMP_OUT: another work folder (parallel searches); DECOMP_JOBS: at most this many compiles at once
EXE = os.path.join(ROOT, "game/loco.exe")

args = sys.argv[1:]
verbose = "-v" in args
args = [a for a in args if a != "-v"]
flags = "/O2 /MT"  # /MT: the original linked the multithreaded LIBCMT and LIBCIMT
use_shims = "--shims" in args  # the older way: a wrapper that inlines the function
args = [a for a in args if a != "--shims"]
if "--flags" in args:
    i = args.index("--flags")
    flags = args[i + 1]
    del args[i:i + 2]
only = {int(a, 16) for a in args}

from program import table   # a config table's lines after its header row

# ---- the original: function extents and conventions (config/functions.tsv) ----
# One row per function of the original's code: its first and last instruction (first..end), whether it is a catch
# block, the import slot of a thunk (JMP [slot] as its first instruction), the n of its RET n instructions, and for a
# catch block the continuation addresses it returns (MOV EAX, <continuation>; RET).
# A try's catch blocks are listed as their own functions (kind catch) right after the function's code, where Visual
# C++ 5.0 puts them too. They belong to it. Where the try/catch is followed by more code, Visual C++ 5.0
# puts that code after the catch blocks, and it is listed as another function (0040a0da after the catch block at
# 0040a0d4), sometimes starting a few bytes later (0043dbb1/0043dbb4): it belongs to the function too.
extent, insns, rets = {}, {}, {}
thunks = {}
catch_starts, catch_cont = {}, {}
for line in table(os.path.join(ROOT, "config/functions.tsv")):
    start, first, end, kind, slot, pops, conts = line.rstrip("\n").split("\t")
    if start == "start":
        continue
    cur = int(start, 16)
    insns[cur] = True
    if first != "-":
        extent[cur] = (int(first, 16), int(end, 16))
    else:
        extent.pop(cur, None)
    thunks.pop(cur, None)
    if slot != "-":
        thunks[cur] = int(slot, 16)
    if pops != "-":
        rets[cur] = {int(v, 16) for v in pops.split(",")}
    if kind == "catch":
        if cur in extent:
            catch_starts[cur] = extent[cur][1]
        if conts != "-":
            catch_cont.setdefault(cur, []).extend(int(v, 16) for v in conts.split(","))
starts = sorted(extent)
for f in starts:
    if f in catch_starts:
        continue
    st, en = extent[f]
    conts = []
    while en in catch_starts:
        conts += catch_cont.get(en, [])
        en = catch_starts[en]
    while conts and max(conts) >= en:
        nxt = [g for g in starts if en <= g <= max(conts) + 8]
        if not nxt:
            break
        en = max(en, extent[max(nxt)][1])
        while en in catch_starts:
            conts += catch_cont.get(en, [])
            en = catch_starts[en]
    extent[f] = (st, en)
# The pieces folded into a function above (catch blocks and the code after them), for the tools that
# count functions and bytes (decomp_progress.py, census.py): piece<TAB>function, build/match_parts.tsv.
import bisect
_parts = []
for f in starts:
    if f not in catch_starts:
        _parts += [(g, f) for g in starts[bisect.bisect_right(starts, f):bisect.bisect_left(starts, extent[f][1])]]
try:
    _tmp = os.path.join(ROOT, "build/match_parts.tsv.%d" % os.getpid())
    with open(_tmp, "w") as _f:
        _f.write("".join("%08x\t%08x\n" % p for p in _parts))
    os.replace(_tmp, os.path.join(ROOT, "build/match_parts.tsv"))
except OSError:
    pass

exe = open(EXE, "rb").read()
pe = struct.unpack_from("<I", exe, 0x3C)[0]
nsec = struct.unpack_from("<H", exe, pe + 6)[0]
sectab = pe + 24 + struct.unpack_from("<H", exe, pe + 20)[0]


def orig_bytes(va, n):
    for i in range(nsec):
        _, vs, vaddr, rs, rp = struct.unpack_from("<8sIIII", exe, sectab + 40 * i)
        if vaddr <= va - 0x400000 < vaddr + max(vs, rs):
            o = rp + va - 0x400000 - vaddr
            return exe[o:o + n]
    raise ValueError("%08x not in the file" % va)


def callee_pops(addr):
    """Bytes of stack arguments the function at addr pops (RET n), or None if unknown."""
    r = rets.get(addr)
    if r:
        return max(r)
    if addr in thunks and "wsprintf" not in iat.get(thunks[addr], ""):
        return 4  # a thunk (JMP [import slot]) to a stdcall import: callee pops its arguments
    return None if addr not in insns else 0


import_names_on = os.environ.get("DECOMP_IMPORT_NAMES", "1") != "0"


def import_slot(sym):
    """The IAT slot an import symbol of ours stands for: __imp__I_<slot>_n, or the import's real name
    (__imp__RegCloseKey@4, __imp__wsprintfA), by config/iat.tsv; None for anything else."""
    m = re.match(r"__imp__I_([0-9a-f]{8})_", sym)
    if m:
        return int(m.group(1), 16)
    m = re.match(r"__imp__(\w+?)(@\d+)?$", sym)
    return iat_slot.get(m.group(1)) if m else None
iat = {}
for line in table(os.path.join(ROOT, "config/iat.tsv")):
    a, dll, name = line.rstrip("\n").split("\t")[:3]
    iat[int(a, 16)] = name
iat_slot = {n: a for a, n in iat.items()}

# ---- source scanning helpers ----


def skip_to_match(s, i):
    """s[i] is an opening bracket; returns the index just past its partner."""
    pairs = {"(": ")", "{": "}", "[": "]", "<": ">"}
    stack = [pairs[s[i]]]
    i += 1
    while i < len(s) and stack:
        c = s[i]
        if s.startswith("//", i):
            i = s.index("\n", i)
            continue
        if s.startswith("/*", i):
            i = s.index("*/", i) + 2
            continue
        if c in "\"'":
            j = i + 1
            while s[j] != c:
                j += 2 if s[j] == "\\" else 1
            i = j + 1
            continue
        if stack[-1] == ">" and c not in "<>":
            if c in "(;{":  # not a template argument list after all
                return -1
        if c in "({[" or (c == "<" and stack[-1] == ">"):
            stack.append(pairs[c])
        elif c == stack[-1]:
            stack.pop()
        i += 1
    return i


def split_args(s):
    """Splits a call's argument text on top-level commas."""
    out, depth, start, i = [], 0, 0, 0
    while i < len(s):
        c = s[i]
        if c in "\"'":
            j = i + 1
            while s[j] != c:
                j += 2 if s[j] == "\\" else 1
            i = j + 1
            continue
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == "<" and re.match(r"<[\w\s\*,<>:]*>\s*[\(\w]", s[i:]) and re.search(r"\b(P|G|ARRT)\s*$", s[:i]):
            depth += 1  # template brackets of P<...>
        elif c == ">" and depth > 0 and re.search(r"<[\w\s\*,]*$", s[:i]):
            depth -= 1
        elif c == "," and depth == 0:
            out.append(s[start:i].strip())
            start = i + 1
        i += 1
    if s.strip():
        out.append(s[start:].strip())
    return out


INCLUDE_LINE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"decomp/decomp\.h"', re.M)


def drop_include(text):
    """The file's own `#include "decomp/decomp.h"` line (the first real one, never the text in a
    comment) blanked: the rewrite puts it, then the declarations, in front. Line numbers stay."""
    m = INCLUDE_LINE.search(text)
    return text[:m.start()] + text[m.end():] if m else text


def in_line_comment(s, pos):
    """True when s[pos] follows a // on its own line (outside a string)."""
    i = s.rfind("\n", 0, pos) + 1
    while i < pos:
        c = s[i]
        if c in "\"'":
            j = i + 1
            while j < pos and s[j] != c and s[j] != "\n":
                j += 2 if s[j] == "\\" else 1
            i = j + 1
            continue
        if s.startswith("//", i):
            return True
        i += 1
    return False


def in_comment(s, pos):
    """True when s[pos] is inside a // or /* */ comment: a note can name a call
    (`// handle new_object (syntax error)`) that is no call."""
    o = s.rfind("/*", 0, pos)
    if o >= 0 and s.find("*/", o + 2, pos) < 0 and not in_line_comment(s, o):
        return True
    return in_line_comment(s, pos)


def find_calls(s, name, typed=False):
    """(start, end, args_text[, result type]) of each call `name(...)` or
    `name<T>(...)` in s, outermost first (none inside comments)."""
    for m in re.finditer(r"\b%s\s*(?:<\s*([\w\s\*]+?)\s*>)?\s*\(" % name, s):
        if m.start() and (s[m.start() - 1] in ".>" or s[m.start() - 1].isalnum()):
            continue
        if in_comment(s, m.start()):
            continue
        o = m.end() - 1
        e = skip_to_match(s, o)
        if typed:
            yield m.start(), e, s[o + 1:e - 1], m.group(1) or "u32"
        else:
            yield m.start(), e, s[o + 1:e - 1]


def const_value(text, consts):
    t = text.strip().rstrip("u").rstrip("U")
    if re.fullmatch(r"0[xX][0-9a-fA-F]+", t):
        return int(t, 16)
    if re.fullmatch(r"0[0-7]*", t):  # C: a leading 0 is octal (00443670 is not 0x00443670)
        return int(t, 8)
    if re.fullmatch(r"[1-9]\d*", t):
        return int(t)
    return consts.get(text.strip())


# ---- rewriting one source file for Visual C++ 5.0 ----
decls = []  # declarations of call targets, emitted before the source
declared = set()
f_params = {}  # F_<addr> declaration -> its parameter count, for the file being prepared
varargs_slots = set()  # imports declared once as varargs in this file (`// DECOMP_VARARGS 0x...`)


def declare(key, text):
    if key not in declared:
        declared.add(key)
        decls.append(text)


def u32_params(n):
    return ", ".join("u32" for _ in range(n))


CALL_HELPERS = ("call_this", "call_this_as", "rt_call", "call_fn", "call_import", "call_virtual", "call_method", "call_cdecl", "call_stdcall", "call_iface")


stmt_call = [False]


def rewrite_calls(s, consts):
    """Replaces calls by address with calls to declared functions, innermost first."""
    changed = True
    while changed:
        changed = False
        for name in CALL_HELPERS:
            calls = list(find_calls(s, name, typed=True))
            # innermost: a call whose argument text contains no other helper call
            for st, en, inner, rtype in calls:
                if re.search(r"\b(%s)\s*(<[^>]*>)?\s*\(" % "|".join(CALL_HELPERS), inner):
                    continue
                a = split_args(inner)
                # a call that is a whole statement (its result unused)
                stmt_call[0] = bool(re.search(r"(^|[;{}:]|\belse|\))\s*$", s[:st][-200:]) and re.match(r"\s*;", s[en:]))
                call_pos[0] = (s, st)
                rep = rewrite_one(name, a, consts, rtype)
                call_pos[0] = None
                s = s[:st] + rep + s[en:]
                changed = True
                break
            if changed:
                break
    return s


rect_vars = {}  # names declared `Rect x` / `Point x` in the file being prepared
byval_structs = set()  # small structs named by a `// DECOMP_BYVAL Name` line: passed by value as *P<Name>(...)


def is_rect(x):
    """An argument passed as a 16-byte Rect by value: *P<Rect>(...) or a Rect variable."""
    x = x.strip()
    return byval_type(x) is not None


def byval_type(x):
    """Rect or Point passed by value: *P<Rect>(...), a variable of that type, or a
    value built in the call, Rect(l, t, r, b) / Point(x, y) (RectC / PointC: the
    compiler builds those straight in the argument slots)."""
    x = x.strip()
    m = re.match(r"^(Rect|Point)\s*\(", x)
    if m and skip_to_match(x, m.end() - 1) == len(x):
        # declared only in files that use it: its mere presence changed the
        # register choice in another function of the same file (00458350)
        declare(m.group(1) + "C", BYVAL_CTORS[m.group(1) + "C"])
        return m.group(1) + "C"
    m = re.match(r"^\*\s*\(\((Rect|Point)\*\)", x)
    if m:
        return m.group(1)
    # a small struct of the file passed by value (`// DECOMP_BYVAL Name`): the callee is
    # declared with that parameter type (the struct is declared ahead for it)
    m = re.match(r"^\*\s*\(\((\w+)\*\)", x)
    if m and m.group(1) in byval_structs:
        declare("byval_" + m.group(1), "struct %s;" % m.group(1))
        return m.group(1)
    # call_this<Point>(...) / call_this<Rect>(...) as the argument (already rewritten,
    # innermost first): the struct it returns is passed on by value
    m = re.match(r"^\(\(C_[0-9a-f]{8}_\d+_(Rect|Point)(_\w*)?\*\)", x)
    if m and skip_to_match(x, x.index("->f(") + 3) == len(x):
        return m.group(1)
    # the same by the callee's own name: ((M_<addr>*)(u32)(obj))->f(...), a struct result of its own type
    m = re.match(r"^\(\(M_([0-9a-f]{8})\*\)", x)
    if m and "->f(" in x and skip_to_match(x, x.index("->f(") + 3) == len(x):
        r = (callees().get(int(m.group(1), 16)) or {}).get("ret")
        if r in ("Rect", "Point"):
            return r
    # the same with a cast to its type: ((Point)(((M_<addr>*)(u32)(obj))->f(...)))
    m = re.match(r"^\(\((Rect|Point)\)\(\(\(M_[0-9a-f]{8}\*\)", x)
    if m and skip_to_match(x, 0) == len(x):
        return m.group(1)
    m = re.match(r"^g_[0-9a-f]{8}_(Rect|Point)$", x)
    if m:
        # a global of that type by value (G<Rect>(addr)): the rewrite's name says its type (a file's
        # `// Rect g_..._Rect;` note no longer has to be in the same file)
        return m.group(1)
    t = rect_vars.get(x)
    if t and call_pos[0] is not None and rect_scoped[0] and not x.startswith("g_"):
        # only a variable of the function the call is in (or of the file's scope); the
        # same name can be a Rect in one function and a Point in another (rect_vars keeps the last)
        s_, st = call_pos[0]
        h = max(s_.rfind("\n}", 0, st), 0)
        for t in (t, "Point" if t == "Rect" else "Rect"):
            if re.search(r"\b%s\s*&?\s*%s\s*[;=(,)]" % (t, re.escape(x)), s_[h:st]) or \
                    re.search(r"^%s\s+%s\s*[;=(,)]" % (t, re.escape(x)), s_[:st], re.M):
                return t
        return None
    return t


call_pos = [None]      # (text, offset) of the call being rewritten
rect_scoped = [os.environ.get("DECOMP_RECT_SCOPE", "1") != "0"]


def narrow_type(x):
    """An argument written with a leading cast to a narrow type, (u8)x or (s16)x:
    the callee is declared with that parameter type (the original pushes the
    register with whatever its upper bits hold, without widening it first).
    (int)x declares an int parameter: without the u32 cast VC5 keeps signed
    arithmetic like (x << 4) - 16 as written (00434d70)."""
    m = re.match(r"^\((u8|s8|u16|s16|bool|int)\)", x.strip())
    if m and skip_to_match(x.strip(), 0) == m.end():
        return m.group(1)
    return None


def arg_types(args):
    return [byval_type(x) or narrow_type(x) or "u32" for x in args]


def params_of(args):
    return ", ".join(arg_types(args)) or "void"


def sig_key(args):
    t = arg_types(args)
    if all(x == "u32" for x in t):
        return ""
    return "_" + "".join({"Rect": "r", "Point": "p", "RectC": "R", "PointC": "P", "u8": "b", "s8": "c", "u16": "w", "s16": "s", "bool": "z"}.get(x, "x" if x in byval_structs else "u") for x in t)


# Rect(l, t, r, b) / Point(x, y) written as a call argument: their inline
# constructor builds the value straight in the argument slots (sub esp, 10h;
# mov ebp, esp; four stores), as the original's did.
BYVAL_CTORS = {
    # derived from Rect, so a callee called by name with a Rect parameter takes it too
    # (0042b050); the same code, built in the argument slots
    "RectC": "struct RectC : Rect { "
             "RectC(s32 l, s32 t, s32 r, s32 b) { left = l; right = r; top = t; bottom = b; } };",  # this store order: 00431a10
    "PointC": "struct PointC { s32 x, y; PointC(s32 x_, s32 y_) { x = x_; y = y_; } };",
}


def raw_object(x):
    """The object of a member or virtual call written as a raw pointer, `self.n() + 0x178`: P<T>'s n() becomes
    its member p, so VC5 sees plain pointer arithmetic on the base (self.p + 178h) and knows the object's
    vtable at [esi+178h] is not the byte just stored at [esi+0ADh]; it may then load the vtable before that
    store, as the original's member objects did (0044a250). Through P<T>'s operator+ (`self + 0x178`) or
    n() as a call, the store and the vtable load stay in source order."""
    return re.sub(r"\.\s*n\s*\(\s*\)", ".p", x)


def rewrite_one(name, a, consts, rtype="u32"):
    if name == "call_this_as":
        # `call_this_as<T>(addr, obj, args)` (a statement): the same direct call, made through the callee's member
        # function pointer cast to return T. Same bytes; C2's cross-jump compare (00432d96) sees the call's
        # return size (T's), so two identical tails ending in this call and a plain one are kept apart.
        rep = rewrite_one("call_this", a, consts, "void")
        m = re.match(r"^\(\((\w+)\*\)\(u32\)\(", rep)
        e = rep.rfind(")->f(")
        d = [t for t in decls if m and re.search(r"\bstruct %s \{ \w+ f\(" % m.group(1), t)]
        if not (m and e > 0 and rep.endswith(")") and d):
            raise SystemExit("call_this_as: not a direct member call: " + rep)
        cls = m.group(1)
        params = re.search(r"\bstruct %s \{ \w+ f\(([^()]*)\); \};" % cls, d[0]).group(1)
        return "(%s->*((%s (%s::*)(%s))&%s::f))%s" % (rep[:e + 1], rtype, cls, params, cls, rep[e + 4:])
    if name == "call_this" and len(a) > 1:
        a = [a[0], raw_object(a[1])] + a[2:]
    elif name in ("call_virtual", "call_method", "call_iface") and a:
        a = [raw_object(a[0])] + a[1:]

    def cast(x):
        t = byval_type(x)
        if t in ("RectC", "PointC"):
            return t + x.strip()[len(t) - 1:]
        return x if t or narrow_type(x) else "(u32)(%s)" % x
    if name == "call_this":
        tgt = const_value(a[0], consts)
        rest = a[2:]
        if tgt is None:
            return "rt_call_unknown(%s, %s)" % (", ".join(a), "0")
        key = "C_%08x_%d%s%s" % (tgt, len(rest), "" if rtype == "u32" else "_" + re.sub(r"\W", "", rtype), sig_key(rest))
        old_decl = "struct %s { %s f(%s); };" % (key, rtype, params_of(rest))
        if library_names and tgt in IOS_MEMBERS:
            cls, meth, types, res = IOS_MEMBERS[tgt]
            ios_declare(key, old_decl)
            call = "((%s*)(u32)(%s))->%s(%s)" % (cls, a[1], meth, ", ".join(ios_arg(t, x) for t, x in zip(types, rest)))
            if res == "void":
                return "(%s, 0u)" % call
            return "((%s)&%s)" % (rtype, call) if res == "ref" else "((%s)%s)" % (rtype, call)
        cal = callees().get(tgt) if call_names_on else None
        if (cal and cal["conv"] == "DESTRUCTOR" and tgt in class_of_dtor and not rest and cal["file"] == current_file[0]
                and tgt not in dtor_set):
            # a direct call of a DECOMP_DESTRUCTOR of this file: its class is declared in front (destructor_head)
            cls = class_of_dtor[tgt][0]
            declared.add("dtorfront_" + cls)
            declare(key, "")
            return "(((%s*)(u32)(%s))->%s::~%s(), 0u)" % (cls, a[1], cls, cls)
        if cal and (cal["conv"] == "DESTRUCTOR" or tgt in dtor_set) and tgt in class_of_dtor and not rest and (
                cal["file"] != current_file[0] or tgt in dtor_set):
            # a direct call of a class's destructor (its own name, not through the vtable)
            cls, virt = class_of_dtor[tgt]
            if defines_class(cls):
                class_struct(cls)
                declare(key, "")
            elif ctor_defined_here(cls):
                declare(key, "")   # the file's DECOMP_CONSTRUCTOR defines the class (struct M_<ctor>), ahead of this call
            elif use_class(cls):
                declare(key, "")
            elif "class_" + cls not in declared:
                declared.add("class_" + cls)
                declare(key, "struct %s { %s~%s(); };" % (cls, "virtual " if virt else "", cls))
            else:
                declare(key, "")
            call = "((%s*)(u32)(%s))->%s::~%s()" % (cls, a[1], cls, cls)
            return "(%s, 0u)" % call
        if (cal and cal["conv"] == "THISCALL" and tgt in ctor_set and tgt in class_of_ctor and len(rest) == len(cal["params"])
                and dtor_of_class.get(class_of_ctor[tgt]) in dtor_set):
            # a direct call of the constructor of a class with a __thiscall destructor: `p->cls::cls(args)`
            cls = class_of_ctor[tgt]
            if defines_class(cls):
                class_struct(cls)
                cls_ok = True
            else:
                cls_ok = bool(use_class(cls))
            if cls_ok:
                declare(key, "")
                call = "((%s*)(u32)(%s))->%s::%s(%s)" % (cls, a[1], cls, cls, ", ".join(typed_args(cal["params"], rest)))
                return "(%s, 0u)" % call
        if (cal and cal["conv"] == "THISCALL" and tgt in ctor_set and tgt not in class_of_ctor and cal["ok"]
                and len(rest) == len(cal["params"]) and all(t in PLAIN_TYPES for t in cal["params"])
                and (cal["file"] == current_file[0] or "ctorcls_%08x" % tgt in declared or
                     not any(k + "M_%08x" % tgt in declared for k in ("class_", "ucls_", "newcls_", "newdt_")))):
            # a direct call of a constructor of config/ctor_names.txt (no class of its own): `p->M_<addr>::M_<addr>(args)`
            # (its file or another: the callee is exported as that constructor either way; 00461610)
            if "ctorcls_%08x" % tgt not in declared:
                declared.add("ctorcls_%08x" % tgt)
                declared.add("class_M_%08x" % tgt)
                declare(key, "struct M_%08x { M_%08x(%s); };" % (tgt, tgt, ", ".join(cal["params"])))
            else:
                declare(key, "")
            call = "((M_%08x*)(u32)(%s))->M_%08x::M_%08x(%s)" % (tgt, a[1], tgt, tgt, ", ".join(typed_args(cal["params"], rest)))
            return "(%s, 0u)" % call
        if (cal and cal["conv"] == "CONSTRUCTOR" and cal["ok"] and cal["file"] != current_file[0]
                and len(rest) == len(cal["params"])):
            # a direct call of a DECOMP_CONSTRUCTOR (a global object's start-up stub, a base built by hand):
            # `p->cls::cls(args)`, the class by its own name
            cls = class_of_ctor.get(tgt, "M_%08x" % tgt)
            cls_ok = bool(use_class(cls)) if cls in dtor_of_class else False
            if not cls_ok and cls not in dtor_of_class and not any(k + cls in declared for k in ("class_", "ucls_", "newcls_")):
                declared.add("class_" + cls)
                declare("ctorcall_" + cls, "%s struct %s { %s(%s); };" % (cal["decls"], cls, cls, ", ".join(cal["params"])))
                cls_ok = True
            if cls_ok:
                declare(key, "")
                call = "((%s*)(u32)(%s))->%s::%s(%s)" % (cls, a[1], cls, cls, ", ".join(typed_args(cal["params"], rest)))
                return "(%s, 0u)" % call
        cal = cal if cal and (call_set is None or tgt in call_set) else None
        if cal and any(t in ("Rect", "Point") and byval_type(x) in byval_structs for t, x in zip(cal["params"], rest)):
            # a `// DECOMP_BYVAL` struct where the callee takes a Rect/Point: that type is a stand-in that keeps C2
            # from cross-jumping identical tails, so this call stays by number (no file needs it now:
            # 0041ac10 calls by name with `call_this_as<u8>`, which keeps the tails apart through the return size)
            cal = None
        if cal and cal["conv"] == "THISCALL" and local_ok(cal) and len(cal["params"]) == len(rest):
            # by the callee's own name and types: its export M_<addr>::f
            for t in cal["params"]:
                if t in ("RectC", "PointC"):
                    declare(t, BYVAL_CTORS[t])
            if "M_struct_%08x" % tgt not in declared:
                declared.add("M_struct_%08x" % tgt)
                declare(key, "%s struct M_%08x { %s f(%s); };" % (cal["decls"], tgt, cal["ret"], ", ".join(cal["params"])))
            else:
                declare(key, old_decl)
            args = []
            for t, x in zip(cal["params"], rest):
                if re.match(r"P\s*<", t):
                    args.append("%s((u32)(%s))" % (t, x))
                elif t.endswith("*"):
                    args.append("(%s)(u32)(%s)" % (t, x))
                elif t in ("RectC", "PointC"):
                    # a callee taking the built-in-place type: Point(x, y) as is, a PointC variable as is
                    declare(t, BYVAL_CTORS[t])
                    args.append(cast(x) if byval_type(x) == t else x)
                elif t in ("Rect", "Point"):
                    args.append(cast(x))
                elif t in byval_structs and byval_type(x) == t:
                    # a `// DECOMP_BYVAL` struct of the callee's own type: passed as is (a cast to it would copy
                    # it into a temporary first, through its stack slot)
                    args.append(x)
                else:
                    args.append("(%s)(%s)" % (t, x))
            call = "((M_%08x*)(u32)(%s))->f(%s)" % (tgt, a[1], ", ".join(args))
            if rtype == cal["ret"] and cal["ret"] != "void" and not re.match(r"^(u8|s8|u16|s16|u32|s32|bool|int)$", rtype):
                # a struct result of the callee's own type: no cast (a cast copies it through the returned pointer)
                return call
            if cal["ret"] == "void":
                # a void callee whose result the source reads (the host's emulated EAX, leave_eax): no value in
                # the compile; dead there unless the caller returns it (then the caller is void too)
                return call if stmt_call[0] or rtype == "void" else "(%s, (%s)0)" % (call, rtype)
            return "((%s)(%s))" % (rtype, call)
        if library_names and tgt in IOS_DTORS:
            cls, vb = IOS_DTORS[tgt]
            ios_declare(key, old_decl)
            return "(((%s*)((u32)(%s) - %d))->%s::~%s(), 0u)" % (cls, a[1], vb, cls, cls)
        declare(key, old_decl)
        return "((%s*)(u32)(%s))->f(%s)" % (key, a[1], ", ".join(cast(x) for x in rest))
    if name in ("rt_call", "call_fn"):
        tgt = const_value(a[0], consts)
        rest = a[1:]
        if tgt is None:  # through a pointer: COM methods (stdcall)
            return "((u32 (__stdcall*)(%s))(u32)(%s))(%s)" % (u32_params(len(rest)), a[0], ", ".join(cast(x) for x in rest))
        pops = callee_pops(tgt)
        conv = "__stdcall" if pops else "__cdecl"
        key = "F_%08x" % tgt + ("" if rtype == "u32" else "_" + re.sub(r"\W", "", rtype)) + sig_key(rest)
        if key in f_params and f_params[key] != len(rest):
            key += "_n%d" % len(rest)  # a variadic callee (sprintf) called with other counts
        f_params.setdefault(key, len(rest))
        crt = CRT_C[0] <= tgt < CRT_C[1]
        lib = library_call(tgt, rest, rtype, cast, key,
                           '%s%s %s %s(%s);' % ('extern "C" ' if crt else "", rtype, conv, key, params_of(rest)))
        if lib is not None:
            return lib
        # C++ linkage, as the original's own functions had: with /GX the compiler
        # takes an extern "C" callee as one that can't throw, and drops a try around it.
        # The C runtime's functions (from 00466050 on) had C linkage, as its headers
        # declare them, so no state is opened for them (sscanf in 0041fb20)
        crt = CRT_C[0] <= tgt < CRT_C[1]
        cal = callees().get(tgt) if call_names_on and tgt in fn_set else None
        if cal and cal["conv"] in ("CDECL", "STDCALL") and cal["ok"] and len(cal["params"]) == len(rest):
            # by the callee's own name and types (C++ linkage: its export M_<addr>)
            cc = "__cdecl" if cal["conv"] == "CDECL" else "__stdcall"
            if "M_fn_%08x" % tgt not in declared:
                declared.add("M_fn_%08x" % tgt)
                declare(key, "%s %s %s M_%08x(%s);" % (cal["decls"], cal["ret"], cc, tgt, ", ".join(cal["params"])))
            else:
                declare(key, "")
            args = []
            for t, x in zip(cal["params"], rest):
                if re.match(r"P\s*<", t):
                    args.append("%s((u32)(%s))" % (t, x))
                elif t.endswith("*"):
                    args.append("(%s)(u32)(%s)" % (t, x))
                elif t in ("Rect", "Point"):
                    args.append(cast(x))
                else:
                    args.append("(%s)(%s)" % (t, x))
            call = "M_%08x(%s)" % (tgt, ", ".join(args))
            return call if cal["ret"] == "void" else "((%s)(%s))" % (rtype, call)
        declare(key, '%s%s %s %s(%s);' % ('extern "C" ' if crt else "", rtype, conv, key, params_of(rest)))
        return "%s(%s)" % (key, ", ".join(cast(x) for x in rest))
    if name == "call_import":
        slot = const_value(a[0], consts)
        rest = a[1:]
        conv = "__cdecl" if "wsprintf" in iat.get(slot, "") else "__stdcall"
        if slot is None:
            return "(*(u32 (%s**)(%s))%s)(%s)" % (conv, u32_params(len(rest)) or "void", a[0], ", ".join(cast(x) for x in rest))
        # a declared import, as the original's (the compiler keeps a repeatedly
        # called import's address in a register); named by its slot
        # by the import's real name (config/iat.tsv) unless DECOMP_IMPORT_NAMES=0: the
        # same declaration in the same place, so the file's declarations stay as they were
        real = iat.get(slot) if import_names_on else None
        if slot in varargs_slots:
            # `// DECOMP_VARARGS <slot>`: one varargs declaration for every call of this import in
            # the file, as the original's wsprintfA: one address the compiler keeps in a register
            key = "I_%08x_v" % slot
            name = real or key
            declare(key, 'extern "C" __declspec(dllimport) u32 %s %s(u32, ...);' % (conv, name))
            return "%s(%s)" % (name, ", ".join(cast(x) for x in rest))
        key = "I_%08x_%d" % (slot, len(rest))
        name = real or key
        if real and "imp_" + real in declared and "imp_%s_%d" % (real, len(rest)) not in declared:
            if conv == "__stdcall":
                raise ValueError("import %s called with %d arguments and with another count in one file" % (real, len(rest)))
            # another argument list of one import (wsprintfA): the declaration as before, unused, and the call
            # through a cast of the name (the same call through the import's slot)
            declare(key, 'extern "C" __declspec(dllimport) u32 %s %s(%s);' % (conv, key, params_of(rest)))
            return "((u32 (%s*)(%s))%s)(%s)" % (conv, params_of(rest) or "void", real, ", ".join(cast(x) for x in rest))
        if real:
            declared.add("imp_" + real)
            declared.add("imp_%s_%d" % (real, len(rest)))
        declare(key, 'extern "C" __declspec(dllimport) u32 %s %s(%s);' % (conv, name, params_of(rest)))
        return "%s(%s)" % (name, ", ".join(cast(x) for x in rest))
    if name in ("call_cdecl", "call_stdcall"):
        # through a function pointer held in memory or a register
        conv = "__cdecl" if name == "call_cdecl" else "__stdcall"
        rest = a[1:]
        return "((%s (%s*)(%s))(u32)(%s))(%s)" % (rtype, conv, params_of(rest), a[0], ", ".join(cast(x) for x in rest))
    if name == "call_iface":
        # an interface (COM) method: stdcall, the object pushed as the first argument
        slot = const_value(a[1], consts)
        rest = a[2:]
        if slot is None:
            return "rt_call_unknown(0, %s)" % ", ".join(a)
        key = "S_%x_%d%s%s" % (slot, len(rest), "" if rtype == "u32" else "_" + re.sub(r"\W", "", rtype), sig_key(rest))
        vs = "".join("virtual u32 __stdcall v%d(); " % i for i in range(slot // 4))
        declare(key, "struct %s { %svirtual %s __stdcall f(%s); };" % (key, vs, rtype, params_of(rest)))
        return "((%s*)(u32)(%s))->f(%s)" % (key, a[0], ", ".join(cast(x) for x in rest))
    if name == "call_method":
        # a virtual call through one class shared by every call_method of the file:
        # calls on the same object then share one vtable load, as the original's did
        slot = const_value(a[1], consts)
        rest = a[2:]
        if slot is None:
            return "rt_call_unknown(0, %s)" % ", ".join(a)
        sig = (rtype, params_of(rest))
        if vm_slots.setdefault(slot, sig) != sig:
            raise ValueError("call_method slot %x used with two signatures in one file" % slot)
        return "((VM_*)(u32)(%s))->s%x(%s)" % (a[0], slot, ", ".join(cast(x) for x in rest))
    if name == "call_virtual":
        slot = const_value(a[1], consts)
        rest = a[2:]
        if slot is None:
            return "rt_call_unknown(0, %s)" % ", ".join(a)
        key = "V_%x_%d%s%s" % (slot, len(rest), "" if rtype == "u32" else "_" + re.sub(r"\W", "", rtype), sig_key(rest))
        vs = "".join("virtual u32 v%d(); " % i for i in range(slot // 4))
        declare(key, "struct %s { %svirtual %s f(%s); };" % (key, vs, rtype, params_of(rest)))
        return "((%s*)(u32)(%s))->f(%s)" % (key, a[0], ", ".join(cast(x) for x in rest))
    raise ValueError(name)


dtor_file_new = {}  # class -> (size, constructor parameter types) of a `new` in the file of its destructor
PLAIN_TYPES = ("u8", "s8", "u16", "s16", "u32", "s32", "bool")


new_here = {}   # constructor -> size: `new` of a class whose constructor is defined above in the file (rewrite_new)


def rewrite_new(s, consts):
    """new_object(size, ctor, args...) -> `new` of a class of that size whose constructor
    is ctor: with /GX the compiler opens the state that frees the memory if the
    constructor throws, and passes on the constructor's result (0 if new returned 0)."""
    for st, en, inner in reversed(list(find_calls(s, "new_object"))):
        a = split_args(inner)
        size, ctor = const_value(a[0], consts), const_value(a[1], consts)
        if a[1] in inline_classes:
            # a function of the file as the constructor: its class K_<name>
            rest = a[2:]
            args = ", ".join(x if byval_type(x) or narrow_type(x) else "(u32)(%s)" % x for x in rest)
            s = s[:st] + "((u32)new %s(%s))" % (kname(a[1]) if local_sized(a[1], size) else "K_%s_%x" % (a[1], size), args) + s[en:]
            continue
        if size is None or ctor is None:
            raise ValueError("new_object(size, ctor, ...): size and ctor must be constants")
        rest = a[2:]
        key = "N_%08x_%x%s" % (ctor, size, sig_key(rest) or "_%d" % len(rest))
        old_decl = "struct %s { char pad[%d]; %s(%s); };" % (key, size, key, params_of(rest))
        if library_names and ctor in IOS_CTORS:
            # the last argument is the 1 VC5 pushes to have the virtual base ios built
            cls, types = IOS_CTORS[ctor]
            if len(rest) != len(types) + 1 or const_value(rest[-1], consts) != 1:
                raise ValueError("new_object(%#x, %#x, ...): %s's arguments, then 1" % (size, ctor, cls))
            ios_declare(key, old_decl)
            s = s[:st] + "((u32)new %s(%s))" % (cls, ", ".join(ios_arg(t, x) for t, x in zip(types, rest))) + s[en:]
            continue
        cal = callees().get(ctor) if call_names_on and ctor in ctor_set else None
        cal_here = cal
        cls = class_of_ctor.get(ctor, "M_%08x" % ctor)
        if cls in dtor_of_class and (callees().get(dtor_of_class[cls]) or {}).get("file") == current_file[0]:
            # the file defines the class's destructor (and so the class): where that destructor comes first, its
            # class gets this constructor's declaration and the size (destructor_head), and `new` names the class
            dm = re.search(r"^[ \t]*DECOMP_DESTRUCTOR\(\s*0x0*%x\s*," % dtor_of_class[cls], s, re.M)
            if (cal and cal["conv"] in ("THISCALL", "CONSTRUCTOR") and cal["ok"] and cal["file"] != current_file[0]
                    and len(cal["params"]) == len(rest) and all(t in PLAIN_TYPES for t in cal["params"])
                    and dm and dm.start() < st and dtor_file_new.get(cls, (size,))[0] == size):
                dtor_file_new[cls] = (size, cal["params"])
                args = ", ".join("(%s)(%s)" % (t, x) for t, x in zip(cal["params"], rest))
                s = s[:st] + "((u32)new %s(%s))" % (cls, args) + s[en:]
                continue
            cal = None
        if (cal and cal["conv"] in ("THISCALL", "CONSTRUCTOR") and cal["ok"] and len(cal["params"]) == len(rest)
                and cal["file"] != current_file[0] and "uclsz_%s_%x" % (cls, size) in declared):
            # the class is declared at this size already (a local or array element of it, sized_class)
            declare(key, "")
            s = s[:st] + "((u32)new %s(%s))" % (cls, ", ".join(typed_args(cal["params"], rest))) + s[en:]
            continue
        if (cal and cal["conv"] in ("THISCALL", "CONSTRUCTOR") and cal["ok"] and len(cal["params"]) == len(rest)
                and cal["file"] != current_file[0] and ("class_" + cls not in declared or "newcls_" + cls in declared)):
            # the class of that constructor by its own name and parameter types, of that size
            if "newcls_" + cls not in declared:
                declared.add("class_" + cls)
                declared.add("newcls_" + cls)
                dt = dtor_of_class.get(cls)
                cal_dt = callees().get(dt) if dt is not None else None
                dtd = ""
                if (cal_dt and cal_dt["file"] != current_file[0] and (cal_dt["conv"] == "DESTRUCTOR" or dt in dtor_set)
                        and dtor_used_here(dt)):
                    # its destructor too: a member or base of the class elsewhere in the file names it (use_class)
                    dtd = "%s~%s(); " % ("virtual " if class_of_dtor[dt][1] else "", cls)
                    declared.add("newdt_" + cls)
                # a virtual destructor adds the vtable pointer: the pad is 4 less, so `new` still asks for size
                # (00423c50's `new` of 00405790 asked for 8Ch in a file that also derives from it)
                pad = size - 4 if dtd.startswith("virtual") and size >= 4 else size
                more = [c for c, k in class_of_ctor.items() if k == cls and c != ctor and ctor_named(c)
                        and callees()[c]["file"] != current_file[0] and callees()[c]["ok"]]
                # (a class with several constructors: all of them, as the file may use each)
                declare(key, "%s struct %s { char pad[%d]; %s(%s); %s%s};" % (
                    " ".join([cal["decls"]] + [callees()[c]["decls"] for c in more]), cls, pad, cls, ", ".join(cal["params"]),
                    "".join("%s(%s); " % (cls, ", ".join(callees()[c]["params"])) for c in more), dtd))
            else:
                declare(key, "")
            args = []
            for t, x in zip(cal["params"], rest):
                if re.match(r"P\s*<", t):
                    args.append("%s((u32)(%s))" % (t, x))
                elif t in ("Rect", "Point"):
                    args.append(x)
                else:
                    args.append("(%s)(%s)" % (t, x))
            s = s[:st] + "((u32)new %s(%s))" % (cls, ", ".join(args)) + s[en:]
            continue
        if (cal and cal["conv"] == "THISCALL" and cal["ok"] and cal["file"] == current_file[0] and len(cal["params"]) == len(rest)
                and cls not in dtor_of_class and all(t in PLAIN_TYPES for t in cal["params"])):
            # a constructor of this file (config/ctor_names.txt): its class M_<addr> declared in front, of that size;
            # the constructor's own head then defines only the function
            if "ctorcls_%08x" % ctor not in declared:
                declared.add("ctorcls_%08x" % ctor)
                declare(key, "struct M_%08x { char pad[%d]; M_%08x(%s); };" % (ctor, size, ctor, ", ".join(cal["params"])))
            else:
                declare(key, "")
            args = ", ".join("(%s)(%s)" % (t, x) for t, x in zip(cal["params"], rest))
            s = s[:st] + "((u32)new M_%08x(%s))" % (ctor, args) + s[en:]
            continue
        creg = re.search(r"^[ \t]*DECOMP_(?:CONSTRUCTOR|THISCALL)\(\s*0x0*%x\s*," % ctor, s, re.M)
        cal = cal_here
        if (cal and ctor_named(ctor) and cal["file"] == current_file[0] and len(cal["params"]) == len(rest)
                and creg and creg.start() < st and all(t in PLAIN_TYPES for t in cal["params"])):
            # the constructor is defined above in this file (its head defines the class):
            # `new` names that class with the constructor's own parameter types, as for one of another file
            # (00423ab0 after 00422ec0; else an N_ helper class no object defines, LNK2001)
            declare(key, "")
            new_here[ctor] = size   # the class's size (constructor_head)
            args = ", ".join("(%s)(%s)" % (t, x) for t, x in zip(cal["params"], rest))
            s = s[:st] + "((u32)new %s(%s))" % (cls, args) + s[en:]
            continue
        declare(key, old_decl)
        args = ", ".join(x if byval_type(x) or narrow_type(x) else "(u32)(%s)" % x for x in rest)
        s = s[:st] + "((u32)new %s(%s))" % (key, args) + s[en:]
    return s


vm_slots = {}  # slot -> (result, parameters) of the file's call_method calls


def declare_methods():
    """The class VM_ of the file's call_method calls: a virtual method at each used slot."""
    if not vm_slots:
        return
    ms = []
    for k in range(max(vm_slots) // 4 + 1):
        r, ps = vm_slots.get(4 * k, ("u32", "void"))
        ms.append("virtual %s s%x(%s);" % (r, 4 * k, ps))
    declare("VM_", "struct VM_ { %s };" % " ".join(ms))


def rewrite_delete_arrays(s, consts):
    """delete_array(p, size, dtor) -> `delete[]` of an array of size-byte elements with that
    destructor: the count before the array, the eh vector destructor iterator,
    then operator delete of the block, all inline, skipped for 0."""
    for st, en, inner in reversed(list(find_calls(s, "delete_array"))):
        a = split_args(inner)
        size, dtor = const_value(a[1], consts), const_value(a[2], consts)
        if size is None or dtor is None:
            raise ValueError("delete_array(p, size, dtor): size and dtor must be constants")
        s = s[:st] + "delete[] (%s*)(u32)(%s)" % (array_element(0, dtor, size), a[0]) + s[en:]
    return s


def rewrite_delete_member_arrays(s, consts):
    """delete_member_array(p, off, count, size, dtor) -> `delete` of an object whose one member with a destructor
    is an array at off of count size-byte elements with that destructor: its implicit destructor, inline, destroys
    the array with the eh vector destructor iterator (00467280), then operator delete frees the block."""
    for st, en, inner in reversed(list(find_calls(s, "delete_member_array"))):
        a = split_args(inner)
        off, count, size, dtor = (const_value(x, consts) for x in a[1:5])
        if None in (off, count, size, dtor) or off == 0:
            raise ValueError("delete_member_array(p, off, count, size, dtor): constants, off > 0")
        key = "D_%08x_%x_%x_%x" % (dtor, off, count, size)
        declare(key, "struct %s { char pad[%d]; %s a[%d]; };" % (key, off, array_element(0, dtor, size), count))
        s = s[:st] + "delete (%s*)(u32)(%s)" % (key, a[0]) + s[en:]
    return s


def rewrite_new_arrays(s, consts):
    """new_array(size, count, ctor, dtor) -> `new[]` of count elements of size bytes with
    that default constructor and destructor: operator new of count * size + 4, the
    count stored first, the eh vector constructor iterator (004671e0) under a state that
    frees the block if a constructor throws, 0 when there was no memory."""
    for st, en, inner in reversed(list(find_calls(s, "new_array"))):
        a = split_args(inner)
        if len(a) != 4:
            raise ValueError("new_array(size, count, ctor, dtor)")
        size, ctor, dtor = const_value(a[0], consts), const_value(a[2], consts), const_value(a[3], consts)
        if size is None or ctor is None or dtor is None:
            raise ValueError("new_array(size, count, ctor, dtor): size, ctor and dtor must be constants")
        s = s[:st] + "((u32)new %s[%s])" % (array_element(ctor, dtor, size), a[1]) + s[en:]
    return s


IMAGE_END = 0x400000 + struct.unpack_from("<I", exe, pe + 24 + 56)[0]  # SizeOfImage
# Where the readable source's own form says a number is an address:
# helper -> the argument positions that are pointers. A constant there becomes the symbol a_<addr>,
# so the object carries a relocation (the linker resolves it, the bytes stay the same); any other number stays a number.
ADDRESS_ARGS = {
    "str_ptr": (0,),                       # a string of the original by address
    "call_this": (1,),                     # the object a member function is called on
    "call_virtual": (0,), "call_method": (0,), "call_iface": (0,),   # the object whose vtable is read
    "call_cdecl": (0,), "call_stdcall": (0,),                       # the function called through
    "str_copy": (0, 1), "str_cat": (0, 1), "str_len": (0,), "str_cmp": (0, 1),
    "mem_copy": (0, 1), "mem_set": (0,), "mem_cmp": (0, 1),
}


def read_address_config():
    """config/address_names.tsv: per file, the unused names that keep its functions' counts with the
    a_<addr> names added, or `off` (the whole file keeps its numbers); per function, `fixed`: its constants stay
    numbers (it doesn't match with the names)."""
    pads, fixed = {}, set()
    p = os.path.join(ROOT, "config/address_names.tsv")
    if os.path.exists(p):
        for l in table(p):
            f = l.rstrip("\n").split("\t")
            if l.startswith("#") or len(f) < 2:
                continue
            if f[1] == "fixed":
                fixed.add(int(f[0], 16))
            elif f[1] == "off":
                pads[f[0]] = None   # the whole file keeps its numbers
            else:
                pads[f[0]] = int(f[1])
    return pads, fixed


address_pads, address_fixed = read_address_config()


def read_library_names():
    """config/library_names.tsv: library functions src calls by address, by their real names,
    so the objects name what LIBCMT, LIBCIMT and the import libraries define. DECOMP_LIBNAMES=0: off (the
    calls by address, as before 2026-12-06; some functions then lose their match, as their stand-ins are tuned for
    the names)."""
    names = {}
    p = os.path.join(ROOT, "config/library_names.tsv")
    if os.environ.get("DECOMP_LIBNAMES", "1") == "0" or not os.path.exists(p):
        return names
    for l in table(p):
        f = l.rstrip("\n").split("\t")
        if l.startswith(("#", "address")) or len(f) < 3:
            continue
        names[int(f[0], 16)] = (f[1], f[2])
    return names


library_names = read_library_names()
# the C runtime's own prototypes (Visual C++ 5.0 headers) for the names string.h doesn't declare; string.h's are
# used as they are. Calls go through a cast to the call's own types (`((T (__cdecl*)(u32...))&name)(...)`), which
# compiles to the same direct call, so the matched code stays as it was.
STRING_H = {"memmove", "strncpy", "strtok", "_strcmpi", "strchr", "strstr", "strncat", "strrchr", "strpbrk",
            "_strnicmp", "_strupr", "stricmp", "strcmpi", "strnicmp", "strupr"}
LIB_PROTOS = {
    "srand": "void __cdecl srand(unsigned int)", "rand": "int __cdecl rand(void)",
    "atoi": "int __cdecl atoi(const char *)", "_stat": "int __cdecl _stat(const char *, struct _stat *)",
    "_getcwd": "char * __cdecl _getcwd(char *, int)", "time": "long __cdecl time(long *)",
    "free": "void __cdecl free(void *)", "sprintf": "int __cdecl sprintf(char *, const char *, ...)",
    "malloc": "void * __cdecl malloc(unsigned int)", "sscanf": "int __cdecl sscanf(const char *, const char *, ...)",
    "localtime": "struct tm * __cdecl localtime(const long *)", "toupper": "int __cdecl toupper(int)",
    "_splitpath": "void __cdecl _splitpath(const char *, char *, char *, char *, char *)",
    "_findfirst": "long __cdecl _findfirst(const char *, struct _finddata_t *)",
    "_findnext": "int __cdecl _findnext(long, struct _finddata_t *)", "_findclose": "int __cdecl _findclose(long)",
    "_itoa": "char * __cdecl _itoa(int, char *, int)", "_errno": "int * __cdecl _errno(void)",
    "_snprintf": "int __cdecl _snprintf(char *, unsigned int, const char *, ...)",
    "atexit": "int __cdecl atexit(void (__cdecl *)(void))", "fclose": "int __cdecl fclose(struct _iobuf *)",
    "fseek": "int __cdecl fseek(struct _iobuf *, long, int)",
    "fopen": "struct _iobuf * __cdecl fopen(const char *, const char *)",
    "fread": "unsigned int __cdecl fread(void *, unsigned int, unsigned int, struct _iobuf *)",
    "_beginthreadex": "unsigned long __cdecl _beginthreadex(void *, unsigned int, unsigned int (__stdcall *)(void *), void *, unsigned int, unsigned int *)",
    "_endthreadex": "void __cdecl _endthreadex(unsigned int)", "_fcloseall": "int __cdecl _fcloseall(void)",
    "fcloseall": "int __cdecl fcloseall(void)",
    "_mtlock": "void __cdecl _mtlock(struct _RTL_CRITICAL_SECTION *)",
    "_mtunlock": "void __cdecl _mtunlock(struct _RTL_CRITICAL_SECTION *)",
    "MCIWndRegisterClass": "int __cdecl MCIWndRegisterClass(void)",
}


# string.h's parameter types, for direct calls to the names it declares
STRING_H_TYPES = {"memmove": ("void*", "const void*", "unsigned int"), "strncpy": ("char*", "const char*", "unsigned int"),
                  "strtok": ("char*", "const char*"), "_strcmpi": ("const char*", "const char*"),
                  "strchr": ("const char*", "int"), "strstr": ("const char*", "const char*"),
                  "strncat": ("char*", "const char*", "unsigned int"), "strrchr": ("const char*", "int"),
                  "strpbrk": ("const char*", "const char*"), "_strnicmp": ("const char*", "const char*", "unsigned int"),
                  "_strupr": ("char*",),
                  # the old names (OLDNAMES.LIB's aliases)
                  "stricmp": ("const char*", "const char*"), "strcmpi": ("const char*", "const char*"),
                  "strnicmp": ("const char*", "const char*", "unsigned int"), "strupr": ("char*",)}


STDLIB_H_NAMES = {"atoi", "atol", "atof", "free", "malloc", "calloc", "realloc", "rand", "srand", "exit", "qsort",
                  "strtol", "strtoul", "getenv", "abs", "labs", "_itoa", "_ltoa", "bsearch", "_exit", "abort", "toupper", "tolower", "_splitpath", "_makepath",
                  "_fullpath", "div", "ldiv", "mblen", "mbtowc", "wctomb", "_rotl", "_rotr", "_lrotl", "_lrotr", "system", "atexit"}
stdlib_in_file = [False]
VARARGS = {"sprintf": 2, "sscanf": 2, "_snprintf": 3}   # their fixed parameters


def library_call(tgt, rest, rtype, cast, key, old_decl):
    """A call by address to a named library function (config/library_names.tsv): a direct call by its real name,
    or None. A name no header declares is declared with the call's own types in the place `key` would have been
    (C linkage: the symbol is the same whatever the types); string.h's names are called with string.h's types;
    operator new and delete are called as operators. Other places keep `old_decl` (unused), so the file declares
    what it did before."""
    if tgt not in library_names:
        return None
    sym, kind = library_names[tgt]
    cargs = [cast(x) for x in rest]
    if kind == "new":
        declare(key, old_decl)
        return "((%s)::operator new((unsigned)(%s)))" % (rtype, cargs[0])
    if kind == "delete":
        declare(key, old_decl)
        return "::operator delete((void*)(%s))" % cargs[0]   # a statement: its value is never used
    if kind not in ("c", "stdcall"):
        return None
    cname = sym[1:].split("@")[0]   # the C name: no leading underscore, no @n
    conv = "__stdcall" if kind == "stdcall" else "__cdecl"
    params = params_of(rest)
    if cname in STDLIB_H_NAMES and stdlib_in_file[0]:
        # the file includes <stdlib.h>, which declares the name with other types: through a cast of the name
        declare(key, old_decl)
        return "((%s (%s*)(%s))%s)(%s)" % (rtype, conv, params, cname, ", ".join(cargs))
    if cname in STRING_H_TYPES:
        declare(key, old_decl)
        return "((%s)%s(%s))" % (rtype, cname, ", ".join("(%s)(%s)" % (t, a) for t, a in zip(STRING_H_TYPES[cname], cargs)))
    if cname == "atexit":
        declare(key, 'extern "C" int __cdecl atexit(void (__cdecl *)(void));')
        return "((%s)atexit((void (__cdecl *)(void))(%s)))" % (rtype, cargs[0])
    if cname in VARARGS and "fixedargs_" + cname not in declared:
        # sprintf, sscanf, _snprintf take a variable number of arguments, as their headers declare: one declaration
        # in the place of the first call, and every call a plain direct call
        if "proto_" + cname not in declared:
            declared.add("proto_" + cname)
            declare(key, 'extern "C" %s %s %s(%s, ...);' % (rtype, conv, cname, ", ".join(["u32"] * VARARGS[cname])))
        else:
            declare(key, old_decl)
        return "%s(%s)" % (cname, ", ".join(cargs)) if rtype == "u32" else "((%s)%s(%s))" % (rtype, cname, ", ".join(cargs))
    first = "proto_" + cname not in declared
    if first:
        declared.add("proto_" + cname)
        declared.add("sig_%s|%s|%s" % (cname, rtype, params))
        declare(key, 'extern "C" %s %s %s(%s);' % (rtype, conv, cname, params))
        return "%s(%s)" % (cname, ", ".join(cargs))
    declare(key, old_decl)
    if "sig_%s|%s|%s" % (cname, rtype, params) in declared:
        return "%s(%s)" % (cname, ", ".join(cargs))
    # a second signature of one name in this file (sprintf with other arguments): through a cast of the name
    return "((%s (%s*)(%s))%s)(%s)" % (rtype, conv, params, cname, ", ".join(cargs))


# The VC5 iostream classes src uses by address: their real names and member types, so the
# objects name what LIBCIMT defines. A short form of iostream.h, fstream.h and strstrea.h with the same names,
# classes, virtual bases and sizes (ios 50h; ifstream and istrstream 5Ch with ios at 0Ch; ofstream 58h, ios at 8),
# declared in the place of the file's first iostream call. decomp_get is the tool's way to call the protected
# get(char *, int, int), as the headers' inline get, getline and ignore do (STAND-IN).
IOS_DECL = ("class ios { public: enum seek_dir { beg = 0, cur = 1, end = 2 }; virtual ~ios(); char ios_[0x4c]; }; "
            "class istream : virtual public ios { public: virtual ~istream(); istream& operator>>(char *); "
            "istream& operator>>(char &); istream& operator>>(short &); istream& operator>>(unsigned short &); "
            "istream& operator>>(long &); istream& operator>>(unsigned long &); istream& read(char *, int); "
            "istream& seekg(long, ios::seek_dir); long tellg(); "
            "istream& decomp_get(char *b, int n, int d) { return get(b, n, d); } "
            "protected: istream& get(char *, int, int); char istream_[8]; }; "
            "class ostream : virtual public ios { public: virtual ~ostream(); ostream& write(const char *, int); "
            "char ostream_[4]; }; "
            "class ifstream : public istream { public: ifstream(); ifstream(const char *, int, int); ~ifstream(); "
            "void open(const char *, int, int); void close(); }; "
            "class istrstream : public istream { public: istrstream(char *, int); ~istrstream(); }; "
            "class ofstream : public ostream { public: ofstream(const char *, int, int); ~ofstream(); };")
IOS_CTORS = {0x00463890: ("ifstream", ()), 0x00463970: ("ifstream", ("const char *", "int", "int")),
             0x00464490: ("istrstream", ("char *", "int")), 0x00465090: ("ofstream", ("const char *", "int", "int"))}
IOS_MEMBERS = {   # address: class, member, parameter types, result (ref: the stream itself)
    0x00463810: ("istream", "read", ("char *", "int"), "ref"),
    0x00463aa0: ("ifstream", "open", ("const char *", "int", "int"), "void"),
    0x00463b10: ("ifstream", "close", (), "void"),
    0x004646c0: ("istream", "operator>>", ("long &",), "ref"),
    0x00464750: ("istream", "operator>>", ("unsigned short &",), "ref"),
    0x004649f0: ("istream", "operator>>", ("char *",), "ref"),
    0x00464bc0: ("istream", "operator>>", ("short &",), "ref"),
    0x00464c70: ("istream", "decomp_get", ("char *", "int", "int"), "ref"),
    0x00464db0: ("istream", "seekg", ("long", "ios::seek_dir"), "ref"),
    0x00464e50: ("istream", "tellg", (), "long"),
    0x00464ef0: ("istream", "operator>>", ("char &",), "ref"),
    0x00464f70: ("istream", "operator>>", ("unsigned long &",), "ref"),
    0x00465010: ("ostream", "write", ("const char *", "int"), "ref"),
}
# destructors called by address, with `this` at the virtual base ios (as VC5 passes it to a virtual destructor of
# a class with virtual bases): the class and where ios is in it
IOS_DTORS = {0x00463a80: ("ifstream", 0xc), 0x00464620: ("ios", 0), 0x004648e0: ("istream", 0xc), 0x00465ac0: ("ostream", 8)}


def ios_declare(key, old_decl):
    """The iostream classes in the place of the file's first iostream use; old_decl (unused) in the others'."""
    if "ios_classes" not in declared:
        declared.add("ios_classes")
        declare(key, IOS_DECL)
    else:
        declare(key, old_decl)


def ios_arg(t, x):
    """An argument of an iostream member: references from the address src passes."""
    if t.endswith("&"):
        return "*(%s*)(u32)(%s)" % (t[:-1].strip(), x)
    if t == "ios::seek_dir":
        return "(ios::seek_dir)(%s)" % x
    if t.endswith("*"):
        return "(%s)(u32)(%s)" % (t, x)
    return "(%s)(%s)" % (t, x)


# ---- calls between game functions by the callee's own name ----
# Each registered function exports M_<addr> (a member f of struct M_<addr> for __thiscall, extern "C" otherwise) with
# the types of its own header. A caller declares that same name with those types, so the link resolves the call by
# name. On for the callees in config/call_names.txt; DECOMP_CALL_NAMES=0: off.
call_names_on = os.environ.get("DECOMP_CALL_NAMES", "1") == "1"
def read_addr_set(path):
    return {int(l.split()[0], 16) for l in table(path) if l.strip() and not l.startswith("#")}


# callees whose P<T> parameters are plain T* in their export and at the named calls: config/call_rawptr.txt;
# DECOMP_RAWPTR=1 all, =0 none, =<file> that list
_rp = os.environ.get("DECOMP_RAWPTR", os.path.join(ROOT, "config/call_rawptr.txt"))
raw_ptrs = True if _rp == "1" else (read_addr_set(_rp) if _rp != "0" and os.path.exists(_rp) else set())
# __thiscall callees exported with another result type than their header's (the one their callers use):
# config/call_ret.tsv, "addr type" per line; DECOMP_RET=<file> another list
_rt = os.environ.get("DECOMP_RET", os.path.join(ROOT, "config/call_ret.tsv"))
ret_as = dict((int(l.split()[0], 16), l.split()[1]) for l in table(_rt) if l.strip() and not l.startswith("#")) \
    if os.path.exists(_rt) else {}


# of those, the callees whose P<T> parameter is the incoming T* itself (a reference to it) and not a copy:
# config/call_rawref.txt, or DECOMP_RAWREF=<file>
_rr = os.environ.get("DECOMP_RAWREF", os.path.join(ROOT, "config/call_rawref.txt"))
raw_refs = read_addr_set(_rr) if os.path.exists(_rr) else set()


def raw_ptr(t, addr):
    """T* for a parameter written P<T> of a callee in raw_ptrs, else None."""
    on = raw_ptrs is True or addr in raw_ptrs
    m = re.match(r"^P\s*<\s*(\w+)\s*>$", t.strip()) if on else None
    return m.group(1) + "*" if m else None
# the callees called by name: config/call_names.txt (those that match with every caller), or DECOMP_CALL_SET=<file>
_cs = os.environ.get("DECOMP_CALL_SET") or os.path.join(ROOT, "config/call_names.txt")
call_set = {int(l.split()[0], 16) for l in table(_cs) if l.strip() and not l.startswith("#")} if os.path.exists(_cs) else set()
# plain (__cdecl, __stdcall) game functions called by name with their own types, C++ linkage as the original's:
# config/fn_names.txt, or DECOMP_FN_SET=<file>
_fs = os.environ.get("DECOMP_FN_SET") or os.path.join(ROOT, "config/fn_names.txt")
fn_set = {int(l.split()[0], 16) for l in table(_fs) if l.strip() and not l.startswith("#")} if os.path.exists(_fs) else set()
# __stdcall (and argument-less __cdecl) game functions the callers call as members (call_this, `this` unused): exported
# as members M_<addr>::f with all their parameters, same code: config/call_members.txt, or DECOMP_MEMBER_SET=<file>
_ms = os.environ.get("DECOMP_MEMBER_SET") or os.path.join(ROOT, "config/call_members.txt")
member_set = {int(l.split()[0], 16) for l in table(_ms) if l.strip() and not l.startswith("#")} if os.path.exists(_ms) else set()
# classes reconstructed from the exe (a constructor and the destructor storing one vtable): config/classes.tsv,
# "name dtor ctors virtual"; or DECOMP_CLASSES=<file>. The destructor is exported as that class's (~name), and
# calls to it are direct destructor calls of the class
_cl = os.environ.get("DECOMP_CLASSES") or os.path.join(ROOT, "config/classes.tsv")
class_of_dtor = {}   # dtor address -> (class name, virtual)
class_of_ctor = {}   # ctor address -> class name
inline_class_of = {}   # inline constructor function -> its K_ class, where one class has several (a `funclet` row's names)
if os.path.exists(_cl):
    for l in table(_cl):
        if l.strip() and not l.startswith("#"):
            f = l.split("\t")
            class_of_dtor[int(f[1], 16)] = (f[0], f[3].strip() == "1")
            for c in f[2].split(","):
                if re.fullmatch(r"[0-9a-fA-F]{8}", c.strip()):
                    class_of_ctor[int(c, 16)] = f[0]
                elif c.strip():
                    inline_class_of[c.strip()] = f[0]


def kname(fn):
    """the K_ class an inline constructor function of the file builds: K_<fn>, or the class config/classes.tsv
    names for it when one class has several inline constructors"""
    return inline_class_of.get(fn, "K_" + fn)
# constructors called by name at `new` (new_object): config/ctor_names.txt, or DECOMP_CTOR_SET=<file>. A __thiscall
# function there that ends with `return self;` is exported as the constructor of M_<addr> (that is its result)
_ct = os.environ.get("DECOMP_CTOR_SET") or os.path.join(ROOT, "config/ctor_names.txt")
ctor_set = {int(l.split()[0], 16) for l in table(_ct) if l.strip() and not l.startswith("#")} if os.path.exists(_ct) else set()
dtor_of_class = dict((c, a) for a, (c, v) in class_of_dtor.items())
_dt = os.environ.get("DECOMP_DTOR_SET") or os.path.join(ROOT, "config/dtor_names.txt")
# __thiscall functions exported as their class's destructor (config/classes.tsv names the class)
dtor_set = {int(l.split()[0], 16) for l in table(_dt) if l.strip() and not l.startswith("#")} if os.path.exists(_dt) else set()
dtor_set &= set(class_of_dtor)


def class_struct(cls):
    """the class of a __thiscall destructor (config/dtor_names.txt) this file defines a function of, declared at the
    front of the file once: `struct cls { cls(its constructors' types); ~cls(); };` (calls in front of it name it)"""
    fwd, parts = "", []
    if any(kname(f) == cls and v["kind"] == "ctor" for f, v in inline_classes.items()):
        # the class's inline constructor is a function of this file too, which defines
        # the struct (rewrite_inline_classes); a second declaration would redefine it
        declared.add("class_" + cls)
        return ""
    for c, n in class_of_ctor.items():
        if n == cls and c in callees():
            parts.append("%s(%s);" % (cls, ", ".join(callees()[c]["params"])))
            fwd = callees()[c]["decls"]
    declared.add("class_" + cls)
    virt = any(v for c, v in class_of_dtor.values() if c == cls)
    # a virtual destructor of an inline class (K_, config/classes.tsv `funclet`) out of line: the body stores the
    # vtable itself where the original did, so the class gets no vtable store of the compiler's (novtable)
    declare("clsdef_" + cls, "%s struct %s%s { %s %s~%s(); };" % (fwd, "__declspec(novtable) " if virt and cls.startswith("K_") else "",
                                                                 cls, " ".join(parts), "virtual " if virt else "", cls))
    return ""


def defines_class(cls):
    """this file defines a function of cls, a class with a __thiscall destructor"""
    return dtor_of_class.get(cls) in dtor_set and any(
        (callees().get(a) or {}).get("file") == current_file[0] for a in [dtor_of_class[cls]] + [c for c, n in class_of_ctor.items() if n == cls])


# `// DECOMP_COMPILER_MADE <class>` on the line before a registered function: VC5 makes this function itself, as the
# original's compiler did (a class's scalar deleting destructor, ??_G, emitted with its vtable; the destructor of a
# class with a virtual base, ??_D, emitted where a local object of it is destroyed). The hand-written text
# stays for the Mac build; the VC5 build drops it (blanked, so line numbers stay) and the compare checks the
# compiler's ??_G<class> (or ??_E) at the function's address. Several names: the tool's
# names of the class in different files (a LocalObject's L_<ctor>_<dtor>_ where the file has its constructor).
COMPILER_MADE = re.compile(r"^[ \t]*// DECOMP_(?:COMPILER_MADE ((?:\?\?(?:_F|1) )?\w+(?: \w+)*)\b|TEMPLATE_MEMBER (\S+))[^\n]*\n", re.M)
# `// DECOMP_TEMPLATE_MEMBER <symbol>`: the function is a member (or the ??_G) of a class template instance, made by
# VC5 where the file instantiates the template (`// DECOMP_TEMPLATE_CLASS`); compared by its exact mangled symbol
# (key "=<symbol>"), like a compiler-made ??_G
# `// DECOMP_COMPILER_MADE ??_F <class>`: the function is the class's default constructor closure (??_F, made by VC5
# where an array of the class is built with its constructor's default arguments, member_array_ctor), not a ??_G


def made_keys(cls):
    """the compiler_made() keys of a marker's class list: `??_F<class>` for a ??_F marker, `??1<class>` for a ??1
    marker, else each class"""
    t = cls.split()
    return [t[0] + c for c in t[1:]] if t and t[0] in ("??_F", "??1") else t


def made_class(m):
    """a COMPILER_MADE match's class list (a DECOMP_TEMPLATE_MEMBER's key "=<symbol>")"""
    return m.group(1) if m.group(1) else "=" + m.group(2).rstrip(":")


def strip_compiler_made(s):
    """s with each DECOMP_COMPILER_MADE function and its registration blanked; {addr: (class, name)}"""
    made = {}
    for m in reversed(list(COMPILER_MADE.finditer(s))):
        fs = parse_functions(s[m.end():])
        name = min(fs, key=lambda n: fs[n][0]) if fs else None
        if name is None or fs[name][0] > len(re.match(r"[ \t\n]*(//[^\n]*\n[ \t\n]*)*", s[m.end():]).group(0)) + 200:
            raise ValueError("DECOMP_COMPILER_MADE not before a function")
        r = re.compile(r"^[ \t]*DECOMP_(?:CDECL|STDCALL|THISCALL|DESTRUCTOR|CONSTRUCTOR)\(\s*0x([0-9a-fA-F]+)\s*,\s*%s\s*\)\s*;" % name, re.M)
        rm = r.search(s, m.end())
        if not rm:
            raise ValueError("DECOMP_COMPILER_MADE %s: no registration" % name)
        made[int(rm.group(1), 16)] = (made_class(m), name)
        a, b = m.end() + fs[name][0], m.end() + fs[name][2]
        blank = lambda t: re.sub(r"[^\n]", " ", t)
        s = s[:a] + blank(s[a:b]) + s[b:rm.start()] + blank(s[rm.start():rm.end()]) + s[rm.end():]
    return s, made


_compiler_made = None


def compiler_made():
    """class -> address of every DECOMP_COMPILER_MADE function of src (read once)"""
    global _compiler_made
    if _compiler_made is None:
        _compiler_made = {}
        for path in sorted(glob.glob(os.path.join(ROOT, "LOCO", "funcs_*.cpp"))):
            t = open(path).read()
            if "DECOMP_COMPILER_MADE" in t or "DECOMP_TEMPLATE_MEMBER" in t:
                for a, (cls, n) in strip_compiler_made(t)[1].items():
                    for c in made_keys(cls):
                        _compiler_made[c] = a
    return _compiler_made


FIRST_REG = re.compile(r"^[ \t]*DECOMP_(?:CDECL|STDCALL|THISCALL|DESTRUCTOR|CONSTRUCTOR)\(", re.M)


def funcs_text(pos, n, first):
    """the text of `// DECOMP_FUNCS n` (one line): n empty inline functions that nothing uses. They advance the
    counter that sets the register choices like compiled ones, but VC5 emits no code for them, so the
    object has no COMDAT the original lacked (1,157 dead stand-in functions were in LINK's
    identical-code folding list, whose unstable sort decides which copy of a folded function survives).
    first: no function of the file is registered before the line; then they are real (compiled) functions, because
    these lines stand for "not the first function the file compiles" (00412c50, 004349d0).
    DECOMP_FUNCS_FORM=compiled: real functions everywhere."""
    if first or os.environ.get("DECOMP_FUNCS_FORM") == "compiled":
        return "".join('extern "C" void DecompFn%d_%d() { }' % (pos, i) for i in range(n))
    return "".join('inline void DecompFn%d_%d() { }' % (pos, i) for i in range(n))


_folded_members = None


def folded_member_address(sym):
    """the address of a class template instance's member that no marker names, when every marked instance of the
    same template has that member at ONE address: LINK folds the instances' identical copies into one,
    so a call to any instance's copy goes there (PtrArrayT<..>::Resize, 00435d10); else None"""
    global _folded_members
    key = lambda n: re.sub(r"(\?\$\w+@)U\w+@@(?:\$\w+@*)?@@", r"\1", n, 1)
    if _folded_members is None:
        _folded_members = {}
        for k, a in compiler_made().items():
            if k.startswith("=?") and "?$" in k:
                _folded_members.setdefault(key(k[1:]), set()).add(a)
    if not re.match(r"\?\w+@\?\$", sym):
        return None
    got = _folded_members.get(key(sym), ())
    return next(iter(got)) if len(got) == 1 else None


def function_address(sym):
    """the original address a compiled function symbol stands for: a class's destructor (config/classes.tsv),
    else the M_<addr> in its name; None if neither"""
    if "=" + sym in compiler_made():
        return compiler_made()["=" + sym]   # a class template instance's member (DECOMP_TEMPLATE_MEMBER)
    if sym.startswith("??_E") and "=??_G" + sym[4:] in compiler_made():
        return compiler_made()["=??_G" + sym[4:]]   # the vector deleting destructor's alias of a marked ??_G
    if re.match(r"\?(?:\?_?[0-9A-Z]|\w+@)\?\$", sym):
        return None   # another member of a class template instance (its template argument may be an M_<addr> class)
    m = re.match(r"\?\?_[GED](\w+?)@@", sym)
    if m:
        return compiler_made().get(m.group(1))   # a compiler-made (deleting) destructor standing for a src function
    m = re.match(r"\?\?1(\w+?)@@", sym)
    if m and "??1" + m.group(1) in compiler_made():
        return compiler_made()["??1" + m.group(1)]   # an inline class's out-of-line destructor standing for a src function
    if m and m.group(1) in dtor_of_class:
        return dtor_of_class[m.group(1)]
    m2 = re.match(r"\?\?_F(\w+?)@@", sym)
    if m2 and "??_F" + m2.group(1) in compiler_made():
        return compiler_made()["??_F" + m2.group(1)]   # a default constructor closure standing for a src function
    if m or sym.startswith("??_F"):
        return None   # an inline or compiler-made destructor / default constructor closure of a class not registered
    m = re.match(r"\?\?0(M_[0-9a-f]{8})@@QAE@(.*)Z$", sym)
    if m and sum(1 for k in class_of_ctor.values() if k == m.group(1)) > 1:
        # a constructor of a class with several: the one without parameters (XZ) or, when
        # only one other exists, that one
        cs = [c for c, k in class_of_ctor.items() if k == m.group(1) and callees().get(c)]
        pick = [c for c in cs if (not callees()[c]["params"]) == (m.group(2) == "X")]
        return pick[0] if len(pick) == 1 else None
    m = re.search(r"M_([0-9a-f]{8})", sym)
    return int(m.group(1), 16) if m else None


def typed_args(params, args):
    """args converted to a callee's own parameter types"""
    out = []
    for t, x in zip(params, args):
        if re.match(r"P\s*<", t):
            out.append("%s((u32)(%s))" % (t, x))
        elif t in ("Rect", "Point"):
            out.append(x)
        else:
            out.append("(%s)(%s)" % (t, x))
    return out


def class_decl(name):
    """`struct name { name(its constructor's types); [virtual] ~name(); };` for a class of config/classes.tsv that
    this file doesn't define (none of its functions are here), with what its types need; else None"""
    dt = dtor_of_class.get(name)
    ctors = [c for c, n in class_of_ctor.items() if n == name]
    cal_d = callees().get(dt)
    if not cal_d or cal_d["file"] == current_file[0]:
        return None
    parts, fwd = [], ""
    for c in ctors:
        cal = callees().get(c)
        if cal and cal["conv"] == "THISCALL" and c not in ctor_set:
            continue   # not exported as a constructor: the class is declared with its destructor only (ctor_named)
        if not cal or cal["file"] == current_file[0] or not cal["ok"]:
            return None
        if not (cal["conv"] == "CONSTRUCTOR" or (cal["conv"] == "THISCALL" and c in ctor_set)):
            return None
        if name in closure_here and closure_here[name][0] == c and len(cal["params"]) == len(closure_here[name][1]):
            parts.append("%s(%s);" % (name, ", ".join("%s = (%s)(%s)" % (t, t, x) for t, x in zip(cal["params"], closure_here[name][1]))))
        else:
            parts.append("%s(%s);" % (name, ", ".join(cal["params"])))
        fwd = cal["decls"]
    parts.append("%s~%s();" % ("virtual " if class_of_dtor[dt][1] else "", name))
    return "%s struct %s { %s };" % (fwd, name, " ".join(parts))


def sized_class(ctor, dtor, size):
    """the class of config/classes.tsv whose destructor is dtor (and constructor ctor, 0: any) as a local, array
    element or member of size bytes: `struct name { char pad[size]; name(its constructors' types); ~name(); };`,
    declared once per file at one size; None where the file can't (it defines the class, or declared it otherwise)"""
    if not call_names_on or dtor not in class_of_dtor:
        return None
    name, virt = class_of_dtor[dtor]
    defaults = None
    if ctor and class_of_ctor.get(ctor) != name:
        cl = closure_of(ctor)
        if not cl or class_of_ctor.get(cl[0]) != name:
            return None
        ctor, defaults = cl   # a default constructor closure: the class's constructor with default arguments
    if virt and defaults is None and ctor and sum(1 for n in class_of_ctor.values() if n == name) < 2:
        return None   # (a class with several constructors is named: its file exports them under the class's name only)
    if "uclsz_%s_%x" % (name, size) in declared:
        return name
    if any(k + name in declared for k in ("ucls_", "class_", "newcls_")):
        return None
    cal_d = callees().get(dtor)
    if not cal_d or cal_d["file"] == current_file[0]:
        return None
    parts, fwd = [], ""
    for c in [c for c, n in class_of_ctor.items() if n == name]:
        cal = callees().get(c)
        if not cal or cal["file"] == current_file[0] or not cal["ok"]:
            return None
        if not (cal["conv"] == "CONSTRUCTOR" or (cal["conv"] == "THISCALL" and c in ctor_set)):
            return None
        parts.append("%s(%s);" % (name, ", ".join(cal["params"])))
        fwd = cal["decls"]
    if defaults is None and name in closure_here:
        ctor, defaults = closure_here[name]   # the file's array of it needs the closure: one declaration, with them
    if defaults is not None:
        cps = callees()[ctor]["params"]
        if len(cps) != len(defaults):
            return None
        parts = ["%s(%s);" % (name, ", ".join("%s = (%s)(%s)" % (t, t, x) for t, x in zip(cps, defaults)))]
    declared.add("class_" + name)
    declared.add("uclsz_%s_%x" % (name, size))
    class_sizes[name] = size
    declare("ucls_" + name, "%s struct %s { char pad[%d]; %s %s~%s(); };" % (
        fwd, name, size - 4 if virt else size, " ".join(parts), "virtual " if virt else "", name))
    return name


class_sizes = {}  # class -> its size, where the file declared it sized (sized_class)


_made_closures = None


def made_closures():
    """address -> src file of each `// DECOMP_COMPILER_MADE ??_F <class>` function (callees() leaves them out)"""
    global _made_closures
    if _made_closures is None:
        _made_closures = {}
        for path in sorted(glob.glob(os.path.join(ROOT, "LOCO", "funcs_*.cpp"))):
            t = open(path).read()
            if "DECOMP_COMPILER_MADE ??_F" in t:
                for a, (cls, n) in strip_compiler_made(t)[1].items():
                    if cls.startswith("??_F"):
                        _made_closures[a] = os.path.basename(path)
    return _made_closures


def closure_of(addr):
    """(constructor, arguments) when the __thiscall at addr only calls a constructor with constant arguments:
    the compiler's default constructor closure of a class whose constructor has default arguments (an array of
    it is built with the closure)"""
    cal = callees().get(addr)
    if not cal and addr in made_closures():
        cal = {"conv": "THISCALL", "params": [], "file": made_closures()[addr]}   # a `DECOMP_COMPILER_MADE ??_F` one
    if not cal or cal["conv"] != "THISCALL" or cal["params"]:
        return None
    t = _file_text.get(cal["file"]) or open(os.path.join(ROOT, "LOCO", cal["file"])).read()
    _file_text[cal["file"]] = t
    m = re.search(r"^[ \t]*DECOMP_THISCALL\(\s*0x0*%x\s*,\s*(\w+)\s*\)" % addr, t, re.M)
    if not m:
        return None
    fm = re.search(r"\bvoid\s+%s\s*\(\s*P<\w+>\s*(\w+)\s*\)\s*\{\s*call_this\s*\(\s*(0x[0-9a-fA-F]+)\s*,\s*(\w+)\s*,([^;]*)\)\s*;\s*\}" % m.group(1), t)
    if not fm or fm.group(1) != fm.group(3):
        return None
    args = split_args(fm.group(4))
    if any(const_value(re.sub(r"^\(\w+\)\s*-?", "", x.strip()), {}) is None for x in args):
        return None
    return int(fm.group(2), 16), args


def dtor_used_here(dt):
    """this file destroys a member or base with dtor (member_dtor / base_dtor): only then does a class built by `new`
    here get its destructor declared too (with it, `new` of the class compiles otherwise)"""
    t = open(current_path[0]).read()
    return bool(re.search(r"\b(?:member|base)_dtor\s*\(\s*0x0*%x\b" % dt, t))


def same_file_dtor(cls):
    """the destructor of cls when it is a DECOMP_DESTRUCTOR and cls's constructor a DECOMP_CONSTRUCTOR, both in this
    file (one struct for the two heads), else None"""
    dt = dtor_of_class.get(cls)
    cs = [c for c, k in class_of_ctor.items() if k == cls]
    if len(cs) > 1:
        # one class, several constructors (0042a110 and 0042a1c0): the one the class is named
        # after is its DECOMP_CONSTRUCTOR here; the others are __thiscall ones of config/ctor_names.txt in this file
        own = [c for c in cs if cls == "M_%08x" % c]
        if not call_names_on or not own or any((callees().get(c) or {}).get("file") != current_file[0] or
                                               callees()[c]["conv"] != "THISCALL" or c not in ctor_set for c in cs if c != own[0]):
            return None
        cs = own
    if dt is None or len(cs) != 1 or not call_names_on:
        return None
    cd, cc = callees().get(dt), callees().get(cs[0])
    if (cd and cc and cd["file"] == cc["file"] == current_file[0] and cd["conv"] == "DESTRUCTOR"
            and cc["conv"] == "CONSTRUCTOR"):
        return dt
    return None


def ctor_before(cls, pos, t):
    """cls's DECOMP_CONSTRUCTOR registration comes before offset pos of the file's text t"""
    for c, k in class_of_ctor.items():
        m = k == cls and re.search(r"^[ \t]*DECOMP_CONSTRUCTOR\(\s*0x0*%x\s*," % c, t, re.M)
        if m:
            return m.start() < pos
    return False


def ctor_defined_here(cls):
    """a DECOMP_CONSTRUCTOR of this file defines cls (its head declares the struct in place)"""
    return any((callees().get(c) or {}).get("file") == current_file[0] and callees()[c]["conv"] == "CONSTRUCTOR"
               for c, n in class_of_ctor.items() if n == cls)


def ctor_named(c):
    """c is exported as its class's constructor (a DECOMP_CONSTRUCTOR, or a __thiscall one of config/ctor_names.txt)"""
    cal = callees().get(c)
    return bool(cal) and (cal["conv"] == "CONSTRUCTOR" or (cal["conv"] == "THISCALL" and c in ctor_set))


def use_class(name):
    """the class by its own name where a base, member or call needs it: declared once per file (class_decl);
    None where the file can't (it defines one of the class's functions, or declared the name another way)"""
    if "ucls_" + name in declared or "newdt_" + name in declared:
        return name
    if "class_" + name in declared or "newcls_" + name in declared:
        return None
    d = class_decl(name)
    if d is None:
        return None
    declared.add("class_" + name)
    declare("ucls_" + name, d)
    return name


_callees = None
_file_text = {}
closure_here = {}   # this file's classes built in arrays through a default constructor closure: class -> (ctor, args)


def local_ok(cal):
    """a callee's types can be declared here: none file-local, or each file-local struct it takes or returns by value
    is defined in this file too under the same name (same name, same C++ name)"""
    if cal["ok"]:
        return True
    if not cal.get("local") or cal["file"] == current_file[0]:
        return False
    if current_path[0] not in _file_text:
        _file_text[current_path[0]] = open(current_path[0]).read()
    return all(re.search(r"^\s*struct\s+%s\s*\{" % n, _file_text[current_path[0]], re.M) for n in cal["local"])


def callees():
    """addr -> dict(conv, ret, params [(type, keyword-or-None)], file, decls): every registered function's export
    as its own header gives it (LOCO/funcs_*.cpp, read once). decls: the forward declarations its types need."""
    global _callees
    if _callees is not None:
        return _callees
    _callees = {}
    for path in sorted(glob.glob(os.path.join(ROOT, "LOCO", "funcs_*.cpp"))):
        s = strip_compiler_made(open(path).read())[0]
        # typedefs as the VC5 side reads them (the Mac part of `#ifndef __clang__ ... #else ... #endif` dropped:
        # funcs_r37h.cpp's Istream is RtIstream* there)
        # (a block without #else is not paired with a later block's #else: the template block)
        vt = re.sub(r"^#ifndef __clang__\n((?:(?!^#endif\b).)*?)^#else\n.*?^#endif\n", r"\1", s, flags=re.M | re.S)
        tdefs = dict((m.group(2), m.group(1).strip()) for m in re.finditer(r"^typedef\s+([\w<>\s\*]+?)\s+(\w+)\s*;", vt, re.M))
        kinds = dict((m.group(2), m.group(1)) for m in re.finditer(r"^\s*(struct|class)\s+(\w+)\b", s, re.M))
        funcs = parse_functions(s)
        # object-like #defines of the VC5 side (a `#ifdef __clang__ ... #else` part dropped): a parameter list
        # written with one (BMP_HEAD in funcs_c6.cpp) is read expanded
        vc = re.sub(r"^#ifdef __clang__\n(?:(?!^#endif\b).)*?^#else\n", "", s, flags=re.M | re.S)
        pdefs = dict((m.group(1), m.group(2).strip()) for m in re.finditer(r"^#define\s+(\w+)\s+(\S.*)$", vc, re.M))
        for m in re.finditer(r"^[ \t]*DECOMP_(CDECL|STDCALL|THISCALL|CONSTRUCTOR|DESTRUCTOR)\(\s*0x([0-9a-fA-F]+)\s*,\s*(\w+)\s*\)", s, re.M):
            conv, addr, name = m.group(1), int(m.group(2), 16), m.group(3)
            if in_comment(s, m.start()) or name not in funcs:
                continue
            st, bo, be, ret, params = funcs[name]
            params = re.sub(r"\b\w+\b", lambda d: pdefs.get(d.group(0), d.group(0)), params)
            pps = [param_parts(x) for x in split_args(params)] if params.strip() and params.strip() != "void" else []
            # `// DECOMP_PLAIN [names]` before the function makes its P<T> parameters T* in its export
            prev = s[:st].rstrip().rsplit("\n", 1)[-1]
            pm = re.match(r"\s*// DECOMP_PLAIN\b([\w ]*)", prev)
            if pm:
                pnames = set(pm.group(1).split()) or None
                pps = [(re.sub(r"^P\s*<(.*)>$", lambda q: q.group(1).strip() + "*", t)
                        if t and n and (pnames is None or n in pnames) else t, n) for t, n in pps]
            ps = [t for t, n in pps]
            if conv in ("THISCALL", "CONSTRUCTOR", "DESTRUCTOR"):
                ps = ps[1:]
            ok, fwd, out, local = True, [], [], []
            for i, t in enumerate(ps + [re.sub(r"^(static\s+)?(inline\s+)?", "", ret)]):
                raw = raw_ptr(t, addr) if i < len(ps) and conv in ("THISCALL", "CDECL", "STDCALL") else None
                t = tdefs.get(t, t)
                for n in re.findall(r"P\s*<\s*(\w+)\s*>", t) + re.findall(r"^(\w+)\s*\*$", t) + ([t] if re.match(r"^\w+$", t) else []):
                    if n in kinds:
                        if re.match(r"^\w+$", t) and n not in ("Rect", "Point"):
                            # a file-local struct by value: only a caller that defines a struct of that name can
                            # declare it (checked at the call, local_ok)
                            local.append(n)
                        fwd.append("%s %s;" % (kinds[n], n))
                out.append(raw or t)
            if conv in ("STDCALL", "CDECL") and addr in member_set:
                conv = "THISCALL"
            ret_ = ret_as.get(addr, shim_type(out[-1])) if conv == "THISCALL" else out[-1]
            _callees[addr] = dict(conv=conv, ret=ret_, params=out[:-1], file=os.path.basename(path), ok=ok and not local,
                                  decls=" ".join(sorted(set(fwd))), local=local)
    return _callees


def address_symbol(addr):
    """The name of the item at addr, as a value: an array of unknown size (nothing assumed about its extent)."""
    name = "a_%08x" % addr
    declare(name, 'extern "C" char %s[];' % name)
    return "((u32)%s)" % name


def arg_spans(s, o, e):
    """(start, end) of each top-level argument of the call whose brackets are s[o] and s[e - 1], stripped."""
    out, depth, start, i = [], 0, o + 1, o + 1
    while i < e - 1:
        c = s[i]
        if c in "\"'":
            j = i + 1
            while s[j] != c:
                j += 2 if s[j] == "\\" else 1
            i = j + 1
            continue
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == "<" and re.match(r"<[\w\s\*,<>:]*>\s*[\(\w]", s[i:]) and re.search(r"\b(P|G|ARRT)\s*$", s[:i]):
            depth += 1
        elif c == ">" and depth > 0 and re.search(r"<[\w\s\*,]*$", s[o:i]):
            depth -= 1
        elif c == "," and depth == 0:
            out.append((start, i))
            start = i + 1
        i += 1
    out.append((start, e - 1))
    res = []
    for a, b in out:
        while a < b and s[a].isspace():
            a += 1
        while b > a and s[b - 1].isspace():
            b -= 1
        res.append((a, b))
    return res


def rewrite_addresses(s, consts, keep=()):
    """A constant in a pointer position (ADDRESS_ARGS, and P<T>(K)) -> the symbol at that address. Only constants that
    lie in the image (from 0x401000): P<T>(0) or a small offset is no item. Decided by the form, never by the value:
    a bare number anywhere else stays a number."""
    edits = []

    def take(a, b):
        if any(k0 <= a < k1 for k0, k1 in keep):
            return  # a function listed `fixed` in config/address_names.tsv
        v = const_value(s[a:b], consts)
        if v is not None and 0x401000 <= v < IMAGE_END:
            edits.append((a, b, address_symbol(v)))
    for name, pos in ADDRESS_ARGS.items():
        for m in re.finditer(r"\b%s\s*(?:<[^<>()]*>)?\s*\(" % name, s):
            if m.start() and (s[m.start() - 1] in ".>" or s[m.start() - 1].isalnum() or s[m.start() - 1] == "_"):
                continue
            if s.rfind("\n", 0, m.start()) < s.rfind("//", 0, m.start()):
                continue  # in a line comment
            e = skip_to_match(s, m.end() - 1)
            if e < 0:
                continue
            spans = arg_spans(s, m.end() - 1, e)
            for k in pos:
                if k < len(spans):
                    take(*spans[k])
    for m in re.finditer(r"\bP\s*<", s):
        if m.start() and (s[m.start() - 1].isalnum() or s[m.start() - 1] == "_"):
            continue
        te = skip_to_match(s, m.end() - 1)
        if te < 0:
            continue
        j = te
        while j < len(s) and s[j].isspace():
            j += 1
        if j < len(s) and s[j] == "(":
            ce = skip_to_match(s, j)
            spans = arg_spans(s, j, ce)
            if len(spans) == 1:
                take(*spans[0])
    for a, b, text in sorted(set(edits), reverse=True):
        s = s[:a] + text + s[b:]
    return s


block_externs = set()   # g_ names a `// DECOMP_EXTERN` line declares inside one function of the file



def rewrite_globals(s):
    """G<T>(addr) -> G_(T)(addr): the variable at that address."""
    out, i = [], 0
    # a DECOMP_EXTERN name is declared only inside its own function; another function of
    # the file naming the same variable gets a name of its own (g_<addr>_<type>_x, the same address in the data
    # object), declared in front. Today's files have no such use (it didn't compile).
    ext_ranges = {}
    if block_externs:
        fs = parse_functions(s)
        for n in block_externs:
            for mm in re.finditer(r"\bextern\s+[^;]*\b%s\s*;" % n, s):
                for st_, bo_, be_, r_, p_ in fs.values():
                    if bo_ < mm.start() < be_:
                        ext_ranges.setdefault(n, []).append((bo_, be_))
    for m in re.finditer(r"\bG\s*<", s):
        if m.start() < i:
            continue
        e = skip_to_match(s, m.end() - 1)
        if e < 0:
            continue
        j = e
        while j < len(s) and s[j].isspace():
            j += 1
        if j >= len(s) or s[j] != "(":
            continue  # `G<T>` named in a note, not a variable
        out.append(s[i:m.start()])
        t = s[m.end():e - 1].strip()
        k = skip_to_match(s, j)
        addr = const_value(s[j + 1:k - 1], {})
        if addr is not None:
            # a named variable: the compiler schedules loads from named globals
            # differently from loads at a fixed address (the original had names)
            name = "g_%08x_%s" % (addr, re.sub(r"\W", "_", t))
            if name in ext_ranges and not any(a_ < m.start() < b_ for a_, b_ in ext_ranges[name]):
                name += "_x"
            declare(name, "extern %s %s;" % (t, name))
            out.append(name)
        else:
            out.append("(*(%s*)" % t + s[j:k] + ")")
        i = k
    out.append(s[i:])
    return "".join(out)


def rewrite_casts(s):
    """*P<T>(x), P<T>(x)[i], P<T>(x)->f -> plain pointer casts. C++ 5.0 keeps a
    P<T> temporary in memory and then can't fold `x + 18h` into the load."""
    changed = True
    while changed:
        changed = False
        for m in reversed(list(re.finditer(r"\bP\s*<", s))):
            te = skip_to_match(s, m.end() - 1)
            if te < 0:
                continue
            j = te
            while s[j].isspace():
                j += 1
            if s[j] != "(":
                continue
            ce = skip_to_match(s, j)
            before = s[:m.start()].rstrip()
            after = s[ce:].lstrip()
            deref = before.endswith("*") and not re.search(r"[\w\)\]]\s*\*$", before)
            if deref or after.startswith("[") or after.startswith("->"):
                t = s[m.end():te - 1].strip()
                s = s[:m.start()] + "((%s*)(u32)(%s))" % (t, s[j + 1:ce - 1]) + s[ce:]
                changed = True
                break
    return s


def expr_end(s, i):
    """End of the expression starting at s[i]: a top-level ; , or an unmatched ) ] }."""
    depth = 0
    while i < len(s):
        c = s[i]
        if c in "\"'":
            j = i + 1
            while s[j] != c:
                j += 2 if s[j] == "\\" else 1
            i = j + 1
            continue
        if c in "([{":
            depth += 1
        elif c in ")]}":
            if depth == 0:
                return i
            depth -= 1
        elif c in ";," and depth == 0:
            return i
        i += 1
    return i


def plain_body(body, names, params=()):
    """DECOMP_PLAIN: the P<T> locals of a body (and the P<T> parameters named in params) as plain
    T* variables. Uses that need a P (arithmetic, comparisons, conversions) get a P<T>(x)
    temporary; ->, [], unary * and the variable's own updates use the plain pointer."""
    decls = {}
    out = body
    # declarations: P<T> a = x, b(y), c;
    while True:
        m = None
        for mm in re.finditer(r"(^|[;{}(]|\)\s*)\s*\bP\s*<", out):
            k = mm.end() - 1
            te = skip_to_match(out, k)
            if te < 0:
                continue
            nm = re.match(r"\s*(\w+)\s*(=(?!=)|;|,|\()", out[te:])
            if not nm or nm.group(1) in ("operator",):
                continue
            if names is not None and nm.group(1) not in names:
                continue
            m = (mm.end() - 1 - 1, te)
            break
        if not m:
            break
        ps, te = m
        while out[ps] != "P":
            ps += 1
        t = out[ps + 2:te - 1].strip()
        # the declarators up to the statement's end
        i, pieces = te, []
        end = expr_end(out, i)
        while True:
            seg_end = end
            # one declarator: name [= init | (init)]
            dm = re.match(r"\s*(\w+)\s*", out[i:seg_end])
            name = dm.group(1)
            rest = out[i + dm.end():seg_end]
            if rest.startswith("="):
                init = rest[1:].strip()
                pieces.append("%s = (%s*)(u32)(%s)" % (name, t, init))
            elif rest.startswith("("):
                init = rest[1:rest.rindex(")")].strip()
                pieces.append("%s = (%s*)(u32)(%s)" % (name, t, init))
            else:
                pieces.append(name)
            decls[name] = t
            if seg_end < len(out) and out[seg_end] == ",":
                i = seg_end + 1
                end = expr_end(out, i)
                continue
            break
        out = out[:ps] + "%s* " % t + ", *".join(pieces) + out[end:]
    for name, t in params:
        decls[name] = t
    for name, t in decls.items():
        res, i = [], 0
        for m in re.finditer(r"\b%s\b" % name, out):
            st, en = m.start(), m.end()
            if st < i:
                continue
            before = out[:st].rstrip()
            if before.endswith(".") or before.endswith("->") or before.endswith("::"):
                continue
            after = out[en:]
            a = after.lstrip()
            if re.search(r"\b%s\s*\*$" % re.escape(t), before) or before.endswith(", *"):
                continue  # its declaration
            res.append(out[i:st])
            i = en
            if a.startswith(".p") and not re.match(r"\.p\w", a):
                res.append(name)
                i = en + (len(after) - len(a)) + 2
            elif a.startswith(".a") and not re.match(r"\.a\w", a):
                res.append("((u32)%s)" % name)
                i = en + (len(after) - len(a)) + 2
            elif a.startswith(".n()"):
                res.append(name)
                i = en + (len(after) - len(a)) + 4
            elif a.startswith("->") or a.startswith("[") or a.startswith("++") or a.startswith("--") \
                    or re.match(r"[+-]=", a) or before.endswith("++") or before.endswith("--"):
                res.append(name)
            elif before.endswith("*") and not re.search(r"[\w\)\]]\s*\*$", before):
                res.append(name)  # unary *
            elif re.match(r"=(?!=)", a):
                k = en + (len(after) - len(a)) + 1
                e = expr_end(out, k)
                res.append("%s = (%s*)(u32)(%s)" % (name, t, out[k:e].strip()))
                i = e
            elif before.endswith("&") and not re.search(r"[\w\)\]]\s*&$", before):
                res.append(name)
            else:
                res.append("P<%s>((%s*)%s)" % (t, t, name))
        res.append(out[i:])
        out = "".join(res)
    return out


def rewrite_plain(s, regs, mode="mark"):
    """`// DECOMP_PLAIN` on the line before a registered function makes its P<T> locals
    and parameters plain T* variables for Visual C++ 5.0 (`// DECOMP_PLAIN a b`: only those).
    DECOMP_PLAIN_MODE (for measuring) applies it to every registered function instead: 'all' (locals
    and parameters), 'locals', 'fields' (only the field reads), 'allf' (all three); 'off': nowhere."""
    funcs = parse_functions(s)
    todo = []
    for name, (st, bo, be, ret, params) in funcs.items():
        if name not in regs:
            continue
        names = None
        if mode == "mark":
            prev = s[:st].rstrip().rsplit("\n", 1)[-1]
            m = re.match(r"\s*// DECOMP_PLAIN\b([\w ]*)", prev)
            if not m:
                continue
            names = set(m.group(1).split()) or None
        todo.append((st, bo, be, params, regs[name][1], names))
    pfields = set(re.findall(r"\bP\s*<[^;{}()]*>\s+(\w+)\s*;", s)) - set(
        re.findall(r"\b(?:u8|u16|u32|s8|s16|s32|int|bool|char|void|double|float|[A-Z]\w*)\s*\**\s+(\w+)\s*[;\[]", s))
    for st, bo, be, params, conv, names in sorted(todo, reverse=True):
        if mode in ("fields", "mark", "allf"):
            # a P<T> field read through -> or [] (self->sprite->x): its plain pointer (.p) for
            # Visual C++ 5.0, which then keeps the loaded value as for a T* field
            body = re.sub(r"(->|\.)\s*(%s)\s*(->|\[)" % "|".join(sorted(pfields)) if pfields else r"(?!x)x",
                          lambda m: "%s%s.p%s" % (m.group(1), m.group(2), m.group(3)), s[bo:be])
            s = s[:bo] + body + s[be:]
            be = bo + len(body)
            if mode == "fields":
                continue
        ps = split_args(params) if params.strip() and params.strip() != "void" else []
        pl, newparams = [], params
        for p in ps:
            t, n = param_parts(p)
            pm = re.match(r"P\s*<(.*)>$", t or "")
            if pm and n and mode != "locals" and conv in ("THISCALL", "CDECL", "STDCALL") and (names is None or n in names):
                pl.append((n, pm.group(1).strip()))
                newparams = newparams.replace(p, "%s* %s" % (pm.group(1).strip(), n), 1)
        body = plain_body(s[bo:be], names, pl)
        head = s[st:bo]
        if params:
            head = head.replace(params, newparams, 1)
        s = s[:st] + head + body + s[be:]
    return s


def rewrite_stackbufs(s):
    """StackBuf x(n); -> a local array (the original's stack frame), x.a -> its address."""
    # one declaration per statement: StackBuf a(8), b(8); -> two
    while True:
        t = re.sub(r"\bStackBuf\s+(\w+\s*\([^;()]*\))\s*,\s*", r"StackBuf \1; StackBuf ", s)
        if t == s:
            break
        s = t
    while True:
        m = re.search(r"\bStackBuf\s+(\w+)\s*\(([^;]*)\);", s)
        if not m:
            return s
        name = m.group(1)
        # the rest of the enclosing block
        depth, end = 0, len(s)
        for k in range(m.end(), len(s)):
            if s[k] == "{":
                depth += 1
            elif s[k] == "}":
                if depth == 0:
                    end = k
                    break
                depth -= 1
        mem = "%s_mem%d" % (name, m.start())
        rest = re.sub(r"\b%s\.a\b" % name, "((u32)%s)" % mem, s[m.end():end])
        # a 1- or 2-byte buffer is a u8 / u16 local: the compiler packs it with other small
        # locals in one dword, as the original did (0041e9f0: a read target at +10h, a flag at +13h)
        try:
            n = int(m.group(2).strip().rstrip("uU"), 0)
        except ValueError:
            n = 0
        if n in (1, 2):
            decl = "%s %s[1];" % ("u8" if n == 1 else "u16", mem)
        else:
            decl = "u32 %s[((%s) + 3) / 4];" % (mem, m.group(2))
        s = s[:m.start()] + decl + rest + s[end:]


def rewrite_stackvars(s):
    """StackVar<T> x; -> a plain local of type T, x.a -> its address, x.f -> its field f: a byte or word
    gets its own small slot and a scalar its place among the other scalars, where a StackBuf
    would be a 4-byte-rounded array above them."""
    while True:
        m = re.search(r"\bStackVar\s*<\s*([\w\s\*]+?)\s*>\s*(\w+)\s*;", s)
        if not m:
            return s
        name = m.group(2)
        depth, end = 0, len(s)
        for k in range(m.end(), len(s)):
            if s[k] == "{":
                depth += 1
            elif s[k] == "}":
                if depth == 0:
                    end = k
                    break
                depth -= 1
        var = "%s_var%d" % (name, m.start())
        rest = re.sub(r"\b%s\.a\b" % name, "((u32)&%s)" % var, s[m.end():end])
        rest = re.sub(r"\b%s\.(?=\w)" % name, "%s." % var, rest)  # fields of a struct T (x.left)
        s = s[:m.start()] + "%s %s;" % (m.group(1), var) + rest + s[end:]


def local_ctor_class(ctor, nargs):
    """a LocalObject built by the address of a constructor of config/ctor_names.txt (a __thiscall export
    M_<addr>::M_<addr>, no class of config/classes.tsv) and destroyed inline: its class is M_<addr>, with
    the constructor's own parameter types; else None"""
    cal = callees().get(ctor) if call_names_on and ctor in ctor_set and ctor not in class_of_ctor else None
    if cal and cal["conv"] == "THISCALL" and cal["ok"] and cal["file"] != current_file[0] and len(cal["params"]) == nargs:
        return "M_%08x" % ctor
    return None


def rewrite_local_objects(s):
    """LocalObject x(size, ctor, dtor, args...); -> a local of a declared class of that size
    whose constructor and destructor are ctor and dtor, x.a -> its address. With
    /GX the compiler opens the frame and its states, and destroys it at the end of its block."""
    while True:
        m = re.search(r"\bLocalObject(V?)\s+(\w+)\s*\(", s)
        if not m:
            return s
        e = skip_to_match(s, m.end() - 1)
        semi = re.match(r"\s*;", s[e:])
        a = split_args(s[m.end():e - 1])
        if m.group(1):
            # LocalObjectV x(size, vboff, ctor, dtor, vbdtor, args...): its class has a virtual
            # base at vboff whose virtual destructor it overrides (an ifstream: ios at +0Ch);
            # the compiler pushes 1 (build the virtual base) after the arguments and destroys
            # it with dtor, then vbdtor, both on the virtual base's address
            nfix = 5
            size, vboff, ctor, dtor, vbdtor = (const_value(x, {}) for x in a[:5])
            fixed = (size, vboff, ctor, dtor, vbdtor)
        else:
            nfix = 3
            size, ctor, dtor = (const_value(x, {}) for x in a[:3])
            fixed = (size, ctor, dtor)
            if size is not None and semi and (ctor is None or dtor is None):
                # a function of the file as the constructor and/or destructor: a local of
                # K_<ctor> (both inline) or of the L_ class (built by the address, destroyed inline)
                if ctor is None:
                    key = "K_" + a[1].strip()
                else:
                    key = local_ctor_class(ctor, len(a) - 3) or "L_%08x_%s_%x_%d" % (ctor, a[2].strip(), size, len(a) - 3)
                    if key.startswith("M_"):
                        a = a[:3] + ["(%s)(u32)(%s)" % (t, x) if t.endswith("*") else y
                                     for t, x, y in zip(callees()[ctor]["params"], a[3:], typed_args(callees()[ctor]["params"], a[3:]))]
                fixed = None
        if fixed is None:
            pass
        elif None in fixed or not semi:
            raise ValueError("LocalObject x(size, ctor, dtor, args...) / LocalObjectV x(size, vboff, ctor, dtor, vbdtor, args...): constants")
        rest = a[nfix:]
        if fixed is None:
            pass  # declared by rewrite_inline_classes
        elif m.group(1):
            key = "L_%08x_%08x_%x_%d" % (ctor, dtor, size, len(rest))
            vb = "B_%08x_%x" % (vbdtor, size - vboff)
            vb_decl = "struct %s { char pad[%d]; virtual ~%s(); };" % (vb, size - vboff - 4, vb)
            l_decl = "struct %s : virtual %s { char pad[%d]; %s(%s); virtual ~%s(); };" % (
                key, vb, vboff - 4, key, u32_params(len(rest)), key)
            if library_names and (ctor, dtor, vbdtor, size, vboff) == (0x00463890, 0x00463a80, 0x00464620, 0x5c, 0xc) and not rest:
                declare(vb, vb_decl)   # a local ifstream
                ios_declare(key, l_decl)
                key = "ifstream"
            else:
                declare(vb, vb_decl)
                declare(key, l_decl)
        else:
            named = sized_class(ctor, dtor, size)
            if not named and dtor in class_of_dtor and class_of_ctor.get(ctor) == class_of_dtor[dtor][0] and \
                    same_file_dtor(class_of_dtor[dtor][0]) == dtor and class_of_dtor[dtor][1] and \
                    local_named.setdefault(class_of_dtor[dtor][0], size) == size:
                # a local of a class this file's DECOMP_CONSTRUCTOR declares: that class,
                # which then says the local's size (constructor_head)
                named = class_of_dtor[dtor][0]
            cps = (callees().get(ctor) or {}).get("params") or []
            if named and len(cps) == len(rest):
                key, rest = named, None
                targs = typed_args(cps, a[nfix:])
                if named in local_named:   # pointer parameters take the object's address as a number (P<T>)
                    targs = ["(%s)(u32)(%s)" % (t, x) if t.endswith("*") else y for t, x, y in zip(cps, a[nfix:], targs)]
            else:
                key = "L_%08x_%08x_%x_%d" % (ctor, dtor, size, len(rest))
                declare(key, "struct %s { char pad[%d]; %s(%s); ~%s(); };" % (key, size, key, u32_params(len(rest)), key))
        name = m.group(2)
        depth, end = 0, len(s)
        for k in range(e, len(s)):
            if s[k] == "{":
                depth += 1
            elif s[k] == "}":
                if depth == 0:
                    end = k
                    break
                depth -= 1
        obj = "%s_obj%d" % (name, m.start())
        body = re.sub(r"\b%s\.a\b" % name, "((u32)&%s)" % obj, s[e + semi.end():end])
        if rest is None:   # a named class: its constructor's own parameter types
            s = s[:m.start()] + "%s %s%s;" % (key, obj, "(%s)" % ", ".join(targs) if targs else "") + body + s[end:]
            continue
        if key.startswith("M_"):   # a constructor of config/ctor_names.txt: its arguments already typed
            s = s[:m.start()] + "%s %s%s;" % (key, obj, "(%s)" % ", ".join(rest) if rest else "") + body + s[end:]
            continue
        s = s[:m.start()] + "%s %s%s;" % (key, obj, "(%s)" % ", ".join("(u32)(%s)" % x for x in rest) if rest else "") + body + s[end:]


def parse_functions(s):
    """Top-level function definitions: name -> (start, body_open, end, ret, params text)."""
    funcs = {}
    # the return type stays on the function's line: with \s a blank line above "static" became part of it (C2724)
    for m in re.finditer(r"^(static\s+)?((?:inline\s+)?[\w:<>\* \t,]+?)\s*\b(\w+)\s*\(", s, re.M):
        if m.group(3) in ("if", "for", "while", "switch", "return", "sizeof"):
            continue
        po = m.end() - 1
        pe_ = skip_to_match(s, po)
        if pe_ < 0:
            continue
        rest = s[pe_:pe_ + 40]
        mm = re.match(r"\s*(const\s*)?\{", rest)
        if not mm:
            continue
        bo = pe_ + mm.end() - 1
        be = skip_to_match(s, bo)
        funcs[m.group(3)] = (m.start(), bo, be, m.group(2).strip(), s[po + 1:pe_ - 1])
    return funcs


def param_parts(p):
    """'P<ObjRect> self' -> ('P<ObjRect>', 'self')"""
    p = re.sub(r"/\*.*?\*/", "", p).strip()
    m = re.match(r"(.*?)(\w+)\s*$", p)
    if not m or not m.group(1).strip():  # unnamed parameter
        return p, None
    return m.group(1).strip(), m.group(2)


def shim_type(t):
    return "u32" if re.match(r"P\s*<", t) else t


def destructor_head(s, addr, ps, st, bo, be, nl):
    """DECOMP_DESTRUCTOR: the function becomes the destructor of a class
    M_<addr>, so the compiler builds the original's exception frame (push -1, the
    handler, fs:[0], the state stores). The trailing member_dtor(dtor, self + off)
    statements become members with that destructor at that offset, destroyed by the
    compiler after the body in reverse order, as the original's members were.
    Returns (head, source with those statements removed, new body_open)."""
    body = s[bo + 1:be - 1]
    mem = []
    # base_dtor(dtor, self) as the very last statement: a base class with that
    # (virtual) destructor, which the compiler calls after the members
    base = None
    bm = re.search(r"base_dtor\s*\(\s*(0x[0-9a-fA-F]+)\s*,\s*\w+\s*\)\s*;\s*$", body)
    if bm:
        base = int(bm.group(1), 16)
        body = body[:bm.start()] + re.sub(r"[^\n]", " ", bm.group(0))
    pat = re.compile(r"member_(array_)?dtor\s*\(\s*(0x[0-9a-fA-F]+|[A-Za-z_]\w*)\s*,\s*\(?\s*(\w+)\s*(?:\+\s*(0x[0-9a-fA-F]+|\d+)u?)?\s*\)?"
                     r"\s*(?:,\s*(0x[0-9a-fA-F]+|\d+)u?\s*,\s*(0x[0-9a-fA-F]+|\d+)u?\s*)?\)\s*;\s*$")
    while True:
        m = pat.search(body)
        if not m:
            break
        if bool(m.group(1)) != bool(m.group(5)):
            raise ValueError("%08x: member_array_dtor(dtor, self + off, size, count)" % addr)
        # an array member: count elements of size bytes, destroyed by the
        # eh vector destructor iterator (00467280) with that element destructor
        arr = (int(m.group(5), 0), int(m.group(6), 0)) if m.group(1) else None
        # a name instead of an address: a function of the file that destroys the member
        # inline (its class is made by rewrite_inline_classes)
        d = int(m.group(2), 16) if m.group(2).startswith("0x") else m.group(2)
        if arr and not isinstance(d, int):
            raise ValueError("%08x: member_array_dtor takes a destructor address" % addr)
        mem.insert(0, (int(m.group(4), 0) if m.group(4) else 0, d, arr))
        # blanked to the same length, so the other functions' positions stay valid
        body = body[:m.start()] + re.sub(r"[^\n]", " ", m.group(0))
    # a first statement storing the vtable: the class gets a virtual destructor, so the
    # compiler stores its vtable before the first state, as the original's did
    t, n = param_parts(ps[0])
    vt = re.match(r"\s*\*\s*\(\(u32\*\)\(u32\)\(\s*%s\s*\)\)\s*=\s*(0x[0-9a-fA-F]+)u?\s*;" % n, body)
    if vt:
        body = re.sub(r"[^\n]", " ", vt.group(0)) + body[vt.end():]
    offs = [o for o, _, _ in mem]
    if offs != sorted(offs, reverse=True) or len(set(offs)) != len(offs):
        raise ValueError("%08x: member_dtor calls must come last, highest offset first" % addr)
    fields, cur = [], 4 if vt or base else 0
    bname = None
    if base is not None and base in class_of_dtor:
        bname = use_class(class_of_dtor[base][0])
        if not bname and ctor_defined_here(class_of_dtor[base][0]) and ctor_before(class_of_dtor[base][0], st, s):
            bname = class_of_dtor[base][0]   # this file's DECOMP_CONSTRUCTOR defines the class, ahead of this head
    if base is not None and not bname:
        declare("C_%08x_b" % base, "struct C_%08x_b { virtual ~C_%08x_b(); };" % (base, base))
    for i, (off, d, arr) in enumerate(reversed(mem)):
        if off > cur:
            fields.append("char pad%d[%d];" % (i, off - cur))
        if arr:
            fields.append("%s m%d[%d];" % (array_element(0, d, arr[0]), i, arr[1]))
            cur = off + arr[0] * arr[1]
            continue
        if isinstance(d, str):
            fields.append("D_%s m%d;" % (d, i))
            cur = off + class_bytes(d)
            continue
        mname = use_class(class_of_dtor[d][0]) if d in class_of_dtor else None
        if mname:
            fields.append("%s m%d;" % (mname, i))
            cur = off + class_sizes.get(mname, 4 if class_of_dtor[d][1] else 1)
            continue
        declare("C_%08x_d" % d, "struct C_%08x_d { ~C_%08x_d(); };" % (d, d))
        fields.append("C_%08x_d m%d;" % (d, i))
        cur = off + 1
    # no `self` local when the body left doesn't use it (only members and base): every
    # local takes a frame slot and moves the one the unwind funclet reads `this` from. The cast
    # stays as a statement: without it later functions of the file come out otherwise (004124b0)
    decl = "%s %s = (%s)(u32)this;" % (t, n, t) if re.search(r"\b%s\b" % n, body) else "(void)(u32)this;"
    cls = class_of_dtor.get(addr, ("M_%08x" % addr,))[0]
    if cls in dtor_file_new:
        # a `new` of the class later in this file (rewrite_new): its constructor and its size
        nsize, nps = dtor_file_new[cls]
        if nsize < cur:
            raise ValueError("%08x: new of %d bytes, members up to %d" % (addr, nsize, cur))
        fields.append("char npad[%d]; %s(%s);" % (nsize - cur, cls, ", ".join(nps)) if nsize > cur else "%s(%s);" % (cls, ", ".join(nps)))
    head = "struct %s%s { %s %s~%s(); }; %s::~%s() %s{ %s" % (
        cls, (" : " + bname if bname else " : C_%08x_b" % base) if base is not None else "", " ".join(fields), "virtual " if vt else "",
        cls, cls, cls, nl, decl)
    if cls in block_sizes:
        # a class the file's VC5 block defines (a container template's record class): the destructor only
        head = head[head.index("}; ") + 3:]
    elif same_file_dtor(cls) == addr:
        # its class's DECOMP_CONSTRUCTOR is in this file too: one struct, declared by the first of the two
        if "samecls_" + cls in declared:
            head = head[head.index("}; ") + 3:]
        else:
            declared.add("samecls_" + cls)
            c = [c for c, k in class_of_ctor.items() if k == cls][0]
            head = head.replace("~%s(); };" % cls, "~%s(); %s(%s); };" % (cls, cls, ", ".join(callees()[c]["params"])), 1)
    if "dtorfront_" + cls in declared and head.startswith("struct "):   # called directly from this file: the class declared in front
        declare("dtorcls_" + cls, head[:head.index("}; ") + 2])
        head = head[head.index("}; ") + 3:]
    above = re.match(r"(?:[ \t]*//[^\n]*\n)*", "\n".join(s[:st].rstrip("\n").split("\n")[::-1]) + "\n").group(0)
    if re.search(r"^[ \t]*// DECOMP_INLINE_DESTRUCTOR\b", above, re.M) and os.environ.get("DECOMP_INLINE_DTOR", "1") != "0":
        # `// DECOMP_INLINE_DESTRUCTOR`: the original's ??_G (compiler-made, marked) has this
        # destructor inlined, and its out-of-line copy stands here. VC5 /Ob1 inlines it into the ??_G only when it is
        # `inline`, and then emits the out-of-line copy only where something calls it out of line: STAND-IN, a
        # function DecompFn_outline_<addr> whose unwind destroys a local of the class (its funclet calls the
        # destructor), dropped by the link (/OPT:REF) as the DECOMP_FUNCS stand-ins
        cs = [c for c, k in class_of_ctor.items() if k == cls and callees().get(c)]
        if not cs:
            raise ValueError("%08x: DECOMP_INLINE_DESTRUCTOR needs the class's constructor" % addr)
        # (operator delete: a C++ function, so it may throw, and one the link has)
        oargs = ", ".join("(%s)0" % t for t in callees()[cs[0]]["params"])
        stand = 'extern "C" void DecompFn_outline_%08x() { %s o%s; ::operator delete((void*)0); } ' % (
            addr, cls, "(%s)" % oargs if oargs else "")
        k = head.index("}; ") + 3 if head.startswith("struct ") else 0
        head = head[:k] + stand + head[k:].replace("%s::~%s()" % (cls, cls), "inline %s::~%s()" % (cls, cls), 1)
    s = s[:bo + 1] + body + s[be - 1:]
    return head, s, bo


def array_element(ctor, dtor, size):
    """The element class of an array member: size bytes, a default
    constructor (ctor, 0 when only destroyed) and a destructor. Visual C++ 5.0 builds
    and destroys such a member with the eh vector constructor/destructor iterator,
    passing these two by address; the check confirms both addresses."""
    named = sized_class(ctor, dtor, size)
    if named and (not ctor or not (callees().get(ctor) or {}).get("params")):
        return named
    key = "E_%08x_%08x_%x" % (ctor, dtor, size)
    declare(key, "struct %s { %s%s(); ~%s(); };" % (key, "char pad[%d]; " % size, key, key))
    return key


def parse_member_ctors(body, n, pos, addr):
    """The member_ctor / member_array_ctor / member_zero statements from pos on (offset
    order), blanked; returns ([(off, ctor, args)], body, end). ctor is an address, or the
    name of a function in the file that builds the member inline."""
    blank = lambda m: re.sub(r"[^\n]", " ", m.group(0))
    mems = []
    # member_ctor(ctor, self + off, args...): members built with that constructor
    # (they get a destructor too, as the original's had), in offset order
    mp = re.compile(r"\s*member_(array_)?ctor\s*\(\s*(0x[0-9a-fA-F]+|[A-Za-z_]\w*)\s*,\s*\(?\s*%s\s*(?:\+\s*(0x[0-9a-fA-F]+|\d+)u?)?\s*\)?\s*((?:,[^;]*)?)\)\s*;" % n)
    zp = re.compile(r"\s*member_zero\s*\(\s*\(?\s*%s\s*\+\s*(0x[0-9a-fA-F]+|\d+)u?\s*\)?\s*,\s*(\d+)u?\s*\)\s*;" % n)
    while True:
        mm = mp.match(body, pos)
        if not mm:
            # member_zero(self + off, n): a member of n dwords whose inline constructor
            # clears them, last first (`a = b = c = 0`; Rect-like members)
            zm = zp.match(body, pos)
            if not zm:
                break
            mems.append((int(zm.group(1), 0), None, ("zero", const_value(zm.group(2), {}))))
            body = body[:zm.start()] + blank(zm) + body[zm.end():]
            pos = zm.end()
            continue
        margs = split_args(mm.group(4).lstrip(",")) if mm.group(4).strip() else []
        ctor = int(mm.group(2), 16) if mm.group(2).startswith("0x") else mm.group(2)
        if mm.group(1):
            # member_array_ctor(ctor, self + off, size, count, dtor): an array member
            if len(margs) != 3 or not isinstance(ctor, int):
                raise ValueError("%s: member_array_ctor(ctor, self + off, size, count, dtor)" % addr)
            margs = ("array",) + tuple(const_value(x, {}) for x in margs)
        elif not isinstance(ctor, int) and ctor not in inline_classes:
            raise ValueError("%s: member_ctor(%s, ...): no such function in this file" % (addr, ctor))
        mems.append((int(mm.group(3), 0) if mm.group(3) else 0, ctor, margs))
        body = body[:mm.start()] + blank(mm) + body[mm.end():]
        pos = mm.end()
    return mems, body, pos


def member_fields(mems, cur, dmap=None):
    """The data members (and their initializers) for parse_member_ctors's list, starting at
    offset cur. dmap: offset -> the member's destructor, for a class destroyed inline too."""
    dmap = dmap or {}
    fields, inits = [], []
    for i, (off, c, margs) in enumerate(mems):
        if off > cur:
            fields.append("char pad%d[%d];" % (i, off - cur))
        if margs and margs[0] == "zero":
            zk = "Z_%d" % margs[1]
            declare(zk, "struct %s { u32 v[%d]; %s() { %s = 0; } };" % (
                zk, margs[1], zk, " = ".join("v[%d]" % k for k in range(margs[1]))))
            fields.append("%s m%d;" % (zk, i))
            cur = off + 4 * margs[1]
            continue
        if margs and margs[0] == "array":
            _, size, count, dtor = margs
            fields.append("%s m%d[%d];" % (array_element(c, dtor, size), i, count))
            cur = off + size * count
            continue
        if isinstance(c, str):
            # a member built inline by a function of the file
            fields.append("%s m%d;" % (kname(c), i))
            inits.append("m%d(%s)" % (i, ", ".join("(u32)(%s)" % a for a in margs)))
            cur = off + class_bytes(c)
            continue
        mname = use_class(class_of_ctor[c]) if c in class_of_ctor and ctor_named(c) and (
            off not in dmap or dmap[off] == dtor_of_class.get(class_of_ctor[c])) else None
        if mname and len(callees()[c]["params"]) == len(margs):
            # the member's class by its own name (config/classes.tsv)
            fields.append("%s m%d;" % (mname, i))
            inits.append("m%d(%s)" % (i, ", ".join(typed_args(callees()[c]["params"], margs))))
            cur = off + class_sizes.get(mname, 4 if class_of_dtor[dtor_of_class[mname]][1] else 1)
            continue
        if isinstance(dmap.get(off), int):
            # built by c, destroyed by that address (the L_ names let the check confirm both)
            mk = "L_%08x_%08x_mc%d" % (c, dmap[off], len(margs))
        elif off in dmap:
            raise ValueError("member at +%x: built by an address, destroyed by a function of the file" % off)
        else:
            mk = "C_%08x_mc%d" % (c, len(margs))
        declare(mk, "struct %s { %s(%s); ~%s(); };" % (mk, mk, u32_params(len(margs)), mk))
        fields.append("%s m%d;" % (mk, i))
        inits.append("m%d(%s)" % (i, ", ".join("(u32)(%s)" % a for a in margs)))
        cur = off + 1
    return fields, inits, cur


inline_classes = {}  # function name -> {"kind": "ctor" | "dtor", "size": n}
pairs = {}  # inline constructor function -> the inline destructor function of the same class
dtor_owners = {}  # inline destructor function -> the classes it is the destructor of
local_classes = {}  # L_ class of a LocalObject built by an address, destroyed inline -> (ctor, dtor, size, nargs)
dtor_virtual = set()  # inline destructor functions that store a vtable
inclass_dtors = set()  # K_ classes whose inline destructor is defined in the class (an empty body)
shared_sig = {}  # K_ class of several inline constructor functions -> (bases, fields, virtual, size) of the first
vtables = {}  # class name -> the original's vtable address its constructor or destructor stores


def collect_inline_classes(s, consts):
    """Functions of the file named where a constructor or destructor address would stand:
    member_ctor(Fn, self + off, ...), member_dtor(Fn, self + off), base_ctor(Fn, self, ...),
    base_dtor(Fn, self), new_object(size, Fn, ...)."""
    inline_classes.clear()
    vtables.clear()
    dtor_virtual.clear()
    inclass_dtors.clear()
    shared_sig.clear()
    for m in re.finditer(r"\b(?:member|base)_(ctor|dtor)\s*\(\s*([A-Za-z_]\w*)\s*,", s):
        if m.group(2) not in consts and not in_comment(s, m.start()):
            inline_classes.setdefault(m.group(2), {"kind": m.group(1), "sizes": set(), "plain": False})["plain"] = True
    # LocalObject x(size, ctor, dtor, args...) with a function of the file for either
    pairs.clear()
    dtor_owners.clear()
    local_classes.clear()
    for m in re.finditer(r"\bLocalObject\s+\w+\s*\(", s):
        if in_comment(s, m.start()):
            continue
        a = split_args(s[m.end():skip_to_match(s, m.end() - 1) - 1])
        if len(a) < 3:
            continue
        cn = re.fullmatch(r"[A-Za-z_]\w*", a[1]) and a[1] not in consts
        dn = re.fullmatch(r"[A-Za-z_]\w*", a[2]) and a[2] not in consts
        if not cn and not dn:
            continue
        size = const_value(a[0], consts)
        if size is None:
            raise ValueError("LocalObject x(size, ctor, dtor, ...): size must be a constant")
        if cn:
            k = inline_classes.setdefault(a[1], {"kind": "ctor", "sizes": set(), "plain": False})
            k["plain"] = True
            k["local_size"] = max(k.get("local_size", 0), size)
        if dn:
            inline_classes.setdefault(a[2], {"kind": "dtor", "sizes": set(), "plain": False})
        if cn and dn:
            if pairs.get(a[1], a[2]) != a[2]:
                raise ValueError("%s: built inline for two destructors" % a[1])
            pairs[a[1]] = a[2]
            dtor_owners.setdefault(a[2], set()).add("K_" + a[1])
        elif dn:
            ctor = const_value(a[1], consts)
            if ctor is None:
                raise ValueError("LocalObject: the constructor is an address or a function of the file")
            key = local_ctor_class(ctor, len(a) - 3) or "L_%08x_%s_%x_%d" % (ctor, a[2], size, len(a) - 3)
            local_classes[key] = (ctor, a[2], size, len(a) - 3)
            dtor_owners.setdefault(a[2], set()).add(key)
        else:
            raise ValueError("LocalObject: an inline constructor (%s) needs an inline destructor too" % a[1])
    # `// DECOMP_DTOR_OF Ctor` on the line before a function of the file: that function is the inline destructor of
    # the class Ctor builds inline (as for a LocalObject, without one): a class whose destructor the original only ever
    # inlined (no out-of-line copy in the exe; its body shows in the compiler's scalar deleting destructor)
    for m in re.finditer(r"^[ \t]*// DECOMP_DTOR_OF\s+(\w+)[^\n]*\n(?:[ \t]*//[^\n]*\n)*\s*static\s+(?:inline\s+)?void\s+(\w+)\s*\(", s, re.M):
        c, d = m.group(1), m.group(2)
        if (inline_classes.get(c) or {}).get("kind") != "ctor":
            raise ValueError("DECOMP_DTOR_OF %s: not an inline constructor of this file" % c)
        if pairs.get(c, d) != d:
            raise ValueError("%s: built inline for two destructors" % c)
        inline_classes.setdefault(d, {"kind": "dtor", "sizes": set(), "plain": False})
        pairs[c] = d
        dtor_owners.setdefault(d, set()).add(kname(c))
    for st, en, inner in find_calls(s, "new_object"):
        a = split_args(inner)
        if len(a) >= 2 and re.fullmatch(r"[A-Za-z_]\w*", a[1]) and a[1] not in consts:
            size = const_value(a[0], consts)
            if size is None:
                raise ValueError("new_object(size, ctor, ...): size must be a constant")
            # one class per size (K_<name>_<size>): the same members, padded to that size
            inline_classes.setdefault(a[1], {"kind": "ctor", "sizes": set(), "plain": False})["sizes"].add(size)
    # a constructor paired with an inline destructor and also built by new_object: each sized class K_<ctor>_<size>
    # has that destructor too
    for c, d in list(pairs.items()):
        for size in inline_classes.get(c, {}).get("sizes", ()):
            if not local_sized(c, size):
                dtor_owners.setdefault(d, set()).add("K_%s_%x" % (c, size))
    # which classes each inline destructor function is the destructor of: D_<name> where it is
    # named by member_dtor, or by base_dtor outside an inline destructor; K_<ctor> where a
    # LocalObject pairs it with an inline constructor (its base_dtor then pairs with that
    # constructor's base_ctor); an L_ class for a LocalObject built by an address
    funcs = parse_functions(s)
    dtor_funcs = {n for n, k in inline_classes.items() if k["kind"] == "dtor"}
    for m in re.finditer(r"\b(member|base)_dtor\s*\(\s*([A-Za-z_]\w*)\s*,", s):
        if m.group(2) not in inline_classes:
            continue
        inside = [n for n, f in funcs.items() if f[1] <= m.start() < f[2]]
        if m.group(1) == "member" or not (inside and inside[0] in dtor_funcs):
            dtor_owners.setdefault(m.group(2), set()).add("D_" + m.group(2))
    changed = True
    while changed:
        changed = False
        for d in sorted(dtor_owners):
            if d not in funcs:
                continue
            bm = re.search(r"base_dtor\s*\(\s*([A-Za-z_]\w*)\s*,\s*\w+\s*\)\s*;\s*$", s[funcs[d][1] + 1:funcs[d][2] - 1])
            if not bm or bm.group(1) not in inline_classes:
                continue
            db = bm.group(1)
            for o in sorted(dtor_owners[d]):
                if o.startswith("K_"):
                    c = o[2:]
                    cm = re.match(r"\s*base_ctor\s*\(\s*([A-Za-z_]\w*)\s*,", s[funcs[c][1] + 1:funcs[c][2] - 1]) if c in funcs else None
                    if not cm or cm.group(1) not in inline_classes:
                        raise ValueError("%s: its destructor %s has an inline base (%s), its constructor none" % (c, d, db))
                    if pairs.get(cm.group(1), db) != db:
                        raise ValueError("%s: built inline for two destructors" % cm.group(1))
                    pairs[cm.group(1)] = db
                    want = "K_" + cm.group(1)
                else:
                    want = "D_" + db
                if want not in dtor_owners.setdefault(db, set()):
                    dtor_owners[db].add(want)
                    changed = True


def local_sized(c, size):
    """new_object(size, c) builds the class of c's LocalObject (same size): one class K_<c>, not a sized K_<c>_<size>.
    The original had one class there (one vtable, one ??_G and ??1: 00429490's file entries, vtable 00477d24);
    DECOMP_LOCAL_SIZED=0 turns it off"""
    k = inline_classes.get(c) or {}
    return os.environ.get("DECOMP_LOCAL_SIZED", "1") != "0" and k.get("plain") and k.get("local_size") == size


def class_bytes(c):
    """The size the layout of a member or base of inline class c takes."""
    return inline_classes[c]["bytes"]


def rewrite_inline_classes(s):
    """A function named by member_ctor / base_ctor / new_object becomes the inline
    constructor of a class K_<name>, one named by member_dtor / base_dtor the inline
    destructor of a class D_<name>. A constructor function may start with base_ctor(Fn or
    address, self, args...), then member_ctor / member_zero statements (its members), then a
    vtable store (the class gets a virtual destructor and the compiler stores the vtable), and
    end with `return self;`. A destructor function may start with a vtable store (a virtual
    destructor) and end with base_dtor(Fn or address, self). Visual C++ 5.0 then inlines them
    where the objects are built or destroyed, with the original's exception states (and drops a
    derived class's vtable store that its base's destructor overwrites). Line numbers stay."""
    blank = lambda m: re.sub(r"[^\n]", " ", m.group(0))
    done = set()

    def build(name, stack):
        nonlocal s
        if name in done:
            return
        if name in stack:
            raise ValueError("%s: an inline class that contains itself" % name)
        funcs = parse_functions(s)
        if name not in funcs:
            raise ValueError("%s: used as a constructor or destructor but not defined in this file" % name)
        tm = re.search(r"^[ \t]*// DECOMP_TEMPLATE_CLASS\s+(.+?)\s+(0x[0-9a-fA-F]+|\d+)\b[^\n]*\n(?:[ \t]*//[^\n]*\n)*[ \t]*static\s+[^;{(]*\b%s\s*\(" % name, s, re.M)
        if tm:
            # `// DECOMP_TEMPLATE_CLASS <instance> <size>` before an inline constructor or destructor function: the
            # class it builds or destroys is that class template instance (written in the file's VC5 block), so VC5
            # instantiates the template here and emits its members and ??_G at the end of the object, as the
            # original's compiler did; the function's own text is the Mac build's
            k = inline_classes[name]
            cname = kname(name) if k["kind"] == "ctor" else "D_" + name
            st, bo, be = funcs[name][:3]
            s = s[:st] + "typedef %s %s;" % (tm.group(1), cname) + "\n" * s[st:be].count("\n") + s[be:]
            k["bytes"] = int(tm.group(2), 0)
            done.add(name)
            return
        for dep in re.findall(r"\b(?:member|base)_(?:ctor|dtor)\s*\(\s*([A-Za-z_]\w*)", s[funcs[name][1]:funcs[name][2]]):
            if dep in inline_classes:
                build(dep, stack + (name,))
        if name in pairs:
            build(pairs[name], stack + (name,))  # its destructor first
        k = inline_classes[name]
        st, bo, be, ret, params = parse_functions(s)[name]
        ps = split_args(params) if params.strip() and params.strip() != "void" else []
        if not ps:
            raise ValueError("%s: an inline constructor or destructor takes the object first" % name)
        t, n = param_parts(ps[0])
        # the object as a plain pointer: P<T>'s inline operators inside an inline constructor or
        # destructor count against the compiler's inlining budget (it stopped inlining the
        # second member's destructor in 004239e0)
        pm = re.match(r"P\s*<(.*)>$", t)
        if pm:
            t = pm.group(1).strip() + "*"
        nl = "\n" * s[st:bo].count("\n")
        body = s[bo + 1:be - 1]
        vtp = r"\s*\*\s*\(\(u32\*\)\(u32\)\(\s*%s\s*\)\)\s*=\s*(0x[0-9a-fA-F]+)u?\s*;" % n
        bases, binit, cur, extra = "", "", 0, ""
        if k["kind"] == "dtor":
            if len(ps) != 1:
                raise ValueError("%s: an inline destructor takes only the object" % name)
            bm = re.search(r"base_dtor\s*\(\s*(0x[0-9a-fA-F]+|[A-Za-z_]\w*)\s*,\s*%s\s*\)\s*;\s*$" % n, body)
            if bm:
                body = body[:bm.start()] + blank(bm)
                if bm.group(1).startswith("0x"):
                    base = int(bm.group(1), 16)
                    declare("C_%08x_b" % base, "struct C_%08x_b { virtual ~C_%08x_b(); };" % (base, base))
                    bases, cur = " : C_%08x_b" % base, 4
                else:
                    bases, cur = " : D_%s" % bm.group(1), class_bytes(bm.group(1))
                    if any(o.startswith("K_") for o in dtor_owners.get(name, ())):
                        # paired with an inline constructor: the base is its base's class
                        kb = [o for o in dtor_owners.get(bm.group(1), ()) if o.startswith("K_")]
                        if len(dtor_owners.get(name, ())) > 1 or len(kb) != 1:
                            raise ValueError("%s: an inline destructor of a LocalObject used elsewhere too" % name)
                        bases = " : " + kb[0]
            # trailing member_dtor(dtor, self + off) statements, highest offset first: members
            # the compiler destroys after the body
            dmem = []
            mpat = re.compile(r"member_dtor\s*\(\s*(0x[0-9a-fA-F]+|[A-Za-z_]\w*)\s*,\s*\(?\s*%s\s*(?:\+\s*(0x[0-9a-fA-F]+|\d+)u?)?\s*\)?\s*\)\s*;\s*$" % n)
            while True:
                mm = mpat.search(body)
                if not mm:
                    break
                d = int(mm.group(1), 16) if mm.group(1).startswith("0x") else mm.group(1)
                dmem.insert(0, (int(mm.group(2), 0) if mm.group(2) else 0, d))
                body = body[:mm.start()] + blank(mm)
            k["dmembers"] = dmem
            # a first statement storing the vtable: a virtual destructor, whose vtable store
            # the compiler places itself (it schedules it unlike a plain store)
            vt = re.match(vtp, body)
            if vt:
                body = blank(vt) + body[vt.end():]
                vtables["D_" + name] = int(vt.group(1), 16)
                cur = max(cur, 4)
            dfields = []
            for i, (off, d) in enumerate(dmem):
                if off > cur:
                    dfields.append("char dpad%d[%d];" % (i, off - cur))
                if isinstance(d, str):
                    dfields.append("D_%s dm%d;" % (d, i))
                    cur = off + class_bytes(d)
                else:
                    declare("C_%08x_d" % d, "struct C_%08x_d { ~C_%08x_d(); };" % (d, d))
                    dfields.append("C_%08x_d dm%d;" % (d, i))
                    cur = off + 1
            # the classes this is the destructor of: D_<name>; K_<ctor> of a LocalObject
            # (declared with its constructor); L_ of a LocalObject built by an address
            owners = sorted(dtor_owners.get(name, {"D_" + name}))
            for o in owners:
                if o.startswith("D_"):
                    declare(o, "struct %s%s { %s %s~%s(); };" % (o, bases, " ".join(dfields), "virtual " if vt else "", o))
                elif o.startswith("L_") or o in local_classes:
                    ctor, _, size, nargs = local_classes[o]
                    cps = callees()[ctor]["decls"] + " " if o.startswith("M_") else ""
                    declare(o, "%sstruct %s%s { %s char pad[%d]; %s(%s); %s~%s(); };" % (
                        cps, o, bases, " ".join(dfields), max(size - cur, 1), o,
                        ", ".join(callees()[ctor]["params"]) if o.startswith("M_") else u32_params(nargs), "virtual " if vt else "", o))
                    if vt:
                        vtables[o] = int(vt.group(1), 16)
                elif vt and vtables.get(o, int(vt.group(1), 16)) != int(vt.group(1), 16):
                    raise ValueError("%s: its constructor and destructor %s store different vtables" % (o, name))
            if vt:
                dtor_virtual.add(name)
            # a member's inline destructor (D_) uses `this` itself, not a `self` local
            heads = ["inline %s::~%s() %s{ %s" % (o, o, nl, "(void)(u32)this; /*@this:%s:%s*/" % (t, n) if o.startswith("D_")
                     else "%s %s = (%s)(u32)this;" % (t, n, t)) for o in owners]
            head = heads[0]
            flat = re.sub(r"//[^\n]*|/\*.*?\*/", " ", body, flags=re.S).replace("\n", " ")
            extra = "".join(" " + h.replace(nl, "") + flat + "}" for h in heads[1:])
            if (os.environ.get("DECOMP_INCLASS_DTOR", "1") != "0" and not flat.strip() and len(owners) == 1
                    and owners[0].startswith("K_")):
                # a LocalObject's inline destructor whose whole work is the compiler's (its
                # vtable store, members, base) is defined in its class, `virtual ~K() {}`, as a header writes it:
                # VC5 then emits its out-of-line copy before the class's ??_G, as the original's (00429820,
                # 00429830); defined after the constructor out of the class, it came after the ??_G
                inclass_dtors.add(owners[0])
                s = s[:st] + nl + re.sub(r"[^\n]", " ", s[bo:be]) + s[be:]
                k["bytes"] = max(cur, 1)
                done.add(name)
                return
        else:
            pos = 0
            bm = re.match(r"\s*base_ctor\s*\(\s*(0x[0-9a-fA-F]+|[A-Za-z_]\w*)\s*,\s*%s\s*((?:,[^;]*)?)\)\s*;" % n, body)
            if bm:
                bargs = split_args(bm.group(2).lstrip(",")) if bm.group(2).strip() else []
                body = blank(bm) + body[bm.end():]
                pos = bm.end()
                if bm.group(1).startswith("0x"):
                    bk = "C_%08x_cb%d" % (int(bm.group(1), 16), len(bargs))
                    declare(bk, "struct %s { %s(%s); virtual ~%s(); };" % (bk, bk, u32_params(len(bargs)), bk))
                    cur = 4
                else:
                    bk = kname(bm.group(1))
                    cur = class_bytes(bm.group(1))
                bases = " : " + bk
                binit = "%s(%s)" % (bk, ", ".join("(u32)(%s)" % x for x in bargs))
            mems, body, pos = parse_member_ctors(body, n, pos, name)
            vt = re.match(vtp, body[pos:])
            # the class's out-of-line virtual destructor is a function of this file too
            # (config/classes.tsv `funclet`): the class is novtable (as class_struct gives that destructor in its own
            # file) and the constructor keeps its vtable store as written
            own_nv = vt and kname(name).startswith("K_") and os.environ.get("DECOMP_INLINE_NOVTABLE", "1") != "0" and \
                (callees().get(dtor_of_class.get(kname(name))) or {}).get("file") == current_file[0]
            if vt and own_nv:
                vt = "novtable"
                cur = max(cur, 4)
            elif vt:
                body = body[:pos] + blank(vt) + body[pos + vt.end():]
                cur = max(cur, 4)
            rm = re.search(r"return\s+%s\s*;\s*$" % n, body)
            if rm:
                body = body[:rm.start()] + blank(rm)
            dmap = {}
            if name in pairs:
                # its destructor's member list: the same offsets, each member's class
                # gets that destructor
                dm = inline_classes[pairs[name]].get("dmembers", [])
                dmap = dict(dm)
                if sorted(dmap) != sorted(off for off, c, margs in mems if not (margs and margs[0] in ("zero", "array"))):
                    raise ValueError("%s and %s: the member lists differ" % (name, pairs[name]))
            fields, inits, cur = member_fields(mems, cur, dmap)
            inits = ([binit] if binit else []) + inits
            rest = ", ".join(ps[1:])
            if name in pairs:
                # its destructor is a function of the file too
                if pairs[name] in dtor_virtual:
                    vt = vt or True
            variants = ([(kname(name), k.get("local_size", 0))] if k["plain"] or not k["sizes"] else []) + [
                ("K_%s_%x" % (name, size), size) for size in sorted(k["sizes"]) if not local_sized(name, size)]
            heads = []
            for cname, size in variants:
                ctors = "%s(%s);" % (cname, rest)
                if name in inline_class_of and cname == kname(name):
                    # one class, several inline constructor functions of the file (config/classes.tsv): one struct
                    # with all their constructors; each function's layout must agree
                    group = [g for g in sorted(inline_classes) if kname(g) == cname and inline_classes[g]["kind"] == "ctor"]
                    if (k["sizes"] or any(inline_classes[g]["sizes"] for g in group)) or len(group) < 2:
                        raise ValueError("%s: class %s with sizes or one constructor" % (name, cname))
                    if cname not in declared:   # declared by the first: every function of the group not rewritten yet
                        ctors = " ".join("%s(%s);" % (cname, ", ".join(split_args(parse_functions(s)[g][4])[1:])) for g in group)
                    sig = (bases, tuple(fields), bool(vt), cur)
                    if shared_sig.setdefault(cname, sig) != sig:
                        raise ValueError("%s: its layout differs from the other constructors of %s" % (name, cname))
                nv = "__declspec(novtable) " if vt == "novtable" else ""
                declare(cname, "struct %s%s%s { %s%s %s %s~%s()%s };" % (
                    nv, cname, bases, " ".join(fields), " char tail[%d];" % (size - cur) if size > cur else "",
                    ctors, "virtual " if vt else "", cname, " {}" if cname in inclass_dtors else ";"))
                if vt and vt is not True and vt != "novtable":
                    vtables[cname] = int(vt.group(1), 16)
                heads.append("inline %s::%s(%s) %s%s{ %s %s = (%s)(u32)this;" % (
                    cname, cname, rest, ": %s " % ", ".join(inits) if inits else "", nl, t, n, t))
            head = heads[0]
            # the other sizes' constructors: the same text on the function's last line
            flat = re.sub(r"//[^\n]*|/\*.*?\*/", " ", body, flags=re.S).replace("\n", " ")
            extra = "".join(" " + h.replace(nl, "") + flat + "}" for h in heads[1:])
        k["bytes"] = max(cur, 1)
        s = s[:st] + head + body + s[be - 1:be] + extra + s[be:]
        done.add(name)

    for name in sorted(inline_classes):
        build(name, ())
    return s


def constructor_head(s, addr, ps, st, bo, be, nl):
    """DECOMP_CONSTRUCTOR: base_ctor(ctor, self, args...) as the first
    statement makes a base class with that constructor (and a destructor, so the
    compiler opens the exception frame); a following vtable store becomes the class's
    own (a virtual destructor); `return self;` at the end is the constructor's
    implicit result. The rest is the constructor's body."""
    body = s[bo + 1:be - 1]
    t, n = param_parts(ps[0])
    pm = re.match(r"P\s*<(.*)>$", t or "")
    if pm and re.match(r"\s*// DECOMP_PLAIN\s*$", s[:st].rstrip().rsplit("\n", 1)[-1]):
        # a DECOMP_PLAIN constructor's object as a plain pointer too (P<u8>'s inline operators count against
        # the compiler's inlining budget, so a member's inline base constructor stayed a call in 00410510)
        t = pm.group(1).strip() + "*"
    blank = lambda m: re.sub(r"[^\n]", " ", m.group(0))
    bm = re.match(r"\s*base_ctor\s*\(\s*(0x[0-9a-fA-F]+)\s*,\s*%s\s*((?:,[^;]*)?)\)\s*;" % n, body)
    if bm:
        base = int(bm.group(1), 16)
        bargs = split_args(bm.group(2).lstrip(",")) if bm.group(2).strip() else []
        body = blank(bm) + body[bm.end():]
    else:
        # no base class: only its members, its vtable store and its body
        base, bargs = None, []
    mems, body, pos = parse_member_ctors(body, n, bm.end() if bm else 0, "%08x" % addr)
    vt = re.match(r"\s*\*\s*\(\(u32\*\)\(u32\)\(\s*%s\s*\)\)\s*=\s*(0x[0-9a-fA-F]+)u?\s*;" % n, body[pos:])
    if not vt:
        # the store a few statements on: after declarations of `self` under another type or simple field
        # stores, `*P<u32>(self) = ...` / `self->vtbl = ...`. Written by hand it overwrites the compiler's own store,
        # which then goes, and with it the vtable reference that makes VC5 emit the class's ??_G after the
        # constructor (as the original's): the compiler's store takes its place
        alias = [n]
        adecl = []   # (start, end, type, name) of each `P<T> x = self;` before the store
        k = pos
        while True:
            d = re.match(r"\s*P\s*<\s*(\w+)\s*>\s*(\w+)\s*(?:=\s*%s\s*;|\(\s*%s(?:\.a)?\s*\)\s*;)" % (n, n), body[k:])
            if d:
                alias.append(d.group(2))
                adecl.append((k, k + d.end(), d.group(1), d.group(2)))
                k += d.end()
                continue
            names = "|".join(alias)
            v = re.match(r"\s*(?:\*\s*\(\(u32\*\)\(u32\)\(\s*(?:%s)(?:\.a)?\s*\)\)|(?:%s)->(?:vtbl|vtable))\s*=\s*(0x0*47[0-9a-fA-F]{4})u?\s*;"
                         % (names, names), body[k:])
            if v and addr not in vtstore_hand and class_of_ctor.get(addr) in dtor_of_class and \
                    os.environ.get("DECOMP_LATE_VTSTORE", "1") != "0":   # a class with its destructor (classes.tsv)
                body = body[:k] + blank(v) + body[k + v.end():]
                vt = v
                # the alias is `this` itself to the optimizer (a pointer cast, not the u32 of P<T>(u32)): its loads
                # can then move above the compiler's vtable store, as the original's member accesses did
                # (0040d500, 00427370, 0044ae80: field loads scheduled before the store); on the same line
                if os.environ.get("DECOMP_ALIAS_THIS", "1") != "0":
                    for a0, a1, at, an in reversed(adecl):
                        seg = body[a0:a1]
                        m0 = re.search(r"P\s*<", seg)
                        rep = "P<%s> %s((%s*)this);" % (at, an, at)
                        body = body[:a0 + m0.start()] + rep + " " * max(0, len(seg) - m0.start() - len(rep)) + body[a1:]
                break
            f = re.match(r"\s*(?:%s)->\w+\s*=\s*[\w\s+]*;" % names, body[k:])
            if not f:
                break
            k += f.end()
    elif vt:
        body = body[:pos] + blank(vt) + body[pos + vt.end():]
    if vt:
        vtables["M_%08x" % addr] = int(vt.group(1), 16)  # checked like those of the inline classes
    rm = re.search(r"return\s+%s\s*;\s*$" % n, body)
    if rm:
        body = body[:rm.start()] + blank(rm)
    bcls = use_class(class_of_ctor[base]) if base in class_of_ctor and ctor_named(base) else None
    if (not bcls and base in class_of_ctor and ctor_defined_here(class_of_ctor[base])
            and ctor_before(class_of_ctor[base], st, s) and same_file_dtor(class_of_ctor[base]) is not None):
        bcls = class_of_ctor[base]   # this file's DECOMP_CONSTRUCTOR (and DESTRUCTOR) define the base class, ahead of this
    if bcls and len(callees()[base]["params"]) == len(bargs):
        # the base class by its own name (config/classes.tsv)
        key = bcls
        inits0 = ["%s(%s)" % (key, ", ".join(typed_args(callees()[base]["params"], bargs)))]
    elif base is not None:
        key = "C_%08x_cb%d" % (base, len(bargs))
        declare(key, "struct %s { %s(%s); virtual ~%s(); };" % (key, key, u32_params(len(bargs)), key))
        inits0 = ["%s(%s)" % (key, ", ".join("(u32)(%s)" % a for a in bargs))]
    else:
        inits0 = []
    fields, inits, cur = member_fields(mems, block_sizes.get(key, 4) if base is not None else 4 if vt else 0)  # after the vtable pointer (a base the file defines: its size)
    inits = inits0 + inits
    rest = ", ".join(ps[1:])
    head = "struct M_%08x%s { %s M_%08x(%s); %s}; M_%08x::M_%08x(%s) %s%s{ %s %s = (%s)(u32)this;" % (
        addr, " : " + key if base is not None else "", " ".join(fields), addr, rest,
        "virtual ~M_%08x(); " % addr if vt else "", addr, addr, rest,
        ": %s " % ", ".join(inits) if inits else "", nl, t, n, t)
    nsz = new_here.get(addr)
    if nsz:
        # a later function of this file makes the class with `new` (new_object(size,
        # this constructor)): the class says the size the original's had (STAND-IN for the members the class
        # lacks; tools/decomp_match.py rewrite_new names the class there)
        head = head.replace("M_%08x(%s); " % (addr, rest), "M_%08x(%s); void* operator new(unsigned) { return ::operator new(%#x); } " % (
            addr, rest, nsz), 1)
    if "M_%08x" % addr in block_sizes:
        # a class the file's VC5 block defines (a container template's record class): the constructor only
        head = head[head.index("}; ") + 3:]
    pdt = same_file_dtor("M_%08x" % addr)
    if pdt is not None and "M_%08x" % addr not in block_sizes:
        # its class's DECOMP_DESTRUCTOR is in this file too (config/classes.tsv): one struct, declared by the first
        if "samecls_M_%08x" % addr in declared:
            head = head[head.index("}; ") + 3:]
        else:
            declared.add("samecls_M_%08x" % addr)
            if not vt:
                head = head.replace("M_%08x(%s); }" % (addr, rest), "M_%08x(%s); %s~M_%08x(); }" % (
                    addr, rest, "virtual " if class_of_dtor[pdt][1] else "", addr), 1)
            for c in [c for c, k in class_of_ctor.items() if k == "M_%08x" % addr and c != addr]:
                # the class's other constructors (same_file_dtor: __thiscall ones of this file), declared with it
                head = callees()[c]["decls"] + " " + head.replace("{ ", "{ M_%08x(%s); " % (addr, ", ".join(callees()[c]["params"])), 1)
            if "M_%08x" % addr in local_named and vt and not fields:
                # a later function of this file has a local of the class (rewrite_local_objects): the class says
                # its size (STAND-IN for the members the class lacks)
                head = head.replace("{ ", "{ char lpad[%d]; " % (local_named["M_%08x" % addr] - 4), 1)
    s = s[:bo + 1] + body + s[be - 1:]
    return head, s, bo


# constructors whose late vtable store stays as written (config/vtstore_hand.tsv; constructor_head)
vtstore_hand = read_addr_set(os.path.join(ROOT, "config/vtstore_hand.tsv")) if os.path.exists(os.path.join(ROOT, "config/vtstore_hand.tsv")) else set()
current_file = [""]
# DECOMP_AS_FILE=funcs_x.cpp: compile a work copy (permute.py, c2why.py, a probe) as that src file: the same-file
# callee rules, its address-name pad and its head offset (drafts measured in a source file's context)
as_file = os.environ.get("DECOMP_AS_FILE") or None
current_path = [""]  # the file being compiled (it may live outside src/: c2why, a search's work copy)
made_here = {}   # this file's DECOMP_COMPILER_MADE functions: addr -> (class, name)
local_named = {}   # classes this file's DECOMP_CONSTRUCTOR declares with a local's size (constructor_head): name -> size
block_sizes = {}   # classes the file defines itself (its VC5 block): name -> size (DECOMP_SIZE), prepare


def prepare(path):
    """Returns (rewritten source, {addr: (name, conv, line range)})."""
    s, made = strip_compiler_made(open(path).read())
    new_here.clear()
    made_here.clear()
    local_named.clear()
    made_here.update(made)
    # a class of config/classes.tsv the file defines itself (the record classes of the container template
    # block, `struct M_<addr> ... { ... // DECOMP_SIZE n`): the tool declares no struct of its own for it, and as a
    # base its layout takes n bytes
    block_sizes.clear()
    for m in re.finditer(r"^struct (M_[0-9a-f]{8})\b[^;{]*\{[^\n]*?(?:// DECOMP_SIZE (0x[0-9a-fA-F]+|\d+))?$", s, re.M):
        for k in ("ucls_", "newcls_", "newdt_", "class_"):
            declared.add(k + m.group(1))
        if m.group(2):
            block_sizes[m.group(1)] = int(m.group(2), 0)
    late_here[0] = bool(re.search(r"^[ \t]*// DECOMP_LATE_DECLS\b", s, re.M))
    current_file[0] = as_file or os.path.basename(path)
    current_path[0] = os.path.abspath(path)
    # the classes this file builds arrays of through a default constructor closure (member_array_ctor with a
    # closure, closure_of): every declaration of such a class in the file carries the default arguments, so VC5
    # makes the closure (??_F) itself wherever the class was declared first (00458af0 in 004589b0's file)
    closure_here.clear()
    for m in re.finditer(r"\bmember_array_ctor\s*\(\s*(0x[0-9a-fA-F]+)", s):
        cl = closure_of(int(m.group(1), 16))
        if cl and cl[0] in class_of_ctor:
            closure_here.setdefault(class_of_ctor[cl[0]], cl)
    stdlib_in_file[0] = bool(re.search(r"^[ \t]*#\s*include\s*<stdlib\.h>", s, re.M))
    # a function of the file that takes the built-in-place type by name (a callee whose callers pass Point(x, y) /
    # Rect(l, t, r, b)): the type is declared ahead, as for its callers
    for t in ("RectC", "PointC"):
        if re.search(r"\b%s\b" % t, s):
            declare(t, BYVAL_CTORS[t])
    # `// DECOMP_SYMBOLS n: why` stands for n names the original declared before this point:
    # n unused typedefs on the same line, so line numbers stay
    # (n of 4096 or more: the same typedefs made by the DecompSymW macros, so the text stays short:
    # the names' counter that sets operand-order keys is 16 bits, and a count past 65536 wraps it)
    s = re.sub(r"^[ \t]*// DECOMP_SYMBOLS (\d+)\b.*$", lambda m: symbols_text(m.start(), int(m.group(1))), s, flags=re.M)
    # `// DECOMP_FUNCS n: why` stands for n functions the original compiled before this point:
    # n empty functions on the same line (each advances the back end's counter by 2)
    s = re.sub(r"^[ \t]*// DECOMP_FUNCS (\d+)\b.*$",
               lambda m: funcs_text(m.start(), int(m.group(1)), not FIRST_REG.search(s, 0, m.start())), s, flags=re.M)
    # `// DECOMP_EXTERN T 0xADDR: why` declares the global G<T>(0xADDR) on this line (`extern T g_...;`, block scope
    # inside a function) instead of before the file: its symbol number, the operand sort key of its reads (ORDER),
    # is then that of this point. Uses before the line must name the address with another type.
    def extern_here(m):
        t, a = m.group(2).strip(), int(m.group(3), 16)
        name = "g_%08x_%s" % (a, re.sub(r"\W", "_", t))
        declared.add(name)
        block_externs.add(name)
        return "%sextern %s %s;" % (m.group(1), t, name)
    s = re.sub(r"^([ \t]*)// DECOMP_EXTERN (.+?) (0x[0-9a-fA-F]+)\b.*$", extern_here, s, flags=re.M)
    for m in re.finditer(r"^[ \t]*// DECOMP_VARARGS (0x[0-9a-fA-F]+)\b", s, re.M):
        varargs_slots.add(int(m.group(1), 16))
    for m in re.finditer(r"^[ \t]*// DECOMP_FIXED_ARGS (\w+)\b", s, re.M):
        # STAND-IN: a variadic library function (sprintf) declared with this file's call's own arguments, not as
        # its header does; for register choices of the file's other functions
        declared.add("fixedargs_" + m.group(1))
    consts = {}
    for m in re.finditer(r"^static const u32 (\w+) = (0x[0-9a-fA-F]+)", s, re.M):
        consts[m.group(1)] = int(m.group(2), 16)
    if import_names_on:
        # a constant named as the import at its slot (`static const u32 OffsetRect = 0x00477374;`) gives way to
        # the import's own declaration: the constant becomes OffsetRect_slot
        for k, v in list(consts.items()):
            if iat.get(v) == k:
                s = re.sub(r"\b%s\b" % k, k + "_slot", s)
                consts[k + "_slot"] = consts.pop(k)
    regs = {}
    # only at a line's start: a commented-out registration (`// DECOMP_THISCALL(...)`, or one in a draft parked
    # inside /* ... */) registers nothing
    for m in re.finditer(r"^[ \t]*DECOMP_(CDECL|STDCALL|THISCALL|DESTRUCTOR|CONSTRUCTOR)\(\s*0x([0-9a-fA-F]+)\s*,\s*(\w+)\s*\)", s, re.M):
        if in_comment(s, m.start()):
            continue
        regs[m.group(3)] = (int(m.group(2), 16), m.group(1))
    funcs = parse_functions(s)
    # `// DECOMP_RAW` on a line of its own: the file is already Visual C++ 5.0 input (plain C++ written by hand, no
    # wrapper forms) and is compiled as it is; each registered function's definition must carry M_<addr> in its name
    # (`RouteView::M_0040b880_NextPiece`, or the tool's own `M_0040b880::f`; the compare finds it by its mangled name).
    # For comparing hand-written forms, or the tool's generated text edited by hand.
    if re.search(r"^// DECOMP_RAW\b", s, re.M):
        info = {}
        for name, (addr, conv) in regs.items():
            for m in re.finditer(r"\bM_%08x\w*(?:::~?\w+)?\s*\(" % addr, s):
                pe_ = skip_to_match(s, m.end() - 1)
                if not re.match(r"\s*(const\s*)?[{:]", s[pe_:]):  # a declaration, not the definition
                    continue
                be = skip_to_match(s, s.index("{", pe_))
                info[addr] = (name, conv, s[:m.start()].count("\n") + 1, s[:be].count("\n") + 1)
                break
        return s, [], info
    # a direct call between registered functions is a real call in the original:
    # route it through the address, like the other calls
    for name, (addr, conv) in regs.items():
        if name not in funcs:
            continue
        for st, en, inner in reversed(list(find_calls(s, name))):
            if any(f[0] <= st < f[1] for f in funcs.values()) and not any(f[1] <= st < f[2] for f in funcs.values()):
                continue  # the definition itself
            helper = "call_this" if conv in ("THISCALL", "DESTRUCTOR", "CONSTRUCTOR") else "rt_call"
            s = s[:st] + "%s(0x%08x, %s)" % (helper, addr, inner) + s[en:]
        funcs = parse_functions(s)
    # inline every function so the exported versions below hold the whole body
    edits = []
    for name, (st, bo, be, ret, params) in funcs.items():
        if s.startswith("static", st) and not ret.startswith("inline"):
            edits.append((st + len("static"), " inline"))
    for pos, text in sorted(edits, reverse=True):
        s = s[:pos] + text + s[pos:]
    plain_mode = os.environ.get("DECOMP_PLAIN_MODE", "mark")
    if plain_mode != "off":
        s = rewrite_plain(s, regs, plain_mode)
    byval_structs.clear()
    byval_structs.update(re.findall(r"^[ \t]*// DECOMP_BYVAL (\w+)\b", s, re.M))
    rect_vars.clear()
    rect_vars.update((m.group(2), m.group(1)) for m in re.finditer(r"\b(Rect|Point)\s+(\w+)\s*[;=(,)]", s))
    collect_inline_classes(s, consts)
    s = rewrite_local_objects(s)
    s = rewrite_stackbufs(s)
    s = rewrite_stackvars(s)
    if os.environ.get("DECOMP_FIXED_ADDRESSES") != "1" and address_pads.get(current_file[0], 0) is not None:
        fs = parse_functions(s)
        keep = [(fs[n][0], fs[n][2]) for n, (a, c) in regs.items() if a in address_fixed and n in fs]
        s = rewrite_addresses(s, consts, keep)
    s = rewrite_globals(s)
    s = rewrite_casts(s)
    vm_slots.clear()
    dtor_file_new.clear()
    class_sizes.clear()
    # a class an array member of the file holds (member_array_ctor / member_array_dtor), declared at its size first
    for m in re.finditer(r"\bmember_array_ctor\s*\(\s*(0x[0-9a-fA-F]+)\s*,[^,;]*,\s*(0x[0-9a-fA-F]+|\d+)\s*,[^,;]*,\s*(0x[0-9a-fA-F]+)\s*\)", s):
        sized_class(int(m.group(1), 16), int(m.group(3), 16), int(m.group(2), 0))
    for m in re.finditer(r"\bmember_array_dtor\s*\(\s*(0x[0-9a-fA-F]+)\s*,[^,;]*,\s*(0x[0-9a-fA-F]+|\d+)\s*,", s):
        sized_class(0, int(m.group(1), 16), int(m.group(2), 0))
    # a class an array of the file holds (delete_array), declared at its size before any direct call names it
    for _, _, inner in find_calls(s, "delete_array"):
        a = split_args(inner)
        if len(a) == 3 and None not in (const_value(a[1], consts), const_value(a[2], consts)):
            sized_class(0, const_value(a[2], consts), const_value(a[1], consts))
    s = rewrite_calls(s, consts)
    declare_methods()
    s = rewrite_new(s, consts)
    s = rewrite_delete_arrays(s, consts)
    s = rewrite_delete_member_arrays(s, consts)
    s = rewrite_new_arrays(s, consts)
    s = rewrite_inline_classes(s)
    funcs = parse_functions(s)
    shims, info, heads = [], {}, []
    for name, (addr, conv) in regs.items():
        if name not in funcs:
            continue
        st, bo, be, ret, params = funcs[name]
        if not use_shims:
            # the function itself becomes the exported one (a wrapper only gets
            # small functions inlined): same text, a different header
            ret_ = shim_type(re.sub(r"^inline\s+", "", ret))
            if conv == "THISCALL":
                ret_ = ret_as.get(addr, ret_)
            ps = split_args(params) if params.strip() and params.strip() != "void" else []
            nl = "\n" * s[st:bo].count("\n")
            if conv in ("DESTRUCTOR", "CONSTRUCTOR"):
                head, s, bo = (destructor_head if conv == "DESTRUCTOR" else constructor_head)(s, addr, ps, st, bo, be, nl)
                heads.append((st, bo + 1, head))
                funcs = parse_functions(s)
                info[addr] = (name, conv, s[:st].count("\n") + 1, s[:funcs[name][2]].count("\n") + 1)
                continue
            if conv == "THISCALL" and addr in ctor_set:
                # a constructor: its final `return self;` is the constructor's own result
                t, n = param_parts(ps[0])
                body = s[bo + 1:be - 1]
                rm = re.search(r"return\s+%s\s*;(\s*)$" % n, body)
                if not rm:
                    raise ValueError("%08x: a constructor (config/ctor_names.txt) ends with `return %s;`" % (addr, n))
                s = s[:bo + 1 + rm.start()] + re.sub(r"[^\n]", " ", rm.group(0)) + s[bo + 1 + rm.end():]
                # an early `return self;`: a plain `return;` (a constructor's result is `this` on every path; C2534)
                body = s[bo + 1:be - 1]
                body = re.sub(r"\breturn\s+%s\s*;" % n, lambda m: "return;" + " " * (len(m.group(0)) - 7), body)
                s = s[:bo + 1] + body + s[be - 1:]
                rest, pro = [], ""
                for p in ps[1:]:   # P<T> parameters of config/call_rawptr.txt as T* (as callees() gives them)
                    pt, pn = param_parts(p)
                    raw = raw_ptr(pt, addr)
                    rest.append(("%s %s_r" % (raw, pn) if pn else raw) if raw else p)
                    pro += " %s %s((u32)%s_r);" % (pt, pn, pn) if raw and pn else ""
                rest = ", ".join(rest)
                head = "struct M_%08x { M_%08x(%s); }; M_%08x::M_%08x(%s) %s{ %s %s = (%s)(u32)this;%s" % (
                    addr, addr, rest, addr, addr, rest, nl, t, n, t, pro)
                if "ctorcls_%08x" % addr in declared:   # declared in front, for a `new` in this file
                    head = head[head.index("}; ") + 3:]
                cls = class_of_ctor.get(addr)
                if cls and cls != "M_%08x" % addr and same_file_dtor(cls) is not None and "samecls_" + cls in declared:
                    # another constructor of a class this file's DECOMP_CONSTRUCTOR declared above:
                    # a member of that class; its first statement's vtable store is the compiler's
                    head = "%s::%s(%s) %s{ %s %s = (%s)(u32)this;%s" % (cls, cls, rest, nl, t, n, t, pro)
                    body = s[bo + 1:be - 1]
                    v = re.match(r"\s*\*\s*\(\(u32\*\)\(u32\)\(\s*%s\s*\)\)\s*=\s*(0x0*47[0-9a-fA-F]{4})u?\s*;" % n, body)
                    if v and class_of_dtor[dtor_of_class[cls]][1]:
                        s = s[:bo + 1] + re.sub(r"[^\n]", " ", v.group(0)) + body[v.end():] + s[be - 1:]
                elif cls and dtor_of_class.get(cls) in dtor_set:
                    head = "%s%s::%s(%s) %s{ %s %s = (%s)(u32)this;%s" % (class_struct(cls), cls, cls, rest, nl, t, n, t, pro)
            elif conv == "THISCALL" and addr in dtor_set:
                # a destructor of a class of config/classes.tsv: no result, no parameters but `this`
                if ret_ != "void" or len(ps) != 1:
                    raise ValueError("%08x: a destructor (config/dtor_names.txt) returns nothing and takes only this" % addr)
                t, n = param_parts(ps[0])
                cls = class_of_dtor[addr][0]
                head = "%s%s::~%s() %s{ %s %s = (%s)(u32)this;" % (class_struct(cls), cls, cls, nl, t, n, t)
            elif conv == "THISCALL":
                t, n = param_parts(ps[0])
                rest, pro = [], ""
                for p in ps[1:]:
                    pt, pn = param_parts(p)
                    raw = raw_ptr(pt, addr)
                    rest.append(("%s %s_r" % (raw, pn) if pn else raw) if raw else p)
                    # the parameter itself under its P<T> name (a reference, no copy: a copy is a new local
                    # that moves the register choices)
                    if raw and pn and addr in raw_refs:
                        pro += " %s& %s = *(%s*)&%s_r;" % (pt, pn, pt, pn)
                    else:
                        pro += " %s %s((u32)%s_r);" % (pt, pn, pn) if raw and pn else ""
                rest = ", ".join(rest)
                head = "struct M_%08x { %s f(%s); }; %s M_%08x::f(%s) %s{ %s %s = (%s)(u32)this;%s" % (
                    addr, ret_, rest, ret_, addr, rest, nl, t, n, t, pro)
                if "M_struct_%08x" % addr in declared:   # declared in front already, for a call from this file
                    head = head[head.index("}; ") + 3:]
            else:
                # P<T> parameters of config/call_rawptr.txt as T* here too (plain functions), bound by reference
                # with config/call_rawref.txt, else copied
                rest, pro = [], ""
                for p in ps:
                    pt, pn = param_parts(p)
                    raw = raw_ptr(pt, addr) if (addr in member_set or addr in fn_set) else None
                    rest.append(("%s %s_r" % (raw, pn) if pn else raw) if raw else p)
                    if raw and pn and addr in raw_refs:
                        pro += " %s& %s = *(%s*)&%s_r;" % (pt, pn, pt, pn)
                    else:
                        pro += " %s %s((u32)%s_r);" % (pt, pn, pn) if raw and pn else ""
                ps = rest
            if conv == "THISCALL":
                pass
            elif addr in member_set:   # called as a member, `this` unused: the same code as its own convention's
                head = "struct M_%08x { %s f(%s); }; %s M_%08x::f(%s) %s{%s" % (
                    addr, ret_, ", ".join(ps), ret_, addr, ", ".join(ps), nl, pro)
                if "M_struct_%08x" % addr in declared:
                    head = head[head.index("}; ") + 3:]
            else:
                cc = "__cdecl" if conv == "CDECL" else "__stdcall"
                head = '%s%s %s M_%08x(%s) %s{%s' % ('' if addr in fn_set else 'extern "C" ', ret_, cc, addr, ", ".join(ps), nl, pro)
            heads.append((st, bo + 1, head))
            info[addr] = (name, conv, s[:st].count("\n") + 1, s[:be].count("\n") + 1)
            continue
        ret = re.sub(r"^inline\s+", "", ret)
        ps = [param_parts(p) for p in split_args(params)] if params.strip() and params.strip() != "void" else []
        names = ["a%d" % i for i in range(len(ps))]
        r = shim_type(ret)
        # explicit casts: an implicit conversion to P<T> stops C++ 5.0 from inlining
        cargs = ["(%s)%s" % (t, n) if shim_type(t) != t else n for (t, _), n in zip(ps, names)]
        call = "%s(%s)" % (name, ", ".join(cargs))
        body = ("%s; " % call) if ret == "void" else ("return (%s)%s; " % (r, call) if r != ret else "return %s; " % call)
        if conv == "THISCALL":
            first = ps[0][0]
            plist = ", ".join("%s %s" % (shim_type(t), n) for (t, _), n in zip(ps[1:], names[1:]))
            body = body.replace("%s(%s" % (name, cargs[0]), "%s((%s)(u32)this" % (name, first), 1)
            shims.append("struct M_%08x { %s f(%s); };\n%s M_%08x::f(%s) { %s}" % (addr, r, plist, r, addr, plist, body))
        else:
            cc = "__cdecl" if conv == "CDECL" else "__stdcall"
            plist = ", ".join("%s %s" % (shim_type(t), n) for (t, _), n in zip(ps, names))
            shims.append('extern "C" %s %s M_%08x(%s) { %s}' % (r, cc, addr, plist, body))
        info[addr] = (name, conv, s[:st].count("\n") + 1, s[:be].count("\n") + 1)
    for st, en, head in sorted(heads, reverse=True):
        s = s[:st] + head + s[en:]
    return use_this(s), shims, info


def use_this(s):
    """In a member's inline destructor the object is `this` itself, not a `self` local:
    each local takes a frame slot of the destructor it is inlined into (even when it lives in a
    register), which moves the slot that destructor's unwind funclet reads `this` from (`mov ecx,
    [ebp-n]`). The head's marker /*@this:T:name*/ makes every `name` up to the function's closing
    brace `((T)(u32)this)`."""
    for m in reversed(list(re.finditer(r"/\*@this:(.*?):(\w+)\*/", s))):
        end = skip_to_match(s, s.rindex("{", 0, m.start()))
        inner = re.sub(r"\b%s\b" % m.group(2), "((%s)(u32)this)" % m.group(1), s[m.end():end])
        s = s[:m.start()] + inner + s[end:]
    return s


# ---- COFF object files ----


def read_coff(path):
    d = open(path, "rb").read()
    mach, nsec, _, symptr, nsym = struct.unpack_from("<HHIII", d, 0)
    secs = []
    for i in range(nsec):
        name, vs, va, size, raw, relptr, _, nrel = struct.unpack_from("<8sIIIIIIH", d, 20 + 40 * i)
        relocs = [struct.unpack_from("<IIH", d, relptr + 10 * k) for k in range(nrel)]
        secs.append((name.rstrip(b"\0").decode(), d[raw:raw + size] if raw else b"", relocs))
    strtab = symptr + 18 * nsym
    syms, i = [], 0
    while i < nsym:
        raw = d[symptr + 18 * i:symptr + 18 * i + 18]
        if raw[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", raw, 4)[0]
            name = d[strtab + off:d.index(b"\0", strtab + off)].decode()
        else:
            name = raw[:8].rstrip(b"\0").decode()
        val, secno, typ, cls, naux = struct.unpack_from("<IhHBB", raw, 8)
        syms.append((name, val, secno, typ, cls))
        syms.extend([None] * naux)
        i += 1 + naux
    return secs, syms


def obj_functions(path):
    """address -> (bytes, [(offset, kind, symbol name)]) for every M_<addr> symbol."""
    secs, syms = read_coff(path)
    out = {}
    starts = {}
    for s in syms:
        if s and s[2] > 0 and s[3] & 0x20:  # function symbols
            starts.setdefault(s[2], []).append(s[1])
    for s in syms:
        if not s or s[2] <= 0:
            continue
        fa = function_address(s[0])
        if fa is None or not s[3] & 0x20 or s[0].startswith(("??_G", "??_E")):  # not the deleting destructors
            continue
        name, data, relocs = secs[s[2] - 1]
        later = [v for v in starts[s[2]] if v > s[1]]
        end = min(later) if later else len(data)
        rel = []
        for off, si, typ in relocs:
            if s[1] <= off < end:
                rel.append((off - s[1], typ, syms[si][0], syms[si][2] == s[2],
                            struct.pack("<I", (struct.unpack_from("<I", data, off)[0] + (syms[si][1] - s[1] if syms[si][2] == s[2] else 0)) & 0xFFFFFFFF)))
        out[fa] = (data[s[1]:end], rel)
    return out


def obj_eh(path):
    """address -> (function section offset, [(section, base) ...]) for every M_<addr> function
    with exception sections: the code section and the .text$x (unwind funclets, handler stub) and
    .xdata$x (FuncInfo, unwind and try maps) sections associated with it."""
    d = open(path, "rb").read()
    _, nsec, _, symptr, nsym = struct.unpack_from("<HHIII", d, 0)
    secs, syms = read_coff(path)
    assoc = {}
    i = 0
    while i < nsym:
        raw = d[symptr + 18 * i:symptr + 18 * i + 18]
        val, sec, typ, cls, naux = struct.unpack_from("<IhHBB", raw, 8)
        if cls == 3 and naux and val == 0 and sec > 0:
            aux = d[symptr + 18 * (i + 1):symptr + 18 * (i + 2)]
            number, sel = struct.unpack_from("<HB", aux, 12)
            if sel == 5 and secs[sec - 1][0] in (".text$x", ".xdata$x"):
                assoc.setdefault(number, []).append(sec)
        i += 1 + naux
    out = {}
    for s in syms:
        if not s or s[2] <= 0 or not s[3] & 0x20 or s[0].startswith(("??_G", "??_E")):
            continue
        fa = function_address(s[0])
        if fa is not None and s[2] in assoc:
            out[fa] = (s[2], s[1], assoc[s[2]], secs, syms)
    return out


def compare_eh(addr, sec, off, ehs, secs, syms):
    """The function's exception sections against the original's: each is placed where the
    original's code (the pushed handler) and tables point, then compared byte for byte but for
    the relocated fields; a funclet's call or jump by address must go where the original's does.
    Returns a note, or None when they are the same."""
    start = {sec: addr - off}
    todo, done = [sec], set()
    while todo:
        cs = todo.pop(0)
        done.add(cs)
        name, data, relocs = secs[cs - 1]
        for roff, si, typ in relocs:
            tn, tv, tsec, ttyp, tcls = syms[si]
            if tsec not in ehs:
                continue
            try:
                ov = struct.unpack("<I", orig_bytes(start[cs] + roff, 4))[0]
            except ValueError:  # code far from the original's places the section outside the file
                return "EH: %s placed at %08x, outside the file (the code that points to it differs)" % (name, start[cs])
            add = struct.unpack_from("<I", data, roff)[0]
            if typ == 0x06:
                x = (ov - add) & 0xFFFFFFFF
            elif typ == 0x14:
                x = (start[cs] + roff + 4 + ov - add) & 0xFFFFFFFF
            else:
                return "EH: relocation type %d" % typ
            want = (x - tv) & 0xFFFFFFFF
            if start.setdefault(tsec, want) != want:
                return "EH sections not where the original's are (%s)" % secs[tsec - 1][0]
            if tsec not in done and tsec not in todo:
                todo.append(tsec)
    diffs = []
    for t in sorted(ehs):
        name, data, relocs = secs[t - 1]
        if t not in start:
            diffs.append("%s not used by the code" % name)
            continue
        try:
            orig = bytearray(orig_bytes(start[t], len(data)))
        except ValueError:
            diffs.append("%s at %08x outside the file" % (name, start[t]))
            continue
        mine = bytearray(data)
        for roff, si, typ in relocs:
            tn = syms[si][0]
            # a funclet's jump to a destructor known by its address: a member's or base's
            # (C_<dtor>_d, C_<dtor>_b), a LocalObject's (L_<ctor>_<dtor>_), the runtime's
            m = re.match(r"\?\?1C_([0-9a-f]{8})_[bd]@@|\?\?1L_[0-9a-f]{8}_([0-9a-f]{8})_", tn)
            want = int(m.group(1) or m.group(2), 16) if m else RUNTIME.get(tn)
            if typ == 0x14 and want is not None and syms[si][2] not in ehs:
                ov = struct.unpack_from("<I", orig, roff)[0]
                got = (start[t] + roff + 4 + ov) & 0xFFFFFFFF
                if got != want:
                    diffs.append("%s +%x goes to %08x, original %08x" % (name, roff, want, got))
            orig[roff:roff + 4] = mine[roff:roff + 4] = b"\0\0\0\0"
        if orig != mine:
            k = next(i for i in range(len(mine)) if orig[i] != mine[i])
            diffs.append("%s at %08x differs from +%x (ours %s, original %s)" % (
                name, start[t], k, bytes(mine[k:k + 6]).hex(), bytes(orig[k:k + 6]).hex()))
    return "EH: " + "; ".join(diffs) if diffs else None


# ---- disassembly (llvm-objdump on a one-section COFF wrapper) ----


_objdump = []


def objdump():
    """llvm-objdump (Xcode's on a Mac, or one on PATH), or None: then a differing function is compared byte by byte"""
    if not _objdump:
        import shutil
        try:
            found = subprocess.run(["xcrun", "-f", "llvm-objdump"], capture_output=True, text=True).stdout.strip()
        except OSError:
            found = ""
        _objdump.append(found or shutil.which("llvm-objdump"))
    return _objdump[0]


def disasm(code):
    """(offset, bytes, text) per instruction; one line per byte without llvm-objdump. Used only for a function that differs."""
    if not objdump():
        return [(k, code[k:k + 1], "%02x" % code[k]) for k in range(len(code))]
    p = os.path.join(OUT, "dis%d.obj" % os.getpid())
    hdr = struct.pack("<HHIIIHH", 0x14C, 1, 0, 0, 0, 0, 0)
    sec = struct.pack("<8sIIIIIIHHI", b".text", 0, 0, len(code), 60, 0, 0, 0, 0, 0x60000020)
    open(p, "wb").write(hdr + sec + code)
    r = subprocess.run([objdump(), "-d", "--x86-asm-syntax=intel", p], capture_output=True, text=True).stdout
    os.remove(p)
    lines = []
    for line in r.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} )+)\s*(.*)", line)
        if m:
            lines.append((int(m.group(1), 16), bytes.fromhex(m.group(2).replace(" ", "")), m.group(3)))
    return lines


# The C runtime's C functions (C linkage; the C++ ones, operator new and delete, come before)
CRT_C = (0x00466050, 0x00474c60)
# The C runtime's helpers the compiler calls by its own names: where the original's are
RUNTIME = {
    "??2@YAPAXI@Z": 0x00465ce0,  # operator new
    "??3@YAXPAX@Z": 0x00465cd0,  # operator delete
    "??_L@YGXPAXIHP6EX0@Z1@Z": 0x004671e0,  # eh vector constructor iterator
    "??_M@YGXPAXIHP6EX0@Z@Z": 0x00467280,  # eh vector destructor iterator
    "__CxxThrowException@8": 0x00466ce0,  # throw
    "__ftol": 0x00466d30,  # x87 value to integer, for a (s32)/(u32) cast of a double
}
# ... and the data it refers to by its own names: the throw information of `throw 1`
# and `throw (char*)...`
RUNTIME_DATA = {
    "__TI1H": 0x0047a950,
    "__TI2PAD": 0x0047a5e8,
}


def compare(addr, code, rels):
    """Returns (matched, percent of identical instructions, notes)."""
    st, en = extent[addr]
    orig = orig_bytes(st, en - st)
    # trailing padding after the last instruction isn't part of the function
    body = code
    while len(body) > len(orig) and body[-1] in (0x90, 0xCC):
        body = body[:-1]
    # a jump table after the code: the original's extent (instructions only)
    # leaves it out, so compare it with the bytes that follow
    code_len = len(orig)  # for the percentage: instructions only
    if len(body) > len(orig) and any(o >= len(orig) and t == 0x06 and ss for o, t, sym, ss, fl in rels):
        orig = orig_bytes(st, len(body))
    notes = []
    masked = {i for off, typ, sym, ss, fl in rels for i in range(off, off + 4)}
    same_len = len(body) == len(orig)
    diff_bytes = [i for i in range(min(len(body), len(orig))) if i not in masked and body[i] != orig[i]]
    if same_len and not diff_bytes:
        # everything else lines up: check where the relocated fields point
        for off, typ, sym, same_sec, field in rels:
            ov = struct.unpack_from("<I", orig, off)[0]
            m = re.search(r"[FCMN]_([0-9a-f]{8})", sym)
            if "=" + sym in compiler_made():   # a class template instance's member (its name may hold an M_<addr>)
                m = re.match(r"(.*)", "%08x" % compiler_made()["=" + sym])
            elif folded_member_address(sym) is not None:   # another instance's copy of a member LINK folds
                m = re.match(r"(.*)", "%08x" % folded_member_address(sym))
            elif re.match(r"\?\w+@\?\$", sym):
                m = None   # a member of a class template instance without a marker: no address known
            if re.match(r"\?\?1(\w+?)@@", sym) and function_address(sym) is not None:
                m = re.match(r"(.*)", "%08x" % function_address(sym))
            if re.match(r"\?\?0M_[0-9a-f]{8}@@QAE@", sym) and function_address(sym) is not None:
                m = re.match(r"(.*)", "%08x" % function_address(sym))   # a constructor of a class with several
            lm = re.match(r"\?\?([01])(?:L_([0-9a-f]{8})_([0-9a-f]{8}_)?|B_([0-9a-f]{8})_)", sym)
            if typ == 0x14 and lm and (lm.group(1) == "0" or lm.group(3) or lm.group(4)):
                # a LocalObject's constructor or destructor by address, its virtual base's
                # destructor
                want = int(lm.group(4) or (lm.group(2) if lm.group(1) == "0" else lm.group(3)[:8]), 16)
                got = (st + off + 4 + ov) & 0xFFFFFFFF
                if got != want:
                    notes.append("call at +%x goes to %08x, original %08x" % (off, want, got))
                    masked -= set(range(off, off + 4))
            elif typ == 0x14 and (m or sym in RUNTIME):  # REL32 call to a known address
                want = RUNTIME[sym] if sym in RUNTIME else int(m.group(1), 16)
                got = (st + off + 4 + ov) & 0xFFFFFFFF
                if got != want:
                    notes.append("call at +%x goes to %08x, original %08x" % (off, want, got))
                    masked -= set(range(off, off + 4))
            elif typ == 0x06 and import_slot(sym) is not None:  # an import slot
                want = import_slot(sym)
                if ov != want:
                    notes.append("import at +%x is %08x, original %08x" % (off, want, ov))
                    masked -= set(range(off, off + 4))
            elif typ == 0x06 and re.match(r"[_?]?g_[0-9a-f]{8}_", sym):  # a global by address (C++ name ?g_)
                want = (int(re.match(r"[_?]?g_([0-9a-f]{8})", sym).group(1), 16) + struct.unpack("<I", field)[0]) & 0xFFFFFFFF
                if ov != want:
                    notes.append("global at +%x is %08x, original %08x" % (off, want, ov))
                    masked -= set(range(off, off + 4))
            elif typ in (0x06, 0x14) and re.match(r"_a_[0-9a-f]{8}$", sym):  # an address the source names (a_<addr>)
                want = (int(sym[3:], 16) + struct.unpack("<I", field)[0]) & 0xFFFFFFFF
                got = ov if typ == 0x06 else (st + off + 4 + ov) & 0xFFFFFFFF
                if got != want:
                    notes.append("address at +%x is %08x, original %08x" % (off, want, got))
                    masked -= set(range(off, off + 4))
            elif typ == 0x06 and re.match(r"\?\?_7(\w+)@@6B@$", sym) and re.match(r"\?\?_7(\w+)@@6B@$", sym).group(1) in vtables:
                want = vtables[re.match(r"\?\?_7(\w+)@@6B@$", sym).group(1)]  # the inline class's vtable
                if ov != want:
                    notes.append("vtable at +%x is %08x, original %08x" % (off, want, ov))
                    masked -= set(range(off, off + 4))
            elif typ == 0x06 and sym in RUNTIME_DATA:
                if ov != RUNTIME_DATA[sym]:
                    notes.append("%s at +%x is %08x, original %08x" % (sym, off, RUNTIME_DATA[sym], ov))
                    masked -= set(range(off, off + 4))
            elif typ == 0x06 and re.match(r"\?\?[01]E_[0-9a-f]{8}_[0-9a-f]{8}_", sym):
                # an array element's constructor (??0) or destructor (??1), pushed for the
                # vector iterator
                mm = re.match(r"\?\?([01])E_([0-9a-f]{8})_([0-9a-f]{8})_", sym)
                want = int(mm.group(2) if mm.group(1) == "0" else mm.group(3), 16)
                if ov != want:
                    notes.append("element %s at +%x is %08x, original %08x" % (
                        "constructor" if mm.group(1) == "0" else "destructor", off, want, ov))
                    masked -= set(range(off, off + 4))
            elif typ == 0x06 and same_sec:  # jump table entry inside the function
                if ov != st + struct.unpack("<I", field)[0]:
                    notes.append("jump table at +%x differs" % off)
                    masked -= set(range(off, off + 4))
    matched = same_len and not diff_bytes and not notes
    if matched:
        return True, 100.0, notes
    a = disasm(body)
    b = disasm(orig[:code_len])

    def norm(lines):
        out = []
        for off, bs, text in lines:
            out.append(bytes(0 if off + k in masked else x for k, x in enumerate(bs)))
        return out

    na, nb = norm(a), norm(b)
    sm = difflib.SequenceMatcher(None, na, nb, autojunk=False)
    same = sum(bl.size for bl in sm.get_matching_blocks())
    pct = 100.0 * same / max(len(na), len(nb))
    if not same_len:
        notes.append("%d bytes, original %d" % (len(body), code_len))
    if verbose and addr in only:
        print("---- %08x compiled | original" % addr)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            for k in range(max(i2 - i1, j2 - j1)):
                l = a[i1 + k][2] if i1 + k < i2 else ""
                r = b[j1 + k][2] if j1 + k < j2 else ""
                print("%s %-48s | %s" % (" " if tag == "equal" else "*", l[:48], r))
    return False, pct, notes


# ---- driver ----


# The compiler: Visual C++ 5.0, through CrossOver on macOS (tools/vc5.sh), directly on Windows (tools/vc.py).
import procguard, vc


def vc5(cwd, *cmd):
    r = procguard.run(vc.command(*cmd), 300, cwd=cwd, env=vc.env(), text=True, cpu=300, file_mb=256)
    return r.stdout + r.stderr


def watch_parent():
    """In each worker: exit as soon as the main process is gone, so a stopped run leaves no workers"""
    import threading, time
    parent = os.getppid()
    def loop():
        while os.getppid() == parent:
            time.sleep(0.5)
        os._exit(1)
    threading.Thread(target=loop, daemon=True).start()


def compile_flags(inc):
    """the compiler flags of every compile"""
    return flags.split() + ["/GX", "/Gy", "/I" + vc.winpath(inc)]


def read_head_symbols():
    """config/head_symbols.tsv: per src file, n unused names at the very top (right after decomp.h, before every
    declaration this tool writes): the names the original's headers declared before the file's own code (the name count sets register choices:
    one offset per object file; it moves every declaration's number, the functions' own declarations included,
    which a DECOMP_SYMBOLS line before the function can't). Lines `file<TAB>n<TAB>why`; made by
    a search for the source files. DECOMP_HEAD_SYMBOLS=n overrides it for every file."""
    out = {}
    p = os.environ.get("DECOMP_HEAD_TABLE") or os.path.join(ROOT, "config/head_symbols.tsv")
    if os.path.exists(p):
        for l in table(p):
            f = l.rstrip("\n").split("\t")
            if l.startswith("#") or len(f) < 2:
                continue
            out[f[0]] = int(f[1])
    return out


head_symbols = read_head_symbols()


def decl_names(d):
    """the names a declaration of `decls` defines (empty: it stays in front of the file)"""
    if "\n" in d or "#" in d or "//" in d:
        return set()
    if "{" in d:
        return set(re.findall(r"\b(?:struct|class|union)\s+(\w+)\s*[:{]", d))
    m = re.search(r"(\w+)\s*[(\[]", re.sub(r"__declspec\s*\(\w*\)", "", d))
    if m:
        return {m.group(1)}
    m = re.search(r"(\w+)\s*;\s*$", d)
    return {m.group(1)} if m else set()


def late_decls(body, decl_list, ends):
    """`// DECOMP_LATE_DECLS`: a declaration the tool writes for a name that only a later function
    of the file uses goes in front of that function's own declarations (on the first top-level line after the end
    of the function before it; same line, so line numbers stay), not in front of the file. Those of the file's first
    function, and any it can't place, stay in front. `ends`: the line index after each function's last line.
    Returns (the declarations kept in front, the new body)."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    from srcitems import code_only
    code = code_only(body)
    lines = code.split("\n")
    # top-level points: brace depth 0, #if depth 0, the code before ended a statement or a block, no # line
    ok, depth, ifd, last = [], 0, 0, ";"
    for ln in lines:
        st = ln.strip()
        ok.append(depth == 0 and ifd == 0 and last in ";}" and not st.startswith("#"))
        if st.startswith("#"):
            ifd += 1 if re.match(r"#\s*if", st) else -1 if re.match(r"#\s*endif", st) else 0
            continue
        depth += ln.count("{") - ln.count("}")
        if st:
            last = st[-1]
    starts, p = [], 0
    for ln in lines:
        starts.append(p)
        p += len(ln) + 1
    pos = {}   # name -> its first use in the body
    for m in re.finditer(r"\b\w+\b", code):
        pos.setdefault(m.group(0), m.start())
    first = []
    for d in decl_list:
        ns = decl_names(d)
        found = [pos[n] for n in ns if n in pos]
        first.append(min(found) if ns and len(found) == len(ns) else None)
    # a declaration named by a later one goes no later than that one
    for i, d in enumerate(decl_list):
        for n in decl_names(d):
            for j in range(i + 1, len(decl_list)):
                if first[i] is not None and re.search(r"\b%s\b" % re.escape(n), decl_list[j]) and \
                        (first[j] is None or first[j] < first[i]):
                    first[i] = first[j]
    front, at = [], {}
    for i, d in enumerate(decl_list):
        li = None
        if first[i] is not None:
            prev = [e for e in ends if e <= bisect.bisect_right(starts, first[i]) - 1]
            li = max(prev) if prev else None
            while li is not None and li < len(ok) and not ok[li]:
                li += 1
        if li is None or li >= len(ok):
            front.append(d)
        else:
            at.setdefault(li, []).append(d)
    out = body.split("\n")
    for li, ds in at.items():
        out[li] = " ".join(ds) + " " + out[li]
    return front, "\n".join(out)


late_here = [False]   # the file being prepared has a `// DECOMP_LATE_DECLS` line


def symbols_text(at, n):
    """`// DECOMP_SYMBOLS n` as n unused typedefs on one line (names DecompSym<at>_<i>). From 4096 on, the typedefs come
    from nested macros (SYMBOLS_MACROS, put in front of the file by assemble): one call per hex digit unit, so a count
    that wraps the 16-bit names' counter (65536) costs a short line (004396c0)."""
    if n < 4096:
        return "".join("typedef int DecompSym%d_%d;" % (at, i) for i in range(n))
    out, k = [], 0
    while n:
        n, d = divmod(n, 16)
        out += ["DecompSymW%d(DecompSymX%d_%d_%d_)" % (16 ** k, at, k, j) for j in range(d)]
        k += 1
    return " ".join(out)


# DecompSymW<16^k>(p): 16^k unused typedefs named p followed by k hex digits (symbols_text)
SYMBOLS_MACROS = "#define DecompSymW1(p) typedef int p;\n" + "".join(
    "#define DecompSymW%d(p) %s\n" % (16 ** k, " ".join("DecompSymW%d(p##%x)" % (16 ** (k - 1), d) for d in range(16)))
    for k in range(1, 5))


def assemble(base, src, shims, info, failed):
    """The text the compiler gets for one src file: the rewritten source with the declarations it needs in front
    and the exported versions after it. Functions in `failed` are blanked (their lines kept). Returns (text, body)."""
    lines = src.split("\n")
    for addr, (name, conv, l0, l1) in info.items():
        if addr in failed:
            for k in range(l0 - 1, l1):
                lines[k] = ""
    text = "\n".join(lines)
    # the a_<addr> address names are new names in front of every function (a function's code can
    # depend on how many there are): config/address_names.tsv gives the unused names that keep the file's matches
    n_addr = sum(1 for d in decls if d.startswith('extern "C" char a_'))
    npad = int(os.environ["DECOMP_ADDR_PAD"]) if "DECOMP_ADDR_PAD" in os.environ else (address_pads.get(as_file or base + ".cpp") or 0)
    pad = "".join("typedef int DecompAddrPad%d;" % i for i in range(npad if n_addr else 0))
    body = drop_include(text)
    # a struct of the file named in a declaration in front (a callee's export with the
    # file's own type) is declared there first; a file where this happens didn't compile before
    # the a_ names in address order, in the slots their first uses gave them (INFERRED: the original's headers
    # declared these items in address order; 00407d20 in its file; DECOMP_ADDR_SORT=0 turns it off)
    if os.environ.get("DECOMP_ADDR_SORT") != "0":
        slots = [i for i, d in enumerate(decls) if d.startswith('extern "C" char a_')]
        for i, d in zip(slots, sorted(decls[i] for i in slots)):
            decls[i] = d
    dtext = "\n".join(decls)
    body_structs = set(re.findall(r"^(?:struct|class|union)\s+(\w+)\s*[:{]", body, re.M))
    fwd = sorted(n for n in body_structs & set(re.findall(r"\w+", dtext))
                 if not re.search(r"\b(?:struct|class|union)\s+%s\b" % n, dtext))
    nhead = int(os.environ["DECOMP_HEAD_SYMBOLS"]) if "DECOMP_HEAD_SYMBOLS" in os.environ else head_symbols.get(as_file or base + ".cpp", 0)
    front, body2 = decls, body
    if late_here[0] or os.environ.get("DECOMP_LATE_DECLS") == "1":
        # info's line ranges are 1-based: the line after a function's last line is index l1
        front, body2 = late_decls(body, decls, sorted(v[3] for v in info.values()))
    pre = '#include "decomp/decomp.h"\n' + (SYMBOLS_MACROS if "DecompSymW" in body2 else "") + \
        "".join("typedef int DecompHead%d;" % i for i in range(nhead)) + \
        "".join("struct %s;" % n for n in fwd) + "\n".join(front) + "\n" + pad + "\n"
    kept = [sh for sh, a in zip(shims, info) if a not in failed]
    return pre + "#line 1\n" + body2 + "\n" + "\n".join(kept) + "\n", body


def build_source(path):
    """the compile input for one src file: the same text do_file compiles, with nothing dropped.
    Returns (text, {addr: (name, conv, line range)})."""
    decls.clear()
    declared.clear()
    f_params.clear()
    varargs_slots.clear()
    block_externs.clear()
    src, shims, info = prepare(path)
    return assemble(os.path.basename(path)[:-4], src, shims, info, {})[0], info


def do_file(path):
    """Compiles one funcs_*.cpp and compares its functions; returns report rows."""
    rows = []
    inc = os.path.join(ROOT, "include/vc5")
    base = os.path.basename(path)[:-4]
    decls.clear()
    declared.clear()
    f_params.clear()
    varargs_slots.clear()
    block_externs.clear()
    src, shims, info = prepare(path)
    if only and not (only & set(info)):
        return rows
    failed = {}  # addr -> first compiler error
    for attempt in range(40):
        full, body = assemble(base, src, shims, info, failed)
        open(os.path.join(OUT, base + ".cpp"), "w").write(full)
        obj = os.path.join(OUT, base + ".obj")
        if os.path.exists(obj):
            os.remove(obj)  # never compare a stale object from an earlier run
        log = vc5(OUT, "CL.EXE", "/nologo", "/c", *compile_flags(inc), base + ".cpp")
        errs = re.findall(r"%s\.cpp\((\d+)\) : (?:fatal )?error (C\d+: .*)" % base, log)
        if not errs and not (os.path.exists(obj) and os.path.getsize(obj) > 0):
            # the compiler stopped without a whole object or a message it names a line for (a crash)
            last = [l for l in log.strip().split("\n") if l.strip()][-1:] or ["no output"]
            why = "the compiler made no object: " + last[0].strip()[:200]
            for a in info:
                if a not in failed:
                    failed[a] = why
            break
        if not errs:
            break
        new = False
        for ln, msg in errs:
            ln = int(ln)
            hit = [a for a, (n, c, l0, l1) in info.items() if l0 <= ln <= l1 and a not in failed]
            for a in hit:
                failed[a] = msg.strip()
                new = True
        nbody = body.count("\n") + 1
        ln_shim, k = {}, nbody + 1
        for sh, a in zip(shims, info):
            if a in failed:
                continue
            for _ in range(sh.count("\n") + 1):
                k += 1
                ln_shim[k] = a
        for ln, msg in errs:
            a = ln_shim.get(int(ln))
            if a is not None and a not in failed:
                failed[a] = "in its exported version: " + msg.strip()
                new = True
        if not new:
            # an error outside any registered function (a helper or a shim)
            for a in info:
                if a not in failed:
                    failed[a] = "file does not compile: %s (line %s)" % (errs[0][1].strip(), errs[0][0])
            break
    objs = obj_functions(os.path.join(OUT, base + ".obj")) if len(failed) < len(info) else {}
    ehs = obj_eh(os.path.join(OUT, base + ".obj")) if objs else {}
    for addr, (name, conv, l0, l1) in sorted(info.items()):
        if only and addr not in only:
            continue
        size = extent[addr][1] - extent[addr][0]
        if addr in failed:
            rows.append((addr, name, size, False, 0.0, "doesn't compile: " + failed[addr]))
        elif addr not in objs:
            rows.append((addr, name, size, False, 0.0, "not found in the object file"))
        else:
            ok, pct, notes = compare(addr, *objs[addr])
            if addr in ehs:
                # the exception sections too; a function whose code matches but whose
                # funclets or tables don't is not a MATCH (the exe would differ there)
                eh = compare_eh(addr, *ehs[addr])
                if eh:
                    notes = notes + [eh]
                    ok = False
            rows.append((addr, name, size, ok, pct, "; ".join(notes)))
    for addr, (cls, name) in sorted(made_here.items()):
        if not only or addr in only:
            # compared in main(): the compiler emits it with the class's vtable, maybe in another file's object
            rows.append((addr, name, extent[addr][1] - extent[addr][0], None, 0.0, cls))
    return rows


def compiler_made_rows(rows, bases):
    """the DECOMP_COMPILER_MADE rows: each compared with its class's ??_G (else ??_E) in the first object of
    this run (file order) that has it"""
    want = {c: r for r in rows if r[3] is None for c in made_keys(r[5])}
    found = {}
    for b in bases:
        p = os.path.join(OUT, b + ".obj")
        if not want or not os.path.exists(p):
            continue
        secs, syms = read_coff(p)
        starts = {}
        for s_ in syms:
            if s_ and s_[2] > 0 and s_[3] & 0x20:
                starts.setdefault(s_[2], []).append(s_[1])
        for s_ in syms:   # class template instances' members (DECOMP_TEMPLATE_MEMBER): by exact symbol
            if s_ and s_[2] > 0 and s_[3] & 0x20 and "=" + s_[0] in want and "=" + s_[0] not in found:
                name, data, relocs = secs[s_[2] - 1]
                later = [v for v in starts[s_[2]] if v > s_[1]]
                end = min(later) if later else len(data)
                rel = []
                for off, si, typ in relocs:
                    if s_[1] <= off < end:
                        rel.append((off - s_[1], typ, syms[si][0], syms[si][2] == s_[2],
                                    struct.pack("<I", (struct.unpack_from("<I", data, off)[0] + (syms[si][1] - s_[1] if syms[si][2] == s_[2] else 0)) & 0xFFFFFFFF)))
                found["=" + s_[0]] = (b, s_[0], data[s_[1]:end], rel)
        for kind in ("??_G", "??_E", "??_D", "??_F", "??1"):
            for s_ in syms:
                if not s_ or s_[2] <= 0 or not s_[3] & 0x20 or not s_[0].startswith(kind):
                    continue
                tm = re.match(r"\?\?(?:_[GEDF]|1)(\w+?)@@", s_[0])
                if not tm:
                    continue
                cls = tm.group(1)
                cls = kind + cls if kind in ("??_F", "??1") else cls
                if cls not in want or cls in found:
                    continue
                name, data, relocs = secs[s_[2] - 1]
                later = [v for v in starts[s_[2]] if v > s_[1]]
                end = min(later) if later else len(data)
                rel = []
                for off, si, typ in relocs:
                    if s_[1] <= off < end:
                        rel.append((off - s_[1], typ, syms[si][0], syms[si][2] == s_[2],
                                    struct.pack("<I", (struct.unpack_from("<I", data, off)[0] + (syms[si][1] - s_[1] if syms[si][2] == s_[2] else 0)) & 0xFFFFFFFF)))
                found[cls] = (b, s_[0], data[s_[1]:end], rel)
    out = []
    for r in rows:
        if r[3] is not None:
            out.append(r)
            continue
        addr, name, size, _, _, cls = r
        cls = next((c for c in made_keys(cls) if c in found), cls)
        if cls not in found:
            out.append((addr, name, size, False, 0.0, "compiler-made: no ??_G/??_E/??_D of %s in the objects" % cls))
            continue
        b, sym, code, rel = found[cls]
        ok, pct, notes = compare(addr, code, rel)
        out.append((addr, name, size, ok, pct, "; ".join(["compiler-made %s (%s)" % (sym.split("@@")[0], b)] + notes)))
    return out


def main():
    os.makedirs(OUT, exist_ok=True)
    paths = sorted(glob.glob(os.path.join(ROOT, "LOCO/funcs_*.cpp")))
    if only:  # compile only the files that register a listed function
        reg = re.compile(r"DECOMP_\w+\(\s*0x([0-9a-fA-F]+)")
        paths = [p for p in paths if only & {int(a, 16) for a in reg.findall(open(p).read())}]
    # one compiler run per file; the files compile in parallel
    if verbose or os.name == "nt":  # one process: the side-by-side listings reach the terminal (Windows: no fork)
        rows = [r for part in map(do_file, paths) for r in part]
    else:
        with multiprocessing.get_context("fork").Pool(max(1, min(len(paths), int(os.environ.get("DECOMP_JOBS", 0)) or os.cpu_count() or 1)), initializer=watch_parent) as pool:
            rows = [r for part in pool.map(do_file, paths) for r in part]
    rows = compiler_made_rows(rows, [os.path.basename(p)[:-4] for p in paths])
    rows.sort()
    rep = []
    tot = sum(r[2] for r in rows)
    mb = sum(r[2] for r in rows if r[3])
    wb = sum(r[2] * r[4] / 100 for r in rows)
    rep.append("Byte comparison with Visual C++ 5.0 (%s, %s), %d functions, %d bytes" % (flags, "Windows" if os.name == "nt" else "CrossOver", len(rows), tot))
    rep.append("  matching: %d functions, %d bytes (%.1f%%)" % (sum(r[3] for r in rows), mb, 100.0 * mb / tot if tot else 0))
    rep.append("  identical instructions, weighted by size: %.1f%%" % (100.0 * wb / tot if tot else 0))
    rep.append("  don't compile yet: %d" % sum(1 for r in rows if r[5].startswith("doesn't compile")))
    rep.append("")
    for addr, name, size, ok, pct, note in rows:
        rep.append("%08x %-32s %5d B  %s %5.1f%%  %s" % (addr, name, size, "MATCH" if ok else "     ", pct, note))
    report = "\n".join(rep) + "\n"
    if not only:
        open(os.path.join(OUT, "report.txt"), "w").write(report)
        with open(os.path.join(ROOT, "build/match_results.tsv"), "w") as f:
            for addr, name, size, ok, pct, note in rows:
                f.write("%08x\t%d\t%.1f\t%s\n" % (addr, ok, pct, name))
    print(report, end="")


if __name__ == "__main__":
    main()
