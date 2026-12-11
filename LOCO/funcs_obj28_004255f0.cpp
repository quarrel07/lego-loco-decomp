// obj28_004255f0: object 28 of the game code, functions 004255f0..00426130; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
#include <stdlib.h>

struct ItemDef {
    u8 pad00[0x158];
    u16 count;        // 158
};
struct ItemSlot {
    u32 vtable;       // 00
    s32 kind;         // 04
    u8 pad08[0x1c];
    u32 f24;          // 24
    u8 pad28[4];
    u16 f2c;          // 2C
    u8 pad2e[0x12];
    s32 first;        // 40
    s32 second;       // 44
    u8 pad48[0x11b];
    u8 flag163;       // 163
};
#pragma intrinsic(abs)

// 004255f0: is this slot usable? Needs the flag at +163h, a value at +24h and a
// nonzero 16-bit value at +2Ch; the item looked up with the id at +40h (unless -1) must
// have a nonzero count (+158h) and the item for the id at +44h must be missing or have
// none; and it is not kind C42h while the state at +7C4h of 004FD3AC is 2.
static bool ItemSlot_Usable(P<ItemSlot> self) {
    if (self->flag163 != 0 && self->f24 != 0 && self->f2c != 0) {
        P<ItemDef> a = call_this(0x00446ea0, 0x004855e8, self->first);
        if (self->first == -1 || (a != 0 && a->count != 0)) {
            P<ItemDef> b = call_this(0x00446ea0, 0x004855e8, self->second);
            if ((b == 0 || b->count <= 0) && (self->kind != 0xc42 || *P<s32>(G<u32>(0x004fd3ac) + 0x7c4) != 2)) return true;
        }
    }
    return false;
}
DECOMP_THISCALL(0x004255f0, ItemSlot_Usable);
#pragma pack(1)
struct SheetObj { u32 vtbl; u32 f4; u32 width; u16 height; u8 _e[0x18 - 0xe]; u32 data_a; u32 data_b; };
struct Sheet {
    u8 _0[4];
    u32 id;                 // +04
    u8 _8[8];
    u32 obj;                // +10
    u16 frame_w;            // +14
    u16 frame_h;            // +16
    u8 _18[2];
    u16 count;              // +1A
    u8 _1c[4];
    u32 table;              // +20
    u8 _24[0x48 - 0x24];
    char name[0x158 - 0x48];
    u16 loads;              // +158
    u8 _15a[6];
    u16 frames;             // +160
    u8 _162;
    u8 noname;              // +163
};
#pragma function(abs)
#pragma pack()
static u32 Sheet_Load(P<Sheet> self, u32 a, u32 b) {
    if (self->frames == 0) return 0;
    if (self->obj == 0) {
        self->obj = new_object(0x20, 0x0042a110);
        if (self->obj == 0) return 0;
        call_this(0x0042ab10, self->obj, self.a + 0x48, 0u, a, b);
    }
    P<SheetObj> o = self->obj;
    if (o->data_a == 0 && o->data_b == 0) {
        if (o != 0) call_virtual(o, 0, 1u);
        self->obj = 0;
        return 0;
    }
    self->frame_w = o->width / self->frames;
    self->frame_h = o->height; self->loads = self->loads + 1;
    if (self->noname == 0) call_this(0x0041f8e0, 0x004a99b0u, self->id);
    u32 i = 0;
    if (i < self->count) {
        u32 off = 0;
        do {
            u32 e = call_this(0x004472b0, 0x004855e8u, (s32)*P<s16>(off + self->table + 0xe));
            if (e != 0) call_this(0x00448d60, e);
            i++;
            off += 0x18;
        } while (i < self->count);
    }
    if (self->id == 0x842) call_this(0x00447400, 0x004855e8u, G<u32>(0x004a99b4), 0u);
    return self->obj;
}
DECOMP_THISCALL(0x00425670, Sheet_Load);

// An item of the window of 004257f0 (24 bytes): its id at +0Eh.
struct Win17Item {
    u8 pad0[0xe];
    s16 id;  // +Eh
    u8 pad10[8];
};
struct Win17 {
    u32 vtable;
    u8 pad004[12];
    u32 child;  // +10h
    u8 pad014[4];
    u8 flag18;  // +18h
    u8 pad019[1];
    u16 count;  // +1Ah
    u8 pad01c[4];
    P<Win17Item> items;  // +20h
    u8 pad024[0x158 - 0x24];
    u16 delay;  // +158h
};

