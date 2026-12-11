// obj01_00401f50: object 1 of the game code, functions 00401f50..004028b0; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

// 00401f50: constructor of the screen class with vtable 004773F0: the window base
// (00425870 with the two arguments), then its setup (00401fd0).
static P<u8> Screen4773f0_Construct(P<u8> self, u32 a, u32 b) {
    base_ctor(0x00425870, self, a, b);
    *P<u32>(self) = 0x004773f0;
    call_this(0x00401fd0, self);
    return self;
}
DECOMP_CONSTRUCTOR(0x00401f50, Screen4773f0_Construct);

// 00401fb0: deleting destructor of the class whose destructor step is 00402380.
// DECOMP_COMPILER_MADE M_00401f50: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> ListB_Delete(P<u32> self, u32 flags) {
    call_this(0x00402380, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00401fb0, ListB_Delete);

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

// 00401fd0: resets the tool panel's state and creates its buttons (00454b50 with ids
// 3C04h.. and 3C0Ch or 3C0Dh by the screen size, 3C0Eh per slot, 0 for the rest).
static void ToolPanel_Init(P<ToolPanel> self) {
    self->selected = 0;
    self->visible = 0;
    self->first = 0;
    self->v118 = 0;
    self->count = 0;
    self->v120 = 0;
    self->v124 = 9;
    self->v128 = 0;
    self->shown = 1;
    self->copy_back = 0;
    self->flag110 = 0;
    if (G<s32>(0x004851d8) <= 0x320 && G<s32>(0x00485214) <= 0x258) {
        self->small_screen = 0;
    } else {
        self->small_screen = 1;
    }
    self->buttons[0] = new_object(0x24, 0x00454b50, 0x3c04u);
    self->buttons[1] = new_object(0x24, 0x00454b50, 0x3c09u);
    self->buttons[2] = new_object(0x24, 0x00454b50, 0x3c05u);
    self->buttons[3] = new_object(0x24, 0x00454b50, 0x3c08u);
    self->buttons[4] = new_object(0x24, 0x00454b50, 0x3c0fu);
    self->buttons[5] = new_object(0x24, 0x00454b50, 0x3c06u);
    self->buttons[6] = new_object(0x24, 0x00454b50, 0x3c07u);
    if (self->small_screen == 0) {
        self->buttons[7] = new_object(0x24, 0x00454b50, 0x3c0cu);
    } else {
        self->buttons[7] = new_object(0x24, 0x00454b50, 0x3c0du);
    }
    s32 i;
    for (i = 0; i < 6; i++) {
        self->slot_a[i] = new_object(0x24, 0x00454b50, 0u);
        self->slot_b[i] = new_object(0x24, 0x00454b50, 0x3c0eu);
        self->slot_c[i] = new_object(0x24, 0x00454b50, 0u);
        self->slots[i].name[0] = 0;
    }
    for (i = 0; i < 9; i++) {
        self->extra[i] = new_object(0x24, 0x00454b50, 0u);
    }
    self->enabled[0] = 1;
    self->enabled[1] = 1;
    self->enabled[2] = 1;
    self->enabled[3] = 1;
    self->enabled[4] = 1;
    self->enabled[5] = 1;
    self->v138 = 0;
    self->v130 = 0;
    self->dragging = 0;
}
DECOMP_THISCALL(0x00401fd0, ToolPanel_Init);

// `delete p` of an object with a virtual destructor (slot 0, flag 1), as in an earlier source file.
#ifdef __clang__
#define DELETE_OBJ(p) do { u32 delete_target = (p); if (delete_target != 0) call_virtual(delete_target, 0, 1u); } while (0)
#else
struct DeletedObject {
    virtual ~DeletedObject();
};
#define DELETE_OBJ(p) delete (DeletedObject*)(u32)(p)
#endif

struct Holder402 {  // owner of many child objects, each deleted (virtual 0, flag 1) on destruction
    u32 vtable;
    u8 pad04[0x111 - 4];
    u8 open;            // +111h
    u8 pad112[0x130 - 0x112];
    P<u32> c130;
    u32 pad134;
    P<u32> reader;      // +138h: released through virtual 8
    u8 pad13c[0x148 - 0x13c];
    P<u32> c148, c14c, c150, c154, c158, c15c, c160, c164;
    P<u32> rowA[6];     // +168h
    P<u32> rowB[6];     // +180h
    P<u32> rowC[6];     // +198h
    P<u32> rowD[9];     // +1B0h
};

