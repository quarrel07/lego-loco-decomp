// obj30_00427370: object 30 of the game code, functions 00427370..004290a0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
#include <stdlib.h>

struct OwnerWin {
    u32 vt;
    u32 kind;
    u8 p0[0xe0 - 8];
    u8 fe0;
    u8 p1[0x2ea - 0xe1];
    u8 f2ea;
    u8 p2[0x498 - 0x2eb];
    u32 f498;
    u16 f49c;
    u16 p3;
    u32 f4a0, f4a4, f4a8, f4ac, f4b0, f4b4, f4b8, f4bc;
    u32 w4c0[6];
    u32 f4d8, f4dc;
};
// 00427370: constructor of the owner window class (vtable 00477CC8): its base (004544e0), the members at
// +3F0h (00405790 with -1, -1, 0, 0) and +478h (0042a110), then kind 0Ch at +4 and its fields cleared.
static P<u8> Owner_Construct(P<u8> self) {
    base_ctor(0x004544e0, self);
    member_ctor(0x00405790, self + 0x3f0, 0xffffffffu, 0xffffffffu, 0u, 0u);
    member_ctor(0x0042a110, self + 0x478);
    P<OwnerWin> w(self.a);
    *P<u32>(self) = 0x00477cc8;
    w->f49c = 0;
    for (s32 i = 0; i < 6; i++) w->w4c0[i] = 0;
    w->kind = 0xc;
    w->f4a8 = 0;
    w->f4b8 = 0;
    w->f4b4 = 0;
    w->f4b0 = 0;
    w->f4a4 = 0;
    w->f4a0 = 0;
    w->f4bc = 0;
    w->f4dc = 0;
    w->f4d8 = 0;
    w->fe0 = 0;
    w->f2ea = 0;
    w->f498 = 0;
    return self;
}
DECOMP_CONSTRUCTOR(0x00427370, Owner_Construct);
#pragma intrinsic(abs)

// 00427440: deleting form of the destructor that calls 00427460.
// DECOMP_COMPILER_MADE M_00427370: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u8> Window2_DestroyDelete(P<u8> self, u32 flags) {
    call_this(0x00427460, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00427440, Window2_DestroyDelete);

// 00427460: destructor of the window class with vtable 00477CC8: deletes the child list at
// +4D8h (next at +22Ch, slot 0 with 1), closes itself and the part at +3F0h (slot 18h), runs
// 00454630, then destroys the members at +478h (0042A370) and +3F0h (00405870) and the base
// (004545A0).
struct ChildNode { u8 _0[0x22c]; P<ChildNode> next; };
struct ChildWin { u32 vtbl; u8 _4[0x4d8 - 4]; P<ChildNode> children; };
#pragma function(abs)
static void Win477cc8_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477cc8;
    P<ChildWin> win = self;
    P<ChildNode> node = win->children;
    while (node != 0) {
        win->children = node->next;
        if (node != 0) call_virtual(node, 0, 1u);
        node = win->children;
    }
    call_virtual(self, 0x18, 0u, -1, 0u);
    call_virtual(self + 0x3f0, 0x18, 0u, -1, 0u);
    call_this(0x00454630, self);
    member_dtor(0x0042a370, self + 0x478);
    member_dtor(0x00405870, self + 0x3f0);
    base_dtor(0x004545a0, self);
}
DECOMP_DESTRUCTOR(0x00427460, Win477cc8_Destroy);
#pragma intrinsic(abs)

