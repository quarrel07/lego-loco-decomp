// Stand-ins for the DLLs LINK.EXE imports besides the C runtime and KERNEL32: MSPDB50.DLL (program database),
// MSDIS100.DLL (the disassembler of /DUMP /DISASM) and IMAGEHLP.DLL (/RELEASE checksums, /BIND, /REBASE). A link
// without debug information, checksum, binding or rebasing calls none of them, so each one stops the link and says
// what was asked for. SigForPbCb is in pdb.cpp.
#include "win/win.h"

#define UNSUPPORTED(sym, name, nargs, what) \
    WFN(sym, name, nargs) { rt_fatal("LINK called %s (%s: not supported by the native LINK)", name, what); }
UNSUPPORTED(l_pdbopen, "?OpenValidate@PDB@@SAHPAD00KKPAJQADPAPAU1@@Z", 0, "a program database, /DEBUG")
UNSUPPORTED(l_trunc, "TruncStFromSz", 0, "a program database, /DEBUG")
UNSUPPORTED(l_mapsum, "MapFileAndCheckSumA", 3, "a checksum, /RELEASE")
UNSUPPORTED(l_sum, "CheckSumMappedFile", 4, "a checksum, /RELEASE")
UNSUPPORTED(l_bind, "BindImageEx", 5, "binding, /BIND")
UNSUPPORTED(l_rebase, "ReBaseImage", 11, "rebasing, /REBASE")
#define DIS(sym, name) UNSUPPORTED(sym, name, 0, "the disassembler, /DUMP /DISASM")
DIS(l_dis1, "?CchFormatAddr@DIS@@QBEIKPADI@Z")
DIS(l_dis2, "?PfncchfixupSet@DIS@@QAEP6GIPBV1@KIPADIPAK@ZP6GI0KI1I2@Z@Z")
DIS(l_dis3, "??0DISARM@@QAE@W4DIST@DIS@@@Z")
DIS(l_dis4, "?PfncchaddrSet@DIS@@QAEP6GIPBV1@KPADIPAK@ZP6GI0K1I2@Z@Z")
DIS(l_dis5, "?PvClientSet@DIS@@QAEPAXPAX@Z")
DIS(l_dis6, "??0DISX86@@QAE@W4DIST@DIS@@@Z")
DIS(l_dis7, "??0DISMIPS@@QAE@W4DIST@DIS@@@Z")
DIS(l_dis8, "??0DISAXP@@QAE@W4DIST@DIS@@@Z")
DIS(l_dis9, "??0DISSH@@QAE@W4DIST@DIS@@@Z")
DIS(l_dis10, "?CchFormatInstr@DIS@@QBEIPADI@Z")
DIS(l_dis11, "??0DISPPC@@QAE@W4DIST@DIS@@@Z")
