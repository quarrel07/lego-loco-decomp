// obj21_00418340: object 21 of the game code, functions 00418340..00419b10; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

struct Swatch {  // a palette swatch: its rectangle at +4
    u32 vt;
    Rect area;  // +4
};
struct Rgb3 {
    u8 r, g, b;
};
struct PaintTarget {
    u8 pad0[0x40];
    u8 r, g, b;  // +40h
};
struct Palette {
    u32 vt;
    u32 p4;
    u32 window;  // +8
    u8 padc[0x184 - 0xc];
    P<PaintTarget> target;  // +184h
    u8 pad188[0x1f4 - 0x188];
    P<Swatch> swatches[10];  // +1F4h
    u8 pad21c[0x22c - 0x21c];
    Rgb3 colors[10];  // +22Ch
    u8 pad24a[0x298 - 0x24a];
    u32 r;  // +298h
    u32 g;  // +29Ch
    u32 b;  // +2A0h
};

// 00418340: a click at (x, y) on the color palette: finds which of the ten swatches (+1F4h) holds the
// point, presses it (00454c30), redraws, waits 150 ms, loads the swatch's color (+22Ch, three bytes
// each) into +298h, +29Ch and +2A0h, applies it (00418780) and, when there is a target object (+184h),
// copies it to +40h..+42h of that (004189a0); then releases all swatches and redraws.
static void Palette_Click(P<Palette> self, s32 x, s32 y) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (call_import(0x0047734c, P<Rect>(&self->swatches[i]->area), x, y) != 0) goto found;
    }
    return;
found:
    call_this(0x00454c30, self->swatches[i], 1u, 0u);
    call_this(0x00426b90, self, self->window, 0u, 0u, 0u);
    call_import(0x004770c4, 0x96u);
    self->r = self->colors[i].r;
    self->g = self->colors[i].g;
    self->b = self->colors[i].b;
    call_this(0x00418780, self, 1u);
    if (self->target != 0) {
        self->target->r = (u8)self->r;
        self->target->g = (u8)self->g;
        self->target->b = (u8)self->b;
        call_this(0x004189a0, self);
    }
    for (s32 k = 0; k < 10; k++) call_this(0x00454c30, self->swatches[k], 0u, 0u);
    call_this(0x00426b90, self, self->window, 0u, 0u, 0u);
}
DECOMP_THISCALL(0x00418340, Palette_Click);

struct GaugesF {  // the gauge window's fields that the compiler must see as named (see 00418450)
    u8 pad0[0xec];
    u32 mode;
    u8 pad1[0x18c - 0xf0];
    u32 timer;
    u8 pad2[0x24c - 0x190];
    u32 step_timer;  // +24Ch: the 100 ms adjust timer
    s32 which;  // +250h: the level being adjusted
    u8 raise;  // +254h: raising (else lowering)
    u8 pad3[0x298 - 0x255];
    s32 level[3];  // +298h: the three levels (0..255)
};
static const u32 KillTimer = 0x004772f0;
static const u32 SetTimer = 0x00477300;

// 00418450: starts adjusting one of the three levels (which: 0 at +298h, 1 at +29ch, 2 at +2a0h; raise when
// the flag is set, else lower): stops the timer at +18Ch, remembers which and the direction (+250h, +254h),
// starts the 100 ms timer 4Dh (+24Ch) when none runs, resets the matching button (+2a4h / +2a8h / +2ach),
// steps the level by 6 within 0..255 (playing sound 5279h at the position when the cooldown at +198h is
// over), redraws the gauges, copies the three levels to the record at +184h and redraws.
static void Gauges_Adjust(P<u8> self, s32 which, u8 raise, u32 x, u32 y) {
    P<GaugesF>(self)->mode = 5;
    if (P<GaugesF>(self)->timer != 0) {
        call_import(KillTimer, *P<u32>(self + 8), P<GaugesF>(self)->timer);
        *P<u32>(self + 0x18c) = 0;
    }
    P<GaugesF>(self)->which = which;
    P<GaugesF>(self)->raise = raise;
    if (P<GaugesF>(self)->step_timer == 0) *P<u32>(self + 0x24c) = call_import(SetTimer, *P<u32>(self + 8), 0x4du, 100u, 0u);
    switch (which) {
    case 2:
        call_this(0x00454c30, *P<u32>(self + 0x2ac), 1u, 0u);
        call_this(0x00426b90, self, *P<u32>(self + 8), 0u, 0u, 0u);
        if (*P<s32>(self + 0x2a0) < 0xff && raise != 0) {
            if (*P<s32>(self + 0x198) <= 0) {
                *P<u32>(self + 0x198) = 10;
                call_this(0x004479d0, 0x004855e8u, 0x5279u, x, y, 4u);
            }
            *P<s32>(self + 0x2a0) += 6;
        } else if (*P<s32>(self + 0x2a0) > 0 && raise == 0) {
            if (*P<s32>(self + 0x198) <= 0) {
                *P<u32>(self + 0x198) = 10;
                call_this(0x004479d0, 0x004855e8u, 0x5279u, x, y, 4u);
            }
            *P<s32>(self + 0x2a0) += -6;
        }
        break;
    case 1:
        call_this(0x00454c30, *P<u32>(self + 0x2a8), 1u, 0u);
        call_this(0x00426b90, self, *P<u32>(self + 8), 0u, 0u, 0u);
        if (*P<s32>(self + 0x29c) < 0xff && raise != 0) {
            if (*P<s32>(self + 0x198) <= 0) {
                *P<u32>(self + 0x198) = 10;
                call_this(0x004479d0, 0x004855e8u, 0x5279u, x, y, 4u);
            }
            *P<s32>(self + 0x29c) += 6;
        } else if (*P<s32>(self + 0x29c) > 0 && raise == 0) {
            if (*P<s32>(self + 0x198) <= 0) {
                *P<u32>(self + 0x198) = 10;
                call_this(0x004479d0, 0x004855e8u, 0x5279u, x, y, 4u);
            }
            *P<s32>(self + 0x29c) += -6;
        }
        break;
    case 0:
        call_this(0x00454c30, *P<u32>(self + 0x2a4), 1u, 0u);
        call_this(0x00426b90, self, *P<u32>(self + 8), 0u, 0u, 0u);
        if (*P<s32>(self + 0x298) < 0xff && raise != 0) {
            if (*P<s32>(self + 0x198) <= 0) {
                *P<u32>(self + 0x198) = 10;
                call_this(0x004479d0, 0x004855e8u, 0x5279u, x, y, 4u);
            }
            P<GaugesF>(self)->level[0] += 6;
        } else if (*P<s32>(self + 0x298) > 0 && raise == 0) {
            if (*P<s32>(self + 0x198) <= 0) {
                *P<u32>(self + 0x198) = 10;
                call_this(0x004479d0, 0x004855e8u, 0x5279u, x, y, 4u);
            }
            P<GaugesF>(self)->level[0] += -6;
        }
        break;
    }
    if (*P<s32>(self + 0x2a0) < 0) *P<s32>(self + 0x2a0) = 0;
    if (*P<s32>(self + 0x298) < 0) *P<s32>(self + 0x298) = 0;
    if (*P<s32>(self + 0x29c) < 0) *P<s32>(self + 0x29c) = 0;
    if (*P<s32>(self + 0x2a0) > 0xff) *P<s32>(self + 0x2a0) = 0xff;
    if (*P<s32>(self + 0x298) > 0xff) *P<s32>(self + 0x298) = 0xff;
    if (*P<s32>(self + 0x29c) > 0xff) *P<s32>(self + 0x29c) = 0xff;
    call_this(0x00418780, self, 0u);
    if (*P<u32>(self + 0x184) != 0) {
        *P<u8>(*P<u32>(self + 0x184) + 0x40) = self[0x298];
        *P<u8>(*P<u32>(self + 0x184) + 0x41) = self[0x29c];
        *P<u8>(*P<u32>(self + 0x184) + 0x42) = self[0x2a0];
    }
    call_this(0x004189a0, self);
    call_this(0x00426b90, self, *P<u32>(self + 8), 0u, 0u, 0u);
}
DECOMP_THISCALL(0x00418450, Gauges_Adjust);

