// obj81_0045c3c0: object 81 of the game code, functions 0045c3c0..0045ce10; where it starts: likely (config/files.tsv)
#include "game/functions.h"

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
        if (*slot) Group_SetMode(*slot, state);
    }
}
// (A comparison helper: the original tests each mode as a separate true/false.)
static bool Mode_Is(s32 mode, s32 m) { return mode == m; }
void Game_Step() {
    G<u8>(0x00485444) = 0;
    crt_time(0x004a99b4u);  // time(&g_now)
    if (G<u32>(0x004fd3ac)) Net_Step(G<u32>(0x004fd3ac));
    Trains_RandomEvent(0x004a9910u);
    s32 mode = G<s32>(0x004851f4);
    if (mode > 0 && (mode <= 2 || mode == 10)) return;
    if (Mode_Is(mode, 3) || Mode_Is(mode, 9)) {
        if (G<u8>(0x004ff124) == 1) {
            if (G<u8>(0x004ff11c) == 1 && G<u16>(0x004a98b4) > 0) Trains_SetAllStates(2);
            Trains_Update(0x004a98b0u);
            G<u8>(0x004ff11c) = 0;
            if (G<u16>(0x004a98b4) > 0) Trains_SetAllStates(0);
        } else {
            Trains_Update(0x004a98b0u);
        }
    }
    Owner_PurgeLists(0x004fd220u);
    Pointer_Step(0x004854c8u);
    Toolbox_Step(0x004aa5b8u);
    mode = G<s32>(0x004851f4);
    if (Mode_Is(mode, 3) || Mode_Is(mode, 9)) {
        Anchored_Step(0x004852a0u);
        TrainWindow_Step(0x004a9ef0u);
        List_NotifyAll(0x004a9990u);
        PartLists_Step(0x00485448u);
    }
    ScreenUpdates_Flush(0x004aad08u, 0u);
}
DECOMP_CDECL(0x0045c3c0, Game_Step);

// 0045c520: the multimedia timer callback (timeSetEvent, every 28 ms): tells
// the main loop it's time for the next game step.
void GameStepTimer(u32 /*id*/, u32 /*msg*/, u32 /*user*/, u32 /*dw1*/, u32 /*dw2*/) { G<u8>(0x00485444) = 1; }
DECOMP_STDCALL(0x0045c520, GameStepTimer);

// 0045c530 ... 0045c770: start-up stubs, one per global object (C++ static
// construction): run the object's constructor on it, then register its destructor
// (the 10-byte stub 20h after, which is not written here) with atexit (00468170).
void Init_Global_4a9910() {
    Obj_InitBrush(0x004a9910u);
    crt_atexit(fn_ptr(Exit_Global_004a9910));
}
DECOMP_CDECL(0x0045c530, Init_Global_4a9910);

// 0045c550: exit stub for the global at 004a9910: runs its cleanup (00448080).
void Exit_Global_004a9910() {
    Obj_ReleaseBrush(0x004a9910u);
}
DECOMP_CDECL(0x0045c550, Exit_Global_004a9910);

// 0045c560: start-up stub for the global at 4855e8.
void Init_Global_4855e8() {
    Table16K_Init(0x004855e8u);
    crt_atexit(fn_ptr(Exit_Global_004855e8));
}
DECOMP_CDECL(0x0045c560, Init_Global_4855e8);

// 0045c580: exit stub for the global at 004855e8: runs its cleanup (00445fe0).
void Exit_Global_004855e8() {
    Table478270_Destroy(0x004855e8u);
}
DECOMP_CDECL(0x0045c580, Exit_Global_004855e8);

// 0045c590: start-up stub for the global at 4a98b0.
void Init_Global_4a98b0() {
    Group_Init(0x004a98b0u);
    crt_atexit(fn_ptr(Exit_Global_004a98b0));
}
DECOMP_CDECL(0x0045c590, Init_Global_4a98b0);

// 0045c5b0: exit stub for the global at 004a98b0: runs its cleanup (0044d860).
void Exit_Global_004a98b0() {
    Group_Free(0x004a98b0u);
}
DECOMP_CDECL(0x0045c5b0, Exit_Global_004a98b0);

// 0045c5c0: start-up stub for the global at 4854c8.
void Init_Global_4854c8() {
    Obj477718_Construct(0x004854c8u);
    crt_atexit(fn_ptr(Exit_Global_004854c8));
}
DECOMP_CDECL(0x0045c5c0, Init_Global_4854c8);

