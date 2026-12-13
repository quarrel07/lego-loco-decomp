// obj07_00408aa0: object 7 of the game code, functions 00408aa0..00409db0; where it starts: stand-in (config/files.tsv)
#include "game/functions.h"

// 00408aa0: constructor of the screen class with vtable 004774D0: the window base
// (00425870), then its setup (00408b20).
P<u8> Screen4774d0_Construct(P<u8> self, u32 a, u32 b) {
    base_ctor(Window_Construct, self, a, b);
    *P<u32>(self) = 0x004774d0;
    Screen_MakeSprites2(self);
    return self;
}
DECOMP_CONSTRUCTOR(0x00408aa0, Screen4774d0_Construct);

// 00408b00: deleting destructor, destructor step 00408d10.
// DECOMP_COMPILER_MADE M_00408aa0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
P<u32> Obj_Delete_00408d10(P<u32> self, u32 flags) {
    Win4774d0_Destroy(self);
    if (flags & 1) crt_delete(self);
    return self;
}
DECOMP_THISCALL(0x00408b00, Obj_Delete_00408d10);
#pragma pack(1)
struct SpriteScreen2 {
    u8 _0[0xe8];
    u8 f_e8;
    u8 _e9[3];
    u32 f_ec, f_f0, f_f4, f_f8, f_fc;
    s32 f_100;
    u32 f_104, f_108;
    u8 f_10c;
    u8 _10d[3];
    u32 f_110;
    u8 f_114;
    u8 _115[3];
    u32 f_118, f_11c;
    u8 f_120;
    u8 _121[0x1b0 - 0x121];
    u32 f_1b0, f_1b4;
    u8 f_1b8;
    u8 _1b9[0x21c - 0x1b9];
    u8 f_21c;
    u8 _21d[3];
    u32 sprite[5];      // +220
    u8 _234[8];
    u32 sprites[9];     // +23C
};
#pragma pack()
void Screen_MakeSprites2(P<SpriteScreen2> self) {
    self->f_1b4 = 0;
    self->f_21c = 0;
    self->f_ec = 0;
    self->f_f0 = 0;
    self->f_f4 = 0;
    self->f_100 = 0x10;
    self->f_104 = 0;
    self->f_10c = 0;
    self->f_e8 = 0;
    self->f_110 = 0;
    self->f_f8 = 0;
    self->f_fc = 0;
    self->f_108 = 0;
    self->f_1b8 = 0;
    self->f_118 = 0;
    self->f_11c = 0;
    self->f_114 = 0;
    self->f_1b0 = 3;
    self->sprite[0] = new_object(0x24, Ctor_47851c, 0x42au);
    self->sprite[1] = new_object(0x24, Ctor_47851c, 0x42cu);
    self->sprite[2] = new_object(0x24, Ctor_47851c, 0x429u);
    self->sprite[3] = new_object(0x24, Ctor_47851c, 0x42bu);
    self->sprite[4] = new_object(0x24, Ctor_47851c, 0x42fu);
    self->f_120 = 0;
    for (s32 i = 0; i < 9; i++) {
        self->sprites[i] = new_object(0x24, Ctor_47851c, i + 0x43a);
    }
}
DECOMP_THISCALL(0x00408b20, Screen_MakeSprites2);