static const u32 GetStockObject = 0x00477074;  // import table slots
static const u32 CreateSolidBrush = 0x00477070;
static const u32 FillRect = 0x004772e8;
static const u32 DeleteObject = 0x00477048;

// 00418780: redraws three level bars (rectangles at +258h, +268h, +278h; levels +298h, +29ch, +2a0h as a
// percentage of the scale taken from +25ch / +264h): each bar's background is filled with the stock brush,
// then its filled part (at least 1 pixel high, from the bottom) with red, yellow and blue; the window is
// redrawn through 00426b90 and, when the flag is set, the three buttons at +2a4h, +2a8h and +2ach reset.
static void Gauges_Draw(P<u8> self, u8 resetButtons) {
    u32 background = call_import(GetStockObject, 4u);
    u32 red = call_import(CreateSolidBrush, 0xffu);
    u32 yellow = call_import(CreateSolidBrush, 0xffffu);
    u32 blue = call_import(CreateSolidBrush, 0xff0000u);
    s32 scale = ((*P<s32>(self + 0x264) - *P<s32>(self + 0x25c)) * 100) / 0xff;
    u32 dc = call_this(0x00426b00, self, *P<u32>(self + 8));
    StackBuf bar(16);
    call_import(FillRect, dc, self + 0x258, background);
    if (*P<s32>(self + 0x298) != 0) {
        s32 height = (scale * *P<s32>(self + 0x298)) / 100;
        if (height == 0) height = 1;
        *P<Rect>(bar.a) = *P<Rect>(self + 0x258);
        P<Rect>(bar.a)->top = P<Rect>(bar.a)->bottom - height;
        call_import(FillRect, dc, bar.a, red);
    }
    call_import(FillRect, dc, self + 0x268, background);
    if (*P<s32>(self + 0x29c) != 0) {
        s32 height = (scale * *P<s32>(self + 0x29c)) / 100;
        if (height == 0) height = 1;
        *P<Rect>(bar.a) = *P<Rect>(self + 0x268);
        P<Rect>(bar.a)->top = P<Rect>(bar.a)->bottom - height;
        call_import(FillRect, dc, bar.a, yellow);
    }
    call_import(FillRect, dc, self + 0x278, background);
    if (*P<s32>(self + 0x2a0) != 0) {
        s32 height = (scale * *P<s32>(self + 0x2a0)) / 100;
        if (height == 0) height = 1;
        *P<Rect>(bar.a) = *P<Rect>(self + 0x278);
        P<Rect>(bar.a)->top = P<Rect>(bar.a)->bottom - height;
        call_import(FillRect, dc, bar.a, blue);
    }
    call_import(DeleteObject, background);
    call_import(DeleteObject, red);
    call_import(DeleteObject, yellow);
    call_import(DeleteObject, blue);
    call_this(0x00426b90, self, *P<u32>(self + 8), dc, 1u, 0u);
    if (resetButtons != 0) {
        call_this(0x00454c30, *P<u32>(self + 0x2a4), 0u, 0u);
        call_this(0x00454c30, *P<u32>(self + 0x2a8), 0u, 0u);
        call_this(0x00454c30, *P<u32>(self + 0x2ac), 0u, 0u);
    }
}
DECOMP_THISCALL(0x00418780, Gauges_Draw);

struct Frame189 {
    u8 pad0[8];
    u32 f8;  // +8
    u8 pad0c[0x138 - 0x0c];
    u8 clip[16];  // +138h
    u8 pad148[0x184 - 0x148];
    u32 image;  // +184h
    u8 f188;    // +188h
    u8 pad189[0x1a0 - 0x189];
    Rect box;  // +1A0h
    u8 pad1b0[0x1d8 - 0x1b0];
    s32 dx, dy;  // +1D8h
    u8 pad1e0[0x1e8 - 0x1e0];
    u32 surface;  // +1E8h
};

