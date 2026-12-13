// obj16_00412620: object 16 of the game code, functions 00412620..00412660; where it starts: guess (config/files.tsv)
#include "game/functions.h"

// ---- Constructors (each sets its class's vtable; they return `this`) ----

// 00412620: four fields set to -1.
P<u32> Ctor_477840(P<u32> self) {
    self[0] = 0x00477840;
    for (int i = 1; i <= 4; i++) self[i] = 0xffffffffu;
    return self;
}
DECOMP_THISCALL(0x00412620, Ctor_477840);

// 00412640: sets the vtable to 00477840; frees when bit 0 of flags is set.
u32 Obj477840_Delete(P<u8> self, u32 flags) {
    *P<u32>(self) = 0x00477840;
    if (flags & 1) crt_delete(self);
    return self;
}
DECOMP_THISCALL(0x00412640, Obj477840_Delete);

// 00412660: sets the vtable to 00477840.
void Obj477840_SetVtable(P<u8> self) { *P<u32>(self) = 0x00477840; }
DECOMP_THISCALL(0x00412660, Obj477840_SetVtable);