// 00408d10: the window's destructor step. The loops have the form of the +0F0h loop in 0040a3d0.
// Under plain /O2 this source differs: the last node pointer stays in a register instead of being read again.
struct WinNode {  // a node of the window's lists: next, -, an owned block
    u32 next;
    u32 pad4;
    u32 data;
};
struct Win4774d0 {
    u32 vtbl;
    u8 pad0[0xec - 4];
    P<WinNode> listA;  // +ECh
    P<WinNode> listB;  // +F0h
    u8 pad1[0x21c - 0xf4];
    u8 loaded;  // +21Ch
    u8 pad2[3];
    u32 imgA, imgB, objC, imgD, imgE;
    u32 objF;
    u32 pad238;
    u32 images[9];
};
#pragma optimize("w", on)
// DECOMP_PLAIN
void Win4774d0_Destroy(P<Win4774d0> self) {
    *P<u32>(self) = 0x004774d0;
    u32 next;
    P<Win4774d0> me = self;  // self as a plain pointer (DECOMP_PLAIN leaves a destructor's object alone)
    P<Win4774d0> win = me;  // a second name: the next links are read through it
    P<Win4774d0> holder;
    while (me->listA != 0) {
        next = win->listA->next;
        if (me->listA->data != 0) crt_delete(me->listA->data);
        crt_delete(me->listA);
        me->listA = next;
    }
    if ((s32)(u32)me->listB == -1) me->listB = 0u;
    holder = me;
    while (holder->listB != 0) {
        next = me->listB->next;
        crt_delete(win->listB->data != 0 ? ((crt_delete(win->listB->data), 0u), (u32)me->listB)
                                                  : (u32)holder->listB);
        holder->listB = next;
    }
    if (self->loaded != 0) {
        Holder_Release(self->imgA);
        Holder_Release(self->imgB);
        Holder_Release(self->objC);
        Holder_Release(self->imgD);
        Holder_Release(self->imgE);
        call_virtual(self->objF, 8);
        self->objF = 0;
        P<u32> img = P<u32>(&self->images[0]);
        s32 n = 9;
        do {
            Holder_Release(*img);
            img = img + 1;
        } while (--n != 0);
        self->loaded = 0;
    }
    u32 handler = Obj_GetSlot(0x004855e8u, 0x5015u);
    if (handler != 0) Obj_Unuse(handler);
    if (self->objC != 0) call_virtual(self->objC, 0, 1u);
    self->objC = 0;
    if (self->imgB != 0) call_virtual(self->imgB, 0, 1u);
    self->imgB = 0;
    if (self->imgD != 0) call_virtual(self->imgD, 0, 1u);
    self->imgD = 0;
    if (self->imgA != 0) call_virtual(self->imgA, 0, 1u);
    self->imgA = 0;
    if (self->imgE != 0) call_virtual(self->imgE, 0, 1u);
    self->imgE = 0;
    P<u32> img = P<u32>(&self->images[0]);
    s32 n = 9;
    do {
        if (*img != 0) call_virtual(*img, 0, 1u);
        *img = 0;
        img = img + 1;
    } while (--n != 0);
    base_dtor(Obj477c30_Release, self);
}
DECOMP_DESTRUCTOR(0x00408d10, Win4774d0_Destroy);
#pragma optimize("", on)

// 00408f00: creates the window over the whole desktop with icon 65h (stored at 1B4h); true on success.
bool Window_CreateFullDesktop2(P<u8> self, u32 arg) {
    StackBuf r(16);
    u32 desktop = (u32)GetDesktopWindow();
    GetClientRect(desktop, r.a);
    u32 icon = (u32)LoadIconA(*P<u32>(self + 4), 0x65u);
    *P<u32>(self + 0x1b4) = icon;
    P<s32> rc(r.a);
    u32 left = rc[0], top = rc[1];
    u8 ok = (u8)WinObject_Create(self, 0u, arg, left, top, rc[2] - left, rc[3] - top, 0u, icon, 0u, 0x41000000u, 0u);
    return ok != 0 ? true : false;
}
DECOMP_THISCALL(0x00408f00, Window_CreateFullDesktop2);

struct DlgImage {
    u8 pad_0[0x14];
    u16 w;  // +14h
    u16 h;  // +16h
};
struct DlgPart {  // a button or picture of the dialog
    u32 vtable;
    Rect rect;  // +4
    P<DlgImage> image;  // +14h
};
struct Dialog408 {
    u8 pad_0[0xd4];
    Rect client;  // +D4h
    u8 pad_e4[0x1bc - 0xe4];
    Rect screen;  // +1BCh
    Rect inner;  // +1CCh
    Rect side;  // +1DCh
    Rect top_part;  // +1ECh
    Rect second;  // +1FCh
    Rect text;  // +20Ch
    u8 shown;  // +21Ch
    u8 pad_21d[3];
    P<DlgPart> part_220;
    P<DlgPart> part_224;
    P<DlgPart> part_228;
    P<DlgPart> part_22c;
    P<DlgPart> part_230;
    P<DlgImage> back;  // +234h
};

