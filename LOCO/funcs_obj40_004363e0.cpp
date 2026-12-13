// obj40_004363e0: object 40 of the game code, functions 004363e0..004369a0; where it starts: guess (config/files.tsv)
#include "game/functions.h"

// 004363e0: scalar deleting destructor.
// DECOMP_COMPILER_MADE M_004533f0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
P<u32> Delete_Via004533f0(P<u32> self, u8 flags) {
    Obj4780b8_Destroy(self);
    if ((flags & 1) != 0) crt_delete(self);
    return self;
}
DECOMP_THISCALL(0x004363e0, Delete_Via004533f0);

// 00436400: the same for the class with vtable 00478118 (setup 00436490).
P<u8> Obj478118_Construct(P<u8> self, u32 a, u32 b) {
    base_ctor(OwnerObj_Construct, self, a, 0u, 1u);
    *P<u32>(self) = 0x00478118;
    TrainData_Load(self, a, b);
    return self;
}
DECOMP_CONSTRUCTOR(0x00436400, Obj478118_Construct);

// 00436460: scalar deleting destructor.
// DECOMP_COMPILER_MADE M_00436400: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
P<u32> Delete_Via00436480(P<u32> self, u8 flags) {
    Obj_Dtor478118(self);
    if ((flags & 1) != 0) crt_delete(self);
    return self;
}
DECOMP_THISCALL(0x00436460, Delete_Via00436480);

// 00436480: sets the vtable (00478118) and runs the base destructor body (00424ba0).
void Obj_Dtor478118(P<u32> self) {
    *P<u32>(self) = 0x00478118;
    base_dtor(OwnerObj_Release, self);
}
DECOMP_DESTRUCTOR(0x00436480, Obj_Dtor478118);

static inline bool Archive_Open() { return G<u32>(0x00485600) != 0; }

struct TrainSlot {
    u8 pad0[8];
    s32 load;           // +8
    s16 car;            // +Ch
    u8 pade[0x18 - 0xe];
};

struct TrainData {
    u32 vtbl;
    u8 pad4[0x1a - 4];
    u16 slots;          // +1Ah
    u8 pad1c[4];
    P<TrainSlot> slot;  // +20h
    u8 pad24[0x32 - 0x24];
    s16 x32;
    s16 x34;
    u8 pad36[0x48 - 0x36];
    char picture[0x162 - 0x48];     // +48h: "<dir><name>.bmp"
    u8 loaded;                      // +162h
    u8 pad163[5];
    u8 x168;
    u8 x169;
    u8 x16a;
    u8 x16b;
    u8 x16c;
    u8 pad16d[3];
    u32 x170;
    u32 x174;
};

static inline bool Pair_IsZero(s16 a, s16 b) {
    return a == 0 && b == 0;
}

