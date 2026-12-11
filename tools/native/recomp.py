#!/usr/bin/env python3
"""Static recompiler: Ghidra raw P-code -> C++ (see src/recomp/cpu.h).

Every x86 instruction is translated mechanically from the P-code Ghidra uses to
describe it, so behavior follows the original machine code. One C++ function
per Ghidra function; registers live in CPU::r, memory is the program's arena.

Usage: recomp.py <pcode dir> <exe> <out dir>
"""
import os
import re
import struct
import sys
from collections import defaultdict

PCODE_DIR, EXE, OUT = sys.argv[1], sys.argv[2], sys.argv[3]
# RECOMP_MODULE=<name>: one of several translated files (the game, its DLLs); names its tables
MOD = os.environ.get("RECOMP_MODULE", "")
SUF = "_" + MOD if MOD else ""
HDR = "recomp/gen%s/rec.h" % SUF
FUNCS_PER_FILE = 60

# Registers whose writes don't affect behavior (x87 last-instruction pointers).
SKIP_REGS = {0x10a8, 0x10ac}
# Status flags kept in local variables inside a function (CF PF AF ZF SF OF): nearly every instruction
# writes them and the next overwrites them, and as locals the C++ compiler drops the writes no one reads.
# They are loaded on entry and saved before every call, jump out and return (and reloaded after a call), so
# the CPU state in memory is exact wherever another function could look at it.
LOCAL_FLAGS = (0x200, 0x202, 0x204, 0x206, 0x207, 0x20b)
FLAGS_LOAD = " ".join("fl%x = R1(0x%x);" % (f, f) for f in LOCAL_FLAGS)
FLAGS_SAVE = " ".join("R1(0x%x) = fl%x;" % (f, f) for f in LOCAL_FLAGS)


class Op:
    __slots__ = ("code", "out", "ins")

    def __init__(self, code, out, ins):
        self.code, self.out, self.ins = code, out, ins


class Ins:
    __slots__ = ("addr", "length", "text", "ops", "jumps")

    def __init__(self, addr, length, text):
        self.addr, self.length, self.text, self.ops, self.jumps = addr, length, text, [], []


def parse_vn(s):
    if s == "-":
        return None
    sp, off, sz = s.split(":")
    return (sp, int(off, 16), int(sz))


def load():
    funcs = []  # (entry, name, [Ins])
    userops = {}
    cur = None
    ins = None
    with open(os.path.join(PCODE_DIR, "pcode.txt")) as f:
        for line in f:
            t = line[0]
            if t == "P":
                parts = line.split()
                ins.ops.append(Op(parts[1], parse_vn(parts[2]), [parse_vn(p) for p in parts[3:]]))
            elif t == "I":
                parts = line.rstrip("\n").split(" ", 3)
                ins = Ins(int(parts[1], 16), int(parts[2]), parts[3] if len(parts) > 3 else "")
                cur[2].append(ins)
            elif t == "J":
                tgt = line.split()[1]
                if ":" not in tgt:  # skip jumps to external (import) locations
                    ins.jumps.append(int(tgt, 16))
            elif t == "F":
                parts = line.split()
                cur = (int(parts[1], 16), parts[2], [])
                funcs.append(cur)
            elif t == "U":
                parts = line.split()
                userops[int(parts[1])] = parts[2]
    return funcs, userops


def mask(sz):
    return (1 << (8 * sz)) - 1


def hx(v):
    return "0x%xull" % v


