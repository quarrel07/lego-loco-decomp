// obj81_0045c3c0: object 81 of the game code, functions 0045c3c0..0045ce10; where it starts: likely (config/files.tsv)
#include "decomp/decomp.h"

// 0045c3c0: one game step (run when the step timer 0045c520 has set 00485444,
// which this clears). Stores the time in 004A99B4 (C runtime time(), 00466af0),
// updates the network session (004FD3AC, when there is one) and 004A9910;
// then, unless the display mode (004851F4) is 1, 2 or 10: in modes 3 and 9 the
// object group at 004A98B0 (four slots from 004A98B8, used when its 16-bit
// count at 004A98B4 is nonzero) is updated through 0044e020, its slots
// switched to state 2 before that when the flag 004FF11C is set, and to 0 after
// (clearing the flag), while 004FF124 is 1; then the world objects update
// (004FD220, 004854C8, 004AA5B8, and in modes 3 and 9 also 004852A0, 004A9EF0,
// 004A9990, 00485448), and the screen updates are flushed (004AAD08).
// Sets each train of the game's group (four slots from 004A98B8) to `state` (0044d740).
static void Trains_SetAllStates(u32 state) {
    P<u32> slot(0x004a98b8u);
    for (int n = 4; n != 0; n--, slot++) {
        if (*slot) call_this(0x0044d740, *slot, state);
    }
}
// (A comparison helper: the original tests each mode as a separate true/false.)
static bool Mode_Is(s32 mode, s32 m) { return mode == m; }
static void Game_Step() {
    G<u8>(0x00485444) = 0;
    rt_call(0x00466af0, 0x004a99b4u);  // time(&g_now)
    if (G<u32>(0x004fd3ac)) call_this(0x0043f0c0, G<u32>(0x004fd3ac));
    call_this(0x00448120, 0x004a9910u);
    s32 mode = G<s32>(0x004851f4);
    if (mode > 0 && (mode <= 2 || mode == 10)) return;
    if (Mode_Is(mode, 3) || Mode_Is(mode, 9)) {
        if (G<u8>(0x004ff124) == 1) {
            if (G<u8>(0x004ff11c) == 1 && G<u16>(0x004a98b4) > 0) Trains_SetAllStates(2);
            call_this(0x0044e020, 0x004a98b0u);
            G<u8>(0x004ff11c) = 0;
            if (G<u16>(0x004a98b4) > 0) Trains_SetAllStates(0);
        } else {
            call_this(0x0044e020, 0x004a98b0u);
        }
    }
    call_this(0x00423d70, 0x004fd220u);
    call_this(0x00410840, 0x004854c8u);
    call_this(0x004497a0, 0x004aa5b8u);
    mode = G<s32>(0x004851f4);
    if (Mode_Is(mode, 3) || Mode_Is(mode, 9)) {
        call_this(0x0042d1a0, 0x004852a0u);
        call_this(0x00459da0, 0x004a9ef0u);
        call_this(0x0041dd40, 0x004a9990u);
        call_this(0x00434720, 0x00485448u);
    }
    call_this(0x00456150, 0x004aad08u, 0u);
}
DECOMP_CDECL(0x0045c3c0, Game_Step);

// 0045c520: the multimedia timer callback (timeSetEvent, every 28 ms): tells
// the main loop it's time for the next game step.
static void GameStepTimer(u32 /*id*/, u32 /*msg*/, u32 /*user*/, u32 /*dw1*/, u32 /*dw2*/) { G<u8>(0x00485444) = 1; }
DECOMP_STDCALL(0x0045c520, GameStepTimer);

// 0045c530 ... 0045c770: start-up stubs, one per global object (C++ static
// construction): run the object's constructor on it, then register its destructor
// (the 10-byte stub 20h after, which is not written here) with atexit (00468170).
static void Init_Global_4a9910() {
    call_this(0x00448040, 0x004a9910u);
    rt_call(0x00468170, 0x0045c550u);
}
DECOMP_CDECL(0x0045c530, Init_Global_4a9910);

