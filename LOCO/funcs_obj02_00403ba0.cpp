// obj02_00403ba0: object 2 of the game code, functions 00403ba0..00404ac0; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

// 00403ba0: sets the state of the child control for a button id: ids 1, 3, 9 -> 0; ids 2, 4, 5, 6 -> 0 when its flag byte (1D6h, 1D7h, 1D4h, 1D5h) is 1, else 2.
static void Panel_SetButton(P<u8> self, s32 id, u32) {
    switch (id) {
    case 0:
    case 7:
    case 8:
        break;
    case 1:
        call_this(0x00454c30, *P<u32>(self + 0x148), 0u, 0u);
        return;
    case 2:
        if (*P<u8>(self + 0x1d6) == 1) {
            call_this(0x00454c30, *P<u32>(self + 0x14c), 0u, 0u);
            return;
        }
        call_this(0x00454c30, *P<u32>(self + 0x14c), 2u, 0u);
        return;
    case 3:
        call_this(0x00454c30, *P<u32>(self + 0x150), 0u, 0u);
        return;
    case 9:
        call_this(0x00454c30, *P<u32>(self + 0x158), 0u, 0u);
        return;
    case 4:
        if (*P<u8>(self + 0x1d7) == 1) {
            call_this(0x00454c30, *P<u32>(self + 0x154), 0u, 0u);
            return;
        }
        call_this(0x00454c30, *P<u32>(self + 0x154), 2u, 0u);
        return;
    case 5:
        if (*P<u8>(self + 0x1d4) == 1) {
            call_this(0x00454c30, *P<u32>(self + 0x15c), 0u, 0u);
            return;
        }
        call_this(0x00454c30, *P<u32>(self + 0x15c), 2u, 0u);
        return;
    case 6:
        if (*P<u8>(self + 0x1d5) == 1) {
            call_this(0x00454c30, *P<u32>(self + 0x160), 0u, 0u);
            return;
        }
        call_this(0x00454c30, *P<u32>(self + 0x160), 2u, 0u);
        return;
    }
    return;
}
DECOMP_THISCALL(0x00403ba0, Panel_SetButton);

struct HitButtons {  // a window with buttons: single ones at +148h..+160h, rows from +168h (each entry a control with its rectangle at +4)
    u8 pad0[0x120];
    u32 sel;
    u8 pad1[0x148 - 0x124];
    u32 b148, b14c, b150, b154, b158, b15c, b160;
    u8 pad2[4];
    u32 rowA[6];  // +168h
    u32 rowA_more[6];  // +180h: the rest of row A's block (not looked at here)
    u32 rowB[6];  // +198h
    u32 rowC[9];  // +1B0h
};

// 00403cd0: which button is under the point (passed by value, as the original's POINT): single
// buttons give their code; rows A, B and C give 8, 10 and 7 and store the index at +120h; 0 when none.
static u32 Hit_Find(P<HitButtons> self, Point pt) {
    if (call_import(0x0047734c, self->b148 + 4, pt.x, pt.y)) return 1;
    if (call_import(0x0047734c, self->b158 + 4, pt.x, pt.y)) return 9;
    if (call_import(0x0047734c, self->b154 + 4, pt.x, pt.y)) return 4;
    if (call_import(0x0047734c, self->b14c + 4, pt.x, pt.y)) return 2;
    if (call_import(0x0047734c, self->b150 + 4, pt.x, pt.y)) return 3;
    if (call_import(0x0047734c, self->b15c + 4, pt.x, pt.y)) return 5;
    if (call_import(0x0047734c, self->b160 + 4, pt.x, pt.y)) return 6;
    for (u16 i = 0; i < 6; i++) {
        if (call_import(0x0047734c, self->rowA[i] + 4, pt.x, pt.y)) {
            self->sel = i;
            return 8;
        }
        if (call_import(0x0047734c, self->rowB[i] + 4, pt.x, pt.y)) {
            self->sel = i;
            return 10;
        }
    }
    for (u16 j = 0; j < 9; j++) {
        if (call_import(0x0047734c, self->rowC[j] + 4, pt.x, pt.y)) {
            self->sel = j;
            return 7;
        }
    }
    return 0;
}
DECOMP_THISCALL(0x00403cd0, Hit_Find);

