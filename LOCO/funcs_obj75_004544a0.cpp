// obj75_004544a0: object 75 of the game code, functions 004544a0..004545a0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
static const u32 SendMessageA = 0x00477260;

// 004544a0: if a window handle is held at +4, tell it 804h, close it (10h) and clear the handle.
static void Window_Close(P<u32> self) {
    if (self[1]) {
        call_import(SendMessageA, self[1], 0x804u, 0u, 0u);
        call_import(SendMessageA, self[1], 0x10u, 0u, 0u);
        self[1] = 0;
    }
}
DECOMP_THISCALL(0x004544a0, Window_Close);

// 004544e0: constructor of the window class with vtable 004784C8: its base (00405790 with -1,
// -1, 0, 0), clears seven fields, empties the rectangles at +B0h and +C0h, clears the byte at
// +ADh and the field at +8Ch.
struct Win4784c8 {
    u32 vtable;
    u8 pad[0x88];
    u32 field_8c;
    u8 pad2[0xc];
    u32 field_9c, field_a0, field_a4, field_a8;
    u8 pad3[1];
    u8 field_ad;
    u8 pad4[2];
    u8 rect_b0[0x10];
    u8 rect_c0[0x10];
    u32 field_d0;
    u8 pad5[4];
    u32 field_d8, field_dc;
};
static P<Win4784c8> Win4784c8_Construct(P<Win4784c8> self) {
    base_ctor(0x00405790, self, 0xffffffffu, 0xffffffffu, 0u, 0u);
    self->vtable = 0x004784c8;
    self->field_d0 = 0;
    self->field_9c = 0;
    self->field_dc = 0;
    self->field_d8 = 0;
    self->field_a0 = 0;
    self->field_a4 = 0;
    self->field_a8 = 0;
    call_import(0x00477350, self.a + 0xb0);
    call_import(0x00477350, self.a + 0xc0);
    self->field_ad = 0;
    self->field_8c = 0;
    return self;
}
DECOMP_CONSTRUCTOR(0x004544e0, Win4784c8_Construct);

// 00454580: scalar deleting destructor: runs 004545a0, frees when bit 0 is set.
// DECOMP_COMPILER_MADE M_004544e0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u8> ScalarDelete_004545a0(P<u8> self, u8 flags) {
    call_this(0x004545a0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00454580, ScalarDelete_004545a0);

// 004545a0: destructor of the window class with vtable 004784C8: deletes the object at +D0h and
// hands the one at +A0h to 00423d20 of the global 004FD220 (each cleared), calls slot 18h with
// (0, -1, 0), then runs its base's destructor (00405870).
static void Win4784c8_Destroy(P<u8> self) {
    *P<u32>(self) = 0x004784c8;
    P<u32> obj = *P<u32>(self + 0xd0);
    if (obj != 0) {
        call_virtual(obj, 0, 1u);
        *P<u32>(self + 0xd0) = 0;
    }
    if (*P<u32>(self + 0xa0) != 0) {
        call_this(0x00423d20, 0x004fd220u, *P<u32>(self + 0xa0));
        *P<u32>(self + 0xa0) = 0;
    }
    call_virtual(self, 0x18, 0u, 0xffffffffu, 0u);
    base_dtor(0x00405870, self);
}
DECOMP_DESTRUCTOR(0x004545a0, Win4784c8_Destroy);
