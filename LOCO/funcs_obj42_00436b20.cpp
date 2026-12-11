// obj42_00436b20: object 42 of the game code, functions 00436b20..00438590; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

struct Obj478130 {
    u32 vtbl;
    u8 pad4[0x120 - 4];
    u8 b120;  // +120h
    u8 pad121[3];
    u32 d124;  // +124h
    u32 d128;  // +128h
    u8 pad12c[0x16c - 0x12c];
    u8 b16c, b16d;  // +16Ch
    u8 pad16e[0x190 - 0x16e];
    s32 d190;  // +190h
    u8 pad194[0x1a0 - 0x194];
    s16 w1a0;  // +1A0h
    u8 pad1a2[0x1b8 - 0x1a2];
    u32 d1b8;  // +1B8h
    u8 b1bc;  // +1BCh
    u8 pad1bd[3];
    u32 d1c0;  // +1C0h
};

// 00436b20: constructor (vtable 00478130): runs the base constructor (00413ab0),
// then clears the state fields and sets +190h and +1A0h to -1. Returns `this`. A -1 store
// written among the zero stores keeps -1 in its own register (ECX).
static P<Obj478130> Ctor_478130(P<Obj478130> self, u32 a, u32 b) {
    base_ctor(0x00413ab0, self, a, b);
    *P<u32>(self) = 0x00478130;
    self->w1a0 = -1;
    self->d128 = 0;
    self->d190 = -1;
    self->b16c = 0;
    self->b16d = 0;
    self->d1b8 = 0;
    self->d124 = 0;
    self->b120 = 0;
    self->b1bc = 0;
    self->d1c0 = 0;
    return self;
}
DECOMP_CONSTRUCTOR(0x00436b20, Ctor_478130);

// 00436b90: scalar deleting destructor.
// DECOMP_COMPILER_MADE M_00436b20: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Delete_Via00436bb0(P<u32> self, u8 flags) {
    call_this(0x00436bb0, self);
    if ((flags & 1) != 0) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00436b90, Delete_Via00436bb0);

// 00436bb0: destructor of the class with vtable 00478130: when the flag at +16Ch is set,
// releases the four interface objects at +170h, +178h, +188h and +180h (virtual slot 8
// of each) and clears them and the flag; then its base class (00413b70).
static void Obj478130_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00478130;
    if (*P<u8>(self + 0x16c) != 0) {
        call_virtual(*P<u32>(self + 0x170), 0x08);
        u32 b = *P<u32>(self + 0x178);
        *P<u32>(self + 0x170) = 0;
        call_virtual(b, 0x08);
        u32 c = *P<u32>(self + 0x188);
        *P<u32>(self + 0x178) = 0;
        call_virtual(c, 0x08);
        u32 d = *P<u32>(self + 0x180);
        *P<u32>(self + 0x188) = 0;
        call_virtual(d, 0x08);
        *P<u32>(self + 0x180) = 0;
        *P<u8>(self + 0x16c) = 0;
    }
    base_dtor(0x00413b70, self);
}
DECOMP_DESTRUCTOR(0x00436bb0, Obj478130_Destroy);

// 00436c50: creates the window (parent `parent`) with the 478130 class: loads icon 65h
// (stored at +128h), 00437670, then sizes it to the image at +188h placed by 00425a50 in
// the desktop rectangle (004851D8 by 00485214); releases the four interface objects
// first (as in 00436bb0). True when 00413de0 succeeds.
static bool Obj478130_Create(P<u8> self, u32 parent) {
    u32 icon = call_import(0x0047736c, *P<u32>(self + 4), 0x65u);
    *P<u32>(self + 0x128) = icon;
    call_this(0x00437670, self);
    StackBuf fixed(16);
    StackBuf desk(16);
    P<s32> f(fixed.a);
    P<s32> d(desk.a);
    f[0] = 0;
    f[2] = *P<u16>(*P<u32>(self + 0x188) + 0x14);
    f[1] = 0;
    f[3] = *P<u16>(*P<u32>(self + 0x188) + 0x16);
    call_import(0x00477350, desk.a);
    d[2] = G<u32>(0x004851d8);
    d[3] = G<u32>(0x00485214);
    if (*P<u8>(self + 0x16c) != 0) {
        call_virtual(*P<u32>(self + 0x170), 0x08);
        u32 b = *P<u32>(self + 0x178);
        *P<u32>(self + 0x170) = 0;
        call_virtual(b, 0x08);
        u32 c = *P<u32>(self + 0x188);
        *P<u32>(self + 0x178) = 0;
        call_virtual(c, 0x08);
        u32 e = *P<u32>(self + 0x180);
        *P<u32>(self + 0x188) = 0;
        call_virtual(e, 0x08);
        *P<u32>(self + 0x180) = 0;
        *P<u8>(self + 0x16c) = 0;
    }
    rt_call(0x00425a50, desk.a, fixed.a);
    return call_this<u8>(0x00413de0, self, 0u, parent, f[0], f[1], f[2] - f[0], f[3] - f[1], 0u, *P<u32>(self + 0x128), 0u, 0x86000000u, 0u, 0u) != 0 ? true : false;
}
DECOMP_THISCALL(0x00436c50, Obj478130_Create);