// 00403e80: shows a button of the panel as pressed: for button `id` (1-7, 9) plays the
// click sound, copies the button image's rectangle (+4) to the screen surface (+13Ch,
// source offset by +0ECh/+0F0h, destination by +0D4h/+0D8h) when the panel is shown
// (+111h, +112h), then sets the image to state 1. Buttons 2, 4, 5 and 6 only do that
// when enabled (+1D6h, +1D7h, +1D4h, +1D5h); disabled ones get state 2. Button 7 sets
// its image to the state at +128h.
static void Panel_PressButton(P<u8> self, u32 id, u32 unused) {
    switch (id) {
    case 0:
        return;
    case 1: {
        StackBuf rect1(16), to1(16), from1(16);
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        *P<Rect>(rect1.a) = *P<Rect>(*P<u32>(self + 0x148) + 4);
        if (self[0x111] != 0 && self[0x112] != 0) {
            call_import(0x00477354, to1.a, rect1.a);
            call_import(0x00477354, from1.a, rect1.a);
            call_import(0x00477374, to1.a, *P<u32>(self + 0xd4), *P<u32>(self + 0xd8));
            call_import(0x00477374, from1.a, *P<u32>(self + 0xec), *P<u32>(self + 0xf0));
            if (call_this<u8>(0x0042b050, *P<u32>(self + 0x13c), *P<Rect>(to1.a), G<u32>(0x004fd3c4), *P<Rect>(from1.a), 1u) != 1)
                call_import(0x00477090, 0x0047e0d8u);
        }
        call_this(0x00454c30, *P<u32>(self + 0x148), 1u, 0u);
        return;
    }
    case 2: {
        StackBuf rect2(16), to2(16), from2(16);
        if (self[0x1d6] == 1) {
            call_this(0x00447930, 0x004855e8u, 0x5015u);
            *P<Rect>(rect2.a) = *P<Rect>(*P<u32>(self + 0x14c) + 4);
            if (self[0x111] != 0 && self[0x112] != 0) {
                call_import(0x00477354, to2.a, rect2.a);
                call_import(0x00477354, from2.a, rect2.a);
                call_import(0x00477374, to2.a, *P<u32>(self + 0xd4), *P<u32>(self + 0xd8));
                call_import(0x00477374, from2.a, *P<u32>(self + 0xec), *P<u32>(self + 0xf0));
                if (call_this<u8>(0x0042b050, *P<u32>(self + 0x13c), *P<Rect>(to2.a), G<u32>(0x004fd3c4), *P<Rect>(from2.a), 1u) != 1)
                    call_import(0x00477090, 0x0047e0d8u);
            }
            call_this(0x00454c30, *P<u32>(self + 0x14c), 1u, 0u);
            return;
        }
        call_this(0x00454c30, *P<u32>(self + 0x14c), 2u, 0u);
        return;
    }
    case 3: {
        StackBuf rect3(16), to3(16), from3(16);
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        *P<Rect>(rect3.a) = *P<Rect>(*P<u32>(self + 0x150) + 4);
        if (self[0x111] != 0 && self[0x112] != 0) {
            call_import(0x00477354, to3.a, rect3.a);
            call_import(0x00477354, from3.a, rect3.a);
            call_import(0x00477374, to3.a, *P<u32>(self + 0xd4), *P<u32>(self + 0xd8));
            call_import(0x00477374, from3.a, *P<u32>(self + 0xec), *P<u32>(self + 0xf0));
            if (call_this<u8>(0x0042b050, *P<u32>(self + 0x13c), *P<Rect>(to3.a), G<u32>(0x004fd3c4), *P<Rect>(from3.a), 1u) != 1)
                call_import(0x00477090, 0x0047e0d8u);
        }
        call_this(0x00454c30, *P<u32>(self + 0x150), 1u, 0u);
        return;
    }
    case 9: {
        StackBuf rect9(16), to9(16), from9(16);
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        *P<Rect>(rect9.a) = *P<Rect>(*P<u32>(self + 0x158) + 4);
        if (self[0x111] != 0 && self[0x112] != 0) {
            call_import(0x00477354, to9.a, rect9.a);
            call_import(0x00477354, from9.a, rect9.a);
            call_import(0x00477374, to9.a, *P<u32>(self + 0xd4), *P<u32>(self + 0xd8));
            call_import(0x00477374, from9.a, *P<u32>(self + 0xec), *P<u32>(self + 0xf0));
            if (call_this<u8>(0x0042b050, *P<u32>(self + 0x13c), *P<Rect>(to9.a), G<u32>(0x004fd3c4), *P<Rect>(from9.a), 1u) != 1)
                call_import(0x00477090, 0x0047e0d8u);
        }
        call_this(0x00454c30, *P<u32>(self + 0x158), 1u, 0u);
        return;
    }
    case 8:
        return;
    case 4: {
        StackBuf rect4(16), to4(16), from4(16);
        if (self[0x1d7] == 1) {
            call_this(0x00447930, 0x004855e8u, 0x5015u);
            *P<Rect>(rect4.a) = *P<Rect>(*P<u32>(self + 0x154) + 4);
            if (self[0x111] != 0 && self[0x112] != 0) {
                call_import(0x00477354, to4.a, rect4.a);
                call_import(0x00477354, from4.a, rect4.a);
                call_import(0x00477374, to4.a, *P<u32>(self + 0xd4), *P<u32>(self + 0xd8));
                call_import(0x00477374, from4.a, *P<u32>(self + 0xec), *P<u32>(self + 0xf0));
                if (call_this<u8>(0x0042b050, *P<u32>(self + 0x13c), *P<Rect>(to4.a), G<u32>(0x004fd3c4), *P<Rect>(from4.a), 1u) != 1)
                    call_import(0x00477090, 0x0047e0d8u);
            }
            call_this(0x00454c30, *P<u32>(self + 0x154), 1u, 0u);
            return;
        }
        call_this(0x00454c30, *P<u32>(self + 0x154), 2u, 0u);
        return;
    }
    case 5: {
        StackBuf rect5(16), to5(16), from5(16);
        if (self[0x1d4] == 1) {
            call_this(0x00447930, 0x004855e8u, 0x5015u);
            *P<Rect>(rect5.a) = *P<Rect>(*P<u32>(self + 0x15c) + 4);
            if (self[0x111] != 0 && self[0x112] != 0) {
                call_import(0x00477354, to5.a, rect5.a);
                call_import(0x00477354, from5.a, rect5.a);
                call_import(0x00477374, to5.a, *P<u32>(self + 0xd4), *P<u32>(self + 0xd8));
                call_import(0x00477374, from5.a, *P<u32>(self + 0xec), *P<u32>(self + 0xf0));
                if (call_this<u8>(0x0042b050, *P<u32>(self + 0x13c), *P<Rect>(to5.a), G<u32>(0x004fd3c4), *P<Rect>(from5.a), 1u) != 1)
                    call_import(0x00477090, 0x0047e0d8u);
            }
            call_this(0x00454c30, *P<u32>(self + 0x15c), 1u, 0u);
            return;
        }
        call_this(0x00454c30, *P<u32>(self + 0x15c), 2u, 0u);
        return;
    }
    case 6: {
        StackBuf rect6(16), to6(16), from6(16);
        if (self[0x1d5] == 1) {
            *P<Rect>(rect6.a) = *P<Rect>(*P<u32>(self + 0x160) + 4);
            if (self[0x111] != 0 && self[0x112] != 0) {
                call_import(0x00477354, to6.a, rect6.a);
                call_import(0x00477354, from6.a, rect6.a);
                call_import(0x00477374, to6.a, *P<u32>(self + 0xd4), *P<u32>(self + 0xd8));
                call_import(0x00477374, from6.a, *P<u32>(self + 0xec), *P<u32>(self + 0xf0));
                if (call_this<u8>(0x0042b050, *P<u32>(self + 0x13c), *P<Rect>(to6.a), G<u32>(0x004fd3c4), *P<Rect>(from6.a), 1u) != 1)
                    call_import(0x00477090, 0x0047e0d8u);
            }
            call_this(0x00454c30, *P<u32>(self + 0x160), 1u, 0u);
            call_this(0x00447930, 0x004855e8u, 0x5015u);
            return;
        }
        call_this(0x00454c30, *P<u32>(self + 0x160), 2u, 0u);
        return;
    }
    case 7:
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        call_this(0x00454c30, *P<u32>(self + 0x164), *P<u32>(self + 0x128), 0u);
        return;
    }
}
DECOMP_THISCALL(0x00403e80, Panel_PressButton);

