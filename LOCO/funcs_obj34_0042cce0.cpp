// obj34_0042cce0: object 34 of the game code, functions 0042cce0..0042d770; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"
#include <stdlib.h>

// 0042cce0: constructor of the window class with vtable 00477D30 (destroyed by
// 0042cd80): its base (004544e0), the member at +0E4h (00405790 with -1, -1, 0, 0), then the
// kind 0Eh at +4, clears +0E0h and +17Ch and sets the byte at +0ADh.
static P<u8> Win477d30_Construct(P<u8> self) {
    base_ctor(0x004544e0, self);
    member_ctor(0x00405790, self + 0xe4, 0xffffffffu, 0xffffffffu, 0u, 0u);
    *P<u32>(self) = 0x00477d30;
    *P<u32>(self + 4) = 0xe;
    *P<u32>(self + 0xe0) = 0;
    *P<u8>(self + 0xad) = 1;
    *P<u32>(self + 0x17c) = 0;
    return self;
}
DECOMP_CONSTRUCTOR(0x0042cce0, Win477d30_Construct);
#pragma intrinsic(abs)

// 0042cd60: deleting form of the destructor that calls 0042cd80.
// DECOMP_COMPILER_MADE M_0042cce0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u8> Obj5_DestroyDelete(P<u8> self, u32 flags) {
    call_this(0x0042cd80, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0042cd60, Obj5_DestroyDelete);
#pragma function(abs)

// 0042cd80: destructor of the window class with vtable 00477D30: destroys the member at
// +0E4h (00405870), then its base class (004545a0).
static void Win477d30_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477d30;
    member_dtor(0x00405870, self + 0xe4);
    base_dtor(0x004545a0, self);
}
DECOMP_DESTRUCTOR(0x0042cd80, Win477d30_Destroy);
#pragma intrinsic(abs)

// 0042cdd0: deletes the object at +17Ch (when present), runs virtual method 18h
// (0, -1, 0) on the member at +E4h and on this object, then 00454630.
static void Window5_Release(P<u8> self) {
    P<u32> child = *P<u32>(self + 0x17c);
    if (child) call_virtual(child, 0, 1u);
    call_virtual(self + 0xe4, 0x18, 0u, 0xffffffffu, 0u);
    call_virtual(self, 0x18, 0u, 0xffffffffu, 0u);
    call_this(0x00454630, self);
}
DECOMP_THISCALL(0x0042cdd0, Window5_Release);

struct SizeSrc {
    u8 pad0[8];
    s32 width;  // +8
    s32 height;  // +Ch
};
struct SourceHolder {
    u8 pad0[0x10];
    P<SizeSrc> size;  // +10h
};
struct Surface {
    u8 pad0[8];
    s32 width;  // +8
    s32 height;  // +Ch
};
struct ButtonScreen {
    u32 vt;
    u8 pad4[0xd8 - 4];
    u32 pic1;  // +D8h
    u32 pic2;  // +DCh
    u8 pade0[4];
    u32 skin;  // +E4h: a member object (its vtable)
    u8 pade8[0x124 - 0xe8];
    P<SourceHolder> source;  // +124h
    u8 pad128[0x170 - 0x128];
    u32 btn1;  // +170h
    u32 btn2;  // +174h
    u32 btn3;  // +178h
    P<Surface> surface;  // +17Ch
    Rect area;  // +180h
};
#pragma function(abs)

