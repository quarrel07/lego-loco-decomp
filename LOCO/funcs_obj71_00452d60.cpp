// obj71_00452d60: object 71 of the game code, functions 00452d60..00452df0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// Import table slots (config/iat.tsv)
static const u32 GetPrivateProfileIntA = 0x0047711c;

// An INI file object (00452ce0): its file name at +4.
// 00452d60: reads a number from the file.
static u32 IniFile_GetInt(P<u8> self, u32 section, u32 key, u32 fallback) {
    return call_import(GetPrivateProfileIntA, section, key, fallback, self + 4);
}
DECOMP_THISCALL(0x00452d60, IniFile_GetInt);
static const u32 GetPrivateProfileStringA = 0x00477120;

// 00452d80: reads a string from the file into buf.
static u32 IniFile_GetString(P<u8> self, u32 section, u32 key, u32 fallback, u32 buf, u32 size) {
    return call_import(GetPrivateProfileStringA, section, key, fallback, buf, size, self + 4);
}
DECOMP_THISCALL(0x00452d80, IniFile_GetString);
static const u32 WritePrivateProfileStringA = 0x00477124;// 00451880: a message hook: when the object is active (flag at 14Ch), the first

// 00452db0: writes the number as text (base 10, through 00467ea0) to the ini
// file named at +4: section, key, value.
static u8 IniFile_WriteInt(P<u8> self, u32 section, u32 key, u32 value) {
    StackBuf text(100);
    rt_call(0x00467ea0, value, text.a, 10u);
    return (u8)call_import(WritePrivateProfileStringA, section, key, text.a, self + 4);
}
DECOMP_THISCALL(0x00452db0, IniFile_WriteInt);

// 00452df0: writes a string to the file.
static u32 IniFile_SetString(P<u8> self, u32 section, u32 key, u32 value) {
    return call_import(WritePrivateProfileStringA, section, key, value, self + 4);
}
DECOMP_THISCALL(0x00452df0, IniFile_SetString);