// 00436d60: while the dialog is open (+1BCh) and its mode (+124h) is not 3, 4, 8 or 10, moves the
// follower sprite (+1C0h; made through 00423c50 with sprite 2C0Dh when missing) next to the dialog's
// position (+0DCh, +0E0h, plus 50; relative to the main window and the view offset when 00485210 is
// set), keeps its old area at +1C4h and redraws the union of both areas inside the view (004AAD14).
struct FollowSprite {
    u32 vtable;
    u32 f4;
    Rect area;  // +8
};
struct FollowDialog {
    u8 pad0[0xdc];
    s32 x;  // +0DCh
    s32 y;  // +0E0h
    u8 pad1[0x124 - 0xe4];
    s32 mode;  // +124h
    u8 pad2[0x1bc - 0x128];
    u8 open;  // +1BCh
    u8 pad3[3];
    P<FollowSprite> follower;  // +1C0h
    Rect old;  // +1C4h
};
// Rect g_004aad14_Rect;
static void Dialog_UpdateFollower(P<FollowDialog> self) {
    StackBuf shown(0x10);
    StackBuf window(0x10);
    StackBuf both(0x10);
    if (self->open == 0) return;
    s32 mode = self->mode;
    if (mode == 3 || mode == 4 || mode == 8 || mode == 10) return;
    call_import(0x0047737c, *P<u32>(G<u32>(0x004aa4a0) + 8), window.a);
    s32 x;
    s32 y;
    if (G<u8>(0x00485210) != 0) {
        x = self->x - P<Rect>(window.a)->left + G<s32>(0x004aad24) + 0x32;
        y = self->y - P<Rect>(window.a)->top + G<s32>(0x004aad28) + 0x32;
    } else {
        x = self->x + 0x32;
        y = self->y + 0x32;
    }
    if (self->follower != 0) {
        call_import(0x00477354, P<Rect>(&self->old), P<Rect>(&self->follower->area));
        call_virtual(self->follower, 4);
        call_virtual(self->follower, 0xc, x, y);
    } else {
        self->follower = call_this(0x00423c50, 0x004fd220u, 0x2c0du, 0u, x, y);
    }
    call_import(0x004772a4, both.a, P<Rect>(&self->follower->area), P<Rect>(&self->old));
    call_import(0x0047726c, shown.a, both.a, P<Rect>(&G<Rect>(0x004aad14)));
    call_this(0x00455840, 0x004aad08u, *P<Rect>(shown.a));
    call_this(0x00456150, 0x004aad08u, (u8)0);
}
DECOMP_THISCALL(0x00436d60, Dialog_UpdateFollower);

struct DlgWin {
    u8 pad000[0x8];
    u32 hwnd;  // 8
    u8 pad00c[0x110];
    u32 extra;  // 11C
    u8 pad120[0x4];
    u32 mode;  // 124
    u8 pad128[0x45];
    u8 marked;  // 16D
    u8 pad16e[0x2e];
    u32 timer;  // 19C
    u8 pad1a0[0x1c];
    u8 open;  // 1BC
};
// 00436ec0: opens the dialog: base setup (00413d10), stores `mode` at +124h, builds
// the controls (00437670, then virtual slot 18h), shows the window and gives it
// focus, starts a 200 ms timer (id 1, handle at +19Ch), stores `extra` at +11Ch,
// sets +1BCh and refreshes (00436d60). When 004fd3bc is set and +16Dh is not, looks up
// the record 50F8h in the table at 004855e8 and, if 00448d60 accepts it, marks it (+8)
// and +16Dh; finally runs 00447930 with 50F8h on the table.
static void Dialog_Open(P<DlgWin> self, u32 mode, u32 extra) {
    call_this(0x00413d10, self);
    self->mode = mode;
    call_this(0x00437670, self);
    call_virtual(self, 0x18);
    u32 wnd = self->hwnd;
    call_import(0x0047735c, wnd, 1u);
    call_import(0x00477360, wnd);
    self->timer = call_import(0x00477300, wnd, 1u, 200u, 0u);
    self->extra = extra;
    self->open = 1;
    call_this(0x00436d60, self);
    if (G<u32>(0x004fd3bc) != 0 && self->marked == 0) {
        u32 rec = call_this(0x004472b0, 0x004855e8u, 0x50f8u);
        if (call_this<bool>(0x00448d60, rec)) {
            *P<u8>(rec + 8) = 1;
            self->marked = 1;
        }
    }
    call_this(0x00447930, 0x004855e8u, 0x50f8u);
}
DECOMP_THISCALL(0x00436ec0, Dialog_Open);

// 00436f70: resets the window's state: 00413c10, releases the four interface objects
// (as in 00436bb0), stops the timer at +19Ch, clears flags and ids, and when a pointer
// image is held (+1C0h) redraws what it covered (its rectangle united with the window's,
// clipped to 004AAD14) and gives it back to 004FD220; then, when 004FD3BC is set and the
// flag at +16Dh is, clears the entry 0050F8 of the table 004855E8.
static void Obj478130_Reset(P<u8> self) {
    call_this(0x00413c10, self);
    if (*P<u8>(self + 0x16c) != 0) {
        call_virtual(*P<u32>(self + 0x170), 0x08);
        u32 b = *P<u32>(self + 0x178);
        *P<u32>(self + 0x170) = 0;
        call_virtual(b, 0x08);
        u32 c = *P<u32>(self + 0x188);
        *P<u32>(self + 0x178) = 0;
        call_virtual(c, 0x08);
        u32 d = *P<u32>(self + 0x180);
        *P<u32>(self + 0x188) = 0;
        call_virtual(d, 0x08);
        *P<u32>(self + 0x180) = 0;
        *P<u8>(self + 0x16c) = 0;
    }
    call_import(0x004772f0, *P<u32>(self + 8), *P<u32>(self + 0x19c));
    *P<u8>(self + 0x120) = 0;
    s32 none = -1;
    *P<s32>(self + 0x190) = none;
    *P<s16>(self + 0x1a0) = (s16)none;
    u32 img = *P<u32>(self + 0x1c0);
    *P<u8>(self + 0x1bc) = 0;
    if (img != 0) {
        StackBuf inter(16);
        StackBuf own(16);
        StackBuf both(16);
        s32 w = *P<s32>(self + 0xe4);
        s32 t = *P<s32>(self + 0xe0);
        s32 l = *P<s32>(self + 0xdc);
        call_import(0x00477384, own.a, l, t, w + l, t + w);
        call_import(0x004772a4, both.a, *P<u32>(self + 0x1c0) + 8, own.a);
        call_import(0x0047726c, inter.a, both.a, 0x004aad14u);
        call_this(0x00423d20, 0x004fd220u, *P<u32>(self + 0x1c0));
        *P<u32>(self + 0x1c0) = 0;
        call_this(0x00455840, 0x004aad08u, *P<Rect>(inter.a));
        call_this(0x00456150, 0x004aad08u, 0u);
    }
    if (G<u32>(0x004fd3bc) != 0 && *P<u8>(self + 0x16d) != 0) {
        u32 e = call_this(0x004472b0, 0x004855e8u, 0x50f8u);
        *P<u8>(e + 8) = 0;
        call_this(0x00448ee0, e);
        *P<u8>(self + 0x16d) = 0;
    }
}
DECOMP_THISCALL(0x00436f70, Obj478130_Reset);

