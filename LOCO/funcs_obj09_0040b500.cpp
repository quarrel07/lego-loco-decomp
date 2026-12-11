// obj09_0040b500: object 9 of the game code, functions 0040b500..0040b550; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

// 00465ac0 / 00465180: C runtime stream constructor steps that set the virtual
// base's vtable (base table pointer at -8). 00465180 sets one and then, through
// 00465ac0, the next; both return the base table pointer.

// The object 0040b500 builds (20h bytes).
struct Obj477564 {
    u32 vtable;
    u32 f4, f8;
    s32 ax, ay;  // +0Ch: none (-1, -1)
    u32 f14, f18, f1c;
};
// 0040b500: constructor (vtable 00477564). The flag picks which of +18h / +1Ch
// gets 2 (the other 0). Returns `this`. The store order (a zero between the two
// -1 stores, as fields) gives the original's -1 and 0 registers.
static P<Obj477564> Ctor_477564(P<Obj477564> self, u8 flag) {
    self->ax = -1;
    self->vtable = 0x00477564;
    self->f14 = 0;
    self->ay = -1;
    self->f4 = 1;
    self->f8 = 0;
    if (!flag) {
        self->f18 = 0;
        self->f1c = 2;
    } else {
        self->f18 = 2;
        self->f1c = 0;
    }
    return self;
}
DECOMP_THISCALL(0x0040b500, Ctor_477564);

// ---- More small ones ----

// True while the global mode at 4851F4 is 10.
static inline bool ModeIs10() { return G<u32>(0x004851f4) == 10; }

struct RefHolder {
    u32 vtable;  // 0
    u8 pad004[0x10];
    u32 target;  // 14
};
// 0040b550: deleting destructor of the class with vtable 00477564: drops the reference, then frees on flag bit 0.
static P<RefHolder> Ref_Delete(P<RefHolder> self, u32 flags) {
    self->vtable = 0x00477564;
    if (self->target != 0 && !ModeIs10()) {
        *P<s16>(self->target + 0x114) -= 1;
        self->target = 0;
    }
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0040b550, Ref_Delete);
