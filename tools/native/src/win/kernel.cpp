// KERNEL32.DLL stand-ins used by CL, C1 and C2: files and file mappings, virtual
// memory, version and system information, and the few synchronization calls.
#include "win/win.h"
#include <fcntl.h>
#ifdef NATIVECC_LINK
#include <sys/mman.h>
#endif /* NATIVECC_LINK */
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>
#include <cerrno>
#ifdef NATIVECC_LINK
#include <dirent.h>
#include <algorithm>
#endif /* NATIVECC_LINK */
#include <map>

bool handle_close(u32 h);
static void set_last(u32 e) { g_last_error = e; }

// ---- Files ----
WFN(k_createfile, "CreateFileA", 7) {
    u32 access = a[1], disp = a[4];
    int fl = (access & 0x40000000) ? ((access & 0x80000000) ? O_RDWR : O_WRONLY) : O_RDONLY;
    switch (disp) {
        case 1: fl |= O_CREAT | O_EXCL; break;   // CREATE_NEW
        case 2: fl |= O_CREAT | O_TRUNC; break;  // CREATE_ALWAYS
        case 4: fl |= O_CREAT; break;            // OPEN_ALWAYS
        case 5: fl |= O_TRUNC; break;            // TRUNCATE_EXISTING
        default: break;                          // OPEN_EXISTING
    }
    int h = open(host_path(S(a[0])).c_str(), fl, 0644);
    if (h < 0) { set_last(errno == ENOENT ? 2 : errno == EEXIST ? 80 : 5); return 0xffffffffu; }
    set_last(0);
    return handle_for_host(h, true);
}
#ifndef NATIVECC_LINK
WFN(k_closehandle, "CloseHandle", 1) { return handle_close(a[0]) ? 1 : 1; }
#else /* NATIVECC_LINK */
bool mapping_close(u32 id);
WFN(k_closehandle, "CloseHandle", 1) { if (handle_close(a[0]) || mapping_close(a[0])) return 1; set_last(6); return 0; }
#endif /* NATIVECC_LINK */
WFN(k_getfilesize, "GetFileSize", 2) {
    struct stat st;
    if (fstat(handle_host(a[0]), &st)) { set_last(6); return 0xffffffffu; }
    if (a[1]) W4(a[1]) = (u32)((u64)st.st_size >> 32);
    return (u32)st.st_size;
}
WFN(k_setfileptr, "SetFilePointer", 4) {
    s64 off = (s32)a[1];
    if (a[2]) off = (s64)((u64)W4(a[2]) << 32 | a[1]);
    off_t r = lseek(handle_host(a[0]), off, (int)a[3]);
    if (r < 0) { set_last(131); return 0xffffffffu; }
    if (a[2]) W4(a[2]) = (u32)((u64)r >> 32);
    return (u32)r;
}
WFN(k_readfile, "ReadFile", 5) {
    ssize_t n = read(handle_host(a[0]), S(a[1]), a[2]);
    if (a[3]) W4(a[3]) = n > 0 ? (u32)n : 0;
    if (n < 0) { set_last(6); return 0; }
    return 1;
}
WFN(k_writefile, "WriteFile", 5) {
    ssize_t n = write(handle_host(a[0]), S(a[1]), a[2]);
    if (a[3]) W4(a[3]) = n > 0 ? (u32)n : 0;
    if (n < 0) { set_last(6); return 0; }
    return 1;
}
static u64 to_filetime(const struct timespec& t) { return ((u64)t.tv_sec + 11644473600ull) * 10000000ull + (u64)t.tv_nsec / 100; }
WFN(k_getfiletime, "GetFileTime", 4) {
    struct stat st;
    if (fstat(handle_host(a[0]), &st)) { set_last(6); return 0; }
    u64 c = to_filetime(st.st_birthtimespec), ac = to_filetime(st.st_atimespec), w = to_filetime(st.st_mtimespec);
    if (a[1]) memcpy(S(a[1]), &c, 8);
    if (a[2]) memcpy(S(a[2]), &ac, 8);
    if (a[3]) memcpy(S(a[3]), &w, 8);
    return 1;
}
WFN(k_setfiletime, "SetFileTime", 4) {
    int h = handle_host(a[0]);
    struct stat st;
    if (fstat(h, &st)) { set_last(6); return 0; }
    struct timeval tv[2] = {{st.st_atimespec.tv_sec, (int)(st.st_atimespec.tv_nsec / 1000)},
                            {st.st_mtimespec.tv_sec, (int)(st.st_mtimespec.tv_nsec / 1000)}};
    auto from = [](u32 p, struct timeval& t) {
        u64 ft;
        memcpy(&ft, S(p), 8);
        u64 us = ft / 10 - 11644473600ull * 1000000ull;
        t.tv_sec = (time_t)(us / 1000000), t.tv_usec = (int)(us % 1000000);
    };
    if (a[2]) from(a[2], tv[0]);
    if (a[3]) from(a[3], tv[1]);
    return futimes(h, tv) ? 0 : 1;
}

