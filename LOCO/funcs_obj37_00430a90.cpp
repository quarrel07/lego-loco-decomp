// obj37_00430a90: object 37 of the game code, functions 00430a90..004316f0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
#include <stdlib.h>

// 00430a90: constructor of the class with vtable 00477E20: its base (00425870 with the two
// arguments), then its setup (00430b10).
static P<u8> Obj477e20_Construct(P<u8> self, u32 a, u32 b) {
    base_ctor(0x00425870, self, a, b);
    *P<u32>(self) = 0x00477e20;
    call_this(0x00430b10, self);
    return self;
}
DECOMP_CONSTRUCTOR(0x00430a90, Obj477e20_Construct);
#pragma intrinsic(abs)

// 00430af0: deleting form of the destructor that calls 00430c60.
// DECOMP_COMPILER_MADE M_00430a90: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u8> Obj6_DestroyDelete(P<u8> self, u32 flags) {
    call_this(0x00430c60, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00430af0, Obj6_DestroyDelete);
#pragma pack(1)
struct SpriteScreen {
    u8 _0[0xe8];
    u32 f_e8;
    u32 f_ec;
    u8 _f0[0x270 - 0xf0];
    s32 f_270;
    u8 _274[4];
    u32 f_278;
    u8 _27c[2];
    u8 f_27e;
    u8 _27f;
    u32 f_280;
    u32 f_284;
    u8 _288[0x298 - 0x288];
    u32 sprite0;
    u32 sprites[9];
    u32 sprite_b;
};
#pragma function(abs)
#pragma pack()
static void Screen_MakeSprites(P<SpriteScreen> self) {
    self->f_e8 = 0;
    self->f_27e = 0;
    self->f_ec = 0;
    self->f_270 = -1;
    self->f_278 = 0;
    self->f_284 = 0;
    self->f_280 = 0;
    self->sprite0 = new_object(0x24, 0x00454b50, 0x3d89u);
    self->sprite_b = new_object(0x24, 0x00454b50, 0x3d8bu);
    for (s32 i = 0; i < 9; i++) {
        self->sprites[i] = new_object(0x24, 0x00454b50, i + 0x3da4);
    }
}
DECOMP_THISCALL(0x00430b10, Screen_MakeSprites);
#pragma intrinsic(abs)

// 00430c20: once (field at +284h still 0), loads resource 3D8Ah the same way into +284h
// and the result of its method 4 into +280h.
static void Window7_LoadResource(P<u8> self) {
    if (*P<u32>(self + 0x284) == 0) {
        P<u32> r = call_this(0x00446ea0, 0x004855e8, 0x3d8au);
        *P<u32>(self + 0x284) = r;
        *P<u32>(self + 0x280) = call_virtual(r, 4, 0u, 0u);
    }
}
DECOMP_THISCALL(0x00430c20, Window7_LoadResource);

// The window class with vtable 00477E20 (00430c60): objects at +280h/+284h, the pairs at
// +288h/+28Ch and +290h/+294h (a pointer, then its object), the images at +298h, +29Ch (nine)
// and +2C0h, and the flag byte +27Eh.
struct Win477e20 {
    u32 vtbl;
    u8 pad0[0x27e - 4];
    u8 loaded;
    u8 pad1;
    u32 f280, obj284, f288, obj28c, f290, obj294;
    u32 imageA;
    u32 images[9];
    u32 imageB;
};
#pragma function(abs)

