// obj60_00449410: object 60 of the game code, functions 00449410..0044adf0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 00449410: enters the critical section at +4; always true.
static bool Lock_Enter(P<u32> self) {
    call_import(0x00477114, self + 1);
    return true;
}
DECOMP_THISCALL(0x00449410, Lock_Enter);

// 00449420: leaves the critical section at +4; always true.
static bool Lock_Leave(P<u32> self) {
    call_import(0x00477118, self + 1);
    return true;
}
DECOMP_THISCALL(0x00449420, Lock_Leave);

// 00449430: constructor of the window class with vtable 004782A8: its base (004544e0), the
// members at +E0h (00405790 with -1, -1, 0, 0), +178h (0044e8d0) and +260h (00427370), kind 10
// at +4 and the fields +744h and +748h cleared.
static P<u8> Win4782a8_Construct(P<u8> self) {
    base_ctor(0x004544e0, self);
    member_ctor(0x00405790, self + 0xe0, 0xffffffffu, 0xffffffffu, 0u, 0u);
    member_ctor(0x0044e8d0, self + 0x178);
    member_ctor(0x00427370, self + 0x260);
    *P<u32>(self) = 0x004782a8;
    *P<u32>(self + 4) = 10;
    *P<u32>(self + 0x744) = 0;
    *P<u32>(self + 0x748) = 0;
    return self;
}
DECOMP_CONSTRUCTOR(0x00449430, Win4782a8_Construct);

// 004494c0: scalar-deleting destructor: runs 004494e0, then frees the object when bit 0 of the flags is set.
// DECOMP_COMPILER_MADE M_00449430: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Obj_004494c0_Destroy(P<u32> self, u8 flags) {
    call_this(0x004494e0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004494c0, Obj_004494c0_Destroy);

// 004494e0: destructor of the window class with vtable 004782A8: closes the member at +E0h and
// the window itself (slot 18h with 0, -1, 0), asks the members at +178h and +260h to clear
// (slot 3Ch), runs 00454630, then destroys the members (00427460 at +260h, 0044e930 at +178h,
// 00405870 at +E0h) and its base (004545a0).
static void Win4782a8_Destroy(P<u8> self) {
    *P<u32>(self) = 0x004782a8;
    call_virtual(self + 0xe0, 0x18, 0u, 0xffffffffu, 0u);
    call_virtual(self, 0x18, 0u, 0xffffffffu, 0u);
    call_virtual(self + 0x178, 0x3c);
    call_virtual(self + 0x260, 0x3c);
    call_this(0x00454630, self);
    member_dtor(0x00427460, self + 0x260);
    member_dtor(0x0044e930, self + 0x178);
    member_dtor(0x00405870, self + 0xe0);
    base_dtor(0x004545a0, self);
}
DECOMP_DESTRUCTOR(0x004494e0, Win4782a8_Destroy);

// 004495b0: shuts the window object down: tells its sub-objects at +E0h and itself (slot 18h)
// with (0, -1, 0), closes the sub-objects at +178h and +260h (slot 3Ch), then 00454630.
static void Win_Shutdown(P<u8> self) {
    call_virtual(self + 0xe0, 0x18, 0u, -1, 0u);
    call_virtual(self, 0x18, 0u, -1, 0u);
    call_virtual(self + 0x178, 0x3c);
    call_virtual(self + 0x260, 0x3c);
    call_this(0x00454630, self);
}
DECOMP_THISCALL(0x004495b0, Win_Shutdown);

// 00449600: opens the dialog: asks slot 18h for the pages 2400h, then 2402h on the object at +0E0h,
// then 00427580 on the one at +260h; builds the controls of the 14h entries 2400h.. of 004855E8
// (00454*6D0: kinds 2406h and 240Ch also stay at +744h and +748h); then page 2401h (slot 18h). Resets
// the cursor (004AA5B8) when the mode 004A9918 is 1, redraws the caption item at +0A0h (00423D20 /
// 00423C50 with 3887h), and when page 2401h worked shows the dialog: flags on the record at +40h,
// +740h = 0, +2Ch bit 2, +88h = 0, 004FD3E0 = 0, slots 1Ch and 0Ch (32h, 10). Returns that result.
struct DlgRec { u8 pad0[0x18]; u8 flag; u8 pad1[0x164 - 0x19]; u32 flags164; };
struct DlgEntry { u8 pad[4]; s32 kind; };
struct Dialog {
    u32 vtbl;  // +0
    u8 pad0[8 - 4];
    s32 x;  // +8
    s32 y;  // +0Ch
    u8 pad1[0x24 - 0x10];
    u8 shown;  // +24h
    u8 pad2[0x2c - 0x25];
    u32 flags2c;  // +2Ch
    u8 pad3[0x40 - 0x30];
    P<DlgRec> rec;  // +40h
    u8 pad4[0x88 - 0x44];
    u8 b88;  // +88h
    u8 pad5[0xa0 - 0x89];
    u32 caption;  // +0A0h
    u8 pad6[0x740 - 0xa4];
    u16 w740;  // +740h
    u8 pad7[2];
    u32 f744;  // +744h
    u32 f748;  // +748h
};
// DECOMP_PLAIN
static u8 Dialog_Open(P<Dialog> self) {
    bool ok;
    u8 first = call_virtual<u8>(self, 0x18, 0x2400u, -1, 0u);
    if (self->rec != 0) self->rec->flag = 1;
    if (first == 0) goto fail;
    if (call_virtual<u8>((u32)self + 0xe0, 0x18, 0x2402u, -1, 0u) == 0) goto fail;
    {
        u8 ready = call_this<u8>(0x00427580, (u32)self + 0x260);
        if (ready == 0) return ready;
    }
    {
        s32 left = 0x14;
        u32 id = 0x2400;
        do {
            P<DlgEntry> entry = call_this(0x00446ea0, 0x004855e8u, id);
            if (entry != 0 && call_this<u8>(0x004255f0, entry) != 0) {
                switch (entry->kind) {
                case 0x2406: self->f744 = call_this(0x004546d0, self, entry, 0u, 0u); break;
                case 0x240c: self->f748 = call_this(0x004546d0, self, entry, 0u, 0u); break;
                default: call_this(0x004546d0, self, entry, 0u, 0u);
                }
            }
            id++;
            left--;
        } while (left != 0);
    }
    {
        ok = call_virtual<u8>(self, 0x18, 0x2401u, -1, 0u) != 0 ? true : false;
        if (G<u32>(0x004a9918) == 1) call_this(0x004061b0, 0x004aa5b8u, 0u);
        if (self->caption != 0) call_this(0x00423d20, 0x004fd220u, self->caption);
        if (self->shown != 0) self->caption = call_this(0x00423c50, 0x004fd220u, 0x3887u, 1u, self->x + 0x32, self->y + 0x32);
        if (!ok) {
        fail:
            return 0;
        }
        self->rec->flag = 1;
        self->rec->flags164 |= 2;
        self->w740 = 0;
        self->flags2c |= 2;
        self->b88 = 0;
        G<u32>(0x004fd3e0) = 0;
        call_virtual(self, 0x1c, 0u);
        call_virtual(self, 0xc, 0x32u, 10u);
        return ok;
    }
}
DECOMP_THISCALL(0x00449600, Dialog_Open);