// 00408f70: lays out the dialog's parts (rects from the client area, the side panel and each part's image size).
// The last four stores are written text.left, right, top, bottom: the rotation then gives the original's ecx/edx/edx/eax.
// DECOMP_PLAIN
// DECOMP_PLAIN
// DECOMP_PLAIN
void Dialog_Layout(P<Dialog408> self)
{
  Win18_UpdateClient(self);
  if (self->shown == 0)
  {
    return;
  }
  StackBuf box(16);
  self->screen.left = 0;
  self->screen.right = 800;
  self->screen.top = 0;
  self->screen.bottom = 600;
  Rect_CenterIn(P<Rect>(&self->client), P<Rect>(&self->screen));
  *P<Rect>(box.a) = self->client;
  self->inner.left = 0;
  self->inner.right = self->back->w;
  self->inner.top = 0;
  self->inner.bottom = self->back->h;
  Rect_CenterIn(P<Rect>(&self->inner), box.a);
  self->inner = *P<Rect>(box.a);
  self->top_part.left = self->screen.left + 0x1b;
  self->top_part.right = self->top_part.left + 0x1ee;
  self->top_part.top = self->screen.top + 0x27;
  self->second.left = self->top_part.left - 2;
  P<DlgPart> part = self->part_230;
  self->top_part.bottom = self->top_part.top + 0x173;
  self->second.right = part->image->w + self->second.left;
  self->second.top = self->top_part.bottom + 0xf;
  self->second.bottom = part->image->h + self->second.top;
  part->rect = self->second;
  self->side.left = self->top_part.right + 0x11;
  self->side.right = self->screen.right - 0x18;
  self->side.top = self->top_part.top;
  self->side.bottom = self->top_part.bottom - 0x1e;
  P<Rect>(box.a)->top = self->side.bottom + 0x6b;
  part = self->part_224;
  P<Rect>(box.a)->bottom = part->image->h + P<Rect>(box.a)->top;
  P<Rect>(box.a)->right = self->side.right - 0x28;
  P<Rect>(box.a)->left = P<Rect>(box.a)->right - part->image->w;
  part->rect = *P<Rect>(box.a);
  P<Rect>(box.a)->top = self->part_224->rect.top + 1;
  part = self->part_220;
  P<Rect>(box.a)->bottom = part->image->h + P<Rect>(box.a)->top;
  P<Rect>(box.a)->right = self->part_224->rect.left;
  P<Rect>(box.a)->left = P<Rect>(box.a)->right - part->image->w;
  part->rect = *P<Rect>(box.a);
  P<Rect>(box.a)->left = self->side.left + 0xd;
  part = self->part_228;
  P<Rect>(box.a)->right = part->image->w + P<Rect>(box.a)->left;
  P<Rect>(box.a)->top = self->side.bottom + 0xd;
  P<Rect>(box.a)->bottom = part->image->h + P<Rect>(box.a)->top;
  part->rect = *P<Rect>(box.a);
  P<Rect>(box.a)->left = P<Rect>(box.a)->right + 7;
  part = self->part_22c;
  P<Rect>(box.a)->right = part->image->w + P<Rect>(box.a)->left;
  P<Rect>(box.a)->bottom = part->image->h + P<Rect>(box.a)->top;
  part->rect = *P<Rect>(box.a);
  part = self->part_22c;
  self->text.left = part->rect.right + 10;
  self->text.right = self->side.right;
  self->text.top = part->rect.top;
  self->text.bottom = part->rect.bottom;
}
DECOMP_THISCALL(0x00408f70, Dialog_Layout);

