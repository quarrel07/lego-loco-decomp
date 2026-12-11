// obj76_00454630: object 76 of the game code, functions 00454630..00454ae0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 00454630: deletes the object at +D0h (virtual destructor), releases the handle
// at +A0h to 004fd220's table (00423d20), then calls its own virtual slot 18h (0, -1, 0).
static void Window_ReleaseParts(P<u32> self) {
    P<u32> child(self[0xd0 / 4]);
    if (child.a) {
        call_virtual(child, 0, 1u);
        self[0xd0 / 4] = 0;
    }
    if (self[0xa0 / 4]) {
        call_this(0x00423d20, 0x004fd220u, self[0xa0 / 4]);
        self[0xa0 / 4] = 0;
    }
    call_virtual(self, 0x18, 0u, (u32)-1, 0u);
}
DECOMP_THISCALL(0x00454630, Window_ReleaseParts);

// 00454680: runs 00405900 on the arguments; if it succeeded and the first
// argument isn't 2401h, makes sure the object at (+40h)->+10h has its field at +4
// set (0042a3d0 when it is still zero). Returns 00405900's result byte.
static u8 Obj_HandleThenCheck(P<u32> self, s32 a, s32 b, u32 c) {
    u8 ok = call_this<bool>(0x00405900, self, a, b, c);
    if (ok && a != 0x2401) {
        P<u32> inner(*P<u32>(self[0x40 / 4] + 0x10));
        if (inner[1] == 0) call_this(0x0042a3d0, inner);
    }
    return ok;
}
DECOMP_THISCALL(0x00454680, Obj_HandleThenCheck);

// 004546d0: appends a new entry for item to the object's list (first entry
// at +D0h, entries chained through +28h, the last one in the global
// 00485270), when item passes 004255f0. With a nonzero size the entry is the
// 68h-byte kind (constructor 00448f30, also given the global 004855F0),
// otherwise the 58h-byte kind (0040cfa0); new_object gives the original's
// exception states 0-3 around the four constructions. Returns the last entry.
struct EntryList {
    u8 pad_0[0xd0];
    u32 first;          // +D0
};
static u32 List_AppendEntry(P<EntryList> self, u32 item, u32 arg, u32 size) {
    if (item != 0 && call_this<bool>(0x004255f0, item)) {
        if (self->first == 0) {
            if (size > 0)
                self->first = new_object(0x68, 0x00448f30, size, self, item, G<u32>(0x004855f0), arg);
            else
                self->first = new_object(0x58, 0x0040cfa0, self, item, arg);
            G<u32>(0x00485270) = self->first;
        } else {
            if (size > 0)
                *P<u32>(G<u32>(0x00485270) + 0x28) = new_object(0x68, 0x00448f30, size, self, item, G<u32>(0x004855f0), arg);
            else
                *P<u32>(G<u32>(0x00485270) + 0x28) = new_object(0x58, 0x0040cfa0, self, item, arg);
            G<u32>(0x00485270) = *P<u32>(G<u32>(0x00485270) + 0x28);
        }
    }
    return G<u32>(0x00485270);
}
DECOMP_THISCALL(0x004546d0, List_AppendEntry);
static const u32 SetRect = 0x00477384;

// 00454820: base step 00405c00, then two rectangles at +C0h and +B0h are set
// from the object's rectangle (+8..+14), and virtual slot 4 is called.
static void Obj_SetEdgeRects(P<s32> self, s32 a, s32 b) {
    call_this(0x00405c00, self, a, b);
    call_import(SetRect, self + 0xc0 / 4, self[2] + 0x32, self[5], self[4] + 0x32, self[5] + 0x31);
    call_import(SetRect, self + 0xb0 / 4, self[4], self[3] + 0x32, self[4] + 0x32, self[5]);
    call_virtual(self, 4);
}
DECOMP_THISCALL(0x00454820, Obj_SetEdgeRects);

// The screen-update manager is a global object at 004AAD08; its method 00455840
// marks the 16-pixel tiles under a rectangle (left, top, right, bottom) for redraw.
static const u32 g_screen_updates = 0x004aad08;
static const u32 ScreenUpdates_MarkRect = 0x00455840;

// 00454890: marks the object for redraw, plus, when the flag at offset 88h is
// set, two more rectangles it owns (at C0h and B0h). Returns nothing.
static void Obj_MarkForRedrawWithExtras(P<u8> self) {
    u32 r = call_this(0x00436ab0, self);
    if (self[0x88]) {
        call_this(ScreenUpdates_MarkRect, g_screen_updates, *P<Rect>(self + 0xc0));
        call_this(ScreenUpdates_MarkRect, g_screen_updates, *P<Rect>(self + 0xb0));
        return;
    }
    leave_eax(r & ~0xffu);  // the original leaves the zero flag in AL
}
DECOMP_THISCALL(0x00454890, Obj_MarkForRedrawWithExtras);

