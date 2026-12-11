// Stand-ins for the Windows and C-runtime functions Visual C++ 5.0's CL, C1, C1XX, C2,
// LINK and CVTRES import (MSVCRT.DLL, KERNEL32.DLL and a few more). They work on the program's own memory (the
// arena) with the same data layouts as Microsoft's runtime (FILE, stat, ctype), so
// code inlined into the compiler (getc/putc macros) sees what it expects.
#pragma once
#include "recomp/cpu.h"
#include <string>
#include <vector>

void rt_log(const char* fmt, ...);
u32 rt_new_native_addr(rt_thunk fn, const char* name, int nargs);

// Binding (bind.cpp)
u32 win_bind(const char* dll, const char* name);
u32 win_missing(const char* name);
void win_init(int argc, char** argv);
[[noreturn]] void win_exit(int code);

// A stand-in: `nargs` = 4-byte stack arguments it pops (stdcall); 0 for cdecl.
struct WinReg {
    WinReg(const char* name, rt_thunk fn, int nargs);
    WinReg(const char* name, u32* data);  // a data import: the variable lives at *data (set in win_init)
};
#define WFN(sym, name, nargs)                         \
    static u32 sym(const u32* a);                     \
    static WinReg reg_##sym(name, sym, nargs);        \
    static u32 sym(const u32* a)

// Arena access
inline char* S(u32 a) { return a ? (char*)(g_arena + a) : nullptr; }
inline u32& W4(u32 a) { return *(u32*)(g_arena + a); }
inline u16& W2(u32 a) { return *(u16*)(g_arena + a); }
inline u8& W1(u32 a) { return *(u8*)(g_arena + a); }
inline double argd(const u32* a, int i) { double d; memcpy(&d, a + i, 8); return d; }
u32 arena_str(const std::string& s);  // a new heap copy

// x87 stack of the calling thread
void fpu_push(double d);
double fpu_pop();

// Paths: "Z:\dir\file" (what the compiler sees, as under Wine) <-> "/dir/file"
std::string host_path(const char* win);
std::string win_path(const std::string& host);

// File descriptors of the C runtime (_open/_read...) and handles of KERNEL32
int fd_new(int host, bool text, bool append);
int fd_host(int fd);              // -1 if not open
bool fd_text(int fd);
int fd_read(int fd, u8* dst, u32 n);
int fd_write(int fd, const u8* src, u32 n);
void fd_close(int fd);
u32 handle_for_host(int host, bool owns);  // a KERNEL32 handle for a host descriptor
int handle_host(u32 h);                    // -1 if not a file handle

extern u32 g_errno_addr, g_last_error;
std::string fmt_ms(const char* f, const u32* args);  // printf formatting with Microsoft's output rules
void stdio_flush_all();
int msvc_open_flags(const char* mode, int& rw, bool& text);
extern std::vector<u32> g_env;  // the program's environment strings (arena addresses)
