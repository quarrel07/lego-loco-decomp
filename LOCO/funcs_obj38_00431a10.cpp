// obj38_00431a10: object 38 of the game code, functions 00431a10..00433860; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
#include <stdlib.h>
#include <math.h>

// 00431a10: a stored picture of the game object 4FD3ACh, 4Ch bytes per entry from +518h.
struct Slot4c {  // 4Ch bytes per entry from +518h of the game object 4FD3AC: a stored picture
    u8 pad[0x3c];
    u32 size;   // +3Ch
    s16 width;  // +40h
    s16 height; // +42h
    u32 data;   // +44h
};

// 00431a10: draws the stored picture of entry *index (if it has data) at the rectangle: a
// 20h-byte surface object (0042a110) is sized (0042a850), filled with the data, drawn
// (0042b050) and deleted.
static void SlotPicture_Draw(P<Rect> where, P<s32> index) {
    P<Slot4c> slot;
    if (*index >= 0)
        slot = (P<Slot4c>)(G<u32>(0x004fd3ac) + 0x518 + *index * 0x4c);
    else
        slot = (P<Slot4c>)0u;
    if (slot != 0 && slot->data != 0) {
        u32 pic = new_object(0x20, 0x0042a110);
        call_this(0x0042a850, pic, (s32)slot->width, (s32)slot->height, 0u, 0u, 0u);
        mem_copy(*P<u32>(pic + 0x18), slot->data, slot->size);
        call_this(0x0042b050, pic, *P<Rect>(where), G<u32>(0x004fd3c4), Rect(0, 0, slot->width, slot->height), 0x10u);
        if (pic != 0) call_virtual(pic, 0, 1u);
    }
}
DECOMP_STDCALL(0x00431a10, SlotPicture_Draw);

// 00431b30: draws the markers of map record `*which` (004FD3AC +518h, 4Ch bytes each; its
// list at +38h, next at +10h) into the panel's window (+8: 00426b00 / 00426b90): each marker
// at a place other than (0, 0) (+4, +8) is mapped into `clip` (00425ac0, with the record's
// area 0, 0, +32h, +34h), kept inside it, and drawn as a circle of its owner's color (+0Ch,
// as 00431ed0), larger with more highlight pixels when it is the selected owner (+270h,
// flag +274h).
static void Panel_DrawMarkers(P<u8> self, u32 clip, u32 which) {
    s32 n = *P<s32>(which);
    P<u8> rec = n >= 0 ? G<u32>(0x004fd3ac) + 0x518 + n * 0x4c : 0;
    Rect area;
    area.left = 0;
    area.top = 0;
    area.right = *P<s16>(rec + 0x32);
    area.bottom = *P<s16>(rec + 0x34);
    u32 dc = call_this(0x00426b00, self, *P<u32>(self + 8));
    u32 pen = call_import(0x00477058, 0u, 1u, 0u);
    u32 oldPen = call_import(0x0047703c, dc, pen);
    s32 y = 1;
    which = 1;
    rt_call(0x00425ac0, PARAM_ADDR(which, 4), PARAM_ADDR(y, 0), PARAM_ADDR(area, 0), clip);
    s32 w = (s32)which - *P<s32>(clip);
    s32 h = y - *P<s32>(clip + 4);
    for (P<u8> m = *P<u32>(rec + 0x38); m != 0; m = *P<u32>(m + 0x10)) {
        which = *P<u32>(m + 4);
        y = *P<s32>(m + 8);
        if ((s32)which <= 0 && y <= 0) continue;
        s32 owner = m[0xc];
        s32 per = *P<s32>(G<u32>(0x004fd3ac) + 0xc);
        u32 color;
        switch (owner % per + owner / per * 3) {
        case 0: color = 0xff; break;
        case 1: color = 0x283fa; break;
        case 2: color = 0xfcfef; break;
        case 3: color = 0xc2249d; break;
        case 4: color = 0xf1500c; break;
        case 5: color = 0x8000; break;
        case 6: color = 0xff92fe; break;
        case 7: color = 0x575757; break;
        default: color = 0xd2d2d2;
        }
        u32 brush = call_import(0x00477070, color);
        u32 oldBrush = call_import(0x0047703c, dc, brush);
        which = *P<u32>(m + 4);
        y = *P<s32>(m + 8);
        rt_call(0x00425ac0, PARAM_ADDR(which, 4), PARAM_ADDR(y, 0), PARAM_ADDR(area, 0), clip);
        if ((s32)which >= *P<s32>(clip + 8)) which = *P<s32>(clip + 8) - w - 1;
        if ((s32)which < *P<s32>(clip)) which = *P<s32>(clip);
        if (y >= *P<s32>(clip + 0xc)) y = *P<s32>(clip + 0xc) - h - 1;
        if (y < *P<s32>(clip + 4)) y = *P<s32>(clip + 4);
        Rect box;
        box.left = which;
        box.top = y;
        box.right = which + w;
        box.bottom = y + h;
        if (self[0x274] != 0 && *P<u32>(self + 0x270) == m[0xc]) call_import(0x00477290, PARAM_ADDR(box, 0), 5u, 5u);
        else call_import(0x00477290, PARAM_ADDR(box, 0), 3u, 3u);
        call_import(0x00477044, dc, box.left, box.top, box.right, box.bottom);
        if (self[0x274] != 0 && *P<u32>(self + 0x270) == m[0xc]) {
            call_import(0x00477078, dc, box.left + 4, box.top + 3, 0xffffffu);
            call_import(0x00477078, dc, box.left + 3, box.top + 4, 0xffffffu);
            call_import(0x00477078, dc, box.left + 4, box.top + 4, 0xffffffu);
            call_import(0x00477078, dc, box.left + 5, box.top + 4, 0xdcdcdcu);
            call_import(0x00477078, dc, box.left + 4, box.top + 5, 0xdcdcdcu);
            call_import(0x00477078, dc, box.left + 5, box.top + 5, 0xdcdcdcu);
        } else {
            call_import(0x00477078, dc, box.left + 2, box.top + 2, 0xffffffu);
            call_import(0x00477078, dc, box.left + 3, box.top + 3, 0xdcdcdcu);
        }
        call_import(0x0047703c, dc, oldBrush);
        call_import(0x00477048, brush);
    }
    call_import(0x0047703c, dc, oldPen);
    call_import(0x00477048, pen);
    call_this(0x00426b90, self, *P<u32>(self + 8), dc, 1u, 0u);
}
DECOMP_THISCALL(0x00431b30, Panel_DrawMarkers);

