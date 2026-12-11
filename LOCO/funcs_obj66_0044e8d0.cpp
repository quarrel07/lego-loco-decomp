// obj66_0044e8d0: object 66 of the game code, functions 0044e8d0..0044f190; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

// 0044e8d0: constructor (base 004544E0, vtable 00478378): clears the flags at +88h and +0ACh,
// the values at +0E0h / +0E4h, and sets the kind at +4 to 0Bh.
static P<u32> Panel_Init(P<u32> self) {
    call_this(0x004544e0, self);
    u32 zero = 0;
    self[0] = 0x478378;
    *P<u8>(self.a + 0xac) = (u8)zero;
    *P<u8>(self.a + 0x88) = (u8)zero;
    self[0xe0 / 4] = zero;
    self[0xe4 / 4] = zero;
    self[1] = 0xb;
    return self;
}
DECOMP_THISCALL(0x0044e8d0, Panel_Init);

// 0044e910: scalar-deleting destructor: runs 0044e930, then frees the object when bit 0 of the flags is set.
static P<u32> Obj_0044e910_Destroy(P<u32> self, u8 flags) {
    call_this(0x0044e930, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0044e910, Obj_0044e910_Destroy);

// 0044e930: destructor body of the panel (vtable 00478378), then 004545A0.
static void Panel_Free(P<u32> self) {
    self[0] = 0x478378;
    call_this(0x004545a0, self);
}
DECOMP_THISCALL(0x0044e930, Panel_Free);

struct LayerScreen {  // a screen that builds its children from resource records
    u32 vt;
    u32 p4;
    Rect area;          // +8
    u8 pad18[0x38 - 0x18];
    s32 left;           // +38h
    u8 pad3c[0x88 - 0x3c];
    u8 active;          // +88h
    u8 pad89[0x9c - 0x89];
    u32 child9c;        // +9Ch
    u8 pada0[4];
    u32 xa4;            // +A4h
    u32 xa8;            // +A8h
    u8 padac;
    u8 rightSide;       // +ADh
    u8 padae[0xd0 - 0xae];
    u32 owned;          // +D0h
    u32 arg;            // +D4h
    u8 padd8[4];
    u32 childDc;        // +DCh
    u32 childE0;        // +E0h
    u32 childE4;        // +E4h
};

// adds the units with text ids first..first+count-1 that exist as list entries (004546d0, kind 2)
// and starts each (0040d470).
static inline void LayerScreen_AddUnits(P<LayerScreen> self, u32 first, s32 count) {
    do {
        u32 rec = call_this(0x004470b0, 0x004855e8u, first);
        if (rec != 0 && call_this<bool>(0x004255f0, rec))
            call_this(0x0040d470, call_this(0x004546d0, self, rec, 2u, 0u));
        first++;
        count--;
    } while (count != 0);
}

// 0044e940: switches the screen on (mode != 0) or off. On: deletes the object at +D0h, loads
// the records 2800h..2809h as children (2801h-2804h remembered at +DCh, +E0h, +E4h, +9Ch),
// redraws its area, then adds the units of the mode's ranges (mode 2: 800h..9F3h; 3: C00h..D8Fh,
// 3000h..3063h, 3400h..3463h; 4: 1000h..118Fh) as list entries started with 0040d470;
// marks it active, notes which side it sits on (+ADh), makes it the current screen (4FD3E0)
// and calls method 58h; returns true. Off: method 4, inactive, the default screen, redraw;
// returns false.
static bool LayerScreen_Activate(P<LayerScreen> self, u32 arg, u16 mode) {
    LayerScreen* s = self.n();
    s->arg = arg;
    if (mode == 0) {
        call_virtual(self, 4);
        s->active = 0;
        G<u32>(0x004fd3e0) = 0x004aa5b8;
        G<s32>(0x00485550) = -1;
        call_this(0x00455840, 0x004aad08u, *P<Rect>(&s->area));
        return false;
    }
    if (s->owned != 0) {
        call_virtual(s->owned, 0, 1u);
        s->owned = 0;
    }
    s->xa8 = 0;
    call_virtual(s, 0x18, 0x2800u, 0xffffffffu, 0u);
    u32 id = 0x2800;
    arg = 10;
    do {
        u32 rec = call_this(0x00446ea0, 0x004855e8u, id);
        if (rec != 0 && call_this<bool>(0x004255f0, rec)) {
            switch (id) {
            case 0x2804:
                s->child9c = call_this(0x004546d0, self, rec, 0u, 0u);
                break;
            case 0x2802:
                s->childE0 = call_this(0x004546d0, self, rec, 0u, 0u);
                break;
            case 0x2801:
                s->childDc = call_this(0x004546d0, self, rec, 0u, 0u);
                break;
            case 0x2803:
                s->childE4 = call_this(0x004546d0, self, rec, 0u, 0u);
                break;
            default:
                call_this(0x004546d0, self, rec, 0u, 0u);
                break;
            }
        }
        id++;
        arg--;
    } while (arg != 0);
    s->xa4 = 0;
    call_this(0x00455840, 0x004aad08u, *P<Rect>(&s->area));
    switch (mode) {
    case 4:
        LayerScreen_AddUnits(self, 0x1000, 400);
        break;
    case 3:
        LayerScreen_AddUnits(self, 0xc00, 400);
        LayerScreen_AddUnits(self, 0x3000, 100);
        LayerScreen_AddUnits(self, 0x3400, 100);
        break;
    case 2:
        LayerScreen_AddUnits(self, 0x800, 500);
        break;
    }
    s->active = 1;
    if (G<s32>(0x004aa5c8) > G<s32>(0x004aad0c) - s->left) s->rightSide = 1;
    else s->rightSide = 0;
    G<u32>(0x004fd3e0) = (u32)self;
    call_virtual(self, 0x58);
    return true;
}
DECOMP_THISCALL(0x0044e940, LayerScreen_Activate);

// 0044ec50: redraws the object's children (list at +D0h, next at +28h): converts the pointer
// position (shifted right by 39h per column at +A4h) to local coordinates, then for each child
// calls slot 4Ch with that point and slot 50h; if the flag at +AC is set and slot 8 says the
// pointer is no longer over the object, clears the flag.
static void Obj_RedrawChildren(P<u8> self) {
    u32 child = *P<u32>(self + 0xd0);
    Point p;
    p = call_this<Point>(0x00436a40, self, G<u32>(0x00485564) + *P<s32>(self + 0xa4) * 0x39, G<u32>(0x00485568));
    s32 a1 = p.x;
    s32 a2 = p.y;
    for (; child != 0; child = *P<u32>(child + 0x28)) {
        call_virtual(self, 0x4c, child, a1, a2);
        call_virtual(self, 0x50, child);
    }
    if (*P<u8>(self + 0xac) != 0) {
        bool inside = call_virtual<bool>(self, 8, G<u32>(0x00485564), G<u32>(0x00485568));
        if (!inside) *P<u8>(self + 0xac) = 0;
    }
}
DECOMP_THISCALL(0x0044ec50, Obj_RedrawChildren);

struct GridType { u8 pad0[0x2a]; u16 size; };
struct GridCell { u32 vtbl; u32 pad4; Rect box; u8 pad18[0x2c]; P<GridType> type; };
struct GridItem { u32 vtbl; u8 pad4[0x24]; P<GridItem> next; };
struct GridDialog { u8 pad0[0x9c]; P<GridCell> cell; u8 pada0[0x30]; P<GridItem> items; };

// 0044ece0: lays the cell object at +9Ch out in a 3 by 3 grid (39h apart, from (7, 11h), each as
// large as its type's size at +2Ah), running its method 20h per place, then method 20h on every
// list entry (head +0D0h, next +28h). False when there is no cell object.
static bool Dialog_LayoutGrid(P<GridDialog> self) {
    if (self->cell == 0) return false;
    call_this(0x0040d170, self->cell, 1u);
    s32 x = 0;
    for (s32 i = 0; i < 3; i++) {
        s32 y = 0;
        for (s32 j = 0; j < 3; j++) {
            call_import(0x00477384, P<Rect>(&self->cell->box), x + 7, y + 0x11, x + 7 + self->cell.p->type.p->size, y + 0x11 + self->cell.p->type.p->size);
            call_virtual(self->cell, 0x20);
            y += 0x39;
        }
        x += 0x39;
    }
    for (P<GridItem> n = self->items; n != 0; n = n->next) call_virtual(n, 0x20);
    return true;
}
DECOMP_THISCALL(0x0044ece0, Dialog_LayoutGrid);

// The records of 0044ed80. UnitKind: kind at +4, a word at +28h. Unit: its virtual 8 takes a press, kind
// record at +44h, flags byte at +2Ch, mode word at +48h, click word at +54h. Field: width at +38h, the
// page at +0A4h (each 39h wide), the first unit at +0D0h (next at +28h).
struct UnitKind {
    u8 pad0[4];
    s32 kind;
    u8 pad1[0x28 - 8];
    u16 w28;
};
struct FieldUnit {
    u32 vtbl;
    u8 pad0[0x28 - 4];
    P<FieldUnit> next;
    u8 flags;
    u8 pad1[0x44 - 0x2d];
    P<UnitKind> info;
    s16 mode;
    u8 pad2[0x54 - 0x4a];
    s16 clicks;
    u8 pad3[0x58 - 0x56];
};
struct UnitField {
    u8 pad0[0x38];
    s32 width;
    u8 pad1[0xa4 - 0x3c];
    s32 page;
    u8 pad2[0xd0 - 0xa8];
    P<FieldUnit> first;
};

// 0044ed80: a press at (x, y) on `unit`, when x lies in the unit's span (0x39 - its width word to
// the field width less that). On the second page (flag 2) x moves by page * 39h. The unit's virtual 8
// must take it; then by the unit's kind: 2801h puts a mode-1 unit to mode 2 (0040D170) and its
// click word to 6, true; 2802h and 2803h do the same but return false; others (sound 2Eh when 00485234
// is 1, 004089D0(2)) end the other units' modes (0040D170 with 1) and set this one to 3, unless it
// already was, which puts it to 1 (004089D0(0)); true.
static bool UnitField_OnPress(P<UnitField> self, P<FieldUnit> unit, s32 x, s32 y) {
    if (unit != 0) {
        s32 low = 0x39 - unit->info->w28;
        if (x >= low && x <= self->width - low) {
            s32 pos = x;
            u8 flags = unit->flags;
            if ((flags & 2) != 0) pos = x + self->page * 0x39;
            if (call_virtual<bool>(unit, 8, pos, y)) {
                s32 kind = unit->info->kind;
                switch (kind) {
                case 0x2802:
                case 0x2803:
                    if (unit->mode == 1) {
                        call_this(0x0040d170, unit, 2u);
                        unit->clicks = 6;
                        return false;
                    }
                    break;
                default:
                    if (G<s32>(0x00485234) == 1) {
                        call_this(0x0044adf0, 0x004aa5b8u, 0x2eu);
                        rt_call(0x004089d0, 2u);
                    }
                    if (unit->mode == 3) {
                        call_this(0x0040d170, unit, 1u);
                        rt_call(0x004089d0, 0u);
                        return true;
                    }
                    {
                        P<FieldUnit> other = self->first;
                        while (other != 0) {
                            call_this(0x0040d170, other, 1u);
                            other = other->next;
                        }
                        call_this(0x0040d170, unit, 3u);
                        G<s32>(0x00485550) = unit->info->kind;
                        call_this(0x0044f560, G<u32>(0x004fd38c), 4u, unit->info->kind);
                        rt_call(0x004089d0, 2u);
                        call_this(0x004479d0, 0x004855e8u, 0x5014u, G<u32>(0x00485564), G<u32>(0x00485568), 4u);
                        return true;
                    }
                case 0x2801:
                    if (unit->mode == 1) {
                        call_this(0x0040d170, unit, 2u);
                        unit->clicks = 6;
                    }
                    return true;
                }
            }
        }
    }
    return false;
}
DECOMP_THISCALL(0x0044ed80, UnitField_OnPress);

// 0044ef00: always false (three unused arguments).
static bool Panel_Never(P<u8> /*self*/, u32 /*a*/, u32 /*b*/, u32 /*c*/) { return false; }
DECOMP_THISCALL(0x0044ef00, Panel_Never);

// 0044ef10: mouse hover over a button (only with flag 2 set in its +2Ch):
// asks the button whether (x, y) is on it (method 8) and switches it between
// normal (state 1) and hover (state 2, see 0040d170). True when on it.
static bool Button_Hover(u32 button, u32 x, u32 y) {
    if (!button) return false;
    if (!(*P<u8>(button + 0x2c) & 2)) return false;
    if (!call_virtual<bool>(button, 8, x, y)) {
        if (*P<s16>(button + 0x48) == 2) call_this(0x0040d170, button, 1u);
        return false;
    }
    if (*P<s16>(button + 0x48) == 1) call_this(0x0040d170, button, 2u);
    return true;
}
DECOMP_STDCALL(0x0044ef10, Button_Hover);

struct PagerBtnInfo {
    u32 pad0;
    u32 id;  // +4
};
struct PagerButton {
    u32 vt;
    u8 pad04[0x44 - 4];
    P<PagerBtnInfo> info;  // +44h
    s16 look;  // +48h
    u8 pad4a[0x54 - 0x4a];
    s16 countdown;  // +54h
};
struct Pager {
    u32 vt;
    u8 pad04[0xa4 - 4];
    s32 page;  // +A4h
    s32 pages;  // +A8h
};

// 0044ef70: one tick of a pager's buttons (the pager: current page +A4h, page
// count +A8h). Button looks (0040d170) return to normal (1) from state 3 in game
// mode 1 (00485234) and from hover (2) when the countdown (+54h) is over. By id
// (+44h, its +4): 2801h runs 0044ab80 of 004AA5B8 when the countdown is over;
// 2802h / 2803h turn to the previous / next page when the countdown is over
// and there is one (004479d0 of 004855E8 with 5015h, 00485574, 00485578 and 4;
// the pager's method 58h), then show hover with a 6-tick countdown when the
// mouse (00485564, 00485568, made relative with 00436a40) is still on the
// button and 004855AE is set; afterwards, unless counting down, the button
// gets state 1 while another page remains that way, else state 3.
static bool Pager_ButtonTick(P<Pager> self, P<PagerButton> button) {
    if (button == 0u) return false;
    if (G<u32>(0x00485234) == 1 && button->look == 3) call_this(0x0040d170, button, 1u);
    s16 c = button->countdown;
    if (c >= 0) button->countdown = c - 1;
    if (button->countdown == 0 && button->look == 2) call_this(0x0040d170, button, 1u);
    switch (button->info->id) {
        case 0x2803:
            if (button->countdown == 0 && self->page < self->pages) {
                call_this(0x004479d0, 0x004855e8u, 0x5015u, G<u32>(0x00485574), G<u32>(0x00485578), 4u);
                self->page += 1;
                call_virtual(self, 0x58);
                Point p1;
                p1 = call_this<Point>(0x00436a40, self, G<u32>(0x00485564), G<u32>(0x00485568));
                if (call_virtual<bool>(button, 8, p1.x, p1.y) && G<u8>(0x004855ae)) {
                    call_this(0x0040d170, button, 2u);
                    button->countdown = 6;
                }
            }
            if (button->countdown > 0) return false;
            if (self->page >= self->pages) call_this(0x0040d170, button, 3u);
            else call_this(0x0040d170, button, 1u);
            return false;
        case 0x2802:
            if (button->countdown == 0 && self->page > 0) {
                call_this(0x004479d0, 0x004855e8u, 0x5015u, G<u32>(0x00485574), G<u32>(0x00485578), 4u);
                self->page -= 1;
                call_virtual(self, 0x58);
                Point p2;
                p2 = call_this<Point>(0x00436a40, self, G<u32>(0x00485564), G<u32>(0x00485568));
                if (call_virtual<bool>(button, 8, p2.x, p2.y) && G<u8>(0x004855ae)) {
                    call_this(0x0040d170, button, 2u);
                    button->countdown = 6;
                }
            }
            if (button->countdown > 0) return false;
            if (self->page <= 0) call_this(0x0040d170, button, 3u);
            else call_this(0x0040d170, button, 1u);
            return false;
        case 0x2801:
            if (button->countdown == 0) call_this(0x0044ab80, 0x004aa5b8u);
            return false;
    }
    return false;
}
DECOMP_THISCALL(0x0044ef70, Pager_ButtonTick);

// 0044f190: key handler: after the base handler (00454AE0), key 25h flips the object at +0E0h, key 27h the one
// at +0E4h, from state 1 to state 2 (+54h = 3); keys not handled go to 0044ADF0 of the global 004AA5B8.
static void Panel_OnKey(P<u8> self, s32 key) {
    u8 handled = call_this<u8>(0x00454ae0, self, key);
    switch (key) {
    case 0x27: {
        P<u8> o = *P<u32>(self + 0xe4);
        if (o.a != 0 && *P<s16>(o + 0x48) == 1) {
            call_this(0x0040d170, o, 2u);
            *P<u16>(*P<u32>(self + 0xe4) + 0x54) = 3;
        }
        handled = 1;
        break;
    }
    case 0x25: {
        P<u8> o = *P<u32>(self + 0xe0);
        if (o.a != 0 && *P<s16>(o + 0x48) == 1) {
            call_this(0x0040d170, o, 2u);
            *P<u16>(*P<u32>(self + 0xe0) + 0x54) = 3;
        }
        handled = 1;
    }
    }
    if (handled == 0) call_this(0x0044adf0, 0x004aa5b8u, key);
}
DECOMP_THISCALL(0x0044f190, Panel_OnKey);