// 00436490: loads the train data `name` ("<dir><name>.dat", picture at +48h) from the open archive
// (0045cd00, a reader 00464490 deleted after) and then from disk through an ifstream, each read by
// virtual slot 0Ch and checked by 00424e00; then empties the loads of the first 4 slots, numbers the
// cars of the first 8 (those not -1), and makes a zero +32h/+34h pair 0, 8.
void TrainData_Load(P<TrainData> self, u32, u32 name) {
    StackBuf size(4);
    LocalObjectV file(0x5c, 0xc, 0x00463890, 0x00463a80, 0x00464620);
    StackBuf entry_name(0x108);
    StackBuf path(0x108);
    self->x168 = 0;
    self->x169 = 0;
    self->x174 = 0;
    self->x170 = 0x4d;
    self->x16a = 8;
    self->x16b = 0xff;
    self->x16c = 0;
    self->loaded = 0;
    if (name == 0) return;
    crt_sprintf(path.a, 0x0047e368u, 0x004a99c8u, name);
    crt_sprintf((u32)P<char>(self->picture), 0x0047e35cu, 0x004a99c8u, name);
    if (Archive_Open()) {
        crt_sprintf(entry_name.a, 0x0047e354u, name);
        u32 entry = ResourceFile_Load(0x00485600u, entry_name.a, size.a);
        if (entry != 0) {
            u32 r = new_object(0x5c, 0x00464490, entry, *P<u32>(size.a), 1u);
            if (r != 0) {
                self->loaded = call_virtual<bool>(self, 0xc, r);
                self->loaded = self->loaded && AnimDef_Read(self, r);
                call_virtual(r + *P<u32>(*P<u32>(r) + 4), 0, 1u);
            }
            crt_free(entry);
        }
    }
    IFStream_Open(file.a, path.a, 0x20u, G<u32>(0x00479190));
    if (*P<s32>(*P<u32>(*P<u32>(*P<u32>(file.a) + 4) + file.a + 4) + 0x4c) != -1) {
        self->loaded = call_virtual<bool>(self, 0xc, file.a);
        self->loaded = self->loaded && AnimDef_Read(self, file.a);
        IFStream_Close(file.a);
    }
    s16 i;
    for (i = 0; i < self->slots && i < 4; i++) {
        P<s32> load = &self->slot[i].load;
        if (*load > 0) {
            *load = 0;
            self->loaded = 0;
        }
    }
    for (i = 0; i < self->slots && i < 8; i++) {
        P<s16> car = &self->slot[i].car;
        if (*car != i && *car != -1) *car = i;
    }
    if (Pair_IsZero(self->x32, self->x34)) {
        self->x32 = 0;
        self->x34 = 8;
    }
}
DECOMP_THISCALL(0x00436490, TrainData_Load);
// 00436750: reads a unit's properties from a stream: tokens until the end token
// 0047e3cc, filling walk speed (+168h, +169h), employable (+16Ch), ground width
// (+16Ah), spawn limit (+16Bh), the 'M'/'F' kind (+170h) and a pick-up sound id (+174h).
bool Unit_ReadProperties(P<u8> self, P<u32> stream) {
    StackBuf val(2);
    volatile bool ok = false;
    u32 male = 0x4d, female = 0x46;
    if ((*P<u8>(*P<u32>(*stream + 4) + 8 + stream.a) & 4) == 0) {
        ok = true;
        StackBuf tokb(0x108);
        IStream_ReadWord(stream, tokb.a);
        u32 r = crt_stricmp(tokb.a, 0x0047e3ccu);
        while (r != 0 && (*P<u8>(*P<u32>(*stream + 4) + 8 + stream.a) & 1) == 0) {
            if (crt_stricmp(tokb.a, 0x0047e990u) == 0) {
                IStream_ReadU16(stream, val.a);
                self[0x168] = *P<u8>(val.a);
                IStream_ReadU16(stream, val.a);
                self[0x169] = *P<u8>(val.a);
            } else if (crt_stricmp(tokb.a, 0x0047e984u) == 0) {
                IStream_ReadU16(stream, val.a);
                self[0x16c] = *P<u8>(val.a);
            } else if (crt_stricmp(tokb.a, 0x0047e980u) == 0) {
                IStream_ReadWord(stream, tokb.a);
                if (crt_toupper((s32)(s8)*P<u8>(tokb.a)) == male) *P<u32>(self.a + 0x170) = male;
                else *P<u32>(self.a + 0x170) = female;
            } else if (crt_stricmp(tokb.a, 0x0047e974u) == 0) {
                IStream_ReadU16(stream, val.a);
                self[0x16a] = *P<u8>(val.a);
            } else if (crt_stricmp(tokb.a, 0x0047e968u) == 0) {
                IStream_ReadU16(stream, val.a);
                self[0x16b] = *P<u8>(val.a);
            } else if (crt_stricmp(tokb.a, 0x0047e958u) == 0) {
                IStream_ReadS32(stream, self.a + 0x174);
            }
            IStream_ReadWord(stream, tokb.a);
            r = crt_stricmp(tokb.a, 0x0047e3ccu);
        }
        if (crt_stricmp(tokb.a, 0x0047e3ccu) != 0) ok = false;
    }
    return ok;
}
DECOMP_THISCALL(0x00436750, Unit_ReadProperties);

// 00436960: finds the record for the id at +174h in the table at 004855e8,
// notifies it (00448d60) when found, then continues with the base (00425670).
void Obj_NotifyRecordThenBase(P<u8> self, u32 a, u32 b) {
    u32 rec = Obj_GetSlot(0x004855e8u, *P<u32>(self + 0x174));
    if (rec != 0) Sound_Load(rec);
    Sheet_Load(self, a, b);
}
DECOMP_THISCALL(0x00436960, Obj_NotifyRecordThenBase);

// 004369a0: like 00436960 with no extra arguments: notifies the record
// (00448ee0), then continues with the base (004257f0).
void Obj_NotifyRecordThenBase2(P<u8> self) {
    u32 rec = Obj_GetSlot(0x004855e8u, *P<u32>(self + 0x174));
    if (rec != 0) Obj_Unuse(rec);
    Win17_Tick(self);
}
DECOMP_THISCALL(0x004369a0, Obj_NotifyRecordThenBase2);
