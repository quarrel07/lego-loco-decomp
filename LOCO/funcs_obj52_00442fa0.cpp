// obj52_00442fa0: object 52 of the game code, functions 00442fa0..00443470; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
// 00442fa0: makes a 39Ch-byte object (constructor 004428e0, given the argument) and returns it, or 0.
static u32 Obj39C_Make(u32 arg) {
    return new_object(0x39c, 0x004428e0, arg);
}
DECOMP_THISCALL(0x00442fa0, Obj39C_Make);




// 00443000: constructor (vtable 0047826C) of the post-bag object: clears its 256-entry tables
// (words at +4 and +408h, three bytes per entry from +808h), sets the counters (+404h,
// +B08h, +B0Ch, the word +B10h to FFFFh, the byte +B12h) and makes the PostBag folders
// ("<dir><PostBag>" and its Easter, Sort, Sort In, Sort Out, Sort Bag, AlbIndex, Album, Att In
// and Att Out subfolders) when they are missing. wsprintfA and CreateDirectoryA are read once from
// their import slots: call_import declares one import per argument count, so the 4- and 5-argument
// wsprintfA calls would load the slot twice.
struct PostBagObj {
    u32 vt;
    u32 a[256];
    u32 count;
    u32 b[256];
    u8 c[768];
    u32 n1, n2;
    u16 w;
    u8 flag;
};
static P<PostBagObj> PostBag_Construct(P<PostBagObj> self) {
    StackBuf path(260);
    self->vt = 0x0047826c;
    s32 n = 0x100;
    P<u8> c = P<u8>((u32)self + 0x809);
    P<u32> d = P<u32>((u32)self + 0x408);
    do {
        *P<u32>((u32)d - 0x404) = 0;
        *d = 0;
        *P<u8>((u32)c - 1) = 0;
        *c = 0;
        *P<u8>((u32)c + 1) = 0;
        d = d + 1;
        c = c + 3;
        n--;
    } while (n != 0);
    u32 fmt = G<u32>(0x00477370);
    self->count = 0;
    self->w = 0xffff;
    self->n1 = 0;
    self->n2 = 0;
    self->flag = 0;
    call_cdecl(fmt, path.a, 0x0047e8a0u, 0x004a99c8u, 0x0047e0c4u);
    u32 mkdir = G<u32>(0x004770dc);
    call_stdcall(mkdir, path.a, 0u);
    call_cdecl(fmt, path.a, 0x0047ebd8u, 0x004a99c8u, 0x0047e0c4u);
    call_stdcall(mkdir, path.a, 0u);
    call_cdecl(fmt, path.a, 0x0047e3d0u, 0x004a99c8u, 0x0047e0c4u, 0x0047ebd0u);
    call_stdcall(mkdir, path.a, 0u);
    call_cdecl(fmt, path.a, 0x0047e3d0u, 0x004a99c8u, 0x0047e0c4u, 0x0047ebc4u);
    call_stdcall(mkdir, path.a, 0u);
    call_cdecl(fmt, path.a, 0x0047e3d0u, 0x004a99c8u, 0x0047e0c4u, 0x0047ebb8u);
    call_stdcall(mkdir, path.a, 0u);
    call_cdecl(fmt, path.a, 0x0047e3d0u, 0x004a99c8u, 0x0047e0c4u, 0x0047ebacu);
    call_stdcall(mkdir, path.a, 0u);
    call_cdecl(fmt, path.a, 0x0047e3d0u, 0x004a99c8u, 0x0047e0c4u, 0x0047e0ccu);
    call_stdcall(mkdir, path.a, 0u);
    call_cdecl(fmt, path.a, 0x0047e3d0u, 0x004a99c8u, 0x0047e0c4u, 0x0047eba4u);
    call_stdcall(mkdir, path.a, 0u);
    call_cdecl(fmt, path.a, 0x0047e3d0u, 0x004a99c8u, 0x0047e0c4u, 0x0047eb9cu);
    call_stdcall(mkdir, path.a, 0u);
    call_cdecl(fmt, path.a, 0x0047e3d0u, 0x004a99c8u, 0x0047e0c4u, 0x0047eb90u);
    call_stdcall(mkdir, path.a, 0u);
    return self;
}
DECOMP_THISCALL(0x00443000, PostBag_Construct);

