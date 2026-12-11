#ifndef NATIVECC_LINK
// KERNEL32, USER32, MSPDB50, ole32 and oleaut32 stand-ins for Visual C++ 5.0's CL,
// which loads its front ends C1.DLL and C1XX.DLL (C2.EXE runs as its own program):
// loading them, string resources, and the program database calls (only used with
// debug information or minimal rebuild, so they fail). Not in LINK's variant.
#include "win/win.h"

u32 rt_module_base(const char* name);
u32 rt_load_library(const char* name);
u32 rt_get_proc(u32 base, u32 name);
static void set_last(u32 e) { g_last_error = e; }

// ---- Modules ----
WFN(k_loadlib, "LoadLibraryA", 1) {
    u32 b = rt_load_library(S(a[0]));
    set_last(b ? 0 : 126);  // ERROR_MOD_NOT_FOUND
    return b;
}
WFN(k_freelib, "FreeLibrary", 1) { return 1; }  // the passes stay loaded; CL loads them again only if freed
WFN(k_modhandle, "GetModuleHandleA", 1) { return rt_module_base(a[0] ? S(a[0]) : nullptr); }
WFN(k_procaddr, "GetProcAddress", 2) {
    u32 p = rt_get_proc(a[0], a[1]);
    if (!p) { rt_log("[nativecc] GetProcAddress %x %s: not found", a[0], a[1] >= 0x10000 ? S(a[1]) : "(ordinal)"); set_last(127); }
    return p;
}
WFN(k_disablethr, "DisableThreadLibraryCalls", 1) { return 1; }

// ---- Small KERNEL32 calls ----
WFN(k_xchg, "InterlockedExchange", 2) { u32 o = W4(a[0]); W4(a[0]) = a[1]; return o; }
WFN(k_localalloc, "LocalAlloc", 2) { return a[0] & 0x40 ? rt_calloc(a[1] ? a[1] : 1) : rt_malloc(a[1] ? a[1] : 1); }
WFN(k_openevent, "OpenEventA", 3) { set_last(2); return 0; }  // no IDE build event exists
WFN(k_setevent, "SetEvent", 1) { return 1; }
WFN(k_debugbreak, "DebugBreak", 0) { rt_fatal("DebugBreak called"); }
// Code pages: the compiler only ever converts plain ASCII / Latin-1 text.
WFN(k_mb2wc, "MultiByteToWideChar", 6) {
    const u8* s = (const u8*)S(a[2]);
    s32 n = (s32)a[3];
    if (n < 0) n = (s32)strlen((const char*)s) + 1;
    if (!a[5]) return (u32)n;
    s32 m = n < (s32)a[5] ? n : (s32)a[5];
    for (s32 i = 0; i < m; i++) W2(a[4] + 2 * i) = s[i];
    return (u32)m;
}
WFN(k_wc2mb, "WideCharToMultiByte", 8) {
    s32 n = (s32)a[3];
    if (n < 0) { n = 0; while (W2(a[2] + 2 * n)) n++; n++; }
    if (!a[5]) return (u32)n;
    s32 m = n < (s32)a[5] ? n : (s32)a[5];
    for (s32 i = 0; i < m; i++) { u16 c = W2(a[2] + 2 * i); W1(a[4] + i) = c < 256 ? (u8)c : '?'; }
    return (u32)m;
}

// ---- USER32 LoadStringA: string table resources of the module ----
static u32 rsrc_find(u32 base, u32 dir, u32 id) {  // child entry by id in a resource directory
    u32 nn = W2(dir + 12), ni = W2(dir + 14);
    for (u32 i = 0; i < nn + ni; i++) {
        u32 e = dir + 16 + 8 * i;
        if (W4(e) == id) return W4(e + 4);
    }
    return 0xffffffff;
}
WFN(u_loadstring, "LoadStringA", 4) {
    u32 base = a[0], id = a[1], buf = a[2];
    s32 max = (s32)a[3];
    if (!base) base = rt_module_base(nullptr);
    u32 pe = W4(base + 0x3c), rva = W4(base + pe + 136);
    if (!rva || max <= 0) return 0;
    u32 root = base + rva;
    u32 t = rsrc_find(base, root, 6);  // RT_STRING
    if (t == 0xffffffff || !(t & 0x80000000)) return 0;
    u32 n = rsrc_find(base, root + (t & 0x7fffffff), (id >> 4) + 1);
    if (n == 0xffffffff || !(n & 0x80000000)) return 0;
    u32 ld = root + (n & 0x7fffffff);
    u32 l = W4(ld + 16 + 4);  // first language
    if (l & 0x80000000) return 0;
    u32 data = base + W4(root + l);
    for (u32 i = 0; i < (id & 15); i++) data += 2 + 2 * W2(data);
    u32 len = W2(data);
    s32 m = (s32)len < max - 1 ? (s32)len : max - 1;
    for (s32 i = 0; i < m; i++) { u16 c = W2(data + 2 + 2 * i); W1(buf + i) = c < 256 ? (u8)c : '?'; }
    W1(buf + m) = 0;
    return (u32)m;
}

