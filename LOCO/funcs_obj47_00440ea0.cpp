// obj47_00440ea0: object 47 of the game code, functions 00440ea0..00441a90; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 00440ea0: writes the 0ACh bytes at +4 to the file "<folder>NetSettings.dat" (0047EB74).
static void NetSettings_Save(P<u8> self) {
    StackBuf path(0x504);
    StackBuf written(4);
    call_import(0x00477370, path.a, 0x0047e8a0u, 0x004a99c8u, 0x0047eb74u);
    u32 h = call_import(0x004770b4, path.a, 0x40000000u, 1u, 0u, 2u, 0x8000000u, 0u);
    if (h != 0xffffffff) {
        if (!call_import(0x004770a4, h, self + 4, 0xacu, written.a, 0u)) {
            call_import(0x004770a0, h);
            return;
        }
        call_import(0x004770a0, h);
    }
}
DECOMP_THISCALL(0x00440ea0, NetSettings_Save);

// 00440f20: constructor of the class with vtable 004781D0: its base (00425870 with the two
// arguments), then its setup (00440fa0).
static P<u8> Obj4781d0_Construct(P<u8> self, u32 a, u32 b) {
    base_ctor(0x00425870, self, a, b);
    *P<u32>(self) = 0x004781d0;
    call_this(0x00440fa0, self);
    return self;
}
DECOMP_CONSTRUCTOR(0x00440f20, Obj4781d0_Construct);

// 00440f80: scalar deleting destructor through 00441190.
// DECOMP_COMPILER_MADE M_00440f20: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Delete_Via00441190(P<u32> self, u8 flags) {
    call_this(0x00441190, self);
    if ((flags & 1) != 0) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00440f80, Delete_Via00441190);

static const u32 CreateSolidBrush = 0x00477070;   // import table slot

struct Board440 {
    u8 pad0[0xe8];
    u8 fe8;             // +E8h
    u8 pade9[3];
    u32 fec;            // +ECh
    u8 ff0;             // +F0h
    u8 padf1[0x140 - 0xf1];
    u32 f140;           // +140h
    u32 f144;           // +144h
    u8 pad148[0x1ac - 0x148];
    u8 f1ac;            // +1ACh
    u8 pad1ad[3];
    u32 part[7];        // +1B0h: seven 24h-byte parts (00454b50 with their ids)
    u32 f1cc;           // +1CCh
    u8 pad1d0[4];
    u32 brush;          // +1D4h
    u32 f1d8;           // +1D8h
    u8 pad1dc[4];
    u8 f1e0, f1e1;      // +1E0h, +1E1h
};

// 00440fa0: sets the board's start values, makes its brush (color A8C4D8h) and its seven parts
// (ids 419h, 41Ah, 417h, 418h, 41Fh, 420h, 421h) and records itself in 00485260.
static void Board440_Init(P<Board440> self) {
    self->fec = 0;
    self->fe8 = 0;
    self->f140 = 3;
    self->ff0 = 0;
    self->f1d8 = 0;
    self->f144 = 0;
    self->f1ac = 0;
    self->f1e0 = 0;
    self->f1e1 = 0;
    self->brush = call_import(CreateSolidBrush, 0xa8c4d8u);
    self->part[0] = new_object(0x24, 0x00454b50, 0x419u);
    self->part[1] = new_object(0x24, 0x00454b50, 0x41au);
    self->part[2] = new_object(0x24, 0x00454b50, 0x417u);
    self->part[3] = new_object(0x24, 0x00454b50, 0x418u);
    self->part[4] = new_object(0x24, 0x00454b50, 0x41fu);
    self->part[5] = new_object(0x24, 0x00454b50, 0x420u);
    self->part[6] = new_object(0x24, 0x00454b50, 0x421u);
    self->f1cc = 0;
    G<u32>(0x00485260) = (u32)self;
}
DECOMP_THISCALL(0x00440fa0, Board440_Init);

