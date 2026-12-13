// obj35_0042d8a0: object 35 of the game code, functions 0042d8a0..0042f8b0; where it starts: guess (config/files.tsv)
#include "game/functions.h"
#include <stdlib.h>

struct Rec608 {
    u32 vtbl;
    u32 pad4, pad8;
    s32 id;
};
struct Rec60c {
    u8 pad0[0xc];
    u16 id;
    u8 pad1[0x3a - 0xe];
    u16 flag;
};
struct ListEntry {
    u8 pad0[0x504];
    P<ListEntry> next;
};
struct Win2d8a0 {
    u8 pad0[0x606];
    u8 mode;
    u8 found;
    P<Rec608> rec;
    P<Rec60c> cur;
};

// 0042d8a0: releases the current record (+60Ch): every entry of the list 004446F0 gives for the mode
// (+606h: 1, else 2) is opened (00444C70), dropped from the table (00444FB0) when it is the same as
// the held record (+608h), and freed; the record's own flag (+3Ah) is sent with 00445400 (5) and
// cleared; the held record is deleted and cleared, and the window refreshed (0042DD50). In mode
// 1 +607h says whether any entry is left; otherwise 00443670 is called.
void Win2d8a0_Release(P<Win2d8a0> self) {
    StackBuf rect(0x504);
    if (self->cur == 0) return;
    P<ListEntry> list;
    if (self->mode) list = PostBag_ListCards(G<u32>(0x004fd3b0), 1u, 0u);
    else list = PostBag_ListCards(G<u32>(0x004fd3b0), 2u, 0u);
    while (list != 0) {
        P<Rec608> rec = Record39c_Open(G<u32>(0x004fd3b0), list);
        if (self->rec != 0 && rec->id == self->rec->id) Obj_DeleteFileRecount(G<u32>(0x004fd3b0), list);
        if (rec != 0) call_virtual(rec, 0, 1u);
        P<ListEntry> done = list;
        list = list->next;
        crt_delete(done);
    }
    if (self->cur->flag != 0) {
        PostBag_AttName(G<u32>(0x004fd3b0), (u16)self->cur->id, 5u, rect.a);
        DeleteFileA(rect.a);
        self->cur->flag = 0;
    }
    PostBag_Load(G<u32>(0x004fd3b0), self->cur, 0u, 0u);
    if (self->rec != 0) call_virtual(self->rec, 0, 1u);
    self->rec = (P<Rec608>)0u;
    MenuWin_ReloadRecord(self);
    u16 count = 0;
    if (self->mode) {
        list = PostBag_ListCards(G<u32>(0x004fd3b0), 1u, count);
        while (list != 0) {
            P<ListEntry> done = list;
            list = list->next;
            count++;
            crt_delete(done);
        }
        if (count > 0) self->found = 1;
        else self->found = 0;
    } else {
        Obj_Kind2Count(G<u32>(0x004fd3b0));
    }
}
DECOMP_THISCALL(0x0042d8a0, Win2d8a0_Release);

// The main menu window: resource objects at +64Ch.., button objects at +6A4h..
struct MenuWin {
    u32 vtable;  // 0
    u8 pad004[4];
    u32 hwnd;  // 8
    u8 pad00c[84];
    s32 rectLeft;  // 60
    s32 rectTop;  // 64
    u8 pad068[128];
    u8 flagE8;  // E8
    u8 pad0e9[1284];
    u8 flag5ed;  // 5ED
    u8 pad5ee[11];
    u8 flag5f9;  // 5F9
    u8 pad5fa[2];
    u32 timer;  // 5FC
    u8 pad600[6];
    u8 flag606;  // 606
    u8 flag607;  // 607
    P<u32> record;  // 608
    u32 f60c;  // 60C
    u8 pad610[60];
    u32 res64c;  // 64C
    u32 res650;  // 650
    u8 pad654[16];
    u32 res664;  // 664
    u32 res668;  // 668
    u8 pad66c[48];
    u32 res69c;  // 69C
    u32 res6a0;  // 6A0
    u32 btn6a4;  // 6A4
    u32 btn6a8;  // 6A8
    u32 btn6ac;  // 6AC
    u32 btn6b0;  // 6B0
    u32 btn6b4;  // 6B4
    u32 btn6b8;  // 6B8
    u32 btn6bc;  // 6BC
    u32 btn6c0;  // 6C0
};
#pragma intrinsic(abs)

// 0042da10: for a window with a record (+608h) and a list handle (+60Ch), outside the
// first mode (+606h clear): drops the matching entries of the list 004446F0(2, 0), deletes the
// record, refreshes (0042DD50) and updates the "any entries" flag (+607h) from the list
// of mode 1; with the flag at +606h set meanwhile, runs 00443670 instead.
void MenuWin_DropRecordMode2(P<MenuWin> self) {
    if (self->f60c != 0 && self->flag606 == 0) {
        P<u8> node = PostBag_ListCards(G<u32>(0x004fd3b0), 2u, 0u);
        while (node) {
            P<u32> obj = Record39c_Open(G<u32>(0x004fd3b0), node);
            if (self->record != 0 && obj[3] == self->record[3]) Obj_DeleteFileRecount(G<u32>(0x004fd3b0), node);
            if (obj) call_virtual(obj, 0, 1u);
            P<u8> cur = node;
            node = *P<u32>(cur + 0x504);
            crt_delete(cur);
        }
        PostBag_Load(G<u32>(0x004fd3b0), self->f60c, 1u, 0u);
        if (self->record) call_virtual(self->record, 0, 1u);
        self->record = 0u;
        MenuWin_ReloadRecord(self);
        u16 count = 0;
        if (self->flag606 != 0) {
            node = PostBag_ListCards(G<u32>(0x004fd3b0), 1u, 0u);
            while (node) {
                P<u8> cur = node;
                node = *P<u32>(cur + 0x504);
                count++;
                crt_delete(cur);
            }
            if (count > 0) self->flag607 = 1;
            else self->flag607 = 0;
            return;
        }
        Obj_Kind2Count(G<u32>(0x004fd3b0));
    }
}
DECOMP_THISCALL(0x0042da10, MenuWin_DropRecordMode2);

// 0042db30: the same for the first mode (+606h set): drops the matching entries of the
// list 004446F0(1, 0), then deletes the record with mode 2 for 00444D00.
void MenuWin_DropRecordMode1(P<MenuWin> self) {
    if (self->flag606 != 0 && self->f60c != 0) {
        P<u8> node = PostBag_ListCards(G<u32>(0x004fd3b0), 1u, 0u);
        while (node) {
            P<u32> obj = Record39c_Open(G<u32>(0x004fd3b0), node);
            if (self->record != 0 && obj[3] == self->record[3]) Obj_DeleteFileRecount(G<u32>(0x004fd3b0), node);
            if (obj) call_virtual(obj, 0, 1u);
            P<u8> cur = node;
            node = *P<u32>(cur + 0x504);
            crt_delete(cur);
        }
        PostBag_Load(G<u32>(0x004fd3b0), self->f60c, 2u, 0u);
        if (self->record) call_virtual(self->record, 0, 1u);
        self->record = 0u;
        MenuWin_ReloadRecord(self);
        u16 count = 0;
        if (self->flag606 != 0) {
            node = PostBag_ListCards(G<u32>(0x004fd3b0), 1u, 0u);
            while (node) {
                P<u8> cur = node;
                node = *P<u32>(cur + 0x504);
                count++;
                crt_delete(cur);
            }
            if (count > 0) self->flag607 = 1;
            else self->flag607 = 0;
            return;
        }
        Obj_Kind2Count(G<u32>(0x004fd3b0));
    }
}
DECOMP_THISCALL(0x0042db30, MenuWin_DropRecordMode1);

