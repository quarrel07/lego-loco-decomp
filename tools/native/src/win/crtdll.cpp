// CRTDLL.DLL stand-ins that CVTRES.EXE needs besides those in crt.cpp.
#include "win/win.h"

extern u32 g_argc, g_argv, g_envp_var;
extern std::vector<u32> g_onexit;
WFN(c_getmainargs, "__GetMainArgs", 0) { W4(a[0]) = g_argc, W4(a[1]) = g_argv, W4(a[2]) = W4(g_envp_var); return 0; }
WFN(c_atexit, "atexit", 0) { g_onexit.push_back(a[0]); return 0; }
WFN(c_wcscmp, "wcscmp", 0) {
    u32 x = a[0], y = a[1];
    while (W2(x) && W2(x) == W2(y)) x += 2, y += 2;
    return W2(x) == W2(y) ? 0 : W2(x) < W2(y) ? (u32)-1 : 1;
}
WFN(c_gunwind, "_global_unwind2", 0) { rt_fatal("_global_unwind2 called (exceptions are not supported)"); }
WFN(c_lunwind, "_local_unwind2", 0) { rt_fatal("_local_unwind2 called (exceptions are not supported)"); }
WFN(c_getacp, "GetACP", 0) { return 1252; }
WFN(c_isdbcs, "IsDBCSLeadByteEx", 2) { return 0; }  // no lead bytes in code page 1252