struct Win4781d0 {
    u32 vt;
    u32 p4;
    u32 hwnd;
    u8 p0[0x60 - 0xc];
    u32 w, h;
    u8 p1[0xec - 0x68];
    u32 timer;
    u8 text[0x50];
    u32 mode;
    u8 p2[4];
    u8 flag148;
    u8 p3[0x1ac - 0x149];
    u8 live;
    u8 p4b[3];
    u32 btn[7];
    u32 tmpl;
    u32 tmplObj;
    u32 gdi;
    u8 p5[0x1e0 - 0x1d8];
    u8 f1e0;
    u8 f1e1;
};

// 00441190: destructor of the window class with vtable 004781D0: when the flag at +1ACh is
// set it releases the pieces (the object at +1CCh through slot 8, the seven buttons at +1B0h to
// +1C8h through 00454bc0) and clears it; deletes the seven buttons; closes the entry 5015h of the
// table 004855E8 (004472b0, then 00448ee0); deletes the GDI object at +1D4h; then the base class (00425910).
static void Win4781d0_Destroy(P<Win4781d0> self) {
    *P<u32>(self) = 0x004781d0;
    if (self->live != 0) {
        call_virtual(self->tmpl, 0x08);
        call_this(0x00454bc0, self->btn[0]);
        call_this(0x00454bc0, self->btn[1]);
        call_this(0x00454bc0, self->btn[2]);
        call_this(0x00454bc0, self->btn[3]);
        call_this(0x00454bc0, self->btn[4]);
        call_this(0x00454bc0, self->btn[5]);
        call_this(0x00454bc0, self->btn[6]);
        self->live = 0;
    }
    if (self->btn[0] != 0) call_virtual(self->btn[0], 0x00, 1u);
    if (self->btn[1] != 0) call_virtual(self->btn[1], 0x00, 1u);
    if (self->btn[2] != 0) call_virtual(self->btn[2], 0x00, 1u);
    if (self->btn[3] != 0) call_virtual(self->btn[3], 0x00, 1u);
    if (self->btn[4] != 0) call_virtual(self->btn[4], 0x00, 1u);
    if (self->btn[5] != 0) call_virtual(self->btn[5], 0x00, 1u);
    if (self->btn[6] != 0) call_virtual(self->btn[6], 0x00, 1u);
    u32 e = call_this(0x004472b0, 0x004855e8u, 0x5015u);
    if (e != 0) call_this(0x00448ee0, e);
    if (self->gdi != 0) {
        call_import(0x00477048, self->gdi);
        self->gdi = 0;
    }
    base_dtor(0x00425910, self);
}
DECOMP_DESTRUCTOR(0x00441190, Win4781d0_Destroy);

// 004412f0: loads icon 65h into +144h and hands the desktop's client rectangle (as x, y,
// width, height) to 00425b70; true when that succeeds.
static bool Window_CreateOnDesktop(P<u8> self, u32 parent) {
    StackBuf rc(16);
    P<s32> r(rc.a);
    u32 desktop = call_import(0x00477364);
    call_import(0x00477368, desktop, rc.a);
    u32 icon = call_import(0x0047736c, *P<u32>(self + 4), 0x65u);
    *P<u32>(self + 0x144) = icon;
    return call_this<bool>(0x00425b70, self, 0u, parent, r[0], r[1], r[2] - r[0], r[3] - r[1], 0u, icon, 0u, 0x41000000u, 0u) ? true : false;
}
DECOMP_THISCALL(0x004412f0, Window_CreateOnDesktop);

static const u32 OffsetRect = 0x00477374;  // import table slots

struct PanelImage {
    u8 pad_0[0x14];
    u16 w;  // +14h
    u16 h;  // +16h
};
struct PanelPart {  // a button or picture of the panel
    u32 vtable;
    Rect rect;  // +4
    P<PanelImage> image;  // +14h
};
struct Panel {
    u8 pad_0[0xd4];
    Rect frame;  // +D4h
    u8 pad_e4[0x14c - 0xe4];
    Rect inner;  // +14Ch
    Rect text;  // +15Ch
    Rect screen;  // +16Ch
    Rect top_part;  // +17Ch
    Rect second;  // +18Ch
    Rect side;  // +19Ch
    u8 shown;  // +1ACh
    u8 pad_1ad[3];
    P<PanelPart> part_1b0;  // +1B0h
    P<PanelPart> part_1b4;  // +1B4h
    P<PanelPart> part_1b8;  // +1B8h
    P<PanelPart> part_1bc;  // +1BCh
    P<PanelPart> part_1c0;  // +1C0h
    P<PanelPart> part_1c4;  // +1C4h
    P<PanelPart> part_1c8;  // +1C8h
    P<PanelImage> back;  // +1CCh
};