// Each child is tested and deleted straight from its field (no local for it): with a named local the loop counters lose the
// register race against `this` (weights 2 and -55 against 31); without it `this` falls to -73 and takes EBP as in the original.
#define RELEASE_CHILD(x) if ((x) != 0) { DELETE_OBJ(x); x = (P<u32>)0u; }

// 00402380: destructor of the screen that owns many child objects: closes it if open (00404830),
// releases the reader (virtual 8), then deletes every child, and ends with the base (00425910).
static void Holder402_Destroy(P<Holder402> self) {
    P<u32> reader;
    P<u32> row;
    s32 left;
    *P<u32>(self) = 0x004773f0;
    u8* po = &self->open;  // read through a pointer: the load stays after the vtable store, as in the original
    if (*po != 0) call_this(0x00404830, self);
    reader = self->reader;
    if (reader != 0) {
        call_virtual(reader, 8);
        self->reader = (P<u32>)0u;
    }
    RELEASE_CHILD(self->c148);
    RELEASE_CHILD(self->c14c);
    RELEASE_CHILD(self->c150);
    RELEASE_CHILD(self->c154);
    RELEASE_CHILD(self->c158);
    RELEASE_CHILD(self->c15c);
    RELEASE_CHILD(self->c160);
    row = (P<u32>)((u32)self + 0x198);
    left = 6;
    do {
        RELEASE_CHILD(row[-12]);
        RELEASE_CHILD(row[0]);
        RELEASE_CHILD(row[-6]);
        row++;
        left--;
    } while (left != 0);
    row = (P<u32>)((u32)self + 0x1b0);
    left = 9;
    do {
        RELEASE_CHILD(row[0]);
        row++;
        left--;
    } while (left != 0);
    RELEASE_CHILD(self->c164);
    RELEASE_CHILD(self->c130);
    base_dtor(0x00425910, self);
}
DECOMP_DESTRUCTOR(0x00402380, Holder402_Destroy);

// 00402520: creates the window over the whole desktop with icon 65h (stored at E8h); true on success.
static bool Window_CreateFullDesktop(P<u8> self, u32 arg) {
    StackBuf r(16);
    u32 desktop = call_import(0x00477364);
    call_import(0x00477368, desktop, r.a);
    u32 icon = call_import(0x0047736c, *P<u32>(self + 4), 0x65u);
    *P<u32>(self + 0xe8) = icon;
    P<s32> rc(r.a);
    u32 left = rc[0], top = rc[1];
    u8 ok = call_this<u8>(0x00425b70, self, 0u, arg, left, top, rc[2] - left, rc[3] - top, 0u, icon, 0u, 0x81000000u, 0u);
    return ok != 0 ? true : false;
}
DECOMP_THISCALL(0x00402520, Window_CreateFullDesktop);

struct PendPos { u8 pad[0x10]; u32 x; s32 y; };
static void Win_ShowMax(P<u8> self) {
    call_this(0x00404770, self);
    call_virtual(self, 0x1c);
    call_this(0x004259c0, self);
    call_import(0x0047735c, *P<u32>(self + 8), 3u);
    call_import(0x00477360, *P<u32>(self + 8));
    P<u32> obj = *P<u32>(self + 0x130);
    if (obj != 0) {
        call_virtual(obj, 0x00, 1u);
        *P<u32>(self + 0x130) = 0;
    }
    call_virtual(self, 0x0c, *P<u32>(self + 0x60), *P<u32>(self + 0x64), 0u, 1u);
    *P<u8>(self + 0x110) = 0;
    P<PendPos> pos = G<u32>(0x004fd3b4);
    s32 x = pos->x;
    s32 y = pos->y;
    x = x - (u32)x % *P<u32>(self + 0x11c);
    if (x >= 0 && y >= 0) {
        if (*P<s32>(self + 0x114) != x || *P<s32>(self + 0x128) != y) {
            *P<s32>(self + 0x128) = y;
            *P<s32>(self + 0x118) = y;
            *P<s32>(self + 0x114) = 0;
            call_this(0x00404ac0, self);
            *P<s32>(self + 0x114) = x;
        }
        P<u8> pos2 = G<u32>(0x004fd3b4);
        *P<s32>(pos2 + 0x10) = -1;
        *P<s32>(pos2 + 0x14) = -1;
    }
}
DECOMP_THISCALL(0x00402590, Win_ShowMax);