struct SetupScreen {
    u8 pad000[0x8];
    u32 hwnd;  // 8
    u8 pad00c[0xc8];
    Rect frame_rect;  // D4
    u8 pad0e4[0x8];
    u32 list_ec;  // EC
    u32 list_f0;  // F0
    u8 pad0f4[0xc4];
    u8 ready;  // 1B8
    u8 pad1b9[0x13];
    Rect board_rect;  // 1CC
    u8 pad1dc[0x48];
    u32 c224;  // 224
    u32 c228;  // 228
    u32 c22c;  // 22C
    u8 pad230[0x8];
    u32 board;  // 238
};
// 00409280: sets up the screen: 0042b050 on the object at 238h with the rectangles at D4h and 1CCh (by value) and the global 4FD3C4 (the argument is unused); 00409360; clears three resources (00454c30(0, 0) at 224h, 228h, 22Ch); 004094b0 with the list at F0h (or the one at ECh when the flag at +8 of the 4FD3A8 object is set); 00409980; 1B8h = 1; redraw.
void Screen_Setup(P<SetupScreen> self, u32) {
    Image_Draw(self->board, *P<Rect>(&self->frame_rect), G<u32>(0x004fd3c4), *P<Rect>(&self->board_rect), 1u);
    View409_Refresh(self);
    Strip_DrawFrame(self->c224, 0u, 0u);
    Strip_DrawFrame(self->c228, 0u, 0u);
    Strip_DrawFrame(self->c22c, 0u, 0u);
    if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) ScrollText_DrawList(self, self->list_ec);
    else ScrollText_DrawList(self, self->list_f0);
    SlotScreen_Layout(self);
    self->ready = 1;
    DragWin_Redraw(self, self->hwnd, 0u, 0u, 0u);
}
DECOMP_THISCALL(0x00409280, Screen_Setup);


// DECOMP_NAME CopyRect = 0x00477354;   // import table slots
// DECOMP_NAME OffsetRect = 0x00477374;

struct View409 {
    u8 pad0[0xd4];
    u32 offX, offY;     // +D4h, +D8h
    u8 pad0dc[0x120 - 0xdc];
    u8 text[0x80];      // +120h
    u8 pad1a0[0x1cc - 0x1a0];
    u32 srcX, srcY;     // +1CCh, +1D0h
    u8 pad1d4[0x21c - 0x1d4];
    u8 hasBackdrop;     // +21Ch
    u8 pad21d[3];
    P<u32> area;        // +220h: the object whose rectangle is at +4
    u8 pad224[0x238 - 0x224];
    u32 backdrop;       // +238h
};
struct Game409 { u8 pad0[4]; u8 f4; u8 pad5[0x7c8 - 5]; u8 f7c8; };
struct Net409 { u8 pad0[8]; u8 f8; };