struct MainWnd8 { u8 pad[8]; u32 hwnd; };
// 004370f0: sends the pending button event to the main window 004AA4A0 (message 401h) by the code
// at +124h (0..0Dh): code 8 with the byte at +118h, the others (when that byte is set) with the code
// and the value at +11Ch; all then call slot 4 of the object (not for codes past 0Dh). Clears the
// byte at +120h.
struct ButtonEvent {
    u32 vtbl;  // +0
    u8 pad0[0x118 - 4];
    u8 flag;  // +118h
    u8 pad1[3];
    u32 value;  // +11Ch
    u8 pending;  // +120h
    u8 pad2[3];
    u32 code;  // +124h
};
static void Button_SendEvent(P<ButtonEvent> self) {
    switch (self->code) {
    case 8:
        call_import(0x00477340, P<MainWnd8>(G<u32>(0x004aa4a0))->hwnd, 0x401u, 8u, (u32)self->flag);
        call_virtual(self, 4);
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 9: case 10: case 11: case 12: case 13:
        if (self->flag != 0) call_import(0x00477340, P<MainWnd8>(G<u32>(0x004aa4a0))->hwnd, 0x401u, self->code, self->value);
        call_virtual(self, 4);
    }
    self->pending = 0;
}
DECOMP_THISCALL(0x004370f0, Button_SendEvent);
// 00437180 MsgBox_OnKey: the cancel button's two
// draws are the inlined body of 00437900 (the box's draw-part routine, as in matched 00437f90 and 004379c0):
// `MsgBox_DrawPart(self, area, self->cancelDown, 0, self->frameSurface)` after each store of the pressed flag.
struct MsgBox {  // a message box window with two buttons
    u32 vt;
    u32 p4;
    u32 hwnd;           // +8
    u8 pad0c[0x38 - 0xc];
    u32 surface;        // +38h
    u8 pad3c[0x118 - 0x3c];
    u8 confirmed;       // +118h
    u8 pad119[3];
    u32 param;          // +11Ch
    u8 shown;           // +120h
    u8 pad121[3];
    u32 kind;           // +124h
    u8 pad128[4];
    u8 okFrame[0x10];   // +12Ch
    Rect cancelRect;    // +13Ch
    u8 pad14c[0x16c - 0x14c];
    u8 loaded;          // +16Ch
    u8 pad16d[3];
    u32 okPic;          // +170h
    u32 okSurface;      // +174h
    u32 frame;          // +178h
    u32 frameSurface;   // +17Ch
    u32 cancelPicObj;   // +180h
    u32 cancelPic;      // +184h
    u32 pressedPic;     // +188h
    u32 pressedSurface; // +18Ch
    u8 pad190[0x198 - 0x190];
    u32 cancelDown;     // +198h
    u8 pad19c[0x1a8 - 0x19c];
    u32 okDown;         // +1A8h
    u32 okState;        // +1ACh
    u32 okUp;           // +1B0h
    u32 okFirst;        // +1B4h
};

// 00437180: key handler of the message box (when shown, +120h): Enter, Y or y presses and
// releases the OK button (frames +1A8h then +1B0h, 150 ms apart), marks it confirmed and sends
// the event (004370f0); Esc, N or n does the same with the cancel picture (+17Ch, its right
// half while pressed), clears the confirmation, posts message 401h to the main window for the
// box kind (+124h: kind 8 always, with the confirmation; 0-13 only when confirmed, with +11Ch)
// and closes the box (virtual method 4). Every key then goes to DefWindowProcA.
// draws one part of the box (when shown): frame n of picture dest (frames side by side, each the size of src)
// into src of the box's surface (0042b050); the body of 00437900 inlined (as in 004379c0 and 00437f90).
static inline void MsgBox_DrawPart(MsgBox* self, Rect* src, s32 n, u32 unused, u32 dest) {
    if (self->shown) {
        StackBuf r(16);
        P<Rect>(r.a)->left = 0;
        P<Rect>(r.a)->top = 0;
        P<Rect>(r.a)->right = src->right - src->left;
        P<Rect>(r.a)->bottom = src->bottom - src->top;
        if (n != 0) call_import(0x00477374, r.a, n * (src->right - src->left), 0);
        bool drawn = call_this<bool>(0x0042b050, dest, *P<Rect>(src), self->surface, *P<Rect>(r.a), 1u);
        if (!drawn) call_import(0x00477090, 0x0047e99cu);
    }
}
static u32 MsgBox_OnKey(P<MsgBox> self, u32 hwnd, u32 msg, u32 key, u32 lparam) {
    if (self->shown == 0) return 0;
    switch (key) {
    case 0xd:
    case 0x59:
    case 0x79:
        self->okState = self->okDown;
        call_this(0x00437900, self, &self->okFrame[0], self->okDown, self->okPic, self->okSurface);
        call_this(0x00414c20, self, self->hwnd, 0u, 0u);
        call_import(0x004770c4, 0x96u);
        self->okState = self->okUp;
        call_this(0x00437900, self, &self->okFrame[0], self->okUp, self->okPic, self->okSurface);
        call_this(0x00414c20, self, self->hwnd, 0u, 0u);
        self->confirmed = 1;
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        call_this(0x004370f0, self);
        break;
    case 0x1b:
    case 0x4e:
    case 0x6e: {
        P<Rect> area = &self->cancelRect;
        self->cancelDown = 1;
        MsgBox_DrawPart(self.n(), area.n(), self->cancelDown, 0u, self->frameSurface);
        call_this(0x00414c20, self, self->hwnd, 0u, 0u);
        call_import(0x004770c4, 0x96u);
        self->cancelDown = 0;
        MsgBox_DrawPart(self.n(), area.n(), self->cancelDown, 0u, self->frameSurface);
        call_this(0x00414c20, self, self->hwnd, 0u, 0u);
        self->confirmed = 0;
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        switch (self->kind) {
        case 8:
            call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x401u, 8u, (u32)self->confirmed);
            call_virtual(self, 4);
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 9: case 10: case 11: case 12: case 13:
            if (self->confirmed != 0)
                call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x401u, self->kind, self->param);
            call_virtual(self, 4);
            break;
        }
        self->shown = 0;
        break;
    }
    }
    return call_import(0x00477358, hwnd, msg, key, lparam);
}
DECOMP_THISCALL(0x00437180, MsgBox_OnKey);