// 00427520: deletes every object of the chain starting at +4D8h (next link at +22Ch of
// each), then runs virtual method 18h (0, -1, 0) on this object and on the one embedded
// at +3F0h, and finishes with 00454630.
static void Window2_ReleaseChain(P<u8> self) {
    P<u8> n = *P<u32>(self + 0x4d8);
    while (n) {
        *P<u32>(self + 0x4d8) = *P<u32>(n + 0x22c);
        if (n) call_virtual(n, 0, 1u);
        n = *P<u32>(self + 0x4d8);
    }
    call_virtual(self, 0x18, 0u, 0xffffffffu, 0u);
    call_virtual(self + 0x3f0, 0x18, 0u, 0xffffffffu, 0u);
    call_this(0x00454630, self);
}
DECOMP_THISCALL(0x00427520, Window2_ReleaseChain);
#pragma function(abs)
// 00427580 Screen_CreateChildren: no stand-in.
// Three forms: `ok = A && B; if (ok) {..} return ok;` (ok one variable kept in its frame slot; the original's
// separate failure exit stores 0 after `pop edi`); the button loop as `for (s16 i = 0; i < 6; i++)` indexing the
// slots and `i * 0x19` (an s16 counter keeps C2's down count in memory instead of testing the strength-reduced
// offset, and frees EBX for the offset); the first zero in EDI then shares rec's register.
// 00427580: creates the child objects of the screen from the resource records 2C00h..2C13h: the ones that have
// a role are remembered in the slots from 4A0h on (the six buttons at 4C0h are spaced 19h pixels apart); returns
// false when the first two virtual initializations (slot 18h) fail.
static bool Screen_CreateChildren(P<u8> self) {
    bool ok;
    u32 rec = 0;
    ok = call_virtual<bool>(self, 0x18, 0x2c00u, 0xffffffffu, rec) &&
        call_virtual<bool>(self + 0x3f0, 0x18, 0x2c01u, 0xffffffffu, rec);
    if (ok) {
        if (*P<u32>(self + 0xd0) == rec) {
            *P<u32>(self + 0x4b0) = rec;
            *P<u32>(self + 0x4a4) = rec;
            *P<u32>(self + 0x4a0) = rec;
            u32 id = 0x2c00;
            for (int n = 0x14; n != 0; n--, id++) {
                rec = call_this(0x00446ea0, 0x004855e8u, id);
                if (rec != 0 && call_this<bool>(0x004255f0, rec)) {
                    switch (*P<u32>(rec + 4)) {
                    case 0x2c02:
                        *P<u32>(self + 0x4a0) = call_this(0x004546d0, self, rec, 0u, 0u);
                        break;
                    case 0x2c03:
                        *P<u32>(self + 0x4a4) = call_this(0x004546d0, self, rec, 0u, 0u);
                        break;
                    case 0x2c05:
                        *P<u32>(self + 0x4a8) = call_this(0x004546d0, self, rec, 0u, 0u);
                        break;
                    case 0x2c0c:
                        *P<u32>(self + 0x4ac) = call_this(0x004546d0, self, rec, 0u, 0u);
                        break;
                    case 0x2c04: {
                        u32 o = call_this(0x004546d0, self, rec, 0u, 0u);
                        *P<u32>(self + 0x4b0) = o;
                        *P<u32>(self + 0xdc) = o;
                        break;
                    }
                    case 0x2c09: {
                        u32 b = call_this(0x004546d0, self, rec, 0u, 10u);
                        *P<u32>(self + 0x4bc) = b;
                        call_virtual(b, 0x0c, 0xbu, 0x82u);
                        *P<u8>(*P<u32>(self + 0x4bc) + 0x58) = 1;
                        call_this(0x00449070, *P<u32>(self + 0x4bc), 0x004851d0u);
                        for (s16 i = 0; i < 6; i++) {
                            u32 c = call_this(0x004546d0, self, rec, 0u, 10u);
                            P<u32>(self + 0x4c0)[i] = c;
                            if (c != 0) call_virtual(c, 0x0c, *P<u32>(c + 8), *P<u32>(c + 0xc) + i * 0x19);
                        }
                        break;
                    }
                    case 0x2c07:
                        *P<u32>(self + 0x4b4) = call_this(0x004546d0, self, rec, 0u, 0u);
                        break;
                    case 0x2c08:
                        *P<u32>(self + 0x4b8) = call_this(0x004546d0, self, rec, 0u, 0u);
                        break;
                    default:
                        call_this(0x004546d0, self, rec, 0u, 0u);
                        break;
                    }
                }
            }
        }
    }
    return ok;
}
DECOMP_THISCALL(0x00427580, Screen_CreateChildren);

struct FileDialog {
    u8 pad0[0x38];
    s32 openTime;    // 38
    u8 pad3c[0x4c];
    u8 shown;       // 88
    u8 pad89[0x24];
    u8 recent;      // ad
    u8 padae[0x26];
    u32 arg;         // d4
    u32 activeTab;   // d8
    u8 paddc[0x3c0];
    u16 mode;        // 49c
    u8 pad49e[0x2];
    u32 tab0;        // 4a0
    u32 tab1;        // 4a4
    u32 tab2;        // 4a8
    u32 tab3;        // 4ac
    u32 okButton;    // 4b0
    u8 pad4b4[0x8];
    u32 nameBox;     // 4bc
    u32 listEntry;   // 4c0
    u8 pad4c4[0x10];
    u32 list;        // 4d4
    u32 firstEntry;  // 4d8
    u32 current;     // 4dc
};