// 00409360: puts the label text (string 71h, 70h or 6Fh) in the view's text (+120h) and
// redraws (00409770); with an active game state it first clears the area (00454c30), else it
// draws the backdrop piece (0042b050) when there is one.
void View409_Refresh(P<View409> self) {
    if (P<Game409>(G<u32>(0x004fd3ac))->f7c8 == 0 || P<Game409>(G<u32>(0x004fd3ac))->f4 == 0) {
        StackBuf rc(16);
        StackBuf dst(16);
        StackBuf srcr(16);
        *P<Rect>(rc.a) = *P<Rect>((u32)self->area + 4);
        if (self->hasBackdrop != 0) {
            CopyRect(dst.a, rc.a);
            CopyRect(srcr.a, rc.a);
            OffsetRect(dst.a, self->offX, self->offY);
            OffsetRect(srcr.a, self->srcX, self->srcY);
            Image_Draw(self->backdrop, *P<Rect>(dst.a), G<u32>(0x004fd3c4), *P<Rect>(srcr.a), 1u);
        }
        if (P<Net409>(G<u32>(0x004fd3a8))->f8 != 0)
            Obj_LoadString(0x004855e8u, 0x70u, self->text, 0x80u);
        else
            Obj_LoadString(0x004855e8u, 0x6fu, self->text, 0x80u);
    } else {
        Strip_DrawFrame(self->area, 0u, 0u);
        Obj_LoadString(0x004855e8u, 0x71u, self->text, 0x80u);
    }
    Text_Draw(self);
}
DECOMP_THISCALL(0x00409360, View409_Refresh);
#pragma pack(1)
struct ScrollTextList {
    u32 vtbl;
    u32 _4;
    u32 hwnd;                 // +8
    u8 _c[0xd4 - 0xc];
    s32 x;                    // +D4
    s32 y;                    // +D8
    u8 _dc[0xf4 - 0xdc];
    s32 selected;             // +F4
    u8 _f8[0x100 - 0xf8];
    s32 line_height;          // +100
    s32 line_count;           // +104
    u32 lines;                // +108
    u8 _10c[0x114 - 0x10c];
    u8 scrolling;             // +114
    u8 _115[7];
    u32 timer;                // +11C
    char text[0x80];          // +120
    Rect text_rect;           // +1A0
    s32 dir;                  // +1B0: 0 left, 1 right, 2 up, 3 down
    u8 _1b4[0x1cc - 0x1b4];
    s32 board_x;              // +1CC
    s32 board_y;              // +1D0
    u8 _1d4[0x1dc - 0x1d4];
    Rect list_box;            // +1DC
    u8 _1ec[0x1fc - 0x1ec];
    Rect view;                // +1FC
    u8 _20c[0x21c - 0x20c];
    u8 has_backdrop;          // +21C
    u8 _21d[0x230 - 0x21d];
    u32 button;               // +230
    u32 _234;
    u32 board;                // +238
};
#pragma pack()
struct BoxRect {
    s32 left, top, right, bottom;
    BoxRect(s32 l, s32 t, s32 r, s32 b) { right = r; left = l; top = t; bottom = b; }
};
// 004094b0: draws the list `lines` (linked: next at +0, text at +8; -1 for none) into the box at
// +1DCh: restores the backdrop (0042b050), draws the heading 0047E2C8 and the lines (the selected
// one, +F4h, in red) until the box is full, or string 7Fh when there are none; keeps the count
// (+104h) and the line height (+100h). Takes one stack argument.
void ScrollText_DrawList(P<ScrollTextList> self, P<u32> lines) {
    StackBuf none(0x200);
    StackBuf src(0x10);
    StackBuf dst(0x10);
    StackBuf area(0x10);
    u32 old_bk;
    u32 old_color;
    u32 old_mode;
    u32 old_font;
    s32 height;
    StackBuf box(0x10);
    s32 count;
    self->lines = lines;
    *P<Rect>(area.a) = self->list_box;
    P<Rect> list_box = P<Rect>(&self->list_box);
    if (self->has_backdrop != 0) {
        CopyRect(dst.a, area.a);
        CopyRect(src.a, area.a);
        OffsetRect(dst.a, self->x, self->y);
        OffsetRect(src.a, self->board_x, self->board_y);
        Image_Draw(self->board, *P<Rect>(dst.a), G<u32>(0x004fd3c4), *P<Rect>(src.a), 1u);
    }
    u32 dc = Wait_Surface(self, self->hwnd);
    old_mode = (u32)SetBkMode(dc, 1u);
    old_bk = (u32)SetBkColor(dc, 0x2525dcu);
    old_color = (u32)SetTextColor(dc, 0xff5c00u);
    old_font = (u32)SelectObject(dc, G<u32>(0x004855f0));
    self->line_count = 0;
    *P<Rect>(box.a) = self->list_box;
    height = (u32)DrawTextA(dc, 0x0047e2c8u, -1, box.a, 0x420u);
    *P<BoxRect>(box.a) = BoxRect(list_box->left + 0xc, list_box->top + 0xc, list_box->right - 0xc, list_box->bottom - 0xc);
    count = 0;
    if (lines != 0xffffffff) {
        for (count = 0; lines != 0; count++) {
            if (count == self->selected) SetTextColor(dc, 0x2525dcu);
            else SetTextColor(dc, 0xff5c00u);
            DrawTextA(dc, lines[2], -1, box.a, 0x20u);
            P<Rect>(box.a)->top = P<Rect>(box.a)->top + (height + 4);
            P<Rect>(box.a)->bottom = P<Rect>(box.a)->top + (height + 4);
            if (P<Rect>(box.a)->bottom > self->list_box.bottom) break;
            lines = *lines;
        }
        self->line_count = count;
    }
    if (count == 0) {
        SetBkMode(dc, 1u);
        u32 nv = 0x004855e8u;
        Obj_LoadString(nv, 0x7fu, none.a, 0x200u);
        DrawTextA(dc, none.a, -1, box.a, 0x25u);
    }
    SetBkMode(dc, old_mode);
    SetBkColor(dc, old_bk);
    SetTextColor(dc, old_color);
    SelectObject(dc, old_font);
    self->line_height = height + 4;
    DragWin_Redraw(self, self->hwnd, dc, (u8)1, 0u);
}
DECOMP_THISCALL(0x004094b0, ScrollText_DrawList);