// 00431ed0: draws one round marker of the panel's nine at (x, y) with a black pen and a brush of the color for `slot` (picked from the table by slot % per + slot / per * 3); the marker is larger (7 instead of 4) when it is the selected one (+270h, flag +274h), and gets highlight pixels.
static void Panel_DrawMarker(P<u8> self, u32 dc, s32 x, s32 y, s32 slot) {
    u32 pen = call_import(0x00477058, 0u, 1u, 0u);
    u32 oldPen = call_import(0x0047703c, dc, pen);
    s32 per = *P<s32>(G<u32>(0x004fd3ac) + 0xc);
    u32 color;
    switch (slot % per + slot / per * 3) {
    case 0: color = 0xff; break;
    case 1: color = 0x283fa; break;
    case 2: color = 0xfcfef; break;
    case 3: color = 0xc2249d; break;
    case 4: color = 0xf1500c; break;
    case 5: color = 0x8000; break;
    case 6: color = 0xff92fe; break;
    case 7: color = 0x575757; break;
    default: color = 0xd2d2d2;
    }
    u32 brush = call_import(0x00477070, color);
    u32 oldBrush = call_import(0x0047703c, dc, brush);
    Rect box;
    box.left = x;
    box.right = x + 4;
    box.top = y;
    box.bottom = y + 4;
    if (*P<u8>(self + 0x274) != 0 && *P<s32>(self + 0x270) == slot) call_import(0x00477290, PARAM_ADDR(box, 0), 7u, 7u);
    else call_import(0x00477290, PARAM_ADDR(box, 0), 4u, 4u);
    call_import(0x00477044, dc, box.left, box.top, box.right, box.bottom);
    if (*P<u8>(self + 0x274) != 0 && *P<s32>(self + 0x270) == slot) {
        call_import(0x00477078, dc, box.left + 5, box.top + 4, 0xffffffu);
        call_import(0x00477078, dc, box.left + 4, box.top + 5, 0xffffffu);
        call_import(0x00477078, dc, box.left + 5, box.top + 5, 0xffffffu);
        call_import(0x00477078, dc, box.left + 6, box.top + 5, 0xdcdcdcu);
        call_import(0x00477078, dc, box.left + 5, box.top + 6, 0xdcdcdcu);
        call_import(0x00477078, dc, box.left + 6, box.top + 6, 0xdcdcdcu);
    } else {
        call_import(0x00477078, dc, box.left + 3, box.top + 3, 0xffffffu);
        call_import(0x00477078, dc, box.left + 4, box.top + 4, 0xdcdcdcu);
    }
    call_import(0x0047703c, dc, oldBrush);
    call_import(0x0047703c, dc, oldPen);
    call_import(0x00477048, pen);
    call_import(0x00477048, brush);
}
DECOMP_THISCALL(0x00431ed0, Panel_DrawMarker);

// Is the game state (004851F4) this value?
static inline bool GameStateIs(s32 state) { return G<s32>(0x004851f4) == state; }
#pragma intrinsic(abs)

// 00432120: the same without the message and virtual call.
static u32 Window8_Close(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    if (G<u32>(0x004aa4a0) != 0 && !GameStateIs(10)) {
        rt_call(0x00408130, 3u);
        return 0;
    }
    return call_this(0x00426a90, self, a, b, c, d);
}
DECOMP_THISCALL(0x00432120, Window8_Close);
#pragma function(abs)


// 00432170: mouse click on the panel (the point packed in the first argument): the button at +F0h plays its press (shifted picture, 150 ms) and runs 00408130(3); the two zones at +130h and +260h play a random sound out of a group; the button at 2C0h's rectangle redraws pressed, runs 0043D620 and redraws normal. Returns 0.
static u32 Panel_OnClick(P<u8> self, u32 /*a*/, u32 /*b*/, u32 /*c*/, u32 pt) {
    u32 x = pt & 0xffff;
    u32 y = pt >> 16;
    if (call_import(0x0047734c, self + 0xf0, x, y)) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, x, y, 4u);
        P<u8> hdr(*P<u32>(self + 0x28c));
        u32 piece = *P<u32>(self + 0x288);
        {
            StackBuf rb(16);
            P<Rect> press(rb.a);
            press->right = *P<u16>(hdr + 0x14);
            press->left = 0;
            press->top = 0;
            press->bottom = *P<u16>(hdr + 0x16);
            call_import(0x00477374, rb.a, press->right, 0u);
            call_this(0x0042b050, piece, *P<Rect>(self + 0xf0), G<u32>(0x004fd3c4), *P<Rect>(rb.a), 0u);
        }
        call_import(0x004770c4, 0x96u);
        rt_call(0x00408130, 3u);
        return 0;
    }
    if (call_import(0x0047734c, self + 0x130, x, y)) {
        s32 snd = (s32)rt_call(0x00466150) / 0x1fff + 0x500f;
        call_this(0x004479d0, 0x004855e8u, snd, x, y, 4u);
        return 0;
    }
    if (call_import(0x0047734c, self + 0x260, x, y)) {
        s32 snd = (s32)rt_call(0x00466150) / 0x1fff + 0x50f3;
        call_this(0x004479d0, 0x004855e8u, snd, x, y, 4u);
        return 0;
    }
    if (call_import(0x0047734c, *P<u32>(self + 0x2c0) + 4, x, y)) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, x, y, 4u);
        call_this(0x00454c30, *P<u32>(self + 0x2c0), 1u, 0u);
        call_this(0x00426b70, self, *P<Rect>(*P<u32>(self + 0x2c0) + 4));
        call_this(0x0043d620, G<u32>(0x004fd3ac));
        call_import(0x004770c4, 0x96u);
        call_this(0x00454c30, *P<u32>(self + 0x2c0), 0u, 0u);
        call_this(0x00426b70, self, *P<Rect>(*P<u32>(self + 0x2c0) + 4));
    }
    return 0;
}
DECOMP_THISCALL(0x00432170, Panel_OnClick);
#pragma intrinsic(abs)

// 004323c0: forwards its four arguments to virtual method 38h.
static void Obj_ForwardVirtual38(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    call_virtual(self, 0x38, a, b, c, d);
}
DECOMP_THISCALL(0x004323c0, Obj_ForwardVirtual38);
#pragma function(abs)

// 004323e0: message handler: on a message with wparam 4Dh it toggles the flag at +274h, (when
// the state of 004FD3AC at +7C4h is 2 runs 004316F0(0)), runs 00431560 for the main rectangle
// (+140h) with the current index of 004FD3AC (+7D0h) and for each of the nine other
// rectangles (+150h, 10h apart) except that index, then 00426B70 with the rectangle built from
// +120h, +124h, +148h, +12Ch. Every message then goes on to the base handler 00422EA0.
static void Window_ToggleSlots(P<u8> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    if (wparam == 0x4d) {
        self[0x274] = self[0x274] == 0;
        if (*P<u32>(G<u32>(0x004fd3ac) + 0x7c4) == 2) call_this(0x004316f0, self, 0u);
        call_this(0x00431560, self, *P<Rect>(self + 0x140), *P<u32>(G<u32>(0x004fd3ac) + 0x7d0), 0u);
        s32 i = 0;
        P<u8> slot = self + 0x150;
        s32 current = *P<s32>(G<u32>(0x004fd3ac) + 0x7d0);
        do {
            if (current != i) {
                call_this(0x00431560, self, *P<Rect>(slot), i, 0u);
                slot = slot + 0x10;
            }
            i++;
        } while (i < 9);
        Rect rc;
        rc.right = *P<s32>(self + 0x148);
        rc.top = *P<s32>(self + 0x124);
        rc.left = *P<s32>(self + 0x120);
        rc.bottom = *P<s32>(self + 0x12c);
        call_this(0x00426b70, self, rc);
    }
    call_this(0x00422ea0, self, hwnd, msg, wparam, lparam);
}
DECOMP_THISCALL(0x004323e0, Window_ToggleSlots);