// 0042ce10: builds the screen's pictures from text ids 3807h, 3808h and 3806h (the pointers
// kept at +170h/+174h/+178h; the first two also at +D8h/+DCh), loads the two skins 3805h and
// 3804h, and when both load makes a surface (20h bytes, +17Ch) the size of the source and
// stores its size as the rect at +180h. Returns whether the skins loaded.
static bool ButtonScreen_Setup(P<ButtonScreen> self) {
    u32 id = call_this(0x00446ea0, 0x004855e8u, 0x3807u);
    if (id != 0 && call_this<bool>(0x004255f0, id)) {
        self->btn1 = call_this(0x004546d0, self, id, 0u, 0u);
        self->pic1 = self->btn1;
    }
    id = call_this(0x00446ea0, 0x004855e8u, 0x3808u);
    if (id != 0 && call_this<bool>(0x004255f0, id)) {
        self->btn2 = call_this(0x004546d0, self, id, 0u, 0u);
        self->pic2 = self->btn2;
    }
    id = call_this(0x00446ea0, 0x004855e8u, 0x3806u);
    if (id != 0 && call_this<bool>(0x004255f0, id)) {
        self->btn3 = call_this(0x004546d0, self, id, 0u, 0u);
    }
    bool ok;
    if (call_virtual<bool>(self, 0x18, 0x3805u, -1, 0u) && call_virtual<bool>(P<u32>(&self->skin), 0x18, 0x3804u, -1, 0u)) {
        ok = true;
    } else {
        ok = false;
    }
    if (ok) {
        self->surface = new_object(0x20, 0x0042a110);
        call_this(0x0042a850, self->surface, self->source->size->width, self->source->size->height, 1u, 0u, 0u);
        call_import(0x00477384, P<Rect>(&self->area), 0u, 0u, self->surface->width, self->surface->height);
    }
    return ok;
}
DECOMP_THISCALL(0x0042ce10, ButtonScreen_Setup);

struct KindInfo {
    u8 pad00[4];
    s32 id;           // 04
    u8 kind;          // 08
    u8 pad09[0x623];
    u8 flag62c;       // 62C
};
struct KindHolder {
    u8 pad00[0x18];
    u8 active;        // 18
    u8 pad19[0xb];
    u8 flag24;        // 24
    u8 pad25[0x1b];
    P<KindInfo> info; // 40
};
#pragma intrinsic(abs)

// 0042cf90: does this entry count as "special"? Its kind is the byte at +8 of the object at
// +40h (0 when the entry is not active, +18h == 1). Kinds 7 is always; 8, 2 and 6 when the
// flag at +24h is 1; 4 when the info's flag at +62Ch is 1; 3 when 0044BD30 says so;
// C when the info's id is at least 3010h; none otherwise.
static bool Kind_IsSpecial(P<KindHolder> e) {
    u16 kind = 0;
    if (e != 0 && e->active == 1) {
        u8 c;
        if (e->info == 0) c = 0;
        else c = e->info->kind;
        kind = c;
    }
    if (kind == 0) return false;
    if (kind == 7) return true;
    if (kind != 8 && kind != 2 && kind != 6) {
        if (kind == 4 && e->info->flag62c == 1) return true;
        if (kind == 3 && call_this<bool>(0x0044bd30, e->info)) return true;
        if (kind == 0xc) {
            s32 id;
            if (e->info == 0) id = -1;
            else id = e->info->id;
            if (id >= 0x3010) return true;
        }
        return false;
    }
    return e->flag24 == 1 ? true : false;
}
DECOMP_CDECL(0x0042cf90, Kind_IsSpecial);

// 0042d040 helper: is the game mode 3?
static inline bool ModeIs3() { return G<u32>(0x004851f4) == 3; }

struct Target42d {
    u8 pad0[8];
    s32 left, top, right, bottom;  // +08h..14h
    u8 pad18[0x40 - 0x18];
    P<u8> kindInfo;                // +40h: its byte at +8 is the kind
};
struct Tool42d {
    u8 pad0[8];
    Rect area;                     // +08h
    u8 pad18[0x88 - 0x18];
    bool active;                   // +88h
    u8 pad89[0xe0 - 0x89];
    P<Target42d> target;           // +E0h
    u32 sub;                       // +E4h: an embedded object
    u8 pade8[0x16c - 0xe8];
    u16 kind;                      // +16Ch
    u8 pad16e[0x178 - 0x16e];
    P<u32> button;                 // +178h
};
#pragma function(abs)