// 0045c550: exit stub for the global at 004a9910: runs its cleanup (00448080).
static void Exit_Global_004a9910() {
    call_this(0x00448080, 0x004a9910u);
}
DECOMP_CDECL(0x0045c550, Exit_Global_004a9910);

// 0045c560: start-up stub for the global at 4855e8.
static void Init_Global_4855e8() {
    call_this(0x00445f70, 0x004855e8u);
    rt_call(0x00468170, 0x0045c580u);
}
DECOMP_CDECL(0x0045c560, Init_Global_4855e8);

// 0045c580: exit stub for the global at 004855e8: runs its cleanup (00445fe0).
static void Exit_Global_004855e8() {
    call_this(0x00445fe0, 0x004855e8u);
}
DECOMP_CDECL(0x0045c580, Exit_Global_004855e8);

// 0045c590: start-up stub for the global at 4a98b0.
static void Init_Global_4a98b0() {
    call_this(0x0044d800, 0x004a98b0u);
    rt_call(0x00468170, 0x0045c5b0u);
}
DECOMP_CDECL(0x0045c590, Init_Global_4a98b0);

// 0045c5b0: exit stub for the global at 004a98b0: runs its cleanup (0044d860).
static void Exit_Global_004a98b0() {
    call_this(0x0044d860, 0x004a98b0u);
}
DECOMP_CDECL(0x0045c5b0, Exit_Global_004a98b0);

// 0045c5c0: start-up stub for the global at 4854c8.
static void Init_Global_4854c8() {
    call_this(0x00410510, 0x004854c8u);
    rt_call(0x00468170, 0x0045c5e0u);
}
DECOMP_CDECL(0x0045c5c0, Init_Global_4854c8);

// 0045c5e0: exit stub for the global at 004854c8: runs its cleanup (00410680).
static void Exit_Global_004854c8() {
    call_this(0x00410680, 0x004854c8u);
}
DECOMP_CDECL(0x0045c5e0, Exit_Global_004854c8);

// 0045c5f0: start-up stub for the global at 485448.
static void Init_Global_485448() {
    call_this(0x00434500, 0x00485448u);
    rt_call(0x00468170, 0x0045c610u);
}
DECOMP_CDECL(0x0045c5f0, Init_Global_485448);

// 0045c610: exit stub for the global at 00485448: runs its cleanup (004345f0).
static void Exit_Global_00485448() {
    call_this(0x004345f0, 0x00485448u);
}
DECOMP_CDECL(0x0045c610, Exit_Global_00485448);

// 0045c620: start-up stub for the global at 4a9990.
static void Init_Global_4a9990() {
    call_this(0x0041d250, 0x004a9990u);
    rt_call(0x00468170, 0x0045c640u);
}
DECOMP_CDECL(0x0045c620, Init_Global_4a9990);

// 0045c640: exit stub for the global at 004a9990: runs its cleanup (0041d2d0).
static void Exit_Global_004a9990() {
    call_this(0x0041d2d0, 0x004a9990u);
}
DECOMP_CDECL(0x0045c640, Exit_Global_004a9990);

// 0045c650: start-up stub for the global at 4a99b0.
static void Init_Global_4a99b0() {
    call_this(0x0041f480, 0x004a99b0u);
    rt_call(0x00468170, 0x0045c670u);
}
DECOMP_CDECL(0x0045c650, Init_Global_4a99b0);

// 0045c670: exit stub for the global at 004a99b0: runs its cleanup (0041f4d0).
static void Exit_Global_004a99b0() {
    call_this(0x0041f4d0, 0x004a99b0u);
}
DECOMP_CDECL(0x0045c670, Exit_Global_004a99b0);