static const u32 DefWindowProcA = 0x00477358;   // import table slots
#pragma intrinsic(abs)

// 004324f0: window procedure: on a close command (WM_SYSCOMMAND 112h, SC_CLOSE-like
// code F140h) runs 00408130(3) and 00463670, then the default handling.
static void Window8_Proc(u32 hwnd, u32 msg, u32 wp, u32 lp) {
    if (msg == 0x112 && (wp & 0xfff0) == 0xf140) {
        rt_call(0x00408130, 3u);
        rt_call(0x00463670);
    }
    call_import(DefWindowProcA, hwnd, msg, wp, lp);
}
DECOMP_STDCALL(0x004324f0, Window8_Proc);

struct GridInfo {
    u8 pad0[0xc];
    s32 cols, rows;
};
struct GridWin {
    u32 vtbl;
    u8 pad0[0x60 - 4];
    s32 hoverX, hoverY;
    s32 leaveX, leaveY;
    u8 pad1[0xf0 - 0x70];
    Rect rectA;
    u8 pad2[0x120 - 0x100];
    Rect grid;
    Rect rectC;
    u8 pad3[0x260 - 0x140];
    Rect rectD;
    s32 cell;
    u8 pad5[0x27d - 0x274];
    u8 gridOn;
};
#pragma function(abs)

// 00432540: a mouse move to the point in `pos` (low word x, high word y). Over the rectangles at +0F0h,
// +260h or +130h it hands the leave position (+68h) to virtual slot 0Ch and does nothing else. Over the
// grid (+120h, when +27Dh is set) it works out the cell (the grid split in thirds, then 004FD3AC's
// columns and rows): a new cell is reported (0x5015, x, y, 4 to 004479D0 on 004855E8) and kept at
// +270h; leaving the grid reports it once and resets +270h to -1. The hover position (+60h) goes to
// slot 0Ch at the end.
// DECOMP_SYMBOLS 198: STAND-IN, register choices of 00432540 in this file
static u32 GridWin_OnMove(P<GridWin> self, u32 a, u32 b, u32 c, u32 pos) {
    Point pt;
    pt.x = pos & 0xffff;
    pt.y = pos >> 16;
    if (call_import(0x0047734c, P<Rect>(&self->rectA), pt.x, pt.y) || call_import(0x0047734c, P<Rect>(&self->rectD), pt.x, pt.y) || call_import(0x0047734c, P<Rect>(&self->rectC), pt.x, pt.y)) {
        call_virtual(self, 0xc, self->leaveX, self->leaveY, 0u, 1u);
        return 0;
    }
    if (call_import(0x0047734c, P<Rect>(&self->grid), pt.x, pt.y) && self->gridOn != 0) {
        s32 col = (pt.x - self->grid.left) / ((self->grid.right - self->grid.left) / 3);
        s32 row = (pt.y - self->grid.top) / ((self->grid.bottom - self->grid.top) / 3);
        col++;
        row++;
        P<GridInfo> info = G<u32>(0x004fd3ac);
        if (col <= info->cols && row <= info->rows) {
            s32 cell = (row - 1) * info->cols + col - 1;
            if (cell != self->cell) {
                call_this(0x004479d0, 0x004855e8u, 0x5015u, pt.x, pt.y, 4u);
                self->cell = cell;
            }
        } else if (self->cell >= 0) {
            call_this(0x004479d0, 0x004855e8u, 0x5015u, pt.x, pt.y, 4u);
            self->cell = -1;
        }
    } else if (self->cell >= 0) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, pt.x, pt.y, 4u);
        self->cell = -1;
    }
    call_virtual(self, 0xc, self->hoverX, self->hoverY, 0u, 1u);
    return 0;
}
DECOMP_THISCALL(0x00432540, GridWin_OnMove);
#pragma intrinsic(abs)

// 004326f0: constructor: base 00433A20, then vtable 00477EB8, state 4 at +88h, +F0h cleared.
static P<u8> Obj10_Construct(P<u8> self, u32 a) {
    base_ctor(0x00433a20, self, a);
    *P<u32>(self) = 0x00477eb8;
    self[0x88] = 4;
    *P<u32>(self + 0xf0) = 0;
    return self;
}
DECOMP_CONSTRUCTOR(0x004326f0, Obj10_Construct);

// 00432720: deleting form of the destructor that calls 00432740.
// DECOMP_COMPILER_MADE M_004326f0 M_00432740: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u8> Obj7_DestroyDelete(P<u8> self, u32 flags) {
    call_this(0x00432740, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00432720, Obj7_DestroyDelete);
#pragma function(abs)

// 00432740: destructor of the class with vtable 00477EB8: when it is the current object
// (004855B0), tells 004854C8 (004113a0 with 0); closes it (004336a0) if +0F0h is set;
// then its base (00433be0).
static void Obj477eb8_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477eb8;
    if (G<u32>(0x004855b0) == self) call_this(0x004113a0, 0x004854c8u, 0u);
    if (*P<u32>(self + 0xf0) != 0) call_this(0x004336a0, self);
    base_dtor(0x00433be0, self);
}
DECOMP_DESTRUCTOR(0x00432740, Obj477eb8_Destroy);

struct MoverCell {  // a map cell: position at +4Ch / +50h
    u8 pad0[0x4c];
    s32 x;  // +4Ch
    s32 y;  // +50h
};
struct MoverObj {  // a moving object (vtable at +0)
    u32 vtable;
    u8 pad0[0x24 - 4];
    u8 flag;  // +24h
    u8 pad1[3];
    s32 state;  // +28h
    u8 pad2[0x4c - 0x2c];
    s32 x;  // +4Ch
    s32 y;  // +50h
    u8 pad3[0x89 - 0x54];
    u8 done;  // +89h
    u8 pad4[2];
    u32 target_a;  // +8Ch
    u32 target_b;  // +90h
    u8 pad5[0xa0 - 0x94];
    s32 timer;  // +0A0h
    u8 pad6[4];
    s32 goal_x;  // +0A8h
    s32 goal_y;  // +0ACh
    u8 pad7[0xc4 - 0xb0];
    s32 cell_x;  // +0C4h
    s32 cell_y;  // +0C8h
    s32 seen_x;  // +0CCh
    s32 seen_y;  // +0D0h
    u8 pad8[0xdc - 0xd4];
    s32 busy;  // +0DCh
    u8 pad9[0xe8 - 0xe0];
    s32 mode;  // +0E8h
};