// 004277d0: switches the file dialog to page `mode` (0 closes it, 1 the start page, 2-5
// the pages of tabs 4A0h-4ACh): stores `arg` at +0D4h and the mode at +49Ch, opens the
// window (virtual 18h) and lays out the tab buttons; pages 2-5 fill the name box (+4BCh,
// from the path at +0E0h on pages 2 and 3, empty on 4 and 5) and step the list (00429850)
// forward or back until its entry (+4C0h) sorts next to the name. Then marks the dialog
// as recently opened (+0ADh) while it is shown. False when the window can't be opened.
static bool FileDialog_SetPage(P<FileDialog> self, u32 arg, u16 mode) {
    StackBuf buf(261);
    u32 next;
    *P<u8>(buf.a) = G<u8>(0x004851d0);
    mem_set(buf.a + 1, 0, 260);
    self->arg = arg;
    switch (mode) {
    case 0:
        call_virtual(self, 4);
        self->shown = 0;
        G<u32>(0x004fd3e0) = (u32)P<u8>(&G<u8>(0x004aa5b8));
        call_this(0x0044ab80, 0x004aa5b8u);
        self->mode = mode;
        break;
    case 1: {
        self->shown = 1;
        G<u32>(0x004fd3e0) = self.a;
        self->mode = mode;
        bool ok;
        if (call_virtual<bool>(self, 0x18, 0x2c00u, 0u, 1u) && call_virtual<bool>(self.a + 0x3f0, 0x18, 0x2c01u, 0xffffffffu, 0u)) ok = true;
        else ok = false;
        call_this(0x00447930, 0x004855e8u, 0x502du);
        if (!ok) return false;
        call_virtual(self->tab0, 0xc, 0x14u, 0x21u);
        call_virtual(self->tab1, 0xc, 0xe9u, 0x21u);
        call_virtual(self->tab2, 0xc, 0x14u, 0x92u);
        call_virtual(self->okButton, 0xc, 0xe9u, 0x92u);
        self->activeTab = self->okButton;
        *P<u8>(self->tab1 + 0x56) = 1;
        *P<u8>(self->tab0 + 0x56) = 1;
        *P<u8>(self->tab2 + 0x56) = 1;
        *P<u8>(self->tab3 + 0x56) = 0;
        *P<u8>(self->nameBox + 0x56) = 0;
        call_this(0x00429490, self);
        call_this(0x0041d9b0, 0x004a9990u, 0x0047e2a0u);
        break;
    }
    case 2:
        self->shown = 1;
        G<u32>(0x004fd3e0) = self.a;
        self->mode = mode;
        if (!call_virtual<bool>(self, 0x18, 0x2c06u, 0u, 1u)) return false;
        self->activeTab = self->tab0;
        *P<u8>(self->tab1 + 0x56) = 0;
        *P<u8>(self->tab0 + 0x56) = 1;
        *P<u8>(self->tab2 + 0x56) = 0;
        *P<u8>(self->tab3 + 0x56) = 0;
        call_virtual(self->tab0, 0xc, 10u, 0x9du);
        call_virtual(self->tab0, 0x20);
        call_virtual(self->okButton, 0xc, 0x51u, 0x9du);
        call_this(0x00429850, self, self->firstEntry);
        rt_call(0x004678a0, self.a + 0xe0, 0u, 0u, buf.a, 0u);
        call_this(0x00449070, self->nameBox, buf.a);
        *P<u8>(self->nameBox + 0x56) = 1;
        call_virtual(self->nameBox, 0x20);
        while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) > 0 &&
               (next = *P<u32>(self->current + 0x228)) != 0)
            call_this(0x00429850, self, next);
        while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) < 0 &&
               call_this(0x004490e0, self->list) > 0u)
            call_this(0x00429850, self, *P<u32>(self->current + 0x22c));
        break;
    case 3:
        self->shown = 1;
        self->mode = mode;
        if (!call_virtual<bool>(self, 0x18, 0x2c06u, 0u, 1u)) return false;
        self->activeTab = self->tab1;
        *P<u8>(self->tab0 + 0x56) = 0;
        *P<u8>(self->tab1 + 0x56) = 1;
        *P<u8>(self->tab2 + 0x56) = 0;
        *P<u8>(self->tab3 + 0x56) = 0;
        call_virtual(self->tab1, 0xc, 10u, 0x9du);
        call_virtual(self->tab1, 0x20);
        call_virtual(self->okButton, 0xc, 0x51u, 0x9du);
        call_this(0x00429850, self, self->firstEntry);
        rt_call(0x004678a0, self.a + 0xe0, 0u, 0u, buf.a, 0u);
        call_this(0x00449070, self->nameBox, buf.a);
        *P<u8>(self->nameBox + 0x56) = 1;
        call_virtual(self->nameBox, 0x20);
        while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) > 0 &&
               (next = *P<u32>(self->current + 0x228)) != 0)
            call_this(0x00429850, self, next);
        while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) < 0 &&
               call_this(0x004490e0, self->list) > 0u)
            call_this(0x00429850, self, *P<u32>(self->current + 0x22c));
        break;
    case 4:
        self->shown = 1;
        self->mode = mode;
        if (!call_virtual<bool>(self, 0x18, 0x2c06u, 0u, 1u)) return false;
        self->activeTab = self->tab2;
        *P<u8>(self->tab1 + 0x56) = 0;
        *P<u8>(self->tab0 + 0x56) = 0;
        *P<u8>(self->tab2 + 0x56) = 1;
        *P<u8>(self->tab3 + 0x56) = 0;
        call_virtual(self->tab2, 0xc, 10u, 0x9du);
        call_virtual(self->tab2, 0x20);
        call_virtual(self->okButton, 0xc, 0x51u, 0x9du);
        call_this(0x00429850, self, self->firstEntry);
        call_this(0x00449070, self->nameBox, 0x004851d0u);
        *P<u8>(self->nameBox + 0x56) = 1;
        call_virtual(self->nameBox, 0x20);
        while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) > 0 &&
               (next = *P<u32>(self->current + 0x228)) != 0)
            call_this(0x00429850, self, next);
        while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) < 0 &&
               call_this(0x004490e0, self->list) > 0u)
            call_this(0x00429850, self, *P<u32>(self->current + 0x22c));
        break;
    case 5:
        self->shown = 1;
        self->mode = mode;
        G<u32>(0x004fd3e0) = self.a;
        if (!call_virtual<bool>(self, 0x18, 0x2c06u, 0u, 1u)) return false;
        self->activeTab = self->tab3;
        *P<u8>(self->tab1 + 0x56) = 0;
        *P<u8>(self->tab0 + 0x56) = 0;
        *P<u8>(self->tab2 + 0x56) = 0;
        *P<u8>(self->tab3 + 0x56) = 1;
        call_virtual(self->tab3, 0xc, 10u, 0x9du);
        call_virtual(self->tab3, 0x20);
        call_virtual(self->okButton, 0xc, 0x51u, 0x9du);
        call_this(0x00429490, self);
        call_this(0x00429850, self, self->firstEntry);
        call_this(0x00449070, self->nameBox, 0x004851d0u);
        *P<u8>(self->nameBox + 0x56) = 1;
        call_virtual(self->nameBox, 0x20);
        while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) > 0 &&
               (next = *P<u32>(self->current + 0x228)) != 0)
            call_this(0x00429850, self, next);
        while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) < 0 &&
               call_this(0x004490e0, self->list) > 0u)
            call_this(0x00429850, self, *P<u32>(self->current + 0x22c));
        break;
    }
    if (self->shown == 1) {
        if (G<s32>(0x004aa5c8) > G<s32>(0x004aad0c) - self->openTime) {
            self->recent = 1;
            return true;
        }
        self->recent = 0;
    }
    return true;
}
DECOMP_THISCALL(0x004277d0, FileDialog_SetPage);