// 00430c60: destructor of the window class with vtable 00477E20: when loaded (+27Eh), releases
// the objects at +284h, +28Ch and +294h (virtual slot 8) and the images (00454bc0); then deletes
// each image object (+298h, +2C0h and the nine from +29Ch) and calls the base destructor (00425910).
static void Win477e20_Destroy(P<Win477e20> self) {
    *P<u32>(self) = 0x00477e20;
    if (self->obj284 != 0) {
        call_virtual(self->obj284, 8);
        self->f280 = 0;
    }
    if (self->loaded != 0) {
        call_virtual(self->obj28c, 8);
        self->f288 = 0;
        call_virtual(self->obj294, 8);
        self->f290 = 0;
        call_this(0x00454bc0, self->imageA);
        call_this(0x00454bc0, self->imageB);
        P<u32> img = P<u32>(&self->images[0]);
        s32 n = 9;
        do {
            call_this(0x00454bc0, *img);
            img = img + 1;
        } while (--n != 0);
        self->loaded = 0;
    }
    if (self->imageA != 0) call_virtual(self->imageA, 0, 1u);
    self->imageA = 0;
    if (self->imageB != 0) call_virtual(self->imageB, 0, 1u);
    self->imageB = 0;
    P<u32> img = P<u32>(&self->images[0]);
    s32 n = 9;
    do {
        if (*img != 0) call_virtual(*img, 0, 1u);
        *img = 0;
        img = img + 1;
    } while (--n != 0);
    base_dtor(0x00425910, self);
}
DECOMP_DESTRUCTOR(0x00430c60, Win477e20_Destroy);
static const u32 ShowWindow = 0x0047735c;

static const u32 SetTimer = 0x00477300;  // import table slots
static const u32 ShowCursor = 0x004772c8;

static const u32 SetFocus = 0x00477360;  // import table slots

struct Screen2Win {
    u32 vtable;       // 00
    u32 f04;
    u32 hwnd;         // 08
    u8 pad0c[0xe0];
    u32 timer;        // EC
    u8 pad_f0[0x27d - 0xf0];
    u8 flag27d;       // 27D
};
#pragma intrinsic(abs)

// 00430d70: when the game state at +7C4h of the global 004FD3AC is 2: refreshes
// (00431270, virtual 1Ch, flag +27Dh cleared, 004259C0, 00440310), shows the window
// maximized, hides the cursor completely, takes the focus and starts timer 4Dh (120 ms,
// id stored at +ECh). Otherwise runs 00408130(3).
static void Screen2Win_Open(P<Screen2Win> self) {
    if (*P<s32>(G<u32>(0x004fd3ac) + 0x7c4) != 2) {
        rt_call(0x00408130, 3u);
        return;
    }
    call_this(0x00431270, self);
    call_virtual(self, 0x1c);
    self->flag27d = 0;
    call_this(0x004259c0, self);
    call_this(0x00440310, G<u32>(0x004fd3ac));
    call_import(ShowWindow, self->hwnd, 3u);
    s32 n = call_import(ShowCursor, 0u);
    while (n >= 0) n = call_import(ShowCursor, 0u);
    call_import(SetFocus, self->hwnd);
    self->timer = call_import(SetTimer, self->hwnd, 0x4du, 0x78u, 0u);
}
DECOMP_THISCALL(0x00430d70, Screen2Win_Open);

struct CloseWin {  // the window 00430e00 closes
    u32 vtable;
    u8 pad004[4];
    u32 hwnd;         // +8
    u8 pad00c[0xe0];
    u32 timer;        // +ECh
    u8 pad0f0[0x18d];
    u8 flag27d;       // +27Dh
    u8 loaded;        // +27Eh
    u8 pad27f[9];
    u32 res288;
    u32 res28c;
    u32 res290;
    u32 res294;
    u32 btn298;
    u32 btns[9];      // +29Ch
    u32 btn2c0;
};
#pragma function(abs)
// Rect g_004aad14_Rect;

// 00430e00: closes the window's screen: clears the flag at +27Dh, 00425990, 00440390 when
// the state at +7C4h of 004FD3AC is 2, focuses the window 004AA4A0, runs 00455840 with
// the rectangle at 004AAD14, stops the timer (+ECh); when the resources were loaded
// (+27Eh) releases both objects (slot 8), runs 00454BC0 on the eleven buttons and clears the flag.
static void CloseWin_Close(P<CloseWin> self) {
    self->flag27d = 0;
    call_this(0x00425990, self);
    if (*P<s32>(G<u32>(0x004fd3ac) + 0x7c4) == 2) call_this(0x00440390, G<u32>(0x004fd3ac));
    call_import(0x00477360, *P<u32>(G<u32>(0x004aa4a0) + 8));
    call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
    call_import(0x004772f0, self->hwnd, self->timer);
    self->timer = 0;
    if (self->loaded != 0) {
        call_virtual(self->res28c, 8);
        self->res288 = 0;
        call_virtual(self->res294, 8);
        self->res290 = 0;
        call_this(0x00454bc0, self->btn298);
        call_this(0x00454bc0, self->btn2c0);
        for (u32 i = 0; i < 9; i++) call_this(0x00454bc0, self->btns[i]);
        self->loaded = 0;
    }
}
DECOMP_THISCALL(0x00430e00, CloseWin_Close);

