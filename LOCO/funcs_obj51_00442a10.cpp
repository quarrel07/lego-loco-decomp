// obj51_00442a10: object 51 of the game code, functions 00442a10..00442ec0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 00442a10: makes a 390h-byte object (constructor 00442ec0, given `arg`); 0 when out of memory.
static u32 Record390_New(u32 arg) {
    return new_object(0x390, 0x00442ec0, arg);
}
DECOMP_THISCALL(0x00442a10, Record390_New);

// 00442a70: writes the 398h-byte record at +4 to the file "<dir>\<name>.crd" (name from
// 00453320 of the global 004AA4A8); stores the name's hash (00466390) at +0Ch. True on success.
static bool Record_Save(P<u8> self, u32 dir) {
    StackBuf path(0x504);
    StackBuf written(4);
    *P<u8>(path.a) = G<u8>(0x004851d0);
    mem_set(path.a + 1, 0, 0x503);
    *P<u32>(written.a) = 0;
    u32 name = call_this(0x00453320, G<u32>(0x004aa4a8));
    *P<u32>(self + 0xc) = rt_call(0x00466390, name);
    call_import(0x00477370, path.a, 0x0047eb84u, dir, name);
    u32 h = call_import(0x004770b4, path.a, 0x40000000u, 1u, 0u, 2u, 0x8000000u, 0u);
    if (h == 0xffffffff) return false;
    if (!call_import(0x004770a4, h, self + 4, 0x398u, written.a, 0u)) {
        call_import(0x004770a0, h);
        return false;
    }
    call_import(0x004770a0, h);
    return true;
}
DECOMP_THISCALL(0x00442a70, Record_Save);

// 00442b50: loads the file into the 398h-byte record at +4; true when it opens, reads
// and starts with the signature 66h (otherwise the signature is reset to 66h and false).
static bool Record_Load(P<u8> self, u32 name) {
    StackBuf got(4);
    *P<u32>(got.a) = 0;
    if (name == 0) return false;
    u32 h = call_import(0x004770b4, name, 0x80000000u, 1u, 0u, 3u, 0x8000000u, 0u);
    if (h == 0xffffffff) return false;
    P<u16> rec = self + 4;
    if (!call_import(0x004770bc, h, rec, 0x398u, got.a, 0u)) {
        call_import(0x004770a0, h);
        return false;
    }
    if (*rec != 0x66) {
        *rec = 0x66;
        call_import(0x004770a0, h);
        return false;
    }
    call_import(0x004770a0, h);
    return true;
}
DECOMP_THISCALL(0x00442b50, Record_Load);

// 00442bf0: sets the two bytes at +94h / +95h from a mode (0..3) and a value (-1 means pick).
static void Obj_SetMode(P<u8> self, u32 mode, s8 value) {
    switch (mode) {
    case 0:
        *P<u8>(self + 0x94) = 0;
        *P<u8>(self + 0x95) = 0;
        return;
    case 1:
        *P<u8>(self + 0x95) = 1;
        if (value == -1) {
            *P<u8>(self + 0x94) = (u8)(call_fn<s32>(0x00466150) % 2 + 1);
            return;
        }
        break;
    case 2:
        *P<u8>(self + 0x95) = 2;
        if (value == -1) {
            *P<u8>(self + 0x94) = 2;
            return;
        }
        break;
    case 3:
        *P<u8>(self + 0x95) = 2;
        *P<u8>(self + 0x94) = 1;
    default:
        return;
    }
    *P<u8>(self + 0x94) = value;
}
DECOMP_THISCALL(0x00442bf0, Obj_SetMode);

static inline u8 PackHiLoInline(u8 hi, u8 lo) {
    u8 a = lo - 1;
    u8 b = hi << 3;
    a |= b;
    return a;
}

// 00442c90: adds an entry to the 128-entry table at +96h (flag byte nonzero when used):
// takes the first free slot, or compacts (00442e00) and takes the last. Returns true when a free slot was found.
static bool EntryTable_Add(P<u8> self, u8 hi, u8 lo, u8 flag, PointC at, u8 b2, u8 b4) {
    bool found = true;
    s32 slot = -1;
    P<u8> p = self + 0x97;
    for (s32 i = 0; i < 0x80;) {
        if (*p == 0) {
            slot = i;
            break;
        }
        i++;
        p = p + 6;
    }
    if (slot < 0) {
        *P<u8>(self + 0x97) = 0;
        call_this(0x00442e00, self);
        slot = 0x7f;
        found = false;
    }
    *P<u8>(self + slot * 6 + 0x97) = flag;
    *P<u8>(self + slot * 6 + 0x98) = (u8)(at.x / 2);
    *P<u8>(self + slot * 6 + 0x99) = b2;
    *P<u8>(self + slot * 6 + 0x9a) = (u8)(at.y / 2);
    *P<u8>(self + slot * 6 + 0x9b) = b4;
    *P<u8>(self + (slot + 0x19) * 6) = PackHiLoInline(hi, lo);
    return found;
}
DECOMP_THISCALL(0x00442c90, EntryTable_Add);

