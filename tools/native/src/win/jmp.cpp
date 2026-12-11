// _setjmp3 and longjmp with Microsoft's jmp_buf layout. longjmp throws RecLongjmp; the
// wrapper recomp.py gives a function that calls setjmp catches it and continues there.
#include "win/win.h"

enum { JB_EBP = 0, JB_EBX = 4, JB_EDI = 8, JB_ESI = 12, JB_ESP = 16, JB_EIP = 20, JB_REG = 24, JB_TRY = 28 };
static u32 exc_list() { u8* r = g_cpu->r; return M4(R4(REG_FS_OFFSET)); }

WFN(j_setjmp3, "_setjmp3", 0) {
    u8* r = g_cpu->r;
    u32 jb = a[0], esp = R4(REG_ESP), reg = exc_list();
    M4(jb + JB_EBP) = R4(REG_EBP), M4(jb + JB_EBX) = R4(REG_EBX), M4(jb + JB_EDI) = R4(REG_EDI), M4(jb + JB_ESI) = R4(REG_ESI);
    M4(jb + JB_ESP) = esp, M4(jb + JB_EIP) = M4(esp);
    M4(jb + JB_REG) = reg;
    if (reg == 0xffffffff) M4(jb + JB_TRY) = 0xffffffff;
    else M4(jb + JB_TRY) = a[1] >= 2 ? a[3] : M4(reg + 12);
    return 0;
}
// Only reached through longjmp, which handles the case it needs itself.
WFN(j_unwind, "_seh_longjmp_unwind", 1) { rt_fatal("_seh_longjmp_unwind called"); }
WFN(j_longjmp, "longjmp", 0) {
    u8* r = g_cpu->r;
    u32 jb = a[0], val = a[1];
    // Windows would run __finally blocks between here and there: none may exist
    if (exc_list() != M4(jb + JB_REG)) rt_fatal("longjmp across an exception frame (%08x to %08x) is not supported", exc_list(), M4(jb + JB_REG));
    if (exc_list() != 0xffffffff && M4(exc_list() + 12) != M4(jb + JB_TRY))
        rt_fatal("longjmp out of a __try block (level %d to %d) is not supported", M4(exc_list() + 12), M4(jb + JB_TRY));
    RecLongjmp k{M4(jb + JB_ESP), M4(jb + JB_EIP)};
    R4(REG_EBP) = M4(jb + JB_EBP), R4(REG_EBX) = M4(jb + JB_EBX), R4(REG_EDI) = M4(jb + JB_EDI), R4(REG_ESI) = M4(jb + JB_ESI);
    R4(REG_ESP) = k.esp + 4;
    R4(REG_EAX) = val ? val : 1;
    throw k;
}