class FuncGen:
    def __init__(self, entry, name, insns, ctx):
        self.entry, self.name, self.insns, self.ctx = entry, name, insns, ctx
        self.addrs = {i.addr for i in insns}
        self.uniques = {}
        self.lines = []
        self.uses_float = False

    # ---- varnode access ----
    def rd(self, vn):
        sp, off, sz = vn
        if sp == "const":
            return hx(off & mask(min(sz, 8)))
        if sz > 8 and sz != 10:
            raise ValueError("varnode size %d" % sz)
        s = 8 if sz == 10 else sz
        if sp == "register":
            if sz == 1 and off in LOCAL_FLAGS:
                return "(u64)fl%x" % off
            return "(u64)R%d(0x%x)" % (s, off)
        if sp == "unique":
            self.uniques[off] = True
            return "u%x" % off
        if sp == "ram":
            if sz == 10:
                return "LD80(0x%x)" % off
            return "(u64)M%d(0x%x)" % (s, off)
        raise ValueError("space " + sp)

    def wr(self, vn, expr):
        sp, off, sz = vn
        if sz > 8 and sz != 10:
            raise ValueError("write size %d" % sz)
        s = 8 if sz == 10 else sz
        if sp == "register":
            if off in SKIP_REGS:
                return None
            if sz == 1 and off in LOCAL_FLAGS:
                return "fl%x = (u8)(%s);" % (off, expr)
            if sz == 10:
                return "R8(0x%x) = (u64)(%s); R2(0x%x) = 0;" % (off, expr, off + 8)
            return "R%d(0x%x) = (u%d)(%s);" % (s, off, s * 8, expr)
        if sp == "unique":
            self.uniques[off] = True
            if s == 8:
                return "u%x = (u64)(%s);" % (off, expr)
            return "u%x = (u64)(%s) & %s;" % (off, expr, hx(mask(s)))
        if sp == "ram":
            if sz == 10:
                return "ST80(0x%x, %s);" % (off, expr)
            return "M%d(0x%x) = (u%d)(%s);" % (s, off, s * 8, expr)
        raise ValueError("write space " + sp)

    def sx(self, vn):
        sz = vn[2]
        return "SX%d(%s)" % (sz, self.rd(vn))

    def fv(self, vn):
        self.uses_float = True
        return "FV%d(%s)" % (vn[2], self.rd(vn))

    def fb(self, sz, expr):
        return "FB%d(%s)" % (sz, expr)

    # ---- control flow targets ----
    def target_label(self, addr):
        return "L_%x" % addr

    def emit(self, s):
        if s is not None:
            self.lines.append(s)

    def gen_op(self, ins, idx, op):
        c = op.code
        o = op.out
        a = op.ins
        at = ins.addr
        R = self.rd
        if c == "COPY":
            return self.wr(o, R(a[0]))
        if c == "LOAD":
            ptr = R(a[1])
            sz = o[2]
            if sz == 10:
                return self.wr(o, "LD80((u32)%s)" % ptr)
            return self.wr(o, "(u64)M%d(%s)" % (sz, ptr))
        if c == "STORE":
            ptr, val = R(a[1]), R(a[2])
            sz = a[2][2]
            if sz == 10:
                return "ST80((u32)%s, %s);" % (ptr, val)
            return "M%d(%s) = (u%d)(%s);" % (sz, ptr, sz * 8, val)
        sz = o[2] if o else 0
        m = hx(mask(min(sz, 8))) if o else None
        bin_ops = {"INT_ADD": "+", "INT_SUB": "-", "INT_MULT": "*", "INT_AND": "&", "INT_OR": "|", "INT_XOR": "^"}
        if c in bin_ops:
            return self.wr(o, "(%s %s %s) & %s" % (R(a[0]), bin_ops[c], R(a[1]), m))
        if c in ("INT_EQUAL", "INT_NOTEQUAL", "INT_LESS", "INT_LESSEQUAL"):
            cmp = {"INT_EQUAL": "==", "INT_NOTEQUAL": "!=", "INT_LESS": "<", "INT_LESSEQUAL": "<="}[c]
            return self.wr(o, "%s %s %s" % (R(a[0]), cmp, R(a[1])))
        if c in ("INT_SLESS", "INT_SLESSEQUAL"):
            cmp = "<" if c == "INT_SLESS" else "<="
            return self.wr(o, "%s %s %s" % (self.sx(a[0]), cmp, self.sx(a[1])))
        if c == "INT_ZEXT":
            return self.wr(o, R(a[0]))
        if c == "INT_SEXT":
            return self.wr(o, "(u64)%s & %s" % (self.sx(a[0]), m))
        if c == "INT_2COMP":
            return self.wr(o, "(0 - %s) & %s" % (R(a[0]), m))
        if c == "INT_NEGATE":
            return self.wr(o, "(~%s) & %s" % (R(a[0]), m))
        if c == "INT_LEFT":
            return self.wr(o, "shl_(%s, %s, %d, %s)" % (R(a[0]), R(a[1]), sz * 8, m))
        if c == "INT_RIGHT":
            return self.wr(o, "shr_(%s, %s, %d)" % (R(a[0]), R(a[1]), sz * 8))
        if c == "INT_SRIGHT":
            return self.wr(o, "sar_(%s, %s, %d, %s)" % (self.sx(a[0]), R(a[1]), sz * 8, m))
        if c == "INT_DIV":
            return self.wr(o, "udiv_(%s, %s, 0x%x) & %s" % (R(a[0]), R(a[1]), at, m))
        if c == "INT_REM":
            return self.wr(o, "urem_(%s, %s, 0x%x) & %s" % (R(a[0]), R(a[1]), at, m))
        if c == "INT_SDIV":
            return self.wr(o, "(u64)sdiv_(%s, %s, 0x%x) & %s" % (self.sx(a[0]), self.sx(a[1]), at, m))
        if c == "INT_SREM":
            return self.wr(o, "(u64)srem_(%s, %s, 0x%x) & %s" % (self.sx(a[0]), self.sx(a[1]), at, m))
        if c == "INT_CARRY":
            s = a[0][2]
            return self.wr(o, "((%s + %s) & %s) < %s" % (R(a[0]), R(a[1]), hx(mask(s)), R(a[0])))
        if c == "INT_SCARRY":
            s = a[0][2]
            return self.wr(o, "(u64)((%s + %s) != %s)" % (self.sx(a[0]), self.sx(a[1]),
                                                          "SX%d((%s + %s) & %s)" % (s, R(a[0]), R(a[1]), hx(mask(s)))))
        if c == "INT_SBORROW":
            s = a[0][2]
            return self.wr(o, "(u64)((%s - %s) != %s)" % (self.sx(a[0]), self.sx(a[1]),
                                                          "SX%d((%s - %s) & %s)" % (s, R(a[0]), R(a[1]), hx(mask(s)))))
        if c == "BOOL_NEGATE":
            return self.wr(o, "%s ^ 1" % R(a[0]))
        if c in ("BOOL_AND", "BOOL_OR", "BOOL_XOR"):
            b = {"BOOL_AND": "&", "BOOL_OR": "|", "BOOL_XOR": "^"}[c]
            return self.wr(o, "%s %s %s" % (R(a[0]), b, R(a[1])))
        if c == "POPCOUNT":
            return self.wr(o, "__builtin_popcountll(%s)" % R(a[0]))
        if c == "PIECE":
            return self.wr(o, "((%s << %d) | %s) & %s" % (R(a[0]), a[1][2] * 8, R(a[1]), m))
        if c == "SUBPIECE":
            if a[0][2] > 8:
                if a[0][2] == 10 and a[1][1] == 0:
                    return self.wr(o, "%s & %s" % (R(a[0]), m))
                raise ValueError("SUBPIECE of size %d" % a[0][2])
            return self.wr(o, "(%s >> %d) & %s" % (R(a[0]), a[1][1] * 8, m))
        # ---- floating point ----
        if c in ("FLOAT_ADD", "FLOAT_SUB", "FLOAT_MULT", "FLOAT_DIV"):
            b = {"FLOAT_ADD": "+", "FLOAT_SUB": "-", "FLOAT_MULT": "*", "FLOAT_DIV": "/"}[c]
            return self.wr(o, self.fb(sz, "%s %s %s" % (self.fv(a[0]), b, self.fv(a[1]))))
        if c == "FLOAT_NEG":
            return self.wr(o, self.fb(sz, "-%s" % self.fv(a[0])))
        if c == "FLOAT_ABS":
            return self.wr(o, self.fb(sz, "fabs(%s)" % self.fv(a[0])))
        if c == "FLOAT_SQRT":
            return self.wr(o, self.fb(sz, "sqrt(%s)" % self.fv(a[0])))
        if c in ("FLOAT_EQUAL", "FLOAT_NOTEQUAL", "FLOAT_LESS", "FLOAT_LESSEQUAL"):
            cmp = {"FLOAT_EQUAL": "==", "FLOAT_NOTEQUAL": "!=", "FLOAT_LESS": "<", "FLOAT_LESSEQUAL": "<="}[c]
            return self.wr(o, "%s %s %s" % (self.fv(a[0]), cmp, self.fv(a[1])))
        if c == "FLOAT_NAN":
            return self.wr(o, "std::isnan(%s)" % self.fv(a[0]))
        if c == "INT2FLOAT":
            return self.wr(o, self.fb(sz, "(double)%s" % self.sx(a[0])))
        if c == "FLOAT2FLOAT":
            return self.wr(o, self.fb(sz, self.fv(a[0])))
        if c == "TRUNC":
            if ins.text.split(" ")[0] == "FPREM":
                # Ghidra's FPREM feeds TRUNC's integer straight into FLOAT_MULT: keep it a float
                return self.wr(o, self.fb(sz, "std::trunc(%s)" % self.fv(a[0])))
            return self.wr(o, "(u64)ftrunc_(%s, %d) & %s" % (self.fv(a[0]), sz, m))
        if c == "ROUND":
            # x87 FIST rounds according to the control word, not to nearest
            return self.wr(o, self.fb(sz, "(double)fround_(%s, R2(0x%x), 8)" % (self.fv(a[0]), 0x10a0)))
        if c == "CEIL":
            return self.wr(o, self.fb(sz, "ceil(%s)" % self.fv(a[0])))
        if c == "FLOOR":
            return self.wr(o, self.fb(sz, "floor(%s)" % self.fv(a[0])))
        # ---- control flow ----
        if c == "BRANCH":
            return self.branch(ins, idx, a[0]) + ";"
        if c == "CBRANCH":
            return "if (%s) { %s; }" % (R(a[1]), self.branch(ins, idx, a[0]))
        if c == "BRANCHIND":
            # any target inside this function is reachable through the dispatch switch
            return "e = (u32)%s; ind_ = 1; goto dispatch_;" % R(a[0])
        if c == "CALL":
            tgt = a[0]
            if tgt[0] != "ram":
                raise ValueError("CALL to " + tgt[0])
            if tgt[1] in self.ctx.func_starts:
                return "%s F_%08x(c, 0); %s" % (FLAGS_SAVE, tgt[1], FLAGS_LOAD)
            return "%s rec_call(c, 0x%x); %s" % (FLAGS_SAVE, tgt[1], FLAGS_LOAD)
        if c == "CALLIND":
            return "{ u32 t_ = (u32)%s; %s rec_call(c, t_); %s }" % (R(a[0]), FLAGS_SAVE, FLAGS_LOAD)
        if c == "RETURN":
            return "%s return;" % FLAGS_SAVE
        if c == "CALLOTHER":
            name = self.ctx.userops.get(a[0][1], "?")
            if name in ("LOCK", "UNLOCK"):
                return None
            if name == "f2xm1":
                return self.wr(o, self.fb(sz, "f2xm1_(%s)" % self.fv(a[1])))
            if name == "fscale":
                return self.wr(o, self.fb(sz, "fscale_(%s, %s)" % (self.fv(a[1]), self.fv(a[2]))))
            if name == "fpatan":
                return self.wr(o, self.fb(sz, "fpatan_(%s, %s)" % (self.fv(a[1]), self.fv(a[2]))))
            if name in ("fsin", "fcos"):  # in range for the game's angles (|x| < 2^63, so C2 stays clear)
                return self.wr(o, self.fb(sz, "%s(%s)" % (name[1:], self.fv(a[1]))))
            if name.startswith("cpuid"):  # a pointer to EAX, EBX, EDX, ECX for the leaf in EAX
                return self.wr(o, "cpuid_((u32)%s)" % R(a[1]))
            if name == "log2":
                return self.wr(o, self.fb(sz, "log2(%s)" % self.fv(a[1])))
            return 'rec_unsupported(0x%x, "%s");' % (at, name)
        raise ValueError("unsupported op " + c)

    def branch(self, ins, idx, dest):
        sp, off, sz = dest
        if sp == "const":  # relative to this op within the instruction's P-code
            if off >= 1 << 63:
                off -= 1 << 64
            elif sz <= 4 and off >= 1 << 31:
                off -= 1 << 32
            t = idx + off
            self.ctx_rel.add((ins.addr, t))
            return "goto P_%x_%d" % (ins.addr, t)
        if off in self.addrs:
            # a jump back is a loop: REC_LOOP() counts its turns and gives the port a chance now and then (the
            # full-screen cursor keeps moving through the game's long loops; runtime.cpp rec_loop_chance)
            if off <= ins.addr:
                return "{ REC_LOOP(); goto L_%x; }" % off
            return "goto L_%x" % off
        return "{ %s rec_jump(c, 0x%x); return; }" % (FLAGS_SAVE, off)

    def hook_line(self):
        # a decompiled version (src/decomp) can replace or be checked against this function
        i = self.ctx.func_index[self.entry]
        return "if (!e && rec_hooks%s[%d] && rec_hook_take(0x%x)) { rec_hooks%s[%d](c, 0x%x); return; }" % (SUF, i, self.entry, SUF, i, self.entry)

    def generate(self):
        # Ghidra gave this function's first instruction to another function (one that falls
        # into it): entering here is entering that one at this address.
        if self.entry not in self.addrs and self.ctx.owner.get(self.entry) not in (None, self.entry):
            return "void F_%08x(CPU* c, u32 e) {  // %s: its code is in F_%08x\n  F_%08x(c, e ? e : 0x%x);\n}" % (
                self.entry, self.name, self.ctx.owner[self.entry], self.ctx.owner[self.entry], self.entry)
        self.ctx_rel = set()
        body = []
        for ins in self.insns:
            self.lines = []
            for idx, op in enumerate(ins.ops):
                try:
                    s = self.gen_op(ins, idx, op)
                except ValueError as e:
                    s = 'rec_unsupported(0x%x, "%s");' % (ins.addr, str(e).replace('"', "'"))
                    self.ctx.problems.append((ins.addr, ins.text, str(e)))
                self.lines.append(("op", idx, s))
            if ins.text.split(" ")[0] in ("FPREM", "FPREM1"):
                # Ghidra computes the whole remainder at once, so the reduction is complete:
                # C2 (status word bit 10) must read 0, or the runtime's fmod loop never ends
                self.lines.append(("op", len(ins.ops), "R1(0x1092) = 0; R2(0x10a2) &= (u16)~0x400;"))
            body.append((ins, self.lines))
        out = []
        eh = self.entry in self.ctx.eh_funcs
        sj = self.entry in self.ctx.sj_funcs
        seh = self.entry in getattr(self.ctx, "seh_funcs", ())
        if eh and (sj or seh):
            raise SystemExit("function %08x has C++ try blocks and calls setjmp or has __try: not supported" % self.entry)
        if sj or seh:
            # calls setjmp: a longjmp back to it arrives as a C++ exception (src/win/jmp.cpp) and the body
            # continues at setjmp's return address; "frame" (ESP on entry) tells this call from deeper ones.
            # __try: an __except block arrives the same way (src/win/seh.cpp), for the call whose frame holds
            # the exception node (below its entry ESP; a deeper call's node is caught by that call first).
            # Ghidra can split such a function, and its pieces jump back into the middle: that call only
            # runs the body, and a jump meant for the first call passes it by (its ESP is lower).
            out.append("static void B_%08x(CPU* c, u32 e);" % self.entry)
            out.append("void F_%08x(CPU* c, u32 e) {  // %s (%s)" % (self.entry, self.name,
                       " and ".join(x for x, y in (("calls setjmp", sj), ("has __try", seh)) if y)))
            out.append("  " + self.hook_line())
            out.append("  u32 frame = c->r[0x10] | c->r[0x11] << 8 | c->r[0x12] << 16 | (u32)c->r[0x13] << 24;")
            out.append("  for (;;) {")
            out.append("    try { B_%08x(c, e); return; }" % self.entry)
            if sj:
                out.append("    catch (const RecLongjmp& k) {")
                out.append("      if (k.esp >= frame) throw;")
                out.append("      if (rec_owner_fn(k.eip) != F_%08x) rec_unsupported(k.eip, \"longjmp target in another function\");" % self.entry)
                out.append("      e = k.eip;")
                out.append("    }")
            if seh:
                out.append("    catch (const RecSehJump& k) {")
                out.append("      if (k.reg >= frame) throw;")
                out.append("      if (rec_owner_fn(k.eip) != F_%08x) { rec_jump(c, k.eip); return; }" % self.entry)
                out.append("      e = k.eip;")
                out.append("    }")
            out.append("  }")
            out.append("}")
            out.append("static void B_%08x(CPU* c, u32 e) {" % self.entry)
        elif eh:
            # has a C++ try block: the body is wrapped so a caught exception can
            # resume after the try (src/recomp/eh.cpp)
            out.append("static void B_%08x(CPU* c, u32 e);" % self.entry)
            out.append("void F_%08x(CPU* c, u32 e) {  // %s (has try blocks)" % (self.entry, self.name))
            out.append("  " + self.hook_line())
            out.append("  u32 frame = c->r[0x10] | c->r[0x11] << 8 | c->r[0x12] << 16 | (u32)c->r[0x13] << 24;")
            # the frame src/recomp/eh.cpp names in EhContinue is the exception registration node + 0Ch, i.e. EBP for
            # "push ebp; mov ebp, esp" (entry ESP - 4) and "push ebp; lea ebp, [esp + X]" (entry ESP - 4 + X), and the
            # entry ESP itself for frames without EBP ("push -1; push handler; mov eax, fs:[0]; push eax": the node is
            # at entry ESP - 0Ch). Assuming entry ESP - 4 for all made most wrappers rethrow their own continuation.
            t0 = self.insns[0].text if self.insns else ""
            t1 = self.insns[1].text if len(self.insns) > 1 else ""
            adj, how = -4, "EBP after the standard prologue"
            m = re.match(r"LEA EBP,\[ESP \+ (-?0x[0-9a-f]+)\]$", t1)
            if t0 == "PUSH EBP" and m:
                x = int(m.group(1), 16)
                if x >= 0x80000000:
                    x -= 0x100000000
                adj, how = -4 + x, "EBP after push ebp; lea ebp, [esp %+d]" % x
            elif t0 == "PUSH -0x1":
                adj, how = 0, "no EBP frame: the registration node + 0Ch is the entry ESP"
            if adj:
                out.append("  frame += %d;  // %s" % (adj, how))
            else:
                out.append("  // (%s)" % how)
            out.append("  for (;;) {")
            out.append("    try { B_%08x(c, e); return; }" % self.entry)
            # the continuation may be in a piece Ghidra split off as its own function:
            # then that piece runs as the rest of this one
            out.append("    catch (const EhContinue& k) {")
            out.append("      if (e || k.frame != frame) throw;")
            out.append("      if (k.fn == F_%08x) { e = k.addr; continue; }" % self.entry)
            out.append("      rec_call(c, k.addr); return;")
            out.append("    }")
            out.append("  }")
            out.append("}")
            out.append("static void B_%08x(CPU* c, u32 e) {" % self.entry)
        else:
            out.append("void F_%08x(CPU* c, u32 e) {  // %s" % (self.entry, self.name))
        if not eh and not sj:
            out.append("  " + self.hook_line())
        out.append("  u8* r = c->r; (void)r;")
        out.append("  u8 " + ", ".join("fl%x = R1(0x%x)" % (f, f) for f in LOCAL_FLAGS) + ";")
        for u in sorted(self.uniques):
            out.append("  u64 u%x = 0;" % u)
        out.append("  int ind_ = 0;")
        out.append("  if (e) goto dispatch_;")
        out.append("  if (g_rec_profile) rec_profile(0x%x);" % self.entry)
        # the listing is sorted by address; start at the real entry point
        if self.insns[0].addr != self.entry:
            out.append("  goto L_%x;" % self.entry)
        for k, (ins, lines) in enumerate(body):
            out.append("L_%x:  // %s" % (ins.addr, ins.text.replace("\\", "/")))
            n = len(ins.ops)
            for kind, idx, s in lines:
                if (ins.addr, idx) in self.ctx_rel:
                    out.append(" P_%x_%d:" % (ins.addr, idx))
                if s:
                    out.append("  " + s)
            if (ins.addr, n) in self.ctx_rel:
                out.append(" P_%x_%d:;" % (ins.addr, n))
            # fall through to the instruction that really follows, not the next one listed
            nxt = ins.addr + ins.length
            if k + 1 < len(body) and body[k + 1][0].addr != nxt:
                out.append("  goto L_%x;" % nxt if nxt in self.addrs else "  %s rec_jump(c, 0x%x); return;" % (FLAGS_SAVE, nxt))
        # falling off the end of a function's listed instructions continues at the next address
        last = self.insns[-1]
        out.append("  %s rec_jump(c, 0x%x); return;" % (FLAGS_SAVE, last.addr + last.length))
        # entry at, or computed jump to, any instruction of this function
        out.append("dispatch_:")
        out.append("  switch (e) {")
        for k in range(0, len(self.insns), 8):
            out.append("    " + " ".join("case 0x%x: goto L_%x;" % (i.addr, i.addr) for i in self.insns[k:k + 8]))
        out.append("    default: if (ind_) { %s rec_jump(c, e); return; } rec_bad_entry(0x%x, e);" % (FLAGS_SAVE, self.entry))
        out.append("  }")
        out.append("}")
        return "\n".join(out)


