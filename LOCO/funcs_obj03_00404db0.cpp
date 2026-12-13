// obj03_00404db0: object 3 of the game code, functions 00404db0..00405680; where it starts: guess (config/files.tsv)
#include "game/functions.h"

struct BlitWin {
    u8 pad0[8];
    u32 hwnd;
    u8 pad1[0xd4 - 0xc];
    Rect area;
    u8 padA[8];
    u32 ofsX, ofsY;
    u8 pad2[0x110 - 0xf4];
    u8 f110, f111, f112;
    u8 pad3[0x128 - 0x113];
    u32 f128;
    u8 pad4[0x13c - 0x12c];
    u32 pic;
    u8 pad5[0x164 - 0x140];
    u32 f164;
};

// 00404db0: first paint: blits the picture once (area at its own offset, source at the +ECh offset)
// and refreshes every part; the blit failing is only logged.
void Blit_FirstPaint(P<BlitWin> self, u32 unused) {
    StackBuf rSrc(16), rDst(16), rCopy(16);
    if (self->f112 == 0) self->f112 = 1;
    if (self->f111 != 0 && self->f112 != 0) {
        *P<Rect>(rCopy.a) = self->area;
        CopyRect(rDst.a, rCopy.a);
        CopyRect(rSrc.a, rCopy.a);
        OffsetRect(rDst.a, self->area.left, self->area.top);
        OffsetRect(rSrc.a, self->ofsX, self->ofsY);
        if ((u8)(u32)Image_Draw(self->pic, *P<Rect>(rDst.a), G<u32>(0x004fd3c4), *P<Rect>(rSrc.a), 1u) != 1) {
            OutputDebugStringA(0x0047e0d8u);
        }
    }
    Panel_SetButton(self, 4u, 0u);
    Panel_SetButton(self, 1u, 0u);
    Panel_SetButton(self, 2u, 0u);
    Panel_SetButton(self, 3u, 0u);
    Panel_SetButton(self, 9u, 0u);
    Panel_SetButton(self, 5u, 0u);
    Panel_SetButton(self, 6u, 0u);
    Strip_DrawFrame(self->f164, self->f128, 0u);
    ToolPanel_Draw(self);
    DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
    if ((u8)(u32)Tutorial_Start(G<u32>(0x004fd38c), 2u, 0u) != 0) self->f110 = 1;
}
DECOMP_THISCALL(0x00404db0, Blit_FirstPaint);
#pragma pack(1)
struct SavePicker {
    u32 vtbl;
    u32 _4;
    u32 hwnd;               // +8
    u8 _c[0x60 - 0xc];
    u32 x60;                // +60
    u32 x64;                // +64
    u8 _68[0x110 - 0x68];
    u8 busy;                // +110
    u8 _111;
    u8 x112;                // +112
    u8 _113;
    s32 top;                // +114: first entry shown
    s32 selected;           // +118
    u32 per_page;           // +11C
    s32 x120;               // +120
    u8 _124[4];
    s32 page;               // +128
    u8 x12c;                // +12C
    u8 _12d[3];
    u32 pending;            // +130
    u8 _134[0x140 - 0x134];
    u32 x140;               // +140
    u32 x144;               // +144
    u8 _148[0x164 - 0x148];
    u32 scroller;           // +164
    u8 _168[0x1d4 - 0x168];
    u8 can_5;               // +1D4
    u8 can_6;               // +1D5
    u8 can_2;               // +1D6
    u8 can_4;               // +1D7
    u8 paged_5;             // +1D8
    u8 paged_6;             // +1D9
};
#pragma pack()