// 00441360: lays out the panel (after 00425d30) when it is shown: the 800x600 screen, its frame and inner area
// placed by 00425a50, then each part's rectangle from the one before and its picture's size; then 00441720.
static void Panel_Layout(P<Panel> self) {
    call_this(0x00425d30, self);
    if (self->shown == 0) return;
    StackBuf box(16);
    self->screen.left = 0;
    self->screen.right = 800;
    self->screen.top = 0;
    self->screen.bottom = 600;
    rt_call(0x00425a50, P<Rect>(&self->frame), P<Rect>(&self->screen));
    *P<Rect>(box.a) = self->frame;
    self->inner.left = 0;
    self->inner.right = self->back->w;
    self->inner.top = 0;
    self->inner.bottom = self->back->h;
    rt_call(0x00425a50, P<Rect>(&self->inner), box.a);
    self->inner = *P<Rect>(box.a);
    P<PanelPart> part = self->part_1c8;
    self->top_part.left = self->screen.left + 0x18;
    self->top_part.right = part->image->w + self->top_part.left;
    self->top_part.top = self->screen.top + 0x24;
    self->top_part.bottom = part->image->h + self->top_part.top;
    part->rect = self->top_part;
    part = self->part_1c4;
    self->second.left = self->top_part.left + 1;
    self->second.right = part->image->w + self->second.left;
    self->second.top = self->top_part.bottom + 6;
    self->second.bottom = part->image->h + self->second.top;
    part->rect = self->second;
    self->side.right = self->screen.right - 0x14;
    self->side.left = self->side.right - 0x64;
    self->side.bottom = self->top_part.bottom + 0x50;
    self->side.top = self->side.bottom - 0x78;
    part = self->part_1b4;
    P<Rect>(box.a)->top = self->top_part.bottom + 0x43;
    P<Rect>(box.a)->bottom = part->image->h + P<Rect>(box.a)->top;
    P<Rect>(box.a)->right = self->top_part.right + 200;
    P<Rect>(box.a)->left = P<Rect>(box.a)->right - part->image->w;
    part->rect = *P<Rect>(box.a);
    P<Rect>(box.a)->top = self->part_1b4->rect.top + 1;
    part = self->part_1b0;
    P<Rect>(box.a)->bottom = part->image->h + P<Rect>(box.a)->top;
    P<Rect>(box.a)->right = self->part_1b4->rect.left;
    P<Rect>(box.a)->left = P<Rect>(box.a)->right - part->image->w;
    part->rect = *P<Rect>(box.a);
    part = self->part_1c0;
    P<Rect>(box.a)->left = 0;
    P<Rect>(box.a)->right = part->image->w;
    P<Rect>(box.a)->bottom = 0;
    P<Rect>(box.a)->top = -part->image->h;
    rt_call(0x00425a50, P<Rect>(&self->top_part), box.a);
    call_import(OffsetRect, box.a, -3, 0x46);
    self->part_1c0->rect = *P<Rect>(box.a);
    part = self->part_1c0;
    self->text.top = part->rect.top + 6;
    self->text.bottom = part->rect.bottom - 10;
    self->text.left = part->rect.left + 0x48;
    self->text.right = part->rect.right - 6;
    P<Rect>(box.a)->left = part->rect.left;
    part = self->part_1b8;
    P<Rect>(box.a)->right = part->image->w + P<Rect>(box.a)->left;
    P<Rect>(box.a)->top = P<Rect>(box.a)->left - self->top_part.left + self->top_part.top;
    P<Rect>(box.a)->bottom = part->image->h + P<Rect>(box.a)->top;
    part->rect = *P<Rect>(box.a);
    part = self->part_1bc;
    P<Rect>(box.a)->top = self->part_1b8->rect.top;
    P<Rect>(box.a)->bottom = part->image->h + P<Rect>(box.a)->top;
    P<Rect>(box.a)->right = self->part_1c0->rect.right;
    P<Rect>(box.a)->left = P<Rect>(box.a)->right - part->image->w;
    part->rect = *P<Rect>(box.a);
    call_this(0x00441720, self);
}
DECOMP_THISCALL(0x00441360, Panel_Layout);