// 004257f0: counts down the delay (+158h); when it reaches 0 and the child object (+10h) exists and
// the flag at +18h is not 1: deletes the child and, for each of the +1Ah items, looks the item's id
// up in the table 004855E8 (004472B0) and runs 00448EE0 on what it finds.
static void Win17_Tick(P<Win17> self) {
    if (self->delay > 0) self->delay = self->delay - 1;
    if (self->delay == 0 && self->child != 0 && self->flag18 != 1) {
        u32 c = self->child;
        if (c != 0) call_virtual(c, 0, 1u);
        self->child = 0;
        for (u32 i = 0; i < self->count; i++) {
            u32 o = call_this(0x004472b0, 0x004855e8u, (s32)self->items[i].id);
            if (o != 0) call_this(0x00448ee0, o);
        }
    }
}
DECOMP_THISCALL(0x004257f0, Win17_Tick);

// The window object (vtable 00477C30), as far as its constructor shows.
struct WindowObj {
    u32 vtable;  // 00
    u32 owner;  // 04
    u32 hwnd;  // 08
    u32 f0c;  // 0C
    u32 stringId;  // 10
    u32 f14;  // 14
    u32 f18;  // 18
    u32 f1c;  // 1C
    u32 f20;  // 20
    u32 f24;  // 24
    u32 f28;  // 28
    u32 f2c;  // 2C
    u32 f30;  // 30
    u8 pad34[8];
    u8 flag3c;  // 3C
    u8 flag3d;  // 3D
    u8 pad3e[2];
    u32 f40;  // 40
    u8 flag44;  // 44
    u8 pad45[3];
    u32 f48;  // 48
    u8 pad4c[4];
    u32 f50;  // 50
    u32 f54;  // 54
    u32 f58;  // 58
    u32 f5c;  // 5C
    u32 f60;  // 60
    u8 pad64[4];
    u32 f68;  // 68
    u8 pad6c[8];
    u32 f74;  // 74
    char text[0x33];  // 78
    u8 flagAB;  // AB
    u8 padac[56];
    u8 flagE4;  // E4
};
#pragma intrinsic(abs)

// 00425870: constructor of the window object: clears its fields, stores the owner and a
// string id, and loads that string's text (up to 50 characters) into the name buffer.
static P<WindowObj> Window_Construct(P<WindowObj> self, u32 owner, u32 stringId) {
    *P<u32>(self) = 0x00477c30;
    self->owner = owner;
    self->hwnd = 0;
    self->f0c = 0;
    self->f48 = 0;
    self->f68 = 0;
    self->f60 = 0;
    self->f74 = 0;
    self->flag3c = 0;
    self->f14 = 0;
    self->f20 = 0;
    self->f18 = 0;
    self->f1c = 0;
    self->f24 = 0;
    self->flag3d = 0;
    self->f40 = 0;
    self->f28 = 0;
    self->f2c = 0;
    self->f30 = 0;
    self->flagAB = 0;
    self->stringId = stringId;
    self->f50 = 0;
    self->f58 = 0;
    self->f54 = 0;
    self->f5c = 0;
    call_this(0x00447330, 0x004855e8, stringId, (u32)self + 0x78u, 0x32u);
    self->flagE4 = 0;
    self->flag44 = 0;
    return self;
}
DECOMP_CONSTRUCTOR(0x00425870, Window_Construct);

// 004258f0: deleting form of the destructor that calls 00425910.
// DECOMP_COMPILER_MADE M_00425870: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u8> Window_DestroyDelete(P<u8> self, u32 flags) {
    call_this(0x00425910, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004258f0, Window_DestroyDelete);
#pragma function(abs)