// 0042d040: starts the tool on a target (when the mode is 3 and the target is usable, 0042cf90):
// remembers it, moves to its center (virtual 0Ch), shows the button (0040d170, virtual 20h) and
// registers the area; otherwise switches the tool off. Returns the active flag.
static bool Tool42d_Start(P<Tool42d> self, P<Target42d> target) {
    if (target != 0 && ModeIs3()) {
        if (call_fn<bool>(0x0042cf90, target) && G<u32>(0x004a9918) != 1) {
            u8 kind;
            self->active = 1;
            if (target->kindInfo == 0)
                kind = 0;
            else
                kind = target->kindInfo[8];
            self->kind = kind;
            if (G<u8>(0x004a9f78) == 0) G<u32>(0x004fd3e0) = self;
            self->target = target;
            call_virtual(self, 0xc, ((target->right - target->left) >> 1) + target->left,
                         ((target->bottom - target->top) >> 1) + target->top);
            if (self->kind == 6)
                call_this(0x0040d170, self->button, (u16)1);
            else
                call_this(0x0040d170, self->button, (u16)3);
            call_virtual(self->button, 0x20);
            call_this(0x00455840, 0x004aad08u, *P<Rect>(&self->area));
            call_this(0x00459180, 0x004a9ef0u, self->target);
            return self->active;
        }
    }
    self->active = 0;
    self->kind = 0;
    G<u32>(0x004fd3e0) = G<u8>(0x004a9f78) == 1 ? (u32)P<u8>(&G<u8>(0x004a9ef0)) : 0u;
    call_virtual(self, 4);
    call_virtual((u32)self + 0xe4, 4);
    return self->active;
}
DECOMP_THISCALL(0x0042d040, Tool42d_Start);

// 0042d1a0: one step of an object shown at its anchor (+0E0h, whose rectangle
// +8..+14h it centers on): kind 6 (+16Ch) first refreshes the anchor when its
// +24h is clear (0042d040(0)); it moves (method 0Ch) when the center changed
// (+190h/+194h), takes the pointer's local position (00436a40 with the pointer
// at 00485564/00485568), runs method 50h for each button (+0D0h, linked by
// +28h), and redraws its panel (+0E4h, method 4). Only while shown (+88h).
static inline bool Points_Differ(Point p1, Point p2) {
    return p1.x != p2.x || p1.y != p2.y;
}
static void Anchored_Step(P<u8> self) {
    if (self[0x88] == 0) {
        leave_eax(incoming_eax() & 0xffffff00u);
        return;
    }
    if (*P<s16>(self + 0x16c) == 6 && *P<u8>(*P<u32>(self + 0xe0) + 0x24) == 0) call_this(0x0042d040, self, 0u);
    P<s32> a(*P<u32>(self + 0xe0));
    Point c;
    c.x = ((a[4] - a[2]) >> 1) + a[2];
    c.y = ((a[5] - a[3]) >> 1) + a[3];
    if (Points_Differ(*P<Point>(self + 0x190), c)) {
        call_virtual(self, 0x0c, c.x, c.y);
        *P<Point>(self + 0x190) = c;
    }
    call_this<Point>(0x00436a40, self, G<u32>(0x00485564), G<u32>(0x00485568));
    for (u32 b = *P<u32>(self + 0xd0); b != 0; b = *P<u32>(b + 0x28)) call_virtual(self, 0x50, b);
    call_virtual(self + 0xe4, 0x04);
}
DECOMP_THISCALL(0x0042d1a0, Anchored_Step);