// Whether two positions differ, and whether a mover has seen no cell yet (both -1).
static inline bool Point_Differs(Point a, Point b) {
    return a.x != b.x || a.y != b.y;
}
static inline bool Mover_Unseen(P<MoverObj> m) {
    return m->seen_x == -1 && m->seen_y == -1;
}
// 004327b0: one step of a mover: nothing when done (+89h) or its state (+28h) is above 7; with
// the global 0048548C set and a request it takes virtual 5Ch; while busy (+0DCh) it heads for its
// goal (virtual 48h, or 00434100 on arrival) unless virtual 58h says it is occupied; otherwise,
// when its timer (+0A0h) is behind the global 004A99B4, 00434040 picks a mode that is acted on
// (00434260 with the target at +8Ch / +90h, or for mode 3 follows the cell found by 0041e1f0 and
// draws a new timer). Ends with 00433160 for a settled mover (+24h = 1).
static void Mover_Step(P<MoverObj> self, u32 request) {
    if (self->done != 0) return;
    call_this(0x00433c50, self, request);
    if (self->state > 7) return;
    if (G<u8>(0x0048548c) != 0 && request != 0) {
        call_virtual(self, 0x5c, request);
    } else if (self->busy != 0) {
        if (call_virtual(self, 0x58) == 0) {
            if (self->x == self->goal_x && self->y == self->goal_y) call_this(0x00434100, self, self->mode);
            else call_virtual(self, 0x48, *P<Point>(&self->x));
        }
    } else if (self->timer < G<s32>(0x004a99b4)) {
        self->mode = call_this(0x00434040, self, G<s32>(0x004a99b4));
        switch (self->mode) {
        case 3: {
            P<MoverCell> cell = call_this(0x0041e1f0, 0x004a9990u, 2u);
            if (cell != 0 && Point_Differs(*P<Point>(&cell->x), *P<Point>(&self->cell_x)))
                call_virtual(self, 0x40, cell->x, cell->y);
            if (Mover_Unseen(self))
                self->timer = (s32)rt_call(0x00466150) % 0x15 + 10 + G<s32>(0x004a99b4);
            break;
        }
        case 2:
            call_this(0x00434260, self, self->target_b);
            break;
        case 1:
            call_this(0x00434260, self, self->target_a);
            break;
        }
    }
    if (self->busy == 0 && self->flag == 1) call_this(0x00433160, self);
}
DECOMP_THISCALL(0x004327b0, Mover_Step);

// The records of 00432940. Spot: values at +4Ch/+50h, four neighbors at +0C4h, four counts at +0D4h
// and a value at +0E4h. Cursor: the time (+0A4h), the position (+0A8h), the values taken from the
// spot (+0B8h, +0BCh, +0C0h), the previous position (+0C4h) and the pending thing (+0F0h).
struct SpotLink {
    u8 pad[0xe4];
    s32 value;
};
struct Spot {
    u8 pad0[0x4c];
    u32 f4c, f50;
    u8 pad1[0xc4 - 0x54];
    P<SpotLink> neighbor[4];
    u32 counts[4];
    s32 value;
};
struct Cursor {
    u32 vtbl;
    u8 pad0[0x4c - 4];
    Point pos;  // +4Ch
    u8 pad1[0xa4 - 0x54];
    u32 time;  // +0A4h
    Point cell;  // +0A8h
    u8 pad2[0xb8 - 0xb0];
    u32 vb8, vbc;
    s32 value;  // +0C0h
    Point last;  // +0C4h
    u8 pad3[0xf0 - 0xcc];
    u32 pending;  // +0F0h
};
static inline bool Cursor_IsNone(Point p) {
    return p.x == -1 && p.y == -1;
}
static inline bool Cursor_Differs(Point a, Point b) {
    return a.x != b.x || a.y != b.y;
}
// 00432940: stamps the time (004A99B4) at +0A4h. With no cell (-1, -1) or while 004FD198 is clear it
// only resets the move (00433DC0 with -1, -1) when nothing is pending. Otherwise it moves the cell
// (the old one to +0C4h) when it changed, finds the spot there (00457CE0 on 004AAD08 with 0Ch and
// 900h) and takes its +4Ch/+50h; its value (+0E4h) goes to +0C0h, or when that is -1 the value of
// the neighbor with the smallest non-zero count (0FFh if there is none). Then 00433530 handles the
// pending thing, or virtual 48h gets the position +4Ch/+50h.
static void Cursor_MoveTo(P<Cursor> self, Point cell) {
    Point none;
    none.x = -1;
    none.y = -1;
    self->time = G<u32>(0x004a99b4);
    if (Cursor_IsNone(cell) || G<u8>(0x004fd198) == 0) {
        if (self->pending == 0) call_this<Point>(0x00433dc0, self, none, 1u);
        return;
    }
    if (Cursor_Differs(self->cell, cell)) {
        self->last = self->cell;
        self->cell = cell;
    }
    P<Spot> spot = call_this(0x00457ce0, 0x004aad08u, 0xcu, self->cell.x, self->cell.y, 0x900u);
    if (spot != 0) {
        self->vb8 = spot->f4c;
        self->vbc = spot->f50;
        if (spot->value != -1) {
            self->value = spot->value;
        } else {
            u8 best = 0;
            for (u8 i = 1; i < 4; i++) {
                if (spot->counts[i] > 0u && (spot->counts[i] < spot->counts[best] || spot->counts[best] == 0)) best = i;
            }
            P<SpotLink> link = spot->neighbor[best];
            if (link != 0) self->value = link->value;
            else self->value = 0xff;
        }
    }
    if (self->pending != 0) {
        call_this(0x00433530, self, self->pending);
        return;
    }
    call_virtual(self, 0x48, self->pos.x, self->pos.y);
}
DECOMP_THISCALL(0x00432940, Cursor_MoveTo);

struct TrackPiece {  // the piece kind of a map object
    u32 vtable;
    u32 id;  // +4
    u8 kind;  // +8
};
struct TrackItem {  // an object on the map grid that belongs to the track graph
    u8 pad_0[0x40];
    P<TrackPiece> piece;  // +40h
    u8 pad_44[0x4c - 0x44];
    Point pos;  // +4Ch
    u8 pad_54[0xc4 - 0x54];
    P<TrackItem> next[4];  // +C4h: the neighbor in each direction
    u32 dist[4];  // +D4h: the distance to it
    u32 node;  // +E4h: its node in the graph, -1 for none
};
struct GraphLink {
    u8 pad_0[8];
    u32 a;  // +8
    u32 b;  // +Ch
};
struct GraphNode {
    u32 vtable;
    P<TrackItem> item;  // +4
    P<GraphLink> links[4];  // +8
};
struct TrackGraph {
    u8 pad_0[8];
    P<u32> nodes;  // +8: P<GraphNode> each
};
struct Walker2 {  // something that walks along the track graph
    u8 pad_0[0xa8];
    Point home;  // +A8h
    Point near_item;  // +B0h
    Point at;  // +B8h
    u32 node;  // +C0h
    u8 pad_c4[0xcc - 0xc4];
    Point goal;  // +CCh
    u8 pad_d4[0xf0 - 0xd4];
    u32 f0;  // +F0h
};

static inline s32 Tile_Of(s32 v) { return v < 0 ? -1 : v >> 4; }
static inline u8 Piece_Kind(P<TrackItem> item) { return item->piece == 0 ? (u8)0 : item->piece->kind; }

// Is (x, y) a different point from (px, py)?
static inline bool Differs(s32 x, s32 y, Point p) { return (x == p.x && y == p.y) ? 0 : 1; }