// 00425910: releases what the 477c30 object holds: the three owned objects (+64h, +6Ch, +74h,
// each released through slot 8 with its flag +60h, +68h, +70h cleared), the shared interface
// (+48h flag; the shared count 004FD3D0 drops and at 0 the shared object 004FD3CC is
// released), and clears the byte at +E4h.
static void Obj477c30_Release(P<u8> self) {
    *P<u32>(self) = 0x00477c30;
    if (*(u32*)(self.n() + 0x60) != 0) {
        call_virtual(*P<u32>(self + 0x64), 8);
        *P<u32>(self + 0x64) = 0;
        *P<u32>(self + 0x60) = 0;
    }
    if (*P<u32>(self + 0x68) != 0) {
        call_virtual(*P<u32>(self + 0x6c), 8);
        *P<u32>(self + 0x6c) = 0;
        *P<u32>(self + 0x68) = 0;
    }
    u32 third = *P<u32>(self + 0x74);
    if (third != 0) {
        call_virtual(third, 8);
        *P<u32>(self + 0x74) = 0;
        *P<u32>(self + 0x70) = 0;
    }
    if (*P<u32>(self + 0x48) != 0) {
        G<u32>(0x004fd3d0) -= 1;
        if (G<u32>(0x004fd3d0) == 0 && G<u32>(0x004fd3cc) != 0) {
            call_iface(G<u32>(0x004fd3cc), 8);
            G<u32>(0x004fd3cc) = 0;
            G<u32>(0x004fd3d0) = 0;
        }
        *P<u32>(self + 0x48) = 0;
    }
    *P<u8>(self + 0xe4) = 0;
}
DECOMP_DESTRUCTOR(0x00425910, Obj477c30_Release);
static const u32 KillTimer = 0x004772f0;
static const u32 ShowWindow = 0x0047735c;
#pragma intrinsic(abs)

// 00425990: hides the window (handle at +8) and stops its timer (id at +28h);
// clears the flags at +E4h and +44h.
static void Window_HideAndStopTimer(P<u8> self) {
    call_import(ShowWindow, *P<u32>(self + 8), 0u);
    call_import(KillTimer, *P<u32>(self + 8), *P<u32>(self + 0x28));
    self[0xe4] = 0;
    self[0x44] = 0;
}
DECOMP_THISCALL(0x00425990, Window_HideAndStopTimer);

static const u32 SetTimer = 0x00477300;  // import table slots
static const u32 SetCapture = 0x004772d0;
static const u32 ShowCursor = 0x004772c8;
static const u32 EnableWindow = 0x00477304;

// 004259c0: starts the window's timer (id 43h, 120 ms; the id goes to +28h), captures the
// mouse, hides the cursor completely, runs 00426EB0 and disables the main window,
// shows this window, and sets the flag at +E4h.
struct ModalWin {
    u32 f00, f04, hwnd, f0c, f10, f14, f18, f1c, f20, f24, timer;  // hwnd +8, timer +28h
    u8 pad2c[0x10];
    u8 flag3c;
    u8 pad3d[0xa7];
    u8 flagE4;
};
static void Window_BeginModal(P<ModalWin> self) {
    self->timer = call_import(SetTimer, self->hwnd, 0x43u, 0x78u, 0u);
    self->flag3c = 0;
    call_import(SetCapture, self->hwnd);
    s32 n = call_import(ShowCursor, 0u);
    while (n >= 0) n = call_import(ShowCursor, 0u);
    rt_call(0x0045b940, self->hwnd);
    call_this(0x00426eb0, self, 1u);
    rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
    call_import(EnableWindow, self->hwnd, 0u);
    call_import(ShowWindow, self->hwnd, 5u);
    self->flagE4 = 1;
}
DECOMP_THISCALL(0x004259c0, Window_BeginModal);
#pragma function(abs)

// 00425a50: centers the rectangle `r` inside `outer`, keeping its size.
static void Rect_CenterIn(P<Rect> outer, P<Rect> r) {
    Rect* o = outer.n();
    Rect* t = r.n();
    s32 w = t->right - t->left;
    t->left = (o->right - o->left) / 2 - w / 2 + o->left;
    t->right = w + t->left;
    s32 h = t->bottom - t->top;
    t->top = (o->bottom - o->top) / 2 - h / 2 + o->top;
    t->bottom = h + t->top;
}
DECOMP_CDECL(0x00425a50, Rect_CenterIn);

struct Box {
    s32 left, top, right, bottom;
};