// __ftol (00466d30): x87 value to integer, rounding toward zero; the low 32 bits.
static u32 ftol(double v) { return (u32)(s64)v; }

// 004497a0: the toolbox's step (the toolbox is 004AA5B8; state 16-bit at
// +740h: 0 closed, 1 opening, 2 closing, 3 open). While opening, the panels
// 004852A0 / 004A9EF0 are told (0042d040 / 00459180 with 0, while 00485328 /
// 004A9F78 are set) and the toolbox slides into the screen (004AAD0C x
// 004AAD10) in proportion to its animation (frame +54h out of the frame count
// at +1Ah of its frame table; the x87 math runs in double precision, as the
// game sets it). While opening or closing it animates (00405c40), its
// highlight (+A0h, method 28h) and itself (method 4) update; the last closing
// frame (+32h) closes it (look 2401h, moved back, new highlight 3887h through
// 004FD220, 00408130(3), and a redraw of its handle at +168h), the last
// opening frame (+1Ah) opens it (+88h shown, state 3, 004FD3E0 = it, its
// rectangle +E8h marked for redraw and kept at +168h, its entries (+D0h, chained
// at +28h) told through method 20h, and outside network games 0044f560(6, 0)
// of 004FD38C). While dragged (+90h = 1) it follows the mouse (00485564/68,
// grab offset +94h/+98h). Closed or open, it reacts to the mouse being over it
// (method 54h): its look (method 1Ch) or animation, and when open its page
// (+E0h) highlight, entries (method 50h) and panels (+178h, +260h, method 28h).
// The result is what the original leaves in EAX. The network test is read through a `game` local
// and tested as `0 != not_net` (keeps the original's setne al / test al,al).
static void Toolbox_Step(P<u32> self) {
    P<u8> b(self.a);
    if (*P<u16>(self.a + 0x740) == 1) {
        if (G<u8>(0x00485328)) call_this(0x0042d040, 0x004852a0u, 0u);
        if (G<u8>(0x004a9f78)) call_this(0x00459180, 0x004a9ef0u, 0u);
        u32 frames = *P<u32>(self[0x40 / 4] + 0x20);
        double ratio = (double)(u64)self[0x54 / 4] / (double)(s32)(u32)*P<u16>(frames + 0x1a);
        s32 x = (s32)self[2];
        if (x < 0) call_virtual(self, 0xc, (u32)x - ftol((double)x * ratio) - 1, self[3]);
        if ((s32)self[4] > (s32)G<u32>(0x004aad0c)) {
            u32 v = ftol((double)(s32)(G<u32>(0x004aad0c) - self[4]) * ratio);
            call_virtual(self, 0xc, v + self[2] - 1, self[3]);
        }
        s32 y = (s32)self[3];
        if (y < 0) call_virtual(self, 0xc, self[2], (u32)y - ftol((double)y * ratio) - 1);
        leave_eax(G<u32>(0x004aad10));
        if ((s32)self[3] > (s32)(G<u32>(0x004aad10) - self[0x3c / 4])) {
            u32 v = ftol((double)(s32)(G<u32>(0x004aad10) - self[5]) * ratio);
            call_virtual(self, 0xc, self[2], v + self[3] - 1);
        }
    }
    u16 state = *P<u16>(self.a + 0x740);
    leave_eax((incoming_eax() & 0xffff0000u) | state);
    if (state == 1 || state == 2) {
        call_this(0x00405c40, self);
        if (self[0xa0 / 4]) call_virtual(self[0xa0 / 4], 0x28);
        call_virtual(self, 4);
        u32 frames = *P<u32>(self[0x40 / 4] + 0x20);
        leave_eax(frames);
        if (self[0x54 / 4] == *P<u16>(frames + 0x32)) {  // closed
            call_virtual(self, 0x18, 0x2401u, 0xffffffffu, 0u);
            call_virtual(self, 0xc, self[2] + 0x31, self[3] + 0x2f);
            u32 highlight = self[0xa0 / 4];
            *P<u16>(self.a + 0x740) = 0;
            if (highlight) call_this(0x00423d20, 0x004fd220u, highlight);
            if (b[0x24]) self[0xa0 / 4] = call_this(0x00423c50, 0x004fd220u, 0x3887u, 0u, self[2] + 0x32, self[3] + 0x32);
            G<u32>(0x004fd3e0) = 0;
            rt_call(0x00408130, 3u);
            u32 handle = self + 0x168 / 4;
            call_import(0x00477384u, handle, self[2] + 0x18, self[3] + 3, self[2] + 0x2c, self[3] + 0xd);  // SetRect
            P<u32> h(handle);
            call_this(0x00455840, 0x004aad08u, *P<Rect>(h.a));
        } else if (self[0x54 / 4] == *P<u16>(frames + 0x1a)) {  // open
            b[0x88] = 1;
            call_virtual(self, 4);
            *P<u16>(self.a + 0x740) = 3;
            G<u32>(0x004fd3e0) = self;
            P<u32> r(self.a + 0xe8), keep(self.a + 0x168);
            *P<Rect>(keep.a) = *P<Rect>(r.a);
            call_this(0x00455840, 0x004aad08u, *P<Rect>(r.a));
            for (u32 e = self[0xd0 / 4]; e; e = *P<u32>(e + 0x28)) call_virtual(e, 0x20);
            u32 game = G<u32>(0x004fd3ac);
            bool not_net = *P<u32>(game + 0x7c4) != 2 ? true : false;
            leave_eax((game & ~0xffu) | (u32)not_net);
            if (0 != not_net) call_this(0x0044f560, G<u32>(0x004fd38c), 6u, 0u);
        }
    }
    if (b[0x90] == 1) {
        call_virtual(self, 0xc, G<u32>(0x00485564) - self[0x94 / 4], G<u32>(0x00485568) - self[0x98 / 4]);
        return;
    }
    if (*P<u16>(self.a + 0x740) == 0) {
        if (!call_virtual<bool>(self, 0x54, G<u32>(0x00485564), G<u32>(0x00485568)) && b[0x90] != 1) {
            if (self[0x28 / 4] == 1) call_virtual(self, 0x1c, 0u);
            else call_this(0x00405c40, self);
        } else if (self[0x28 / 4] != 1) {
            call_virtual(self, 0x1c, 1u);
        }
    }
    if (*P<u16>(self.a + 0x740) == 3) {
        bool hit = call_virtual<bool>(self, 0x54, G<u32>(0x00485564), G<u32>(0x00485568));
        if (!hit && !b[0x90]) {
            u32 v = self[0x108 / 4];
            leave_eax(v);
            if (v) {
                call_virtual(self.a + 0xe0, 0x1c, 0u);
                call_this(0x00455840, 0x004aad08u, *P<Rect>(self.a + 0x168));
            }
        } else {
            if (!hit) leave_eax((incoming_eax() & ~0xffu) | b[0x90]);
            if (self[0x108 / 4] != 1) {
                call_virtual(self.a + 0xe0, 0x1c, 1u);
                call_this(0x00455840, 0x004aad08u, *P<Rect>(self.a + 0x168));
            }
        }
        for (u32 e = self[0xd0 / 4]; e; e = *P<u32>(e + 0x28)) call_virtual(self, 0x50, e);
        leave_eax((incoming_eax() & ~0xffu) | b[0x200]);
        if (b[0x200]) call_virtual(self + 0x178 / 4, 0x28);
        leave_eax((incoming_eax() & ~0xffu) | b[0x2e8]);
        if (b[0x2e8]) call_virtual(self + 0x260 / 4, 0x28);
    }
}
DECOMP_THISCALL(0x004497a0, Toolbox_Step);