struct PanelImgA { u8 pad[0x14]; u16 w; u16 h; };  // an image: size at +14h
struct PanelImgB { u8 pad[0x28]; u16 w; u16 h; };  // a button strip: size at +28h
struct PanelImgC { u8 pad[0x160]; u16 count; };  // frame count at +160h
struct PanelBox { u32 pad0; u32 pad1; u32 width; u32 height; };  // size at +8, +0Ch
struct PanelWin {  // the fields of the 478130 window this function uses
    u8 pad0[8];
    u32 window;  // +8
    u8 pad1[0x12c - 12];
    Rect box;  // +12Ch
    Rect image;  // +13Ch
    Rect small;  // +14Ch
    Rect both;  // +15Ch
    u8 on;  // +16Ch
    u8 pad3[3];
    P<PanelImgC> o170;
    P<PanelBox> o174;
    P<PanelImgB> o178;
    u32 pad4;
    P<PanelImgA> o180;
    u32 pad5;
    P<PanelImgA> o188;
};
// 004374f0: when the flag at +16Ch is set: 004140a0, lays out the control rectangles (+12Ch..+15Ch: the main one from 0A4h/21h, the image at +170h, +178h, +180h), unites two of them into +15Ch, and moves the window (HWND_TOPMOST, flags 90h) to the size of the image at +188h placed by 00425a50 in the desktop rectangle.
static void Obj478130_Layout(P<PanelWin> self) {
    if (self->on != 0) {
        call_this(0x004140a0, self);
        P<PanelBox> a = self->o174;
        self->box.top = 0x21;
        self->box.left = 0xa4;
        self->box.bottom = a->height + 0x21;
        self->box.right = a->width / self->o170->count + 0xa4;
        self->image.left = 0xa4;
        self->image.top = 0x92;
        self->image.right = self->o178->w + 0xa4;
        self->image.bottom = self->o178->h + 0x92;
        self->small.left = 10;
        self->small.top = 0x14;
        self->small.right = self->o180->w + 10;
        self->small.bottom = self->o180->h + 0x14;
        call_import(0x004772a4, P<Rect>(&self->both), P<Rect>(&self->image), P<Rect>(&self->box));
        StackBuf fixed(16);
        StackBuf desk(16);
        P<s32> f(fixed.a);
        P<s32> d(desk.a);
        f[0] = 0;
        f[2] = self->o188->w;
        f[1] = 0;
        f[3] = self->o188->h;
        call_import(0x00477350, desk.a);
        d[2] = G<u32>(0x004851d8);
        d[3] = G<u32>(0x00485214);
        rt_call(0x00425a50, desk.a, fixed.a);
        call_import(0x00477344, self->window, 0xffffffffu, f[0], f[1], f[2] - f[0], f[3] - f[1], 0x90u);
    }
}
DECOMP_THISCALL(0x004374f0, Obj478130_Layout);


// 00437670: loads the message box's pictures once (flag +16Ch): the frame (2C04h, +178h with
// its surface at +17Ch), the button strip for the box kind (+124h) at +170h with its surface
// at +174h (kinds 1, 3, 6: 2C03h, kind 5: 2C02h, both with their first and last frames at
// +1B4h / +1A8h from the frame count; others a single frame: 387Bh, 2C05h, 2C0Ch, 3865h-3867h,
// the last ones keeping the surface at +24h), the pressed picture (2C0Ah, +188h) and the
// cancel picture (2C01h, +180h); prints a debug message when any of them is missing.
static void MsgBox_LoadPictures(P<MsgBox> self) {
    if (self->loaded != 0) return;
    self->frame = call_this(0x00446ea0, 0x004855e8u, 0x2c04u);
    self->frameSurface = call_virtual(self->frame, 4, 0u, 0u);
    switch (self->kind) {
    case 10: {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x2c05u);
        self->okPic = pic;
        self->okSurface = *P<u32>(pic + 0x24);
        self->okUp = 0;
        self->okFirst = 0;
        self->okDown = 1;
        break;
    }
    case 9: {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x2c0cu);
        self->okPic = pic;
        self->okSurface = *P<u32>(pic + 0x24);
        self->okUp = 0;
        self->okFirst = 0;
        self->okDown = 1;
        break;
    }
    case 11: {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x3865u);
        self->okPic = pic;
        self->okSurface = *P<u32>(pic + 0x24);
        self->okUp = 0;
        self->okFirst = 0;
        self->okDown = 1;
        break;
    }
    case 12: {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x3866u);
        self->okPic = pic;
        self->okSurface = *P<u32>(pic + 0x24);
        self->okUp = 0;
        self->okFirst = 0;
        self->okDown = 1;
        break;
    }
    case 13: {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x3867u);
        self->okPic = pic;
        self->okSurface = *P<u32>(pic + 0x24);
        self->okUp = 0;
        self->okFirst = 0;
        self->okDown = 1;
        break;
    }
    case 5:
        self->okPic = call_this(0x00446ea0, 0x004855e8u, 0x2c02u);
        self->okSurface = call_virtual(self->okPic, 4, 0u, 0u);
        self->okUp = 0;
        self->okFirst = *P<u16>(self->okPic + 0x2c) - 3;
        self->okDown = *P<u16>(self->okPic + 0x2c) - 2;
        break;
    case 0:
        self->okPic = call_this(0x00446ea0, 0x004855e8u, 0x387bu);
        self->okSurface = call_virtual(self->okPic, 4, 0u, 0u);
        self->okUp = 0;
        self->okFirst = 0;
        self->okDown = 1;
        break;
    case 1:
    case 3:
    case 6:
        self->okPic = call_this(0x00446ea0, 0x004855e8u, 0x2c03u);
        self->okSurface = call_virtual(self->okPic, 4, 0u, 0u);
        self->okUp = 0;
        self->okFirst = *P<u16>(self->okPic + 0x2c) - 3;
        self->okDown = *P<u16>(self->okPic + 0x2c) - 2;
        break;
    case 2:
    case 4:
    case 7:
    case 8:
        self->okPic = call_this(0x00446ea0, 0x004855e8u, 0x2c05u);
        self->okSurface = call_virtual(self->okPic, 4, 0u, 0u);
        self->okUp = 0;
        self->okFirst = 0;
        self->okDown = 1;
        break;
    }
    self->okState = self->okUp;
    self->cancelDown = 0;
    self->pressedPic = call_this(0x00446ea0, 0x004855e8u, 0x2c0au);
    self->pressedSurface = call_virtual(self->pressedPic, 4, 0u, 0u);
    self->cancelPicObj = call_this(0x00446ea0, 0x004855e8u, 0x2c01u);
    self->cancelPic = call_virtual(self->cancelPicObj, 4, 0u, 0u);
    self->loaded = 1;
    if (self->okPic == 0 || self->okSurface == 0 || self->frame == 0 || self->frameSurface == 0 ||
        self->pressedPic == 0 || self->pressedSurface == 0 || self->cancelPicObj == 0 || self->cancelPic == 0)
        call_import(0x00477090, 0x0047e9b4u);
}
DECOMP_THISCALL(0x00437670, MsgBox_LoadPictures);