// ---- Virtual memory: regions handed out in [VM_LO, VM_HI) on 64 KB boundaries ----
#ifdef NATIVECC_LINK
static const u32 VM_LO = 0x03000000, VM_HI = 0x3FFF0000;  // LINK: more address space, above CVTRES's image
#else
static const u32 VM_LO = 0x01000000, VM_HI = 0x0FFF0000;
#endif
#ifdef NATIVECC_LINK
// Fresh zero pages, whatever was there before (also undoes a file mapping).
static void fresh_pages(u32 base, u32 size) {
    if (mmap(g_arena + base, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON | MAP_FIXED | MAP_NORESERVE, -1, 0) == MAP_FAILED)
        rt_fatal("could not map %u bytes at %08x", size, base);
}
#endif /* NATIVECC_LINK */
static std::map<u32, u32> g_regions;  // base -> size
static bool region_free(u32 base, u32 size) {
    if (base < VM_LO || base + size > VM_HI || base + size < base) return false;
    auto it = g_regions.upper_bound(base);
    if (it != g_regions.end() && it->first < base + size) return false;
    if (it != g_regions.begin()) { --it; if (it->first + it->second > base) return false; }
    return true;
}
static u32 region_containing(u32 addr) {
    auto it = g_regions.upper_bound(addr);
    if (it == g_regions.begin()) return 0;
    --it;
    return addr < it->first + it->second ? it->first : 0;
}
static u32 region_new(u32 want, u32 size) {
    size = (size + 0xffff) & ~0xffffu;
    if (want) {
        want &= ~0xffffu;
        if (!region_free(want, size)) return 0;
    } else {
        want = VM_LO;
        for (auto& r : g_regions) {
            if (r.first >= want + size) break;
            if (r.first + r.second > want) want = (r.first + r.second + 0xffff) & ~0xffffu;
        }
        if (!region_free(want, size)) return 0;
    }
    g_regions[want] = size;
#ifndef NATIVECC_LINK
    memset(g_arena + want, 0, size);
#else /* NATIVECC_LINK */
    fresh_pages(want, size);
#endif /* NATIVECC_LINK */
    return want;
}
WFN(k_virtualalloc, "VirtualAlloc", 4) {
    u32 addr = a[0], size = a[1], type = a[2];
    if (addr && region_containing(addr)) {
        // commit inside an existing reservation: the memory is already there
        set_last(0);
        return addr & ~0xfffu;
    }
    if (!(type & 0x2000) && !(type & 0x1000)) { set_last(87); return 0; }
    u32 b = region_new(addr, size);
    if (!b) { set_last(487); return 0; }
    return b;
}
WFN(k_virtualfree, "VirtualFree", 3) {
    u32 addr = a[0], size = a[1], type = a[2];
    if (type & 0x8000) {  // MEM_RELEASE
        auto it = g_regions.find(addr);
        if (it == g_regions.end()) { set_last(487); return 0; }
#ifndef NATIVECC_LINK
        memset(g_arena + it->first, 0, it->second);
#else /* NATIVECC_LINK */
        fresh_pages(it->first, it->second);
#endif /* NATIVECC_LINK */
        g_regions.erase(it);
        return 1;
    }
    if (type & 0x4000) {  // MEM_DECOMMIT: a later commit sees zeros
        if (!region_containing(addr)) { set_last(487); return 0; }
        u32 lo = addr & ~0xfffu, hi = (addr + size + 0xfff) & ~0xfffu;
        memset(g_arena + lo, 0, hi - lo);
        return 1;
    }
    return 0;
}
WFN(k_virtualprotect, "VirtualProtect", 4) {
    if (a[3]) W4(a[3]) = 4;  // PAGE_READWRITE
    return 1;
}

