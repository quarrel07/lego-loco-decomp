// Windows structured exceptions (__try / __except / __finally) as Visual C++ 5.0's C runtime
// handles them: RaiseException walks the registration chain at FS:[0] and calls each handler;
// _except_handler3 runs the frame's filters and __finally blocks (each at the frame's EBP), and
// jumps to an __except block by throwing RecSehJump to the translated function that owns the
// frame (the wrapper recomp.py gives every function that installs one). C1 and C1XX raise an
// exception to stop compiling a file that has errors.
#include "win/win.h"

enum { EH_NONCONTINUABLE = 1, EH_UNWINDING = 2, EH_EXIT_UNWIND = 4, TRYLEVEL_NONE = 0xffffffff };
static u32 exc_list() { u8* r = g_cpu->r; return M4(R4(REG_FS_OFFSET)); }
static void set_exc_list(u32 v) { u8* r = g_cpu->r; M4(R4(REG_FS_OFFSET)) = v; }

// a filter or __finally block: code of the function that owns the frame, run with that frame's EBP
static u32 call_at(u32 addr, u32 ebp) {
    u8* r = g_cpu->r;
    u32 bp = R4(REG_EBP), bx = R4(REG_EBX), si = R4(REG_ESI), di = R4(REG_EDI);
    R4(REG_EBP) = ebp;
    u32 v = rt_invoke(addr, nullptr, 0);
    R4(REG_EBP) = bp, R4(REG_EBX) = bx, R4(REG_ESI) = si, R4(REG_EDI) = di;
    return v;
}

// The registration node: next, handler, scope table, try level; EBP is node + 10h, the
// exception pointers at node - 4 and the saved ESP at node - 8. Scope entries: enclosing
// level, filter (0 for __finally), handler.
static void local_unwind(u32 reg, u32 stop) {
    for (u32 tl; (tl = M4(reg + 12)) != TRYLEVEL_NONE && tl != stop;) {
        u32 ent = M4(reg + 8) + 12 * tl;
        M4(reg + 12) = M4(ent);
        if (!M4(ent + 4)) call_at(M4(ent + 8), reg + 0x10);
    }
}

static u32 new_record(u32 code, u32 flags) {
    u32 rec = rt_calloc(0x50);
    M4(rec) = code, M4(rec + 4) = flags;
    return rec;
}

// every frame above `target` runs its __finally blocks and leaves the chain
static void global_unwind(u32 target) {
    u32 rec = new_record(0xc0000027, EH_UNWINDING), ctx = rt_calloc(0x2cc);  // STATUS_UNWIND
    for (u32 reg = exc_list(); reg != target && reg != TRYLEVEL_NONE; reg = exc_list()) {
        u32 args[4] = {rec, reg, ctx, 0};
        rt_invoke(M4(reg + 4), args, 4);
        set_exc_list(M4(reg));
    }
}

WFN(s_eh3, "_except_handler3", 0) {
    u32 rec = a[0], reg = a[1], ctx = a[2];
    if (M4(rec + 4) & (EH_UNWINDING | EH_EXIT_UNWIND)) {
        local_unwind(reg, TRYLEVEL_NONE);
        return 1;  // ExceptionContinueSearch
    }
    u32 ptrs = rt_calloc(8);
    M4(ptrs) = rec, M4(ptrs + 4) = ctx;
    M4(reg - 4) = ptrs;
    for (u32 tl = M4(reg + 12); tl != TRYLEVEL_NONE;) {
        u32 ent = M4(reg + 8) + 12 * tl;
        if (u32 filter = M4(ent + 4)) {
            s32 v = (s32)call_at(filter, reg + 0x10);
            if (v < 0) return 0;  // EXCEPTION_CONTINUE_EXECUTION
            if (v > 0) {          // EXCEPTION_EXECUTE_HANDLER: the __except block, which never returns here
                global_unwind(reg);
                local_unwind(reg, tl);
                M4(reg + 12) = M4(ent);
                u8* r = g_cpu->r;
                R4(REG_EBP) = reg + 0x10;
                R4(REG_ESP) = M4(reg - 8);
                throw RecSehJump{reg, M4(ent + 8)};
            }
        }
        tl = M4(ent);
    }
    return 1;
}

WFN(s_raise, "RaiseException", 4) {
    u32 rec = new_record(a[0], a[1] & EH_NONCONTINUABLE), n = a[2] < 15 ? a[2] : 15;
    M4(rec + 16) = n;
    for (u32 i = 0; i < n; i++) M4(rec + 20 + 4 * i) = M4(a[3] + 4 * i);
    u32 ctx = rt_calloc(0x2cc);
    for (u32 reg = exc_list(); reg != TRYLEVEL_NONE; reg = M4(reg)) {
        u32 args[4] = {rec, reg, ctx, 0};
        u32 v = rt_invoke(M4(reg + 4), args, 4);
        if (v == 0) {
            if (a[1] & EH_NONCONTINUABLE) rt_fatal("exception %08x is not continuable, but a filter continued it", a[0]);
            return 0;
        }
        if (v != 1) rt_fatal("exception %08x: handler %08x returned %u", a[0], M4(reg + 4), v);
    }
    rt_fatal("exception %08x was raised and nothing handled it", a[0]);
}