// 00425ac0: maps the point (*x, *y) from the rectangle `from` into the rectangle `to`
// (offset from the left/top, scaled by the size ratio in thousandths, offset again).
// DECOMP_SYMBOLS 48: STAND-IN, register choices of 00425ac0 in this file, in the place of the 232 R's file needs (0-96 match here)
static void Point_MapRect(P<s32> x, P<s32> y, P<Box> from, P<Box> to) {
    s32 ratioX = ((to->right - to->left) * 1000) / (from->right - from->left);
    s32 ratioY = ((to->bottom - to->top) * 1000) / (from->bottom - from->top);
    *x = *x - from->left;
    *y = *y - from->top;
    *x = (*x * ratioX) / 1000;
    *y = (*y * ratioY) / 1000;
    *x = *x + to->left;
    *y = *y + to->top;
}
DECOMP_CDECL(0x00425ac0, Point_MapRect);

// The window object of 00425b70: instance at +4, window at +8, parent at +0Ch, class name at +78h,
// shown flag at +0ABh, position at +0ACh/+0B0h, size at +0B4h/+0B8h.
struct WinObject {
    u32 vtbl;
    u32 instance;
    u32 hwnd;
    u32 parent;
    u8 pad0[0x78 - 0x10];
    u8 className[1];
    u8 pad1[0xab - 0x79];
    u8 shown;
    s32 x, y, w, h;
};

// 00425b70: creates the window: its title is the parent's text (GetWindowText, 100h), the class
// (style `style` or 3, the shared procedure 004272F0, `icon`, class name at +78h) is registered
// (the system's message is formatted and freed when that or the creation fails), and
// CreateWindowEx (style 87000000h) makes it at (x, y) of size w x h under the parent with `menu`.
// With a window: flag +0ABh set, virtual 1Ch, the setup 00425dc0, ShowWindow(`show`), UpdateWindow;
// true. False when there is no window.
static bool WinObject_Create(P<WinObject> self, s32 show, u32 parent, s32 x, s32 y, s32 w, s32 h, u32 menu, u32 icon, u32 style, u32 unused1, u32 unused2) {
    StackBuf msg(4);
    StackBuf wc(0x28);
    StackBuf title(0x100);
    self->hwnd = 0;
    call_import(0x004772c0, parent, title.a, 0x100u);
    self->w = w;
    self->parent = parent;
    self->h = h;
    self->x = x;
    self->y = y;
    mem_set(wc.a, 0, 0x28);
    *P<u32>(wc.a) = 3;
    if (style != 0) *P<u32>(wc.a) = style;
    *P<u32>(wc.a + 4) = 0x004272f0;
    *P<u32>(wc.a + 8) = 0;
    *P<u32>(wc.a + 12) = 0;
    *P<u32>(wc.a + 16) = self->instance;
    *P<u32>(wc.a + 20) = icon;
    *P<u32>(wc.a + 24) = 0;
    *P<u32>(wc.a + 28) = 0;
    *P<u32>(wc.a + 32) = 0;
    *P<u32>(wc.a + 36) = P<u8>(&self->className[0]);
    if ((u16)call_import(0x00477324, wc.a) == 0) {
        u32 err = call_import(0x004770b0);
        if (err != 0) {
            call_import(0x004770ac, 0x1100u, 0u, err, 0x400u, msg.a, 0u, 0u);
            call_import(0x004770a8, *P<u32>(msg.a));
        }
    }
    self->hwnd = call_import(0x00477328, 0u, P<u8>(&self->className[0]), title.a, 0x87000000u, x, y, self->w, self->h, self->parent, menu, self->instance, self);
    if (self->hwnd == 0) {
        call_import(0x004770ac, 0x1100u, 0u, call_import(0x004770b0), 0x400u, msg.a, 0u, 0u);
        call_import(0x004770a8, *P<u32>(msg.a));
    }
    if (self->hwnd == 0) return false;
    self->shown = 1;
    call_virtual(self, 0x1c);
    call_this(0x00425dc0, self);
    call_import(0x0047735c, self->hwnd, show);
    call_import(0x0047730c, self->hwnd);
    return true;
}
DECOMP_THISCALL(0x00425b70, WinObject_Create);
static const u32 GetClientRect = 0x00477368;

struct Win18 {
    u32 vtable;       // 00
    u32 f04;
    u32 hwnd;         // 08
    u8 pad0c[0x9f];
    u8 flagAB;        // AB
    u8 padac[8];
    s32 f_b4;         // B4
    s32 f_b8;         // B8
    s32 f_bc;         // BC
    s32 f_c0;         // C0
    Rect client;      // C4
    Rect saved;       // D4
};
#pragma intrinsic(abs)