struct TextWin {
    u8 pad0[8];
    u32 hwnd;
    u8 pad1[0xd4 - 0xc];
    s32 ofsX, ofsY;
    u8 pad2[0x114 - 0xdc];
    u8 f114;
    u8 pad3[0x120 - 0x115];
    u8 text[0x80];
    Rect box;
    s32 side;
    u8 pad5[0x1cc - 0x1b4];
    s32 srcX, srcY;
    u8 pad6[0x1fc - 0x1d4];
    Rect frame;
    u8 pad7[0x21c - 0x20c];
    u8 f21c;
    u8 pad8[0x238 - 0x21d];
    u32 pic;
};

// 00409770: draws the caption text into its frame (a picture blit first when +21Ch is set), then
// moves the text box to the frame's side given by +1B0h.
void Text_Draw(P<TextWin> self) {
    StackBuf rSrc(16), rDst(16), rCopy(16);
    self->f114 = 1;
    *P<Rect>(rCopy.a) = self->frame;
    if (self->f21c != 0) {
        CopyRect(rDst.a, rCopy.a);
        CopyRect(rSrc.a, rCopy.a);
        OffsetRect(rDst.a, self->ofsX, self->ofsY);
        OffsetRect(rSrc.a, self->srcX, self->srcY);
        Image_Draw(self->pic, *P<Rect>(rDst.a), G<u32>(0x004fd3c4), *P<Rect>(rSrc.a), 1u);
    }
    u32 dc = Wait_Surface(self, self->hwnd);
    u32 old = (u32)SelectObject(dc, G<u32>(0x004855fc));
    self->box = self->frame;
    s32 h = (u32)DrawTextA(dc, (u32)self + 0x120, 0xffffffffu, (u32)self + 0x1a0, 0x420u);
    SelectObject(dc, old);
    DragWin_Redraw(self, self->hwnd, dc, 1u, 0u);
    self->box.bottom = h - 4 + self->box.top;
    Rect_CenterIn((u32)self + 0x1fc, (u32)self + 0x1a0);
    switch (self->side) {
    case 0: OffsetRect((u32)self + 0x1a0, self->frame.right - self->box.left, 0u); break;
    case 1: OffsetRect((u32)self + 0x1a0, self->frame.left - self->box.right, 0u); break;
    case 2: OffsetRect((u32)self + 0x1a0, 0u, self->frame.bottom - self->box.top); break;
    default: OffsetRect((u32)self + 0x1a0, 0u, self->frame.top - self->box.bottom); break;
    }
}
DECOMP_THISCALL(0x00409770, Text_Draw);

// ---- Small ones, 00409970 and up ----

// 00409970: forwards to 00409980.
void Fwd_00409980(P<u32> self) { SlotScreen_Layout(self); }
DECOMP_THISCALL(0x00409970, Fwd_00409980);

// STAND-IN FUNCTION StandIn_00409980_fold: INFERRED, made up (INFERRED.md, "Functions that the linker merged"). LINK keeps one of
// several identical functions, and which one depends on the size, the number of references and the place of every
// function in the link, dropped ones included. One of a set of 12 dropped functions.
// Known: nothing but the set's result. This one: 16 bytes with 1 reference to a variable, in front of 00409980.
// context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_00409980_fold(u32 *p) { G<u32>(0x004fd378) = 0; }
// end of context only
// 00409980 SlotScreen_Layout (no stand-in). The forms it needs: the cell's
// right edge computed from self->bounds.left (not cell.left: that kept cell.left's stored value in a register
// into the inner loop's first copy), one shared n++ after the used/empty arms, the cell's four stores written
// top, left, bottom, right, and `s32 row = 0;` declared before `s32 n = 0;` (their zero stores' order).
struct SaveSlot {  // one saved-game entry (4Ch bytes) in the game object's list at +518h
    u32 used;  // +0
    u8 pad4;
    char name[0x4c - 5];  // +5
};
struct SlotGame {  // the game object at 4FD3ACh: the slot list and its grid size
    u8 pad0[8];
    s32 count;  // +8
    s32 cols;  // +Ch
    s32 rows;  // +10h
    u8 pad1[0x518 - 0x14];
    SaveSlot slots[16];  // +518h
};
struct SlotScreen {  // the slot screen's fields used when its grid is drawn
    u8 pad0[8];
    u32 hwnd;  // +8
    u8 pad1[0xd4 - 0xc];
    s32 origin_x;  // +D4h
    s32 origin_y;  // +D8h
    u8 pad2[0x1cc - 0xdc];
    s32 screen_x;  // +1CCh
    s32 screen_y;  // +1D0h
    u8 pad3[0x1ec - 0x1d4];
    Rect bounds;  // +1ECh
    u8 pad4[0x21c - 0x1fc];
    u8 copy_back;  // +21Ch
    u8 pad5[0x238 - 0x21d];
    u32 surface;  // +238h
    u32 cells[4][3];  // +23Ch: a button object per grid cell
};