struct PanelItem { u8 p[0x28]; P<PanelItem> next; };
struct Panel4282 { u32 vt; u8 p0[0xd0 - 4]; P<PanelItem> first; u8 p1[0x3f0 - 0xd4]; u8 sub[0x28]; s32 state; };
// 004282b0: runs the children of the list at +D0h (slots 4Ch, 50h), then the sub-panel at +3F0h.
static void Panel_Update(P<Panel4282> self) {
    bool b = false;
    Point pt;
    pt = call_this<Point>(0x00436a40, self, G<u32>(0x00485564), G<u32>(0x00485568));
    for (P<PanelItem> item = self->first; item != 0; item = item->next) {
        if (b || call_virtual<bool>(self, 0x4c, item, pt.x, pt.y) != false) b = true;
        call_virtual(self, 0x50, item);
    }
    P<u8> sub = self->sub;
    bool hit = call_virtual<bool>(sub, 8, G<u32>(0x00485564), G<u32>(0x00485568));
    if (hit || !call_virtual<bool>(self, 8, G<u32>(0x00485564), G<u32>(0x00485568))) {
        s32 v = self->state;
        if (v != 0 && v < 5) call_virtual(sub, 0x1c, 0u);
    }
    call_virtual(sub, 0x28);
}
DECOMP_THISCALL(0x004282b0, Panel_Update);

// 00428380: sets the area through 00454900; in mode 1 (+49Ch) the child object at +3F0h is
// told the same area (slot 2Ch, with 0 as its last argument).
static void Owner_SetArea(P<u8> self, Rect area, u32 a, u32 b) {
    call_this(0x00454900, self, area, a, b);
    if (*P<s16>(self + 0x49c) == 1) call_virtual(self + 0x3f0, 0x2c, area, a, 0u);
}
DECOMP_THISCALL(0x00428380, Owner_SetArea);

struct SubItemSize { u8 p[0xb2]; u16 w; u16 h; };
// DECOMP_SYMBOLS 1: STAND-IN, register choices of 00428400 with the game calls named (the names and functions before it set them)
// 00428400: shows `item`'s picture in the preview surface at +478h: with no item (or when a copy
// buffer at +490h exists) first clears the preview to 8 and runs 00428550. In mode 5 (+49Ch) the
// item's name text (+0Fh, formatted with 004A99C8) is drawn at the default size (004AAD46/48);
// otherwise, when its sub-item (+50h) is ready (00448030), a surface of the sub-item's size
// (+102h, +104h) is made and the sub-item's bitmap (+1C4h, size +0B2h x +0B4h) copied into
// the copy buffer. Ends with 00428550.
// DECOMP_SYMBOLS 2: STAND-IN, register choices of 00428400 with the container functions above as template members; 1-3 and 9-11 of 0-12 match with the picture class 00477D28 in another file
// DECOMP_SYMBOLS 1: STAND-IN, register choices of 00428400 in this file
static void Owner_ShowPreview(P<u8> self, P<u8> item) {
    StackBuf text(0x108);
    if (item == 0 || *P<u32>(self + 0x490) != 0) {
        *P<u32>(self + 0x498) = 0;
        call_this(0x0042aa90, self + 0x478, 8u, 0u);
        call_this(0x00428550, self);
    }
    if (item != 0) {
        if (*P<s16>(self + 0x49c) != 5) {
            item = item + 0x50;
            if (!call_this<bool>(0x00448030, item)) return;
            *P<u32>(self + 0x498) = item;
            call_this(0x0042a850, self + 0x478, (u32)*P<u16>(item + 0xb2), (u32)*P<u16>(item + 0xb4), 0u, 0u, 8u);
            P<u8> sub = *P<u32>(self + 0x498);
            if (*P<u32>(sub + 0x1c4) != 0) {
                P<SubItemSize> sz(sub.a);
                u32 bytes = (u32)sz->w * (u32)sz->h;
                mem_copy(*P<u32>(self + 0x490), *P<u32>(sub + 0x1c4), bytes);
                call_this(0x00428550, self);
                return;
            }
        } else {
            *P<u32>(self + 0x498) = 0;
            rt_call(0x00466d60, text.a, 0x0047e8a0u, 0x004a99c8u, item + 0xf);
            call_this(0x0042a850, self + 0x478, (s32)G<s16>(0x004aad46), (s32)G<s16>(0x004aad48), 1u, 0u, 0u);
            call_this(0x0042ab10, self + 0x478, text.a, 0u, (s32)G<s16>(0x004aad46), (s32)G<s16>(0x004aad48));
        }
        call_this(0x00428550, self);
    }
}
DECOMP_THISCALL(0x00428400, Owner_ShowPreview);