// 004189a0: draws the frame's surface piece (0042b050): its box (+1A0h) raised 0Bh, placed at the
// shift (+1D8h, +1DCh); then its image (004437c0) when it has one. The box copied as a struct gives
// the original's pointer register and frame slots; y declared before x gives its register order.
static void Frame_Draw(P<Frame189> self) {
    Rect src = *P<Rect>(&self->box);
    src.top -= 0xb;
    s32 y = self->dy + src.top;
    s32 x = self->dx + src.left;
    call_this(0x0042b050, self->surface, src, G<u32>(0x004fd3c4), Rect(x, y, src.right + x - src.left, src.bottom + y - src.top), 1u);
    if (self->image != 0) {
        call_this(0x004437c0, G<u32>(0x004fd3b0), (u8)self->f188, self->image, G<u32>(0x004fd3c4), *P<Rect>(&self->box), self->f8, P<u8>(&self->clip[0]));
    }
}
DECOMP_THISCALL(0x004189a0, Frame_Draw);
#ifdef __clang__
// Mac port: the strip's rectangle r is used field by field, so it gets references into its arena slot
// (this file only, as an earlier source file does).
namespace {
template <class T> struct FieldVar;
template <> struct FieldVar<Rect> : StackBuf {
    s32 &left, &top, &right, &bottom;
    FieldVar() : StackBuf(16), left(P<Rect>(a)->left), top(P<Rect>(a)->top), right(P<Rect>(a)->right),
                 bottom(P<Rect>(a)->bottom) {}
};
}  // namespace
#define StackVar FieldVar
#endif
struct StripRectBuilt {
    s32 left, top, right, bottom;
    StripRectBuilt(s32 l, s32 t, s32 r, s32 b) { left = l; top = t; right = r; bottom = b; }
    operator Rect() const { Rect r; r.left = left; r.right = right; r.top = top; r.bottom = bottom; return r; }
};
struct StripPic {
    u8 pad0[0x16];
    u16 h;  // +16h
};
struct StripBar {  // the bar under the strip
    u8 pad0[8];
    s32 height;  // +8
    u8 pad1[0x14 - 0xc];
    P<StripPic> pic;  // +14h
    u32 image;  // +18h
};
struct StripItem {  // a picture in the strip
    u8 pad0[8];
    u32 w;  // +8
    u32 h;  // +0Ch
};
struct StripPanel {  // the picture strip panel
    u8 pad0[0x188];
    u8 active;  // +188h
    u8 pad1[0x1b0 - 0x189];
    Rect area;  // +1B0h
    u8 pad2[0x1d8 - 0x1c0];
    s32 off_x;  // +1D8h
    s32 off_y;  // +1DCh
    u8 pad3[0x1e8 - 0x1e0];
    u32 image;  // +1E8h
    u8 pad4[0x2b4 - 0x1ec];
    u8 can_back;  // +2B4h
    u8 can_next;  // +2B5h
    u8 pad5[2];
    s32 last;  // +2B8h
    s32 first;  // +2BCh
    u8 pad6[0x2f0 - 0x2c0];
    u32 next_button;  // +2F0h
    u32 back_button;  // +2F4h
    u8 pad7[0x37c - 0x2f8];
    P<StripBar> bar;  // +37Ch
    u8 pad8[0x38c - 0x380];
    Rect slots[16];  // +38Ch: where each shown item was drawn
    P<StripItem> items[1];  // +48Ch
};

static inline void Strip_BlitMoved(StripPanel* s, Rect from, u32 at, u32 flag) {
    P<Rect>(at)->left = from.left + s->off_x;
    P<Rect>(at)->right = from.right + s->off_x;
    P<Rect>(at)->top = from.top + s->off_y;
    P<Rect>(at)->bottom = from.bottom + s->off_y;
    call_this(0x0042b050, s->image, from, G<u32>(0x004fd3c4), *P<Rect>(at), flag);
}
// 00418a90: draws the strip into `target` (the screen when 0): the background (or, when `direct`, a fill of the
// transparent color) and the bar, then the items `first`..`last` from the right edge leftwards, 10 apart, each
// scaled to the bar (00418a90 keeps where it drew them), then the two arrow buttons (off when they can't move)
static void Strip_Draw(StripPanel* self, u32 target, u8 direct) {
    StackVar<Rect> r;
    StackBuf fx(0x64);
    if (target == 0) {
        target = G<u32>(0x004fd3c4);
        direct = 0;
    }
    if (direct == 0) {
        Strip_BlitMoved(self, StripRectBuilt(self->area.left, self->area.top, self->area.right, self->bar->height + 1), r.a, 1u);
    } else {
        *P<u32>(fx.a) = 100;
        if (G<u32>(0x00485274) == 0x22b) *P<u32>(fx.a + 0x50) = 0x7c1f;
        else *P<u32>(fx.a + 0x50) = G<u32>(0x00485274) != 0x235 ? 0xff00ffu : 0xf81fu;
        call_iface(target, 0x14, 0u, 0u, 0u, 0x1000400u, fx.a);
    }
    if (direct == 0) {
        call_this(0x00454c30, self->bar, 0u, 0u);
    } else {
        s32 w = self->area.right - self->area.left;
        s32 hh = self->area.bottom - self->area.top;
        u32 ih = self->bar->pic->h;
        Rect from = {0, (s32)(hh - ih), w, hh};
        call_this(0x0042b050, self->bar->image, from, target, Rect(0, 0, w, ih), 0u);
    }
    if (self->first >= 0 && self->last >= 0) {
        if (direct) r.right = self->area.right - self->area.left;
        else r.right = self->area.right;
        r.right -= 4;
        s32 i = self->first;
        if (i <= self->last) {
            P<StripItem>* at = &self->items[i];
            do {
                r.bottom = self->area.bottom;
                if (direct) r.bottom -= self->area.top;
                u32 w = (*at)->w;
                r.left = r.right - w;
                u32 h = (*at)->h;
                Rect src;
                if ((h >> 2) * 3 < 0x38) {
                    r.bottom = r.bottom - 0x1c + (h >> 2);
                    r.top = r.bottom - h;
                    src.left = 0;
                    src.right = w;
                    src.top = 0;
                    src.bottom = h;
                } else if ((h / 3) * 2 < 0x38) {
                    r.bottom = r.bottom - 0x1c + h / 3;
                    r.top = r.bottom - h;
                    src.left = 0;
                    src.right = w;
                    src.top = 0;
                    src.bottom = h;
                } else if ((h & ~1u) < 0x70) {
                    r.bottom = r.bottom - 0x1c + (h >> 1);
                    r.top = r.bottom - h;
                    src.left = 0;
                    src.right = w;
                    src.top = 0;
                    src.bottom = h;
                } else if (h < 0x54) {
                    r.top = r.bottom - h;
                    src.left = 0;
                    src.right = w;
                    src.top = 0;
                    src.bottom = h;
                } else {
                    r.top = r.bottom - 0x54;
                    src.left = 0;
                    src.right = w;
                    src.top = h - 0x54;
                    src.bottom = h;
                }
                call_this(0x0042b050, *at, *P<Rect>(r.a), target, src, 0u);
                self->slots[i++ - self->first] = *P<Rect>(r.a);
                r.right = r.left - 10;
                at++;
            } while (i <= self->last);
        }
    }
    if (direct == 0) {
        if (self->can_back && self->active) call_this(0x00454c30, self->back_button, 0u, 0u);
        else call_this(0x00454c30, self->back_button, 2u, 0u);
        if (self->can_next && self->active) call_this(0x00454c30, self->next_button, 0u, 0u);
        else call_this(0x00454c30, self->next_button, 2u, 0u);
    }
}
DECOMP_THISCALL(0x00418a90, Strip_Draw);
#pragma pack(1)
struct SlideScreen {
    u32 vtbl;
    u32 _4;
    u32 hwnd;               // +8
    u8 _c[0x60 - 0xc];
    u32 x60;                // +60
    u32 x64;                // +64
    u8 _68[0x1b0 - 0x68];
    Rect area;              // +1B0
    u32 panel;              // +1C0
    u8 _1c4[0x37c - 0x1c4];
    u32 caption;            // +37C
    u8 _380[0x58c - 0x380];
    u32 flipped;            // +58C
    u32 surface_a;          // +590
    u8 a_shown;             // +594
    u8 _595[3];
    u32 surface_b;          // +598
    u8 b_shown;             // +59C
};
#pragma pack()