// 0042d280: draws the view's picture: the clip rectangle from the area (+0ECh..+0F8h) inset by
// a quarter of (+11Ch, +120h) (or by 90h, 8Ch in mode 7 at +16Ch), cut to the screen area
// 004AAD14, is blitted (slot 14h of the surface at +1Ch of the object at +17Ch, to the rect at
// +180h, flags 01000000h); then 0042B050 draws the picture of +124h's image over the rect at
// +180h (flag 20h when the entry of the current frame +28h has its byte 16h set).
static void View_DrawPicture(P<u8> self, Rect unused) {
    StackBuf clip(16);
    u32 flag = 0;
    s32 right, bottom;
    if (*P<s16>(self + 0x16c) == 7) {
        right = *P<s32>(self + 0x11c) - 0x90;
        bottom = *P<s32>(self + 0x120) - 0x8c;
    } else {
        right = *P<s32>(self + 0x11c) >> 2;
        bottom = *P<s32>(self + 0x120) >> 2;
    }
    *P<s32>(clip.a) = *P<s32>(self + 0xec) + right;
    *P<s32>(clip.a + 8) = *P<s32>(self + 0xf4) - right;
    *P<s32>(clip.a + 4) = *P<s32>(self + 0xf0) + bottom;
    *P<s32>(clip.a + 0xc) = *P<s32>(self + 0xf8) - bottom;
    call_import(0x0047726c, clip.a, clip.a, 0x004aad14u);
    u32 dest = self + 0x180;
    u32 surf = *P<u32>(*P<u32>(self + 0x17c) + 0x1c);
    call_iface(surf, 0x14, dest, G<u32>(0x004fd3c4), clip.a, 0x01000000u, 0u);
    if (*P<u8>(*P<u32>(*P<u32>(self + 0x124) + 0x20) + 0x16 + *P<s32>(self + 0x28) * 0x18) == 1) flag = 0x20;
    call_this(0x0042b050, *P<u32>(*P<u32>(self + 0x124) + 0x10), *P<Rect>(dest),
              *P<u32>(*P<u32>(self + 0x17c) + 0x1c), *P<Rect>(dest), flag);
}
DECOMP_THISCALL(0x0042d280, View_DrawPicture);
#pragma intrinsic(abs)

// 0042d3a0: calls 0042B050 on the object at +17Ch with the rectangles at +EC and +114,
// the global 004FD3C4 and 40h.
static void Window5_Redraw(P<u8> self, Rect) {
    call_this(0x0042b050, *P<u32>(self + 0x17c), *P<Rect>(self + 0xec), G<u32>(0x004fd3c4), *P<Rect>(self + 0x114), 0x40u);
}
DECOMP_THISCALL(0x0042d3a0, Window5_Redraw);
#pragma function(abs)

// 0042d400: when the flag at +88h is set, draws through 00405e60 with the
// rectangle, the extra argument and 0. Returns nothing (AL is left as the flag).
static void Obj_DrawIfShown(P<u8> self, Rect r, u32 extra) {
    if (self[0x88]) call_this(0x00405e60, self, r, extra, 0u);
}
DECOMP_THISCALL(0x0042d400, Obj_DrawIfShown);

