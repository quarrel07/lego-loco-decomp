// obj77_00454b50: object 77 of the game code, functions 00454b50..00454b70; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

// 00454b50: constructor (vtable 0047851c): +14h and +18h cleared, argument at +1Ch, +20h cleared.
static P<u32> Ctor_47851c(P<u32> self, u32 arg) {
    self[0] = 0x0047851c;
    self[0x14 / 4] = 0;
    self[0x18 / 4] = 0;
    self[0x1c / 4] = arg;
    self[0x20 / 4] = 0;
    return self;
}
DECOMP_THISCALL(0x00454b50, Ctor_47851c);

// 00454b70: scalar deleting destructor of the class at 00454b50 (vtable 0047851c):
// same release as 00454bc0, then frees the object when bit 0 is set. Returns `this`.
static P<u32> ScalarDelete_47851c(P<u32> self, u8 flags) {
    P<u32> held(self[0x14 / 4]);
    self[0] = 0x0047851c;
    if (held.a && held[0x10 / 4]) call_virtual(held, 8);
    self[0x14 / 4] = 0;
    self[0x18 / 4] = 0;
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00454b70, ScalarDelete_47851c);