struct RecordWin {  // the menu window with a record (+608h)
    u8 pad0[0x606];
    u8 flag606;       // +606h: mode 1 when set, else 2
    u8 flag607;       // +607h: the list has entries
    P<u32> record;    // +608h
};
#pragma function(abs)

// 0042dc50: with a record (+608h): drops the matching entries of the list for the current
// mode (1 when +606h is set, else 2), deleting the record when one matches, then
// updates the "any entries" flag (+607h) in mode 1, or runs 00443670 in mode 2.
void RecordWin_DropRecord(P<RecordWin> self) {
    if (self->record != 0) {
        P<u8> node;
        if (self->flag606 != 0) node = PostBag_ListCards(G<u32>(0x004fd3b0), 1u, 0u);
        else node = PostBag_ListCards(G<u32>(0x004fd3b0), 2u, 0u);
        while (node != 0) {
            P<u32> obj = Record39c_Open(G<u32>(0x004fd3b0), node);
            if (self->record != 0 && obj[3] == self->record[3]) {
                Obj_DeleteFileRecount(G<u32>(0x004fd3b0), node);
                if (self->record != 0) call_virtual(self->record, 0, 1u);
                self->record = 0u;
            }
            if (obj != 0) call_virtual(obj, 0, 1u);
            P<u8> cur = node;
            node = *P<u32>(cur + 0x504);
            crt_delete(cur);
        }
        u16 count = 0;
        if (self->flag606 != 0) {
            node = PostBag_ListCards(G<u32>(0x004fd3b0), 1u, 0u);
            while (node != 0) {
                P<u8> cur = node;
                node = *P<u32>(cur + 0x504);
                count++;
                crt_delete(cur);
            }
            if (count > 0) self->flag607 = 1;
            else self->flag607 = 0;
            return;
        }
        Obj_Kind2Count(G<u32>(0x004fd3b0));
    }
}
DECOMP_THISCALL(0x0042dc50, RecordWin_DropRecord);

struct MenuEntry {
    u8 pad0[0x504];
    P<MenuEntry> next;  // +504h
};
struct MenuRecord {
    u32 vt;
    u8 pad4[8];
    u32 id;  // +0Ch
};
struct MenuWinR {
    u8 pad0[0x606];
    u8 flag606;  // +606h: list mode 1 when set, else 2
    u8 flag607;
    P<MenuRecord> record;  // +608h
};
// 0042dd50: reloads the menu record (+608h) from the list for the current mode (1 when +606h is
// set, else 2): takes the first entry's object; with no record yet it keeps it, otherwise it
// looks for the entry after the one matching the current record (by id at +0Ch) and switches to
// that one, or to the first entry when there is none; objects it does not keep are deleted, the
// list entries are freed.
void MenuWin_ReloadRecord(P<MenuWinR> self) {
    P<MenuRecord> next = 0u;
    P<MenuEntry> node;
    if (self->flag606 != 0) node = PostBag_ListCards(G<u32>(0x004fd3b0), 1u, 0u);
    else node = PostBag_ListCards(G<u32>(0x004fd3b0), 2u, 0u);
    if (node != 0u) {
        P<MenuRecord> first = Record39c_Open(G<u32>(0x004fd3b0), node);
        if (self->record == 0u) {
            self->record = first;
            do {
                P<MenuEntry> cur = node;
                node = cur->next;
                crt_delete(cur);
            } while (node != 0u);
            return;
        }
        do {
            P<MenuRecord> obj = Record39c_Open(G<u32>(0x004fd3b0), node);
            if (next == 0u && obj->id == self->record->id && node->next != 0u)
                next = Record39c_Open(G<u32>(0x004fd3b0), node->next);
            if (obj != 0u) call_virtual(obj, 0, 1u);
            P<MenuEntry> cur = node;
            node = cur->next;
            crt_delete(cur);
        } while (node != 0u);
        if (next == 0u) {
            if (self->record != 0u) call_virtual(self->record, 0, 1u);
            self->record = first;
            return;
        }
        if (first != 0u) call_virtual(first, 0, 1u);
        if (self->record != 0u) call_virtual(self->record, 0, 1u);
        self->record = next;
    }
}
DECOMP_THISCALL(0x0042dd50, MenuWin_ReloadRecord);

// 0042de70 (inline): how many entries the list at 4FD3B0 reports for this screen: asks 00443670 when the flag at 606h is clear; otherwise walks the chain of records from 004446f0 (next at +504h), frees each, and sets the flag at 607h from whether there were any.
static inline u16 Panel_CountEntries(P<u8> self) {
    u16 n = 0;
    u16 found;
    if (self[0x606] != 0) {
        u32 p = PostBag_ListCards(G<u32>(0x004fd3b0), 1u, 0u);
        while (p != 0) {
            u32 cur = p;
            p = *P<u32>(cur + 0x504);
            n++;
            crt_delete(cur);
        }
        if (n > 0) self[0x607] = 1;
        else self[0x607] = 0;
        found = n;
    } else {
        found = (u16)Obj_Kind2Count(G<u32>(0x004fd3b0));
    }
    return found;
}

// 0042de70: resets the picture of one of the control parts of the screen after a click (the part number 2..9): for part 6 first redraws its pressed frame, and parts 7 and 8 pick a picture from the table (5 entries at 6C4h / 6CEh) by the entry count. Does nothing unless the flag at 5F8h is set.
void Panel_ReleasePart(P<u8> self, u32 part) {
    if (self[0x5f8] == 0) return;
    switch (part) {
    case 2:
        Strip_DrawFrame(*P<u32>(self + 0x6a4), 0u, 0u);
        return;
    case 3:
        Strip_DrawFrame(*P<u32>(self + 0x6a8), 0u, 0u);
        return;
    case 4:
        Strip_DrawFrame(*P<u32>(self + 0x6ac), 0u, 0u);
        return;
    case 5:
        Strip_DrawFrame(*P<u32>(self + 0x6b0), 0u, 0u);
        return;
    case 6: {
        StackBuf shifted(16);
        CopyRect(shifted.a, *P<u32>(self + 0x6b4) + 4);
        OffsetRect(shifted.a, *P<u32>(self + 0x614), *P<u32>(self + 0x618));
        Image_Draw(*P<u32>(self + 0x648), *P<Rect>(*P<u32>(self + 0x6b4) + 4), G<u32>(0x004fd3c4), *P<Rect>(shifted.a), 1u);
        if (Panel_CountEntries(self) > 0) Strip_DrawFrame(*P<u32>(self + 0x6b4), 0u, 0u);
        return;
    }
    case 7: {
        u16 n = Panel_CountEntries(self);
        if (n <= 4) n = *P<u16>(self + n * 2 + 0x6c4);
        else n = *P<u16>(self + 0x6cc);
        Strip_DrawFrame(*P<u32>(self + 0x6b8), n, 0u);
        return;
    }
    case 8: {
        u16 n = (u16)Obj_Kind2Count(G<u32>(0x004fd3b0));
        if (n <= 4) n = *P<u16>(self + n * 2 + 0x6ce);
        else n = *P<u16>(self + 0x6d6);
        Strip_DrawFrame(*P<u32>(self + 0x6bc), n, 0u);
        return;
    }
    case 9:
        Strip_DrawFrame(*P<u32>(self + 0x6c0), 0u, 0u);
    }
}
DECOMP_THISCALL(0x0042de70, Panel_ReleasePart);