// The rectangle block: a local rect whose address goes to a call, declared in
// a block that opens AFTER the pointers it is filled from were read, lets VC5 move those reads above
// the rect's stores as the original does (declared at function scope it can't).

struct Bitmap16 {
    u8 pad00[0x14];
    u16 width;   // +14h
    u16 height;  // +16h
};
struct Win16 {
    u8 pad00[0xf0];
    Rect area;  // +F0h
    u8 pad100[0x188];
    u32 res288;          // +288h
    P<Bitmap16> res28c;  // +28Ch
};
// 00430ef0: key handler: Enter (0Dh) and Escape (1Bh) draw the resource (+288h) with the area
// rectangle (+F0h) onto the global surface 004FD3C4, using a rectangle the size of the bitmap at
// +28Ch moved right by its width, then pause 150 ms and run 00408130(3); other keys get the
// default handling.
// DECOMP_PLAIN pic
static u32 Win16_Key(P<Win16> self, u32 hwnd, u32 msg, u32 key, u32 lp) {
    if (key != 0xd && key != 0x1b) return call_import(0x00477358, hwnd, msg, key, lp);
    P<Bitmap16> pic = self->res28c;
    u32 res = self->res288;
    {
        StackBuf rb(16);
        P<Rect> r(rb.a);
        r->right = pic->width;
        r->left = 0;
        r->top = 0;
        r->bottom = pic->height;
        call_import(0x00477374, rb.a, r->right, 0u);
        call_this(0x0042b050, res, *P<Rect>(&self->area), G<u32>(0x004fd3c4), *P<Rect>(rb.a), 0u);
    }
    call_import(0x004770c4, 0x96u);
    rt_call(0x00408130, 3u);
    return 0;
}
DECOMP_THISCALL(0x00430ef0, Win16_Key);