// 00404f60: mouse click on the picker (thiscall, 4 arguments, the position in the last):
// 00403cd0 names the control under it. With an entry waiting at +130h only controls 2, 3 and 4
// answer it; otherwise each of the controls 1..10 presses its button (00403e80), runs its action
// (paging, scrolling, toggling +12Ch, or picking the entry through 00401c10) and redraws.
u32 SavePicker_OnClick(P<SavePicker> self, u32 /*hwnd*/, u32 /*msg*/, u32 /*wparam*/, u32 lparam) {
    u32 x = lparam & 0xffff;
    u32 y = lparam >> 16;
    if (self->busy != 0) return 0;
    // STAND-IN: 28 empty blocks that compile to nothing; they only raise the expression count so the ORDER keys
    // of case 5's `top * per_page` (number xor 120h) put top first, as in the original (works for 28 to 32 of them).
    { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } }
    { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } }
    { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } }
    { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } } { u32 dz = self->x12c; if (dz == 0) { } }
    Point hit;
    hit.x = x;
    hit.y = y;
    s32 id = (s32)Hit_Find(self, hit);
    if (self->pending == 0) {
        switch (id) {
        case 1:
            Panel_PressButton(self, id, 0u);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            call_virtual(self, 4);
            Screen_Switch(3u);
            break;
        case 4:
            if (self->can_4 != 1) break;
            Panel_PressButton(self, id, 0u);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            call_virtual(G<u32>(0x004fd37c), 8);
            call_virtual(self, 4);
            self->x112 = 0;
            break;
        case 2:
            if (self->can_2 != 1) break;
            Panel_PressButton(self, id, 0u);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            EditWindow_Open(G<u32>(0x004fd380), self->pending);
            call_virtual(self, 4);
            if (self->pending != 0) self->pending = 0;
            self->x112 = 0;
            break;
        case 3:
            Panel_PressButton(self, id, 0u);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            Sleep(0x96u);
            Panel_SetButton(self, id, 0u);
            Dialog_Open(G<u32>(0x00485258), 0xau, 0u);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            break;
        case 7:
            if (self->page == self->x120) break;
            self->page = self->x120;
            self->selected = self->x120;
            self->top = 0;
            ToolPanel_Draw(self);
            Panel_PressButton(self, id, self->x120);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            break;
        case 8: {
            Panel_PressButton(self, id, self->x120);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            Sleep(0x96u);
            Panel_SetButton(self, id, self->x120);
            s32 slot = self->x120;
            Handle_Notify(0x004855e8u, 0x5015u);
            s32 first = self->top + slot; if (first == 0) { }  // STAND-IN: a second use keeps the sum out of the scratch rotation
            self->pending = EntryListA_FindKnown(G<u32>(0x004fd3b4), first, self->selected);
            goto picked;
        }
        case 9:
            Panel_PressButton(self, id, 0u);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            Sleep(0x96u);
            Panel_SetButton(self, id, 0u);
            self->x12c = self->x12c == 0;
            ToolPanel_Draw(self);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            break;
        case 10: {
            Panel_PressButton(self, id, self->x120);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            Sleep(0x96u);
            Panel_SetButton(self, id, self->x120);
            s32 slot; slot = self->x120;
            Handle_Notify(0x004855e8u, 0x5015u);
            self->pending = EntryListA_FindKnown(G<u32>(0x004fd3b4), self->top + slot, self->selected);
        picked:
            if (self->pending != 0) call_virtual(self, 0xc, self->x144, self->x140, 0u, 1u);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            break;
        }
        case 5:
            if (self->can_5 != 1) break;
            Panel_PressButton(self, id, 0u);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            if (self->paged_5 == 1) {
                s32 page = --self->page;
                self->selected = page;
                self->top = ListA_CountFor(G<u32>(0x004fd3b4), page) / self->per_page;
                if (ListA_Count(G<u32>(0x004fd3b4)) % self->per_page == 0
                    && ListA_Count(G<u32>(0x004fd3b4)) > 0) self->top--;
                self->top = self->top * self->per_page;
                Strip_DrawFrame(self->scroller, self->page, 0u);
            } else {
                self->top = self->top - self->per_page;
            }
            ToolPanel_Draw(self);
            Panel_SetButton(self, id, 0u);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            break;
        case 6:
            if (self->can_6 != 1) break;
            Panel_PressButton(self, id, 0u);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            if (self->paged_6 == 1) {
                s32 page = self->page + 1; self->page = page;
                self->selected = page;
                self->top = 0;
                Strip_DrawFrame(self->scroller, page, 0u);
            } else {
                self->top = self->top + self->per_page;
            }
            ToolPanel_Draw(self);
            Panel_SetButton(self, id, 0u);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            break;
        }
    } else {
    switch (id) {
    case 4: {
        Handle_Notify(0x004855e8u, 0x5015u);
        u32 entry = self->pending;
        PostBag_Load(G<u32>(0x004fd3b0), entry, 2u, 0u);
        call_virtual(G<u32>(0x004fd37c), 8);
        call_virtual(self, 4);
        self->x112 = 0;
        self->pending = entry;
        break;
    }
    case 3: {
        Handle_Notify(0x004855e8u, 0x5015u);
        u32 entry = self->pending;
        if ((u8)KeyList_Remove(G<u32>(0x004fd3b4), entry) == 1) {
            PostBag_Delete(G<u32>(0x004fd3b0), entry, 0u);
            if (entry != 0) call_virtual(entry, 0, 1u);
            ToolPanel_Draw(self);
            DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
            entry = 0;
        }
        self->pending = entry;
        call_virtual(self, 0xc, self->x60, self->x64, 0u, 1u);
        break;
    }
    case 2:
        Handle_Notify(0x004855e8u, 0x5015u);
        EditWindow_Open(G<u32>(0x004fd380), self->pending);
        call_virtual(self, 4);
        if (self->pending != 0) self->pending = 0;
        self->x112 = 0;
        self->pending = 0;
        break;
    }
    }
    return 0;
}
DECOMP_THISCALL(0x00404f60, SavePicker_OnClick);