// 004431f0: scalar-deleting destructor (vtable 0047826c): deletes the object at +0B08h, then
// the 256 objects in the table at +4, runs 00443470.
static P<u32> Table_Destroy(P<u32> self, u8 flags) {
    P<u32> sub = self[0xb08 / 4];
    self[0] = 0x47826c;
    if (sub.a != 0) {
        call_virtual(sub, 8);
        self[0xb08 / 4] = 0;
        self[0xb0c / 4] = 0;
    }
    for (int i = 0; i < 0x100; i++) {
        P<u32> obj = self[1 + i];
        if (obj.a != 0) {
            call_virtual(obj, 0, 1u);
            self[1 + i] = 0;
        }
    }
    call_this(0x00443470, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004431f0, Table_Destroy);

// The post bag's saved names: 16 of 0Dh bytes at +B13h, loaded once (+B12h).
struct EasterNames {
    u8 pad0[0xb12];
    u8 loaded;              // +B12h
    char names[16][13];     // +B13h
};

// 00443260: loads (once) the 16 names of PostBag\Easter\<language>\easter.usr under the game
// folder (language by 004A97A0, English by default): one name per line, at most 12 characters
// (the rest of a longer line is skipped), empty lines skipped. Without the file they stay empty.
// STAND-IN: `text` (see below).
static void Easter_LoadNames(P<EasterNames> self) {
    StackBuf got(4);
    StackBuf path(0x504);
    u32 text;  // STAND-IN: a second name for the buffer; it orders the two reloads after the loop
    StackBuf data(0x2000);
    if (self->loaded) return;
    *P<u8>(data.a) = G<u8>(0x004851d0);
    mem_set(data.a + 1, 0, 0x1fff);
    *P<u32>(got.a) = 0;
    for (s32 j = 0; j < 16; j++) self->names[j][0] = 0;
    u32 lang;
    switch (G<u32>(0x004a97a0)) {
    case 0: lang = 0x0047ebf8u; break;  // Eng
    case 1: lang = 0x0047ec58u; break;  // Dan
    case 2: lang = 0x0047ec4cu; break;  // Dut
    case 4: lang = 0x0047ec40u; break;  // Fre
    case 5: lang = 0x0047ec34u; break;  // Ger
    case 6: lang = 0x0047ec28u; break;  // Ita
    case 7: lang = 0x0047ec1cu; break;  // Nor
    case 8: lang = 0x0047ec10u; break;  // Spa
    case 9: lang = 0x0047ec04u; break;  // Swe
    default: lang = 0x0047ebf8u; break; // Eng
    }
    call_import(0x00477370, path.a, 0x0047ebe4u, 0x004a99c8u, 0x0047e0c4u, lang);
    u32 file = call_import(0x004770b4, path.a, 0x80000000u, 1u, 0u, 3u, 0x8000000u, 0u);
    if (file != (u32)-1) {
        if (call_import(0x004770bc, file, data.a, 0x2000u, got.a, 0u) != 0) {
            u32 pos = 0;
            u32 n = *P<u32>(got.a);
            for (s32 i = 0; i < 16; i++) {
                s32 len = 0;
                while (len < 12 && pos < n) {
                    char c = *P<char>(data.a + pos);
                    if (c == '\r') {
                        pos++;
                        break;
                    }
                    self->names[i][len] = c;
                    len++;
                    pos++;
                }
                if (len >= 12)
                    while (*P<char>(data.a + pos) != '\n' && pos < n) pos++;
                self->names[i][len] = 0;
                text = data.a;
                while (*P<char>(data.a + pos) == '\n' || *P<char>(text + pos) == '\r') pos++;
            }
        }
        call_import(0x004770a0, file);
    }
    self->loaded = 1;
}
DECOMP_THISCALL(0x00443260, Easter_LoadNames);

// 00443440: deletes each of the 256 objects in the table at +4 and clears the slot.
static void Table256_DeleteAll(P<u32> self) {
    for (int i = 0; i < 0x100; i++) {
        P<u32> obj = self[1 + i];
        if (obj.a != 0) {
            call_virtual(obj, 0, 1u);
            self[1 + i] = 0;
        }
    }
}
DECOMP_THISCALL(0x00443440, Table256_DeleteAll);

// 00443470: for each of the four PostBag folders (Sort In 0047EBC4, Sort Out 0047EBB8,
// Att Out 0047EB90, Att In 0047EB9C) builds its path "<dir><PostBag><folder>..." and
// hands it to 00443550.
static void PostBag_ScanFolders(P<u8> self) {
    StackBuf path(0x504);
    *P<u8>(path.a) = G<u8>(0x004851d0);
    mem_set(path.a + 1, 0, 0x503);
    call_import(0x00477370, path.a, 0x0047ec64u, 0x004a99c8u, 0x0047e0c4u, 0x0047ebc4u);
    call_this(0x00443550, self, path.a);
    call_import(0x00477370, path.a, 0x0047ec64u, 0x004a99c8u, 0x0047e0c4u, 0x0047ebb8u);
    call_this(0x00443550, self, path.a);
    call_import(0x00477370, path.a, 0x0047ec64u, 0x004a99c8u, 0x0047e0c4u, 0x0047eb90u);
    call_this(0x00443550, self, path.a);
    call_import(0x00477370, path.a, 0x0047ec64u, 0x004a99c8u, 0x0047e0c4u, 0x0047eb9cu);
    call_this(0x00443550, self, path.a);
}
DECOMP_THISCALL(0x00443470, PostBag_ScanFolders);