// 00430fe0: lays out the side panel after the base layout (00425d30), like its sibling 00441360 (an earlier source file):
// the picture box at +100h placed inside the frame by 00425a50, the 800 x 600 screen at +110h too, then every
// control rectangle derived from the one before, each value read back from the field it was stored to.
struct SidePanelImage {
    u8 pad_0[0x14];
    u16 w;  // +14h
    u16 h;  // +16h
};
struct SidePanelPart {  // a button of the panel
    u32 vtable;
    Rect rect;  // +4
    P<SidePanelImage> image;  // +14h
};
struct SidePanel {
    u8 pad_0[0xd4];
    Rect frame;  // +D4h
    u8 pad_e4[0xf0 - 0xe4];
    Rect title;  // +F0h
    Rect inner;  // +100h
    Rect screen;  // +110h
    Rect area;  // +120h
    Rect info;  // +130h
    Rect first;  // +140h
    Rect second;  // +150h
    Rect rows[7];  // +160h
    u8 pad_1d0[0x260 - 0x1d0];
    Rect side;  // +260h
    u8 pad_270[0x27e - 0x270];
    u8 shown;  // +27Eh
    u8 pad_27f[0x284 - 0x27f];
    P<SidePanelImage> back;  // +284h
    u32 pad_288;
    P<SidePanelImage> title_image;  // +28Ch
    u32 pad_290;
    P<SidePanelImage> info_image;  // +294h
    P<SidePanelPart> row_part;  // +298h
    u8 pad_29c[0x2c0 - 0x29c];
    P<SidePanelPart> close;  // +2C0h
};
static void Panel_LayoutAll(P<SidePanel> self) {
    call_this(0x00425d30, self);
    if (self->shown != 0) {
        Rect box;
        u32 rc = P<Rect>(&self->inner);
        box = self->frame;
        *P<u32>(rc) = 0;
        self->inner.right = self->back->w;
        self->inner.top = 0;
        self->inner.bottom = self->back->h;
        rt_call(0x00425a50, rc, PARAM_ADDR(box, 0));
        *P<Rect>(rc) = box;
        rc = P<Rect>(&self->screen);
        *P<u32>(rc) = 0;
        self->screen.top = 0;
        self->screen.right = 800;
        self->screen.bottom = 600;
        rt_call(0x00425a50, P<Rect>(&self->frame), rc);
        self->area.left = self->screen.left + 0x16;
        self->area.right = self->area.left + 0x242;
        self->area.top = self->screen.top + 0x23;
        self->area.bottom = self->area.top + 0x1b2;
        self->info.left = self->area.right + 0x3b;
        self->info.right = self->info_image->w + self->info.left;
        self->info.top = self->area.top + 0xa;
        self->info.bottom = self->info_image->h + self->info.top;
        self->first.top = self->info.bottom + 0xb;
        self->first.bottom = self->row_part->image->h + self->first.top;
        self->first.left = self->area.right + 0xe;
        self->first.right = self->row_part->image->w + self->first.left;
        self->second.top = self->first.bottom + 0x1e;
        self->second.bottom = self->row_part->image->h + self->second.top;
        self->second.left = self->first.left;
        self->second.right = self->first.right;
        s32 left = 7;
        P<s32> slot = &self->rows[0].top;
        do {
            *slot = slot[-2];
            left--;
            slot[2] = self->row_part->image->h + *slot;
            slot[-1] = self->first.left;
            slot[1] = self->first.right;
            slot += 4;
        } while (left != 0);
        self->side.left = self->area.right + 100;
        self->side.right = self->side.left + 100;
        self->side.bottom = self->area.bottom;
        self->side.top = self->side.bottom - 0x30;
        box.left = self->area.right + 0x14;
        P<SidePanelPart> part = self->close;
        box.right = part->image->w + box.left;
        box.bottom = self->side.bottom - 2;
        box.top = box.bottom - part->image->h;
        part->rect = box;
        self->title.top = self->area.bottom + 0x12;
        self->title.bottom = self->title_image->h + self->title.top;
        self->title.left = self->area.right - 0xc;
        self->title.right = self->title_image->w + self->title.left;
    }
}
DECOMP_THISCALL(0x00430fe0, Panel_LayoutAll);

struct Win15 {
    u32 vtable;  // 0
    u8 pad004[4];
    u32 hwnd;  // 8
    u8 pad00c[224];
    u32 timer;  // EC
    u8 pad0f0[397];
    u8 flag27d;  // 27D
    u8 loaded;  // 27E
    u8 pad27f[9];
    u32 res288;  // 288
    u32 res28c;  // 28C
    u32 res290;  // 290
    u32 res294;  // 294
    u32 btn298;  // 298
    u32 btn29c;  // 29C
    u32 btn2a0;  // 2A0
    u32 btn2a4;  // 2A4
    u32 btn2a8;  // 2A8
    u32 btn2ac;  // 2AC
    u32 btn2b0;  // 2B0
    u32 btn2b4;  // 2B4
    u32 btn2b8;  // 2B8
    u32 btn2bc;  // 2BC
    u32 btn2c0;  // 2C0
};
#pragma intrinsic(abs)

// 00431270: once (flag +27Eh clear), loads resources 3D87h and 3D88h from the table
// 004855E8 (object kept at +28Ch / +294h, the result of its method 4 at +288h / +290h),
// runs 00454BF0 on the eleven buttons (+298h, +2C0h and the nine from +29Ch) and sets the flag.
static void Win15_LoadResources(P<Win15> self) {
    if (self->loaded == 0) {
        P<u32> r = call_this(0x00446ea0, 0x004855e8, 0x3d87u);
        self->res28c = r;
        self->res288 = call_virtual(r, 4, 0u, 0u);
        r = call_this(0x00446ea0, 0x004855e8, 0x3d88u);
        self->res294 = r;
        self->res290 = call_virtual(r, 4, 0u, 0u);
        call_this(0x00454bf0, self->btn298);
        call_this(0x00454bf0, self->btn2c0);
        P<u32> p = (u32)self + 0x29c;
        s32 n = 9;
        do {
            call_this(0x00454bf0, *p);
            p++;
            n--;
        } while (n != 0);
        self->loaded = 1;
    }
}
DECOMP_THISCALL(0x00431270, Win15_LoadResources);