// 00432ae0: picks the point the walker heads for when sent to target: along the track graph
// from the object under target (kind 0Ch, or kind 3 when +F0h is set), else back home or to
// the nearest kind-0Ch object within 30h; -1 when none. Then starts the move (00433dc0).
static void Walker2_PickGoal(P<Walker2> self, Point target) {
    u16 kind = 0;
    P<TrackItem> obj = call_this(0x00455620, 0x004aad08u, Tile_Of(target.x), Tile_Of(target.y), 0u);
    if (obj != 0) kind = Piece_Kind(obj);
    u32 node;
    if (kind == 0xc || (kind == 3 && self->f0 != 0)) {
        node = obj->node;
        if (node == 0xffffffff && Differs(target.x, target.y, self->at)) {
            u8 best = 0;
            for (u8 i = 1; i < 4; i++) {
                if (obj->dist[i] > 0u && (obj->dist[i] < obj->dist[best] || obj->dist[best] == 0)) best = i;
            }
            P<TrackItem> nb = obj->next[best];
            if (nb == 0) goto fail;
            u8 dir = call_this<u8>(0x0045dd80, G<u32>(0x004fd190), nb->node, self->node);
            if (dir == ((best - 2) & 3) &&
                !call_fn<bool>(0x0045c7c0, *P<Point>(&self->at), *P<Point>(&obj->pos), *P<Point>(&obj->next[best]->pos)) &&
                obj->next[dir] != 0)
                best = dir;
            P<TrackItem> to = obj->next[best];
            self->goal.x = to->pos.x;
            self->goal.y = to->pos.y;
            u32 to_node = obj->next[best]->node;
            if (to_node == self->node) {
                if (call_fn<bool>(0x0045c7c0, *P<Point>(&self->at), *P<Point>(&obj->pos), *P<Point>(&to->pos))) {
                    self->goal = self->at;
                } else if (call_fn<bool>(0x0045c7c0, *P<Point>(&obj->pos), *P<Point>(&self->at), *P<Point>(&self->goal))) {
                    self->goal = self->at;
                }
            }
            call_this(0x0045dd80, G<u32>(0x004fd190), to_node, self->node);
        } else if (node != 0xffffffff && node != self->node) {
            u8 r = call_this<u8>(0x0045dd80, G<u32>(0x004fd190), node, self->node);
            switch (r) {
            case 0x80:
                break;
            case 0xff:
                self->node = call_virtual(self, 0x4c, G<u32>(0x004fd190), obj->node);
                {
                    P<TrackItem> at = P<GraphNode>(P<TrackGraph>(G<u32>(0x004fd190))->nodes[self->node])->item;
                    self->at = at->pos;
                }
                call_virtual(self, 0x48, target.x, target.y);
                break;
            default: {
                P<GraphLink> link = P<GraphNode>(P<TrackGraph>(G<u32>(0x004fd190))->nodes[obj->node])->links[r];
                if (link != 0) {
                    u32 other = link->a;
                    if (other == obj->node) other = link->b;
                    P<TrackItem> to = P<GraphNode>(P<TrackGraph>(G<u32>(0x004fd190))->nodes[other])->item;
                    self->goal.x = to->pos.x;
                    self->goal.y = to->pos.y;
                    if (other == self->node &&
                        call_fn<bool>(0x0045c7c0, *P<Point>(&self->at), *P<Point>(&obj->pos), *P<Point>(&to->pos))) {
                        self->goal = self->at;
                    }
                    if (other != self->node) call_this(0x0045dd80, G<u32>(0x004fd190), other, self->node);
                }
                break;
            }
            }
        } else if (Differs(target.x, target.y, self->at)) {
            self->goal = self->at;
        } else if ((u32)call_fn<s32>(0x0045c7a0, target, *P<Point>(&self->home)) <= 0x900) {
            self->goal = self->home;
        } else {
        fail:
            self->goal.x = -1;
            self->goal.y = -1;
        }
    } else {
        u32 home = call_fn<s32>(0x0045c7a0, target, *P<Point>(&self->home));
        P<TrackItem> found = call_this(0x00457ce0, 0x004aad08u, 0xcu, target.x, target.y, 0x30u);
        if (found == 0) goto fail;
        self->near_item.x = found->pos.x;
        self->near_item.y = found->pos.y;
        u32 there = call_fn<s32>(0x0045c7a0, target, *P<Point>(&found->pos));
        if (there > 0x900) goto fail;
        if (home < there) {
            self->goal = self->home;
        } else {
            self->goal.x = found->pos.x;
            self->goal.y = found->pos.y;
        }
    }
    call_this<Point>(0x00433dc0, self, *P<Point>(&self->goal), 1u);
}
DECOMP_THISCALL(0x00432ae0, Walker2_PickGoal);

// The settings a follower reads (+40h): how many steps between moves (+169h) and the most it
// moves at once (+168h).
struct FollowCfg {
    u8 pad0[0x168];
    u8 reach;       // +168
    u8 every;       // +169
};

// What a follower follows: +4Ch/+50h its point.
struct FollowSpot {
    u8 pad0[0x40];
    u32 owner;      // +40
    u8 pad44[0x4c - 0x44];
    Point pos;      // +4C
};

struct FollowLink {
    u8 pad0[0x14];
    P<FollowSpot> spot;  // +14
};

struct FollowTarget {
    u8 pad0[0x10];
    P<FollowSpot> at;    // +10
    u8 pad14[0x20 - 0x14];
    P<FollowLink> link;  // +20
    u8 pad24[0x5c - 0x24];
    u32 mode;            // +5C
};

// An object that follows the pointer or a target (00433dc0's object).
struct Follower {
    u32 vtable;
    u8 pad4[0x24 - 4];
    u8 active;      // +24
    u8 pad25[0x40 - 0x25];
    P<FollowCfg> cfg;    // +40
    u8 pad44[0x4c - 0x44];
    s32 gx;         // +4C
    s32 gy;         // +50
    u8 pad54[0x98 - 0x54];
    s32 rx;         // +98
    s32 ry;         // +9C
    u8 padA0[0xcc - 0xa0];
    s32 px;         // +CC
    s32 py;         // +D0
    u8 padD4[0xdc - 0xd4];
    s32 length;     // +DC
    u32 moves;      // +E0
    u8 tick;        // +E4
    u8 padE5[0xf0 - 0xe5];
    P<FollowTarget> target;  // +F0
};
#pragma intrinsic(abs)

