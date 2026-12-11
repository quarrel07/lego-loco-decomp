// Binding of imports to stand-ins, the program's arguments and environment, paths,
// C-runtime file descriptors, KERNEL32 handles, and process exit.
#include "win/win.h"
#include <fcntl.h>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <unordered_map>

struct Reg { const char* name; rt_thunk fn; int nargs; u32* data; };
static std::vector<Reg>& regs() { static std::vector<Reg> v; return v; }
WinReg::WinReg(const char* name, rt_thunk fn, int nargs) { regs().push_back({name, fn, nargs, nullptr}); }
WinReg::WinReg(const char* name, u32* data) { regs().push_back({name, nullptr, 0, data}); }
static std::unordered_map<std::string, u32> g_bound;

u32 win_bind(const char*, const char* name) {
    auto it = g_bound.find(name);
    return it == g_bound.end() ? 0 : it->second;
}
static std::unordered_map<u32, const char*> g_missing_names;
static u32 missing_thunk(const u32*) { return 0; }  // never runs: rec_call stops first (runtime.cpp)
rt_thunk g_missing_thunk = missing_thunk;
u32 win_missing(const char* name) {
    u32 a = rt_new_native_addr(missing_thunk, name, 0);
    rt_log("[nativecc] no stand-in: %s", name);
    return a;
}

u32 arena_str(const std::string& s) {
    u32 p = rt_malloc((u32)s.size() + 1);
    memcpy(g_arena + p, s.c_str(), s.size() + 1);
    return p;
}

// ---- x87 stack (ST0..ST7 at 0x1100 + 0x10*i in the CPU's register block; values kept as doubles) ----
void fpu_push(double d) {
    u8* r = g_cpu->r;
    for (int i = 7; i > 0; i--) { R8(0x1100 + 0x10 * i) = R8(0x1100 + 0x10 * (i - 1)); R2(0x1108 + 0x10 * i) = 0; }
    u64 b;
    memcpy(&b, &d, 8);
    R8(0x1100) = b;
    R2(0x1108) = 0;
}
double fpu_pop() {
    u8* r = g_cpu->r;
    u64 b = R8(0x1100);
    for (int i = 0; i < 7; i++) R8(0x1100 + 0x10 * i) = R8(0x1100 + 0x10 * (i + 1));
    double d;
    memcpy(&d, &b, 8);
    return d;
}

// ---- Paths ----
// Z: is the host's root, as in Wine. NATIVECC_DRIVE_C, when set, is the host folder for C: (the
// compiler's temp folder is on it, under the same name as in the CrossOver bottle).
static const char* drive_c() { static const char* d = getenv("NATIVECC_DRIVE_C"); return d && *d ? d : nullptr; }
std::string host_path(const char* w) {
    std::string s = w ? w : "", root;
    if (s.size() >= 2 && s[1] == ':') {
        if ((s[0] | 0x20) == 'c' && drive_c()) root = drive_c();
        else if ((s[0] | 0x20) != 'z') rt_log("[nativecc] path on drive %c: %s", s[0], w);
        s = s.substr(2);
    }
    for (char& c : s) if (c == '\\') c = '/';
    return root + s;
}
std::string win_path(const std::string& h) {
    std::string s = h, drive = "Z:";
    if (const char* c = drive_c()) {
        size_t n = strlen(c);
        if (h.compare(0, n, c) == 0 && (h.size() == n || h[n] == '/')) s = h.substr(n), drive = "C:";
    }
    for (char& c : s) if (c == '/') c = '\\';
    return h.size() && h[0] == '/' ? drive + s : s;
}