// 00418e20: slides between the two full-screen pictures (+590h, +598h) four pixels a step from
// one side (direction from the first argument), blitting both parts each step with short sleeps
// that slow down towards the end; then redraws everything and enables the window again.
struct RectBuilt {
    s32 left, top, right, bottom;
    RectBuilt(s32 l, s32 t, s32 r, s32 b) { top = t; left = l; bottom = b; right = r; }
};
static void SlideScreen_Swap(P<SlideScreen> self, u8 from_left, u32 /*unused*/) {
    call_import(0x00477304, self->hwnd, 0u);
    call_this(0x00454c30, self->panel, 1u, 0u);
    call_this(0x00426b70, self, *P<Rect>(self->panel + 4));
    call_this(0x00447930, 0x004855e8u, 0x5274u);
    u32 delay = 0;
    Rect src;
    Rect dst;
    u32 shown;
    u32 to;
    bool both;
    if (self->flipped == 0) {
        shown = self->surface_a;
        to = self->surface_b;
        both = self->b_shown != 0 ? true : false;
        self->flipped = 1;
        self->b_shown = 0;
        self->a_shown = 1;
    } else {
        shown = self->surface_b;
        self->flipped = 0;
        to = self->surface_a;
        both = self->a_shown != 0 ? true : false;
        self->b_shown = 1;
        self->a_shown = 0;
    }
    rt_call(0x0045b940, self->hwnd);
    call_this(0x00418a90, self, shown, 1u);
    if (!both) {
        s32 w = self->area.right - self->area.left;
        s32 h = self->area.bottom - self->area.top;
        u32 caption = self->caption;
        s32 top = h - *P<u16>(*P<u32>(caption + 0x14) + 0x16);
        src.left = 0;
        src.top = 0;
        src.right = w;
        src.bottom = *P<u16>(*P<u32>(caption + 0x14) + 0x16);
        call_this(0x0042b050, *P<u32>(caption + 0x18), Rect(0, top, w, h), to, src, 0u);
        both = true;
    }
    s32 steps = (self->area.right - self->area.left) / 4;
    Rect* ar = &self->area;
    s32 i = 0;
    if (i < steps) {
        s32 six = steps / 6;
        s32 off = 0;
        do {
            if (from_left != 0) {
                s32 l = ar->left;
                src.right = self->area.right - l;
                dst.right = l + off;
                dst.bottom = self->area.bottom;
                dst.top = self->area.top;
                dst.left = l;
                src.left = src.right - off;
                src.top = 0;
                src.bottom = self->area.bottom - self->area.top;
            } else {
                dst.right = self->area.right;
                dst.top = self->area.top;
                dst.left = self->area.right - off;
                dst.bottom = self->area.bottom;
                src.left = 0;
                src.right = off;
                src.top = 0;
                s32 h = self->area.bottom - self->area.top;
                if (h < 0) src.bottom = h; else src.bottom = h;  // STAND-IN: keeps the value a lifetime (no code)
            }
            call_iface(G<u32>(0x004fd3c4), 0x14, PARAM_ADDR(dst, 0), shown, PARAM_ADDR(src, 0), 0x1008000u, 0u);
            if (from_left != 0) {
                *P<RectBuilt>(&dst) = RectBuilt(dst.right, self->area.top, self->area.right, self->area.bottom);
                src.left = 0;
                src.right = dst.right - dst.left;
                src.top = 0;
                src.bottom = dst.bottom - dst.top;
            } else {
                Rect d;
                d.bottom = self->area.bottom;
                dst.right = dst.left;
                dst.left = ar->left;
                d.top = self->area.top;
                s32 rt = self->area.right;
                if (rt < 0) src.right = rt; else src.right = rt;  // STAND-IN: keeps the value a lifetime (no code)
                d.right = dst.right;
                d.left = dst.left;
                s32 r = rt - d.left;
                src.right = r;
                dst.top = d.top;
                dst.bottom = d.bottom;
                s32 sl = r + d.left;
                if (sl < 0) src.left = sl; else src.left = sl;  // STAND-IN: keeps the value a lifetime (no code)
                s32 s2 = sl - d.right;
                if (s2 < 0) src.left = s2; else src.left = s2;  // STAND-IN: keeps the value a lifetime (no code)
                src.top = 0;
                s32 h = d.bottom - d.top;
                if (h < 0) src.bottom = h; else src.bottom = h;  // STAND-IN: keeps the value a lifetime (no code)
            }
            if (both) call_iface(G<u32>(0x004fd3c4), 0x14, PARAM_ADDR(dst, 0), to, PARAM_ADDR(src, 0), 0x1008000u, 0u);
            ar = &self->area;
            call_this(0x00426b70, self, *P<Rect>(ar));
            call_virtual(self, 0xc, self->x60, self->x64, 0u, 1u);
            if (delay != 0) call_import(0x004770c4, delay);
            if (i < six) delay = 2;
            else delay = i < steps / 2 ? 1 : 0;
            i++;
            off += 4;
        } while (i < steps);
    }
    rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
    call_this(0x00418a90, self, 0u, 0u);
    call_this(0x00426b70, self, *P<Rect>(ar));
    call_this(0x00454c30, self->panel, 0u, 0u);
    call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
    call_this(0x004085e0, G<u32>(0x004aa4a0), 0u);
    call_import(0x00477304, self->hwnd, 1u);
}
DECOMP_THISCALL(0x00418e20, SlideScreen_Swap);