struct ZoomView {
    u32 vtable;
    u32 x4;
    Rect area;
    u8 pad18[0x40 - 0x18];
    u32 owner;
    u8 pad44[0x478 - 0x44];
    u8 picture[8];
    s32 width;
    s32 height;
};

// 00428550: redraws the zoom view: sizes 50 and 64 copy the 0Fh,1Ah-8Eh,79h source area scaled
// (00425a50) to twice the view size with mode 4, sizes 72 and 80 at the view size with mode 0 (0042b960
// into the picture at +478h from the owner's picture at +10h); then marks its area dirty (00455840).
static void ZoomView_Redraw(P<ZoomView> self) {
    StackBuf src(16);
    StackBuf full(16);
    StackBuf part(16);
    call_import(0x00477384, part.a, 0xfu, 0x1au, 0x8eu, 0x79u);
    call_import(0x00477384, full.a, 0u, 0u, self->width, self->height);
    switch (self->width) {
    case 0x32:
        call_import(0x00477384, src.a, 0u, 0u, self->width * 2, self->height << 1);
        rt_call(0x00425a50, part.a, src.a);
        call_this(0x0042b960, (u32)P<u8>(self->picture), *P<Rect>(src.a), *P<u32>(self->owner + 0x10), *P<Rect>(full.a), 4u);
        break;
    case 0x40:
        call_import(0x00477384, src.a, 0u, 0u, self->width * 2, self->height << 1);
        rt_call(0x00425a50, part.a, src.a);
        call_this(0x0042b960, (u32)P<u8>(self->picture), *P<Rect>(src.a), *P<u32>(self->owner + 0x10), *P<Rect>(full.a), 4u);
        break;
    case 0x48:
    case 0x50:
        call_import(0x00477384, src.a, 0u, 0u, self->width, self->height);
        rt_call(0x00425a50, part.a, src.a);
        call_this(0x0042b960, (u32)P<u8>(self->picture), *P<Rect>(src.a), *P<u32>(self->owner + 0x10), *P<Rect>(full.a), 0u);
        break;
    }
    call_this(0x00455840, 0x004aad08u, *P<Rect>(&self->area));
}
DECOMP_THISCALL(0x00428550, ZoomView_Redraw);

struct MovePart {
    u32 vtable;  // 0
};
struct MoveOffset {
    u8 pad00[0x2e];
    s16 dx;  // 2E
    s16 dy;  // 30
};
struct MoveWin {
    u8 pad000[0x3f0];
    MovePart part;  // 3F0
    u8 pad3f4[0x3c];
    u32 offset;  // 430
};
#pragma intrinsic(abs)
// 00428770: runs 00454820 (x, y), then virtual method 0Ch of the object at +3F0h with
// (x, y) moved by the shorts at +2Eh/+30h of the object at +430h.
static void Window3_Move(P<MoveWin> self, s32 x, s32 y) {
    call_this(0x00454820, self, x, y);
    P<MovePart> part = &self->part;
    call_virtual(part, 0xc, x + P<MoveOffset>(self->offset)->dx, y + P<MoveOffset>(self->offset)->dy);
}
DECOMP_THISCALL(0x00428770, Window3_Move);

// 004287b0: Target_Drop. Case 10 ends in the shared `goto done` (ok kept in BL, `mov al,bl`); naming the result of
// the 004490e0 call in case 7 (`named`) is the lever that gives `this` ESI and `obj` EDI.
struct DropKind {  // the kind holder at +44h of a dragged object: kind at +4
    u8 pad0[4];
    s32 kind;  // +4
};
struct DropObj {  // a dragged object: vtable, state at +48h, flag at +56h, kind holder at +44h, phase at +54h
    u32 vtable;
    u8 pad0[0x44 - 4];
    P<DropKind> info;  // +44h
    u16 state;  // +48h
    u8 pad1[0x54 - 0x4a];
    u16 phase;  // +54h
    u8 live;  // +56h
};
struct DropTarget {  // the receiving object: mode word at +49Ch, count at +490h, held object at +4BCh
    u8 pad0[0x490];
    u32 pending;  // +490h
    u8 pad1[0x49c - 0x494];
    u16 mode;  // +49Ch
    u8 pad2[0x4bc - 0x49e];
    u32 held;  // +4BCh
};
#pragma function(abs)