struct LoadOnceObj {
    u8 pad0[0xfc];
    u8 loaded;  // +FCh
    u8 padfd[0x134 - 0xfd];
    u32 which;  // +134h
    u32 obj;  // +138h
    u32 result;  // +13Ch
};

// 00404720: first use: picks the string 3C0A or 3C0B (by the field at 134h), asks the table at 4855E8 for the
// object, stores it at 138h, calls its virtual slot 4 and stores the result at 13Ch; sets the flag at FCh.
static void Obj_LoadOnce(P<LoadOnceObj> self) {
    if (self->loaded == 0) {
        if (self->which == 0) self->obj = call_this(0x00446ea0, 0x004855e8u, 0x3c0au);
        else self->obj = call_this(0x00446ea0, 0x004855e8u, 0x3c0bu);
        self->result = call_virtual(self->obj, 0x04, 0u, 0u);
        self->loaded = 1;
    }
}
DECOMP_THISCALL(0x00404720, Obj_LoadOnce);
// Fields through structs, so the compiler knows which accesses
// can't overlap and schedules them as the original does.

struct ResHolder {
    u8 pad000[0x111];
    u8 acquired;  // 111
    u8 pad112[0x2e];
    u32 sound;  // 140
    u32 sound_value;  // 144
    u32 r148;  // 148
    u32 r14c;  // 14C
    u32 r150;  // 150
    u32 r154;  // 154
    u32 r158;  // 158
    u32 r15c;  // 15C
    u32 r160;  // 160
    u32 r164;  // 164
    u8 pad168[0x18];
    u32 more[6];  // 180
};
// 00404770: first use of the eight resources at 148h..164h and the six at 180h (each 00454bf0), then fetches the object for string 3CFA into 140h and its value into 144h; flag at 111h.
static void Obj_AcquireResources(P<ResHolder> self) {
    if (self->acquired == 0) {
        call_this(0x00454bf0, self->r148);
        call_this(0x00454bf0, self->r14c);
        call_this(0x00454bf0, self->r150);
        call_this(0x00454bf0, self->r154);
        call_this(0x00454bf0, self->r158);
        call_this(0x00454bf0, self->r15c);
        call_this(0x00454bf0, self->r160);
        call_this(0x00454bf0, self->r164);
        for (int i = 0; i < 6; i++) call_this(0x00454bf0, self->more[i]);
        u32 obj = call_this(0x00446ea0, 0x004855e8u, 0x3cfau);
        self->sound = obj;
        self->sound_value = call_virtual(obj, 0x04, 0u, 0u);
        self->acquired = 1;
    }
}
DECOMP_THISCALL(0x00404770, Obj_AcquireResources);