struct FrameStrip {
    u8 pad0[0x38];
    u32 image;  // +38h
    u8 pad3c[0x120 - 0x3c];
    u8 loaded;  // +120h
};
// 00437900: when the image at +38h is loaded (+120h), copies frame `n` of it (a strip of frames
// as wide as `src`) onto `dest` at `src` through 0042B050; writes a debug message when that fails.
static void FrameStrip_Draw(P<FrameStrip> self, P<Rect> src, s32 n, u32 unused, u32 dest) {
    if (self->loaded) {
        StackBuf r(16);
        P<Rect>(r.a)->left = 0;
        P<Rect>(r.a)->top = 0;
        P<Rect>(r.a)->right = src->right - src->left;
        P<Rect>(r.a)->bottom = src->bottom - src->top;
        if (n != 0) call_import(0x00477374, r.a, n * (src->right - src->left), 0);
        if (!call_this<bool>(0x0042b050, dest, *P<Rect>(src), self->image, *P<Rect>(r.a), 1u))
            call_import(0x00477090, 0x0047e99cu);
    }
}
DECOMP_THISCALL(0x00437900, FrameStrip_Draw);
// 004379c0 MsgBox_Redraw: the form of the draw-part helper decides
// a scheduler tie in part 1 (frame 0), the order of the part rect's stores. With the box as P<MsgBox_r32b>
// by value the load of self->surface has store->load edges from every store into the rect; with the
// box as a plain MsgBox_r32b* those edges go and the stores fall in the original's order.
struct MsgBox_r32b {  // a message box window with two buttons
    u32 vt;
    u32 p4;
    u32 hwnd;           // +8
    u8 pad0c[0x38 - 0xc];
    u32 surface;        // +38h
    u8 pad3c[0x90 - 0x3c];
    u32 x90;            // +90h
    u32 p94;
    u32 x98;            // +98h
    u8 pad9c[0x104 - 0x9c];
    Rect bgRect;        // +104h
    u8 pad114[0x118 - 0x114];
    u8 confirmed;       // +118h
    u8 pad119[3];
    u32 param;          // +11Ch
    u8 shown;           // +120h
    u8 pad121[3];
    u32 kind;           // +124h
    u8 pad128[4];
    Rect okRect;        // +12Ch
    Rect cancelRect;    // +13Ch
    Rect lastRect;      // +14Ch
    u8 pad15c[0x16c - 0x15c];
    u8 loaded;          // +16Ch
    u8 pad16d[3];
    u32 okPic;          // +170h
    u32 okSurface;      // +174h
    u32 frame;          // +178h
    u32 frameSurface;   // +17Ch
    u32 cancelPicObj;   // +180h
    u32 cancelPic;      // +184h
    u32 pressedPic;     // +188h
    u32 pressedSurface; // +18Ch
    u32 lastFrame;      // +190h
    u8 pad194[0x198 - 0x194];
    u32 cancelDown;     // +198h
    u8 pad19c[0x1a8 - 0x19c];
    u32 okDown;         // +1A8h
    u32 okState;        // +1ACh
    u32 okUp;           // +1B0h
    u32 okFirst;        // +1B4h
};


// draws one part of the message box (when shown): the picture `pic` at frame `frame` (frames
// side by side, each the size of `area`) into `area` of the box's surface (0042b050).
static inline void MsgBox_DrawPart_r32b(MsgBox_r32b* self, Rect* src, s32 n, u32 unused, u32 dest) {
    if (self->shown) {
        StackBuf r(16);
        P<Rect>(r.a)->left = 0;
        P<Rect>(r.a)->top = 0;
        P<Rect>(r.a)->right = src->right - src->left;
        P<Rect>(r.a)->bottom = src->bottom - src->top;
        if (n != 0) call_import(0x00477374, r.a, n * (src->right - src->left), 0);
        if (!call_this<bool>(0x0042b050, dest, *P<Rect>(src), self->surface, *P<Rect>(r.a), 1u))
            call_import(0x00477090, 0x0047e99cu);
    }
}

// 004379c0: redraws the message box (once its pictures are loaded, +16Ch): marks it shown,
// draws the background (+18Ch into +104h), the OK button (+174h, frame +1ACh) and the cancel
// button (+17Ch, frame +198h), runs 00438280 (4) and the virtual method 0Ch, draws the last
// part (+184h, frame +190h) and finishes with 00437cf0.
static void MsgBox_Redraw(P<MsgBox_r32b> self, u32 unused) {
    if (self->loaded == 0) return;
    if (self->shown == 0) self->shown = 1;
    MsgBox_DrawPart_r32b(self.n(), &self->bgRect, 0, 0u, self->pressedSurface);
    MsgBox_DrawPart_r32b(self.n(), &self->okRect, self->okState, 0u, self->okSurface);
    MsgBox_DrawPart_r32b(self.n(), &self->cancelRect, self->cancelDown, 0u, self->frameSurface);
    call_this(0x00438280, self, 4u);
    call_virtual(self, 0xc, self->x90, self->x98, 0u, 1u);
    { u32 f = self->lastFrame; MsgBox_DrawPart_r32b(self.n(), &self->lastRect, f, 0u, self->cancelPic); }
    call_this(0x00437cf0, self);
}
DECOMP_THISCALL(0x004379c0, MsgBox_Redraw);