// 00425d30: when the flag at +ABh is set: reads the window's client rectangle (+C4h), keeps
// its size at +B4h/+B8h, copies it to +D4h and keeps that rectangle's size at +BCh/+C0h.
static void Win18_UpdateClient(P<Win18> self) {
    if (self->flagAB != 0) {
        P<Rect> r = (u32)self + 0xc4;
        call_import(GetClientRect, self->hwnd, (u32)r);
        self->f_b4 = self->client.right - r->left;
        self->f_b8 = self->client.bottom - self->client.top;
        self->saved = *r;
        self->f_bc = self->saved.right - self->saved.left;
        self->f_c0 = self->saved.bottom - self->saved.top;
    }
}
DECOMP_THISCALL(0x00425d30, Win18_UpdateClient);

// The image object of 00425dc0: width and height words at +14h/+16h, a word at +160h.
struct ImageInfo {
    u8 pad0[0x14];
    u16 w, h;
    u8 pad1[0x160 - 0x18];
    u16 f160;
};
// The window of 00425dc0: three pictures (each: the loaded object, then what its slot 4 gave), sizes
// at +18h.. and the shared surface at +48h.
struct ImageWindow {
    u8 pad0[0x18];
    u32 w, h, f20;
    u8 pad1[0x48 - 0x24];
    u32 shared;
    u8 pad2[0x60 - 0x4c];
    u32 pic1;
    P<ImageInfo> src1;
    u32 pic2;
    u32 src2;
    u32 pic3;
    u32 src3;
};
#pragma function(abs)

// 00425dc0: loads the three pictures (1400h, 1403h, 1402h; slot 4 of each with 0, 0) and takes the
// first's width, height and +160h; creates the shared surface once (a 100h x 100h one of type 840h,
// noted by 004014e0, 0045B9B0 and 0045BA50, counted at 004FD3D0) and keeps it at +48h.
static void ImageWindow_Init(P<ImageWindow> self) {
    StackBuf desc(0x7c);
    u16 sa, sb;
    u32 obj = call_this(0x00446ea0, 0x004855e8u, 0x1400u);
    self->src1 = obj;
    if (obj != 0) {
        self->pic1 = call_virtual(obj, 4, 0u, 0u);
        self->w = self->src1->w;
        self->h = self->src1->h;
        self->f20 = self->src1->f160;
    }
    obj = call_this(0x00446ea0, 0x004855e8u, 0x1403u);
    self->src2 = obj;
    if (obj != 0) self->pic2 = call_virtual(obj, 4, 0u, 0u);
    obj = call_this(0x00446ea0, 0x004855e8u, 0x1402u);
    self->src3 = obj;
    if (obj != 0) self->pic3 = call_virtual(obj, 4, 0u, 0u);
    if (G<u32>(0x004fd3cc) == 0) {
        mem_set(desc.a, 0, 0x7c);
        *P<u32>(desc.a + 12) = 0x100;
        *P<u32>(desc.a + 8) = 0x100;
        *P<u32>(desc.a) = 0x7c;
        *P<u32>(desc.a + 0x68) = 0x840;
        *P<u32>(desc.a + 4) = 7;
        if (call_iface(G<u32>(0x00485440), 0x18, desc.a, 0x004fd3ccu, 0u) != 0) call_import(0x00477090, 0x0047e878u);
        rt_call(0x004014e0, G<u32>(0x004fd3cc), PARAM_ADDR(sa, 0), PARAM_ADDR(sb, 0));
        rt_call(0x0045b9b0, G<u32>(0x004fd3cc), desc.a, 0u);
        rt_call(0x0045ba50, G<u32>(0x004fd3cc), desc.a);
    }
    self->shared = G<u32>(0x004fd3cc);
    G<u32>(0x004fd3d0) += 1;
}
DECOMP_THISCALL(0x00425dc0, ImageWindow_Init);

static const u32 ReleaseCapture = 0x004772dc;  // import table slot
#pragma intrinsic(abs)