// 00404830: the reverse: releases the object at 140h (virtual slot 8), clears it, and releases the same fourteen resources (00454bc0); clears the flag at 111h.
static void Obj_ReleaseResources(P<ResHolder> self) {
    if (self->acquired != 0) {
        call_virtual(self->sound, 0x08);
        self->sound = 0;
        call_this(0x00454bc0, self->r148);
        call_this(0x00454bc0, self->r14c);
        call_this(0x00454bc0, self->r150);
        call_this(0x00454bc0, self->r154);
        call_this(0x00454bc0, self->r158);
        call_this(0x00454bc0, self->r15c);
        call_this(0x00454bc0, self->r160);
        call_this(0x00454bc0, self->r164);
        for (int i = 0; i < 6; i++) call_this(0x00454bc0, self->more[i]);
        self->acquired = 0;
    }
}
DECOMP_THISCALL(0x00404830, Obj_ReleaseResources);

struct SlotObj {
    u8 pad0[4];
    Rect r;
};
struct SlotWin {
    u8 pad0[8];
    u32 hwnd;
    u8 pad1[0xd4 - 0xc];
    s32 areaX, areaY;
    u8 pad1b[0xec - 0xdc];
    s32 srcX, srcY;
    u8 pad2[0x111 - 0xf4];
    u8 f111, f112;
    u8 pad3[0x114 - 0x113];
    u32 f114, f118;
    u8 pad4[0x12c - 0x11c];
    u8 f12c;
    u8 pad5[0x13c - 0x12d];
    u32 pic;
    u8 pad6[0x168 - 0x140];
    P<SlotObj> slots[6];
    P<SlotObj> slots2[6];
};