// 00449c00: draws the toolbox (00405e60) and its parts: the page
// at +E0h (when the 16-bit +740h is 3), and the panels at +178h and +260h
// (when +200h / +2E8h are 1), each through its method 2Ch. No caller reads
// the result.
static void Toolbox_Draw(P<u8> self, Rect r, u32 extra) {
    call_this(0x00405e60, self, r, extra, 0u);
    if (*P<u16>(self + 0x740) == 3) call_virtual(self + 0xe0, 0x2c, r, extra, 0u);
    if (self[0x200] == 1) call_virtual(self + 0x178, 0x2c, r, extra, 0u);
    if (self[0x2e8] == 1) call_virtual(self + 0x260, 0x2c, r, extra, 0u);
}
DECOMP_THISCALL(0x00449c00, Toolbox_Draw);

// Screen-space rectangle stored inside many game objects at offset 8:
// left, top, right, bottom (right and bottom are exclusive in ContainsPoint).
struct ObjRect {
    u32 vtable;
    u32 field_04;
    s32 left, top, right, bottom;  // +08..+14
};

// 00449ce0: the same test, through another class's method.
static bool Obj_ContainsPoint2(P<ObjRect> self, s32 x, s32 y) { return call_this<bool>(0x00436a10, self, x, y); }
DECOMP_THISCALL(0x00449ce0, Obj_ContainsPoint2);

struct PointHandler {
    u8 pad000[0x178];
    u32 sub1_vtable;  // 178
    u8 pad17c[0x84];
    u8 sub1_on;  // 200
    u8 pad201[0x5f];
    u32 sub2_vtable;  // 260
    u8 pad264[0x84];
    u8 sub2_on;  // 2E8
};
// 00449d00: does any of three handlers take (x, y)? Own method 8, own method 54h, then the
// sub-objects at +178h (when +200h is set) and +260h (when +2E8h is set), each method 8.
static bool Obj_HandlesPoint(P<PointHandler> self, s32 x, s32 y) {
    // STAND-IN: a one-pass loop on a variable (`while (0)` gives the same code only first in a file): the true
    // value of the || gets its block at the end, jumping back to the test, as in the original
    s32 once = 0;
    bool hit;
    do { hit = call_virtual<bool>(self, 8, x, y) || call_virtual<bool>(self, 0x54, x, y); } while (once);
    if (!hit && self->sub1_on) hit = call_virtual<bool>((u32)self + 0x178, 8, x, y) ? true : false;
    if (!hit && self->sub2_on) hit = call_virtual<bool>((u32)self + 0x260, 8, x, y) ? true : false;
    return hit;
}
DECOMP_THISCALL(0x00449d00, Obj_HandlesPoint);