// 0045c680: start-up stub for the global at 4fd220.
static void Init_Global_4fd220() {
    call_this(0x004238c0, 0x004fd220u);
    rt_call(0x00468170, 0x0045c6a0u);
}
DECOMP_CDECL(0x0045c680, Init_Global_4fd220);

// 0045c6a0: exit stub for the global at 004fd220: runs its cleanup (004239e0).
static void Exit_Global_004fd220() {
    call_this(0x004239e0, 0x004fd220u);
}
DECOMP_CDECL(0x0045c6a0, Exit_Global_004fd220);

// 0045c6b0: start-up stub for the global at 4aa5b8.
static void Init_Global_4aa5b8() {
    call_this(0x00449430, 0x004aa5b8u);
    rt_call(0x00468170, 0x0045c6d0u);
}
DECOMP_CDECL(0x0045c6b0, Init_Global_4aa5b8);

// 0045c6d0: exit stub for the global at 004aa5b8: runs its cleanup (004494e0).
static void Exit_Global_004aa5b8() {
    call_this(0x004494e0, 0x004aa5b8u);
}
DECOMP_CDECL(0x0045c6d0, Exit_Global_004aa5b8);

// 0045c6e0: start-up stub for the global at 4a9ef0.
static void Init_Global_4a9ef0() {
    call_this(0x004589b0, 0x004a9ef0u);
    rt_call(0x00468170, 0x0045c700u);
}
DECOMP_CDECL(0x0045c6e0, Init_Global_4a9ef0);

// 0045c700: exit stub for the global at 004a9ef0: runs its cleanup (00458b00).
static void Exit_Global_004a9ef0() {
    call_this(0x00458b00, 0x004a9ef0u);
}
DECOMP_CDECL(0x0045c700, Exit_Global_004a9ef0);

// 0045c710: start-up stub for the global at 4852a0.
static void Init_Global_4852a0() {
    call_this(0x0042cce0, 0x004852a0u);
    rt_call(0x00468170, 0x0045c730u);
}
DECOMP_CDECL(0x0045c710, Init_Global_4852a0);

// 0045c730: exit stub for the global at 004852a0: runs its cleanup (0042cd80).
static void Exit_Global_004852a0() {
    call_this(0x0042cd80, 0x004852a0u);
}
DECOMP_CDECL(0x0045c730, Exit_Global_004852a0);

// 0045c740: start-up stub for the global at 4aad08.
static void Init_Global_4aad08() {
    call_this(0x00454cf0, 0x004aad08u);
    rt_call(0x00468170, 0x0045c760u);
}
DECOMP_CDECL(0x0045c740, Init_Global_4aad08);

// 0045c760: exit stub for the global at 004aad08: runs its cleanup (00454dd0).
static void Exit_Global_004aad08() {
    call_this(0x00454dd0, 0x004aad08u);
}
DECOMP_CDECL(0x0045c760, Exit_Global_004aad08);

// 0045c770: start-up stub for the global at 4a9ad0.
static void Init_Global_4a9ad0() {
    call_this(0x00461610, 0x004a9ad0u);
    rt_call(0x00468170, 0x0045c790u);
}
DECOMP_CDECL(0x0045c770, Init_Global_4a9ad0);

// 0045c790: exit stub for the global at 004a9ad0: runs its cleanup (00461690).
static void Exit_Global_004a9ad0() {
    call_this(0x00461690, 0x004a9ad0u);
}
DECOMP_CDECL(0x0045c790, Exit_Global_004a9ad0);

// 0045c7a0: squared distance between points dist_a and dist_b (passed by value), with 32-bit wraparound.
static s32 DistanceSquared(Point dist_a, Point dist_b) {
    u32 dy = (u32)dist_a.y - (u32)dist_b.y, dx = (u32)dist_a.x - (u32)dist_b.x;
    return (s32)(dy * dy + dx * dx);
}
DECOMP_CDECL(0x0045c7a0, DistanceSquared);