// 00437cf0: when the code at +124h is 8: draws the string 6Ch of the table 004855E8 in the rectangle
// at +14Ch as a shadowed caption (orange 00FF5C00 outline in four offsets, white text on top) with the
// font 004855F4, restoring the device context's color, mode and font afterwards (00414C20).
struct CaptionWin { u8 pad0[8]; u32 hwnd; u8 pad1[0x124 - 0xc]; s32 code; u8 pad2[0x14c - 0x128]; Rect area; };
static void Caption_Draw(P<CaptionWin> self) {
    if (self->code != 0 && self->code == 8) {
        StackBuf text(0x200);
        StackBuf rc(16);
        call_this(0x00447330, 0x004855e8u, 0x6cu, text.a, 0x200u);
        u32 dc = call_this(0x00414bb0, self, self->hwnd);
        u32 oldColor = call_import(0x00477060, dc, 0xff5c00u);
        u32 oldMode = call_import(0x00477064, dc, 1u);
        u32 oldFont = call_import(0x0047703c, dc, G<u32>(0x004855f4));
        call_import(0x00477354, rc.a, P<Rect>(&self->area));
        u32 drawText = G<u32>(0x00477348);
        s32 len = str_len(text.a);
        call_stdcall(drawText, dc, text.a, len, rc.a, 0xc11u);
        rt_call(0x00425a50, P<Rect>(&self->area), rc.a);
        call_stdcall(drawText, dc, text.a, len, rc.a, 0x811u);
        call_import(0x00477374, rc.a, 2u, 0u);
        call_stdcall(drawText, dc, text.a, len, rc.a, 0x811u);
        call_import(0x00477374, rc.a, 0u, 2u);
        call_stdcall(drawText, dc, text.a, len, rc.a, 0x811u);
        call_import(0x00477374, rc.a, -2, 0u);
        call_stdcall(drawText, dc, text.a, len, rc.a, 0x811u);
        call_import(0x00477374, rc.a, 1u, -1);
        call_import(0x00477060, dc, 0xffffffu);
        call_stdcall(drawText, dc, text.a, len, rc.a, 0x811u);
        call_import(0x0047703c, dc, oldFont);
        call_import(0x00477060, dc, oldColor);
        call_import(0x00477064, dc, oldMode);
        call_this(0x00414c20, self, self->hwnd, dc, 0u);
    }
}
DECOMP_THISCALL(0x00437cf0, Caption_Draw);

// 00437ea0 and 00454fe0 test the game mode global 004851F4.
static inline bool ModeIs(s32 mode) { return G<s32>(0x004851f4) == mode; }

struct Window8 { u8 pad[8]; u32 hwnd; };

// 00437ea0: a window message handler (four arguments, passed on to 00414B80 when there is no main
// window 004AA4A0 or the mode is 10). Otherwise clears the byte at +118h and calls 00447930(5015h)
// on the table 004855E8, then by the code at +124h (0..0Dh) posts message 401h to the main window:
// code 8 with the byte, the others (when the byte is set) with the code and the word at +11Ch;
// all then call slot 4 of the object (not for codes past 0Dh). Clears the byte at +120h.
struct Notify {
    u32 vtbl;  // +0
    u8 pad0[0x118 - 4];
    u8 flag;  // +118h
    u8 pad1[3];
    u32 value;  // +11Ch
    u8 done;  // +120h
    u8 pad2[3];
    u32 code;  // +124h
};
static u32 Notify_Handle(P<Notify> self, u32 a, u32 b, u32 c, u32 d) {
    if (G<u32>(0x004aa4a0) == 0 || ModeIs(10)) return call_this(0x00414b80, self, a, b, c, d);
    self->flag = 0;
    call_this(0x00447930, 0x004855e8u, 0x5015u);
    switch (self->code) {
    case 8:
        call_import(0x00477340, P<Window8>(G<u32>(0x004aa4a0))->hwnd, 0x401u, 8u, (u32)self->flag);
        call_virtual(self, 4);
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 9: case 10: case 11: case 12: case 13:
        if (self->flag != 0) call_import(0x00477340, P<Window8>(G<u32>(0x004aa4a0))->hwnd, 0x401u, self->code, self->value);
        call_virtual(self, 4);
    }
    self->done = 0;
    return 0;
}
DECOMP_THISCALL(0x00437ea0, Notify_Handle);
// 00437f90 MessageBox2_Click: the form decides the
// released-button rect's registers (otherwise bottom takes ECX before top). The no-button draws are the inlined body of
// 00437900 (the message box's draw-part routine, also inlined in 004379c0): `MessageBox2_DrawPart(self, area,
// self->no_pressed, 0, self->no_picture)` after each store of the pressed flag, so frame 1 keeps the OffsetRect
// and frame 0 folds it away. Its call result named (`bool drawn`); area and self passed as plain pointers.
static const u32 OffsetRect = 0x00477374;
static const u32 PostMessageA = 0x00477340;
static const u32 PtInRect = 0x0047734c;
static const u32 Sleep = 0x004770c4;

struct MessageBox2 {  // the two-button message box fields used by its click handler
    u32 vtable;
    u8 pad0[8 - 4];
    u32 hwnd;  // +8
    u8 pad1[0x38 - 0xc];
    u32 surface;  // +38h
    u8 pad2[0x118 - 0x3c];
    u8 answer;  // +118h
    u8 pad3[0x11c - 0x119];
    u32 param;  // +11Ch
    u8 shown;  // +120h
    u8 pad4[0x124 - 0x121];
    u32 command;  // +124h
    u8 pad5[0x12c - 0x128];
    Rect yes_area;  // +12Ch
    Rect no_area;  // +13Ch
    u8 pad6[0x170 - 0x14c];
    u32 yes_x;  // +170h
    u32 yes_y;  // +174h
    u8 pad7[0x17c - 0x178];
    u32 no_picture;  // +17Ch
    u8 pad8[0x198 - 0x180];
    u32 no_pressed;  // +198h
    u8 pad9[0x1a8 - 0x19c];
    u32 yes_frame_down;  // +1A8h
    u32 yes_frame;  // +1ACh
    u32 yes_frame_up;  // +1B0h
};
static const u32 OutputDebugStringA = 0x00477090;

// draws one part of the message box (when shown): picture `dest` frame `n` (frames side by side, each the
// size of `src`) into `src` of the box's surface (0042b050); the same body as 00437900 inlined.
static inline void MessageBox2_DrawPart(MessageBox2* self, Rect* src, s32 n, u32 unused, u32 dest) {
    if (self->shown) {
        StackBuf r(16);
        P<Rect>(r.a)->left = 0;
        P<Rect>(r.a)->top = 0;
        P<Rect>(r.a)->right = src->right - src->left;
        P<Rect>(r.a)->bottom = src->bottom - src->top;
        if (n != 0) call_import(OffsetRect, r.a, n * (src->right - src->left), 0);
        bool drawn = call_this<bool>(0x0042b050, dest, *P<Rect>(src), self->surface, *P<Rect>(r.a), 1u);
        if (!drawn) call_import(OutputDebugStringA, 0x0047e99cu);
    }
}