// 00419260 ItemStrip_Page: pages a strip of items one screen forward (`forward`) or back. The items are made on
// demand (004442b0 on the item store 004FD3B0: set +2B2h, kind +2B1h, number, 1) into the slots at +48Ch; each
// is its width (+8) wide plus 10 between, 4 at the ends, and a page holds what fits in the view (+1B8h - +1B0h).
// Set 1Fh without the flag at +59Dh takes the numbers from the order list at +370h. Sets the first and last
// shown (+2BCh, +2B8h) and the can-go-back and can-go-forward flags (+2B5h, +2B4h); false when nothing fits.
// STAND-IN: the zero kept in EBP (shared with idx) is `z.y` of a block-initialized pair (C2 does not
// constant-propagate it), so the forward first-item `== 0` test is no use of it (`test ecx,ecx`).
struct StripItem_r41d {
    u8 pad0[8];
    s32 width;
};
struct ItemStrip {
    u8 pad0[0x1b0];
    s32 view_left;
    s32 f1b4;
    s32 view_right;
    u8 pad1bc[0x2b1 - 0x1bc];
    u8 kind;
    u8 set;
    u8 f2b3;
    u8 can_next;
    u8 can_prev;
    u8 pad2b6[2];
    s32 last;
    s32 first;
    u8 pad2c0[0x370 - 0x2c0];
    u8 order[0x48c - 0x370];
    u32 items[0x41];
    u8 pad590[0x59d - 0x590];
    u8 ordered_off;
};
struct ZeroPair {
    s32 x;
    s32 y;
};
static bool ItemStrip_Page(P<ItemStrip> self, bool forward)
{
  ZeroPair z = {0}; // STAND-IN: a zero C2 does not propagate (see the header)
  s32 idx;
  s32 k = 0;
  self->can_next = 1;
  s32 old_first = self->first;
  if (old_first <= z.y)
  {
    self->can_prev = 0;
  }
  else
  {
    self->can_prev = 1;
  }
  if (forward)
  {
    s32 base;
    u32 id;
    if ((self->set == 0x1f) && (self->ordered_off == 0))
    {
      id = self->order[0];
      k = z.y;
      idx = z.y;
      base = -1;
    }
    else
    {
      base = self->last;
      id = (u8) (self->last + 1);
      idx = id;
    }
    if (((s32) id) > 0x40)
    {
      self->can_next = 0;
      return false;
    }
    if (self->items[idx] == 0)
    {
      self->items[idx] = call_this(0x004442b0, G<u32>(0x004fd3b0), (u8) self->set, (u8) self->kind, (u8) (id + 1), 1u);
    }
    if (self->items[idx] != 0)
    {
      s32 w = P<StripItem_r41d>(self->items[idx])->width + 4;
      self->can_prev = 1;
      while (w < (self->view_right - self->view_left))
      {
        {
          if ((self->set == 0x1f) && (self->ordered_off == 0))
          {
            idx++;
            id = self->order[++k];
          }
          else
          {
            id++;
            idx++;
          }
          if (idx > 0x40)
          {
            goto full;
          }
          w += 10;
          if (self->items[idx] == 0)
          {
            self->items[idx] = call_this(0x004442b0, G<u32>(0x004fd3b0), (u8) self->set, (u8) self->kind, (u8) (id + 1), 1u);
          }
          if (self->items[idx] == 0)
          {
            goto full;
          }
          w += P<StripItem_r41d>(self->items[idx])->width;
        }
      }

      goto fitted;
    full:
      idx--;
      self->can_next = 0;
    fitted:
      if (w > (self->view_right - self->view_left))
      {
        idx--;
      }
      self->last = idx;
      self->first = base + 1;
      self->can_prev = ((base + 1) > 0) ? (true) : (false);
      return true;
    }
    self->can_next = 0;
    return false;
  }
  s32 at = (u8) (self->first - 1);
  if (at >= 0)
  {
    P<u32> slot = (P<u32>) (&self->items[at]);
    if ((*slot) == z.y)
    {
      *slot = call_this(0x004442b0, G<u32>(0x004fd3b0), (u8) self->set, (u8) self->kind, (u8) (at + 1), 1u);
    }
    if ((*slot) != 0)
    {
      s32 w = P<StripItem_r41d>(*slot)->width + 4;
      self->can_next = 1;
      while (w < (self->view_right - self->view_left))
      {
        {
          at--;
          slot = slot - 1;
          if (at < 0)
          {
            at++;
            break;
          }
          w += 10;
          if ((*slot) == 0)
          {
            *slot = call_this(0x004442b0, G<u32>(0x004fd3b0), (u8) self->set, (u8) self->kind, (u8) (at + 1), 1u);
          }
          if ((*slot) == 0)
          {
            at++;
            self->can_prev = 0;
            break;
          }
          w += P<StripItem_r41d>(*slot)->width;
        }
      }

      if (w > (self->view_right - self->view_left))
      {
        at++;
      }
      self->first = at;
      self->last = old_first - 1;
      self->can_prev = (at > 0) ? (true) : (false);
      return true;
    }
  }
  self->can_prev = 0;
  return false;
}
DECOMP_THISCALL(0x00419260, ItemStrip_Page);