// 00432fd0: one step of the follower. Without a target, every `every` steps it moves toward the
// pointer (00433dc0, at most `reach`) when method 54h allows it and 00433370 doesn't object
// (else 00433160); after more than 10 moves its rest point (+98h) becomes the grab point. With a
// target it moves to the target's point and, for mode 0 or 1 with a linked spot whose owner passes
// 0044bd90, measures the distance to it (sqrt of 0045c7a0) and calls 004336a0 within 20h.
// Returns the last length (+0DCh).
static u32 Follower_Step(P<Follower> self) {
    if (self->target == 0) {
        self->tick = self->tick + 1;
        if (self->active != 0 && self->tick >= self->cfg->every) {
            self->tick = 0;
            Point p;
            p = call_this<Point>(0x00433dc0, self, *P<Point>(&self->px), (u32)self->cfg->reach);
            s32 x = p.x;
            s32 y = p.y;
            if (call_virtual<u8>(self, 0x54, p) == 1 && !call_this<u8>(0x00433370, self, x, y)) {
                call_this(0x004331b0, self);
                call_virtual(self, 0xc, x, y);
                if (++self->moves > 10) {
                    self->rx = self->gx;
                    self->ry = self->gy;
                    self->moves = 0;
                    return self->length;
                }
            } else {
                call_this(0x00433160, self);
                return self->length;
            }
        }
    } else {
        Point at = self->target->at->pos;
        call_virtual(self, 0xc, at.x, at.y);
        P<FollowTarget> tg = self->target;
        u32 mode = tg->mode;
        P<FollowSpot> spot;
        if ((mode == 0 || mode == 1) && (spot = tg->link->spot) != 0 && call_this<bool>(0x0044bd90, spot->owner)) {
            P<FollowSpot> s = self->target->link->spot;
            s32 d2 = call_fn<s32>(0x0045c7a0, *P<Point>(&self->px), *P<Point>(&s->pos));
            self->length = (s32)sqrt((double)d2);
            if (self->length <= 0x20) call_this(0x004336a0, self);
        }
    }
    return self->length;
}
DECOMP_THISCALL(0x00432fd0, Follower_Step);

struct StateObj {
    u32 vtable;       // 00
    u8 pad04[0x24];
    s32 mode;         // 28
    u8 pad2c[0x5c];
    u8 level;         // 88
};

// 00433160: picks a mode from the level byte (0 -> 5, 1-2 -> 6, 3-4 -> 4, else 7) and
// calls virtual method 1Ch with it when the current mode (+28h) differs.
static void State_UpdateMode(P<StateObj> self) {
    u8 lv = self->level;
    if (lv <= 0) {
        if (self->mode != 5) {
            call_virtual(self, 0x1c, 5u);
            return;
        }
    } else if (lv <= 2) {
        if (self->mode != 6) {
            call_virtual(self, 0x1c, 6u);
            return;
        }
    } else if (lv <= 4) {
        if (self->mode != 4) {
            call_virtual(self, 0x1c, 4u);
            return;
        }
    } else if (self->mode != 7) {
        call_virtual(self, 0x1c, 7u);
    }
}
DECOMP_THISCALL(0x00433160, State_UpdateMode);

struct StickObj {
    u32 vtable;       // 00
    u8 pad04[0x24];
    s32 mode;         // 28
    u8 pad2c[0xa8];
    s32 dx;           // D4
    s32 dy;           // D8
};

static inline s32 AbsValue(s32 v) { return abs(v); }

// 004331b0: picks a mode from a direction vector (dx at +D4h, dy at +D8h): the larger
// axis decides; x+ -> 2, x- -> 0, y+ -> 1, y- -> 3. Calls virtual method 1Ch with the
// mode when it differs from the current one (+28h).
static void Stick_UpdateMode(P<StickObj> self) {
    s32 x = self->dx;
    s32 y = self->dy;
    if (AbsValue(x) > AbsValue(y)) {
        if (x > 0) {
            if (self->mode != 2) {
                call_virtual(self, 0x1c, 2u);
                return;
            }
        } else if (self->mode != 0) {
            call_virtual(self, 0x1c, 0u);
            return;
        }
    } else if (y > 0) {
        if (self->mode != 1) {
            call_virtual(self, 0x1c, 1u);
            return;
        }
    } else if (self->mode != 3) {
        call_virtual(self, 0x1c, 3u);
    }
}
DECOMP_THISCALL(0x004331b0, Stick_UpdateMode);

struct MoverTarget { u8 _0[0x98]; s32 x, y; };
struct Mover {
    u32 vtbl;
    u8 _4[4];
    s32 x;              // +08
    s32 y;              // +0C
    u8 _10[0x14];
    u8 active;          // +24
    u8 _25[0x4c - 0x25];
    s32 home_x, home_y; // +4C
    u8 _54[0x98 - 0x54];
    s32 goal_x, goal_y; // +98
    u8 _a0[0xdc - 0xa0];
    s32 distance;       // +DC
    u32 stuck;          // +E0
    u8 turns;           // +E4
    u8 _e5[0xf0 - 0xe5];
    s32 has_target;     // +F0
};

// Whether the target holds no position (-1, -1).
static inline bool Target_None(P<MoverTarget> t) { return t->x == -1 && t->y == -1; }
#pragma function(abs)

// 00433220: one step of the mover's turn counter (+E4h, byte): once it passes 2 while the mover is
// active (+24h) or has a target (+F0h) it restarts, marks it active and heads for the position the
// target holds at (+98h, +9Ch): when that is (-1, -1) it stops (00433160), else 00433DC0 gives the
// cell (a0, a1), 004331B0 runs and the mover tries slot 54h / 0Ch for (a0, y) and (x, a1) with its own
// position (+8, +0Ch), nudging one cell on a side that stayed equal when neither moved it. Counts up
// +E0h while the distance (+DCh) is positive; past 10 it takes the home position (+4Ch, +50h) as its
// goal. Returns +DCh (1 when it doesn't step).
static s32 Mover_Step_j4(P<Mover> self, P<MoverTarget> target) {
    bool got = false;
    self->turns = self->turns + 1;
    u8 turns = self->turns;
    if ((self->active == 0 && self->has_target == 0) || turns < 3) return 1;
    self->turns = 0;
    self->active = 1;
    if (Target_None(target)) {
        call_this(0x00433160, self);
    } else {
        Point cell;
        cell = call_this<Point>(0x00433dc0, self, *P<Point>(&target->x), 1u);
        s32 a0 = cell.x;
        s32 a1 = cell.y;
        call_this(0x004331b0, self);
        s32 y = self->y;
        if (call_virtual<u8>(self, 0x54, a0, y) == 1) {
            call_virtual(self, 0xc, a0, y);
            got = true;
        }
        s32 x = self->x;
        if (call_virtual<u8>(self, 0x54, x, a1) == 1) {
            call_virtual(self, 0xc, x, a1);
            got = true;
        }
        if (!got) {
            if (self->x == a0) call_virtual(self, 0xc, self->x + 1, self->y);
            if (self->y == a1) call_virtual(self, 0xc, self->x, self->y + 1);
        }
    }
    s32 distance = self->distance;
    if (distance > 0) self->stuck++;
    if (self->stuck > 10u) {
        self->goal_x = self->home_x;
        self->goal_y = self->home_y;
        self->stuck = 0;
    }
    return distance;
}
DECOMP_THISCALL(0x00433220, Mover_Step_j4);