// The work area of 0042d440: a Rect local whose address goes to OffsetRect. Visual C++ 5.0 sees a plain
// local struct (StackVar); on the Mac it lives in game memory, its fields as references.
struct WorkArea { s32 left, top, right, bottom; };
// 0042d440: moves the sliding toolbar to follow the pointer at (x, y): decides from x (against the work area shifted by 4AAD24/4AAD28) whether the panel sits on the left or right edge (flag at ADh), re-places each child of the list at D0h and updates the control at E4h when the side changes, then positions the panel (00405c00) and the control at E4h centered on the pointer.
// Depends on the names before it: matches here after 0040a150, alone it differs (half not spilled); 189 of 255 tested counts in front match.
static void Toolbar_FollowPointer(P<u8> self, s32 x, s32 y) {
    s32 half;  // declared before area: the original's add ecx, ebp
    StackVar<WorkArea> area;
    area.left = G<s32>(0x00485220);
    area.top = G<s32>(0x00485224);
    area.right = G<s32>(0x00485228);
    area.bottom = G<s32>(0x0048522c);
    call_import(0x00477374, area.a, G<s32>(0x004aad24), G<s32>(0x004aad28));
    half = *P<u16>(*P<u32>(self + 0x40) + 0x14) + (*P<u16>(*P<u32>(self + 0x124) + 0x14) >> 1);
    if (x < 0) x = 0;
    if (self[0xad] != 0) {
        if (x > area.right - half) {
            self[0xad] = 0;
            call_virtual(self, 0x1c, 0u);
            for (u32 p = *P<u32>(self + 0xd0); p != 0; p = *P<u32>(p + 0x28)) {
                u32 q = *P<u32>(p + 0x44);
                *P<s32>(p + 8) = (*P<u16>(*P<u32>(self + 0x40) + 0x14) - *P<u16>(q + 0x28)) - *P<s16>(q + 0x2e);
                *P<s32>(p + 0x10) = *P<u16>(*P<u32>(self + 0x40) + 0x14) - *P<s16>(q + 0x2e);
                call_virtual(p, 0x20);
            }
            call_virtual(self + 0xe4, 0x1c, (u32)self[0xad]);
        }
        if (self[0xad] != 0) goto joined;
    }
    if (x < half + area.left) {
        self[0xad] = 1;
        call_virtual(self, 0x1c, 1u);
        for (u32 p = *P<u32>(self + 0xd0); p != 0; p = *P<u32>(p + 0x28)) {
            u32 q = *P<u32>(p + 0x44);
            *P<s32>(p + 8) = *P<s16>(q + 0x2e);
            *P<s32>(p + 0x10) = *P<u16>(q + 0x28) + *P<s16>(q + 0x2e);
            call_virtual(p, 0x20);
        }
        call_virtual(self + 0xe4, 0x1c, (u32)self[0xad]);
    }
joined:
    if (self[0xad] != 0) {
        call_this(0x00405c00, self, (*P<u16>(*P<u32>(self + 0x124) + 0x14) >> 1) - 3 + x, y - (*P<u16>(*P<u32>(self + 0x40) + 0x16) >> 1));
        {
            u32 ctl = self + 0xe4;
            u32 knob = *P<u32>(self + 0x124);
            call_virtual(ctl, 0x0c, x - (*P<u16>(knob + 0x14) >> 1), y - (*P<u16>(knob + 0x16) >> 1));
        }
        return;
    }
    call_this(0x00405c00, self, x - half + 3, y - (*P<u16>(*P<u32>(self + 0x40) + 0x16) >> 1));
    {
        u32 ctl = self + 0xe4;
        u32 knob = *P<u32>(self + 0x124);
        call_virtual(ctl, 0x0c, x - (*P<u16>(knob + 0x14) >> 1), y - (*P<u16>(knob + 0x16) >> 1));
    }
}
DECOMP_THISCALL(0x0042d440, Toolbar_FollowPointer);
#pragma intrinsic(abs)

// 0042d670: when the state byte at +88h is 1: true if the flag at +90h was set (clearing
// it), otherwise the result of 004549E0; false for any other state.
static bool Obj_StateCheck(P<u8> self, u32 a, u32 b) {
    if (self[0x88] != 1) return false;
    if (self[0x90] != 0) {
        self[0x90] = 0;
        return true;
    }
    return call_this<bool>(0x004549e0, self, a, b);
}
DECOMP_THISCALL(0x0042d670, Obj_StateCheck);
#pragma function(abs)

// 0042d6b0: a button message for the owner: when the button (visible at +56h) takes it
// (slot 8), button kinds 3806h and 3808h with state +48h = 1 act (0040d170(2), +54h = 6);
// kind 3807h tells the panel 004A9EF0 (00459180) the owner's +E0h (state 1) or 0.
static bool Owner_OnButton(P<u8> self, P<u8> btn, u32 a, u32 b) {
    if (btn != 0 && btn[0x56] != 0 && call_virtual<bool>(btn, 8, a, b)) {
        switch (*P<u32>(*P<u32>(btn + 0x44) + 4)) {
        case 0x3806:
            if (*P<s16>(btn + 0x48) == 1) {
                call_this(0x0040d170, btn, 2u);
                *P<u16>(btn + 0x54) = 6;
            }
            break;
        case 0x3807:
            if (*P<s16>(btn + 0x48) == 1) {
                call_this(0x00459180, 0x004a9ef0u, *P<u32>(self + 0xe0));
                return true;
            }
            call_this(0x00459180, 0x004a9ef0u, 0u);
            return true;
        case 0x3808:
            if (*P<s16>(btn + 0x48) == 1) {
                call_this(0x0040d170, btn, 2u);
                *P<u16>(btn + 0x54) = 6;
            }
            break;
        }
        return true;
    }
    return false;
}
DECOMP_THISCALL(0x0042d6b0, Owner_OnButton);
#pragma intrinsic(abs)