class Ctx:
    pass


# C++ frame handler targets of the per-function stubs "mov eax, FuncInfo; jmp <handler>": the image's
# __CxxFrameHandler, or the import thunk "jmp [__CxxFrameHandler3]" (RECOMP_CXX_HANDLER, comma-separated)
CXX_FRAME_HANDLERS = {int(x, 16) for x in os.environ.get("RECOMP_CXX_HANDLER", "0x64C6BC").split(",") if x}


def image_base():
    d = open(EXE, "rb").read(4096)
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    return struct.unpack_from("<I", d, pe + 24 + 28)[0]


def eh_stubs():
    """Addresses of the per-function C++ exception handler stubs."""
    d = open(EXE, "rb").read()
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    n = struct.unpack_from("<H", d, pe + 6)[0]
    o = struct.unpack_from("<H", d, pe + 20)[0]
    out = set()
    for i in range(n):
        name, vs, va, rs, rp = struct.unpack_from("<8sIIII", d, pe + 24 + o + i * 40)
        if name.rstrip(b"\0") != b".text":
            continue
        text = d[rp:rp + rs]
        base = image_base()
        for k in range(len(text) - 10):
            if text[k] == 0xB8 and text[k + 5] == 0xE9:
                at = base + va + k
                if at + 10 + struct.unpack_from("<i", text, k + 6)[0] in CXX_FRAME_HANDLERS:
                    out.add(at)
                    # Visual C++ 2008 stubs check the security cookie first ("mov edx,[esp+8]; lea eax,[edx+0Ch]; ...;
                    # call __security_check_cookie", once or twice) and the function pushes the stub's start. Found
                    # here from the bytes: Ghidra doesn't always make the stub a function of its own, and then its
                    # start was missed (47 functions with try blocks got no catch wrapper: a script error the original
                    # survives, e.g. in 0x578bf0, 0x592ae0, 0x574470, ended the port)
                    for b in range(k - 4, max(0, k - 64), -1):
                        if text[b:b + 4] == b"\x8b\x54\x24\x08":
                            out.add(base + va + b)
                            break
    return out