// 00441720: creates the child window (class name at 0047e464, title 004851d0, id 41Fh,
// the rectangle at +15Ch..+168Ch) once, stored at +1D8h, sends it two messages, sets its
// text from +6Ch of the object in 004fd3a8 and subclasses it with 004417e0,
// keeping the old window procedure at +1DCh.
static void Window_CreateChild(P<u8> self) {
    if (*P<u32>(self + 0x1d8) == 0) {
        s32 top = *P<s32>(self + 0x160);
        s32 left = *P<s32>(self + 0x15c);
        u32 wnd = call_import(0x00477328, 0x200u, 0x0047e464u, 0x004851d0u, 0x40000080u, left, top,
                              *P<s32>(self + 0x164) - left, *P<s32>(self + 0x168) - top, *P<u32>(self + 8), 0x41fu,
                              *P<u32>(self + 4), 0u);
        *P<u32>(self + 0x1d8) = wnd;
        if (wnd != 0) {
            call_import(0x00477340, wnd, 0x30u, G<u32>(0x004855f8), 1u);
            call_import(0x00477340, *P<u32>(self + 0x1d8), 0xc5u, 0x40u, 0u);
            call_import(0x00477294, *P<u32>(self + 0x1d8), G<u32>(0x004fd3a8) + 0x6c);
            u32 old = call_import(0x00477314, *P<u32>(self + 0x1d8), 0xfffffffcu, 0x004417e0u);
            *P<u32>(self + 0x1dc) = old;
        }
    }
}
DECOMP_THISCALL(0x00441720, Window_CreateChild);

// 004417e0: window procedure of the subclassed child window (see 00441720): shows the
// standard arrow cursor on a cursor message, passes Enter and Escape key presses
// on to the owner window, and everything else to the original procedure.
static u32 ChildWindow_Proc(u32 wnd, u32 msg, u32 wparam, u32 lparam) {
    u32 m = msg & 0xffff;
    switch (m) {
    case 0x20: {
        u32 cursor = call_import(0x004772e0, 0u, 0x7f01u);
        call_import(0x004772fc, cursor);
        return 1;
    }
    case 0x100:
        if (wparam == 0xd || wparam == 0x1b) {
            call_import(0x00477340, *P<u32>(G<u32>(0x00485260) + 8), 0x100u, wparam, lparam);
            return 0;
        }
    }
    return call_import(0x00477298, *P<u32>(G<u32>(0x00485260) + 0x1dc), wnd, m, wparam, lparam);
}
DECOMP_STDCALL(0x004417e0, ChildWindow_Proc);
struct ListNode { P<ListNode> next; u32 kind; };