// 004048e0: shows slot idx: looks up its image; found = draws it and keeps its name at +1DAh + idx*14h,
// not found = clears that name and redraws the slot's area from the picture (a failed blit is only logged).
static u8 Slot_Show(P<SlotWin> self, s32 idx) {
    StackBuf rSrc(16), rDst(16), rCopy(16);
    u32 img = call_this(0x00401c10, G<u32>(0x004fd3b4), self->f114 + idx, self->f118);
    if (img != 0) {
        P<SlotObj> o = self->slots[idx];
        call_this(0x004437c0, G<u32>(0x004fd3b0), (u8)self->f12c, img, G<u32>(0x004fd3c4), *P<Rect>((u32)o + 4), self->hwnd, 0u);
        str_copy((u32)self + idx * 0x14 + 0x1da, img + 0x25);
        call_virtual(img, 0, 1u);
        call_this(0x00454c30, self->slots2[idx], 0u, 0u);
        return 1;
    }
    *P<u8>((u32)self + idx * 0x14 + 0x1da) = 0;
    P<SlotObj> o = self->slots[idx];
    *P<Rect>(rCopy.a) = o->r;
    if (self->f111 != 0 && self->f112 != 0) {
        call_import(0x00477354, rDst.a, rCopy.a);
        call_import(0x00477354, rSrc.a, rCopy.a);
        call_import(0x00477374, rDst.a, self->areaX, self->areaY);
        call_import(0x00477374, rSrc.a, self->srcX, self->srcY);
        if ((u8)call_this(0x0042b050, self->pic, *P<Rect>(rDst.a), G<u32>(0x004fd3c4), *P<Rect>(rSrc.a), 1u) != 1) {
            call_import(0x00477090, 0x0047e0d8u);
        }
    }
    return 0;
}
DECOMP_THISCALL(0x004048e0, Slot_Show);

struct ToolSlot {  // 14h bytes per slot from +1DAh: the slot's caption
    char name[0x14];
};
struct ToolPanel {  // the tool panel's state and the buttons (00454b50, 24h bytes) it owns
    u8 pad0[8];
    u32 hwnd;  // +8
    u8 pad1[0xd4 - 0xc];
    s32 origin_x;  // +D4h
    s32 origin_y;  // +D8h
    u8 pad2[0xe8 - 0xdc];
    u32 selected;  // +E8h
    s32 screen_x;  // +ECh
    s32 screen_y;  // +F0h
    u8 pad3[0xfc - 0xf4];
    u8 dragging;  // +FCh
    u8 pad4[0x110 - 0xfd];
    u8 flag110;  // +110h
    u8 visible;  // +111h
    u8 copy_back;  // +112h
    u8 pad5;
    u32 first;  // +114h: the first slot shown
    u32 v118;  // +118h
    u32 count;  // +11Ch: slots shown
    u32 v120;  // +120h
    u32 v124;  // +124h
    u32 v128;  // +128h
    u8 shown;  // +12Ch
    u8 pad6[3];
    u32 v130;  // +130h
    u32 small_screen;  // +134h: 0 up to 800 x 600
    u32 v138;  // +138h
    u32 surface;  // +13Ch
    u8 pad7[0x148 - 0x140];
    u32 buttons[8];  // +148h
    u32 slot_a[6];  // +168h
    u32 slot_b[6];  // +180h
    u32 slot_c[6];  // +198h
    u32 extra[9];  // +1B0h
    u8 enabled[6];  // +1D4h
    ToolSlot slots[6];  // +1DAh
};