// 00409980: lays out the slot grid: one cell rectangle per button (A4h x 7Bh, stepped A5h x 7Ch),
// each button's state from its slot (0 none, 1 empty, 2 used), and a used slot's name drawn in it.
void SlotScreen_Layout(P<SlotScreen> self) {
    Rect cell;
    StackBuf area(16);
    StackBuf src(16);
    StackBuf dst(16);
    cell.top = self->bounds.top;
    cell.left = self->bounds.left;
    cell.bottom = self->bounds.top + 0x7b;
    cell.right = self->bounds.left + 0xa4;
    *P<Rect>(area.a) = self->bounds;
    if (self->copy_back != 0) {
        CopyRect(dst.a, area.a);
        CopyRect(src.a, area.a);
        OffsetRect(dst.a, self->origin_x, self->origin_y);
        OffsetRect(src.a, self->screen_x, self->screen_y);
        Image_Draw(self->surface, *P<Rect>(dst.a), G<u32>(0x004fd3c4), *P<Rect>(src.a), 1u);
    }
    s32 row = 0;
    s32 n = 0;
    for (; row < P<SlotGame>(G<u32>(0x004fd3ac))->rows; row++) {
        for (s32 col = 0; col < P<SlotGame>(G<u32>(0x004fd3ac))->cols; col++) {
            *P<Rect>(self->cells[row][col] + 4) = cell;
            if (n < P<SlotGame>(G<u32>(0x004fd3ac))->count) {
                if (P<SlotGame>(G<u32>(0x004fd3ac))->slots[n].used != 0) {
                    Strip_DrawFrame(self->cells[row][col], 2, 0);
                    u32 dc = Wait_Surface(self, self->hwnd);
                    u32 oldMode = (u32)SetBkMode(dc, 1);
                    u32 oldColor = (u32)SetTextColor(dc, 0);
                    u32 oldFont = (u32)SelectObject(dc, G<u32>(0x004855f4));
                    DrawTextA(dc, P<char>(P<SlotGame>(G<u32>(0x004fd3ac))->slots[n].name), -1, P<Rect>(&cell), 0x25);
                    SelectObject(dc, oldFont);
                    SetBkMode(dc, oldMode);
                    SetTextColor(dc, oldColor);
                    DragWin_Redraw(self, self->hwnd, dc, (u8)1, 0u);
                } else {
                    Strip_DrawFrame(self->cells[row][col], 1, 0);
                }
                n++;
            } else {
                Strip_DrawFrame(self->cells[row][col], 0, 0);
            }
            OffsetRect(P<Rect>(&cell), 0xa5, 0);
        }
        OffsetRect(P<Rect>(&cell), 0, 0x7c);
        cell.left = self->bounds.left;
        cell.right = self->bounds.left + 0xa4;
    }
}
DECOMP_THISCALL(0x00409980, SlotScreen_Layout);

