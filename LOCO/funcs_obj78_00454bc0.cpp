// obj78_00454bc0: object 78 of the game code, functions 00454bc0..00454fe0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 00454bc0: if the object held at +14h has something at +10h, call its virtual
// slot 8; then clear +14h and +18h.
static void Holder_Release(P<u32> self) {
    P<u32> held(self[0x14 / 4]);
    if (held.a && held[0x10 / 4]) call_virtual(held, 8);
    self[0x14 / 4] = 0;
    self[0x18 / 4] = 0;
}
DECOMP_THISCALL(0x00454bc0, Holder_Release);

// 00454bf0: looks up the item whose id is at +1Ch in the table at 004855e8 and
// keeps it at +14h; if found, asks it (virtual slot 4) for a value, keeps that
// at +18h and returns whether it is nonzero.
static bool Holder_Acquire(P<u32> self) {
    P<u32> item = call_this(0x00446ea0, 0x004855e8u, self[0x1c / 4]);
    self[0x14 / 4] = item;
    if (!item.a) return false;
    u32 v = call_virtual(item, 4, 0u, 0u);
    self[0x18 / 4] = v;
    return v != 0;
}
DECOMP_THISCALL(0x00454bf0, Holder_Acquire);
static const u32 OffsetRect = 0x00477374;

// 00454c30: draws frame `frame` of the strip held at +14h onto the surface at
// +18h through 0042b050: the source rectangle starts as the frame size (the two
// 16-bit values at +14h/+16h of the strip's header) and is moved right by
// frame * width. The destination is the rectangle at +4; the target defaults to
// the global at 004fd3c4.
static void Strip_DrawFrame(P<u32> self, s32 frame, u32 target) {
    if (self[0x18 / 4]) {
        if (!target) target = G<u32>(0x004fd3c4);
        P<u8> hdr(self[0x14 / 4]);
        Rect r;
        r.left = 0;
        r.top = 0;
        r.right = *P<u16>(hdr + 0x14);
        r.bottom = *P<u16>(hdr + 0x16);
        if (frame) call_import(OffsetRect, PARAM_ADDR(r, 0), frame * *P<u16>(hdr + 0x14), 0u);
        call_this(0x0042b050, self[0x18 / 4], *P<Rect>(self + 1), target, r, 0u);
    }
}
DECOMP_THISCALL(0x00454c30, Strip_DrawFrame);

struct Obj478520 {  // vtable 00478520
    u32 vt;
    u8 pad4[0x18];
    u32 x1c;
    u32 x20;
    u8 pad24[0x18];
    u8 x3c;
    u8 pad3d[0x52484 - 0x3d];
    u32 x52484;
    u32 first;        // +52488h: 2Ch-byte object (0045cdf0, 7)
    u32 second;       // +5248Ch: 2Ch-byte object (0045cdf0, 8)
    u32 x52490;
    u32 table[0x1f];  // +52494h
    u8 x52510;
};

// 00454cf0: constructor of the class with vtable 00478520: its setup (00454fe0), then two
// 2Ch-byte objects (0045cdf0 with 7 and 8) at +52488h and +5248Ch, and its fields cleared.
static P<Obj478520> Obj478520_Construct(P<Obj478520> self) {
    *P<u32>(self) = 0x00478520;
    Obj478520* o = self.n();
    call_this(0x00454fe0, self);
    o->x1c = 0;
    o->x20 = 0;
    o->first = new_object(0x2c, 0x0045cdf0, 7u);
    o->second = new_object(0x2c, 0x0045cdf0, 8u);
    o->x52484 = 0;
    o->x3c = 0;
    o->x52510 = 0;
    mem_set(P<u32>(&o->table[0]), 0, 0x7c);
    return self;
}
DECOMP_THISCALL(0x00454cf0, Obj478520_Construct);

// 00454db0: scalar deleting destructor (vtable 00478520): frees when bit 0 is set. Returns `this`.
static P<u32> ScalarDelete_478520(P<u32> self, u8 flags) {
    self[0] = 0x00478520;
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00454db0, ScalarDelete_478520);

// 00454dd0: sets the vtable 00478520.
static void SetVtable_478520(P<u32> self) { self[0] = 0x00478520; }
DECOMP_THISCALL(0x00454dd0, SetVtable_478520);

// 00454de0: after 00454fe0, frees the three buffers held at +52488h, +5248Ch
// (objects: 0045ce10 then free) and +52484h (plain), clearing each pointer.
static void Buffers_Release(P<u8> self) {
    call_this(0x00454fe0, self);
    P<u8> a(*P<u32>(self + 0x52488));
    if (a.a) {
        call_this(0x0045ce10, a);
        rt_call(0x00465cd0, a);
        *P<u32>(self + 0x52488) = 0;
    }
    P<u8> b(*P<u32>(self + 0x5248c));
    if (b.a) {
        call_this(0x0045ce10, b);
        rt_call(0x00465cd0, b);
        *P<u32>(self + 0x5248c) = 0;
    }
    if (*P<u32>(self + 0x52484)) {
        rt_call(0x00465cd0, *P<u32>(self + 0x52484));
        *P<u32>(self + 0x52484) = 0;
    }
}
DECOMP_THISCALL(0x00454de0, Buffers_Release);