// 004287b0: tries to drop `obj` (needs its live flag and its own virtual 08h to accept x, y) on the target
// by the kind of its holder (2C02h..2C0Ch): kinds 2C02h, 2C03h and 2C05h need the target's mode to be 1 or
// 2, 3, 4; 2C04h needs nothing; 2C0Ch needs mode 5, and 2C07h/2C08h modes 0 or 2..5, both then (state
// at +48h is 1) tell the object 0040D170(2) and set its phase +54h to 6 (2C0Ch: result true, 2C07h/2C08h:
// false). 2C09h with mode 2..5 and a different held object swaps it (004490d0 name, 00449070 on the
// held one, 428400 when it has none, then the held object's virtual 20h) and answers true.
static bool Target_Drop(P<DropTarget> self, P<DropObj> obj, s32 x, s32 y) {
    bool ok = false;
    if (obj == 0 || obj->live == 0 || !call_virtual<bool>(obj, 8, x, y)) return false;
    switch (obj->info->kind - 0x2c02) {
    case 0:
        if (self->mode == 1 || self->mode == 2) {
            if (obj->state == 1) {
                call_this(0x0040d170, obj, 2u);
                obj->phase = 6;
            }
            ok = true;
            goto done;
        }
        goto fail;
    case 1:
        if (self->mode == 1 || self->mode == 3) {
            if (obj->state == 1) {
                call_this(0x0040d170, obj, 2u);
                obj->phase = 6;
            }
            ok = true;
            goto done;
        }
        goto fail;
    case 3:
        if (self->mode == 1 || self->mode == 4) {
            if (obj->state == 1) {
                call_this(0x0040d170, obj, 2u);
                obj->phase = 6;
            }
            ok = true;
            goto done;
        }
        goto fail;
    case 10:
        if (self->mode != 5) goto fail;
        if (obj->state == 1) {
            call_this(0x0040d170, obj, 2u);
            ok = true;
            obj->phase = 6;
            goto done;
        }
        ok = true;
        goto done;
    case 2:
        if (obj->state == 1) {
            call_this(0x0040d170, obj, 2u);
            obj->phase = 6;
        }
        ok = true;
        goto done;
    case 5:
    case 6:
        if (self->mode == 0 || self->mode == 2 || self->mode == 3 || self->mode == 4 || self->mode == 5) {
            if (obj->state == 1) {
                call_this(0x0040d170, obj, 2u);
                obj->phase = 6;
                goto fail0;
            }
        }
        goto fail0;
    case 7:
        if (self->mode == 2 || self->mode == 3 || self->mode == 4 || self->mode == 5) {
            if (obj.a != self->held) {
                ok = true;
                call_this(0x00449070, self->held, call_this(0x004490d0, obj));
                u32 named = call_this(0x004490e0, self->held);  // the named call result is what puts `this` in ESI
                if (named == 0 && self->pending != 0) call_this(0x00428400, self, 0u);
                call_virtual(self->held, 0x20);
                goto done;
            }
        }
        goto fail0;
    case 4:
        goto fail0;
    case 8:
        goto fail0;
    case 9:
        goto fail0;
    default:
        goto fail0;
    }
fail0:
    ok = false;
fail:
done:
    return ok;
}
DECOMP_THISCALL(0x004287b0, Target_Drop);

// 004289a0: a button message for the owner: when the button takes it (slot 8) and the owner is
// in mode 1 (+49Ch), the kinds 2C02h, 2C03h, 2C04h, 2C05h tell the child at +3F0h (slot 1Ch)
// the view 1, 2, 4, 3. True when it did.
static bool Owner_OnChildViewButton(P<u8> self, P<u8> btn, u32 a, u32 b) {
    bool handled = false;
    if (btn == 0) return false;
    if (!call_virtual<bool>(btn, 8, a, b)) return false;
    if (*P<s16>(self + 0x49c) == 1) {
        switch (*P<u32>(*P<u32>(btn + 0x44) + 4)) {
        case 0x2c02:
            call_virtual(self + 0x3f0, 0x1c, 1u);
            handled = true;
            break;
        case 0x2c04:
            call_virtual(self + 0x3f0, 0x1c, 4u);
            handled = true;
            break;
        case 0x2c03:
            call_virtual(self + 0x3f0, 0x1c, 2u);
            handled = true;
            break;
        case 0x2c05:
            call_virtual(self + 0x3f0, 0x1c, 3u);
            handled = true;
            break;
        default:
            handled = false;
            break;
        }
    }
    return handled;
}
DECOMP_THISCALL(0x004289a0, Owner_OnChildViewButton);

// 00428a80: takes an item off the list: its counter at +54h counts down (unless negative),
// the owner's step (slot 54h for mode 1, 58h for modes 2 to 5; mode at +49Ch) runs, then the
// item's slot 1Ch (called with the item as this).
static bool Owner_RemoveItem(P<u8> self, P<u8> item) {
    if (item != 0) {
        if (*P<s16>(item + 0x54) >= 0) *P<s16>(item + 0x54) -= 1;
        s16 mode = *P<s16>(self + 0x49c);
        if (mode == 1) {
            call_virtual(self, 0x54, item);
        } else {
            if (mode == 2 || mode == 3 || mode == 4 || mode == 5) call_virtual(self, 0x58, item);
        }
        call_virtual(item, 0x1c);
    }
    return false;
}
DECOMP_THISCALL(0x00428a80, Owner_RemoveItem);