struct PartPic {  // a part picture of the panel: its rectangle at +4
    u32 vt;
    Rect rect;
};
struct PartPanel {
    u8 pad0[0x5f8];
    u8 shown;           // +5F8h
    u8 pad5f9[0x606 - 0x5f9];
    u8 listMode;        // +606h
    u8 hasEntries;      // +607h
    u8 pad608[0x614 - 0x608];
    s32 offX, offY;     // +614h, +618h
    u8 pad61c[0x648 - 0x61c];
    u32 surface;        // +648h
    u8 pad64c[0x6a4 - 0x64c];
    u32 pics[4];        // +6A4h..+6B0h
    P<PartPic> framePic; // +6B4h
    u32 countPic;       // +6B8h
    u32 levelPic;       // +6BCh
    u32 lastPic;        // +6C0h
    u16 countFrames[5]; // +6C4h
    u16 levelFrames[5]; // +6CEh
};

// 0042e150: shows a part of the panel as pressed (when the panel is shown, +5F8h): parts 2-5
// play the click sound and set their picture to frame 1; part 6 also redraws its picture's
// rectangle shifted by the panel offset; part 7 counts the entries (a fresh list, freed again,
// when +606h is set, also storing whether there are any at +607h) and shows the matching
// frame + 1 (the last one for 5 or more); part 8 the same for the level count; part 9 sets frame 1.
// DECOMP_PLAIN
void Panel_PressPart(P<PartPanel> self, u32 part) {
    u16 count;
    if (self->shown == 0) return;
    switch (part) {
    case 2:
        Handle_Notify(0x004855e8u, 0x5015u);
        Strip_DrawFrame(self->pics[0], 1u, 0u);
        return;
    case 3:
        Handle_Notify(0x004855e8u, 0x5015u);
        Strip_DrawFrame(self->pics[1], 1u, 0u);
        return;
    case 4:
        Handle_Notify(0x004855e8u, 0x5015u);
        Strip_DrawFrame(self->pics[2], 1u, 0u);
        return;
    case 5:
        Handle_Notify(0x004855e8u, 0x5015u);
        Strip_DrawFrame(self->pics[3], 1u, 0u);
        return;
    case 6: {
        Handle_Notify(0x004855e8u, 0x5015u);
        P<PartPic> pic = self->framePic;
        Rect shifted;
        shifted.left = pic->rect.left + self->offX;
        shifted.top = self->framePic->rect.top + self->offY;
        shifted.right = self->offX + self->framePic->rect.right;
        shifted.bottom = self->framePic->rect.bottom + self->offY;
        Image_Draw(self->surface, Rect(self->framePic->rect.left, self->framePic->rect.top, self->framePic->rect.right, self->framePic->rect.bottom), G<u32>(0x004fd3c4), shifted, 1u);
        Strip_DrawFrame(self->framePic, 1u, 0u);
        return;
    }
    case 7: {
        Handle_Notify(0x004855e8u, 0x5015u);
        u16 n = 0;
        if (self->listMode != 0) {
            u32 e = PostBag_ListCards(G<u32>(0x004fd3b0), 1u, (u32)n);
            while (e != 0) {
                u32 cur = e;
                e = *P<u32>(e + 0x504);
                n++;
                crt_delete(cur);
            }
            if (n > 0u) self->hasEntries = 1;
            else self->hasEntries = 0;
            count = n;
        } else {
            count = (u16)Obj_Kind2Count(G<u32>(0x004fd3b0));
        }
        if (count <= 4) count = self->countFrames[count];
        else count = self->countFrames[4];
        Strip_DrawFrame(self->countPic, (u32)count + 1, 0u);
        return;
    }
    case 8: {
        count = (u16)Obj_Kind2Count(G<u32>(0x004fd3b0));
        if (count <= 4) count = self->levelFrames[count];
        else count = self->levelFrames[4];
        Strip_DrawFrame(self->levelPic, (u32)count, 0u);
        return;
    }
    case 9:
        Strip_DrawFrame(self->lastPic, 1u, 0u);
        return;
    }
}
DECOMP_THISCALL(0x0042e150, Panel_PressPart);

// DECOMP_NAME SetFocus = 0x00477360;  // import table slots

// The screen window shown in menus (flags at +5EDh, +5F8h, +5F9h).
struct ScreenWin {
    u32 vtable;       // 00
    u32 f04;
    u32 hwnd;         // 08
    u8 pad0c[0xdc];
    u8 flagE8;        // E8
    u8 pad_e9[0x5ed - 0xe9];
    u8 flag5ed;       // 5ED
    u8 pad5ee[10];
    u8 flag5f8;       // 5F8
    u8 flag5f9;       // 5F9
};
#pragma intrinsic(abs)

// 0042e420: once the window is set up (+5F9h), marks it ready (+5F8h), refreshes its
// parts (0042DE70 for 2,3,4,9,7,5,6,8; 0042E5E0; 0042E760), redraws, takes the focus,
// and sets the flag at +5EDh when 0044F560(1, 0) on the global 004FD38C says so.
void ScreenWin_Open(P<ScreenWin> self, u32) {
    if (self->flag5f9 != 0) {
        if (self->flag5f8 == 0) self->flag5f8 = 1;
        Panel_Draw(self, 0u);
        Panel_ReleasePart(self, 2u);
        Panel_ReleasePart(self, 3u);
        Panel_ReleasePart(self, 4u);
        Panel_ReleasePart(self, 9u);
        Panel_ReleasePart(self, 7u);
        Panel_ReleasePart(self, 5u);
        Panel_ReleasePart(self, 6u);
        Panel_ReleasePart(self, 8u);
        Sprite42e_Redraw(self);
        DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
        SetFocus(self->hwnd);
        if (Tutorial_Start(G<u32>(0x004fd38c), 1u, 0u)) self->flag5ed = 1;
    }
}
DECOMP_THISCALL(0x0042e420, ScreenWin_Open);

struct Win13 {
    u8 pad00[0x605];
    s8 phase;         // +605h
    u8 pad606[0x62];
    u32 surface;      // +668h
    Rect src;         // +66Ch
};
#pragma function(abs)

// 0042e4e0: draws the surface (+668h) onto the global surface 004FD3C4: the source
// rectangle is the one at +66Ch; the destination is an empty rectangle of the same size,
// moved right by its width in phase 1.
void Win13_Draw(P<Win13> self) {
    Rect dest;
    if (self->phase == 1) {
        SetRectEmpty(P<Rect>(&dest));
        dest.right = self->src.right - self->src.left;
        dest.bottom = self->src.bottom - self->src.top;
        OffsetRect(P<Rect>(&dest), dest.right, 0u);
        Image_Draw(self->surface, *P<Rect>(&self->src), G<u32>(0x004fd3c4), dest, 1u);
    } else {
        SetRectEmpty(P<Rect>(&dest));
        dest.right = self->src.right - self->src.left;
        dest.bottom = self->src.bottom - self->src.top;
        Image_Draw(self->surface, *P<Rect>(&self->src), G<u32>(0x004fd3c4), dest, 1u);
    }
}
DECOMP_THISCALL(0x0042e4e0, Win13_Draw);