// ---- File descriptors ----
struct Fd { int host; bool open, text, append; };
static std::vector<Fd> g_fds;
int fd_new(int host, bool text, bool append) {
    for (size_t i = 0; i < g_fds.size(); i++)
        if (!g_fds[i].open) { g_fds[i] = {host, true, text, append}; return (int)i; }
    g_fds.push_back({host, true, text, append});
    return (int)g_fds.size() - 1;
}
int fd_host(int fd) { return fd >= 0 && fd < (int)g_fds.size() && g_fds[fd].open ? g_fds[fd].host : -1; }
bool fd_text(int fd) { return fd_host(fd) >= 0 && g_fds[fd].text; }
void fd_close(int fd) {
    if (fd_host(fd) < 0) return;
    if (fd > 2) close(g_fds[fd].host);
    g_fds[fd].open = false;
}
// Text mode, as Microsoft's runtime does it: CR LF reads as LF, Ctrl-Z ends the file;
// LF writes as CR LF. The console (descriptors 0-2) is passed through unchanged.
int fd_read(int fd, u8* dst, u32 n) {
    int h = fd_host(fd);
    if (h < 0) return -1;
    if (!g_fds[fd].text || fd <= 2) return (int)read(h, dst, n);
    std::vector<u8> raw(n);
    ssize_t got = read(h, raw.data(), n);
    if (got <= 0) return (int)got;
    u32 o = 0;
    for (ssize_t i = 0; i < got; i++) {
        u8 c = raw[i];
        if (c == 0x1a) { lseek(h, i - got, SEEK_CUR); break; }  // Ctrl-Z: end of file here (stays there)
        if (c == '\r') {
            if (i + 1 < got) { if (raw[i + 1] == '\n') continue; }
            else {
                u8 next;
                if (read(h, &next, 1) == 1) {
                    lseek(h, -1, SEEK_CUR);
                    if (next == '\n') continue;
                }
            }
        }
        dst[o++] = c;
    }
    if (o == 0 && got > 0) return fd_read(fd, dst, n);  // only CRs before LFs that come next read
    return (int)o;
}
int fd_write(int fd, const u8* src, u32 n) {
    int h = fd_host(fd);
    if (h < 0) return -1;
    if (g_fds[fd].append) lseek(h, 0, SEEK_END);
    if (!g_fds[fd].text || fd <= 2) return (int)write(h, src, n);
    std::string out;
    for (u32 i = 0; i < n; i++) { if (src[i] == '\n') out += '\r'; out += (char)src[i]; }
    ssize_t w = write(h, out.data(), out.size());
    return w == (ssize_t)out.size() ? (int)n : -1;
}

// ---- KERNEL32 file handles ----
struct Handle { int host; bool owns; };
static std::map<u32, Handle> g_handles;
static u32 g_next_handle = 0x100;
u32 handle_for_host(int host, bool owns) {
    u32 h = g_next_handle;
    g_next_handle += 4;
    g_handles[h] = {host, owns};
    return h;
}
int handle_host(u32 h) {
    auto it = g_handles.find(h);
    return it == g_handles.end() ? -1 : it->second.host;
}
bool handle_close(u32 h) {
    auto it = g_handles.find(h);
    if (it == g_handles.end()) return false;
    if (it->second.owns) close(it->second.host);
    g_handles.erase(it);
    return true;
}

// ---- Arguments and environment ----
std::vector<u32> g_env;
u32 g_argc, g_argv, g_envp_var, g_pgmptr_var;
void crt_init_stdio();
void win_init(int argc, char** argv) {
    crt_init_stdio();  // allocates the data imports' variables before they are bound
    for (Reg& r : regs()) {
        if (r.data) g_bound[r.name] = *r.data;
        else g_bound[r.name] = rt_new_native_addr(r.fn, r.name, r.nargs);
    }
    g_errno_addr = rt_calloc(4);
    fd_new(0, true, false), fd_new(1, true, false), fd_new(2, true, false);
    g_argc = argc;
    g_argv = rt_calloc(4 * (argc + 1));
    for (int i = 0; i < argc; i++) W4(g_argv + 4 * i) = arena_str(argv[i]);
    extern char** environ;
    for (char** e = environ; *e; e++) g_env.push_back(arena_str(*e));
    g_envp_var = rt_calloc(4);
    u32 arr = rt_calloc(4 * (u32)(g_env.size() + 1));
    for (size_t i = 0; i < g_env.size(); i++) W4(arr + 4 * (u32)i) = g_env[i];
    W4(g_envp_var) = arr;
#ifndef NATIVECC_LINK
    g_pgmptr_var = rt_calloc(4);
#endif /* NATIVECC_LINK */
    const char* exe = getenv("NATIVECC_EXE");
    W4(g_pgmptr_var) = arena_str(exe ? exe : "");
}

// ---- Exit ----
std::vector<u32> g_onexit;
[[noreturn]] void win_exit(int code) {
    static bool exiting;
    if (!exiting) {
        exiting = true;
        for (size_t i = g_onexit.size(); i-- > 0;) rt_call(g_onexit[i]);
        stdio_flush_all();
    }
    fflush(stdout);
    fflush(stderr);
#ifndef NATIVECC_LINK
    _Exit(code);
#else /* NATIVECC_LINK */
    _Exit(code && !(code & 0xff) ? 255 : code);  // only 8 bits survive: an error must not look like success
#endif /* NATIVECC_LINK */
}