#ifndef NATIVECC_LINK
// ---- File mappings (copies: the arena is the only memory the program can see) ----
#else /* NATIVECC_LINK */
// ---- File mappings: the file's own pages, mapped into the arena, so every view, read and
// write of a file sees the same bytes, as on Windows ----
#endif /* NATIVECC_LINK */
struct Mapping { int host; u32 protect, size; };
#ifndef NATIVECC_LINK
struct View { u32 base, size, off; int host; bool writable; };
#else /* NATIVECC_LINK */
struct View { u32 base, size; };
#endif /* NATIVECC_LINK */
static std::map<u32, Mapping> g_maps;
static std::map<u32, View> g_views;
static u32 g_next_map = 0x80000100;
WFN(k_createmapping, "CreateFileMappingA", 6) {
#ifndef NATIVECC_LINK
    int h = a[0] == 0xffffffffu ? -1 : handle_host(a[0]);
#else /* NATIVECC_LINK */
    if (a[0] == 0xffffffffu) rt_fatal("CreateFileMapping without a file is not supported");
    if (a[3] || a[5]) rt_fatal("CreateFileMapping: a size over 4 GB or a name is not supported");
    int h = handle_host(a[0]);
    struct stat st;
    if (h < 0 || fstat(h, &st)) { set_last(6); return 0; }
#endif /* NATIVECC_LINK */
    u32 size = a[4];
#ifndef NATIVECC_LINK
    if (h >= 0 && !size) { struct stat st; fstat(h, &st); size = (u32)st.st_size; }
#else /* NATIVECC_LINK */
    if (!size) size = (u32)st.st_size;
    if (!size) { set_last(1006); return 0; }  // ERROR_FILE_INVALID: an empty file
    if (size > st.st_size) {
        if (a[2] != 4) { set_last(8); return 0; }          // only a writable mapping grows the file
        if (ftruncate(h, size)) { set_last(112); return 0; }
    }
    int d = dup(h);  // a mapping outlives its file handle
    if (d < 0) { set_last(4); return 0; }
#endif /* NATIVECC_LINK */
    u32 id = g_next_map;
    g_next_map += 4;
#ifndef NATIVECC_LINK
    g_maps[id] = {h, a[2], size};
#else /* NATIVECC_LINK */
    g_maps[id] = {d, a[2], size};
#endif /* NATIVECC_LINK */
    set_last(0);
    return id;
}
#ifdef NATIVECC_LINK
bool mapping_close(u32 id) {
    auto it = g_maps.find(id);
    if (it == g_maps.end()) return false;
    close(it->second.host);  // views stay valid
    g_maps.erase(it);
    return true;
}
#endif /* NATIVECC_LINK */
WFN(k_mapview, "MapViewOfFileEx", 6) {
    auto it = g_maps.find(a[0]);
    if (it == g_maps.end()) { set_last(6); return 0; }
#ifndef NATIVECC_LINK
    u32 off = a[2], n = a[3] ? a[3] : it->second.size - off;
    u32 b = region_new(a[4], n ? n : 1);
#else /* NATIVECC_LINK */
    if (a[2] || (a[3] & 0xffff)) { set_last(1132); return 0; }  // ERROR_MAPPED_ALIGNMENT
    const Mapping& m = it->second;
    u32 off = a[3];
    if (off >= m.size) { set_last(5); return 0; }
    u32 n = a[4] ? a[4] : m.size - off;
    if (n > m.size - off) { set_last(5); return 0; }
    u32 want = a[5];
    if (want & 0xffff) { set_last(1132); return 0; }
    u32 b = region_new(want, n);
#endif /* NATIVECC_LINK */
    if (!b) { set_last(487); return 0; }
#ifndef NATIVECC_LINK
    if (it->second.host >= 0) {
        ssize_t got = pread(it->second.host, g_arena + b, n, off);
        if (got < 0) { set_last(5); return 0; }
#else /* NATIVECC_LINK */
    u32 access = a[1];
    int prot = PROT_READ, flags = MAP_SHARED;
    if (access == 1) { prot |= PROT_WRITE; flags = MAP_PRIVATE; }        // FILE_MAP_COPY
    else if (access & 2) {                                               // FILE_MAP_WRITE
        if (m.protect != 4) { set_last(5); g_regions.erase(b); return 0; }
        prot |= PROT_WRITE;
#endif /* NATIVECC_LINK */
    }
#ifndef NATIVECC_LINK
    bool writable = (a[1] & 2) && (it->second.protect & 4);
    g_views[b] = {b, n, off, it->second.host, writable};
#else /* NATIVECC_LINK */
    if (mmap(g_arena + b, n, prot, flags | MAP_FIXED, m.host, off) == MAP_FAILED) rt_fatal("could not map a file view (%s)", strerror(errno));
    g_views[b] = {b, n};
    set_last(0);
#endif /* NATIVECC_LINK */
    return b;
}
WFN(k_unmapview, "UnmapViewOfFile", 1) {
    auto it = g_views.find(a[0]);
#ifndef NATIVECC_LINK
    if (it == g_views.end()) return 0;
    const View& v = it->second;
    if (v.writable && v.host >= 0) pwrite(v.host, g_arena + v.base, v.size, v.off);
    auto r = g_regions.find(v.base);
    if (r != g_regions.end()) { memset(g_arena + r->first, 0, r->second); g_regions.erase(r); }
#else /* NATIVECC_LINK */
    if (it == g_views.end()) { set_last(487); return 0; }
    auto r = g_regions.find(it->second.base);
    if (r != g_regions.end()) { fresh_pages(r->first, r->second); g_regions.erase(r); }
#endif /* NATIVECC_LINK */
    g_views.erase(it);
    return 1;
}

#ifdef NATIVECC_LINK
// ---- More file calls (LINK) ----
WFN(k_setend, "SetEndOfFile", 1) {
    int h = handle_host(a[0]);
    off_t at = lseek(h, 0, SEEK_CUR);
    if (at < 0 || ftruncate(h, at)) { set_last(5); return 0; }
    return 1;
}
WFN(k_deletefile, "DeleteFileA", 1) {
    if (unlink(host_path(S(a[0])).c_str())) { set_last(errno == ENOENT ? 2 : 5); return 0; }
    return 1;
}
WFN(k_diskfree, "GetDiskFreeSpaceA", 5) {
    // plenty, in 4 KB clusters: 1 GB (a real Windows 95 would report 2 GB at most)
    if (a[1]) W4(a[1]) = 8;
    if (a[2]) W4(a[2]) = 512;
    if (a[3]) W4(a[3]) = 262144;
    if (a[4]) W4(a[4]) = 524288;
    return 1;
}
// FindFirstFile: one exact name, or "*"/"?" patterns in the last part of the path (names sorted)
struct Find { std::vector<std::string> names; size_t next; std::string dir; };
static std::map<u32, Find> g_finds;
static u32 g_next_find = 0xa0000100;
static bool wild(const char* p, const char* s) {
    if (!*p) return !*s;
    if (*p == '*') { for (;; s++) { if (wild(p + 1, s)) return true; if (!*s) return false; } }
    return *s && (*p == '?' || tolower((u8)*p) == tolower((u8)*s)) && wild(p + 1, s + 1);
}
static bool find_fill(Find& f, u32 out) {
    for (; f.next < f.names.size(); ) {
        std::string name = f.names[f.next++];
        struct stat st;
        if (stat((f.dir + name).c_str(), &st)) continue;
        memset(S(out), 0, 320);
        W4(out) = S_ISDIR(st.st_mode) ? 0x10 : 0x20;
        u64 w = to_filetime(st.st_mtimespec);
        for (int i = 0; i < 3; i++) memcpy(S(out + 4 + 8 * i), &w, 8);
        W4(out + 28) = (u32)((u64)st.st_size >> 32), W4(out + 32) = (u32)st.st_size;
        snprintf(S(out + 44), 260, "%s", name.c_str());
        return true;
    }
    return false;
}
WFN(k_findfirst, "FindFirstFileA", 2) {
    std::string p = host_path(S(a[0]));
    size_t sl = p.rfind('/');
    Find f{{}, 0, sl == std::string::npos ? "" : p.substr(0, sl + 1)};
    std::string pat = sl == std::string::npos ? p : p.substr(sl + 1);
    DIR* d = opendir(f.dir.empty() ? "." : f.dir.c_str());
    if (!d) { set_last(3); return 0xffffffffu; }
    while (struct dirent* e = readdir(d)) if (wild(pat == "*.*" ? "*" : pat.c_str(), e->d_name)) f.names.push_back(e->d_name);
    closedir(d);
    std::sort(f.names.begin(), f.names.end());
    if (!find_fill(f, a[1])) { set_last(2); return 0xffffffffu; }
    u32 id = g_next_find;
    g_next_find += 4;
    g_finds[id] = f;
    return id;
}
WFN(k_findnext, "FindNextFileA", 2) {
    auto it = g_finds.find(a[0]);
    if (it == g_finds.end()) { set_last(6); return 0; }
    if (!find_fill(it->second, a[1])) { set_last(18); return 0; }
    return 1;
}
WFN(k_findclose, "FindClose", 1) { return g_finds.erase(a[0]) ? 1 : 0; }

#endif /* NATIVECC_LINK */
// ---- System ----
WFN(k_getversion, "GetVersion", 0) { return 0x23f00206; }  // what the CrossOver bottle (Windows 10 template) reports
WFN(k_getsysteminfo, "GetSystemInfo", 1) {
    u32 p = a[0];
    memset(S(p), 0, 36);
    W4(p + 4) = 4096;
    W4(p + 8) = 0x10000;
    W4(p + 12) = 0x7ffeffff;
    W4(p + 16) = 1;
    W4(p + 20) = 1;
    W4(p + 24) = 586;
    W4(p + 28) = 0x10000;
    W2(p + 32) = 5;
    return 0;
}
WFN(k_getlasterror, "GetLastError", 0) { return g_last_error; }
WFN(k_formatmessage, "FormatMessageA", 7) {
    std::string s = "Error " + std::to_string(a[2]) + "\r\n";
    if (a[0] & 0x100) { W4(a[4]) = arena_str(s); return (u32)s.size(); }
    if (s.size() + 1 > a[5]) return 0;
    memcpy(S(a[4]), s.c_str(), s.size() + 1);
    return (u32)s.size();
}
WFN(k_gettickcount, "GetTickCount", 0) {
    struct timeval tv;
    gettimeofday(&tv, nullptr);
    return (u32)((u64)tv.tv_sec * 1000 + tv.tv_usec / 1000);
}
WFN(k_sleep, "Sleep", 1) { if (a[0]) usleep(a[0] * 1000); return 0; }
WFN(k_exitprocess, "ExitProcess", 1) { win_exit((int)a[0]); }
WFN(k_exitthread, "ExitThread", 1) { rt_fatal("ExitThread called (threads are not supported)"); }
WFN(k_sethandlecount, "SetHandleCount", 1) { return a[0]; }
WFN(k_setctrlhandler, "SetConsoleCtrlHandler", 2) { return 1; }
WFN(k_consoleinfo, "GetConsoleScreenBufferInfo", 2) { set_last(6); return 0; }
static u32 g_next_sem = 0x90000100;
WFN(k_createsem, "CreateSemaphoreA", 4) { u32 h = g_next_sem; g_next_sem += 4; return h; }
WFN(k_releasesem, "ReleaseSemaphore", 3) { if (a[2]) W4(a[2]) = 0; return 1; }
WFN(k_wait, "WaitForSingleObject", 2) { return 0; }
#ifdef NATIVECC_LINK

WFN(k_getcurproc, "GetCurrentProcess", 0) { return 0xffffffffu; }
WFN(k_cmdline, "GetCommandLineA", 0) {
    // the command line LINK reads itself: arguments with spaces are quoted
    static u32 p;
    if (!p) {
        extern u32 g_argc, g_argv;
        std::string s;
        for (u32 i = 0; i < g_argc; i++) {
            std::string v = S(W4(g_argv + 4 * i));
            if (i) s += ' ';
            s += v.find_first_of(" \t") != std::string::npos && v[0] != '"' ? "\"" + v + "\"" : v;
        }
        p = arena_str(s);
    }
    return p;
}

// ---- DLLs LINK looks up by name. Anything else stops with an error. ----
// LoadStringA: the message texts in LINK's own string table (its resource section).
static u32 res_find(u32 base, u32 dir, u32 id) {  // offset of entry `id` (0xffffffff: the first one), 0 if absent
    u32 p = base + dir, named = W2(p + 12), ids = W2(p + 14);
    for (u32 i = 0; i < ids; i++) {
        u32 e = p + 16 + 8 * (named + i);
        if (id == 0xffffffffu || W4(e) == id) return W4(e + 4);
    }
    return 0;
}
WFN(k_loadstring, "LoadStringA", 4) {
    u32 img = a[0] ? a[0] : 0x400000, id = a[1], pe = img + W4(img + 0x3c), rva = W4(pe + 136);
    if (!rva || (int)a[3] <= 0) return 0;
    u32 base = img + rva, t = res_find(base, 0, 6);
    if (!t) return 0;
    u32 n = res_find(base, t & 0x7fffffff, (id >> 4) + 1);
    if (!n) return 0;
    u32 l = res_find(base, n & 0x7fffffff, 0xffffffffu);
    if (!l) return 0;
    u32 p = img + W4(base + l);
    for (u32 i = id & 15; i; i--) p += 2 + 2 * W2(p);
    u32 len = W2(p), k = 0;
    for (; k < len && k + 1 < a[3]; k++) {
        u16 ch = W2(p + 2 + 2 * k);
        if (ch > 0xff) rt_fatal("LoadStringA: string %u is not Latin-1", id);
        W1(a[2] + k) = (u8)ch;
    }
    W1(a[2] + k) = 0;
    return k;
}
static const u32 H_KERNEL = 0xb0000100, H_USER = 0xb0000200;
static bool same_name(const char* x, const char* y) { return !strcasecmp(x, y); }
WFN(k_getmodule, "GetModuleHandleA", 1) {
    if (!a[0]) return 0x400000;
    if (same_name(S(a[0]), "KERNEL32.DLL")) return H_KERNEL;
    rt_fatal("GetModuleHandleA(\"%s\") is not supported", S(a[0]));
}
WFN(k_loadlib, "LoadLibraryA", 1) {
    if (same_name(S(a[0]), "USER32.DLL")) return H_USER;
    rt_fatal("LoadLibraryA(\"%s\") is not supported (/BIND and /REBASE need it)", S(a[0]));
}
WFN(k_freelib, "FreeLibrary", 1) { return 1; }
WFN(k_getproc, "GetProcAddress", 2) {
    const char* n = S(a[1]);
    if (a[0] == H_USER && !strcmp(n, "LoadStringA")) return win_bind("", n);
    if (a[0] == H_KERNEL && !strcmp(n, "IsTNT")) { set_last(127); return 0; }  // only in Phar Lap TNT's kernel32
    // Only trims memory before a restart; without it LINK skips the call (as on Windows 95, inferred).
    if (a[0] == H_KERNEL && !strcmp(n, "SetProcessWorkingSetSize")) { set_last(127); return 0; }
    rt_fatal("GetProcAddress(\"%s\") is not supported", n);
}
#endif /* NATIVECC_LINK */