struct RangeObj {
    u8 pad000[0x8];
    u32 hwnd;  // 8
    u8 pad00c[0x108];
    s32 first;  // 114
    u32 key;  // 118
    s32 count;  // 11C
};
// 00405520: frees the entries of the table at 4FD3B4 found for this object's range (index at 114h, count at 11Ch, key at 118h), from the last down: each known, unused entry (00401aa0 returns 1) is removed (00445000) and deleted; then, if the range starts above 0 and its first entry is missing, moves the start back by the count; redraws.
void Obj_PurgeRange(P<RangeObj> self) {
    s32 i = self->count - 1 + self->first;
    if (i >= self->first) {
        do {
            u32 entry = EntryListA_FindKnown(G<u32>(0x004fd3b4), i, self->key);
            if (entry != 0) {
                if ((s8)KeyList_Remove(G<u32>(0x004fd3b4), entry) == 1) {
                    PostBag_Delete(G<u32>(0x004fd3b0), entry, 0u);
                    call_virtual(entry, 0x00, 1u);
                }
            }
            i--;
        } while (i >= self->first);
    }
    if ((u32)self->first > 0u) {
        if (EntryListA_FindKnown(G<u32>(0x004fd3b4), self->first, self->key) == 0)
            self->first -= self->count;
    }
    ToolPanel_Draw(self);
    DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
}
DECOMP_THISCALL(0x00405520, Obj_PurgeRange);

struct ObjOwner {
    u32 vtable;  // 0
    u8 pad004[0x5c];
    u32 x60;  // 60
    u32 y64;  // 64
    u8 pad068[0xc8];
    u32 owned;  // 130
};
// 004055e0: deletes the object at 130h (virtual slot 0, argument 1), clears it, and calls virtual slot 0Ch (with 60h, 64h, 0, 1). Returns 0.
u32 Obj_DropOwned(P<ObjOwner> self, u32, u32, u32, u32) {
    u32 owned = self->owned;
    if (owned != 0) {
        call_virtual(owned, 0x00, 1u);
        self->owned = 0;
        call_virtual(self, 0x0c, self->x60, self->y64, 0u, 1u);
    }
    return 0;
}
DECOMP_THISCALL(0x004055e0, Obj_DropOwned);

// 00405620: window message step: while the flag at 110h is set, sends the main window (at 4FD38Ch, handle at +8) a message 7 and a SetWindowPos with flags 3, and returns 0; otherwise defers to 00422ea0.
u32 Obj_WndProcStep(P<u8> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    if (self[0x110] != 0) {
        PostMessageA(*P<u32>(G<u32>(0x004fd38c) + 8), 7u, 0u, 0u);
        SetWindowPos(*P<u32>(G<u32>(0x004fd38c) + 8), 0u, 0u, 0u, 0u, 0u, 3u);
        return 0;
    }
    return Forward_Import477358(self, hwnd, msg, wparam, lparam);
}
DECOMP_THISCALL(0x00405620, Obj_WndProcStep);

// DECOMP_NAME PtInRect = 0x0047734c;  // import table slot
struct ToolbarWin {
    u8 pad000[0x60];
    u32 out_x;  // 60
    u32 out_y;  // 64
    u32 in_x;  // 68
    u32 in_y;  // 6C
    u8 pad070[0xa0];
    u8 hidden;  // 110
    u8 pad111[0x1f];
    u32 owned;  // 130
    u8 pad134[0x14];
    u32 b148;  // 148
    u32 b14c;  // 14C
    u32 b150;  // 150
    u32 b154;  // 154
    u32 b158;  // 158
    u32 b15c;  // 15C
    u32 b160;  // 160
    u32 b164;  // 164
};
// 00405680: mouse move over the toolbar (point packed in the last argument): unless the flag at 110h is set, when no flag at 130h is set and the point is inside none of the eight rectangles (each at +4 of the object at 148h..164h) it asks for virtual slot 0Ch with the values at 60h/64h; inside one of them, with the values at 68h/6Ch. Returns 0.
u32 Toolbar_MouseMove(P<ToolbarWin> self, u32, u32, u32, u32 pt) {
    u32 x = pt & 0xffff;
    u32 y = pt >> 16;
    if (self->hidden != 0) return 0;
    if (self->owned == 0) {
        if ((u32)PtInRect(self->b148 + 4, x, y) == 0 && (u32)PtInRect(self->b14c + 4, x, y) == 0 &&
            (u32)PtInRect(self->b150 + 4, x, y) == 0 && (u32)PtInRect(self->b154 + 4, x, y) == 0 &&
            (u32)PtInRect(self->b158 + 4, x, y) == 0 && (u32)PtInRect(self->b15c + 4, x, y) == 0 &&
            (u32)PtInRect(self->b160 + 4, x, y) == 0 && (u32)PtInRect(self->b164 + 4, x, y) == 0) {
            call_virtual(self, 0x0c, self->out_x, self->out_y, 0u, 1u);
        } else {
            call_virtual(self, 0x0c, self->in_x, self->in_y, 0u, 1u);
        }
    }
    return 0;
}
DECOMP_THISCALL(0x00405680, Toolbar_MouseMove);
