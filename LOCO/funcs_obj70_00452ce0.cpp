// obj70_00452ce0: object 70 of the game code, functions 00452ce0..00452d50; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 00452ce0: a named object: vtable, a copy of the name at offset 4 (up to the
// terminating zero, included), and 0 at 108h.
static P<u8> NamedObj_Ctor(P<u8> self, P<u8> name) {
    *P<u32>(self.a) = 0x004784bc;
    strcpy((char*)(self + 4).n(), (const char*)name.n());
    *P<u32>(self + 0x108) = 0;
    return self;
}
DECOMP_THISCALL(0x00452ce0, NamedObj_Ctor);

// 00452d30: scalar deleting destructors: set the vtable, free the
// object when bit 0 of the flag is set. Return `this`.
static P<u32> ScalarDelete_4784bc(P<u32> self, u8 flags) {
    self[0] = 0x004784bc;
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00452d30, ScalarDelete_4784bc);

// 00452d50: the base part of the named object below: just the vtable (EAX untouched).
static void Ctor_4784bc(P<u32> self) { self[0] = 0x004784bc; }
DECOMP_THISCALL(0x00452d50, Ctor_4784bc);