// 00441870: opens the window of the class with vtable 004781D0: when the flag at +1ACh is clear, loads
// the template 439h (004855E8, 00446ea0) into +1CCh and its object into +1D0h through slot 4, readies
// the seven buttons (00454bf0) and sets the flag; runs slot 1Ch, scans the list at +10h of
// the global 004FD3A8 (entry kind 2 sets +1E1h, kind 4 sets +1E0h), then focuses the window,
// calls slot 0Ch, tells the entry 5015h (004472b0, 00448d60), starts timer 50h (50 ms),
// sets the mode at +140h to 2, loads text 79h into +F0h and runs 004421d0.
static void Win4781d0_Open(P<Win4781d0> self) {
    self->flag148 = 0;
    if (self->live == 0) {
        P<u32> t = P<u32>(call_this(0x00446ea0, 0x004855e8u, 0x439u));
        self->tmpl = (u32)t;
        u32 r = call_virtual(t, 0x04, 0u, 0u);
        self->tmplObj = r;
        call_this(0x00454bf0, self->btn[0]);
        call_this(0x00454bf0, self->btn[1]);
        call_this(0x00454bf0, self->btn[2]);
        call_this(0x00454bf0, self->btn[3]);
        call_this(0x00454bf0, self->btn[4]);
        call_this(0x00454bf0, self->btn[5]);
        call_this(0x00454bf0, self->btn[6]);
        self->live = 1;
    }
    call_virtual(self, 0x1c);
    for (P<ListNode> n = P<ListNode>(*P<u32>(G<u32>(0x004fd3a8) + 0x10)); n != 0; n = n->next) {
        switch (n->kind) {
        case 2:
            self->f1e1 = 1;
            break;
        case 4:
            self->f1e0 = 1;
            break;
        }
    }
    call_this(0x004259c0, self);
    call_import(0x00477360, self->hwnd);
    call_virtual(self, 0x0c, self->w, self->h, 0u, 1u);
    u32 e = call_this(0x004472b0, 0x004855e8u, 0x5015u);
    if (e != 0) call_this(0x00448d60, e);
    u32 timer = call_import(0x00477300, self->hwnd, 0x50u, 0x32u, 0u);
    self->timer = timer;
    self->mode = 2;
    call_this(0x00447330, 0x004855e8u, 0x79u, self->text, 0x40u);
    call_this(0x004421d0, self);
}
DECOMP_THISCALL(0x00441870, Win4781d0_Open);

// 004419c0: walks the chain at +10h of the object in 004fd3a8 (next at +0, kind
// at +4) and sets the flag at +1E1h for kind 2, +1E0h for kind 4.
static void Obj_FlagsFromChain(P<u8> self) {
    for (P<u32> n = *P<u32>(G<u32>(0x004fd3a8) + 0x10); n != 0; n = n[0]) {
        switch (n[1]) {
        case 2: self[0x1e1] = 1; break;
        case 4: self[0x1e0] = 1; break;
        }
    }
}
DECOMP_THISCALL(0x004419c0, Obj_FlagsFromChain);

// 00441a00: stops the timer (+0ECh) of the window (handle at +8); when the
// parts at +1ACh were created, releases them (virtual slot 8 of the one at +1CCh,
// 00454bc0 on the seven at +1B0..+1C8), then continues with the base (00425990).
static void Window_Close(P<u8> self) {
    call_import(0x004772f0, *P<u32>(self + 8), *P<u32>(self + 0xec));
    if (*P<u8>(self + 0x1ac) != 0) {
        call_virtual(*P<u32>(self + 0x1cc), 0x08);
        call_this(0x00454bc0, *P<u32>(self + 0x1b0));
        call_this(0x00454bc0, *P<u32>(self + 0x1b4));
        call_this(0x00454bc0, *P<u32>(self + 0x1b8));
        call_this(0x00454bc0, *P<u32>(self + 0x1bc));
        call_this(0x00454bc0, *P<u32>(self + 0x1c0));
        call_this(0x00454bc0, *P<u32>(self + 0x1c4));
        call_this(0x00454bc0, *P<u32>(self + 0x1c8));
        *P<u8>(self + 0x1ac) = 0;
    }
    call_this(0x00425990, self);
}
DECOMP_THISCALL(0x00441a00, Window_Close);

// 00441a90: hands the two rectangles (+0D4h and +14Ch) and the value in 004fd3c4 to
// 0042b050 on the object at +1D0h, resets three of the parts (00454c30), runs
// 00441b40, redraws the window (00426b90) and sets the flag at +148h.
static void Window_Refresh(P<u8> self, u32 /*unused*/) {
    call_this(0x0042b050, *P<u32>(self + 0x1d0), *P<Rect>(self + 0xd4), G<u32>(0x004fd3c4), *P<Rect>(self + 0x14c), 1u);
    call_this(0x00454c30, *P<u32>(self + 0x1c8), 0u, 0u);
    call_this(0x00454c30, *P<u32>(self + 0x1b0), 0u, 0u);
    call_this(0x00454c30, *P<u32>(self + 0x1b4), 0u, 0u);
    call_this(0x00441b40, self);
    call_this(0x00426b90, self, *P<u32>(self + 8), 0u, 0u, 0u);
    *P<u8>(self + 0x148) = 1;
}
DECOMP_THISCALL(0x00441a90, Window_Refresh);
