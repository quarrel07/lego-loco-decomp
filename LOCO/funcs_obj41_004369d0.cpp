// obj41_004369d0: object 41 of the game code, functions 004369d0..00436b00; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
static const u32 SetRect = 0x00477384;

struct RectObjF {  // the rectangle object (vtable 00477820)
    u32 vtable;
    u32 flag4;  // +4
    Rect r;  // +8
    u8 flag18;  // +18h
    u8 pad19[3];
    u32 f1c, f20;  // +1Ch, +20h
};
// 004369d0: constructor of the rectangle object (vtable 00477820, see 00436a10
// and its relatives): an empty rectangle at +8, flags +4 = 1 and +18h = 1,
// +1Ch and +20h cleared. Returns `this`.
static P<RectObjF> RectObj_Ctor(P<RectObjF> self) {
    *P<u32>(self) = 0x00477820;
    self->f1c = 0;
    self->f20 = 0;
    self->flag4 = 1;
    call_import(SetRect, self.a + 8, 0, 0, 0, 0);
    self->flag18 = 1;
    return self;
}
DECOMP_CONSTRUCTOR(0x004369d0, RectObj_Ctor);

// 00436a00: vtable and a cleared flag at 18h (EAX untouched).
static void Ctor_477820(P<u8> self) {
    *P<u32>(self) = 0x00477820;
    self[0x18] = 0;
}
DECOMP_DESTRUCTOR(0x00436a00, Ctor_477820);

// Screen-space rectangle stored inside many game objects at offset 8:
// left, top, right, bottom (right and bottom are exclusive in ContainsPoint).
struct ObjRect {
    u32 vtable;
    u32 field_04;
    s32 left, top, right, bottom;  // +08..+14
};

// 00436a10: is (x, y) inside the object's rectangle?
static bool Obj_ContainsPoint(P<ObjRect> self, s32 x, s32 y) {
    if (x >= self->left && x < self->right && y >= self->top && y < self->bottom) return true;
    return false;
}
DECOMP_THISCALL(0x00436a10, Obj_ContainsPoint);

// 00436a40: converts screen coordinates to coordinates relative to the
// rectangle's top-left corner. Returns a point by value (a thiscall struct result:
// the caller's buffer is a hidden first argument, also returned in EAX).
static Point Obj_ToLocal(P<ObjRect> self, s32 x, s32 y) {
    Point p;
    p.x = x - self->left;
    p.y = y - self->top;
    return p;
}
DECOMP_THISCALL(0x00436a40, Obj_ToLocal);

// 00436a60: moves the object's rectangle (+8) so its top-left is at (x, y),
// keeping its size; the object is told (virtual slot 4) before and after.
static void Obj_MoveRectTo(P<u8> self, s32 x, s32 y) {
    call_virtual(self, 0x04);
    s32 left = *P<s32>(self + 0x8);
    s32 top = *P<s32>(self + 0xc);
    call_import(0x00477384, self + 8, x, y, *P<s32>(self + 0x10) + x - left, *P<s32>(self + 0x14) - top + y);
    call_virtual(self, 0x04);
}
DECOMP_THISCALL(0x00436a60, Obj_MoveRectTo);

// The screen-update manager is a global object at 004AAD08; its method 00455840
// marks the 16-pixel tiles under a rectangle (left, top, right, bottom) for redraw.
static const u32 g_screen_updates = 0x004aad08;
static const u32 ScreenUpdates_MarkRect = 0x00455840;

// 00436ab0: marks the object's rectangle (offset 8) for redraw. Returns nothing (EAX is
// what the marking call left).
static void Obj_MarkForRedraw(P<s32> self) {
    call_this(ScreenUpdates_MarkRect, g_screen_updates, *P<Rect>(self.a + 8));
}
DECOMP_THISCALL(0x00436ab0, Obj_MarkForRedraw);

// 00436ae0: calls the callback at +1Ch (cdecl) with (a, b) when there is one; true if called.
static bool Obj_CallCallback1C(P<u32> self, u32 a, u32 b) {
    if (self[0x1c / 4] != 0) {
        call_cdecl(self[0x1c / 4], a, b);
        return true;
    }
    return false;
}
DECOMP_THISCALL(0x00436ae0, Obj_CallCallback1C);

// 00436b00: the same with the callback at +20h.
static bool Obj_CallCallback20(P<u32> self, u32 a, u32 b) {
    if (self[0x20 / 4] != 0) {
        call_cdecl(self[0x20 / 4], a, b);
        return true;
    }
    return false;
}
DECOMP_THISCALL(0x00436b00, Obj_CallCallback20);