// 0045c7c0: is the point sp on the line through sa and sb (points by value) with sp.x
// between sa.x and sb.x? (cross product zero, 32-bit wraparound)
static bool PointOnSegment(Point sp, Point sa, Point sb) {
    s32 lo = sa.x;
    if (sa.x >= sb.x) lo = sb.x;
    if (sp.x >= lo) {
        s32 hi = sa.x;
        if (sa.x <= sb.x) hi = sb.x;
        if (sp.x <= hi) {
            return (sb.x - sa.x) * sp.y == ((sb.y - sa.y) * sp.x + sb.x * sa.y) - sb.y * sa.x ? true : false;
        }
    }
    return false;
}
DECOMP_CDECL(0x0045c7c0, PointOnSegment);

// 0045c820: reads a 32-bit value through a pointer.
static u32 ReadU32(P<u32> p) { return *p; }
DECOMP_CDECL(0x0045c820, ReadU32);

// ---- Graphics data ----

// 0045c830: decodes Huffman-compressed bytes. The source holds the output
// length, the root node, a 1024-entry node table (16-bit; values below 100h are
// output bytes, others are node indices whose two children sit at 2n and
// 2n + 1), then the bit stream, read 32 bits at a time from the low bit up.
// Writes the length to *length_out and returns the source.
// The original is hand-written inline assembly (lodsd, sar/adc), so this build uses __asm;
// other compilers get the plain C form.
static u32 Huffman_Decode(u32 src, u32 dst, u32 length_out) {
#ifndef __clang__
    u32 root, count;
    __asm {
        mov esi, src
        mov edx, dst
        cld
        lodsd
        mov count, eax
        lodsd
        mov root, eax
        mov edi, esi
        add esi, 0x800
        mov ecx, 0x20
        mov eax, [esi]
        add esi, 4
        dec edx
    next:
        mov ebx, root
        inc edx
    walk:
        cmp ebx, 0x100
        jl done
        sar eax, 1
        adc ebx, ebx
        lea ebx, [ebx+ebx]
        dec ecx
        mov bx, word ptr [edi+ebx]
        jnz walk
        mov ecx, 0x20
        mov eax, [esi]
        add esi, 4
        jmp walk
    done:
        dec count
        mov byte ptr [edx], bl
        jnz next
    }
#else
    P<u32> sp(src);
    P<u8> dp(dst);
    u32 count = sp[0], root = sp[1];
    u32 tree = src + 8;
    P<u32> stream(tree + 0x800);
    u32 bits = *stream++;
    int left = 32;
    do {
        u32 node = root;
        while ((s32)node >= 0x100) {
            u32 off = (node * 2 + (bits & 1)) * 2;
            bits = (u32)((s32)bits >> 1);
            node = (off & 0xffff0000u) | *P<u16>(tree + off);
            if (--left == 0) {
                left = 32;
                bits = *stream++;
            }
        }
        *dp++ = (u8)node;
    } while (--count != 0);
#endif
    *P<u32>(length_out) = *P<u32>(src);
    return src;
}
DECOMP_CDECL(0x0045c830, Huffman_Decode);

// 0045c8a0: makes the thumbnail palette object (0042a110, 20h bytes) in 004FF110 and loads
// "<dir 004FF114>\smisc\thumbpal.bmp" into it (0042ab10). True if it was made.
static bool ThumbPalette_Load() {
    StackBuf path(0x104);
    G<u32>(0x004ff110) = new_object(0x20, 0x0042a110);
    str_copy(path.a, 0x004ff114u);
    rt_call(0x00466d60, path.a, 0x00481178u, 0x004a99c8u);
    call_this(0x0042ab10, G<u32>(0x004ff110), path.a, 1u, 0u, 0u);
    return G<u32>(0x004ff110) != 0 ? true : false;
}
DECOMP_CDECL(0x0045c8a0, ThumbPalette_Load);