def exe_dwords():
    d = open(EXE, "rb").read()
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    n = struct.unpack_from("<H", d, pe + 6)[0]
    o = struct.unpack_from("<H", d, pe + 20)[0]
    vals = set()
    for i in range(n):
        name, vs, va, rs, rp = struct.unpack_from("<8sIIII", d, pe + 24 + o + i * 40)
        name = name.rstrip(b"\0")
        if name in (b".rdata", b".data"):
            sec = d[rp:rp + rs]
            for k in range(0, len(sec) - 3, 4):
                vals.add(struct.unpack_from("<I", sec, k)[0])
    return vals


def main():
    funcs, userops = load()
    os.makedirs(OUT)  # it must be new
    ctx = Ctx()
    ctx.userops = userops
    ctx.problems = []
    ctx.func_starts = {e for e, n, i in funcs}
    # which function owns each instruction address (first one listed wins)
    owner = {}
    for e, n, insns in funcs:
        for i in insns:
            owner.setdefault(i.addr, e)
    # entry points into the middle of functions: jumps/calls from elsewhere, data references
    extra = defaultdict(set)

    def add_entry(addr):
        if addr in ctx.func_starts or addr not in owner:
            return
        extra[owner[addr]].add(addr)

    for e, n, insns in funcs:
        own = {i.addr for i in insns}
        for i in insns:
            for op in i.ops:
                if op.code in ("BRANCH", "CBRANCH", "CALL") and op.ins[0][0] == "ram" and op.ins[0][1] not in own:
                    add_entry(op.ins[0][1])
                if op.code == "COPY" and op.ins[0][0] == "const" and op.ins[0][2] == 4:
                    add_entry(op.ins[0][1])
            for j in i.jumps:
                if j not in own:
                    add_entry(j)
    for v in exe_dwords():
        add_entry(v)
    ctx.extra_entries = extra
    ctx.owner = owner
    # functions with C++ try blocks push a handler stub "mov eax, FuncInfo; jmp __CxxFrameHandler"
    stubs = eh_stubs()
    # Visual C++ 2008 handler stubs check the security cookie first; the function pushes the stub's start
    stubs |= {owner[a] for a in list(stubs) if a in owner}
    ctx.eh_funcs = set()
    for e, n, insns in funcs:
        for i in insns:
            for op in i.ops:
                if op.code == "COPY" and op.ins[0][0] == "const" and op.ins[0][1] in stubs:
                    ctx.eh_funcs.add(e)

    # functions that call the imported _setjmp3 (RECOMP_SETJMP_IAT: its import slot), directly or by its thunk
    slot = os.environ.get("RECOMP_SETJMP_IAT", "")
    ctx.sj_funcs = set()
    if slot:
        slot = "dword ptr [0x%08x]" % int(slot, 16)
        thunks = {e for e, n, insns in funcs if insns and insns[0].text == "JMP " + slot}
        calls = {"CALL " + slot} | {"CALL 0x%08x" % t for t in thunks}
        ctx.sj_funcs = {e for e, n, insns in funcs if any(i.text in calls for i in insns)}
        print("functions that call setjmp:", " ".join("%08x" % e for e in sorted(ctx.sj_funcs)))

    # functions that install a __try frame: "push offset _except_handler3" (RECOMP_SEH_IAT: its import
    # slot; the push names the thunk that jumps through it)
    slot = os.environ.get("RECOMP_SEH_IAT", "")
    ctx.seh_funcs = set()
    if slot:
        slot = "dword ptr [0x%08x]" % int(slot, 16)
        thunks = {e for e, n, insns in funcs if insns and insns[0].text == "JMP " + slot}
        pushes = {"PUSH 0x%x" % t for t in thunks}
        ctx.seh_funcs = {e for e, n, insns in funcs if any(i.text in pushes for i in insns)}
        print("functions with __try frames:", " ".join("%08x" % e for e in sorted(ctx.seh_funcs)))

    files = []
    protos = []
    ctx.func_index = {}
    for e, n, insns in funcs:
        if insns:
            ctx.func_index[e] = len(ctx.func_index)
    for k in range(0, len(funcs), FUNCS_PER_FILE):
        chunk = funcs[k:k + FUNCS_PER_FILE]
        src = ['// Generated by tools/recomp.py from Ghidra P-code. Do not edit.', '#include "%s"' % HDR, ""]
        for e, n, insns in chunk:
            if not insns:
                continue
            src.append(FuncGen(e, n, insns, ctx).generate())
            src.append("")
            protos.append(e)
        fn = "rec_%02d.cpp" % (k // FUNCS_PER_FILE)
        open(os.path.join(OUT, fn), "w").write("\n".join(src))
        files.append(fn)
    hdr = ["// Generated by tools/recomp.py. Do not edit.", "#pragma once", '#include "recomp/cpu.h"', ""]
    hdr += ["extern RecHook rec_hooks%s[];" % SUF]
    hdr += ["// every 4096th turn of any loop: rec_loop_chance() (the runtime's; a weak do-nothing stub in rec_table.cpp)",
            "extern u32 rec_loop_count;", "void rec_loop_chance();",
            "#define REC_LOOP() do { if (__builtin_expect(!(++rec_loop_count & 4095), 0)) rec_loop_chance(); } while (0)"]
    hdr += ["void F_%08x(CPU* c, u32 e);" % e for e in protos]
    open(os.path.join(OUT, "rec.h"), "w").write("\n".join(hdr) + "\n")
    tab = ['// Generated by tools/recomp.py. Do not edit.', '#include "%s"' % HDR, "", "static const RecEntry table_[] = {"]
    n = 0
    for e in protos:
        tab.append("  {0x%x, F_%08x, 0}," % (e, e))
        n += 1
    tab.append("};")
    tab.append("RecHook rec_hooks%s[%d];" % (SUF, n))
    tab.append("__attribute__((weak)) u32 rec_loop_count;")
    tab.append("__attribute__((weak)) void rec_loop_chance() {}")
    # every instruction address -> a function containing it (for entries into the middle)
    pset = set(protos)
    pairs = sorted((a, fn) for a, fn in owner.items() if fn in pset)
    tab.append("static const RecEntry owner_[] = {")
    for a, fn in pairs:
        tab.append("  {0x%x, F_%08x, 0x%x}," % (a, fn, a))
    tab.append("};")
    tab.append('static const RecModule module_ = {"%s", table_, %d, owner_, %d, rec_hooks%s};' % (MOD or "game", n, len(pairs), SUF))
    tab.append("static bool registered_ = (rec_register_module(&module_), true);")
    open(os.path.join(OUT, "rec_table.cpp"), "w").write("\n".join(tab) + "\n")
    with open(os.path.join(OUT, "problems.txt"), "w") as f:
        for p in ctx.problems:
            f.write("%08x\t%s\t%s\n" % p)
    print("functions", len(protos), "files", len(files), "extra entries", sum(len(v) for v in extra.values()),
          "with try blocks", len(ctx.eh_funcs), "problems", len(ctx.problems))


if __name__ == "__main__":
    main()