// 00419560: refreshes the buttons of the color dialog: releases six of them (objects at +2C4h,
// +2C8h, +2E4h, +2E8h, +1C4h, +2CCh; 00454c30 with 0), sets the one at +2ECh by the word at +3Ah
// of the record at +184h (in mode 2 of the global 004FD3AC), the one at +2E0h by whether +0ECh is
// 9, runs 004198b0, then sets the sixteen swatch buttons from +330h: on (1) for the chosen
// swatch (byte +2B2h, less 16 when +59Dh is set) or when nothing is chosen (+188h clear).
static void Palette_Refresh(P<u8> self) {
    call_this(0x00454c30, *P<u32>(self + 0x2c4), 0u, 0u);
    call_this(0x00454c30, *P<u32>(self + 0x2c8), 0u, 0u);
    call_this(0x00454c30, *P<u32>(self + 0x2e4), 0u, 0u);
    call_this(0x00454c30, *P<u32>(self + 0x2e8), 0u, 0u);
    call_this(0x00454c30, *P<u32>(self + 0x1c4), 0u, 0u);
    call_this(0x00454c30, *P<u32>(self + 0x2cc), 0u, 0u);
    if (*P<s32>(G<u32>(0x004fd3ac) + 0x7c4) == 2) {
        if (*P<s16>(*P<u32>(self + 0x184) + 0x3a) != 0) call_this(0x00454c30, *P<u32>(self + 0x2ec), 1u, 0u);
        else call_this(0x00454c30, *P<u32>(self + 0x2ec), 0u, 0u);
    }
    if (*P<s32>(self + 0xec) == 9) call_this(0x00454c30, *P<u32>(self + 0x2e0), 1u, 0u);
    else call_this(0x00454c30, *P<u32>(self + 0x2e0), 0u, 0u);
    call_this(0x004198b0, self);
    u32 i = 0;
    P<u32> slot = self + 0x330;
    do {
        if (*P<u8>(self + 0x59d) == 0) {
            if (*P<u8>(self + 0x2b2) == i || *P<u8>(self + 0x188) == 0) call_this(0x00454c30, *slot, 1u, 0u);
            else call_this(0x00454c30, *slot, 0u, 0u);
        } else {
            if (*P<u8>(self + 0x2b2) - 0x10 == i || *P<u8>(self + 0x188) == 0) call_this(0x00454c30, *slot, 1u, 0u);
            else call_this(0x00454c30, *slot, 0u, 0u);
        }
        i++;
        slot = slot + 1;
    } while ((s32)i < 0x10);
}
DECOMP_THISCALL(0x00419560, Palette_Refresh);
#pragma pack(1)
struct MsgBoxText {
    u8 pad_0[8];
    u32 window;  // +8
    u8 pad_c[0xec - 0xc];
    s32 mode;  // +ECh
    u8 pad_f0[0x128 - 0xf0];
    Rect fill;  // +128h
    u8 pad_138[0x148 - 0x138];
    u32 button1;  // +148h
    u32 button2;  // +14Ch
    Rect frame;  // +150h
    Rect caption;  // +160h
    s32 first;  // +170h: the first line shown
    s32 last;  // +174h: the last line shown
    s32 line_h;  // +178h
    s32 shown;  // +17Ch
    u8 at_end;  // +180h
    u8 pad_181[0x59e - 0x181];
    u8 lines[26][13];  // +59Eh
    s32 chosen;  // +6F0h
};
#pragma pack()
static const u32 SelectObject = 0x0047703c;  // import table slots
static const u32 SetTextColor = 0x00477060;
static const u32 SetBkMode = 0x00477064;
static const u32 DrawTextA = 0x00477348;
static const u32 DrawEdge = 0x00477254;
// 00419680: redraws the message box text (mode 7 at +ECh): the caption string (00447330, id 100) in the caption
// rectangle, the frame edge, then the lines (13 bytes each at +59Eh) from the first shown one (+170h) down the
// frame's inner area until a line is empty (at the end, +180h) or the area is full; the chosen line (+6F0h) in
// another color. Keeps the last line shown (+174h) and the line height (+178h). fromTop is volatile: the
// original keeps that flag in its frame.
static void MessageBox_DrawText(P<MsgBoxText> self) {
    StackBuf caption(16);
    StackVar<Rect> area;
    s32 line;
    volatile u8 fromTop;
    self->at_end = 0;
    line = 0;
    fromTop = 0;
    *P<u32>(caption.a) = G<u32>(0x0047e4c4);
    mem_set(caption.a + 4, 0, 12);
    call_this(0x00447330, 0x004855e8u, 100u, caption.a, 0x10u);
    if (self->mode == 7) {
        self->line_h = 0;
        u32 dc = call_this(0x00426b00, self, self->window);
        u32 oldFont = call_import(SelectObject, dc, G<u32>(0x004855f4));
        u32 oldColor = call_import(SetTextColor, dc, 0x40c05cu);
        u32 oldMode = call_import(SetBkMode, dc, 1u);
        call_import(FillRect, dc, P<Rect>(&self->fill), call_import(GetStockObject, 0u));
        call_import(DrawTextA, dc, caption.a, 0xffffffffu, P<Rect>(&self->caption), 0x25u);
        P<Rect> edge = &self->frame;
        call_import(DrawEdge, dc, edge, 10u, 0x100fu);
        if (self->last == 0) {
            self->first = 0;
            self->shown = 0;
            fromTop = 1;
        }
        *P<Rect>(area.a) = *edge;
        P<Rect>(area.a)->top += 2;
        P<Rect>(area.a)->bottom -= 2;
        P<Rect>(area.a)->left += 2;
        P<Rect>(area.a)->right -= 2;
        s32 t = P<Rect>(area.a)->top;
        s32 b = P<Rect>(area.a)->bottom;
        line = self->first;
        {
            for (; t < b - 10; ) {
                if (self->lines[line][0] == 0) {
                    self->at_end = 1;
                    break;
                }
                if (line < self->first) {
                    line++;
                } else {
                    if (self->chosen == line) call_import(SetTextColor, dc, 0x0a0affu);
                    else call_import(SetTextColor, dc, 0x40c05cu);
                    s32 h = call_import(DrawTextA, dc, P<u8>(&self->lines[line][0]), 0xffffffffu, area.a, 0x20u);
                    P<Rect>(area.a)->top += h;
                    t = P<Rect>(area.a)->top;
                    if (fromTop) self->shown += 1;
                    b = P<Rect>(area.a)->bottom;
                    self->line_h = h;
                    line++;
                }
            }
        }
        line--;
        self->last = line;
        call_import(SelectObject, dc, oldFont);
        call_import(SetTextColor, dc, oldColor);
        call_import(SetBkMode, dc, oldMode);
        call_this(0x00426b90, self, self->window, dc, 1u, 0u);
        call_this(0x00454c30, self->button1, 0u, 0u);
        call_this(0x00454c30, self->button2, 0u, 0u);
    }
    if (self->lines[line + 1][0] == 0) self->at_end = 1;
}
DECOMP_THISCALL(0x00419680, MessageBox_DrawText);