// 0045c970: releases (slot 8) the six objects held in 004FF0FC, 004FF100, 004FF104, 004FF108,
// 004FF10C and 004FF0F8 and deletes the one in 004FF110, clearing each global.
static void Sound_ReleaseObjects() {
    if (G<u32>(0x004ff0fc) != 0) {
        call_iface(G<u32>(0x004ff0fc), 8);
        G<u32>(0x004ff0fc) = 0;
    }
    if (G<u32>(0x004ff100) != 0) {
        call_iface(G<u32>(0x004ff100), 8);
        G<u32>(0x004ff100) = 0;
    }
    if (G<u32>(0x004ff104) != 0) {
        call_iface(G<u32>(0x004ff104), 8);
        G<u32>(0x004ff104) = 0;
    }
    if (G<u32>(0x004ff108) != 0) {
        call_iface(G<u32>(0x004ff108), 8);
        G<u32>(0x004ff108) = 0;
    }
    if (G<u32>(0x004ff10c) != 0) {
        call_iface(G<u32>(0x004ff10c), 8);
        G<u32>(0x004ff10c) = 0;
    }
    if (G<u32>(0x004ff0f8) != 0) {
        call_iface(G<u32>(0x004ff0f8), 8);
        G<u32>(0x004ff0f8) = 0;
    }
    if (G<u32>(0x004ff110) != 0) {
        call_virtual(G<u32>(0x004ff110), 0, 1u);
        G<u32>(0x004ff110) = 0;
    }
}
DECOMP_CDECL(0x0045c970, Sound_ReleaseObjects);

// STAND-IN FUNCTION StandIn_0045ca10_fold: INFERRED, made up (INFERRED.md, "Functions that the linker merged"). LINK keeps one of
// several identical functions, and which one depends on the size, the number of references and the place of every
// function in the link, dropped ones included. One of a set of 12 dropped functions.
// Known: nothing but the set's result. This one: 112 bytes with 2 references to a variable, in front of 0045ca10.
#ifndef __clang__  // context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_0045ca10_fold(u32 *p) { G<u32>(0x004fd378) = 1; G<u32>(0x004fd37c) = 2; p[1] = 1; p[2] = 2; p[3] = 3; p[4] = 4; p[5] = 5; p[6] = 6; p[7] = 7; p[8] = 8; p[9] = 9; p[10] = 10; p[11] = 11; p[12] = 12; }
#endif

// 0045ca10: clears the fields at +0, +4 and +0Ch. Returns `this`.
static P<u32> Ctor_Clear3(P<u32> self) {
    self[0] = 0;
    self[1] = 0;
    self[3] = 0;
    return self;
}
DECOMP_THISCALL(0x0045ca10, Ctor_Clear3);

struct ResDirEntry {  // one entry of the resource file's directory (as 0045caa0 builds it)
    u32 name;           // malloc'd copy of the name
    u32 size;           // +4
    u32 offset;         // +8
    P<ResDirEntry> next; // +0Ch
};
struct ResDirFile {
    u32 fp;             // a FILE
    P<ResDirEntry> entries; // +4: first entry
    u32 x8;
    u32 path;           // +0Ch: malloc'd copy of the data file's path
};

// 0045ca20: closes the resource file: closes the FILE, frees every directory entry (its name, then
// the entry) and the kept path.
// DECOMP_PLAIN
static void ResFile_Close(P<ResDirFile> self) {
    if (self->fp != 0) {
        rt_call(0x004681d0, self->fp);
        self->fp = 0;
    }
    P<ResDirEntry> next = self->entries;
    self->x8 = 0;
    P<ResDirFile> other = self;
    while (next != 0) {
        next = self->entries->next;
        if (other->entries->name != 0) {
            rt_call(0x00466c70, other->entries->name);
            self->entries->name = 0;
        }
        rt_call(0x00465cd0, self->entries);
        self->entries = next;
    }
    self->entries = 0u;
    if (self->path != 0) {
        rt_call(0x00466c70, self->path);
        self->path = 0;
    }
}
DECOMP_THISCALL(0x0045ca20, ResFile_Close);