// 00449d80: is (x, y) inside the rectangle at offset 168h?
static bool Obj_ContainsPointAt168(P<u8> self, s32 x, s32 y) {
    P<s32> r = self + 0x168;
    if (x >= r[0] && x < r[2] && y >= r[1] && y < r[3]) return true;
    return false;
}
DECOMP_THISCALL(0x00449d80, Obj_ContainsPointAt168);

// 00449dc0: the view's x origin read into a local first (`s32 vx = G<s32>(0x004aad24)`, a named
// value) keeps `nx - vx` before `+ off_x` (VC5 otherwise moves the global's subtraction last). The same
// for y (vy) is not needed. These give other code: vx and vy together, off_y in a local,
// `off_y + (ny - G)`, the y line as two stores, gx/gy locals in the 00485558 packing line.
// The cursor object's fields as the function reads them; its image's width and its anchor's
// offsets are reached through P<> fields.
struct CursorImage {
    u8 pad0[0x14];
    u16 width;  // +14h
};
struct CursorAnchor {
    u8 pad0[0x2e];
    s16 dx;  // +2Eh
    s16 dy;  // +30h
};
struct CursorObj {
    u32 vt;
    u32 pad4;
    s32 left;  // +8
    s32 top;  // +0Ch
    u8 pad10[0x3c - 0x10];
    s32 height;  // +3Ch
    P<CursorImage> img;  // +40h
    u8 pad44[0x90 - 0x44];
    u8 follow;  // +90h
    u8 pad91[3];
    s32 off_x;  // +94h
    s32 off_y;  // +98h
    u32 pad9c;
    u32 attached;  // +A0h
    u8 pada4[0xad - 0xa4];
    u8 docked;  // +ADh
    u8 padae[0xe8 - 0xae];
    Rect frame;  // +E8h
    u8 padf8[0x120 - 0xf8];
    P<CursorAnchor> anchor;  // +120h
    u8 pad124[0x168 - 0x124];
    Rect hit;  // +168h
    u8 pad178[0x1b0 - 0x178];
    s32 side1_w;  // +1B0h
    u8 pad1b4[0x200 - 0x1b4];
    u8 side1;  // +200h
    u8 pad201[0x298 - 0x201];
    s32 side2_w;  // +298h
    u8 pad29c[0x2e8 - 0x29c];
    u8 side2;  // +2E8h
    u8 pad2e9[0x740 - 0x2e9];
    u16 mode;  // +740h
};
// 00449dc0: moves the cursor object to (x, y): unless the mode at +740h is 1 clamps the
// position to the playfield (0 .. 004AAD0C minus the width at +40h, and the side panels at
// +1B0h / +298h when shown; the height against 004AAD10), moves the sprite (00454820) and the
// parts at +E0h, +178h and +260h, recomputes the hit rectangle at +168h, and, when
// the mouse follows (+90h) and the position changed, moves the real cursor too.
// DECOMP_SYMBOLS 128: STAND-IN, names in front of 00449dc0 in this object (50..255 match)
static void Cursor_MoveTo(P<CursorObj> self, s32 x, s32 y) {
    s32 nx = x, ny = y;
    if (self->mode != 1) {
        if (self->docked == 1) {
            if (nx < 0) nx = 0;
            else if (self->side1 != 0 && nx > G<s32>(0x004aad0c) - self->side1_w - self->img->width) nx = G<s32>(0x004aad0c) - self->side1_w - self->img->width;
            else if (self->side2 != 0 && nx > G<s32>(0x004aad0c) - self->img->width - self->side2_w) nx = G<s32>(0x004aad0c) - self->img->width - self->side2_w;
            else if (nx > G<s32>(0x004aad0c) - self->img->width) nx = G<s32>(0x004aad0c) - self->img->width;
        } else {
            if (nx < 0) nx = 0;
            if (self->side1 != 0 && nx < self->side1_w) nx = self->side1_w;
            else if (self->side2 != 0 && nx < self->side2_w) nx = self->side2_w;
            else if (nx > G<s32>(0x004aad0c) - self->img->width) nx = G<s32>(0x004aad0c) - self->img->width;
        }
        if (y < 0) ny = 0;
        else if (y > G<s32>(0x004aad10) - self->height) ny = G<s32>(0x004aad10) - self->height;
    }
    call_this(0x00454820, self, nx, ny);
    P<CursorAnchor> a = self->anchor;
    call_virtual(self.a + 0xe0, 0xc, a->dx + nx, a->dy + ny);
    if (self->docked != 0) {
        if (self->side1 != 0) call_virtual(self.a + 0x178, 0xc, self->img->width + nx, ny + 0xe);
        if (self->side2 != 0) call_virtual(self.a + 0x260, 0xc, self->img->width + nx, ny + 0xe);
    } else {
        if (self->side1 != 0) call_virtual(self.a + 0x178, 0xc, nx - self->side1_w, ny + 0xe);
        if (self->side2 != 0) call_virtual(self.a + 0x260, 0xc, nx - self->side2_w, ny + 0xe);
    }
    if (self->mode == 0) {
        call_import(0x00477384, P<Rect>(&self->hit), self->left + 0x18, self->top + 3, self->left + 0x2c, self->top + 0xd);
    } else {
        self->hit = self->frame;
    }
    if (self->follow != 0 && (nx != x || ny != y)) {
        StackVar<Point> pt;
        s32 vx = G<s32>(0x004aad24);
        P<Point>(pt.a)->x = nx - vx + self->off_x;
        P<Point>(pt.a)->y = ny - G<s32>(0x004aad28) + self->off_y;
        call_import(0x00477378, *P<u32>(G<u32>(0x004aa4a0) + 8), pt.a);
        call_import(0x00477250, P<Point>(pt.a)->x, P<Point>(pt.a)->y);
        ny = (u32)(u16)((s16)(ny - G<s32>(0x004aad28)) + (s16)self->off_y) << 16;
        if (ny == 0) { }  // STAND-IN: a second use keeps the y half its own statement (no code)
        nx -= G<s32>(0x004aad24);
        nx = (u16)((s16)nx + (s16)self->off_x);
        if (nx == 0) { }  // STAND-IN: the same for the x half (both halves lifetimes: `or ebx,edi`)
        G<u32>(0x00485558) = ny | nx;
        u32 mouse = 0x004854c8u;
        call_this(0x00410a20, mouse);
    }
    if (self->attached != 0) call_virtual(self->attached, 0xc, self->left + 0x32, self->top + 0x32);
}
DECOMP_THISCALL(0x00449dc0, Cursor_MoveTo);