// 00402660: if the flag at E4h is set: call 00425990, clear the byte at 112h, call 00404830.
static void Obj_ClearPending(P<u8> self) {
    if (self[0xe4] != 0) {
        call_this(0x00425990, self);
        self[0x112] = 0;
        call_this(0x00404830, self);
    }
}
DECOMP_THISCALL(0x00402660, Obj_ClearPending);

struct PagerWin {
    u32 vtbl;
    u8 pad0[4];
    u32 hwnd;
    u8 pad1[0x110 - 0xc];
    u8 f110;
    u8 pad2[3];
    u32 first;
    u32 sel;
    u32 pageSize;
    u8 pad3[0x128 - 0x120];
    u32 cur;
    u8 pad4[0x164 - 0x12c];
    u32 f164;
    u8 pad5[0x1d4 - 0x168];
    u8 canPrev, canNext;
    u8 pad6[2];
    u8 wrapPrev, wrapNext;
};

// 00402690: window message step of the pager: Enter/Esc leave it, the left and right arrows press the
// prev/next button and move by a page (or to the neighboring item when the wrap flag is set).
static u32 Pager_Message(P<PagerWin> self, u32 hwnd, u32 msg, u32 wp, u32 lp) {
    if (self->f110 != 0) return 0;
    switch (wp) {
    case 0xd:
    case 0x1b:
        call_virtual(self, 4);
        rt_call(0x00408130, 3u);
        return 0;
    default:
        return call_import(0x00477358, hwnd, msg, wp, lp);
    case 0x25:
        if (self->canPrev != 1) goto ret;
        call_this(0x00403e80, self, 5u, 0u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_import(0x004770c4, 0x96u);
        call_this(0x00403ba0, self, 5u, 0u);
        if (self->wrapPrev == 1) {
            self->sel = self->cur = self->cur - 1;
            // Two statements: first's memory operand is then numbered before pageSize's (the imul below takes pageSize).
            self->first = call_this(0x00401820, G<u32>(0x004fd3b4), self->sel); self->first = self->first / self->pageSize;
            u32 n = call_this(0x00401810, G<u32>(0x004fd3b4));
            if (n % self->pageSize == 0 && call_this(0x00401810, G<u32>(0x004fd3b4)) > 0u) self->first = self->first - 1;
            self->first = self->first * self->pageSize;
            // STAND-IN: the empty test makes the reloaded cur the allocator's, not a rotation temporary (the next
            // arrow's hwnd then takes EAX, as the original).
            { u32 c = self->cur; if (c == 0) { } call_this(0x00454c30, self->f164, c, 0u); }
            goto done;
        }
        // STAND-IN: the empty test makes first the allocator's (EAX), so pageSize is not a rotation step (ECX).
        { u32 ps = self->pageSize; u32 f = self->first; if (f == 0) { } self->first = f - ps; }
        goto done;
    case 0x27:
        if (self->canNext != 1) goto ret;
        call_this(0x00403e80, self, 6u, 0u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_import(0x004770c4, 0x96u);
        call_this(0x00403ba0, self, 6u, 0u);
        if (self->wrapNext == 1) {
            u32 v = self->cur + 1;
            self->cur = v;
            self->sel = v;
            self->first = 0;
            call_this(0x00454c30, self->f164, v, 0u);
            goto done;
        }
        self->first = self->first + self->pageSize;
    }
done:
    call_this(0x00404ac0, self);
    call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
ret:
    return 0;
}
DECOMP_THISCALL(0x00402690, Pager_Message);

static const u32 CopyRect = 0x00477354;
static const u32 OffsetRect = 0x00477374;

// 004028b0: lays out the panel's buttons and areas for the screen size (+134h: 0 is
// 800x600, 1 is 1024x768) when the panel is shown (+111h): the panel rectangle (+100h)
// centered into the screen (+0D4h, by 00425a50), the background image's rectangle
// (+0ECh) likewise, then each button image's rectangle (+4) at its place, the nine
// buttons from +1B0h stacked down the bar (+164h), and the count of columns at +11Ch.
static void Panel_Layout(P<u8> self) {
    u32 btn;
    s32 n;
    u32 img;
    if (self[0x111] == 0) return;
    call_this(0x00425d30, self);
    StackBuf r(16), size(16);
    switch (*P<u32>(self + 0x134)) {
    case 0: {
        u32 base = self.a + 0x100;
        *P<u32>(base) = 0;
        *P<u32>(self + 0x104) = 0;
        *P<u32>(self + 0x108) = 0x320;
        *P<u32>(self + 0x10c) = 0x258;
        rt_call(0x00425a50, self.a + 0xd4, base);
        call_import(0x00477350, size.a);
        P<Rect>(size.a)->right = *P<u16>(*P<u32>(self + 0x138) + 0x14);
        P<Rect>(size.a)->bottom = *P<u16>(*P<u32>(self + 0x138) + 0x16);
        call_import(CopyRect, self.a + 0xec, self.a + 0xd4);
        rt_call(0x00425a50, size.a, self.a + 0xec);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x148) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x148) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x26cu, 0x20fu);
        *P<Rect>(*P<u32>(self + 0x148) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x14c) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x14c) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x69u, 0x20fu);
        *P<Rect>(*P<u32>(self + 0x14c) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x150) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x150) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x19u, 0x20fu);
        *P<Rect>(*P<u32>(self + 0x150) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x154) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x154) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0xb9u, 0x20fu);
        *P<Rect>(*P<u32>(self + 0x154) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x158) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x158) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x108u, 0x20fu);
        *P<Rect>(*P<u32>(self + 0x158) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x15c) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x15c) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x21eu, 0x20fu);
        *P<Rect>(*P<u32>(self + 0x15c) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x160) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x160) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x2bcu, 0x20fu);
        *P<Rect>(*P<u32>(self + 0x160) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x2f5u, 0xfu);
        img = *P<u32>(self + 0x164);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(img + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(img + 0x14) + 0x16) + P<Rect>(r.a)->top;
        *P<Rect>(img + 4) = *P<Rect>(r.a);
        P<Rect>(r.a)->bottom = (P<Rect>(r.a)->bottom - P<Rect>(r.a)->top) / 9 + P<Rect>(r.a)->top;
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 0x1e;
        btn = self.a + 0x1b0;
        n = 9;
        do {
            *P<Rect>(*P<u32>(btn) + 4) = *P<Rect>(r.a);
            call_import(OffsetRect, r.a, 0u, P<Rect>(r.a)->bottom - P<Rect>(r.a)->top);
            btn += 4;
        } while (--n != 0);
        *P<u32>(self + 0x11c) = 4;
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x2du, 0x22u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x168) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x2du, 0x106u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x16c) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x1beu, 0x22u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x170) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x1beu, 0x106u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x174) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x2du, 0x22u);
        call_import(OffsetRect, r.a, 0u, 0xcbu);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 0x19;
        *P<Rect>(*P<u32>(self + 0x198) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x2du, 0x106u);
        call_import(OffsetRect, r.a, 0u, 0xcbu);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 0x19;
        *P<Rect>(*P<u32>(self + 0x19c) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x1beu, 0x22u);
        call_import(OffsetRect, r.a, 0u, 0xcbu);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 0x19;
        *P<Rect>(*P<u32>(self + 0x1a0) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x1beu, 0x106u);
        call_import(OffsetRect, r.a, 0u, 0xcbu);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 0x19;
        *P<Rect>(*P<u32>(self + 0x1a4) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x2bu, 0x20u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x180) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x2bu, 0x104u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x184) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x1bcu, 0x20u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x188) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x1bcu, 0x104u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x18c) + 4) = *P<Rect>(r.a);
        break;
    }
    case 1: {
        u32 base = self.a + 0x100;
        *P<u32>(base) = 0;
        *P<u32>(self + 0x104) = 0;
        *P<u32>(self + 0x108) = 0x400;
        *P<u32>(self + 0x10c) = 0x300;
        rt_call(0x00425a50, self.a + 0xd4, base);
        call_import(0x00477350, size.a);
        P<Rect>(size.a)->right = *P<u16>(*P<u32>(self + 0x138) + 0x14);
        P<Rect>(size.a)->bottom = *P<u16>(*P<u32>(self + 0x138) + 0x16);
        call_import(CopyRect, self.a + 0xec, self.a + 0xd4);
        rt_call(0x00425a50, size.a, self.a + 0xec);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x148) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x148) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x397u, 0x145u);
        *P<Rect>(*P<u32>(self + 0x148) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x14c) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x14c) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x397u, 0x5eu);
        *P<Rect>(*P<u32>(self + 0x14c) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x150) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x150) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x397u, 0x11u);
        *P<Rect>(*P<u32>(self + 0x150) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x154) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x154) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x397u, 0xabu);
        *P<Rect>(*P<u32>(self + 0x154) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x158) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x158) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x397u, 0xf8u);
        *P<Rect>(*P<u32>(self + 0x158) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x15c) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x15c) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x22u, 0x279u);
        *P<Rect>(*P<u32>(self + 0x15c) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x160) + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x160) + 0x14) + 0x16) + P<Rect>(r.a)->top;
        call_import(OffsetRect, r.a, 0x397u, 0x279u);
        *P<Rect>(*P<u32>(self + 0x160) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x366u, 0x8u);
        img = *P<u32>(self + 0x164);
        P<Rect>(r.a)->right = (u32)*P<u16>(*P<u32>(img + 0x14) + 0x14) + P<Rect>(r.a)->left;
        P<Rect>(r.a)->bottom = (u32)*P<u16>(*P<u32>(img + 0x14) + 0x16) + P<Rect>(r.a)->top;
        *P<Rect>(img + 4) = *P<Rect>(r.a);
        P<Rect>(r.a)->bottom = (P<Rect>(r.a)->bottom - P<Rect>(r.a)->top) / 9 + P<Rect>(r.a)->top;
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 0x1e;
        btn = self.a + 0x1b0;
        n = 9;
        do {
            *P<Rect>(*P<u32>(btn) + 4) = *P<Rect>(r.a);
            call_import(OffsetRect, r.a, 0u, P<Rect>(r.a)->bottom - P<Rect>(r.a)->top);
            btn += 4;
        } while (--n != 0);
        *P<u32>(self + 0x11c) = 6;
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x9du, 0x1bu);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x168) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x9du, 0xffu);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x16c) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x9du, 0x1e3u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x170) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x22eu, 0x1bu);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x174) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x22eu, 0xffu);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x178) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x22eu, 0x1e3u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x17c) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x9du, 0x1bu);
        call_import(OffsetRect, r.a, 0u, 0xc8u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 0x19;
        *P<Rect>(*P<u32>(self + 0x198) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x9du, 0xffu);
        call_import(OffsetRect, r.a, 0u, 0xc8u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 0x19;
        *P<Rect>(*P<u32>(self + 0x19c) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x9du, 0x1e3u);
        call_import(OffsetRect, r.a, 0u, 0xc8u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 0x19;
        *P<Rect>(*P<u32>(self + 0x1a0) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x22eu, 0x1bu);
        call_import(OffsetRect, r.a, 0u, 0xc8u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 0x19;
        *P<Rect>(*P<u32>(self + 0x1a4) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x22eu, 0xffu);
        call_import(OffsetRect, r.a, 0u, 0xc8u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 0x19;
        *P<Rect>(*P<u32>(self + 0x1a8) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x22eu, 0x1e3u);
        call_import(OffsetRect, r.a, 0u, 0xc8u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 0x19;
        *P<Rect>(*P<u32>(self + 0x1ac) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x9bu, 0x19u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x180) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x9bu, 0xfdu);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x184) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x9bu, 0x1e1u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x188) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x22cu, 0x19u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x18c) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x22cu, 0xfdu);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x190) + 4) = *P<Rect>(r.a);
        call_import(CopyRect, r.a, base);
        call_import(OffsetRect, r.a, 0x22cu, 0x1e1u);
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + 300;
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + 200;
        *P<Rect>(*P<u32>(self + 0x194) + 4) = *P<Rect>(r.a);
        break;
    }
    }
}
DECOMP_THISCALL(0x004028b0, Panel_Layout);