struct StepKind {  // the object at +40h of a target: kind at +4, step type byte at +63Ah
    u8 pad0[4];
    s32 kind;  // +4
    u8 pad1[0x63a - 8];
    u8 step;  // +63Ah
};
struct StepNode {  // a node with a status word at +5Ch
    u8 pad0[0x5c];
    s32 status;  // +5Ch
};
struct StepTarget {  // the target found by 00433ec0: flag at +28h, kind object at +40h, position at +4Ch/+50h, node at +118h
    u8 pad0[0x28];
    s32 flag;  // +28h
    u8 pad1[0x40 - 0x2c];
    P<StepKind> info;  // +40h
    u8 pad2[0x4c - 0x44];
    s32 x;  // +4Ch
    s32 y;  // +50h
    u8 pad3[0x118 - 0x54];
    P<StepNode> node;  // +118h
};
struct Stepper {  // a mover: position at +4Ch/+50h, goal at +0CCh/+0D0h
    u8 pad0[0x4c];
    s32 x;  // +4Ch
    s32 y;  // +50h
    u8 pad1[0xcc - 0x54];
    s32 goal_x;  // +0CCh
    s32 goal_y;  // +0D0h
};

static inline s32 Rand_Sign() {
    s32 m = (s32)rt_call(0x00466150) % 2;
    return m != 0 ? -1 : 1;
}

// 00433370: looks up a target (00433ec0 with kind 3). A target whose info kind is 0C6Ch/0C6Eh
// fails if its flag is 1. For step type 12h or 13h it either hands over to 0044c370/00433530
// (target node status 0 or 1) or sets the goal next to the target: on the other axis, 4
// short of its position when the target is farther along, else 4 past it; on this axis,
// the target's coordinate, offset by a random 15..25 step in a random direction (type 12h
// x, 13h y) when both stand level. Returns true (false for no target or the flagged kinds).
static u8 Stepper_Aim(P<Stepper> self, s32 a, s32 b) {
    u8 ok = 0;
    P<StepTarget> t = call_this(0x00433ec0, self, 3u, *P<Point>(PARAM_ADDR(a, 0)));
    if (t != 0) {
        P<StepKind> info = t->info;
        ok = 1;
        s32 kind;
        if (info == 0) kind = -1;
        else kind = info->kind;
        if (kind == 0xc6c || kind == 0xc6e) {
            if (t->flag == 1) ok = 0;
        } else {
            u8 step = info->step;
            if (step == 0x12) {
                P<StepNode> n = t->node;
                if (n != 0 && (n->status == 0 || n->status == 1) && call_this<bool>(0x0044c370, n)) {
                    call_this(0x00433530, self, t->node);
                } else {
                    if (self->x == t->x) {
                        // STAND-IN: sign as (-2 or 0) + 1; plain `% 2 ? -1 : 1` sorts below the length (C2 calls it first)
                        self->goal_x = (((s32)rt_call(0x00466150) % 2 ? -2 : 0) + 1) * ((s32)rt_call(0x00466150) % 0xb + 0xf) + t->x;
                    } else {
                        self->goal_x = t->x;
                    }
                    if (t->y > self->y) self->goal_y = self->y - 4;
                    else self->goal_y = self->y + 4;
                }
            } else if (step == 0x13) {
                P<StepNode> n = t->node;
                if (n != 0 && (n->status == 0 || n->status == 1)) {
                    call_this(0x00433530, self, n);
                } else {
                    if (self->y == t->y) {
                        s32 sign = Rand_Sign();
                        self->goal_y = t->y - 5 + sign * 0x12;
                    } else {
                        self->goal_y = t->y;
                    }
                    if (t->x > self->x) self->goal_x = self->x - 4;
                    else self->goal_x = self->x + 4;
                }
            }
        }
    }
    return ok;
}

DECOMP_THISCALL(0x00433370, Stepper_Aim);

struct LinkView {  // a view record with a position at +4Ch / +50h
    u8 pad0[0x4c];
    s32 x;  // +4Ch
    s32 y;  // +50h
};
struct LinkLayer {  // its view record at +14h
    u8 pad0[0x14];
    P<LinkView> view;  // +14h
};
struct LinkGroup {  // an item group: its layer at +20h, nine item slots from +38h
    u8 pad0[0x20];
    P<LinkLayer> layer;  // +20h
    u8 pad1[0x38 - 0x24];
    u32 slot[9];  // +38h
};
struct LinkItem {  // the item: flag at +24h, level at +88h, position at +0CCh / +0D0h, group at +0F0h
    u32 vtable;
    u8 pad0[0x24 - 4];
    u8 flag;  // +24h
    u8 pad1[0x88 - 0x25];
    u8 level;  // +88h
    u8 pad2[0xcc - 0x89];
    s32 x;  // +0CCh
    s32 y;  // +0D0h
    u8 pad3[0xf0 - 0xd4];
    P<LinkGroup> group;  // +0F0h
};

static inline bool LinkPos_Moved(Point a, Point b) { return a.x != b.x || a.y != b.y; }
// 00433530: puts the item into the first free slot of `group` (a slot already holding it counts
// as free), or with no group takes it out (004336a0). Its level (+88h) goes up when it ended
// in a group and down when not; false unless it did. With a group, follows the item's position
// from the group's view, asking 00455620 (on 004AAD08) for the cell under it after each move
// (virtual 48h) while that cell's kind byte stays 3.
static bool Item_Link(P<LinkItem> self, P<LinkGroup> group) {
    u16 kind;
    Point old;
    if (group == 0) {
        if (self->group != 0) {
            call_this(0x004336a0, self);
            return false;
        }
        return false;
    }
    u8 i;
    for (i = 0; i <= 8; i++) {
        u32 held = group->slot[i];
        if (held == 0 || held == (u32)self) {
            group->slot[i] = self.a;
            self->group = group;
            break;
        }
    }
    u8 level = self->level;
    if (self->group == 0) {
        if (level > 0) {
            self->level = level - 1;
            return false;
        }
        return false;
    }
    if (level <= 6) self->level = level + 1;
    self->flag = 0;
    P<LinkView> view = self->group->layer->view;
    if (view == 0) return false;
    kind = 3;
    self->x = view->x;
    self->y = view->y;
    old.x = -1;
    old.y = -1;
    P<u32> cell;
    while (1) {
        if (kind != 3) break;
        if (!LinkPos_Moved(old, *P<Point>(&self->x))) break;
        old = *P<Point>(&self->x);
        call_virtual(self, 0x48, old);
        s32 ty;
        if (self->y < 0) ty = -1;
        else ty = self->y >> 4;
        s32 tx;
        if (self->x < 0) tx = -1;
        else tx = self->x >> 4;
        cell = call_this(0x00455620, 0x004aad08u, tx, ty, 0u);
        if (cell != 0) {
            P<u8> info = cell[0x10];
            u8 k;
            if (info == 0) k = 0;
            else k = info[8];
            kind = k;
        }
        if (cell == 0) break;
    }
    return true;
}
DECOMP_THISCALL(0x00433530, Item_Link);