// The panel of 0042e5e0: sprite sheet object at +648h, flags at +5F8h/+5F9h, source rectangles at
// +0D4h, +654h and +68Ch, the target rectangle and its offset at +614h.
struct Panel {
    u8 pad0[0xd4];
    Rect srcA;
    u8 pad1[0x5f8 - 0xe4];
    u8 f5f8, f5f9;
    u8 pad2[0x614 - 0x5fa];
    Rect dst;
    u8 pad3[0x648 - 0x624];
    u32 sheet;
    u8 pad4[0x654 - 0x64c];
    Rect srcB;
    u8 pad5[0x68c - 0x664];
    Rect srcC;
};

// 0042e5e0: draws the panel's sprite (0042b050 on the sheet at +648h, with the screen surface
// 004FD3C4) when both flags (+5F8h, +5F9h) are set: from the rectangle +0D4h into the target at
// +614h, or, when `second`, the rectangle +68Ch moved by the target's top-left and then +654h
// moved the same way.
void Panel_Draw(P<Panel> self, u8 second) {
    StackBuf r(0x10);
    if (self->f5f9 != 0 && self->f5f8 != 0) {
        if (second != 0) {
            CopyRect(r.a, P<Rect>(&self->srcC));
            OffsetRect(r.a, self->dst.left, self->dst.top);
            Image_Draw(self->sheet, *P<Rect>(&self->srcC), G<u32>(0x004fd3c4), *P<Rect>(r.a), 1u);
            CopyRect(r.a, P<Rect>(&self->srcB));
            OffsetRect(r.a, self->dst.left, self->dst.top);
            Image_Draw(self->sheet, *P<Rect>(&self->srcB), G<u32>(0x004fd3c4), *P<Rect>(r.a), 1u);
        } else {
            Image_Draw(self->sheet, *P<Rect>(&self->srcA), G<u32>(0x004fd3c4), *P<Rect>(&self->dst), 1u);
        }
    }
}
DECOMP_THISCALL(0x0042e5e0, Panel_Draw);


// DECOMP_NAME CopyRect = 0x00477354;   // import table slots
// DECOMP_NAME OffsetRect = 0x00477374;

// DECOMP_NAME SetRectEmpty = 0x00477350;

struct Sprite42e {
    u8 pad0[8];
    u32 f8;
    u8 pad0c[0x5f8 - 0xc];
    u8 active;       // +5F8h
    u8 pad5f9[0x608 - 0x5f9];
    P<u8> image;     // +608h: an image object (its +3Ah is a 16-bit flag)
    u8 pad60c[4];
    u8 f610;
    u8 pad611[3];
    u32 offX, offY;  // +614h, +618h
    u8 pad61c[8];
    Rect r624;       // +624h
    u8 pad634[0x648 - 0x634];
    u32 backdrop;    // +648h
    u32 piece;       // +64Ch
    u32 panel;       // +650h
    Rect r654;       // +654h
    u8 pad664[0x68c - 0x664];
    Rect r68c;       // +68Ch
};

// 0042e760: redraws an active sprite: the backdrop piece for its area (offset by +614h/+618h),
// then the image (004437c0) and the panel piece; without an image it is reset (0042e5e0).
void Sprite42e_Redraw(P<Sprite42e> self) {
    StackBuf box(16);
    if (self->active != 0) {
        if (self->image != 0) {
            if (*P<u16>(self->image + 0x3a) == 0) {
                P<Rect> area = &self->r68c;
                CopyRect(box.a, area);
                OffsetRect(box.a, self->offX, self->offY);
                Image_Draw(self->backdrop, *P<Rect>(area), G<u32>(0x004fd3c4), *P<Rect>(box.a), 0u);
            }
            Panel4436_DrawCard(G<u32>(0x004fd3b0), (u8)self->f610, self->image, G<u32>(0x004fd3c4), *P<Rect>(&self->r624), self->f8, 0u);
            SetRectEmpty(box.a);
            *P<s32>(box.a + 8) = self->r654.right - self->r654.left;
            *P<s32>(box.a + 12) = self->r654.bottom - self->r654.top;
            Image_Draw(self->panel, *P<Rect>(&self->r654), G<u32>(0x004fd3c4), *P<Rect>(box.a), 0u);
            Panel_ReleasePart(self, 6u);
            return;
        }
        Panel_Draw(self, 1u);
        Panel_ReleasePart(self, 8u);
        Panel_ReleasePart(self, 6u);
    }
}
DECOMP_THISCALL(0x0042e760, Sprite42e_Redraw);

// 0042e900: constructor of the class with vtable 00477D88: its base (00425870 with the two
// arguments), then its setup (0042e980).
P<u8> Obj477d88_Construct(P<u8> self, u32 a, u32 b) {
    base_ctor(Window_Construct, self, a, b);
    *P<u32>(self) = 0x00477d88;
    ToolPanel_Init_42e980(self);
    return self;
}
DECOMP_CONSTRUCTOR(0x0042e900, Obj477d88_Construct);
#pragma intrinsic(abs)

// 0042e960: deleting form of the destructor that calls 0042ec10.
// DECOMP_COMPILER_MADE M_0042e900: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
P<u8> Obj9_DestroyDelete(P<u8> self, u32 flags) {
    Win477d88_Destroy(self);
    if (flags & 1) crt_delete(self);
    return self;
}
DECOMP_THISCALL(0x0042e960, Obj9_DestroyDelete);
#pragma pack(1)
struct ToolPanel {
    u8 pad0[0xe8];
    u8 xe8;
    u8 pade9[0x5ed - 0xe9];
    u8 x5ed;
    u8 pad5ee[2];
    u32 x5f0;
    u32 x5f4;
    u8 x5f8;
    u8 x5f9;
    u8 x5fa;
    u8 pad5fb;
    u32 x5fc;
    u32 x600;
    u8 x604;
    u8 x605;
    u8 pad606[2];
    u32 x608;
    u32 x60c;
    u8 x610;
    u8 pad611[0x644 - 0x611];
    u32 x644;
    u32 x648;
    u8 pad64c[0x6a4 - 0x64c];
    u32 button[8];      // +6A4h
    s16 order[10];      // +6C4h
};
#pragma function(abs)
#pragma pack()