// 0042d760: a three-argument method that returns true.
static bool Handler3_ReturnTrue(P<u8> self, u32 a, u32 b, u32 c) { return true; }
DECOMP_THISCALL(0x0042d760, Handler3_ReturnTrue);

// The records of 0042d770. Msg: the source object at +44h (its kind at +4), the mode word at +48h and
// the click counter at +54h (signed). Holder: the entry at +0E0h, which keeps the active unit at +44Ch.
// Unit: a byte at +78h and a word at +7Ah.
struct MsgSource {
    u32 vtbl;
    s32 kind;
};
struct Msg {
    u8 pad0[0x44];
    P<MsgSource> source;
    s16 mode;
    u8 pad1[0x54 - 0x4a];
    s16 clicks;
};
struct Unit {
    u8 pad0[0x78];
    u8 value;
    u8 pad1;
    u16 id;
};
struct Entry {
    u8 pad0[0x44c];
    P<Unit> unit;
};
struct Holder {
    u8 pad0[0xe0];
    P<Entry> entry;
};
#pragma function(abs)

// 0042d770: handles the click message by its kind. Kind 3806h (when the counter, counted down while it
// is not negative, is 0 and the mode is 2): 0040d170(1), then the entry's unit, if any, is set up
// (0042d040(0), 00459180(004A9EF0, 0), 0044e800, 0044e630 on 004A98B0, 0044d8a0 with its id, value
// and 1). Kind 3807h: 00459180 with the entry when the counter is not negative (then -1), then
// 0040d170 with 2 when 004A9F78 is set, else 1. Kind 3808h (same counter test): 0040d170(1) and
// 0042d040(0). False for a null message, otherwise true.
static bool Holder_OnClick(P<Holder> self, P<Msg> msg) {
    if (msg == 0) return false;
    if (msg->clicks >= 0) msg->clicks = msg->clicks - 1;
    switch (msg->source->kind) {
    case 0x3808:
        if (msg->clicks == 0 && msg->mode == 2) {
            call_this(0x0040d170, msg, 1u);
            call_this(0x0042d040, self, 0u);
            return true;
        }
        break;
    case 0x3807:
        if (msg->clicks >= 0) {
            call_this(0x00459180, 0x004a9ef0u, self->entry);
            msg->clicks = -1;
        }
        if (G<u8>(0x004a9f78) != 0) {
            call_this(0x0040d170, msg, 2u);
            return true;
        }
        call_this(0x0040d170, msg, 1u);
        return true;
    case 0x3806:
        if (msg->clicks == 0 && msg->mode == 2) {
            call_this(0x0040d170, msg, 1u);
            P<Unit> unit = self->entry->unit;
            if (unit != 0) {
                call_this(0x0042d040, self, 0u);
                call_this(0x00459180, 0x004a9ef0u, 0u);
                StackBuf value(4);   // the original spills the byte and pushes its whole slot
                *P<u8>(value.a) = unit->value;
                u16 id = unit->id;
                call_this(0x0044e800, 0x004a98b0u, unit);
                call_this(0x0044e630, 0x004a98b0u, unit);
                call_this(0x0044d8a0, 0x004a98b0u, (u32)id, *P<u32>(value.a), 1u);
            }
        }
        break;
    }
    return true;
}
DECOMP_THISCALL(0x0042d770, Holder_OnClick);
#pragma intrinsic(abs)