// The control of 0044a0c0: x/y at +8/+0Ch, a drag flag at +90h with the grab offset at +94h/+98h, a
// dirty flag at +0ADh, sub-objects at +178h and +260h (shown when +200h / +2E8h), mode word at +740h.
struct SubPart {
    u32 vtbl;
};
struct Control {
    u32 vtbl;
    u8 pad0[8 - 4];
    s32 x, y;
    u8 pad1[0x90 - 0x10];
    u8 dragging;
    u8 pad2[3];
    s32 grabX, grabY;
    u8 pad3[0xad - 0x9c];
    u8 dirty;
    u8 pad4[0x178 - 0xae];
    SubPart partA;
    u8 pad5[0x200 - 0x17c];
    u8 partAShown;
    u8 pad6[0x260 - 0x201];
    SubPart partB;
    u8 pad7[0x2e8 - 0x264];
    u8 partBShown;
    u8 pad8[0x740 - 0x2e9];
    s16 mode;
};

// 0044a0c0: mouse press at (x, y). Nothing in modes 1 and 2 or in mode 3 with the flag +1BC of
// 00485258 set. A drag in progress (+90h) just ends. Otherwise slot 54h decides: when it takes the
// press in mode 0 or 3 a drag starts (the grab offset of the mouse 00485574/00485578 from the
// position), and in any other mode (not 0) the shown sub-objects (+178h, +260h) are offered the press
// (slots 8 then 10h), then 004549E0. In mode 0, with 004855AC clear, slot 8 may take it (0044A9D0).
static bool Control_OnPress(P<Control> self, s32 x, s32 y) {
    s16 mode = self->mode;
    if (mode != 1 && mode != 2 && (mode != 3 || *P<u8>(G<u32>(0x00485258) + 0x1bc) == 0)) {
        if (self->dragging != 0) {
            self->dragging = 0;
            return true;
        }
        if (call_virtual<bool>(self, 0x54, x, y) && (self->mode == 0 || self->mode == 3)) {
            self->grabX = G<s32>(0x00485574) - self->x;
            self->grabY = G<s32>(0x00485578) - self->y;
            self->dragging = 1;
            return true;
        }
        if (self->mode == 0) {
            if (G<u8>(0x004855ac) == 0 && call_virtual<bool>(self, 8, x, y)) {
                call_this(0x0044a9d0, self, 1u);
                return true;
            }
            return false;
        }
        if (self->partAShown != 0) {
            if (call_virtual<bool>(P<SubPart>(&self->partA), 8, x, y)) {
                bool taken = call_virtual<bool>(P<SubPart>(&self->partA), 0x10, x, y);
                if (self->partAShown != 0) return taken;
                self->dirty = 1;
                return taken;
            }
        }
        if (self->partBShown != 0) {
            if (call_virtual<bool>(P<SubPart>(&self->partB), 8, x, y)) {
                bool taken = call_virtual<bool>(P<SubPart>(&self->partB), 0x10, x, y);
                if (self->partBShown != 0) return taken;
                self->dirty = 1;
                return taken;
            }
        }
        return call_this<bool>(0x004549e0, self, x, y);
    }
    return false;
}
DECOMP_THISCALL(0x0044a0c0, Control_OnPress);

// Written as a macro: as an inline function its P<> operators stayed calls.
#define TOOLBOX_RELEASE_BUTTONS(self) \
    { \
        u32 list = *P<u32>(self + 0xd0); \
        if (self[0x200]) call_virtual(self + 0x178, 0x54, list, 0u); \
        if (self[0x2e8]) call_this(0x004277d0, self + 0x260, list, 0u); \
        self[0xad] = 0; \
        rt_call(0x004089d0, 0u); \
        for (; list != 0; list = *P<u32>(list + 0x28)) { \
            switch (*P<u32>(*P<u32>(list + 0x44) + 4)) { \
            case 0x2403: case 0x2404: case 0x2405: case 0x2406: case 0x2409: case 0x240a: \
                call_this(0x0040d170, list, 1u); \
                break; \
            } \
        } \
    }