// 00425f20: switches the mouse mode: with flag 0 the window captures the mouse and the
// cursor is hidden completely (flag +3Ch cleared); otherwise the capture is released and
// the cursor shown again (flag set). Both ways run 00426EB0 between two 0045B940 calls.
static void ModalWin_SetMouseMode(P<ModalWin> self, u8 show) {
    if (show != 0) {
        self->flag3c = 1;
        call_import(ReleaseCapture);
        s32 n = call_import(ShowCursor, 1u);
        while (n < 0) n = call_import(ShowCursor, 1u);
        rt_call(0x0045b940, self->hwnd);
        call_this(0x00426eb0, self, 1u);
        rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
        return;
    }
    self->flag3c = 0;
    call_import(SetCapture, self->hwnd);
    s32 n = call_import(ShowCursor, 0u);
    while (n >= 0) n = call_import(ShowCursor, 0u);
    rt_call(0x0045b940, self->hwnd);
    call_this(0x00426eb0, self, 1u);
    rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
}
DECOMP_THISCALL(0x00425f20, ModalWin_SetMouseMode);

// 00425fd0: calls virtual method 10h with the object's own arguments, the 16-bit
// value at +160h of param_2, and a point built from the shorts at +32h/+34h.
static void Obj_CallWithPoint(P<u8> self, u32 a, P<u8> other, u32 b, u32 c) {
    s32 pt[2];
    pt[0] = *P<s16>(other + 0x32);
    pt[1] = *P<s16>(other + 0x34);
    call_virtual(self, 0x10, a, (u32)*P<u16>(other + 0x160), PARAM_ADDR(pt, 0), b, c);
}
DECOMP_THISCALL(0x00425fd0, Obj_CallWithPoint);

struct AnimImage {
    u8 pad0[8];
    u32 width;   // +8
    u32 height;  // +0Ch
};
struct AnimWindow {
    u8 pad0[8];
    u32 hwnd;  // +8
    u8 padc[8];
    P<AnimImage> image;  // +14h
    u32 frameW;   // +18h
    u32 frameH;   // +1Ch
    u32 divisor;  // +20h
    u32 frame;    // +24h
    u32 timer;    // +28h
    s32 pointX;   // +2Ch
    s32 pointY;   // +30h
    u8 pad34[8];
    u8 systemPointer;  // +3Ch
    u8 pad3d[0x50 - 0x3d];
    u32 f50, f54, f58, f5c;  // +50h..+5Ch
    u8 pad60[0x10];
    P<AnimImage> otherImage;  // +70h
};
#pragma function(abs)
// 00426020: shows `img` (cut into `div` frames when div is set) with the start point `pt`: when it
// changes, resets the frame, point and frame size; `clear` zeroes +50h..+5Ch; `redraw` (with the
// pointer the game's own) runs the redraw 00426EB0 between 0045B940 calls; and restarts the timer
// 43h (50 ms when it is the +70h image, else 120 ms) while there is one.
static void AnimWindow_Show(P<AnimWindow> self, P<AnimImage> img, u32 div, P<s32> pt, s8 clear, s8 redraw) {
    u8 keep = 1;
    if (self->image == img && img == 0u) return;
    if (self->image != img) {
        self->image = img;
        self->divisor = div;
        self->frame = 0;
        if (pt != 0u) {
            self->pointX = pt[0];
            self->pointY = pt[1];
        } else {
            self->pointX = 0;
            self->pointY = 0;
        }
        if (img != 0u) {
            if (div != 0) self->frameW = img->width / div;
            else self->frameW = img->width;
            self->frameH = img->height;
        } else {
            self->frameW = 0;
            self->frameH = 0;
        }
    }
    if (clear != 0) {
        keep = 0;
        self->f50 = 0;
        self->f58 = 0;
        self->f54 = 0;
        self->f5c = 0;
    }
    if (redraw != 0 && self->systemPointer == 0) {
        rt_call(0x0045b940, self->hwnd);
        call_this(0x00426eb0, self, (u8)keep);
        rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
    }
    if (self->image != 0u) {
        if (self->image == self->otherImage) {
            call_import(0x004772f0, self->hwnd, self->timer);
            self->timer = call_import(0x00477300, self->hwnd, 0x43u, 0x32u, 0u);
        } else {
            call_import(0x004772f0, self->hwnd, self->timer);
            self->timer = call_import(0x00477300, self->hwnd, 0x43u, 0x78u, 0u);
        }
    }
}
DECOMP_THISCALL(0x00426020, AnimWindow_Show);
#pragma intrinsic(abs)

// 00426130: a message handler that does nothing.
static void Handler_Nothing(P<u8> self, u32 a) {}
DECOMP_THISCALL(0x00426130, Handler_Nothing);