struct BtnWin {
    u8 pad0[0x2b0];
    u8 live;
    u8 mode;
    u8 pad1[0x308 - 0x2b2];
    u32 btn[6];
};

// 004198b0: sets the six buttons: all state 2 (disabled) when not live, else all 0 and the one named
// by the mode (1..6) state 1.
static void Buttons_Refresh(P<BtnWin> self) {
    if (self->live != 0) {
        call_this(0x00454c30, self->btn[0], 0u, 0u);
        call_this(0x00454c30, self->btn[1], 0u, 0u);
        call_this(0x00454c30, self->btn[2], 0u, 0u);
        call_this(0x00454c30, self->btn[3], 0u, 0u);
        call_this(0x00454c30, self->btn[4], 0u, 0u);
        call_this(0x00454c30, self->btn[5], 0u, 0u);
        switch (self->mode) {
        case 1: call_this(0x00454c30, self->btn[0], 1u, 0u); return;
        case 2: call_this(0x00454c30, self->btn[1], 1u, 0u); return;
        case 3: call_this(0x00454c30, self->btn[2], 1u, 0u); return;
        case 4: call_this(0x00454c30, self->btn[3], 1u, 0u); return;
        case 5: call_this(0x00454c30, self->btn[4], 1u, 0u); return;
        case 6: call_this(0x00454c30, self->btn[5], 1u, 0u); return;
        }
    } else {
        call_this(0x00454c30, self->btn[0], 2u, 0u);
        call_this(0x00454c30, self->btn[1], 2u, 0u);
        call_this(0x00454c30, self->btn[2], 2u, 0u);
        call_this(0x00454c30, self->btn[3], 2u, 0u);
        call_this(0x00454c30, self->btn[4], 2u, 0u);
        call_this(0x00454c30, self->btn[5], 2u, 0u);
    }
}
DECOMP_THISCALL(0x004198b0, Buttons_Refresh);

static inline bool ModeIs10() { return G<u32>(0x004851f4) == 0xa; }

// 00419a10: window message handler: when 004AA4A0 is set and the mode (004851F4) isn't 0Ah, calls virtual slot 4,
// then 00408130(3) and returns 0; otherwise passes the four arguments on to 00426a90.
static u32 Window_OnMessageE(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    if (G<u32>(0x004aa4a0) && !ModeIs10()) {
        call_virtual(self, 4);
        rt_call(0x00408130, 3);
        return 0;
    }
    return call_this(0x00426a90, self, a, b, c, d);
}
DECOMP_THISCALL(0x00419a10, Window_OnMessageE);

// 00419a60: window procedure of a dialog-like object: 0x133 (color of the control at +F4) sets text color and
// background through imports 00477060 / 00477064 / 0047706C and returns the brush at +380; 0x112 with command
// 0xF140 runs 00463670; 0x5F5 runs 00419b10; 0x5F6 calls import 00477304(window at +08, 1). Everything else
// (and these, after their action) goes to the default procedure, import 00477358.
static u32 Dialog_WndProc(P<u8> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    switch (msg) {
    case 0x112:
        if ((wparam & 0xfff0) == 0xf140) rt_call(0x00463670);
        break;
    case 0x133:
        if (lparam == *P<u32>(self + 0xf4)) {
            call_import(0x00477060, wparam, 0x0040c05c);
            call_import(0x00477064, wparam, 2);
            call_import(0x0047706c, wparam, 0x00e8e8e8);
            return *P<u32>(self + 0x380);
        }
        break;
    case 0x5f5:
        call_this(0x00419b10, self);
        break;
    case 0x5f6:
        call_import(0x00477304, *P<u32>(self + 8), 1);
        break;
    }
    return call_import(0x00477358, hwnd, msg, wparam, lparam);
}
DECOMP_THISCALL(0x00419a60, Dialog_WndProc);

struct LoadDoc {  // the document a file is loaded into
    u8 pad0[0x3a];
    s16 file_id;  // +3Ah: the loaded file's id, 0 for none
    u32 is_ext;  // +3Ch: the file has the special extension (0047E4C8)
};
struct LoadWindow {  // the window that offers "open a file"
    u32 vtable;
    u32 instance;  // +4
    u32 hwnd;  // +8
    u8 pad_c[0x3d - 0xc];
    u8 x3d;  // +3Dh
    u8 pad_3e[2];
    u32 x40;  // +40h
    u8 pad_44[0x60 - 0x44];
    s32 view_x;  // +60h
    s32 view_y;  // +64h
    u8 pad_68[0xec - 0x68];
    u32 mode;  // +ECh
    u8 pad_f0[0x184 - 0xf0];
    P<LoadDoc> doc;  // +184h
    u8 pad_188[0x18c - 0x188];
    u32 timer;  // +18Ch
    u8 pad_190[0x1a0 - 0x190];
    u32 x1a0;  // +1A0h
    u32 x1a4;  // +1A4h
    u8 pad_1a8[0x2e0 - 0x1a8];
    u32 button_a;  // +2E0h
    u8 pad_2e4[0x2ec - 0x2e4];
    u32 button_b;  // +2ECh
    u8 pad_2f0[0x384 - 0x2f0];
    s32 x384;  // +384h
};
struct OpenFileName {  // the system's OPENFILENAMEA, 4Ch bytes
    u32 size;  // +0
    u32 owner;  // +4
    u32 instance;  // +8
    u32 filter;  // +Ch
    u32 custom_filter;  // +10h
    u32 custom_max;  // +14h
    u32 filter_index;  // +18h
    u32 file;  // +1Ch
    u32 file_max;  // +20h
    u32 file_title;  // +24h
    u32 file_title_max;  // +28h
    u32 initial_dir;  // +2Ch
    u32 title;  // +30h
    u32 flags;  // +34h
    u32 offsets;  // +38h
    u32 default_ext;  // +3Ch
    u32 cust_data;  // +40h
    u32 hook;  // +44h
    u32 template_name;  // +48h
};