// 00437f90: mouse click on the message box (lParam: x low, y high): the yes area (+12Ch) shows its pressed
// frame for 150 ms, sets the answer and runs 004370f0; the no area (+13Ch) draws its button pressed (the
// right half of the picture) and released, clears the answer and, for commands 0..13, posts 401h to the main
// window (command 8 always, with the answer; the others only when answered, with +11Ch) and closes (slot 4).
// DECOMP_PLAIN
static u32 MessageBox2_Click(P<MessageBox2> self, u32 msg, u32 wparam, u32 unused, u32 lparam) {
    if (self->shown == 0) return 0;
    u32 x = lparam & 0xffff;
    u32 y = lparam >> 16;
    P<Rect> area = &self->yes_area;
    if (call_import(PtInRect, area, x, y) != 0) {
        self->yes_frame = self->yes_frame_down;
        call_this(0x00437900, self, area, self->yes_frame_down, self->yes_x, self->yes_y);
        call_this(0x00414c20, self, self->hwnd, 0u, (u8)0);
        call_import(Sleep, 0x96u);
        self->yes_frame = self->yes_frame_up;
        call_this(0x00437900, self, area, self->yes_frame_up, self->yes_x, self->yes_y);
        call_this(0x00414c20, self, self->hwnd, 0u, (u8)0);
        self->answer = 1;
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        call_this(0x004370f0, self);
        return 0;
    }
    area = &self->no_area;
    if (call_import(PtInRect, area, x, y) == 0) return 0;
    self->no_pressed = 1;
    MessageBox2_DrawPart(self.n(), area.n(), self->no_pressed, 0u, self->no_picture);
    call_this(0x00414c20, self, self->hwnd, 0u, (u8)0);
    call_import(Sleep, 0x96u);
    self->no_pressed = 0;
    MessageBox2_DrawPart(self.n(), area.n(), self->no_pressed, 0u, self->no_picture);
    call_this(0x00414c20, self, self->hwnd, 0u, (u8)0);
    self->answer = 0;
    call_this(0x00447930, 0x004855e8u, 0x5015u);
    u32 command = self->command;
    switch (command) {
    case 8:
        call_import(PostMessageA, G<P<u32>>(0x004aa4a0)[2], 0x401u, 8u, (u32)self->answer);
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 9: case 10: case 11: case 12: case 13:
        // STAND-IN: the empty test gives param a second use (allocator's ECX, not a rotation pick); what stood there is unknown.
        if (self->answer) { u32 param = self->param; if (param == 0) { } call_import(PostMessageA, G<P<u32>>(0x004aa4a0)[2], 0x401u, command, param); }
        break;
    default:
        self->shown = 0;
        return 0;
    }
    call_virtual(self, 4);
    self->shown = 0;
    return 0;
}
DECOMP_THISCALL(0x00437f90, MessageBox2_Click);
// 00438280 AnimButton_SetState.
// The forms it needs: in cases 3 and 4 the rectangle's width is a local `w` (stored into r.right and used in the
// multiply), declared at the top of the function before `frame`; then the plain `if (self->shown)` test.
struct TrackStep { u16 frame; u8 pad[0x16]; };
struct Track { u8 pad[0x1e]; s16 current; P<TrackStep> steps; };
// The animated button of 00438280: window at +8, surface at +38h, shown flag at +120h, its
// rectangle at +14Ch, the track at +180h, the sheet at +184h, frame, step and state at +190h.
struct AnimButton {
    u32 vtable;
    u32 f4;
    u32 hwnd;  // +8
    u8 pad0[0x38 - 0xc];
    u32 surface;  // +38h
    u8 pad1[0x120 - 0x3c];
    u8 shown;  // +120h
    u8 pad2[0x14c - 0x121];
    Rect rect;  // +14Ch
    u8 pad3[0x180 - 0x15c];
    P<Track> track;  // +180h
    u32 sheet;  // +184h
    u32 f188, f18c;
    u32 frame;  // +190h
    s32 step;  // +194h
    u8 pad4[0x1a0 - 0x198];
    s16 state;  // +1A0h
};