// ---- 00431310: a rectangle built by a constructor, then assigned ----

struct PanelImg {
    u8 pad0[0x14];
    u16 w;  // +14h
    u16 h;  // +16h
};
struct PanelCfg {
    u8 pad0[0xc];
    s32 per_row;  // +0Ch
    u8 pad10[0x7c4 - 0x10];
    s32 state;  // +7C4h
    u8 pad7c8[0x7d0 - 0x7c8];
    s32 sel;  // +7D0h
};
struct Panel {
    u32 vt;
    u32 pad4;
    u32 win;  // +8
    u8 pad0c[0xd4 - 0xc];
    Rect bg_dst;  // +D4h
    u8 pade4[0xf0 - 0xe4];
    Rect piece_dst;  // +F0h
    Rect bg_src;  // +100h
    u8 pad110[0x130 - 0x110];
    Rect strip_dst;  // +130h
    Rect slots[9];  // +140h
    u8 pad1d0[0x27d - 0x1d0];
    u8 drawn;  // +27Dh
    u8 pad27e[2];
    u32 bg;  // +280h
    u32 pad284;
    u32 piece;  // +288h
    P<PanelImg> piece_img;  // +28Ch
    u32 strip;  // +290h
    P<PanelImg> strip_img;  // +294h
    u8 pad298[0x2c0 - 0x298];
    u32 marks;  // +2C0h
};
struct PanelRects {
    Rect strip;
    Rect piece;
};
// A rectangle with the inline constructor the original's Rect class has (this store order, as 00431a10's).
struct RectBuilt {
    s32 left, top, right, bottom;
    RectBuilt(s32 l, s32 t, s32 r, s32 b) { left = l; right = r; top = t; bottom = b; }
};
#pragma function(abs)
// 00431310: redraws the parts of the panel: the background piece (+280h), the frame strip (+290h, its frame
// picked from the value at 7D0h of the object at 4FD3AC) and the piece at +288h, then each of the nine slots at
// +140h (the one at 7D0h first, then the others in order).
// The piece rectangle is ASSIGNED from a constructed one: the constructor's arguments (both image loads) are
// evaluated before any of its four stores, so the stores sink among the argument copy as in the original.
// Written as four field stores, the first two come before the loads (a store, then a load C2 can't tell apart).
static void Panel_Redraw(P<Panel> self, u32 /*unused*/) {
    StackVar<PanelRects> L;
    P<PanelRects> r = P<PanelRects>(L.a);
    call_this(0x0042b050, self->bg, *P<Rect>(&self->bg_dst), G<u32>(0x004fd3c4), *P<Rect>(&self->bg_src), 1u);
    if (G<P<struct PanelCfg> >(0x004fd3ac)->state == 2) call_this(0x004316f0, self, 0u);
    P<PanelImg> img = self->strip_img;
    r->strip.left = 0;
    r->strip.top = 0;
    r->strip.right = img->w;
    r->strip.bottom = img->h;
    s32 sel = G<P<struct PanelCfg> >(0x004fd3ac)->sel;
    s32 per = G<P<struct PanelCfg> >(0x004fd3ac)->per_row;
    call_import(0x00477374, P<Rect>(&r->strip), (sel / per * 3 + sel % per) * img->w, 0u);
    call_this(0x0042b050, self->strip, *P<Rect>(&self->strip_dst), G<u32>(0x004fd3c4), *P<Rect>(&r->strip), 0u);
    *P<RectBuilt>(&r->piece) = RectBuilt(0, 0, self->piece_img->w, self->piece_img->h);
    call_this(0x0042b050, self->piece, *P<Rect>(&self->piece_dst), G<u32>(0x004fd3c4), *P<Rect>(&r->piece), 0u);
    call_this(0x00454c30, self->marks, 0u, 0u);
    call_this(0x00431560, self, *P<Rect>(&self->slots[0]), G<P<struct PanelCfg> >(0x004fd3ac)->sel, 0u);
    s32 cur = G<P<struct PanelCfg> >(0x004fd3ac)->sel;
    u32 k = 1;
    for (s32 i = 0; i < 9; i++) {
        if (cur != i) {
            call_this(0x00431560, self, *P<Rect>(&self->slots[k]), i, 0u);
            k++;
        }
    }
    if (self->drawn == 0) self->drawn = 1;
    call_this(0x00426b90, self, self->win, 0u, 0u, 0u);
}
DECOMP_THISCALL(0x00431310, Panel_Redraw);
// The functions from 00431560 on.