// DROPPED (STAND-IN): a function the original's linker dropped stood between 0045ca20
// and 0045caa0. Evidence: LIBCMT's members stand in the exe in the order LINK loaded them: fclose.obj (004681d0),
// fflush.obj (00468280), fopen.obj (00468440), crt0dat.obj (004684a0), fread.obj (00468610), where the game's
// first uses come; no game code calls fflush or anything of crt0dat.obj, and 0045caa0 alone would list fread
// before fopen. The import names agree (crt0dat's TerminateProcess and GetCurrentProcess, commit.obj's
// FlushFileBuffers). INFERRED: which name of crt0dat.obj (exit here), one function or several, what it did.
// The library's zero-filled data shows two more calls of dropped code in the whole link: 40 bytes stand between
// mbctype.obj's and stdargv.obj's that no surviving code brings. They are asctime.obj's 26-byte text buffer and
// _sftbuf.obj's two buffer pointers: `ctime` was called (it brings asctime.obj), and one of printf, fprintf,
// vprintf, vfprintf, puts, fputs (each brings _sftbuf.obj), by code that stood after the first use of
// _splitpath (00427370's file) in link order. No other single name or pair of the library's names gives the 40
// bytes there (searched: every name of LIBCMT, LIBCIMT and OLDNAMES). INFERRED: fprintf of the six, that both
// calls stood in this function (a log writer with a time stamp would look like this), and the place.
#ifndef __clang__  // context only (VC5): dropped by the linker, only the names it lists count
extern "C" int fprintf(void *file, const char *format, ...);
extern "C" char *ctime(const long *time);
void Dropped_0045caa0(u32 name, u32 mode) {
    if (name == 0) rt_call(0x004684d0, 1u);
    u32 file = rt_call(0x00468480, name, mode);
    fprintf((void *)file, (const char *)name, ctime((const long *)mode));
    rt_call(0x00468280, file);
}
#endif

struct CFile {  // the C runtime's FILE
    u32 ptr, cnt, base;
    u32 flags;          // +0Ch (10h: end of file)
};
struct ResEntry {  // one entry of the resource file's directory
    u32 name;           // malloc'd copy of the name
    u32 size;           // +4
    u32 offset;         // +8
    u32 next;           // +0Ch
};
struct ResFile {
    u32 fp;             // a FILE
    u32 entries;        // +4: first ResEntry
    u32 x8;
    u32 path;           // +0Ch: malloc'd copy of the data file's path
};