// 0044a250: a click on one of the toolbox's buttons (virtual method 48h): when
// the button takes it (its method 8 with the two click arguments), by id:
// 2403h-2405h open the first panel on page 3, 2 or 4 (pressed again: closed;
// the panel as self.n() + 0x178, so its vtable loads before the +0ADh store),
// 2406h sets game mode 1 (0: released), 2409h/240Ah the second panel on page 1
// or 5, 240Bh toggles 004FD3DC, 240Ch 00407d00 and the toolbox's method 50h,
// 240Eh toggles the object at 004FD3BC (its +0B4h, 00413530). Returns whether
// the button took the click.
#ifndef __clang__  // context only (VC5): STAND-IN, 340 empty blocks set 0044a250's operand-order keys (276..402 work)
static void Context_0044a250() { { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } }
#endif
static bool Toolbox_Click(P<u8> self, u32 button, u32 x, u32 y) {
    if (button != 0 && *P<u8>(button + 0x56) != 0 && call_virtual<bool>(button, 0x08, x, y)) {
    switch (*P<u32>(*P<u32>(button + 0x44) + 4)) {
    case 0x2406:
        if (*P<s16>(button + 0x48) == 1) {
            call_this(0x0044f560, G<u32>(0x004fd38c), 7u, 0x2406u);
            call_this(0x0040d170, button, 2u);
            rt_call(0x004089d0, 1u);
            return true;
        }
        call_this(0x0040d170, button, 1u);
        rt_call(0x004089d0, 0u);
        return true;
    case 0x2405:
        if (*P<s16>(button + 0x48) == 1) {
            TOOLBOX_RELEASE_BUTTONS(self)
            call_this(0x0040d170, button, 2u);
            call_virtual(self + 0x178, 0x54, button, 4u);
            s32 room = G<s32>(0x004aad0c) - *P<s32>(self + 0x1b0) - (s32)*P<u16>(*P<u32>(self + 0x40) + 0x14);
            s32 left = *P<s32>(self + 8);
            if (left > room) {
                self[0xad] = 0;
                call_virtual(self, 0x0c, left, *P<u32>(self + 0x0c));
                call_virtual(self + 0x178, 0x04);
                call_this(0x0044f560, G<u32>(0x004fd38c), 8u, 0u);
                return true;
            }
            self[0xad] = 1;
            call_virtual(self, 0x0c, left, *P<u32>(self + 0x0c));
            call_virtual(self + 0x178, 0x04);
            call_this(0x0044f560, G<u32>(0x004fd38c), 8u, 0u);
            return true;
        }
        call_this(0x0040d170, button, 1u);
        self[0xad] = 0;
        call_virtual(self.n() + 0x178, 0x54, button, 0u);
        return true;
    case 0x2404:
        if (*P<s16>(button + 0x48) == 1) {
            TOOLBOX_RELEASE_BUTTONS(self)
            call_this(0x0040d170, button, 2u);
            call_virtual(self + 0x178, 0x54, button, 2u);
            s32 room = G<s32>(0x004aad0c) - *P<s32>(self + 0x1b0) - (s32)*P<u16>(*P<u32>(self + 0x40) + 0x14);
            s32 left = *P<s32>(self + 8);
            if (left > room) {
                self[0xad] = 0;
                call_virtual(self, 0x0c, left, *P<u32>(self + 0x0c));
                call_virtual(self + 0x178, 0x04);
                call_this(0x0044f560, G<u32>(0x004fd38c), 8u, 0u);
                return true;
            }
            self[0xad] = 1;
            call_virtual(self, 0x0c, left, *P<u32>(self + 0x0c));
            call_virtual(self + 0x178, 0x04);
            call_this(0x0044f560, G<u32>(0x004fd38c), 8u, 0u);
            return true;
        }
        call_this(0x0040d170, button, 1u);
        self[0xad] = 0;
        call_virtual(self.n() + 0x178, 0x54, button, 0u);
        return true;
    case 0x2403:
        if (*P<s16>(button + 0x48) == 1) {
            TOOLBOX_RELEASE_BUTTONS(self)
            call_this(0x0040d170, button, 2u);
            call_virtual(self + 0x178, 0x54, button, 3u);
            s32 room = G<s32>(0x004aad0c) - *P<s32>(self + 0x1b0) - (s32)*P<u16>(*P<u32>(self + 0x40) + 0x14);
            s32 left = *P<s32>(self + 8);
            if (left > room) {
                self[0xad] = 0;
                call_virtual(self, 0x0c, left, *P<u32>(self + 0x0c));
                call_virtual(self + 0x178, 0x04);
                call_this(0x0044f560, G<u32>(0x004fd38c), 8u, 0u);
                return true;
            }
            self[0xad] = 1;
            call_virtual(self, 0x0c, left, *P<u32>(self + 0x0c));
            call_virtual(self + 0x178, 0x04);
            call_this(0x0044f560, G<u32>(0x004fd38c), 8u, 0u);
            return true;
        }
        call_this(0x0040d170, button, 1u);
        self[0xad] = 0;
        call_virtual(self.n() + 0x178, 0x54, button, 0u);
        return true;
    case 0x2409:
        if (*P<s16>(button + 0x48) == 1) {
            TOOLBOX_RELEASE_BUTTONS(self)
            call_this(0x0040d170, button, 2u);
            s32 room = G<s32>(0x004aad0c) - (s32)*P<u16>(*P<u32>(self + 0x40) + 0x14) - *P<s32>(self + 0x298);
            *P<bool>(self + 0xad) = *P<s32>(self + 8) <= room ? true : false;
            call_this(0x004277d0, self + 0x260, button, 1u);
            call_virtual(self, 0x0c, *P<u32>(self + 8), *P<u32>(self + 0x0c));
            call_virtual(self + 0x260, 0x04);
            call_this(0x0044f560, G<u32>(0x004fd38c), 7u, 0x2409u);
            return true;
        }
        call_this(0x0040d170, button, 1u);
        self[0xad] = 0;
        call_this(0x004277d0, self + 0x260, button, 0u);
        return true;
    case 0x240a:
        if (*P<s16>(button + 0x48) == 1) {
            TOOLBOX_RELEASE_BUTTONS(self)
            call_this(0x0040d170, button, 2u);
            s32 room = G<s32>(0x004aad0c) - (s32)*P<u16>(*P<u32>(self + 0x40) + 0x14) - *P<s32>(self + 0x298);
            *P<bool>(self + 0xad) = *P<s32>(self + 8) <= room ? true : false;
            call_this(0x004277d0, self + 0x260, button, 5u);
            call_virtual(self, 0x0c, *P<u32>(self + 8), *P<u32>(self + 0x0c));
            call_virtual(self + 0x260, 0x04);
            call_this(0x0044f560, G<u32>(0x004fd38c), 7u, 0x240au);
            return true;
        }
        call_this(0x0040d170, button, 1u);
        call_this(0x004277d0, self + 0x260, button, 0u);
        TOOLBOX_RELEASE_BUTTONS(self)
        return true;
    case 0x240b:
        if (*P<s16>(button + 0x48) == 1) {
            call_this(0x0040d170, button, 2u);
            G<u8>(0x004fd3dc) = 1;
        } else {
            call_this(0x0040d170, button, 1u);
            G<u8>(0x004fd3dc) = 0;
        }
        call_this(0x0044f560, G<u32>(0x004fd38c), 7u, 0x240bu);
        return true;
    case 0x240e: {
        u32 obj = G<u32>(0x004fd3bc);
        if (obj != 0) {
            if (*P<u8>(obj + 0xb4) != 0)
                call_this(0x00413530, obj, 0u);
            else
                call_this(0x00413530, obj, 1u);
            call_this(0x0044f560, G<u32>(0x004fd38c), 7u, 0x240eu);
            return true;
        }
        break;
    }
    case 0x240c:
        call_this(0x0044f560, G<u32>(0x004fd38c), 7u, 0x240cu);
        rt_call(0x00407d00);
        call_virtual(self, 0x50, button);
        return true;
    default:
        if (*P<s16>(button + 0x48) == 1) {
            call_this(0x0040d170, button, 2u);
            *P<u16>(button + 0x54) = 6;
        }
        break;
    }
    return true;
    }
    return false;
}
DECOMP_THISCALL(0x0044a250, Toolbox_Click);