// 00428af0: a button message for the owner (buttons idle: +54h = 0): a button in state 2 is
// reset (0040d170(1)); kinds 2C02h, 2C03h, 2C05h select view 2, 3, 4 of the one at +D4h through
// 004277d0 and then 00449dc0 on the toolbox; kind 2C04h resets +D4h and shows `btn` as view 0.
static bool Owner_OnViewButton(P<u8> self, P<u8> btn) {
    if (*P<s16>(btn + 0x54) != 0) return false;
    if (*P<s16>(btn + 0x48) == 2) call_this(0x0040d170, btn, 1u);
    switch (*P<u32>(*P<u32>(btn + 0x44) + 4)) {
    case 0x2c02:
        call_this(0x004277d0, self, *P<u32>(self + 0xd4), 2u);
        call_this(0x00449dc0, 0x004aa5b8u, G<u32>(0x004aa5c0), G<u32>(0x004aa5c4));
        break;
    case 0x2c03:
        call_this(0x004277d0, self, *P<u32>(self + 0xd4), 3u);
        call_this(0x00449dc0, 0x004aa5b8u, G<u32>(0x004aa5c0), G<u32>(0x004aa5c4));
        break;
    case 0x2c04: {
        P<u8> cur = *P<u32>(self + 0xd4);
        if (cur != 0 && *P<s16>(cur + 0x48) == 2) call_this(0x0040d170, cur, 1u);
        call_this(0x004277d0, self, btn, 0u);
        return true;
    }
    case 0x2c05:
        call_this(0x004277d0, self, *P<u32>(self + 0xd4), 4u);
        call_this(0x00449dc0, 0x004aa5b8u, G<u32>(0x004aa5c0), G<u32>(0x004aa5c4));
        break;
    }
    return true;
}
DECOMP_THISCALL(0x00428af0, Owner_OnViewButton);
#pragma pack(1)
struct SaveDialog {
    u8 pad0[0xe0];
    char savedName[0x20a]; // +0E0h
    char path[0x104];   // +2EAh
    u8 pad1[0x4bc - 0x3ee];
    u32 nameBox;        // +4BCh
    u32 listEntry;      // +4C0h
    u8 pad2[0x10];
    u32 list;           // +4D4h
    u32 firstEntry;     // +4D8h (next at +22Ch)
    u32 current;        // +4DCh
};
#pragma pack()
// 00428ba0 (the stricmp result in a named local): a button message for the save dialog (buttons idle: +54h = 0; a button in state
// 2 is reset, 0040d170(1)): 2C04h shows the button as view 0 (004277d0); with a typed name,
// 2C02h runs 00429a10, 2C03h saves (00429b20) unless the name is the current one or a listed
// one (then asks with 00436ec0(6)), 2C05h asks with 00436ec0(7), 2C0Ch loads it (0041d9b0,
// backdrop 00429ef0, 0041d320); 2C09h goes to 00428f90; 2C07h and 2C08h step the list to the
// previous (+228h) or next (+22Ch) entry with sound 5015h and press the button (state 1,
// slot 8 at the pointer's local position, 004855AE set: 0040d170(2), +54h = 6). Always true.
static bool SaveDialog_OnButton(P<SaveDialog> self, P<u8> btn) {
    switch (*P<u32>(*P<u32>(btn + 0x44) + 4)) {
    case 0x2c04:
        if (*P<s16>(btn + 0x54) != 0) break;
        call_this(0x0040d170, btn, 1u);
        if (btn != 0 && *P<s16>(btn + 0x48) == 2) call_this(0x0040d170, btn, 1u);
        call_this(0x004277d0, self, btn, 0u);
        return true;
    case 0x2c02:
        if (*P<s16>(btn + 0x54) != 0) break;
        if (*P<s16>(btn + 0x48) == 2) call_this(0x0040d170, btn, 1u);
        if (call_this(0x004490e0, self->nameBox) == 0) break;
        call_this(0x00429a10, self);
        return true;
    case 0x2c03: {
        if (*P<s16>(btn + 0x54) != 0) break;
        if (*P<s16>(btn + 0x48) == 2) call_this(0x0040d170, btn, 1u);
        if (call_this(0x004490e0, self->nameBox) == 0) break;
        P<char> path = self->path;
        str_copy(path, 0x0047e8a8u);
        str_cat(path, call_this(0x004490d0, self->nameBox));
        str_cat(path, 0x0047e4f4u);
        if (rt_call(0x00471480, path, self->savedName) != 0) {
            u32 e;
            for (e = self->firstEntry; e != 0; e = *P<u32>(e + 0x22c)) {
                u32 differs = rt_call(0x00471480, path, e + 0xf);  // stricmp
                if (differs == 0) break;
            }
            if (e != 0) {
                call_this(0x00436ec0, G<u32>(0x00485258), 6u, 0u);
                return true;
            }
        }
        call_this(0x00429b20, self);
        return true;
    }
    case 0x2c05:
        if (*P<s16>(btn + 0x54) != 0) break;
        if (*P<s16>(btn + 0x48) == 2) call_this(0x0040d170, btn, 1u);
        if (call_this(0x004490e0, self->nameBox) == 0) break;
        call_this(0x00436ec0, G<u32>(0x00485258), 7u, 0u);
        return true;
    case 0x2c0c:
        if (*P<s16>(btn + 0x54) != 0) break;
        if (*P<s16>(btn + 0x48) == 2) call_this(0x0040d170, btn, 1u);
        if (call_this(0x004490e0, self->nameBox) == 0) break;
        call_this(0x0041d9b0, 0x004a9990u, 0x0047e2a0u);
        call_this(0x00429ef0, self, call_this(0x004490d0, self->nameBox));
        call_this(0x0041d320, 0x004a9990u, 0x0047e2a0u);
        return true;
    case 0x2c09:
        call_this(0x00428f90, self, btn);
        return true;
    case 0x2c07: {
        if (*P<s16>(btn + 0x54) != 0) break;
        if (*P<s16>(btn + 0x48) == 2) {
            call_this(0x004479d0, 0x004855e8u, 0x5015u, G<u32>(0x00485574), G<u32>(0x00485578), 4u);
            call_this(0x00429850, self, *P<u32>(self->current + 0x228));
        }
        Point p1;
        p1 = call_this<Point>(0x00436a40, self, G<u32>(0x00485564), G<u32>(0x00485568));
        if (*P<s16>(btn + 0x48) == 1 && call_virtual<bool>(btn, 8, p1.x, p1.y) && G<u8>(0x004855ae) != 0) {
            call_this(0x0040d170, btn, 2u);
            *P<u16>(btn + 0x54) = 6;
        }
        break;
    }
    case 0x2c08: {
        if (*P<s16>(btn + 0x54) != 0) break;
        if (*P<s16>(btn + 0x48) == 2) {
            call_this(0x004479d0, 0x004855e8u, 0x5015u, G<u32>(0x00485574), G<u32>(0x00485578), 4u);
            call_this(0x00429850, self, *P<u32>(self->current + 0x22c));
        }
        Point p2;
        p2 = call_this<Point>(0x00436a40, self, G<u32>(0x00485564), G<u32>(0x00485568));
        if (*P<s16>(btn + 0x48) == 1 && call_virtual<bool>(btn, 8, p2.x, p2.y) && G<u8>(0x004855ae) != 0) {
            call_this(0x0040d170, btn, 2u);
            *P<u16>(btn + 0x54) = 6;
        }
        break;
    }
    }
    return true;
}
DECOMP_THISCALL(0x00428ba0, SaveDialog_OnButton);
#pragma pack(1)
struct CardWin {
    u8 _0[0x490];
    u32 view;           // +490
    u8 _494[4];
    u32 view_target;    // +498
    u8 _49c[0x4bc - 0x49c];
    u32 selected;       // +4BC
};
struct CardItem {
    u8 _0[0x30];
    u32 link;           // +30
    u8 _34[0x48 - 0x34];
    s16 state;          // +48
};
#pragma pack()
static void Card_Select(P<CardWin> self, P<CardItem> item) {
    if (item.a != self->selected && item->state != 3) {
        if (call_this(0x004490e0, self->selected) != 0) {
            u32 a = call_this(0x004490d0, self->selected);
            u32 b = call_this(0x004490d0, item);
            if (str_cmp(b, a) != 0 && item->state == 2) {
                u32 link = item->link;
                if (self->view != 0 && self->view_target == link + 0x50) call_this(0x00428400, self, 0u);
                call_this(0x0040d170, item, 1u);
            }
            a = call_this(0x004490d0, self->selected);
            b = call_this(0x004490d0, item);
            if (str_cmp(b, a) == 0 && item->state == 1) {
                call_this(0x0040d170, item, 2u);
                call_this(0x00428400, self, item->link);
            }
        }
    }
}
DECOMP_THISCALL(0x00428f90, Card_Select);
#pragma pack(1)
struct ListDialog {
    u8 pad0[0x49c];
    s16 mode;           // +49Ch
    u8 pad49e[0x4b4 - 0x49e];
    u32 upButton;       // +4B4h
    u32 downButton;     // +4B8h
    u32 nameBox;        // +4BCh
    u32 listEntry;      // +4C0h
    u8 pad4c4[0x10];
    u32 list;           // +4D4h
    u32 firstEntry;     // +4D8h
    u32 current;        // +4DCh (next at +228h, previous at +22Ch)
};
#pragma pack()