// 0042e980: resets the tool panel's state and builds its eight buttons (24h-byte objects 00454b50
// with the resources 3CF0h-3CF3h, 3CACh, 3CF5h, 3CF6h, 3CF9h; the sixth and seventh slots swapped)
// and the button order table at +6C4h.
void ToolPanel_Init_42e980(P<ToolPanel> self) {
    self->x5f4 = 0;
    self->xe8 = 0;
    self->x5f9 = 0;
    self->x5fa = 0;
    self->x5f8 = 0;
    self->x608 = 0;
    self->x60c = 0;
    self->x610 = 1;
    self->x644 = 0;
    self->x648 = 0;
    self->x5fc = 0;
    self->x600 = 0;
    self->x605 = 0;
    self->button[0] = new_object(0x24, Ctor_47851c, 0x3cf0u);
    self->button[1] = new_object(0x24, Ctor_47851c, 0x3cf1u);
    self->button[2] = new_object(0x24, Ctor_47851c, 0x3cf2u);
    self->button[3] = new_object(0x24, Ctor_47851c, 0x3cf3u);
    self->button[4] = new_object(0x24, Ctor_47851c, 0x3cacu);
    self->button[6] = new_object(0x24, Ctor_47851c, 0x3cf5u);
    self->button[5] = new_object(0x24, Ctor_47851c, 0x3cf6u);
    self->button[7] = new_object(0x24, Ctor_47851c, 0x3cf9u);
    self->order[0] = 0;
    self->order[1] = 1;
    self->order[2] = 3;
    self->order[3] = 5;
    self->order[4] = 7;
    self->order[5] = 0;
    self->order[6] = 1;
    self->order[7] = 2;
    self->order[8] = 3;
    self->order[9] = 4;
    self->x604 = 0;
    self->x5f0 = 0;
    self->x5ed = 0;
}
DECOMP_THISCALL(0x0042e980, ToolPanel_Init_42e980);
#pragma pack(1)
struct SpriteWin {
    u8 _0[0x5f9];
    u8 has_parts;       // +5F9
    u8 has_part;        // +5FA
    u8 _5fb[0x644 - 0x5fb];
    u32 part;         // +644
    u8 _648[4];
    u32 obj_a;        // +64C
    u8 _650[0x664 - 0x650];
    u32 obj_b;        // +664
    u8 _668[0x69c - 0x668];
    u32 obj_c;        // +69C
    u8 _6a0[4];
    u32 s0;     // +6A4
    u32 s1;     // +6A8
    u32 s2;     // +6AC
    u32 s3;     // +6B0
    u32 s4;     // +6B4
    u32 s5;     // +6B8
    u32 s6;     // +6BC
    u32 s7;     // +6C0
};
#pragma pack()
void Win477d88_Destroy(u32 self) {
    *P<u32>(self) = 0x00477d88;
    P<SpriteWin> w = self;
    if (w->has_part != 0) {
        call_virtual(w->part, 8);
        w->has_part = 0;
    }
    if (w->has_parts != 0) {
        Holder_Release(w->s0);
        Holder_Release(w->s1);
        Holder_Release(w->s2);
        Holder_Release(w->s3);
        Holder_Release(w->s4);
        Holder_Release(w->s5);
        Holder_Release(w->s6);
        Holder_Release(w->s7);
        call_virtual(w->obj_b, 8);
        call_virtual(w->obj_a, 8);
        call_virtual(w->obj_c, 8);
        w->has_parts = 0;
    }
    if (w->s0 != 0) {
        call_virtual(w->s0, 0, 1u);
        w->s0 = 0;
    }
    if (w->s1 != 0) {
        call_virtual(w->s1, 0, 1u);
        w->s1 = 0;
    }
    if (w->s2 != 0) {
        call_virtual(w->s2, 0, 1u);
        w->s2 = 0;
    }
    if (w->s3 != 0) {
        call_virtual(w->s3, 0, 1u);
        w->s3 = 0;
    }
    if (w->s4 != 0) {
        call_virtual(w->s4, 0, 1u);
        w->s4 = 0;
    }
    if (w->s5 != 0) {
        call_virtual(w->s5, 0, 1u);
        w->s5 = 0;
    }
    if (w->s6 != 0) {
        call_virtual(w->s6, 0, 1u);
        w->s6 = 0;
    }
    if (w->s7 != 0) {
        call_virtual(w->s7, 0, 1u);
        w->s7 = 0;
    }
    base_dtor(Obj477c30_Release, self);
}
DECOMP_DESTRUCTOR(0x0042ec10, Win477d88_Destroy);

// DECOMP_NAME GetDesktopWindow = 0x00477364;  // import table slots
// DECOMP_NAME GetClientRect = 0x00477368;
// DECOMP_NAME LoadIconA = 0x0047736c;

struct Win14 {
    u32 vtable;       // 00
    u32 instance;     // 04
    u8 pad08[0x5ec];
    u32 icon;         // 5F4
};
#pragma intrinsic(abs)

// 0042edb0: creates the window (00425B70) over the whole desktop: the desktop's client
// rectangle gives the position and size, the icon 65h of the instance (+4) is kept at
// +5F4h and used for the class; returns whether the creation worked.
bool Win14_Create(P<Win14> self, u32 parent) {
    StackBuf rb(16);
    P<s32> r(rb.a);
    u32 desktop = (u32)GetDesktopWindow();
    GetClientRect(desktop, rb.a);
    u32 icon = (u32)LoadIconA(self->instance, 0x65u);
    self->icon = icon;
    return WinObject_Create(self, 0u, parent, r[0], r[1], r[2] - r[0], r[3] - r[1], 0u, icon, 0u, 0x81000000u, 0u) ? true : false;
}
DECOMP_THISCALL(0x0042edb0, Win14_Create);

// DECOMP_NAME DefWindowProcA = 0x00477358;   // import table slots
// DECOMP_NAME KillTimer = 0x004772f0;
// DECOMP_NAME EnableWindow = 0x00477304;

// 0042ee20: window procedure: on a system command with code F140h runs 00463670 and
// stops the timer 4Dh if it runs (flag at +5FCh); on message 5F5h enables the window;
// then the default handling.
void Window9_Proc(P<u8> self, u32 hwnd, u32 msg, u32 wp, u32 lp) {
    if (msg != 0x112) {
        if (msg == 0x5f5) EnableWindow(*P<u32>(self + 8), 1u);
    } else if ((wp & 0xfff0) == 0xf140) {
        Windows_MinimizeAll();
        if (*P<u32>(self + 0x5fc) != 0) {
            KillTimer(*P<u32>(self + 8), 0x4du);
            *P<u32>(self + 0x5fc) = 0;
        }
    }
    DefWindowProcA(hwnd, msg, wp, lp);
}
DECOMP_THISCALL(0x0042ee20, Window9_Proc);
// DECOMP_NAME GetLastError = 0x004770b0;
// DECOMP_NAME CreateFileA = 0x004770b4;
// DECOMP_NAME CloseHandle = 0x004770a0;
// DECOMP_NAME MessageBoxA = 0x00477334;
static const u32 GameTitle = 0x0047e1c0;  // "LEGO LOCO"
struct SaveSlot {
    u8 pad_0[0x3a];
    u16 number;  // +3Ah: the save being written (0: none)
};
struct SavePart {  // a button of the save screen
    u32 pad_0;
    Rect rect;  // +4
};
struct SaveScreen {
    u32 vtable;
    u32 instance;  // +4
    u32 hwnd;  // +8
    u8 pad_c[0x60 - 0xc];
    s32 view_x;  // +60h
    s32 view_y;  // +64h
    u8 pad_68[0xe8 - 0x68];
    u8 asking;  // +E8h: the file dialog is open
    u8 path[0x504];  // +E9h: where the save goes
    u8 pad_5ed[0x608 - 0x5ed];
    P<SaveSlot> slot;  // +608h
    u8 pad_60c[0x6c0 - 0x60c];
    P<SavePart> ok;  // +6C0h
};
// DECOMP_NAME PostMessageA = 0x00477340;
// DECOMP_NAME SetCursorPos = 0x00477250;
#pragma function(abs)