// 004336a0: puts the unit down from its carrier (+0F0h): clears its slot among the carrier's eight (+38h),
// then works out where it lands: the carrier's holder (+20h) object (+14h) with kind 12h (at a random
// side, 15 to 25 away) or 13h (a random step down), otherwise the unit's own spot (+0CCh, +0D0h) less
// the offsets of its record (+40h: s16 at +32h and +34h). The cell (x / 16, y / 16, -1 when negative) is
// looked up in 004AAD08 (00455620); unless it is kind 0Ch the unit's own target (+8Ch: +4Ch, +50h)
// takes over. Moves it there (slot 0Ch), clears the carrier, places it (slot 48h) and sets +24h.
// Matches with the holder's record read into `hr` and its kind read again for each test.
struct UnitRec { u8 pad[0x32]; s16 dx; s16 dy; };
struct HolderObj { u8 pad[0x40]; P<u8> rec; };
struct CarrierHolder { u8 pad[0x14]; P<HolderObj> obj; };
struct Carrier { u8 pad0[0x20]; P<CarrierHolder> holder; u8 pad1[0x38 - 0x24]; u32 slots[8]; };
struct CellRec { u8 pad[8]; u8 kind; };
struct TargetObj { u8 pad[0x4c]; s32 x; s32 y; };
struct CellObj { u8 pad[0x40]; P<CellRec> rec; };
struct Unit {
    u32 vtbl;  // +0
    u8 pad0[0x24 - 4];
    u8 placed;  // +24h
    u8 pad1[0x40 - 0x25];
    P<UnitRec> rec;  // +40h
    u8 pad2[0x8c - 0x44];
    P<TargetObj> target;  // +8Ch
    u8 pad3[0xcc - 0x90];
    s32 x;  // +0CCh
    s32 y;  // +0D0h
    u8 pad4[0xf0 - 0xd4];
    P<Carrier> carrier;  // +0F0h
};
static void Unit_PutDown(P<Unit> self) {
    s32 dist;
    P<Carrier> carrier = self->carrier;
    if (carrier == 0) return;
    u8 i = 0;
    while (i < 8) {
        if (carrier->slots[i] == (u32)self) {
            carrier->slots[i] = 0;
            break;
        }
        i++;
    }
    s32 x;
    s32 y;
    P<HolderObj> held = self->carrier->holder->obj;
    if (held != 0) {
        P<u8> hr = held->rec;
        if (*P<u8>(hr + 0x63a) == 0x12) {
            P<UnitRec> urec = self->rec;
            s32 side = (s32)rt_call(0x00466150) % 2 != 0 ? -1 : 1;
            dist = (s32)rt_call(0x00466150) % 0xb + 0xf;
            x = side * dist - urec->dx + self->x;
            y = self->y - urec->dy;
        } else if (*P<u8>(hr + 0x63a) == 0x13) {
            x = self->x - self->rec->dx;
            // STAND-IN form: the sign parked in y first, then copied to step.
            y = (s32)rt_call(0x00466150) % 2 * 15 != 0 ? -1 : 1;
            s32 step = y;
            y = step + (self->y - self->rec->dy) - 5;
        } else {
            x = self->x - self->rec->dx;
            y = self->y - self->rec->dy;
        }
    } else {
        x = self->x - self->rec->dx;
        y = self->y - self->rec->dy;
    }
    s32 cy = y < 0 ? -1 : y >> 4;
    s32 cx = x < 0 ? -1 : x >> 4;
    P<CellObj> cell = call_this(0x00455620, 0x004aad08u, cx, cy, 0u);
    if (cell != 0) {
        P<CellRec> rec = cell->rec;
        u8 kind = rec == 0 ? (u8)0 : rec->kind;
        if (kind == 0xc) goto place;
    }
    if (self->target != 0) {
        x = self->target->x;
        y = self->target->y;
    }
place:
    call_virtual(self, 0xc, x, y);
    self->carrier = (P<Carrier>)0u;
    call_virtual(self, 0x48, self->x, self->y);
    self->placed = 1;
}
DECOMP_THISCALL(0x004336a0, Unit_PutDown);

// The things of 00433860. MapCell: a link at +40h to a record whose byte at +8 is the cell kind.
// Walker: the size words at +14h/+16h of the record at +40h, the corner positions at +0A8h/+0ACh and
// +0B0h/+0B4h and the current one at +0CCh/+0D0h.
struct CellKind {
    u8 pad[8];
    u8 kind;
};
struct MapCell {
    u8 pad[0x40];
    P<CellKind> link;
};
struct WalkerInfo {
    u8 pad0[0x14];
    u16 w, h;
};
struct Walker {
    u8 pad0[0x40];
    P<WalkerInfo> info;
    u8 pad1[0xa8 - 0x44];
    s32 cornerAX, cornerAY, cornerBX, cornerBY;
    u8 pad2[0xcc - 0xb8];
    s32 curX, curY;
};

// The map cell index of a pixel position (a tile is 16 pixels; none for a negative one).
static inline s32 Map_CellOf(s32 v) {
    if (v < 0) return -1;
    return v >> 4;
}

// Whether two positions are the same.
static inline bool Pos_Same(Point a, Point b) {
    return a.x == b.x && a.y == b.y;
}

// 00433860: whether the unit may stand at (x, y): when it sits on a corner (+0A8h or +0B0h) or is the
// selected one (00485B0 with 004855B4 set), true if the cells under its lower left (x + 4, y + height/2 -
// 1) and lower right (x + width - 4, y + height - 4) points are free (kind 2..4 only inside their
// rectangle 004583C0, or kind 0Ch). True otherwise.
static u8 Walker_CanStand(P<Walker> self, s32 x, s32 y) {
    StackBuf rect(0x10);
    volatile u8 ok = 1;
    if (!Pos_Same(*P<Point>(&self->curX), *P<Point>(&self->cornerBX)) &&
        !Pos_Same(*P<Point>(&self->curX), *P<Point>(&self->cornerAX))) {
        if (G<u32>(0x004855b0) != self) return ok;
        if (G<u8>(0x004855b4) == 0) return ok;
    }
    s32 px = x + 4;
    s32 py = ((self->info->h >> 1) - 1) + y;
    P<MapCell> cell = call_this(0x00455620, 0x004aad08u, Map_CellOf(px), Map_CellOf(py), 0u);
    if (cell != 0) {
        s32 kind = cell->link == 0 ? (u8)0 : cell->link->kind;
        switch (kind) {
        case 2:
        case 3:
        case 4:
            call_this(0x004583c0, cell, rect.a);
            if (call_import(0x0047734c, rect.a, px, py) == 0) ok = 0;
            break;
        case 0xc:
            break;
        default:
            ok = 0;
            break;
        }
    }
    px = (self->info->w - 4) + x;
    py = (self->info->h - 4) + y;
    cell = call_this(0x00455620, 0x004aad08u, Map_CellOf(px), Map_CellOf(py), 0u);
    if (cell != 0) {
        s32 kind = cell->link == 0 ? (u8)0 : cell->link->kind;
        switch (kind) {
        case 2:
        case 3:
        case 4:
            call_this(0x004583c0, cell, rect.a);
            if (call_import(0x0047734c, rect.a, px, py) == 0) ok = 0;
            break;
        case 0xc:
            break;
        default:
            ok = 0;
            break;
        }
    }
    return ok;
}
DECOMP_THISCALL(0x00433860, Walker_CanStand);
#pragma intrinsic(abs)