// 00431560: the rectangle is a Rect BY VALUE (as the callers in another source file pass it): area.top
// takes EBP and the name pointer its own frame slot (with four int params it would reuse top's dead parameter slot).
// The mark's x and y are named; y's empty test is a STAND-IN.
struct RowPlayer {  // 4Ch bytes from +518h of the game state 004FD3AC
    u32 active;
    u8 pad4;
    char name[0x47];  // +5
};
struct RowGame {
    u8 pad0[8];
    s32 count;              // +8: players in the game
    u8 padc[0x518 - 0xc];
    RowPlayer players[9];   // +518h
};
struct RowBox { u32 vtbl; Rect area; };  // +4: its rectangle
struct RowPanel {
    u8 pad0[8];
    u32 hwnd;               // +8
    u8 padc[0x270 - 0xc];
    s32 selected;           // +270h
    u8 pad274[0x298 - 0x274];
    P<RowBox> box;          // +298h
};

// 00431560: draws the row of player `index` in `area`: places the row's box there (00454c30: 2 past the
// last player, else 1 when it is the selected row), writes the player's name (DrawTextA 124h, black,
// transparent, font 004855F0) inside the area less 12 by 5, draws the row's mark (00431ed0) at its right
// and redraws the window (00426b90).
static void RowButton_Draw(P<RowPanel> self, Rect area, s32 index, u32 unused) {
    P<RowPlayer> player;
    if (index >= 0) player = &P<RowGame>(G<u32>(0x004fd3ac))->players[index];
    else player = 0u;
    self->box->area = area;
    if (index >= P<RowGame>(G<u32>(0x004fd3ac))->count) {
        call_this(0x00454c30, self->box, 2u, 0u);
        return;
    }
    if (index == self->selected) call_this(0x00454c30, self->box, 1u, 0u);
    else call_this(0x00454c30, self->box, 0u, 0u);
    u32 dc = call_this(0x00426b00, self, self->hwnd);
    u32 oldColor = call_import(0x00477060, dc, 0u);
    u32 oldMode = call_import(0x00477064, dc, 1u);
    u32 oldFont = call_import(0x0047703c, dc, G<u32>(0x004855f0));
    u32 name = (u32)P<char>(player->name);
    s32 len = str_len(name);
    if (len > 0) {
        StackBuf rc(16);
        *P<Rect>(rc.a) = area;
        call_import(0x00477290, rc.a, -12, -5);
        call_import(0x00477348, dc, name, len, rc.a, 0x124u);
    }
    call_import(0x0047703c, dc, oldFont);
    call_import(0x00477060, dc, oldColor);
    call_import(0x00477064, dc, oldMode);
    s32 mark_x = area.right - 0x10;
    s32 mark_y = (area.bottom - area.top) / 2 - 2 + area.top;
    if (mark_y == 0) { } // STAND-IN: a second use so mark_y is the allocator's (EBP, shared with area.top)
    call_this(0x00431ed0, self, dc, mark_x, mark_y, index);
    call_this(0x00426b90, self, self->hwnd, dc, 1u, 0u);
}
DECOMP_THISCALL(0x00431560, RowButton_Draw);