struct Viewport {
    u32 pad0;
    s32 width;      // 04
    s32 height;     // 08
    s32 x0;         // 0c
    s32 y0;         // 10
    s32 x1;         // 14
    s32 y1;         // 18
    s32 u0;         // 1c
    s32 v0;         // 20
    s32 half_w;     // 24
    s32 half_h;     // 28
    s32 mid_x;      // 2c
    s32 mid_y;      // 30
    u8 pad34[0x3e - 0x34];
    s16 cols;       // 3e
    s16 rows;       // 40
    u8 pad42[0x52484 - 0x42];
    u32 mask;       // 52484
};

// 00454e60: sets the view size (the game's screen size when it is 400h..500h wide and the flag is 0, else
// 400h by 300h; clamped to 500h by 400h), the derived halves and middle (from the rectangle at 00485220),
// the 16-pixel cell counts, and reallocates the all-ones bit mask (one bit per cell, plus a byte) at +52484h.
static void Viewport_Resize(P<Viewport> self, s8 flag) {
    if (flag == 0) {
        s32 g = G<s32>(0x004851d8);
        if (g < 0x400) {
            self->width = 0x400;
            self->height = 0x300;
        } else if (g > 0x500) {
            self->width = 0x500;
            self->height = 0x400;
        } else {
            self->width = g;
            self->height = G<s32>(0x00485214);
        }
    } else {
        self->width = 0x400;
        self->height = 0x300;
    }
    s32 w = self->width;
    s32 h = self->height;
    self->x0 = 0;
    self->y0 = 0;
    self->half_w = w / 2;
    self->x1 = w;
    self->y1 = h;
    self->u0 = 0;
    self->v0 = 0;
    self->half_h = h / 2;
    self->mid_x = (G<s32>(0x00485228) - G<s32>(0x00485220)) / 2 + G<s32>(0x00485220);
    self->mid_y = (G<s32>(0x0048522c) - G<s32>(0x00485224)) / 2 + G<s32>(0x00485224);
    self->cols = (s16)(w / 16);
    self->rows = (s16)(h / 16);
    if (self->mask != 0) {
        rt_call(0x00465cd0, self->mask);
        self->mask = 0;
    }
    self->mask = rt_call(0x00465ce0, (u32)((s32)self->cols * (s32)self->rows / 8 + 1));
    if (self->mask != 0) {
        mem_set(self->mask, 0xff, (u32)((s32)self->cols * (s32)self->rows / 8 + 1));
    }
}
DECOMP_THISCALL(0x00454e60, Viewport_Resize);

// 00454fa0: centers the object in the view: its position (+1Ch, +20h) plus
// the view's origin (00485220, 00485224) plus half the view's size (the
// rectangle 00485220..0048522C; halved rounding toward zero). Results go to
// +2Ch and +30h; the second is also the return value.
static u32 Obj_CenterInView(P<u32> self) {
    P<s32> s = self;
    s[0x2c / 4] = (G<s32>(0x00485228) - G<s32>(0x00485220)) / 2 + s[0x1c / 4] + G<s32>(0x00485220);
    return s[0x30 / 4] = (G<s32>(0x0048522c) - G<s32>(0x00485224)) / 2 + s[0x20 / 4] + G<s32>(0x00485224);
}
DECOMP_THISCALL(0x00454fa0, Obj_CenterInView);
// DECOMP_SYMBOLS 64: STAND-IN, register choices of 00454fe0 with the library functions named (the names and functions before it set them)

// 00437ea0 and 00454fe0 test the game mode global 004851F4.
static inline bool ModeIs(s32 mode) { return G<s32>(0x004851f4) == mode; }

struct Window8 { u8 pad[8]; u32 hwnd; };
#pragma pack(1)
struct Grid {
    u8 pad0[0x3e];
    s16 width;  // +3Eh
    s16 height;  // +40h
    u8 pad1[2];
    u32 cleared[0x14910];  // +44h
    u32 mask;  // +52484h
};
#pragma pack()
static void Grid_Reset(P<Grid> self) {
    call_this(0x00411580, 0x004854c8u);
    call_this(0x0044d9b0, 0x004a98b0u);
    call_this(0x00423d00, 0x004fd220u);
    call_this(0x0041e100, 0x004a9990u);
    mem_set((u32)P<u32>(self->cleared), 0, 0x14910 * 4);
    if (self->mask != 0) {
        mem_set(self->mask, 0xff, (self->height * self->width) / 8 + 1);
    }
    P<s8> row = (u32)self + 0x81;
    s32 x = 0x41;
    do {
        s32 y = 0x51;
        P<s8> cell = row;
        do {
            cell[-1] = 0xff;
            cell[0] = 0xff;
            cell += 0x1040;
            y--;
        } while (y != 0);
        row += 0x40;
        x--;
    } while (x != 0);
    if (G<u32>(0x004aa4a0) != 0 && P<Window8>(G<u32>(0x004aa4a0))->hwnd != 0 && !ModeIs(1)) {
        call_import(0x00477308, P<Window8>(G<u32>(0x004aa4a0))->hwnd, 0u, 0u);
        call_import(0x0047730c, P<Window8>(G<u32>(0x004aa4a0))->hwnd);
    }
}
DECOMP_THISCALL(0x00454fe0, Grid_Reset);