// ---- MSPDB50: no program database without /Zi or /Gm; every call reports failure ----
#define PDB_FAIL(sym, name, nargs) WFN(sym, name, nargs) { rt_log("[nativecc] %s called (no program database support)", name); return 0; }
PDB_FAIL(p_mre1, "_MREDrvFFilesOutOfDate@8", 2)
PDB_FAIL(p_mre2, "_MREDrvFRelease@4", 1)
PDB_FAIL(p_mre3, "_MREDrvFSuccessfulCompile@16", 4)
PDB_FAIL(p_mre4, "_MREDrvFUpdateTargetFile@12", 3)
PDB_FAIL(p_mre5, "_MREDrvOneTimeInit@4", 1)
PDB_FAIL(p_mre6, "_MREFClose@8", 2)
PDB_FAIL(p_mre7, "_MREFOpenByName@24", 6)
PDB_FAIL(p_mre8, "_MREQueryMreDrv@8", 2)
PDB_FAIL(p_pdb1, "?FOpen@MREngine@@SGHPAPAU1@PAUMreToPdb@@HH@Z", 4)
PDB_FAIL(p_pdb2, "?OpenEx@PDB@@SAHPAD0KJPAJQADPAPAU1@@Z", 0)
PDB_FAIL(p_pdb3, "?open@ILStore@@SAHPAUPDB@@HPAPAU1@@Z", 0)
PDB_FAIL(p_pdb4, "?open@NameMap@@SAHPAUPDB@@HPAPAU1@@Z", 0)
PDB_FAIL(p_pdb5, "PDBExportValidateInterface", 0)
PDB_FAIL(p_pdb6, "PDBQueryLastError", 0)
PDB_FAIL(p_pdb7, "TypesQueryTiForCVRecordEx", 0)
PDB_FAIL(p_pdb8, "TruncStFromSz", 0)
PDB_FAIL(p_pdb9, "PDBOpen", 0)
PDB_FAIL(p_pdb10, "PDBClose", 0)
PDB_FAIL(p_pdb11, "PDBCommit", 0)
PDB_FAIL(p_pdb12, "PDBOpenStream", 0)
PDB_FAIL(p_pdb13, "ILStoreOpen", 0)
PDB_FAIL(p_pdb14, "ILStoreRelease", 0)
PDB_FAIL(p_pdb15, "ILStoreGetILMod", 0)
PDB_FAIL(p_pdb16, "ILModGetIL", 0)
PDB_FAIL(p_pdb17, "ILModGetILVer", 0)
PDB_FAIL(p_pdb18, "ILModRelease", 0)
PDB_FAIL(p_pdb19, "StreamAppend", 0)
PDB_FAIL(p_pdb20, "StreamQueryCb", 0)
PDB_FAIL(p_pdb21, "StreamRead", 0)
PDB_FAIL(p_pdb22, "StreamRelease", 0)
PDB_FAIL(p_pdb23, "StreamReplace", 0)

// ---- ole32 / oleaut32 (delay-loaded by C1XX; COM is only really used by #import) ----
WFN(o_coinit, "CoInitialize", 1) { return 0; }   // S_OK
WFN(o_couninit, "CoUninitialize", 0) { return 0; }
static int hexv(u16 c) { return c >= '0' && c <= '9' ? c - '0' : (c | 0x20) >= 'a' && (c | 0x20) <= 'f' ? (c | 0x20) - 'a' + 10 : -1; }
WFN(o_clsidfromstr, "CLSIDFromString", 2) {  // "{xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx}" (wide) -> GUID
    u32 s = a[0];
    static const int pos[16] = {1, 3, 5, 7, 10, 12, 15, 17, 20, 22, 25, 27, 29, 31, 33, 35};
    u8 b[16];
    if (W2(s) != '{' || W2(s + 2 * 37) != '}') return 0x800401f3u;  // CO_E_CLASSSTRING
    for (int i = 0; i < 16; i++) {
        int h = hexv(W2(s + 2 * pos[i])), l = hexv(W2(s + 2 * (pos[i] + 1)));
        if (h < 0 || l < 0) return 0x800401f3u;
        b[i] = (u8)(h << 4 | l);
    }
    u32 g = a[1];
    W4(g) = (u32)b[0] << 24 | b[1] << 16 | b[2] << 8 | b[3];
    W2(g + 4) = (u16)(b[4] << 8 | b[5]);
    W2(g + 6) = (u16)(b[6] << 8 | b[7]);
    for (int i = 0; i < 8; i++) W1(g + 8 + i) = b[8 + i];
    return 0;
}
WFN(o_strfromguid, "StringFromGUID2", 3) {
    u32 g = a[0];
    char t[40];
    snprintf(t, sizeof t, "{%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}", W4(g), W2(g + 4), W2(g + 6),
             W1(g + 8), W1(g + 9), W1(g + 10), W1(g + 11), W1(g + 12), W1(g + 13), W1(g + 14), W1(g + 15));
    if ((s32)a[2] < 39) return 0;
    for (int i = 0; i < 39; i++) W2(a[1] + 2 * i) = (u8)t[i];
    return 39;
}
// OLEAUT32 by ordinal: 6 SysFreeString, 8 VariantInit, 9 VariantClear; the type library
// calls (10, 12, 161, 164) only run for #import, which LEGO Loco does not use
WFN(o_sysfree, "Ordinal_6", 1) { return 0; }  // strings come from SysAlloc*, which C1XX does not call
WFN(o_varinit, "Ordinal_8", 1) { memset(S(a[0]), 0, 16); return 0; }
WFN(o_varclear, "Ordinal_9", 1) { memset(S(a[0]), 0, 16); return 0; }
WFN(o_varcopy, "Ordinal_10", 2) { rt_fatal("OLEAUT32 VariantCopy is not supported"); }
WFN(o_varchange, "Ordinal_12", 4) { rt_fatal("OLEAUT32 VariantChangeType is not supported"); }
WFN(o_loadtlb, "Ordinal_161", 2) { rt_fatal("OLEAUT32 LoadTypeLib is not supported (#import)"); }
WFN(o_querytlb, "Ordinal_164", 5) { rt_fatal("OLEAUT32 QueryPathOfRegTypeLib is not supported (#import)"); }
#endif /* NATIVECC_LINK */