struct GridEntry {  // 4Ch bytes from +518h of the game setup: a player
    u32 used;  // +0: nonzero: taken
    u8 pad4[0x4c - 4];
};
struct GridSetup {  // the game setup at 004FD3AC
    u8 pad0[8];
    s32 count;  // +8: players
    s32 cols;   // +Ch
    s32 rows;   // +10h
    u8 pad14[0x518 - 0x14];
    GridEntry entries[1];  // +518h
};
struct GridPanel {
    u8 pad0[0x100];
    s32 offX;  // +100h
    s32 offY;  // +104h
    u8 pad108[0x120 - 0x108];
    Rect area;  // +120h
    u8 pad130[0x280 - 0x130];
    u32 surface;  // +280h
    u8 pad284[0x29c - 0x284];
    u32 slots[1][3];  // +29Ch: the buttons, 3 per row
};

// 004316f0: draws the grid lines of the panel (horizontal 14h-pixel strips 90h apart, then
// vertical ones C0h apart, one more than there are rows, from the backdrop at +280h) and lays its
// buttons out row by row in C1h x 91h cells starting at the area's corner: each gets its cell, and
// each of the first `count` ones its player's state (2 taken, 1 free) and its labels (00431a10,
// 00431b30).
static void Panel_LayOutGrid(P<GridPanel> self, u32 unused) {
    StackVar<s32> n;
    Rect home = self->area;
    StackBuf a(16);
    StackBuf b(16);
    StackBuf cell(16);
    P<Rect> c = cell.a;
    c->left = home.left;
    c->top = home.top;
    c->bottom = home.top + 0x90;
    s32 right0 = home.left + 0xc0;
    c->right = right0;
    call_import(0x00477354, a.a, P<Rect>(&self->area));
    P<Rect> r = a.a;
    r->left -= 10;
    r->top -= 10;
    r->right += 10;
    r->bottom = r->top + 20;
    call_import(0x00477354, b.a, a.a);
    call_import(0x00477374, b.a, self->offX, self->offY);
    for (s32 i = 0; i <= P<GridSetup>(G<u32>(0x004fd3ac))->rows; i++) {
        call_this(0x0042b050, self->surface, *P<Rect>(a.a), G<u32>(0x004fd3c4), *P<Rect>(b.a), 1u);
        call_import(0x00477374, b.a, 0u, 0x90u);
        call_import(0x00477374, a.a, 0u, 0x90u);
    }
    call_import(0x00477354, a.a, P<Rect>(&self->area));
    r->left -= 10;
    r->top -= 10;
    r->right = r->left + 20;
    r->bottom += 10;
    call_import(0x00477354, b.a, a.a);
    call_import(0x00477374, b.a, self->offX, self->offY);
    for (s32 j = 0; j <= P<GridSetup>(G<u32>(0x004fd3ac))->rows; j++) {
        call_this(0x0042b050, self->surface, *P<Rect>(a.a), G<u32>(0x004fd3c4), *P<Rect>(b.a), 1u);
        call_import(0x00477374, b.a, 0xc0u, 0u);
        call_import(0x00477374, a.a, 0xc0u, 0u);
    }
    *P<s32>(n.a) = 0;
    for (s32 row = 0; row < P<GridSetup>(G<u32>(0x004fd3ac))->rows; row++) {
        for (s32 col = 0; col < P<GridSetup>(G<u32>(0x004fd3ac))->cols; col++) {
            *P<Rect>(self->slots[row][col] + 4) = *c;
            if (*P<s32>(n.a) < P<GridSetup>(G<u32>(0x004fd3ac))->count) {
                if (P<GridSetup>(G<u32>(0x004fd3ac))->entries[*P<s32>(n.a)].used != 0) call_this(0x00454c30, self->slots[row][col], 2u, 0u);
                else call_this(0x00454c30, self->slots[row][col], 1u, 0u);
                call_this(0x00431a10, self, cell.a, n.a);
                call_this(0x00431b30, self, cell.a, n.a);
                *P<s32>(n.a) += 1;
            }
            call_import(0x00477374, cell.a, 0xc1u, 0u);
        }
        call_import(0x00477374, cell.a, 0u, 0x91u);
        c->left = home.left;
        c->right = right0;
    }
}
DECOMP_THISCALL(0x004316f0, Panel_LayOutGrid);
#pragma intrinsic(abs)