struct TabEntry { u8 used; u8 x; u8 w; u8 y; u8 h; u8 pad; };
struct EntryTable { u8 pad[0x97]; TabEntry entries[128]; };
// 00442d30: finds the topmost entry (last first) of the table at +97h (6-byte entries: used, x, width, y, height) whose rectangle holds
// the point (x, y); removes it (flag cleared, table compacted by 00442e00) and returns true.
// An entry's rectangle is centered on (+1)*2, (+3)*2 with width +2 and height +4.
static bool EntryTable_Remove(P<EntryTable> self, PointC pt) {
    Rect hitbox;
    for (s32 i = 0x7f; i >= 0; i--) {
        if (self->entries[i].used != 0) {
            hitbox.left = self->entries[i].x * 2;
            hitbox.left -= self->entries[i].w >> 1;
            hitbox.right = hitbox.left + self->entries[i].w;
            hitbox.top = self->entries[i].y * 2;
            hitbox.top -= self->entries[i].h >> 1;
            hitbox.bottom = hitbox.top + self->entries[i].h;
            if (hitbox.left < 0) hitbox.left = 0;
            if (hitbox.top < 0) hitbox.top = 0;
            if (call_import(0x0047734c, P<Rect>(&hitbox), pt.x, pt.y)) {
                self->entries[i].used = 0;
                call_this(0x00442e00, self);
                return true;
            }
        }
    }
    return false;
}
DECOMP_THISCALL(0x00442d30, EntryTable_Remove);

// An entry of the table of 00442e00 (six bytes, in use when +1 is set).
struct Entry6 { u8 b0, used, b2, b3, b4, b5; };
struct EntryTable_g4 {
    u8 pad0[0x96];
    Entry6 entries[0x80];  // +96h
};

// 00442e00: closes the gaps in the table of 128 six-byte entries at +96h: each free entry takes the
// next entry in use after it, which becomes free; stops when no entry in use follows.
static void EntryTable_Compact(P<EntryTable_g4> self) {
    for (s32 i = 0; i < 0x80; i++) {
        if (self->entries[i].used == 0) {
            s32 j = i + 1;
            while (j < 0x80) {
                if (self->entries[j].used != 0) {
                    self->entries[i].used = self->entries[j].used;
                    self->entries[i].b2 = self->entries[j].b2;
                    self->entries[i].b3 = self->entries[j].b3;
                    self->entries[i].b4 = self->entries[j].b4;
                    self->entries[i].b5 = self->entries[j].b5;
                    self->entries[i].b0 = self->entries[j].b0;
                    self->entries[j].used = 0;
                    break;
                }
                j++;
            }
            if (j == 0x80) return;
        }
    }
}
DECOMP_THISCALL(0x00442e00, EntryTable_Compact);

// 00442ea0: scalar-deleting destructor of a class whose only job is to set its vtable (00478268).
static P<u32> ObjA_Destroy(P<u32> self, u8 flags) {
    self[0] = 0x478268;
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00442ea0, ObjA_Destroy);
#pragma pack(1)
struct Entry6_c1 { u32 a; u16 b; };
struct CardSrc { u8 _0[0x96]; Entry6_c1 e[0x80]; };
struct CardDst { u8 _0[0x90]; Entry6_c1 e[0x80]; };
#pragma pack()
static P<u8> Card_FromRecord(P<u8> self, P<u8> src) {
    P<u8> blk = self + 8;
    *blk = 0;
    blk[0x14] = 0;
    *P<u8>(self + 0x1d) = 0;
    *P<u32>(self) = 0x00478268;
    mem_copy(blk, src + 0x10, 0x15);
    mem_copy(self + 0x1d, src + 0x25, 0x14);
    str_copy(self + 0x3b, src + 0x43);
    *P<u8>(self + 0x8b) = *P<u8>(src + 0x93);
    *P<u8>(self + 0x8c) = *P<u8>(src + 0x94);
    *P<u8>(self + 0x8d) = *P<u8>(src + 0x95);
    *P<u16>(self + 0x32) = *P<u16>(src + 0x3a);
    *P<u32>(self + 0x34) = *P<u32>(src + 0x3c);
    *P<u8>(self + 0x38) = *P<u8>(src + 0x40);
    *P<u8>(self + 0x39) = *P<u8>(src + 0x41);
    *P<u8>(self + 0x3a) = *P<u8>(src + 0x42);
    *P<u16>(self + 0x8e) = 0x80;
    P<CardDst> dst = self;
    P<CardSrc> from = src;
    for (s32 i = 0; i < 0x80; i++) dst->e[i] = from->e[i];
    return self;
}
DECOMP_THISCALL(0x00442ec0, Card_FromRecord);