// 0045c5e0: exit stub for the global at 004854c8: runs its cleanup (00410680).
void Exit_Global_004854c8() {
    Obj477718_Destroy(0x004854c8u);
}
DECOMP_CDECL(0x0045c5e0, Exit_Global_004854c8);

// 0045c5f0: start-up stub for the global at 485448.
void Init_Global_485448() {
    Obj477f70_Construct(0x00485448u);
    crt_atexit(fn_ptr(Exit_Global_00485448));
}
DECOMP_CDECL(0x0045c5f0, Init_Global_485448);

// 0045c610: exit stub for the global at 00485448: runs its cleanup (004345f0).
void Exit_Global_00485448() {
    Obj477f70_Destroy(0x00485448u);
}
DECOMP_CDECL(0x0045c610, Exit_Global_00485448);

// 0045c620: start-up stub for the global at 4a9990.
void Init_Global_4a9990() {
    Obj4779c8_Init(0x004a9990u);
    crt_atexit(fn_ptr(Exit_Global_004a9990));
}
DECOMP_CDECL(0x0045c620, Init_Global_4a9990);

// 0045c640: exit stub for the global at 004a9990: runs its cleanup (0041d2d0).
void Exit_Global_004a9990() {
    Obj4779c8_Destroy(0x004a9990u);
}
DECOMP_CDECL(0x0045c640, Exit_Global_004a9990);

// 0045c650: start-up stub for the global at 4a99b0.
void Init_Global_4a99b0() {
    Obj4779f4_Init(0x004a99b0u);
    crt_atexit(fn_ptr(Exit_Global_004a99b0));
}
DECOMP_CDECL(0x0045c650, Init_Global_4a99b0);

// 0045c670: exit stub for the global at 004a99b0: runs its cleanup (0041f4d0).
void Exit_Global_004a99b0() {
    Obj4779f4_SetVtable(0x004a99b0u);
}
DECOMP_CDECL(0x0045c670, Exit_Global_004a99b0);

// 0045c680: start-up stub for the global at 4fd220.
void Init_Global_4fd220() {
    Obj477ad0_Construct(0x004fd220u);
    crt_atexit(fn_ptr(Exit_Global_004fd220));
}
DECOMP_CDECL(0x0045c680, Init_Global_4fd220);

// 0045c6a0: exit stub for the global at 004fd220: runs its cleanup (004239e0).
void Exit_Global_004fd220() {
    Obj477ad0_Destroy(0x004fd220u);
}
DECOMP_CDECL(0x0045c6a0, Exit_Global_004fd220);

// 0045c6b0: start-up stub for the global at 4aa5b8.
void Init_Global_4aa5b8() {
    Win4782a8_Construct(0x004aa5b8u);
    crt_atexit(fn_ptr(Exit_Global_004aa5b8));
}
DECOMP_CDECL(0x0045c6b0, Init_Global_4aa5b8);

// 0045c6d0: exit stub for the global at 004aa5b8: runs its cleanup (004494e0).
void Exit_Global_004aa5b8() {
    Win4782a8_Destroy(0x004aa5b8u);
}
DECOMP_CDECL(0x0045c6d0, Exit_Global_004aa5b8);

// 0045c6e0: start-up stub for the global at 4a9ef0.
void Init_Global_4a9ef0() {
    Obj478548_Construct(0x004a9ef0u);
    crt_atexit(fn_ptr(Exit_Global_004a9ef0));
}
DECOMP_CDECL(0x0045c6e0, Init_Global_4a9ef0);

// 0045c700: exit stub for the global at 004a9ef0: runs its cleanup (00458b00).
void Exit_Global_004a9ef0() {
    Obj478548_Destroy(0x004a9ef0u);
}
DECOMP_CDECL(0x0045c700, Exit_Global_004a9ef0);

// 0045c710: start-up stub for the global at 4852a0.
void Init_Global_4852a0() {
    Win477d30_Construct(0x004852a0u);
    crt_atexit(fn_ptr(Exit_Global_004852a0));
}
DECOMP_CDECL(0x0045c710, Init_Global_4852a0);