struct ItemNode44a {  // a list entry: next at +28h, its kind record at +44h (kind id at +4)
    u8 pad[0x28];
    P<ItemNode44a> next;
    u8 pad2c[0x44 - 0x2c];
    P<u32> info;
};
struct Window44a {
    u32 vtable;
    u8 pad04[4];
    s32 x, y;           // +08h, +0Ch
    u8 pad10[0x24 - 0x10];
    u8 f24;             // +24h
    u8 pad25[0x88 - 0x25];
    u8 open;            // +88h
    u8 pad89[0xa0 - 0x89];
    P<u32> badge;       // +A0h
    u8 pada4[0xad - 0xa4];
    u8 fad;             // +ADh
    u8 padae[0xd0 - 0xae];
    P<ItemNode44a> items;  // +D0h
    u8 padd4[0x178 - 0xd4];
    u32 part178;        // +178h: embedded object
    u8 pad17c[0x200 - 0x17c];
    u8 has178;          // +200h
    u8 pad201[0x260 - 0x201];
    u32 part260;        // +260h: embedded object
    u8 pad264[0x2e8 - 0x264];
    u8 has260;          // +2E8h
    u8 pad2e9[0x740 - 0x2e9];
    u16 state;          // +740h
};

// 0044a9d0: opens (flag set) or closes the window. Opening: message 2400h (1), state 1, moves it
// (virtual 0Ch) to x - 31h, y - 2Fh, makes the badge (00423c50 id 3879h) when +24h is set. Closing:
// virtual 4, releases what each item holds (0040d170 for kinds 2403h..2406h, 2409h, 240Ah), state 2.
static void Window44a_SetOpen(P<Window44a> self, u8 open) {
    if (open != 0) {
        if (self->open == 0) {
            call_virtual(self, 0x18, 0x2400u, 1u, 0u);
            self->state = 1;
            call_virtual(self, 0xc, self->x - 0x31, self->y - 0x2f);
            rt_call(0x00408130, 4u);
            if (self->badge != 0) call_this(0x00423d20, 0x004fd220u, self->badge);
            if (self->f24 != 0) self->badge = (P<u32>)call_this(0x00423c50, 0x004fd220u, 0x3879u, 1u, self->x + 0x32, self->y + 0x32);
            if (G<u32>(0x004fd3bc) != 0) call_this(0x004135b0, G<u32>(0x004fd3bc), 1u);
        }
    } else {
        if (self->open != 0) {
            call_virtual(self, 4);
            P<ItemNode44a> item = self->items;
            self->open = 0;
            if (self->has178 != 0) call_virtual((u32)self + 0x178, 0x54, item, 0u);
            if (self->has260 != 0) call_this(0x004277d0, (u32)self + 0x260, item, 0u);
            self->fad = 0;
            rt_call(0x004089d0, 0u);
            for (; item != 0; item = item->next) {
                switch (item->info[1]) {
                case 0x2403:
                case 0x2404:
                case 0x2405:
                case 0x2406:
                case 0x2409:
                case 0x240a:
                    call_this(0x0040d170, item, 1u);
                }
            }
            if (G<u8>(0x004fd199) != 0) call_this(0x0041d9b0, 0x004a9990u, 0x0047e2a0u);
            call_virtual(self, 0x18, 0x2400u, 2u, 0u);
            P<u32> badge = self->badge;
            self->state = 2;
            if (badge != 0) call_virtual(badge, 0x1c, 2u);
            if (G<u32>(0x004fd3bc) != 0) call_this(0x004135b0, G<u32>(0x004fd3bc), 0u);
        }
    }
}
DECOMP_THISCALL(0x0044a9d0, Window44a_SetOpen);