// 00404ac0: draws the tool panel: per shown slot, lays out its button (004048e0) and copies the
// background under it if asked; then the slot captions, and the scroll arrows' states (00403ba0 5
// and 6) by the first slot shown and the number of slots (00401810).
static void ToolPanel_Draw(P<ToolPanel> self) {
    StackBuf area(16);
    StackBuf src(16);
    StackBuf dst(16);
    u32 i;
    for (i = 0; i < self->count; i++) {
        call_this(0x004048e0, self, i);
        *P<Rect>(area.a) = *P<Rect>(self->slot_c[i] + 4);
        if (self->visible != 0 && self->copy_back != 0) {
            call_import(0x00477354, dst.a, area.a);
            call_import(0x00477354, src.a, area.a);
            call_import(0x00477374, dst.a, self->origin_x, self->origin_y);
            call_import(0x00477374, src.a, self->screen_x, self->screen_y);
            if (call_this<bool>(0x0042b050, self->surface, *P<Rect>(dst.a), G<u32>(0x004fd3c4), *P<Rect>(src.a), 1u) != true)
                call_import(0x00477090, 0x0047e0d8u);
        }
    }
    u32 dc = call_this(0x00426b00, self, self->hwnd);
    for (i = 0; i < self->count; i++) {
        if (self->shown == 1) {
            call_import(0x00477064, dc, 1);
            u32 oldColor = call_import(0x00477060, dc, 0);
            u32 oldMode = call_import(0x00477064, dc, 1);
            u32 oldFont = call_import(0x0047703c, dc, G<u32>(0x004855f4));
            call_import(0x00477348, dc, P<char>(self->slots[i].name), -1, self->slot_c[i] + 4, 0x25);
            call_import(0x0047703c, dc, oldFont);
            call_import(0x00477060, dc, oldColor);
            call_import(0x00477064, dc, oldMode);
            call_import(0x00477064, dc, oldMode);
        }
    }
    call_this(0x00426b90, self, self->hwnd, dc, (u8)1, 0u);
    if (self->first == 0) {
        self->enabled[4] = 1;
        if (self->v118 == 0) {
            if (self->enabled[0] == 1) {
                self->enabled[0] = 0;
                call_this(0x00403ba0, self, 5, 0);
            }
        } else {
            if (self->enabled[0] == 0) {
                self->enabled[0] = 1;
                call_this(0x00403ba0, self, 5, 0);
            }
        }
    } else {
        self->enabled[4] = 0;
        if (self->enabled[0] == 0) {
            self->enabled[0] = 1;
            call_this(0x00403ba0, self, 5, 0);
        }
    }
    u32 total = call_this(0x00401810, G<u32>(0x004fd3b4));
    if (self->first + self->count >= total) {
        self->enabled[5] = 1;
        if (self->v118 >= 8) {
            if (self->enabled[1] == 1) {
                self->enabled[1] = 0;
                call_this(0x00403ba0, self, 6, 0);
            }
        } else {
            if (self->enabled[1] == 0) {
                self->enabled[1] = 1;
                call_this(0x00403ba0, self, 6, 0);
            }
        }
    } else {
        self->enabled[5] = 0;
        if (self->enabled[1] == 0) {
            self->enabled[1] = 1;
            call_this(0x00403ba0, self, 6, 0);
        }
    }
}
DECOMP_THISCALL(0x00404ac0, ToolPanel_Draw);