// 0045c730: exit stub for the global at 004852a0: runs its cleanup (0042cd80).
void Exit_Global_004852a0() {
    Win477d30_Destroy(0x004852a0u);
}
DECOMP_CDECL(0x0045c730, Exit_Global_004852a0);

// 0045c740: start-up stub for the global at 4aad08.
void Init_Global_4aad08() {
    Obj478520_Construct(0x004aad08u);
    crt_atexit(fn_ptr(Exit_Global_004aad08));
}
DECOMP_CDECL(0x0045c740, Init_Global_4aad08);

// 0045c760: exit stub for the global at 004aad08: runs its cleanup (00454dd0).
void Exit_Global_004aad08() {
    SetVtable_478520(0x004aad08u);
}
DECOMP_CDECL(0x0045c760, Exit_Global_004aad08);

// 0045c770: start-up stub for the global at 4a9ad0.
void Init_Global_4a9ad0() {
    Thread_Ctor(0x004a9ad0u);
    crt_atexit(fn_ptr(Exit_Global_004a9ad0));
}
DECOMP_CDECL(0x0045c770, Init_Global_4a9ad0);

// 0045c790: exit stub for the global at 004a9ad0: runs its cleanup (00461690).
void Exit_Global_004a9ad0() {
    Thread_Dtor(0x004a9ad0u);
}
DECOMP_CDECL(0x0045c790, Exit_Global_004a9ad0);

// 0045c7a0: squared distance between points dist_a and dist_b (passed by value), with 32-bit wraparound.
s32 DistanceSquared(Point dist_a, Point dist_b) {
    u32 dy = (u32)dist_a.y - (u32)dist_b.y, dx = (u32)dist_a.x - (u32)dist_b.x;
    return (s32)(dy * dy + dx * dx);
}
DECOMP_CDECL(0x0045c7a0, DistanceSquared);