// 00419b10: the Open dialog (title string 68h, hook 00419fd0): forgets the loaded file first, then asks
// until a readable file of 1..FA000h bytes is chosen (system errors and strings 66h, 67h, 69h shown in
// between), registers it (00445bd0), notes its extension and loads it (00447a70); then resets the window.
static void Window_OpenFile(P<LoadWindow> self) {
    StackBuf error_text(4);
    StackBuf ofn(0x4c);
    StackBuf message(0x100);
    StackBuf title(0x100);
    StackBuf folder(0x104);
    StackBuf size_text(0x100);
    StackBuf name(0x104);
    StackBuf path(0x504);
    *P<u8>(path.a) = G<u8>(0x004851d0);
    mem_set(path.a + 1, 0, 0x503);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(name.a + 1, 0, 0x103);
    *P<u8>(title.a) = G<u8>(0x004851d0);
    mem_set(title.a + 1, 0, 0xff);
    *P<u16>(folder.a) = G<u16>(0x0047e4e8);
    *P<u8>(folder.a + 2) = G<u8>(0x0047e4ea);
    mem_set(folder.a + 3, 0, 0x101);
    *P<u8>(message.a) = G<u8>(0x004851d0);
    mem_set(message.a + 1, 0, 0xff);
    *P<u8>(size_text.a) = G<u8>(0x004851d0);
    mem_set(size_text.a + 1, 0, 0xff);
    *P<u32>(error_text.a) = 0;
    self->mode = 8;
    call_this(0x00447330, 0x004855e8u, 0x68u, title.a, 0x100u);
    s16 id = self->doc->file_id;
    if (id != 0) {
        call_this(0x004451a0, G<u32>(0x004fd3b0), 4u, (u16)id);
        self->doc->file_id = 0;
        call_this(0x004189a0, self);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
    }
    P<OpenFileName> o = ofn.a;
    while (1) {
        mem_set(ofn.a, 0, 0x4c);
        o->size = 0x4c;
        o->owner = self->hwnd;
        o->instance = self->instance;
        o->filter = 0x0047e4d8;
        o->filter_index = 1;
        o->file = path.a;
        o->file_max = 0x504;
        o->file_title = name.a;
        o->file_title_max = 0x104;
        o->initial_dir = folder.a;
        o->flags = 0x81830;
        o->default_ext = 0x0047e4d4;
        o->title = title.a;
        o->hook = 0x00419fd0;
        if (!rt_call(0x004637c0, ofn.a)) goto done;
        str_copy(path.a, o->file);
        u32 file = call_import(0x004770b4, path.a, 0x80000000u, 1u, 0u, 4u, 0x8000000u, 0u);
        if (file == 0xffffffff) {
            u32 error = call_import(0x004770b0);
            if (error != 0) {
                call_import(0x004770ac, 0x1100u, 0u, error, 0x400u, error_text.a, 0u, 0u);
                call_import(0x00477334, self->hwnd, *P<u32>(error_text.a), 0x0047e1c0u, 0x10u);
                call_import(0x004770a8, *P<u32>(error_text.a));
                *P<u32>(error_text.a) = 0;
                continue;
            }
            call_this(0x00447330, 0x004855e8u, 0x66u, message.a, 0x100u);
            call_import(0x00477334, self->hwnd, message.a, 0x0047e1c0u, 0x10u);
            continue;
        }
        u32 size = call_import(0x004770c0, file, 0u);
        call_import(0x004770a0, file);
        if (size == 0) {
            call_this(0x00447330, 0x004855e8u, 0x69u, message.a, 0x100u);
            call_import(0x00477334, self->hwnd, message.a, 0x0047e1c0u, 0x10u);
            continue;
        }
        if (size > 0xfa000u || size == 0xffffffff) {
            u32 error = call_import(0x004770b0);
            if (error != 0) {
                call_import(0x004770ac, 0x1100u, 0u, error, 0x400u, error_text.a, 0u, 0u);
                call_import(0x00477334, self->hwnd, 0x0047e1c0u, *P<u32>(error_text.a), 0x10u);
                call_import(0x004770a8, *P<u32>(error_text.a));
                *P<u32>(error_text.a) = 0;
                continue;
            }
            call_this(0x00447330, 0x004855e8u, 0x67u, message.a, 0x100u);
            call_import(0x00477370, size_text.a, 0x0047e4ccu, 1000u);
            str_cat(message.a, size_text.a);
            call_import(0x00477334, self->hwnd, message.a, 0x0047e1c0u, 0x10u);
            continue;
        }
        break;
    }
    {  // a block: the goto above skips it
        s16 got = (s16)call_this(0x00445bd0, G<u32>(0x004fd3b0), 4u, path.a);
        self->doc->file_id = got;
    }
    if (rt_call(0x00471480, P<u8>(path.a) + str_len(path.a) - 3, 0x0047e4c8u) == 0) {
        self->doc->is_ext = 0;
    } else {
        self->doc->is_ext = 1;
    }
    if (self->doc->is_ext == 0) {
        call_this(0x00447a70, 0x004855e8u, path.a, self->x1a0, self->x1a4, 4u);
    }
    call_this(0x004189a0, self);
done:
    if (self->doc->file_id != 0) {
        call_this(0x00454c30, self->button_b, 1u, 0u);
    } else {
        call_this(0x00454c30, self->button_b, 0u, 0u);
    }
    call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
    if (self->timer != 0) {
        call_import(0x004772f0, self->hwnd, self->timer);
        self->timer = 0;
    }
    self->mode = 1;
    self->x384 = -1;
    self->x3d = 0;
    self->x40 = 0;
    call_this(0x00454c30, self->button_a, 0u, 0u);
    call_virtual(self, 0xc, self->view_x, self->view_y, 0u, 1u);
    call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
}
DECOMP_THISCALL(0x00419b10, Window_OpenFile);