// 0042eea0: asks for the file to save to (the Save As dialog, title string 6Ah, its hook 00419fd0) with the
// default name's extension (none: 0047E4D4); an existing file asks to overwrite (6Bh): 1 yes, 0 no; a missing
// file gives 1; a missing folder asks (6Dh): 2 yes, 0 no; other errors show 6Dh and give 0, as does Cancel
u32 Save_AskFile(P<SaveScreen> self, u32 unused) {
    StackBuf ofn(0x4c);
    StackBuf title(0x100);
    StackBuf ext(0x104);
    StackBuf filter(0x104);
    StackBuf folder(0x104);
    StackBuf name(0x104);
    *P<u8>(title.a) = G<u8>(0x004851d0);
    mem_set(title.a + 1, 0, 0xff);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(name.a + 1, 0, 0x103);
    *P<u16>(folder.a) = G<u16>(0x0047e4e8);
    *P<u8>(folder.a + 2) = G<u8>(0x0047e4ea);
    mem_set(folder.a + 3, 0, 0x101);
    *P<u16>(filter.a) = G<u16>(0x0047e954);
    *P<u8>(filter.a + 2) = G<u8>(0x0047e956);
    mem_set(filter.a + 3, 0, 0x101);
    *P<u8>(ext.a) = G<u8>(0x004851d0);
    mem_set(ext.a + 1, 0, 0x103);
    u32 path = P<u8>(&self->path[0]);
    if ((u32)crt_strchr(path, 0x2e)) {
        str_copy(ext.a, (u32)crt_strchr(path, 0x2e) + 1);
        str_cat(filter.a, ext.a);
    } else {
        str_cat(filter.a, 0x0047e4d4u);
        str_copy(ext.a, 0x004851d0u);
    }
    Bag_Load(G<u32>(0x004fd3b0), (u16)self->slot->number, 5u, path);
    Obj_LoadString(0x004855e8u, 0x6au, title.a, 0x100u);
    mem_set(ofn.a, 0, 0x4c);
    *P<u32>(ofn.a + 8) = self->instance;
    *P<u32>(ofn.a + 4) = self->hwnd;
    *P<u32>(ofn.a + 0x3c) = ext.a;
    *P<u32>(ofn.a + 0x30) = title.a;
    *P<u32>(ofn.a) = 0x4c;
    *P<u32>(ofn.a + 8) = self->instance;
    *P<u32>(ofn.a + 4) = self->hwnd;
    *P<u32>(ofn.a + 0x3c) = ext.a;
    *P<u32>(ofn.a + 0x30) = title.a;
    *P<u32>(ofn.a + 0xc) = 0x004851d0;
    *P<u32>(ofn.a + 0x18) = 1;
    *P<u32>(ofn.a + 0x34) = 0x80024;
    *P<u32>(ofn.a + 0x44) = fn_addr(Dialog_CenterParent);
    *P<u32>(ofn.a + 0x1c) = path;
    *P<u32>(ofn.a + 0x20) = 0x504;
    *P<u32>(ofn.a + 0x24) = name.a;
    *P<u32>(ofn.a + 0x28) = 0x104;
    *P<u32>(ofn.a + 0x2c) = folder.a;
    PostMessageA(*P<u32>(ofn.a + 4), 0x5f5u, 0u, 0u);
    self->asking = 1;
    SetCursorPos(self->ok->rect.left, self->ok->rect.bottom + 0x14);
    call_virtual(self, 0xc, self->view_x, self->view_y, 0u, 1u);
    u32 ok = (u32)GetSaveFileNameA(ofn.a);
    self->asking = 0;
    if (ok) {
        u32 file = (u32)CreateFileA(path, 0xc0000000u, 0u, 0u, 3u, 0x80u, 0u);
        if (file != 0xffffffff) {
            Obj_LoadString(0x004855e8u, 0x6bu, title.a, 0x100u);
            if ((u32)MessageBoxA(self->hwnd, title.a, GameTitle, 4u) == 6) {
                CloseHandle(file);
                return 1;
            }
            CloseHandle(file);
            return 0;
        }
        u32 error = (u32)GetLastError();
        if (error == 2) return 1;
        if (error == 3) {
            Obj_LoadString(0x004855e8u, 0x6du, title.a, 0x100u);
            u32 answer = (u32)MessageBoxA(self->hwnd, title.a, GameTitle, 0x24u);
            return answer == 6 ? 2 : 0;
        }
        Obj_LoadString(0x004855e8u, 0x6du, title.a, 0x100u);
        MessageBoxA(self->hwnd, title.a, GameTitle, 0x30u);
    }
    return 0;
}
DECOMP_THISCALL(0x0042eea0, Save_AskFile);
// DECOMP_NAME LocalFree = 0x004770a8;  // import table slots
// DECOMP_NAME FormatMessageA = 0x004770ac;
// DECOMP_NAME DeleteFileA = 0x004770b8;
// DECOMP_NAME ReadFile = 0x004770bc;
// DECOMP_NAME CreateDirectoryA = 0x004770dc;
// DECOMP_NAME CopyFileA = 0x004770e0;

// 0042f250: finishes writing a save: reads its target path from the temporary file of save `slot->number`
// (00445510), asks 0042eea0 (0: cancel, 2: make the folder first), copies the save (00445400) there and
// deletes both temporary files, then 004309b0; each failing system call shows the system's message. Then the
// screen is refreshed (0042e760, 00426b90).
void Save_Finish(P<SaveScreen> self) {
    StackBuf message(4);
    StackBuf done(4);
    StackBuf temp(0x504);
    StackBuf folder(0x504);
    u32 error;
    *P<u32>(message.a) = 0;
    PostBag_DatName(G<u32>(0x004fd3b0), (u16)self->slot->number, 5u, temp.a);
    u32 file = (u32)CreateFileA(temp.a, 0x80000000u, 3u, 0u, 3u, 0x80u, 0u);
    if (file == 0xffffffff) {
        error = (u32)GetLastError();
        FormatMessageA(0x1100u, 0u, error, 0x400u, message.a, 0u, 0u);
        MessageBoxA(self->hwnd, *P<u32>(message.a), GameTitle, 0x10u);
        LocalFree(*P<u32>(message.a));
        *P<u32>(message.a) = 0;
        self->slot->number = 0;
        Sprite42e_Redraw(self);
        DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
        return;
    }
    if (!(u32)ReadFile(file, P<u8>(&self->path[0]), 0x504u, done.a, 0u)) {
        error = (u32)GetLastError();
        FormatMessageA(0x1100u, 0u, error, 0x400u, message.a, 0u, 0u);
        MessageBoxA(self->hwnd, *P<u32>(message.a), GameTitle, 0x10u);
        LocalFree(*P<u32>(message.a));
        *P<u32>(message.a) = 0;
        self->slot->number = 0;
        Sprite42e_Redraw(self);
        DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
        return;
    }
    CloseHandle(file);
    u32 answer = Save_AskFile(self, 0x004851d0u);
    if (answer == 0) return;
    if (answer == 2) {
        str_copy(folder.a, P<u8>(&self->path[0]));
        *P<u8>((u32)crt_strrchr(folder.a, 0x5c)) = 0;
        if (!(u32)CreateDirectoryA(folder.a, 0u)) {
            error = (u32)GetLastError();
            FormatMessageA(0x1100u, 0u, error, 0x400u, message.a, 0u, 0u);
            MessageBoxA(self->hwnd, *P<u32>(message.a), GameTitle, 0x10u);
            LocalFree(*P<u32>(message.a));
            return;
        }
    }
    PostBag_AttName(G<u32>(0x004fd3b0), (u16)self->slot->number, 5u, temp.a);
    if (!(u32)CopyFileA(temp.a, P<u8>(&self->path[0]), 0u)) {
        error = (u32)GetLastError();
        FormatMessageA(0x1100u, 0u, error, 0x400u, message.a, 0u, 0u);
        MessageBoxA(self->hwnd, *P<u32>(message.a), GameTitle, 0x10u);
        LocalFree(*P<u32>(message.a));
        *P<u32>(message.a) = 0;
    }
    if ((u32)DeleteFileA(temp.a)) {
        PostBag_DatName(G<u32>(0x004fd3b0), (u16)self->slot->number, 5u, temp.a);
        if (!(u32)DeleteFileA(temp.a)) {
            error = (u32)GetLastError();
            FormatMessageA(0x1100u, 0u, error, 0x400u, message.a, 0u, 0u);
            MessageBoxA(self->hwnd, *P<u32>(message.a), GameTitle, 0x10u);
            LocalFree(*P<u32>(message.a));
            *P<u32>(message.a) = 0;
        }
        self->slot->number = 0;
        Records_Rewrite(self);
    } else {
        error = (u32)GetLastError();
        FormatMessageA(0x1100u, 0u, error, 0x400u, message.a, 0u, 0u);
        MessageBoxA(self->hwnd, *P<u32>(message.a), GameTitle, 0x10u);
        LocalFree(*P<u32>(message.a));
        *P<u32>(message.a) = 0;
    }
    Sprite42e_Redraw(self);
    DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
}
DECOMP_THISCALL(0x0042f250, Save_Finish);