// 0044ab80: closes the pending input: tells the sub-objects at +178h (when +200h is set) and
// +260h (when +2E8h is set) about the list head at +0D0h, clears +0AD, runs 004089D0(0), and
// runs 0040D170(1) on every list entry (next at +28h) whose type (+44h -> +4) is 2403h-2406h, 2409h or 240Ah.
static void Obj_ResetList(P<u8> self) {
    P<u8> node = *P<u32>(self + 0xd0);
    if (*P<u8>(self + 0x200) != 0) call_virtual(self + 0x178, 0x54, node, 0u);
    if (*P<u8>(self + 0x2e8) != 0) call_this(0x004277d0, self + 0x260, node, 0u);
    *P<u8>(self + 0xad) = 0;
    rt_call(0x004089d0, 0u);
    for (; node.a != 0; node = *P<u32>(node + 0x28)) {
        switch (*P<u32>(*P<u32>(node + 0x44) + 4)) {
        case 0x2403:
        case 0x2404:
        case 0x2405:
        case 0x2406:
        case 0x2409:
        case 0x240a:
            call_this(0x0040d170, node, 1u);
        }
    }
}
DECOMP_THISCALL(0x0044ab80, Obj_ResetList);


// 0044ac20: one tick of a toolbar button (+54h: 16-bit countdown, run down to 0
// after a press; at 0 a hover look returns to normal). Then by the button's id
// (+44h, its +4): 2407h, 2408h and 240Fh act once the countdown is over, after
// calling 0044f560 of 004FD38C with 7 and their id: 2407h runs 0041e120 of
// 004A9990 unless that call answers true, 2408h runs 0041d320 of
// 004A9990 with 0047E2A0, 240Fh runs 0044a9d0(0) of this toolbar. 240Bh, 240Ch,
// 240Dh and 240Eh set the button's look (0040d170) from game state (004FD3DC;
// 00485210 with 004AAD0C against 004851D8; the network session's +7C4h, which
// when it isn't 2 also triggers 0044f560(0, 0) after a press; 004FD3BC and its
// +B4h). Always answers false.
static bool Toolbar_ButtonTick(P<u8> self, u32 button) {
    if (!button) return false;
    P<s16> countdown(button + 0x54);
    if (*countdown >= 0) *countdown -= 1;
    if (*countdown == 0 && *P<s16>(button + 0x48) == 2) call_this(0x0040d170, button, 1u);
    switch (*P<u32>(*P<u32>(button + 0x44) + 4)) {
        case 0x2407:
            if (*countdown == 0 && !call_this<u8>(0x0044f560, G<u32>(0x004fd38c), 7u, 0x2407u)) call_this(0x0041e120, 0x004a9990u);
            break;
        case 0x2408:
            if (*countdown == 0) {
                call_this<u8>(0x0044f560, G<u32>(0x004fd38c), 7u, 0x2408u);
                call_this(0x0041d320, 0x004a9990u, 0x0047e2a0u);
            }
            break;
        case 0x240b:
            if (G<u8>(0x004fd3dc) == 1) call_this(0x0040d170, button, 2u);
            else call_this(0x0040d170, button, 1u);
            break;
        case 0x240e: {
            u32 e = G<u32>(0x004fd3bc);
            if (e && !*P<u8>(e + 0xb4)) call_this(0x0040d170, button, 1u);
            else call_this(0x0040d170, button, 2u);
            break;
        }
        case 0x240d: {
            bool offline;
            if (*P<u32>(G<u32>(0x004fd3ac) + 0x7c4) != 2) offline = true; else offline = false;
            if (offline) {
                if (*countdown == 0) {
                    call_this(0x0040d170, button, 2u);
                    call_this<u8>(0x0044f560, G<u32>(0x004fd38c), 0u, 0u);
                } else {
                    call_this(0x0040d170, button, 1u);
                }
            } else {
                call_this(0x0040d170, button, 3u);
            }
            break;
        }
        case 0x240c:
            if (G<u8>(0x00485210) && G<s32>(0x004aad0c) <= G<s32>(0x004851d8)) call_this(0x0040d170, button, 2u);
            else call_this(0x0040d170, button, 1u);
            break;
        case 0x240f:
            if (*countdown == 0) {
                call_this<u8>(0x0044f560, G<u32>(0x004fd38c), 7u, 0x240fu);
                call_this(0x0044a9d0, self, 0u);
            }
            break;
    }
    return false;
}
DECOMP_THISCALL(0x0044ac20, Toolbar_ButtonTick);

struct PairToggle {
    u8 pad0[0x48];
    s16 side;  // +48h: 1 or 2
};
struct KeyScreen744 {
    u8 pad0[0x740];
    s16 state;  // +740h
    u16 pad742;
    P<PairToggle> pair;  // +744h
};
static inline bool ModeIs4() { return G<u32>(0x004851f4) == 4; }
// 0044adf0: key handler: in state 3 (+740h), Escape (1Bh) runs 0044A9D0; Backspace (8) or Delete
// (2Eh), when the mode at 004851F4 is 4, flips the object at +744h between its two sides.
static bool KeyScreen744_OnKey(P<KeyScreen744> self, u32 key) {
    bool handled = false;
    if (self->state == 3) {
        switch (key) {
        case 0x1b:
            call_this(0x0044a9d0, self, 0u);
            return true;
        case 8:
        case 0x2e:
            if (ModeIs4()) {
                if (self->pair->side == 1) {
                    rt_call(0x004089d0, 1u);
                    call_this(0x0040d170, self->pair, 2u);
                } else {
                    rt_call(0x004089d0, 0u);
                    call_this(0x0040d170, self->pair, 1u);
                }
                call_this(0x00411760, 0x004854c8u);
                handled = true;
            }
            break;
        }
    }
    return handled;
}
DECOMP_THISCALL(0x0044adf0, KeyScreen744_OnKey);
