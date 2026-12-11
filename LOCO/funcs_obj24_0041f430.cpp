// obj24_0041f430: object 24 of the game code, functions 0041f430..0041f4d0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"


// 0041f430: can this piece take a train? Kind (byte at +8) 3 asks the item
// tests 0044bd50 / 0044bd70; kind 0Ch is yes for ids (+4) 3001h and 3002h.
static bool Piece_IsTrainSpot(P<u8> self) {
    switch (self[8]) {
    case 3:
        if (call_this<bool>(0x0044bd50, self) || call_this<bool>(0x0044bd70, self)) return true;
        return false;
    case 0x0c: {
        u32 id = *P<u32>(self + 4);
        if (id == 0x3001 || id == 0x3002) return true;
        return false;
    }
    }
    return false;
}
DECOMP_THISCALL(0x0041f430, Piece_IsTrainSpot);

// 0041f480: constructor: clears +08 and +10, vtable 004779F4, then 00466af0(self + 4).
static u32 Obj4779f4_Init(P<u8> self) {
    *P<u32>(self + 8) = 0;
    *P<u32>(self + 0x10) = 0;
    *P<u32>(self) = 0x004779f4;
    rt_call(0x00466af0, self + 4);
    return self;
}
DECOMP_THISCALL(0x0041f480, Obj4779f4_Init);

// 0041f4b0: sets vtable 004779F4; frees when bit 0 of flags is set.
static u32 Obj4779f4_Delete(P<u8> self, u32 flags) {
    *P<u32>(self) = 0x004779f4;
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0041f4b0, Obj4779f4_Delete);

// 0041f4d0: sets vtable 004779F4.
static void Obj4779f4_SetVtable(P<u8> self) { *P<u32>(self) = 0x004779f4; }
DECOMP_THISCALL(0x0041f4d0, Obj4779f4_SetVtable);