// 00438280: sets the button's state (0-4) unless it is already in it: picks the track step (the
// track's current one, or 2, 4, 0, 5) and its frame; states 0-2 draw it through 00437900, states 3
// and 4 copy that frame of the sheet straight to the button when shown; then 00437CF0 and 00414C20.
static void AnimButton_SetState(P<AnimButton> self, u16 state) {
    u32 sheet;
    u32 w;
    u32 frame;
    if (self->state == state) return;
    switch (state) {
    case 0:
        self->state = 0;
        self->step = self->track->current;
        self->frame = self->track->steps[self->track->current].frame;
        call_this(0x00437900, self, &self->rect, self->frame, self->track, self->sheet);
        call_this(0x00437cf0, self);
        call_this(0x00414c20, self, self->hwnd, 0, (u8)0);
        break;
    case 1:
        self->state = 1;
        self->step = 2;
        self->frame = self->track->steps[2].frame;
        call_this(0x00437900, self, &self->rect, self->frame, self->track, self->sheet);
        call_this(0x00437cf0, self);
        call_this(0x00414c20, self, self->hwnd, 0, (u8)0);
        break;
    case 2:
        self->state = 2;
        self->step = 4;
        self->frame = self->track->steps[4].frame;
        call_this(0x00437900, self, &self->rect, self->frame, self->track, self->sheet);
        call_this(0x00437cf0, self);
        call_this(0x00414c20, self, self->hwnd, 0, (u8)0);
        break;
    case 3:
        self->state = 3;
        self->step = 0;
        sheet = self->sheet;
        frame = self->track->steps[0].frame;
        self->frame = frame;
        if (self->shown) {
            StackVar<Rect> r;
            P<Rect>(r.a)->left = 0;
            P<Rect>(r.a)->top = 0;
            w = self->rect.right - self->rect.left;
            P<Rect>(r.a)->right = w;
            P<Rect>(r.a)->bottom = self->rect.bottom - self->rect.top;
            if (frame != 0) call_import(0x00477374, r.a, frame * w, 0);
            if (!call_this<bool>(0x0042b050, sheet, *P<Rect>(&self->rect), self->surface, *P<Rect>(r.a), 1u))
                call_import(0x00477090, 0x0047e99cu);
        }
        call_this(0x00437cf0, self);
        call_this(0x00414c20, self, self->hwnd, 0, (u8)0);
        return;
    case 4:
        self->state = 4;
        sheet = self->sheet;
        self->step = 5;
        frame = self->track->steps[5].frame;
        self->frame = frame;
        if (self->shown) {
            StackVar<Rect> r;
            P<Rect>(r.a)->left = 0;
            P<Rect>(r.a)->top = 0;
            w = self->rect.right - self->rect.left;
            P<Rect>(r.a)->right = w;
            P<Rect>(r.a)->bottom = self->rect.bottom - self->rect.top;
            if (frame != 0) call_import(0x00477374, r.a, frame * w, 0);
            if (!call_this<bool>(0x0042b050, sheet, *P<Rect>(&self->rect), self->surface, *P<Rect>(r.a), 1u))
                call_import(0x00477090, 0x0047e99cu);
        }
        call_this(0x00437cf0, self);
        call_this(0x00414c20, self, self->hwnd, 0, (u8)0);
        return;
    }
}
DECOMP_THISCALL(0x00438280, AnimButton_SetState);
struct AnimSeq {  // 18h bytes: a run of frames
    u16 first;
    u16 last;  // +2
    u8 pad_4[0x14];
};
struct AnimDef {
    u8 pad_0[0x1e];
    s16 current;  // +1Eh: the sequence in use
    P<AnimSeq> seqs;  // +20h
};
struct Anim {
    u8 pad_0[8];
    u32 id;  // +8
    u8 pad_c[0x38 - 0xc];
    u32 surface;  // +38h
    u8 pad_3c[0x120 - 0x3c];
    u8 visible;  // +120h
    u8 pad_121[0x14c - 0x121];
    Rect rect;  // +14Ch
    u8 pad_15c[0x180 - 0x15c];
    P<AnimDef> def;  // +180h
    u32 sheet;  // +184h: the picture with all frames side by side
    u8 pad_188[0x190 - 0x188];
    s32 frame;  // +190h: -1 when stopped
    s32 state;  // +194h
    u8 pad_198[0x1a0 - 0x198];
    s16 mode;  // +1A0h
    u8 pad_1a2[0x1b8 - 0x1a2];
    s32 loops;  // +1B8h
};

// 00438590: the next frame of the animation by its mode (0: restart the current sequence, counting the loop;
// 1, 2: the start of sequences 2, 4; 3: step through sequence 0, stopping (00438280) at its end; 4: step
// sequence 5 back to its end, then go on with 6, drawing the frame from the sheet itself), then the calls
// 00437cf0 and 00414c20.
static void Anim_Step(P<Anim> self, u32 unused) {
    s32 w;  // the frame width; declared before pic so the product keeps pic's register
    s32 pic = self->frame;
    if (pic == -1) return;
    P<AnimDef> def;
    switch (self->mode) {
    case 0:
        def = self->def;
        self->loops++;
        pic = def->seqs[def->current].first;
        self->frame = pic;
        call_this(0x00437900, self, P<Rect>(&self->rect), pic, def, self->sheet);
        call_this(0x00437cf0, self);
        call_this(0x00414c20, self, self->id, 0u, 0u);
        return;
    case 1:
        def = self->def;
        pic = def->seqs[2].first;
        self->frame = pic;
        call_this(0x00437900, self, P<Rect>(&self->rect), pic, def, self->sheet);
        call_this(0x00437cf0, self);
        call_this(0x00414c20, self, self->id, 0u, 0u);
        return;
    case 2:
        def = self->def;
        pic = def->seqs[4].first;
        self->frame = pic;
        call_this(0x00437900, self, P<Rect>(&self->rect), pic, def, self->sheet);
        call_this(0x00437cf0, self);
        call_this(0x00414c20, self, self->id, 0u, 0u);
        return;
    case 3:
        def = self->def;
        if (pic >= def->seqs[0].last - 1) {
            call_this(0x00438280, self, 0u);
            return;
        }
        pic++;
        self->frame = pic;
        call_this(0x00437900, self, P<Rect>(&self->rect), pic, def, self->sheet);
        call_this(0x00437cf0, self);
        call_this(0x00414c20, self, self->id, 0u, 0u);
        return;
    case 4:
        if (self->state == 5) {
            def = self->def;
            if (pic == def->seqs[5].last) {
                self->state = 6;
                pic = def->seqs[6].first;
                break;
            }
            u32 sheet = self->sheet;
            self->frame = --pic;
            if (self->visible) {
                StackBuf src(16);
                P<Rect>(src.a)->left = 0;
                P<Rect>(src.a)->top = 0;
                w = self->rect.right - self->rect.left;
                P<Rect>(src.a)->right = w;
                P<Rect>(src.a)->bottom = self->rect.bottom - self->rect.top;
                if (pic != 0) call_import(OffsetRect, src.a, pic * w, 0);
                if (!call_this<u8>(0x0042b050, sheet, *P<Rect>(&self->rect), self->surface, *P<Rect>(src.a), 1u))
                    call_import(OutputDebugStringA, 0x0047e99cu);
            }
        } else {
            def = self->def;
            if (pic == def->seqs[6].last - 1) {
                call_this(0x00438280, self, 0u);
                return;
            }
            u32 sheet = self->sheet;
            self->frame = ++pic;
            if (self->visible) {
                StackBuf src2(16);
                P<Rect>(src2.a)->left = 0;
                P<Rect>(src2.a)->top = 0;
                w = self->rect.right - self->rect.left;
                P<Rect>(src2.a)->right = w;
                P<Rect>(src2.a)->bottom = self->rect.bottom - self->rect.top;
                if (pic != 0) call_import(OffsetRect, src2.a, pic * w, 0);
                if (!call_this<u8>(0x0042b050, sheet, *P<Rect>(&self->rect), self->surface, *P<Rect>(src2.a), 1u))
                    call_import(OutputDebugStringA, 0x0047e99cu);
            }
        }
        call_this(0x00437cf0, self);
        call_this(0x00414c20, self, self->id, 0u, 0u);
        return;
    default:
        return;
    }
    self->frame = pic;
    call_this(0x00437900, self, P<Rect>(&self->rect), pic, def, self->sheet);
    call_this(0x00437cf0, self);
    call_this(0x00414c20, self, self->id, 0u, 0u);
}
DECOMP_THISCALL(0x00438590, Anim_Step);
