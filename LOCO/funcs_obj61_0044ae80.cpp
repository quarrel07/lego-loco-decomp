// obj61_0044ae80: object 61 of the game code, functions 0044ae80..0044b050; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
#pragma pack(1)
struct Board63a { u8 _0[4]; s32 id; u8 _8[0x1e - 8]; s16 value; u8 _20[0x63a - 0x20]; u8 mode; };
struct KindObj {
    u32 vtbl;
    s32 id;             // +04
    u8 _8[0x38];
    P<Board63a> board;  // +40
    u8 _44[0x10c - 0x44];
    s32 kind;           // +10C
    s32 subkind;        // +110
    u16 f114;
    u8 _116[2];
    u32 f118;
};
#pragma pack()
// 0044ae80: constructor of the class with vtable 00478308 (its base 004580A0): reads the board
// (+40h) mode byte at +63Ah and sets the kind (+10Ch) and the sub-kind (+110h): mode 0Ch kind 1
// with the board's value at +1Eh (mode 0Bh: 5 for 0, 4 for 1), 0Bh kind 2, 0Dh kind 6, 5 and 6 kind 5,
// 0Eh..11h kind 7 (sub-kind 4), the boards 0C68/0C66/0C6A/0C64 kind 8, else kind 3 when 0044BD10
// says so; clears +114h (word) and +118h. The sub-kind 4 is stored twice for 0Eh..11h (the first
// store raw, so it isn't dropped): that makes four uses of 4, enough to keep it in EBP.
static P<u8> Kind478308_Construct(P<u8> self, u32 a) {
    base_ctor(0x004580a0, self, a);
    P<KindObj> o = self;
    *P<u32>(self) = 0x00478308;
    P<Board63a> board = o->board;
    o->id = 4;
    o->kind = 0;
    o->subkind = 3;
    if (board->mode == 0xc) {
        o->kind = 1;
        s32 v = board->value;
        if (board->mode != 0xb) {
            o->subkind = v;
        } else if (v == 0) {
            o->subkind = 5;
        } else if (v == 1) {
            o->subkind = 4;
        }
        call_this(0x00405a20, self, v);
    } else if (board->mode == 0xb) {
        o->kind = 2;
        o->subkind = 5;
    } else {
        if (call_this<bool>(0x0044bd10, board)) {
            o->kind = 3;
        } else {
            u8 m = board->mode;
            if (m == 0xd) {
                o->kind = 6;
            } else if (m == 5 || m == 6) {
                o->kind = 5;
            } else if (m == 0xe || m == 0xf || m == 0x10 || m == 0x11) {
                *P<s32>(self + 0x110) = 4;
                o->kind = 7;
                o->subkind = 4;
                call_this(0x00405a20, self, 1u);
            } else {
                s32 id = o->board == 0 ? -1 : o->board->id;
                if (id == 0xc68 || id == 0xc66 || id == 0xc6a || id == 0xc64) o->kind = 8;
            }
        }
    }
    o->f118 = 0;
    o->f114 = 0;
    return self;
}
DECOMP_CONSTRUCTOR(0x0044ae80, Kind478308_Construct);

// 0044b030: scalar-deleting destructor: runs 0044b050, then frees the object when bit 0 of the flags is set.
// DECOMP_COMPILER_MADE M_0044ae80: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Obj_0044b030_Destroy(P<u32> self, u8 flags) {
    call_this(0x0044b050, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0044b030, Obj_0044b030_Destroy);

// 0044b050: destructor of the class with vtable 00478308: removes itself from the table
// 004A98B0 (0044dad0), then its base class (00458270).
static void Obj478308_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00478308;
    call_this(0x0044dad0, 0x004a98b0u, self);
    base_dtor(0x00458270, self);
}
DECOMP_DESTRUCTOR(0x0044b050, Obj478308_Destroy);