// 00409c60: opens the screen: the first time (+21Ch clear) fetches record 439h from the table
// 004855E8 (kept at +234h, its virtual 4 result at +238h) and initializes the 14 button objects
// (+220h..+230h and nine from +23Ch, 00454bf0), then calls virtual 1Ch, resets its state, starts
// the game's session (0043d2b0 / 0043d130 / 00409e70 or 0040a150 by the byte at +8 of 004FD3A8),
// 004259c0, takes the focus, starts the timers 50h (50 ms) and 52h (75 ms) (ids at +118h,
// +11Ch), opens record 5015h (00448d60) and sets the mode at +1B0h to 2.
struct ScreenOpen {
    u32 vtbl;
    u8 pad0[0x8 - 4];
    u32 hwnd;
    u8 pad1[0xe8 - 0xc];
    u8 fe8;
    u8 pad2[0x108 - 0xe9];
    u32 f108;
    u8 f10c;
    u8 pad3[0x118 - 0x10d];
    u32 timerA;
    u32 timerB;
    u8 pad4[0x1b0 - 0x120];
    u32 mode;
    u8 pad5[0x1b8 - 0x1b4];
    u8 f1b8;
    u8 pad6[0x21c - 0x1b9];
    u8 inited;
    u8 pad7[0x220 - 0x21d];
    u32 btn[5];
    u32 rec;
    u32 recResult;
    u32 more[9];
};
void Screen_Open(P<ScreenOpen> self) {
    if (self->inited == 0) {
        P<u32> rec = Text_GetByPointer(0x004855e8u, 0x439u);
        self->rec = rec;
        self->recResult = call_virtual(rec, 4, 0u, 0u);
        Holder_Acquire(self->btn[0]);
        Holder_Acquire(self->btn[1]);
        Holder_Acquire(self->btn[2]);
        Holder_Acquire(self->btn[3]);
        Holder_Acquire(self->btn[4]);
        P<u32> p = (u32)self + 0x23c;
        s32 n = 9;
        do {
            Holder_Acquire(*p);
            p = p + 1;
            n--;
        } while (n != 0);
        self->inited = 1;
    }
    call_virtual(self, 0x1c);
    self->f1b8 = 0;
    self->f108 = 0;
    self->fe8 = 1;
    Obj_SetState(G<u32>(0x004fd3ac), 0u);
    self->f10c = 0;
    if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) {
        Board_Reset(G<u32>(0x004fd3ac), 0u);
        NameList_Load(self, 1u);
    } else {
        ListScreen_PostClose(self);
    }
    Window_BeginModal(self);
    SetFocus(self->hwnd);
    self->timerA = (u32)SetTimer(self->hwnd, 0x50u, 0x32u, 0u);
    self->timerB = (u32)SetTimer(self->hwnd, 0x52u, 0x4bu, 0u);
    u32 r = Obj_GetSlot(0x004855e8u, 0x5015u);
    if (r != 0) Sound_Load(r);
    self->mode = 2;
}
DECOMP_THISCALL(0x00409c60, Screen_Open);

// 00409db0: tears down the screen: clears the flags at E8h, 114h and 10Ch, calls 00425990, clears 108h; when 21Ch is set releases the resources at 220h..230h, the object at 234h (virtual slot 8) and the nine at 23Ch (00454bc0), clears 21Ch; kills the two timers (118h and 11Ch).
void Screen_Teardown(P<u8> self) {
    self[0xe8] = 0;
    self[0x114] = 0;
    self[0x10c] = 0;
    Window_HideAndStopTimer(self);
    u8 built = self[0x21c];
    *P<u32>(self + 0x108) = 0;
    if (built != 0) {
        P<u32> r = self;
        Holder_Release(r[0x220 / 4]);
        Holder_Release(r[0x224 / 4]);
        Holder_Release(r[0x228 / 4]);
        Holder_Release(r[0x22c / 4]);
        Holder_Release(r[0x230 / 4]);
        call_virtual(r[0x234 / 4], 0x08);
        r[0x234 / 4] = 0;
        for (int i = 0; i < 9; i++) Holder_Release(r[0x23c / 4 + i]);
        self[0x21c] = 0;
    }
    KillTimer(*P<u32>(self + 8), *P<u32>(self + 0x118));
    KillTimer(*P<u32>(self + 8), *P<u32>(self + 0x11c));
}
DECOMP_THISCALL(0x00409db0, Screen_Teardown);
#pragma optimize("w", on)