static const u32 IntersectRect = 0x0047726c;

// 00454900: redraws a sprite in `area` (00405e60, Sprite_RedrawIn,
// with the two flags), then, while it's shaded (+88h), darkens the parts of
// `area` inside its rectangle +0C0h and, unless +0ADh is set, inside +0B0h
// (00401540). The rectangle is the function's own argument, passed by value
// and handed to IntersectRect by address. Returns nothing; EAX is left as
// the original leaves it (callers may read it).
static void Sprite_RedrawShaded(P<u8> self, Rect area, u32 transparent, u32 flags) {
    u32 area_at = PARAM_ADDR(area, 0);  // before any StackBuf moves the stack
    u32 eax = call_this(0x00405e60, self, area, transparent, flags);
    if (self[0x88]) {
        StackBuf tb(16);
        eax = call_import(IntersectRect, tb.a, self + 0xc0, area_at);
        if (eax) eax = call_fn<u32>(0x00401540, *P<Rect>(tb.a));
        if (self[0xad]) {
            leave_eax((eax & 0xffffff00u) | self[0xad]);
            return;
        }
        if (call_import(IntersectRect, tb.a, self + 0xb0, area_at)) call_fn<u32>(0x00401540, *P<Rect>(tb.a));
        return;
    }
    leave_eax(eax & 0xffffff00u);
}
DECOMP_THISCALL(0x00454900, Sprite_RedrawShaded);

struct HitChild {  // a child of a hit-test container
    u8 pad0[0x28];
    P<HitChild> next;  // +28h
};
struct HitContainer {
    u32 vt;
    u8 pad4[0x9c - 4];
    P<HitChild> selected;  // +9Ch
    u8 pad0a0[0xd0 - 0xa0];
    P<HitChild> first;  // +D0h
};

// 004549e0: the twin of 00454a60 with virtual slot 44h: for a point (x, y) the container accepts
// (slot 8), converts it to local coordinates (00436a40) and offers it to every child but the
// selected one; true when any child took it.
static bool Container_OfferToChildren(P<HitContainer> self, s32 x, s32 y) {
    bool any = false;
    if (!call_virtual<bool>(self, 8, x, y)) return false;
    Point p;
    p = call_this<Point>(0x00436a40, self, x, y);
    for (P<HitChild> it = self->first; it != 0; it = it->next) {
        if (it != self->selected) any = call_virtual<bool>(self, 0x44, it, p.x, p.y) || any;
    }
    return any;
}
DECOMP_THISCALL(0x004549e0, Container_OfferToChildren);

struct PtItem {
    u8 pad0[0x28];
    P<PtItem> next;  // +28h
};
struct PtContainer {
    u32 vt;
    u8 pad4[0x9c - 4];
    P<PtItem> selected;  // +9Ch
    u8 pad0a0[0xd0 - 0xa0];
    P<PtItem> first;  // +D0h
};

// 00454a60: for a point (x, y) the container accepts (virtual slot 8): converts it to local
// coordinates (00436a40) and offers it to every child but the selected one (slot 48h);
// true when any child took it.
static bool Container_PointToChildren(P<PtContainer> self, s32 x, s32 y) {
    bool any = false;
    if (!call_virtual<bool>(self, 8, x, y)) return false;
    Point p;
    p = call_this<Point>(0x00436a40, self, x, y);
    for (P<PtItem> it = self->first; it != 0; it = it->next) {
        if (it != self->selected) any = call_virtual<bool>(self, 0x48, it, p.x, p.y) || any;
    }
    return any;
}
DECOMP_THISCALL(0x00454a60, Container_PointToChildren);

// 00454ae0: key handler. Enter (0Dh) acts on the object at +D8h, Escape (1Bh) on
// the one at +DCh: if it exists and its state at +48h is 1, it is told 2
// (0040d170) and its state at +54h is set to 6. Both keys count as handled (true).
static bool Keys_EnterEscape(P<u8> self, s32 key) {
    bool handled = false;
    switch (key) {
    case 0x0d: {
        P<u8> obj(*P<u32>(self + 0xd8));
        if (obj.a && *P<u16>(obj + 0x48) == 1) {
            call_this(0x0040d170, obj, 2u);
            *P<u16>(*P<u32>(self + 0xd8) + 0x54) = 6;
        }
        handled = true;
        break;
    }
    case 0x1b: {
        P<u8> obj(*P<u32>(self + 0xdc));
        if (obj.a && *P<u16>(obj + 0x48) == 1) {
            call_this(0x0040d170, obj, 2u);
            *P<u16>(*P<u32>(self + 0xdc) + 0x54) = 6;
        }
        handled = true;
        break;
    }
    }
    return handled;
}
DECOMP_THISCALL(0x00454ae0, Keys_EnterEscape);