// DECOMP_NAME SetTimer = 0x00477300;  // import table slots
// DECOMP_NAME ShowCursor = 0x004772c8;
#pragma intrinsic(abs)

// 0042f5e0: opens the main menu: hides the cursor completely, runs 004259C0 and
// 0042FE30, virtual 1Ch, takes the focus, runs virtual method 0Ch with the window's
// size (+60h, +64h), counts and frees the entries of the list 004446F0(1, 0) on the
// global 004FD3B0 (flag +607h = any), starts timer 4Dh (200 ms, id at +5FCh) if not
// running, runs 0042DD50 and clears the flag at +5EDh.
void MenuWin_Open(P<MenuWin> self) {
    s32 n = (u32)ShowCursor(0u);
    while (n >= 0) n = (u32)ShowCursor(0u);
    Window_BeginModal(self);
    self->flagE8 = 0;
    MenuWin_LoadResources(self);
    call_virtual(self, 0x1c);
    SetFocus(self->hwnd);
    call_virtual(self, 0xc, self->rectLeft, self->rectTop, 0u, 1u);
    u16 count = 0;
    self->flag606 = 1;
    P<u8> node = PostBag_ListCards(G<u32>(0x004fd3b0), 1u, 0u);
    while (node) {
        P<u8> cur = node;
        node = *P<u32>(cur + 0x504);
        count++;
        crt_delete(cur);
    }
    if (count > 0) self->flag607 = 1;
    else self->flag607 = 0;
    if (self->timer == 0) self->timer = (u32)SetTimer(self->hwnd, 0x4du, 200u, 0u);
    MenuWin_ReloadRecord(self);
    self->flag5ed = 0;
}
DECOMP_THISCALL(0x0042f5e0, MenuWin_Open);
#pragma function(abs)

// 0042f6c0: closes the movie view: when it is active (+0E4h) runs 00425990, shows the pointer
// again, gives 00455840 of 004AAD08 the screen rectangle 004AAD14..20, deletes the object at
// +608h, and when the panel is up (+5F9h) frees its eight parts (+6A4h..+6C0h through
// 00454BC0) and releases the three objects +664h, +64Ch, +69Ch; stops the timer 4Dh (+5FCh) and
// clears the flags. Finally 00440820 of 004FD3AC is told whether 00445170 answered non-zero.
// Rect g_004aad14_Rect;
void MovieView_Close(P<u8> self) {
    if (*P<u8>(self + 0xe4) != 0) {
        Window_HideAndStopTimer(self);
        if ((s32)(u32)ShowCursor(0u) >= 0) {
            do {
            } while ((s32)(u32)ShowCursor(0u) >= 0);
        }
        ScreenUpdates_MarkRect(0x004aad08u, G<Rect>(0x004aad14));
        u32 obj = *P<u32>(self + 0x608);
        if (obj != 0) {
            call_virtual(obj, 0, 1u);
            *P<u32>(self + 0x608) = 0;
            *P<u32>(self + 0x60c) = 0;
        }
        if (*P<u8>(self + 0x5f9) != 0) {
            Holder_Release(*P<u32>(self + 0x6a4));
            Holder_Release(*P<u32>(self + 0x6a8));
            Holder_Release(*P<u32>(self + 0x6ac));
            Holder_Release(*P<u32>(self + 0x6b0));
            Holder_Release(*P<u32>(self + 0x6b4));
            Holder_Release(*P<u32>(self + 0x6b8));
            Holder_Release(*P<u32>(self + 0x6bc));
            Holder_Release(*P<u32>(self + 0x6c0));
            call_virtual(*P<u32>(self + 0x664), 8);
            call_virtual(*P<u32>(self + 0x64c), 8);
            call_virtual(*P<u32>(self + 0x69c), 8);
            *P<u8>(self + 0x5f9) = 0;
        }
        if (*P<u32>(self + 0x5fc) != 0) KillTimer(*P<u32>(self + 8), 0x4du);
        *P<u32>(self + 0x5fc) = 0;
        *P<u8>(self + 0x5f8) = 0;
    }
    if (FreeKind2List(G<u32>(0x004fd3b0)) != 0) Obj_SetMode(G<u32>(0x004fd3ac), 1u);
    else Obj_SetMode(G<u32>(0x004fd3ac), 0u);
    *P<u8>(self + 0x604) = 0;
}
DECOMP_THISCALL(0x0042f6c0, MovieView_Close);
// DECOMP_NAME Sleep = 0x004770c4;
#pragma intrinsic(abs)

// 0042f810: key handler while the window is ready (+5F8h), not busy (+E8h, +5EDh): any key
// but Escape (1Bh) or Q (51h) goes to the default handling; those two close the game
// after 0042E150(2), a redraw and a 150 ms pause, showing string 5015h first.
u32 ScreenWin_KeyDown(P<ScreenWin> self, u32 hwnd, u32 msg, u32 key, u32 lp) {
    if (self->flag5f8 != 0 && self->flagE8 == 0 && self->flag5ed == 0) {
        if (key != 0x1b && key != 0x51) return (u32)DefWindowProcA(hwnd, msg, key, lp);
        Panel_PressPart(self, 2u);
        DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
        Sleep(0x96u);
        Handle_Notify(0x004855e8, 0x5015u);
        call_virtual(self, 4);
        Screen_Switch(3u);
    }
    return 0;
}
DECOMP_THISCALL(0x0042f810, ScreenWin_KeyDown);
#pragma pack(1)
struct BoardScreen {
    u8 _0[0xd4];
    Rect area;                // +D4
    u8 _e4[0x5f9 - 0xe4];
    u8 shown;                 // +5F9
    u8 _5fa[0x614 - 0x5fa];
    Rect frame;               // +614
    Rect dial;                // +624
    Rect screen;              // +634
    u32 frame_pic;            // +644
    u32 _648;
    u32 gauge_pic;            // +64C
    u32 _650;
    Rect gauge;               // +654
    u32 meter_pic;            // +664
    u32 _668;
    Rect meter;               // +66C
    Rect slot;                // +67C
    Rect needle;              // +68C
    u8 _69c[0x6a4 - 0x69c];
    u32 buttons[8];           // +6A4
};
#pragma function(abs)
#pragma pack()

