// obj50_00442850: object 50 of the game code, functions 00442850..00442a00; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

// 00442850: constructor (vtable 00478264): mostly cleared, 66h at +4, 1 at
// +3Ch, +8 from the global object 004AA4A8 (its +18h), and a table of 128
// six-byte entries from +96h whose first two bytes are cleared. Returns `this`.
static P<u8> Ctor_478264(P<u8> self) {
    self[0x10] = 0;
    self[0x24] = 0;
    self[0x25] = 0;
    *P<u32>(self.a) = 0x00478264;
    self[0x40] = 0;
    self[0x41] = 0;
    self[0x42] = 0;
    *P<u16>(self + 0x3a) = 0;
    *P<u32>(self + 0x3c) = 1;
    self[0x43] = 0;
    *P<u16>(self + 4) = 0x66;
    self[0x93] = 0;
    *P<u32>(self + 0xc) = 0;
    u32 v = *P<u32>(G<u32>(0x004aa4a8) + 0x18);
    self[0x94] = 0;
    *P<u32>(self + 8) = v;
    self[0x95] = 0;
    for (u32 i = 0; i < 128; i++) {
        self[0x96 + i * 6] = 0;
        self[0x97 + i * 6] = 0;
    }
    return self;
}
DECOMP_THISCALL(0x00442850, Ctor_478264);

// 004428c0: scalar deleting destructor of that class.
static P<u32> Dtor_478264(P<u32> self, u8 flags) {
    self[0] = 0x00478264;
    if ((flags & 1) != 0) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004428c0, Dtor_478264);
#pragma pack(1)
struct Name21 { u8 c[0x15]; };
struct Name20 { u8 c[0x14]; };
struct Slot6 { u8 b0, used, b2, b3, b4, b5; };
struct TeamRecord {
    u8 pad0[8];
    Name21 name;  // +8
    Name20 nick;  // +1Dh
    u8 pad31;
    u16 w32;  // +32h
    u32 d34;  // +34h
    u8 b38, b39, b3a;  // +38h
    u8 text[0x50];  // +3Bh
    u8 b8b, b8c, b8d;  // +8Bh
    u16 count;  // +8Eh
    Slot6 slots[0x80];  // +90h
};
struct Team {
    u32 vtable;
    u16 kind;  // +4
    u8 pad6[0xa];
    Name21 name;  // +10h
    Name20 nick;  // +25h
    u8 pad39;
    u16 w3a;  // +3Ah
    u32 d3c;  // +3Ch
    u8 b40, b41, b42;  // +40h
    u8 text[0x50];  // +43h
    u8 b93, b94, b95;  // +93h
    Slot6 slots[0x80];  // +96h
};
#pragma pack()

// The names' own constructors: an empty text (first and last byte 0).
static inline void Name21_Init(P<Name21> n) {
    n->c[0] = 0;
    n->c[0x14] = 0;
}
static inline void Name20_Init(P<Name20> n) {
    n->c[0] = 0;
}

// 004428e0: constructor (vtable 00478264) from a record: copies its names (15h bytes at +10h, 14h at
// +25h), its text (+43h), single bytes and words, then its entries (count at +8Eh) into the 128 six-byte
// entries at +96h, clearing the first two bytes of the rest; the type word at +4 is set to 66h.
static P<Team> Team_Construct(P<Team> self, P<TeamRecord> src) {
    Name21_Init(P<Name21>(&self->name));
    Name20_Init(P<Name20>(&self->nick));
    self->vtable = 0x00478264;
    self->name = src->name;
    self->nick = src->nick;
    str_copy(P<u8>(&self->text[0]), P<u8>(&src->text[0]));
    self->b93 = src->b8b;
    self->b94 = src->b8c;
    self->b95 = src->b8d;
    self->w3a = src->w32;
    self->d3c = src->d34;
    self->b40 = src->b38;
    self->b41 = src->b39;
    self->b42 = src->b3a;
    s32 i;
    for (i = 0; i < (s32)src->count; i++) self->slots[i] = src->slots[i];
    for (; i < 0x80; i++) {
        self->slots[i].b0 = 0;
        self->slots[i].used = 0;
    }
    self->kind = 0x66;
    return self;
}
DECOMP_THISCALL(0x004428e0, Team_Construct);

// 00442a00: sets the vtable (00478264).
static void Ctor_478264_r00434040(P<u32> self) { self[0] = 0x00478264; }
DECOMP_THISCALL(0x00442a00, Ctor_478264_r00434040);