// 0045c7c0: is the point sp on the line through sa and sb (points by value) with sp.x
// between sa.x and sb.x? (cross product zero, 32-bit wraparound)
bool PointOnSegment(Point sp, Point sa, Point sb) {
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
u32 ReadU32(P<u32> p) { return *p; }
DECOMP_CDECL(0x0045c820, ReadU32);

// ---- Graphics data ----

// 0045c830: decodes Huffman-compressed bytes. The source holds the output
// length, the root node, a 1024-entry node table (16-bit; values below 100h are
// output bytes, others are node indices whose two children sit at 2n and
// 2n + 1), then the bit stream, read 32 bits at a time from the low bit up.
// Writes the length to *length_out and returns the source.
// The original is hand-written inline assembly (lodsd, sar/adc), so this build uses __asm;
// other compilers get the plain C form.
u32 Huffman_Decode(u32 src, u32 dst, u32 length_out) {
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
    *P<u32>(length_out) = *P<u32>(src);
    return src;
}
DECOMP_CDECL(0x0045c830, Huffman_Decode);

// 0045c8a0: makes the thumbnail palette object (0042a110, 20h bytes) in 004FF110 and loads
// "<dir 004FF114>\smisc\thumbpal.bmp" into it (0042ab10). True if it was made.
bool ThumbPalette_Load() {
    StackBuf path(0x104);
    G<u32>(0x004ff110) = new_object(0x20, Ctor_477d28);
    str_copy(path.a, 0x004ff114u);
    crt_sprintf(path.a, 0x00481178u, 0x004a99c8u);
    Picture_Load(G<u32>(0x004ff110), path.a, 1u, 0u, 0u);
    return G<u32>(0x004ff110) != 0 ? true : false;
}
DECOMP_CDECL(0x0045c8a0, ThumbPalette_Load);

// 0045c970: releases (slot 8) the six objects held in 004FF0FC, 004FF100, 004FF104, 004FF108,
// 004FF10C and 004FF0F8 and deletes the one in 004FF110, clearing each global.
void Sound_ReleaseObjects() {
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
// context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_0045ca10_fold(u32 *p) { G<u32>(0x004fd378) = 1; G<u32>(0x004fd37c) = 2; p[1] = 1; p[2] = 2; p[3] = 3; p[4] = 4; p[5] = 5; p[6] = 6; p[7] = 7; p[8] = 8; p[9] = 9; p[10] = 10; p[11] = 11; p[12] = 12; }
// end of context only

// 0045ca10: clears the fields at +0, +4 and +0Ch. Returns `this`.
P<u32> Ctor_Clear3(P<u32> self) {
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
void ResFile_Close(P<ResDirFile> self) {
    if (self->fp != 0) {
        crt_fclose(self->fp);
        self->fp = 0;
    }
    P<ResDirEntry> next = self->entries;
    self->x8 = 0;
    P<ResDirFile> other = self;
    while (next != 0) {
        next = self->entries->next;
        if (other->entries->name != 0) {
            crt_free(other->entries->name);
            self->entries->name = 0;
        }
        crt_delete(self->entries);
        self->entries = next;
    }
    self->entries = 0u;
    if (self->path != 0) {
        crt_free(self->path);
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
// context only (VC5): dropped by the linker, only the names it lists count
extern "C" int fprintf(void *file, const char *format, ...);
extern "C" char *ctime(const long *time);
void Dropped_0045caa0(u32 name, u32 mode) {
    if (name == 0) crt_exit(1u);
    u32 file = crt_fopen(name, mode);
    fprintf((void *)file, (const char *)name, ctime((const long *)mode));
    crt_fflush(file);
}
// end of context only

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
bool ResFile_Open(P<ResFile> self, u32 fileName) {
    if (self->fp != 0) {
        crt_fclose(self->fp);
        self->fp = 0;
        self->x8 = 0;
    }
    StackBuf path(400);
    str_copy(path.a, fileName);
    P<u8> ext = path.a + str_len(path.a);
    while (*ext != '.' && ext != path.a) ext--;
    if (ext == path.a) return false;
    ext++;
    crt_sprintf(ext, 0x00481194u);
    self->fp = crt_fopen(path.a, 0x00481190u);
    if (self->fp == 0) return false;
    StackBuf sizeb(4), lenb(4), offb(4), name(400);
    while ((P<CFile>(self->fp)->flags & 0x10) == 0) {
        *P<u32>(sizeb.a) = crt_fread(lenb.a, 1u, 4u, self->fp);
        if (*P<u32>(sizeb.a) != 0) {
            crt_fread(name.a, 1u, *P<u32>(lenb.a), self->fp);
            crt_fread(offb.a, 1u, 4u, self->fp);
            crt_fread(sizeb.a, 1u, 4u, self->fp);
            P<ResEntry> e = P<ResEntry>(crt_new(0x10u));
            e->name = crt_malloc(*P<u32>(lenb.a));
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
    crt_fclose(self->fp);
    crt_sprintf(ext, 0x0048118cu);
    self->fp = crt_fopen(path.a, 0x00481190u);
    self->path = crt_malloc(str_len(path.a) + 1);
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
u32 ResourceFile_Load(P<u32> self, u32 name, u32 size_out) {
    u32 file = self[0];
    if (!file) return 0;
    u32 node = self[1], offset = 0;
    while (node && crt_stricmp(*P<u32>(node), name) != 0) {
        offset += *P<u32>(node + 8);
        node = *P<u32>(node + 0xc);
    }
    if (!node) return 0;
    crt_fseek(self[0], offset, 0u);  // fseek(file, offset, SEEK_SET)
    u32 data = crt_malloc(*P<u32>(node + 8));
    if (!data) return 0;
    crt_fread(data, 1u, *P<u32>(node + 8), self[0]);  // fread
    if (*P<u32>(node + 4) == 0) {
        *P<u32>(size_out) = *P<u32>(node + 8);
        return data;
    }
    u32 out = crt_malloc(ReadU32(data));
    if (!out) {
        crt_free(data);
        return 0;
    }
    Huffman_Decode(data, out, size_out);
    crt_free(data);
    return out;
}
DECOMP_THISCALL(0x0045cd00, ResourceFile_Load);

// 0045cdf0: clears +0, +4 and +8, and stores a 16-bit value at +0Ch. Returns `this`.
P<u32> Ctor_Clear3Word(P<u32> self, u16 value) {
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    *P<u16>(self + 3) = value;
    return self;
}
DECOMP_THISCALL(0x0045cdf0, Ctor_Clear3Word);

// 0045ce10: runs 0045d8c0, then frees the buffer at +4 (00466c70) and clears the pointer.
void Buffer_Free(P<u32> self) {
    Graph_Free(self);
    if (self[1]) {
        crt_free(self[1]);
        self[1] = 0;
    }
}
DECOMP_THISCALL(0x0045ce10, Buffer_Free);