// DECOMP_SYMBOLS 187: names the original declared before this function; it matches with 164-211
// 0042f8b0: lays out the board screen when it is shown: the frame (00425a50 with the area at +D4h),
// the 800x600 screen placed in the area, then each button's rectangle (its picture's size at a
// fixed offset from the screen's corner) and the slot, gauge, meter, dial and needle rectangles.
void BoardScreen_Layout(P<BoardScreen> self) {
    if (self->shown == 0) return;
    Win18_UpdateClient(self);
    StackBuf r(0x10);
    *P<Rect>(r.a) = self->area;
    self->frame.left = 0;
    self->frame.right = *P<u16>(self->frame_pic + 0x14);
    self->frame.top = 0;
    self->frame.bottom = *P<u16>(self->frame_pic + 0x16);
    Rect_CenterIn(P<Rect>(&self->frame), r.a);
    self->frame = *P<Rect>(r.a);
    self->screen.left = 0;
    self->screen.top = 0;
    self->screen.right = 800;
    self->screen.bottom = 600;
    Rect_CenterIn(P<Rect>(&self->area), P<Rect>(&self->screen));
    CopyRect(r.a, P<Rect>(&self->screen));
    P<Rect>(r.a)->right = *P<u16>(*P<u32>(self->buttons[0] + 0x14) + 0x14) + P<Rect>(r.a)->left;
    P<Rect>(r.a)->bottom = *P<u16>(*P<u32>(self->buttons[0] + 0x14) + 0x16) + P<Rect>(r.a)->top;
    OffsetRect(r.a, 0x2cu, 0x22u);
    *P<Rect>(self->buttons[0] + 4) = *P<Rect>(r.a);
    CopyRect(r.a, P<Rect>(&self->screen));
    P<Rect>(r.a)->right = *P<u16>(*P<u32>(self->buttons[1] + 0x14) + 0x14) + P<Rect>(r.a)->left;
    P<Rect>(r.a)->bottom = *P<u16>(*P<u32>(self->buttons[1] + 0x14) + 0x16) + P<Rect>(r.a)->top;
    OffsetRect(r.a, 0x1a7u, 0x196u);
    *P<Rect>(self->buttons[1] + 4) = *P<Rect>(r.a);
    CopyRect(r.a, P<Rect>(&self->screen));
    P<Rect>(r.a)->right = *P<u16>(*P<u32>(self->buttons[2] + 0x14) + 0x14) + P<Rect>(r.a)->left;
    P<Rect>(r.a)->bottom = *P<u16>(*P<u32>(self->buttons[2] + 0x14) + 0x16) + P<Rect>(r.a)->top;
    OffsetRect(r.a, 0x22u, 0x106u);
    *P<Rect>(self->buttons[2] + 4) = *P<Rect>(r.a);
    CopyRect(r.a, P<Rect>(&self->screen));
    P<Rect>(r.a)->right = *P<u16>(*P<u32>(self->buttons[3] + 0x14) + 0x14) + P<Rect>(r.a)->left;
    P<Rect>(r.a)->bottom = *P<u16>(*P<u32>(self->buttons[3] + 0x14) + 0x16) + P<Rect>(r.a)->top;
    OffsetRect(r.a, 0x29eu, 0x1c3u);
    *P<Rect>(self->buttons[3] + 4) = *P<Rect>(r.a);
    CopyRect(r.a, P<Rect>(&self->screen));
    P<Rect>(r.a)->right = *P<u16>(*P<u32>(self->buttons[4] + 0x14) + 0x14) + P<Rect>(r.a)->left;
    P<Rect>(r.a)->bottom = *P<u16>(*P<u32>(self->buttons[4] + 0x14) + 0x16) + P<Rect>(r.a)->top;
    OffsetRect(r.a, 0x2cbu, 0x12eu);
    *P<Rect>(self->buttons[4] + 4) = *P<Rect>(r.a);
    CopyRect(r.a, P<Rect>(&self->screen));
    P<Rect>(r.a)->right = *P<u16>(*P<u32>(self->buttons[5] + 0x14) + 0x14) + P<Rect>(r.a)->left;
    P<Rect>(r.a)->bottom = *P<u16>(*P<u32>(self->buttons[5] + 0x14) + 0x16) + P<Rect>(r.a)->top;
    OffsetRect(r.a, 0xa9u, 0x15eu);
    *P<Rect>(self->buttons[5] + 4) = *P<Rect>(r.a);
    CopyRect(r.a, P<Rect>(&self->screen));
    P<Rect>(r.a)->right = *P<u16>(*P<u32>(self->buttons[6] + 0x14) + 0x14) + P<Rect>(r.a)->left;
    P<Rect>(r.a)->bottom = *P<u16>(*P<u32>(self->buttons[6] + 0x14) + 0x16) + P<Rect>(r.a)->top;
    OffsetRect(r.a, 0x21cu, 0xbu);
    *P<Rect>(self->buttons[6] + 4) = *P<Rect>(r.a);
    CopyRect(r.a, P<Rect>(&self->screen));
    P<Rect>(r.a)->right = *P<u16>(*P<u32>(self->buttons[7] + 0x14) + 0x14) + P<Rect>(r.a)->left;
    P<Rect>(r.a)->bottom = *P<u16>(*P<u32>(self->buttons[7] + 0x14) + 0x16) + P<Rect>(r.a)->top;
    OffsetRect(r.a, 0x16du, 0x1a0u);
    *P<Rect>(self->buttons[7] + 4) = *P<Rect>(r.a);
    SetRect(P<Rect>(&self->slot), 0x14bu, 0x1a3u, 0x1abu, 0x1fbu);
    OffsetRect(P<Rect>(&self->slot), self->screen.left, self->screen.top);
    CopyRect(P<Rect>(&self->gauge), P<Rect>(&self->screen));
    self->gauge.right = *P<u16>(self->gauge_pic + 0x14) + self->gauge.left;
    self->gauge.bottom = self->gauge.top + *P<u16>(self->gauge_pic + 0x16);
    OffsetRect(P<Rect>(&self->gauge), 0x14cu, 0xb0u);
    CopyRect(P<Rect>(&self->meter), P<Rect>(&self->screen));
    self->meter.right = *P<u16>(self->meter_pic + 0x14) + self->meter.left;
    self->meter.bottom = self->meter.top + *P<u16>(self->meter_pic + 0x16);
    OffsetRect(P<Rect>(&self->meter), 0x100u, 0xd2u);
    CopyRect(P<Rect>(&self->dial), P<Rect>(&self->screen));
    self->dial.right = self->dial.left + 300;
    self->dial.bottom = self->dial.top + 200;
    OffsetRect(P<Rect>(&self->dial), 0x199u, 0xb2u);
    SetRect(P<Rect>(&self->needle), 0x14u, -0xb, 0x2du, 0x3bu);
    OffsetRect(P<Rect>(&self->needle), self->dial.left, self->dial.top);
}
DECOMP_THISCALL(0x0042f8b0, BoardScreen_Layout);
#pragma intrinsic(abs)