// 0045caa0: opens the resource file `fileName`: closes an open one, reads the directory file
// (the name with its extension replaced by 00481194) into the entry list at +4 (each record:
// name length, name, offset, size), then opens the data file (extension 0048118C) and keeps a
// copy of its path at +0Ch. Returns false without an extension or when a file can't be opened.
static bool ResFile_Open(P<ResFile> self, u32 fileName) {
    if (self->fp != 0) {
        rt_call(0x004681d0, self->fp);
        self->fp = 0;
        self->x8 = 0;
    }
    StackBuf path(400);
    str_copy(path.a, fileName);
    P<u8> ext = path.a + str_len(path.a);
    while (*ext != '.' && ext != path.a) ext--;
    if (ext == path.a) return false;
    ext++;
    rt_call(0x00466d60, ext, 0x00481194u);
    self->fp = rt_call(0x00468480, path.a, 0x00481190u);
    if (self->fp == 0) return false;
    StackBuf sizeb(4), lenb(4), offb(4), name(400);
    while ((P<CFile>(self->fp)->flags & 0x10) == 0) {
        *P<u32>(sizeb.a) = rt_call(0x00468610, lenb.a, 1u, 4u, self->fp);
        if (*P<u32>(sizeb.a) != 0) {
            rt_call(0x00468610, name.a, 1u, *P<u32>(lenb.a), self->fp);
            rt_call(0x00468610, offb.a, 1u, 4u, self->fp);
            rt_call(0x00468610, sizeb.a, 1u, 4u, self->fp);
            P<ResEntry> e = P<ResEntry>(rt_call(0x00465ce0, 0x10u));
            e->name = rt_call(0x004673c0, *P<u32>(lenb.a));
            str_copy(e->name, name.a);
            e->size = *P<u32>(sizeb.a);
            e->offset = *P<u32>(offb.a);
            e->next = 0;
            if (self->entries == 0) {
                self->entries = (u32)e;
            } else {
                P<ResEntry> last = P<ResEntry>(self->entries);
                while (last->next != 0) last = P<ResEntry>(last->next);
                last->next = (u32)e;
            }
        }
    }
    rt_call(0x004681d0, self->fp);
    rt_call(0x00466d60, ext, 0x0048118cu);
    self->fp = rt_call(0x00468480, path.a, 0x00481190u);
    self->path = rt_call(0x004673c0, str_len(path.a) + 1);
    str_copy(self->path, path.a);
    if (self->fp == 0) {  // the store in both arms keeps the branch and `cmp ecx, eax`
        self->x8 = 0;
        return false;
    }
    self->x8 = 0;
    return true;
}
DECOMP_THISCALL(0x0045caa0, ResFile_Open);

// ---- The game's resource file ----

// 0045cd00: loads a named entry from the resource file (open stream at +0,
// directory list at +4: name, compressed flag, size, next). The entries are
// stored back to back, so the offset is the sum of the sizes before it
// (names compared with 00471480). Compressed entries start with their
// unpacked size and are unpacked with 0045c830. Returns a newly allocated
// buffer (allocated with 004673c0, freed with 00466c70) and writes its size, or 0.
static u32 ResourceFile_Load(P<u32> self, u32 name, u32 size_out) {
    u32 file = self[0];
    if (!file) return 0;
    u32 node = self[1], offset = 0;
    while (node && rt_call(0x00471480, *P<u32>(node), name) != 0) {
        offset += *P<u32>(node + 8);
        node = *P<u32>(node + 0xc);
    }
    if (!node) return 0;
    rt_call(0x00468790, self[0], offset, 0u);  // fseek(file, offset, SEEK_SET)
    u32 data = rt_call(0x004673c0, *P<u32>(node + 8));
    if (!data) return 0;
    rt_call(0x00468610, data, 1u, *P<u32>(node + 8), self[0]);  // fread
    if (*P<u32>(node + 4) == 0) {
        *P<u32>(size_out) = *P<u32>(node + 8);
        return data;
    }
    u32 out = rt_call(0x004673c0, rt_call(0x0045c820, data));
    if (!out) {
        rt_call(0x00466c70, data);
        return 0;
    }
    rt_call(0x0045c830, data, out, size_out);
    rt_call(0x00466c70, data);
    return out;
}
DECOMP_THISCALL(0x0045cd00, ResourceFile_Load);

// 0045cdf0: clears +0, +4 and +8, and stores a 16-bit value at +0Ch. Returns `this`.
static P<u32> Ctor_Clear3Word(P<u32> self, u16 value) {
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    *P<u16>(self + 3) = value;
    return self;
}
DECOMP_THISCALL(0x0045cdf0, Ctor_Clear3Word);

// 0045ce10: runs 0045d8c0, then frees the buffer at +4 (00466c70) and clears the pointer.
static void Buffer_Free(P<u32> self) {
    call_this(0x0045d8c0, self);
    if (self[1]) {
        rt_call(0x00466c70, self[1]);
        self[1] = 0;
    }
}
DECOMP_THISCALL(0x0045ce10, Buffer_Free);