// 004290a0: key handler of the load and save pages: after the base handler (00454ae0), in modes
// 2-5 the up and down keys (26h, 28h) press the up or down button (0040d170, state 6); other keys
// go to the name box (00449100) and the list steps to the entry that sorts next to the typed
// name (00429850). Backspace and Delete return whether the name box took the key.
static bool ListDialog_Key(P<ListDialog> self, u32 key) {
    bool done = call_this<bool>(0x00454ae0, self, key);
    s16 mode;
    u32 next;
    if (done == 0 && ((mode = self->mode) == 2 || mode == 3 || mode == 4 || mode == 5)) switch (key) {
    case 0x26:
        done = true;
        if (self->upButton != 0 && *P<s16>(self->upButton + 0x48) == 1) {
            call_this(0x0040d170, self->upButton, 2u);
            *P<u16>(self->upButton + 0x54) = 6;
            return done;
        }
        break;
    case 0x28:
        done = true;
        if (self->downButton != 0 && *P<s16>(self->downButton + 0x48) == 1) {
            call_this(0x0040d170, self->downButton, 2u);
            *P<u16>(self->downButton + 0x54) = 6;
            return done;
        }
        break;
    case 8:
    case 0x2e:
        done = call_this<u8>(0x00449100, self->nameBox, key) != 0 ? true : false;
        while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) > 0 &&
               (next = *P<u32>(self->current + 0x228)) != 0)
            call_this(0x00429850, self, next);
        while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) < 0 &&
               call_this(0x004490e0, self->list) > 0u)
            call_this(0x00429850, self, *P<u32>(self->current + 0x22c));
        break;
    default:
        call_this(0x00449100, self->nameBox, key);
        while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) > 0 &&
               (next = *P<u32>(self->current + 0x228)) != 0)
            call_this(0x00429850, self, next);
        while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) < 0 &&
               call_this(0x004490e0, self->list) > 0u)
            call_this(0x00429850, self, *P<u32>(self->current + 0x22c));
        done = true;
        break;
    }
    return done;
}
DECOMP_THISCALL(0x004290a0, ListDialog_Key);
#pragma intrinsic(abs)
