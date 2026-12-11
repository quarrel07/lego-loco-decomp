// obj80_00458810: object 80 of the game code, functions 00458810..0045c2e0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 00458810: returns false.
static u8 ReturnFalse() { return 0; }
DECOMP_CDECL(0x00458810, ReturnFalse);

// 00458820: handles a command record: when its value at +Ch isn't -1, calls virtual
// slot 1Ch (when that value is 0) or slot 18h (value, the 16-bit field at +10h, 0);
// then, unless the flags (00485328; 004a9f78 and 004aa288) say otherwise, plays
// sound 571Eh (00447930) and calls 00459180 on the object at 004a9ef0.
static void Command_Apply(P<u8> self, P<u8> rec) {
    s32 value = *P<s32>(rec + 0xc);
    if (value != -1) {
        if (value != 0) {
            call_virtual(self, 0x18, value, (s32)*P<s16>(rec + 0x10), 0u);
            if (G<u8>(0x00485328) == 0 && (G<u8>(0x004a9f78) != 1 || G<u16>(0x004aa288) != 3)) {
                call_this(0x00447930, 0x004855e8u, 0x571eu);
                call_this(0x00459180, 0x004a9ef0u, self);
            }
        } else {
            call_virtual(self, 0x1c, (s32)*P<s16>(rec + 0x10));
            if (G<u8>(0x00485328) == 0 && (G<u8>(0x004a9f78) != 1 || G<u16>(0x004aa288) != 3)) {
                call_this(0x00447930, 0x004855e8u, 0x571eu);
                call_this(0x00459180, 0x004a9ef0u, self);
            }
        }
    }
}
DECOMP_THISCALL(0x00458820, Command_Apply);

// (Depends on the names before it: matches at 130 of 255 tested counts in front, the first failing at 21 more.)
// 004588b0: places a sprite for command record `rec` (count at +20h must be positive): its position
// (+2Ch, +30h) as is for kind 57h, plus the global offset (004aad24) for kind 53h, else plus this
// object's own position (+8). Kinds 55h and 44h pass their own kind letter to 00423ab0, others 'W'.
struct CommandRec {
    u8 pad_0[0x20];
    s32 count;
    u16 id;
    u16 pad_26;
    s32 kind;
    s32 x;
    s32 y;
};
struct CommandPlacer {
    u32 field_0, field_4;
    s32 x;
    s32 y;
};
static void Command_Place(P<CommandPlacer> self, P<CommandRec> rec) {
    s32 count = rec->count;
    if (count > 0) {
        s32 kind = rec->kind;
        s32 x;
        s32 y;
        switch (kind) {
        case 0x53:
            x = rec->x + G<s32>(0x004aad24);
            y = rec->y + G<s32>(0x004aad28);
            break;
        case 0x57:
            x = rec->x;
            y = rec->y;
            break;
        default:
            x = rec->x + self->x;
            y = rec->y + self->y;
            break;
        }
        if (kind != 0x55 && kind != 0x44) {
            call_this(0x00423ab0, 0x004fd220u, count, (s16)rec->id, (s8)'W', x, y, (s8)1);
            return;
        }
        call_this(0x00423ab0, 0x004fd220u, count, (s16)rec->id, (s8)rec->kind, x, y, (s8)1);
    }
}
DECOMP_THISCALL(0x004588b0, Command_Place);

// 00458940: when the flag at +18h is 1: gets the current time (004674e0 on 004a99b4)
// and checks it against the time window in the record at +40h (+534h, +548h; 00412710).
// With a state (16-bit at +530h, not -1) set: inside the window, when the current
// state (+28h) is that state, switches (virtual slot 1Ch) to the 16-bit value at +1Eh;
// outside the window, switches to that state unless it is already current.
static void Timed_Update(P<u8> self) {
    if (self[0x18] == 1) {
        u32 now = rt_call(0x004674e0, 0x004a99b4u);
        P<u8> rec(*P<u32>(self + 0x40));
        if (*P<s16>(rec + 0x530) != -1) {
            bool inside = call_fn<bool>(0x00412710, now, rec + 0x534, rec + 0x548);
            s32 cur = *P<s32>(self + 0x28);
            if (inside) {
                if (cur == *P<s16>(rec + 0x530)) {
                    call_virtual(self, 0x1c, (s32)*P<s16>(rec + 0x1e));
                    return;
                }
            } else if (cur != *P<s16>(rec + 0x530)) {
                call_virtual(self, 0x1c, (s32)*P<s16>(rec + 0x530));
            }
        }
    }
}
DECOMP_THISCALL(0x00458940, Timed_Update);
// DECOMP_SYMBOLS 3: names the original declared before these functions; without them
// 00447ba0 and 00447e30 swap the registers of their width x height multiply

// 004589b0: constructor of the class with vtable 00478548: its base (004544e0), five
// 88h-byte members (00405790 with -1, -1, 0, 0; four of them an array at +168h, built
// by 00458af0), four cleared members (a dword at +540h, two rectangles at +564h and +574h,
// three dwords at +5A4h), then +538h and +53Ch cleared and its kind (+4) set to 0Dh.
// The vtable store comes first in the body, so it is the compiler's own for VC5 (the class's ??_G then follows
// this constructor, as in the original: 00458ad0); the stores after it are on the object's plain address (`.a`),
// which lets VC5 put +538h and +53Ch in front of the vtable store as the original has them.
static P<u8> Obj478548_Construct(P<u8> self) {
    base_ctor(0x004544e0, self);
    member_ctor(0x00405790, self + 0xe0, 0xffffffffu, 0xffffffffu, 0u, 0u);
    member_array_ctor(0x00458af0, self + 0x168, 0x88, 4, 0x00405870);
    member_ctor(0x00405790, self + 0x3a0, 0xffffffffu, 0xffffffffu, 0u, 0u);
    member_ctor(0x00405790, self + 0x428, 0xffffffffu, 0xffffffffu, 0u, 0u);
    member_ctor(0x00405790, self + 0x4b0, 0xffffffffu, 0xffffffffu, 0u, 0u);
    member_zero(self + 0x540, 1);
    member_zero(self + 0x564, 4);
    member_zero(self + 0x574, 4);
    member_zero(self + 0x5a4, 3);
    *P<u32>(self) = 0x00478548;
    *P<u32>(self.a + 0x538) = 0;
    *P<u32>(self.a + 0x53c) = 0;
    *P<u32>(self.a + 4) = 0xd;
    return self;
}
DECOMP_CONSTRUCTOR(0x004589b0, Obj478548_Construct);

// 00458ad0: scalar deleting destructor: runs 00458b00, frees when bit 0 is set. Returns `this`.
// DECOMP_COMPILER_MADE M_004589b0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u8> ScalarDelete_00458b00(P<u8> self, u8 flags) {
    call_this(0x00458b00, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00458ad0, ScalarDelete_00458b00);

// 00458af0: constructor step: the base constructor 00405790 with (-1, -1, 0, 0).
// DECOMP_COMPILER_MADE ??_F M_00405790: VC5 makes this default constructor closure itself (004589b0's member array), as the original's compiler did; this text is for compilers that don't make it themselves
static void Ctor_Base_NoPos(P<u8> self) { call_this(0x00405790, self, (u32)-1, (u32)-1, 0u, 0u); }
DECOMP_THISCALL(0x00458af0, Ctor_Base_NoPos);

// 00458b00: destructor of the class with vtable 00478548: its cleanup (00458bb0), then its
// 88h-byte members (00405870; four of them an array at +168h) and the
// base (004545a0).
static void Obj478548_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00478548;
    call_this(0x00458bb0, self);
    member_dtor(0x00405870, self + 0x4b0);
    member_dtor(0x00405870, self + 0x428);
    member_dtor(0x00405870, self + 0x3a0);
    member_array_dtor(0x00405870, self + 0x168, 0x88, 4);
    member_dtor(0x00405870, self + 0xe0);
    base_dtor(0x004545a0, self);
}
DECOMP_DESTRUCTOR(0x00458b00, Obj478548_Destroy);

// The class with vtable 00478548 (004589b0): 88h-byte parts at +E0h, +168h (four), +3A0h,
// +428h and +4B0h, and the cleared fields from +538h to +5ACh.
struct Part88 {
    u32 vtbl;
    u8 pad[0x84];
};
struct Obj478548 {
    u32 vtbl;
    u8 pad0[0xe0 - 4];
    Part88 partA;
    Part88 list[4];
    u8 pad1[0x3a0 - 0x388];
    Part88 partB;
    Part88 partC;
    Part88 partD;
    u32 f538;
    u32 f53c;
    u32 f540;
    u8 pad2[0x564 - 0x544];
    u32 f564, f568, f56c, f570;
    u32 f574, f578, f57c, f580;
    u8 pad3[0x5a4 - 0x584];
    u32 f5a4, f5a8, f5ac;
};

// 00458bb0: closes the class's parts through their virtual slot 18h (the object itself, then
// the parts at +E0h, +3A0h, +428h, +4B0h and the four at +168h), calls 00454630, then clears
// the fields at +540h, +564h..+580h, +5A4h..+5ACh and +538h.
static void Obj478548_Close(P<Obj478548> self) {
    call_virtual(self, 0x18, 0u, 0xffffffffu, 0u);
    call_virtual(P<Part88>(&self->partA), 0x18, 0u, 0xffffffffu, 0u);
    call_virtual(P<Part88>(&self->partB), 0x18, 0u, 0xffffffffu, 0u);
    call_virtual(P<Part88>(&self->partC), 0x18, 0u, 0xffffffffu, 0u);
    call_virtual(P<Part88>(&self->partD), 0x18, 0u, 0xffffffffu, 0u);
    P<Part88> part = P<Part88>(&self->list[0]);
    s32 n = 4;
    do {
        call_virtual(part, 0x18, 0u, 0xffffffffu, 0u);
        part = part + 1;
    } while (--n != 0);
    call_this(0x00454630, self);
    self->f540 = 0;
    self->f570 = 0;
    self->f56c = 0;
    self->f568 = 0;
    self->f564 = 0;
    self->f580 = 0;
    self->f57c = 0;
    self->f578 = 0;
    self->f574 = 0;
    self->f5ac = 0;
    self->f5a8 = 0;
    self->f5a4 = 0;
    self->f538 = 0;
}
DECOMP_THISCALL(0x00458bb0, Obj478548_Close);

// 00458c90: builds the window's parts: its own setup (virtual 18h, 3801h), the title and eight
// rows from picture 2C09h, two rows of four tabs (3868h, 3869h), single parts 3802h-3810h placed
// at fixed points, then sets up the embedded controls (virtual 18h of the ones at +4B0h, +E0h,
// +428h, +168h and three at +1F0h, 88h apart); moves to (10, 10). True when every setup worked.
static bool PartsWnd_Build(P<u8> self) {
    u8 first = call_virtual<u8>(self, 0x18, 0x3801u, 0u, 1u);
    *P<u8>(self + 0x39c) = 0;
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x2c09u);
        if (pic != 0 && call_this<bool>(0x004255f0, pic)) {
            u32 part = call_this(0x004546d0, self, pic, 0u, 10u);
            *P<u32>(self + 0x540) = part;
            if (part != 0) {
                *P<u8>(part + 0x58) = 0;
                call_virtual(*P<u32>(self + 0x540), 0xc, 0x10u, 0x1au);
            }
            s32 y = 0x33;
            P<u32> slot = self + 0x544;
            s32 n = 8;
            do {
                u32 row = call_this(0x004546d0, self, pic, 0u, 10u);
                *slot = row;
                if (row != 0) call_virtual(row, 0xc, 0xa6u, y);
                slot++;
                y += 0x19;
            } while (--n != 0);
        }
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x3868u);
        if (pic != 0 && call_this<bool>(0x004255f0, pic)) {
            s32 x = 0x10;
            P<u32> slot = self + 0x584;
            s32 n = 4;
            do {
                u32 tab = call_this(0x004546d0, self, pic, 0u, 0u);
                *slot = tab;
                call_virtual(tab, 0xc, x, 0x3bu);
                slot++;
                x += 0x32;
            } while (--n != 0);
        }
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x3869u);
        if (pic != 0 && call_this<bool>(0x004255f0, pic)) {
            s32 x = 0x10;
            P<u32> slot = self + 0x594;
            s32 n = 4;
            do {
                u32 tab = call_this(0x004546d0, self, pic, 0u, 0u);
                *slot = tab;
                call_virtual(tab, 0xc, x, 0x95u);
                slot++;
                x += 0x32;
            } while (--n != 0);
        }
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x3802u);
        if (pic != 0 && call_this<bool>(0x004255f0, pic)) {
            u32 part = call_this(0x004546d0, self, pic, 0u, 0u);
            *P<u32>(self + 0x564) = part;
            *P<u32>(self + 0xdc) = part;
        }
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x3803u);
        if (pic != 0 && call_this<bool>(0x004255f0, pic)) {
            u32 part = call_this(0x004546d0, self, pic, 0u, 0u);
            *P<u32>(self + 0x568) = part;
            *P<u32>(self + 0xd8) = part;
        }
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x2c07u);
        if (pic != 0 && call_this<bool>(0x004255f0, pic)) {
            u32 part = call_this(0x004546d0, self, pic, 0u, 0u);
            *P<u32>(self + 0x56c) = part;
            if (part != 0) call_virtual(part, 0xc, 0xa6u, 0x1au);
        }
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x2c08u);
        if (pic != 0 && call_this<bool>(0x004255f0, pic)) {
            u32 part = call_this(0x004546d0, self, pic, 0u, 0u);
            *P<u32>(self + 0x570) = part;
            if (part != 0) call_virtual(part, 0xc, 0xa6u, 0xfbu);
        }
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x3864u);
        if (pic != 0 && call_this<bool>(0x004255f0, pic)) {
            u32 part = call_this(0x004546d0, self, pic, 0u, 0u);
            *P<u32>(self + 0x574) = part;
            if (part != 0) call_virtual(part, 0xc, 0xecu, 0x97u);
        }
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x3865u);
        if (pic != 0 && call_this<bool>(0x004255f0, pic)) {
            u32 part = call_this(0x004546d0, self, pic, 0u, 0u);
            *P<u32>(self + 0x578) = part;
            if (part != 0) call_virtual(part, 0xc, 0xa6u, 0x97u);
        }
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x3867u);
        if (pic != 0 && call_this<bool>(0x004255f0, pic)) {
            u32 part = call_this(0x004546d0, self, pic, 0u, 0u);
            *P<u32>(self + 0x57c) = part;
            if (part != 0) call_virtual(part, 0xc, 0xa6u, 0x33u);
        }
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x3866u);
        if (pic != 0 && call_this<bool>(0x004255f0, pic)) {
            u32 part = call_this(0x004546d0, self, pic, 0u, 0u);
            *P<u32>(self + 0x580) = part;
            if (part != 0) call_virtual(part, 0xc, 0xecu, 0x33u);
        }
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x380eu);
        if (pic != 0 && call_this<bool>(0x004255f0, pic))
            *P<u32>(self + 0x5a4) = call_this(0x004546d0, self, pic, 0u, 0u);
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x380fu);
        if (pic != 0 && call_this<bool>(0x004255f0, pic))
            *P<u32>(self + 0x5a8) = call_this(0x004546d0, self, pic, 0u, 0u);
    }
    {
        u32 pic = call_this(0x00446ea0, 0x004855e8u, 0x3810u);
        if (pic != 0 && call_this<bool>(0x004255f0, pic))
            *P<u32>(self + 0x5ac) = call_this(0x004546d0, self, pic, 0u, 0u);
    }
    bool ok;
    if (call_virtual<bool>(self + 0x4b0, 0x18, 0x3809u, -1, 0u) && first != 0) ok = true;
    else ok = false;
    if (call_virtual<bool>(self + 0xe0, 0x18, 0x2402u, -1, 0u) && ok) ok = true;
    else ok = false;
    if (call_virtual<bool>(self + 0x428, 0x18, 0x386au, -1, 0u) && ok) ok = true;
    else ok = false;
    if (call_virtual<bool>(self + 0x168, 0x18, 0x386bu, -1, 0u) && ok) ok = true;
    else ok = false;
    u32 ctl = self + 0x1f0;
    s32 n = 3;
    do {
        if (call_virtual<bool>(ctl, 0x18, 0x386cu, -1, 0u) && ok) ok = true;
        else ok = false;
        ctl += 0x88;
    } while (--n != 0);
    call_virtual(self, 0xc, 10u, 10u);
    return ok;
}
DECOMP_THISCALL(0x00458c90, PartsWnd_Build);
#pragma pack(1)
struct InfoList {
    u32 vtbl;
    u32 _4;
    Rect area;              // +8
    u8 _18[0x48 - 0x18];
};

struct InfoTarget {
    u32 vtbl;
    u8 _4[0x18 - 0x4];
    u8 live;                // +18
    u8 _19[0x40 - 0x19];
    u32 info;               // +40
    u8 _44[0x88 - 0x44];
    u8 flags;               // +88
    u8 _89[0x11c - 0x89];
    u32 shown;              // +11C
    u32 busy;               // +120
    u8 _124[0x128 - 0x124];
    u8 marked;              // +128
};

struct TargetInfo {
    u8 _0[4];
    s32 index;              // +4
    u8 kind;                // +8
};

struct InfoPanel {
    u32 vtbl;
    u32 _4;
    Rect area;              // +8
    u8 _18[0x88 - 0x18];
    u8 open;                // +88
    u8 _89[3];
    u32 opened_at;          // +8C
    u8 x90;                 // +90
    u8 _91[0x398 - 0x91];
    u16 mode;               // +398
    u16 prev_mode;          // +39A
    u8 x39c;                // +39C
    u8 x39d;                // +39D
    u8 _39e[2];
    InfoList list;          // +3A0
    u32 x3e8;               // +3E8
    u8 _3ec[0x538 - 0x3ec];
    u32 target;             // +538
    s32 first;              // +53C
    u8 _540[4];
    u32 items[8];           // +544
    u8 _564[0x56c - 0x564];
    u32 item_a;             // +56C
    u32 item_b;             // +570
};
#pragma pack()

static inline bool PlayModeIs3() { return G<u32>(0x004851f4) == 3; }

// 00459180: shows the info panel for a target (thiscall, 1 argument) in play mode 3, or closes
// it (no target, no info, other mode, or 0042cf90 says no). The mode is the kind byte of the
// target's info; each kind fills the list at +3A0h its own way and moves it by the rectangle
// that 00425a50 gives for its area. Returns +88h (open).
static u8 InfoPanel_Show(P<InfoPanel> self, P<InfoTarget> target) {
    if (self->mode == 3 && self->target != 0 && P<InfoTarget>(self->target)->live == 1 && P<InfoTarget>(self->target)->busy == 0) {
        P<InfoTarget>(self->target)->shown = 0;
        P<InfoTarget>(self->target)->marked = 0;
        call_virtual(self->target, 0x1c, 0u);
    }
    if (target == 0 || target->info == 0 || !PlayModeIs3() || !rt_call<bool>(0x0042cf90, target)) {
        call_virtual(self, 4);
        self->open = 0;
        self->mode = 0;
        if (self->x90 != 0) self->x90 = 0;
        G<u32>(0x004fd3e0) = G<u8>(0x00485328) != 0 ? 0x004852a0u : 0u;
        if (self->x3e8 != 0) call_this(0x0040eca0, self->x3e8);
        call_virtual(P<InfoList>(&self->list), 0x18, 0u, -1, 0u);
        call_this(0x00455840, 0x004aad08u, *P<Rect>(&self->area));
        return self->open;
    }
    self->open = 1;
    self->prev_mode = self->mode;
    self->mode = target->info == 0 ? (u8)0 : P<TargetInfo>(target->info)->kind;
    G<u32>(0x004fd3e0) = self;
    self->target = target;
    self->opened_at = G<u32>(0x004a99b4);
    self->x39d = 0;
    if (self->prev_mode != self->mode) self->x39c = 0;
    if (self->x3e8 != 0) call_this(0x0040eca0, self->x3e8);
    StackBuf r(0x10);
    switch (self->mode) {
    case 7: {
        s32 first = -1;
        if (G<u32>(0x004854a0) > 0) first = call_virtual<s32>(0x00485494u, 0x40, target, 0u, G<u32>(0x004854a0) - 1);
        if (self->first < first - 6 || self->first > first) self->first = first;
        call_this(0x0045a330, self, self->first);
        if (call_virtual<u8>(P<InfoList>(&self->list), 0x18, P<TargetInfo>(P<InfoTarget>(self->target)->info)->index + 1, P<InfoTarget>(self->target)->flags >> 1, 0u) == 1) {
            *P<Rect>(r.a) = self->list.area;
            rt_call(0x00425a50, 0x00478538u, r.a);
            call_virtual(P<InfoList>(&self->list), 0xc, self->area.left + P<Rect>(r.a)->left, self->area.top + P<Rect>(r.a)->top);
        }
        break;
    }
    case 8: {
        for (s32 i = 0; i < 8; i++) {
            call_this(0x0040d170, self->items[i], 3u);
            call_this(0x00449070, self->items[i], 0x004851d0u);
            call_virtual(self->items[i], 0x20);
        }
        call_this(0x0040d170, self->item_a, 3u);
        call_this(0x0040d170, self->item_b, 3u);
        if (call_virtual<u8>(P<InfoList>(&self->list), 0x18, P<TargetInfo>(P<InfoTarget>(self->target)->info)->index + 1, -1, 0u) == 1) {
            *P<Rect>(r.a) = self->list.area;
            rt_call(0x00425a50, 0x00478538u, r.a);
            call_virtual(P<InfoList>(&self->list), 0xc, self->area.left + P<Rect>(r.a)->left, self->area.top + P<Rect>(r.a)->top);
        }
        break;
    }
    case 2:
    case 4:
        call_this(0x0045a400, self);
        if (call_virtual<u8>(P<InfoList>(&self->list), 0x18, P<TargetInfo>(P<InfoTarget>(self->target)->info)->index + 1, -1, 0u) == 1) {
            *P<Rect>(r.a) = self->list.area;
            rt_call(0x00425a50, 0x00478538u, r.a);
            call_virtual(P<InfoList>(&self->list), 0xc, self->area.left + P<Rect>(r.a)->left, self->area.top + P<Rect>(r.a)->top);
        }
        call_this(0x00447400, 0x004855e8u, G<u32>(0x004a99b4), 1u);
        break;
    case 6:
        call_this(0x0045a480, self);
        if (call_virtual<u8>(P<InfoList>(&self->list), 0x18, P<TargetInfo>(P<InfoTarget>(self->target)->info)->index + 1, -1, 0u) == 1) {
            if (self->x3e8 != 0) call_this(0x0040eca0, self->x3e8);
            *P<Rect>(r.a) = self->list.area;
            rt_call(0x00425a50, 0x00478538u, r.a);
            call_virtual(P<InfoList>(&self->list), 0xc, self->area.left + P<Rect>(r.a)->left, self->area.top + P<Rect>(r.a)->top);
        }
        break;
    case 12:
        call_this(0x0045a400, self);
        if (call_virtual<u8>(P<InfoList>(&self->list), 0x18, P<TargetInfo>(P<InfoTarget>(self->target)->info)->index, -1, 0u) == 1) {
            *P<Rect>(r.a) = self->list.area;
            rt_call(0x00425a50, 0x00478538u, r.a);
            call_virtual(P<InfoList>(&self->list), 0xc, self->area.left + P<Rect>(r.a)->left, self->area.top + P<Rect>(r.a)->top);
        }
        break;
    case 3:
        self->x39c = 1;
        if (call_virtual<u8>(P<InfoList>(&self->list), 0x18, P<TargetInfo>(P<InfoTarget>(self->target)->info)->index + 1, -1, 0u) == 1) {
            *P<Rect>(r.a) = self->list.area;
            rt_call(0x00425a50, 0x00478538u, r.a);
            call_virtual(P<InfoList>(&self->list), 0xc, self->area.left + P<Rect>(r.a)->left, self->area.top + P<Rect>(r.a)->top);
        }
        P<InfoTarget>(self->target)->shown = 1;
        P<InfoTarget>(self->target)->marked = 1;
        call_virtual(self->target, 0x1c, 1u);
        break;
    }
    call_this(0x004597e0, self);
    call_this(0x00459720, self);
    call_virtual(self, 4);
    return self->open;
}
DECOMP_THISCALL(0x00459180, InfoPanel_Show);

// 00459720: keeps the object's rectangle (+8h) inside the view: if it overlaps either of the
// rectangles 004852A8 or 0048538C, moves it (slot 0Ch with x, y) to put its right and bottom
// edges at the view origin 00485228/0048522C; then, per axis, if it lies before the clip
// position (004AAD24 / 004AAD28) or past it by more than the bounds of its image (+40h: width
// +14h, height +16h) plus the view origin, moves it back (slot 0Ch).
static void Obj_KeepInView(P<u8> self) {
    StackBuf hit(0x10);
    P<s32> box = self + 8;
    if (call_import(0x0047726c, hit.a, box.a, 0x004852a8u) != 0 ||
        call_import(0x0047726c, hit.a, box.a, 0x0048538cu) != 0)
        call_virtual(self, 0x0c, G<s32>(0x00485228) - *P<s32>(self + 0x10), G<s32>(0x0048522c) - *P<s32>(self + 0x14));
    s32 x = box[0];
    s32 v = G<s32>(0x004aad24);
    if (x < v) call_virtual(self, 0x0c, v, *P<s32>(self + 0xc));
    else if (x > v - *P<u16>(*P<u32>(self + 0x40) + 0x14) + G<s32>(0x00485228))
        call_virtual(self, 0x0c, v - *P<u16>(*P<u32>(self + 0x40) + 0x14) + G<s32>(0x00485228), *P<s32>(self + 0xc));
    s32 y = *P<s32>(self + 0xc);
    v = G<s32>(0x004aad28);
    if (y < v) call_virtual(self, 0x0c, box[0], v);
    else if (y > v - *P<u16>(*P<u32>(self + 0x40) + 0x16) + G<s32>(0x0048522c))
        call_virtual(self, 0x0c, box[0], v - *P<u16>(*P<u32>(self + 0x40) + 0x16) + G<s32>(0x0048522c));
}
DECOMP_THISCALL(0x00459720, Obj_KeepInView);

// A dialog control: state at +48h (0040D170 sets it), shown/enabled flag at +56h.
struct Ctl459 {
    u32 vtable;
    u8 pad4[0x44];
    u16 state;      // +48h
    u8 pad4a[0xc];
    u8 enabled;     // +56h
    u8 pad57;
    u8 f58;         // +58h
};

// A row of the dialog (88h bytes, its own vtable): flag at +24h.
struct Row459 {
    u32 vtable;
    u8 pad4[0x20];
    u8 shown;       // +24h
    u8 pad25[0x88 - 0x25];
};

struct Train459 {
    u8 pad0[0x40];
    u32 kind;       // +40h: 0 or an object whose +4 is the id
};

struct Player459 {
    u8 pad0[0x10];
    P<Train459> engine;   // +10h
    P<Train459> cars[3];  // +14h
    u8 pad20[0x64 - 0x20];
    s32 state;            // +64h
};

// The setup dialog (004597E0).
struct Setup459 {
    u32 vtable;
    u32 f4;
    s32 x, y;               // +8, +Ch
    u8 pad10[0x168 - 0x10];
    Row459 rows[4];         // +168h
    u8 pad388[0x398 - 0x388];
    u16 mode;               // +398h
    u8 pad39a[2];
    u8 networked;           // +39Ch
    u8 joining;             // +39Dh
    u8 pad39e[0x3c4 - 0x39e];
    u8 f3c4;                // +3C4h
    u8 pad3c5[0x44c - 0x3c5];
    u8 f44c;                // +44Ch
    u8 pad44d[0x4d4 - 0x44d];
    u8 f4d4;                // +4D4h
    u8 pad4d5[0x538 - 0x4d5];
    u32 game;               // +538h
    u32 f53c;
    P<Ctl459> title;        // +540h
    P<Ctl459> options[8];   // +544h
    P<Ctl459> c564, c568, c56c, c570, c574, c578, c57c, c580;  // +564h..+580h
    P<Ctl459> left[4];      // +584h
    P<Ctl459> right[4];     // +594h
    P<Ctl459> c5a4, c5a8, c5ac;  // +5A4h..+5ACh
};

// The id of a train part's kind, -1 when it has none.
static inline s32 Train459_Id(P<Train459> part) {
    if (part->kind == 0) return -1;
    return *P<s32>(part->kind + 4);
}

// 004597e0: sets up the dialog for the current mode (+398h), network (+39Ch) and joining (+39Dh)
// flags: the title text and caption, which controls are enabled, their states (0040D170) and
// places, the train rows' values from the joined player, then lays the dialog out (slot Ch).
static void Setup459_Refresh(P<Setup459> self) {
    if (self->networked != 0) call_virtual(self, 0x18, 0x3800u, 0u, 1u);
    else call_virtual(self, 0x18, 0x3801u, 0u, 1u);
    bool six = self->mode == 6 ? true : false;
    bool three = self->mode == 3 ? true : false;
    if (six && self->game != 0) call_this(0x00449070, self->title, *P<u32>(*P<u32>(self->game + 0x44c) + 0x10) + 0x7c);
    else call_this(0x00449070, self->title, self->game + 0x7c);
    self->title->f58 = 1;
    self->title->enabled = self->joining == 0;
    call_virtual(self->title, 0x20);
    self->f3c4 = (self->joining != 0 || six) ? 0 : 1;
    self->f4d4 = six;
    self->c5a4->enabled = six;
    call_virtual(self->c5a4, 0x20);
    self->c5a8->enabled = six;
    call_virtual(self->c5a8, 0x20);
    self->c5ac->enabled = six;
    call_virtual(self->c5ac, 0x20);
    self->c564->enabled = 1;
    call_virtual(self->c564, 0x20);
    self->c568->enabled = 1;
    if (self->networked != 0) {
        if (self->joining != 0) goto all;
        call_this(0x0040d170, self->c568, (s16)2);
    } else {
        u16 mode = self->mode;
        if (mode == 8 || ((mode == 0xc || mode == 4 || mode == 2) && *P<u8>(self->game + 0x8d) == 0)) goto all;
        call_this(0x0040d170, self->c568, (s16)1);
    }
    if (0) {
    all:  // reached only by the two gotos above
        call_this(0x0040d170, self->c568, (s16)3);
    }
    call_virtual(self->c568, 0x20);
    self->c56c->enabled = (self->networked == 0 || three) ? 0 : 1;
    call_virtual(self->c56c, 0x20);
    for (s32 i = 0; i < 8; i++) {
        self->options[i]->enabled = (self->networked == 0 || three) ? 0 : 1;
        call_virtual(self->options[i], 0x20);
    }
    self->c570->enabled = (self->networked == 0 || three) ? 0 : 1;
    call_virtual(self->c570, 0x20);
    if (self->joining != 0) {
        self->c578->enabled = 0;
        call_virtual(self->c578, 0x20);
        self->c57c->enabled = *P<u32>(self->game + 0x120) == 0;
        call_virtual(self->c57c, 0xc, 0x8cu, 0xb8u);
        call_virtual(self->c57c, 0x20);
        self->c580->enabled = *P<u32>(self->game + 0x120) != 0;
        call_virtual(self->c580, 0xc, 0x8cu, 0xb8u);
        call_virtual(self->c580, 0x20);
        self->c574->enabled = 0;
    } else {
        self->c578->enabled = three;
        call_virtual(self->c578, 0x20);
        self->c57c->enabled = three;
        call_virtual(self->c57c, 0xc, 0xa6u, 0x33u);
        call_virtual(self->c57c, 0x20);
        self->c580->enabled = three;
        call_virtual(self->c580, 0xc, 0xecu, 0x33u);
        call_virtual(self->c580, 0x20);
        self->c574->enabled = three;
        call_virtual(self->c574, 0x20);
        if (three) {
            if (*P<u32>(self->game + 0x120) == 0) {
                if (!call_this<bool>(0x0044dbb0, 0x004a98b0u)) {
                    if (self->c57c->state == 3) call_this(0x0040d170, self->c57c, (s16)1);
                } else {
                    call_this(0x0040d170, self->c57c, (s16)3);
                }
                call_this(0x0040d170, self->c578, (s16)3);
                call_this(0x0040d170, self->c580, (s16)3);
                call_this(0x0040d170, self->c574, (s16)3);
            } else {
                call_this(0x0040d170, self->c57c, (s16)3);
                if (*P<s32>(*P<u32>(self->game + 0x120) + 0x64) == 2) {
                    if (self->c578->state == 3) call_this(0x0040d170, self->c578, (s16)1);
                    if (self->c580->state == 3) call_this(0x0040d170, self->c580, (s16)1);
                    if (self->c574->state == 3) call_this(0x0040d170, self->c574, (s16)1);
                } else {
                    call_this(0x0040d170, self->c578, (s16)3);
                    call_this(0x0040d170, self->c580, (s16)3);
                    call_this(0x0040d170, self->c574, (s16)3);
                }
            }
            call_virtual(self->c57c, 0x20);
            call_virtual(self->c578, 0x20);
            call_virtual(self->c580, 0x20);
            call_virtual(self->c574, 0x20);
        }
    }
    s32 k;
    for (k = 0; k < 4; k++) {
        self->left[k]->enabled = self->joining;
        call_virtual(self->left[k], 0x20);
        self->right[k]->enabled = self->joining;
        call_virtual(self->right[k], 0x20);
    }
    self->f44c = self->joining;
    for (k = 0; k < 4; k++) self->rows[k].shown = self->joining;
    if (three && self->joining != 0) {
        P<Player459> player = *P<u32>(self->game + 0x120);
        if (player != 0) {
            s32 id;
            id = Train459_Id(player->engine);
            call_virtual(P<Row459>(&self->rows[0]), 0x1c, (id - 0x1804) / 2);
            for (k = 0; k < 3; k++) {
                if (player->cars[k] != 0) {
                    id = Train459_Id(player->cars[k]);
                    call_virtual(P<Row459>(&self->rows[k + 1]), 0x1c, (id - 0x1866) / 2 + 1);
                } else {
                    call_virtual(P<Row459>(&self->rows[k + 1]), 0x1c, 0);
                }
            }
        }
    }
    call_virtual(self, 0xc, self->x, self->y);
}
DECOMP_THISCALL(0x004597e0, Setup459_Refresh);

// 00459d40: runs 00454890, then calls virtual slot 4 of the embedded object at +E0h.
static void Panel_RefreshEmbedded(P<u8> self) {
    call_this(0x00454890, self);
    call_virtual(self + 0xe0, 4);
}
DECOMP_THISCALL(0x00459d40, Panel_RefreshEmbedded);

// 00459d60: is the point (x, y) inside the object, or accepted by the embedded object at +E0h (slot 8)?
static u32 Panel_HitTest(P<u8> self, s32 x, s32 y) {
    if (call_this<bool>(0x00436a10, self, x, y) || call_virtual<bool>(self + 0xe0, 8, x, y)) return 1;
    return 0;
}
DECOMP_THISCALL(0x00459d60, Panel_HitTest);


// 004497a0 Toolbox_Step: compiled in another source file.

// rand() (00466150) between lo and hi, either way round. A macro in the
// original: its arguments are read again where they're used.
#define RANDOM_BETWEEN(lo, hi) \
    ((hi) >= (lo) ? ((hi) - (lo) + 1 == 0 ? (lo) : (s32)rt_call(0x00466150) % ((hi) - (lo) + 1) + (lo)) \
                  : ((lo) - (hi) + 1 == 0 ? (hi) : (s32)rt_call(0x00466150) % ((lo) - (hi) + 1) + (hi)))

// 00459da0: the train-control window's step (004A9EF0; shown when +88h is
// set). It closes (00459180) when its train item (+538h) isn't active. Its
// page (+E0h) shows hover (method 1Ch, redraw of +E8h) under the mouse. With
// its gauges open (+44Ch): the gauge panel (+428h, method 28h) updates and,
// when +47Ch is set, the four 88h-byte dials from +168h get random needle
// positions (method 1Ch: rand() % frame count of their image, +1Ah). Dragged
// (+90h) it follows the mouse; otherwise its entries get method 50h, the
// speed display (+3A0h, when +3E0h) follows the train's +88h / 2 in mode 7
// (16-bit +398h), mode 3 runs 004597e0 once per clock second (+8Ch against
// 004A99B4) and calls 0044f560(0Ch, 0) of 004FD38C, and mode 6 sets the
// direction and stop buttons (+5A4h, +5ACh, +5A8h; the train is the item's
// +44Ch: state +5Ch, direction +8, track +58h against +24h) and the display
// +4B0h, runs 0045a480 for train states 0 and 1, closes for +68h = 2, +60h
// set or +64h = 2, and calls 0044f560(0Bh, 0). The result is what the
// original leaves in EAX.
static void TrainWindow_Step(P<u8> self) {
    if (!self[0x88]) {
        leave_eax(incoming_eax() & ~0xffu);
        return;
    }
    if (*P<u8>(*P<u32>(self + 0x538) + 0x18) != 1) {
        call_this(0x00459180, self, 0u);
        return;
    }
    u32 page = self + 0xe0;
    if (call_virtual<bool>(page, 8, G<u32>(0x00485564), G<u32>(0x00485568)) && *P<u32>(self + 0x108) != 1) {
        call_virtual(page, 0x1c, 1u);
        call_this(0x00455840, 0x004aad08u, *P<Rect>(self + 0xe8));
    }
    if (!call_virtual<bool>(page, 8, G<u32>(0x00485564), G<u32>(0x00485568))) {
        u32 v = *P<u32>(self + 0x108);
        leave_eax(v);
        if (v) {
            call_virtual(page, 0x1c, 0u);
            call_this(0x00455840, 0x004aad08u, *P<Rect>(self + 0xe8));
        }
    }
    leave_eax((incoming_eax() & ~0xffu) | self[0x44c]);
    if (self[0x44c]) {
        call_virtual(self + 0x428, 0x28);
        u32 spin = *P<u32>(self + 0x47c);
        leave_eax(spin);
        if (spin) {
            for (u32 k = 0; k < 4; k++) {
                u32 frames = self + 0x1a8 + k * 0x88;  // the dial's frame table (+40h)
                call_virtual(frames - 0x40, 0x1c, (u32)RANDOM_BETWEEN(0, *P<u16>(*P<u32>(frames) + 0x1a) - 1));
            }
        }
    }
    if (self[0x90] == 1) {
        call_virtual(self, 0xc, G<u32>(0x00485564) - *P<u32>(self + 0x94), G<u32>(0x00485568) - *P<u32>(self + 0x98));
        return;
    }
    call_this<Point>(0x00436a40, self, G<u32>(0x00485564), G<u32>(0x00485568));
    for (u32 e = *P<u32>(self + 0xd0); e; e = *P<u32>(e + 0x28)) call_virtual(self, 0x50, e);
    if (*P<u32>(self + 0x3e0)) {
        if (*P<u16>(self + 0x398) == 7) {
            s16 v = (u8)(*P<u8>(*P<u32>(self + 0x538) + 0x88) >> 1);
            if (*P<s32>(self + 0x3c8) != v) call_virtual(self + 0x3a0, 0x1c, (s32)v);
        }
        call_virtual(self + 0x3a0, 0x28);
    } else {
        leave_eax(0);
    }
    if (*P<u16>(self + 0x398) == 3) {
        leave_eax(G<u32>(0x004a99b4));
        if ((s32)*P<u32>(self + 0x8c) < (s32)G<u32>(0x004a99b4) && self[0x44c] != 1) {
            call_this(0x004597e0, self);
            *P<u32>(self + 0x8c) = G<u32>(0x004a99b4);
        }
        call_this(0x0044f560, G<u32>(0x004fd38c), 0xcu, 0u);
    }
    if (*P<u16>(self + 0x398) == 6) {
        u32 train = *P<u32>(*P<u32>(self + 0x538) + 0x44c);
        if (train) {
            u32 dir = *P<u32>(train + 8);
            u16 track = *P<u16>(train + 0x58);
            bool moving = *P<u32>(train + 0x5c) == 2 ? true : false;
            if (moving && dir == 1) {
                if (track == *P<u16>(train + 0x24)) {
                    call_this(0x0040d170, *P<u32>(self + 0x5a4), 2u);
                    call_virtual(self + 0x4b0, 0x1c, 1u);
                } else {
                    call_this(0x0040d170, *P<u32>(self + 0x5a4), 3u);
                    call_virtual(self + 0x4b0, 0x1c, 0u);
                }
            } else {
                call_this(0x0040d170, *P<u32>(self + 0x5a4), 1u);
            }
            if (moving && dir == 0) {
                if (track == *P<u16>(train + 0x24)) {
                    call_this(0x0040d170, *P<u32>(self + 0x5ac), 2u);
                    call_virtual(self + 0x4b0, 0x1c, 3u);
                } else {
                    call_this(0x0040d170, *P<u32>(self + 0x5ac), 3u);
                    call_virtual(self + 0x4b0, 0x1c, 4u);
                }
            } else {
                call_this(0x0040d170, *P<u32>(self + 0x5ac), 1u);
            }
            if (!moving) {
                call_this(0x0040d170, *P<u32>(self + 0x5a8), 2u);
                call_virtual(self + 0x4b0, 0x1c, 2u);
            } else {
                call_this(0x0040d170, *P<u32>(self + 0x5a8), 1u);
            }
            u32 s = *P<u32>(train + 0x5c);
            if (s == 0 || s == 1) call_this(0x0045a480, self);
            if (*P<u32>(train + 0x68) == 2 || *P<u32>(train + 0x60) || *P<u32>(train + 0x64) == 2) call_this(0x00459180, self, 0u);
        }
        call_this(0x0044f560, G<u32>(0x004fd38c), 0xbu, 0u);
    }
}
DECOMP_THISCALL(0x00459da0, TrainWindow_Step);

// 0045a1a0: draws a window and its parts when shown (+88h): itself
// (00454900), the part at +E0h, the part at +3A0h (methods 2Ch and 30h) when
// +3E0h is set and +3B8h is 1, the part at +428h and the four 88h-byte parts
// from +168h when +44Ch is set, and the part at +4B0h. Each gets the rectangle,
// `extra` and 0. The result (AL only, as in the original) is the last call's,
// or the flag byte when not shown.
static u8 Window_Draw(P<u8> self, Rect r, u32 extra) {
    u8 shown = self[0x88];
    if (!shown) return shown;
    call_this(0x00454900, self, r, extra, 0u);
    call_virtual(self + 0xe0, 0x2c, r, extra, 0u);
    if (*P<u32>(self + 0x3e0) && self[0x3b8] == 1) {
        call_virtual(self + 0x3a0, 0x2c, r, extra, 0u);
        call_virtual(self + 0x3a0, 0x30, r, extra, 0u);
    }
    if (self[0x44c]) {
        call_virtual(self + 0x428, 0x2c, r, extra, 0u);
        for (u32 k = 0; k < 4; k++) call_virtual(self + 0x168 + k * 0x88, 0x2c, r, extra, 0u);
    }
    return call_virtual(self + 0x4b0, 0x2c, r, extra, 0u);
}
DECOMP_THISCALL(0x0045a1a0, Window_Draw);

// The list object 00485494 is a global object: its address taken as a G<> (not a number)
// gives the original's vtable load into EDX and the argument in ECX.
// 0045a330: fills the eight slot buttons (pointers from +544h) with the entries starting at
// index `first` of the list object 00485494 (slot 20h): each button is set to state 2 for the
// selected entry (+538h) else 1 and shows the entry's name (+7Ch; empty if there is none or
// its kind byte +18h isn't 1), then redrawn (slot 20h); the first index goes to +53Ch. The
// button at +56Ch is set to 3 when that index is 0, else 1; the one at +570h to 1 if the last
// entry exists, else 3.
struct SlotList {
    u8 pad[0x538];
    u32 selected;
    u32 first;
    u32 pad2;
    u32 button[8];
    u32 pad3[2];
    u32 prev_button;
    u32 next_button;
};
static void SlotList_Fill(P<SlotList> self, u32 first) {
    u32 entry;
    u32 i;
    call_this(0x00449410, 0x0048544cu);
    i = 0;
    do {
        entry = call_virtual(&G<u32>(0x00485494), 0x20, (u32)(i + first));
        if (entry == self->selected)
            call_this(0x0040d170, self->button[i], 2u);
        else
            call_this(0x0040d170, self->button[i], 1u);
        if (entry == 0 || *P<u8>(entry + 0x18) != 1)
            call_this(0x00449070, self->button[i], 0x004851d0u);
        else
            call_this(0x00449070, self->button[i], entry + 0x7c);
        call_virtual(self->button[i], 0x20);
        i++;
    } while (i < 8);
    self->first = first;
    call_this(0x00449420, 0x0048544cu);
    if (self->first > 0u)
        call_this(0x0040d170, self->prev_button, 1u);
    else
        call_this(0x0040d170, self->prev_button, 3u);
    if (entry != 0) {
        call_this(0x0040d170, self->next_button, 1u);
        return;
    }
    call_this(0x0040d170, self->next_button, 3u);
}
DECOMP_THISCALL(0x0045a330, SlotList_Fill);

struct LabelTable {  // the table behind +538h: entries from +90h
    u8 pad[0x90];
    s32 entries[8];
};
struct LabelPanel {
    u8 pad[0x538];
    P<LabelTable> table;  // +538h
    u8 pad53c[0x544 - 0x53c];
    u32 labels[8];  // +544h
    u8 pad564[0x56c - 0x564];
    u32 extraA;  // +56Ch
    u32 extraB;  // +570h
};

// 0045a400: refreshes the 8 label objects at +544h: for each slot, if it is one of the first 5 and its
// entry (table at (+538h)+90h) is set, the label is shown (mode 1) with the name at entry +7Ch, otherwise
// hidden (mode 3) with the empty text (004851d0); then the label is redrawn (virtual slot 20h).
// Finally the two labels at +56Ch and +570h are hidden.
static void Labels_Refresh(P<LabelPanel> self) {
    P<LabelTable> table = self->table;
    for (u8 i = 0; i < 8; i++) {
        if (i < 5 && table->entries[i] != 0) {
            call_this(0x0040d170, self->labels[i], 1u);
            call_this(0x00449070, self->labels[i], table->entries[i] + 0x7c);
        } else {
            call_this(0x0040d170, self->labels[i], 3u);
            call_this(0x00449070, self->labels[i], 0x004851d0u);
        }
        call_virtual(self->labels[i], 0x20);
    }
    call_this(0x0040d170, self->extraA, 3u);
    call_this(0x0040d170, self->extraB, 3u);
}
DECOMP_THISCALL(0x0045a400, Labels_Refresh);

struct SlotItem {
    u8 pad0[0x7c];
    char name[4];  // +7Ch
};
struct SlotTable {
    u8 pad0[0x38];
    P<SlotItem> items[8];  // +38h
};
struct SlotOwner {
    u8 pad0[0x44c];
    P<SlotTable> table;  // +44Ch
};
struct SlotPanel {
    u8 pad0[0x538];
    P<SlotOwner> owner;  // +538h
    u8 pad53c[8];
    u32 slots[8];  // +544h
    u8 pad564[8];
    u32 extra1;  // +56Ch
    u32 extra2;  // +570h
};
// 0045a480: fills the 8 slots (+544h) from the item table of the owner (+538h, its +44Ch): a slot
// with an item shows it (state 1, its name at +7Ch), an empty one is state 3 with the default name
// 004851D0; each is then refreshed (virtual slot 20h). Finally the two objects at +56Ch and +570h
// get state 3.
static void SlotPanel_ShowItems(P<SlotPanel> self) {
    P<SlotTable> table = self->owner->table;
    if (table != 0u) {
        for (u32 i = 0; i < 8; i++) {
            if (table->items[i] != 0u) {
                call_this(0x0040d170, self->slots[i], 1u);
                call_this(0x00449070, self->slots[i], P<char>(&table->items[i]->name[0]));
            } else {
                call_this(0x0040d170, self->slots[i], 3u);
                call_this(0x00449070, self->slots[i], 0x004851d0u);
            }
            call_virtual(self->slots[i], 0x20);
        }
        call_this(0x0040d170, self->extra1, 3u);
        call_this(0x0040d170, self->extra2, 3u);
    }
}
DECOMP_THISCALL(0x0045a480, SlotPanel_ShowItems);


// DECOMP_SYMBOLS 14: STAND-IN, register choices of 0045a500 with the library functions named (the names and functions before it set them)
// 0045a500 Panel_MoveTo: matched with DECOMP_EXTERN for the view origin 004aad24/28 (no local for it; the packed
// 485558h point computed in one expression with 16-bit adds).
struct PanelPart {  // an embedded drawable part (88h bytes): its vtable first
    u32 vtbl;
    u32 pad4;
    Rect area;  // +8
    u8 shown;  // +18h
    u8 pad19[0x40 - 0x19];
    u32 image;  // +40h
    u8 pad44[0x88 - 0x44];
};
struct Panel {  // the panel's fields used when it is moved
    u8 pad0[8];
    s32 x;  // +8
    s32 y;  // +Ch
    u8 pad1[0x38 - 0x10];
    s32 width;  // +38h
    s32 height;  // +3Ch
    u8 pad2[0x90 - 0x40];
    u8 has_pointer;  // +90h
    u8 pad3[3];
    s32 pointer_x;  // +94h
    s32 pointer_y;  // +98h
    u8 pad4[0xe0 - 0x9c];
    PanelPart title;  // +E0h
    PanelPart buttons[4];  // +168h
    u8 pad5[0x398 - 0x388];
    u16 kind;  // +398h
    u8 pad6[2];
    u8 wide_title;  // +39Ch
    u8 pad7[3];
    PanelPart icon;  // +3A0h
    PanelPart badge;  // +428h
    PanelPart mark;  // +4B0h
};

// 0045a500: moves the panel to (x, y) kept on the screen, then moves its parts with it and, if
// it holds the pointer, moves the pointer along.
static void Panel_MoveTo(P<Panel> self, s32 x, s32 y) {
    s32 cy = y;
    s32 cx = x;
    if (cx < 0) cx = 0;
    s32 limit = G<s32>(0x004aad0c) - self->width;
    if (cx > limit) cx = limit;
    if (cy < 0) cy = 0;
    limit = G<s32>(0x004aad10) - self->height;
    if (cy > limit) cy = limit;
    call_this(0x00454820, self, cx, cy);
    if (self->wide_title != 0) call_virtual(self.a + 0xe0, 0xc, cx + 0x83, cy - 0xf);
    else call_virtual(self.a + 0xe0, 0xc, cx + 0x38, cy - 0xf);
    StackBuf area(16);
    if (self->icon.shown != 0 && self->icon.image != 0) {
        *P<Rect>(area.a) = self->icon.area;
        if (self->kind == 6) {
            rt_call(0x00425a50, 0x00478538u, area.a);
        } else {
            rt_call(0x00425a50, 0x00478538u, area.a);
        }
        call_virtual(self.a + 0x3a0, 0xc, self->x + P<Rect>(area.a)->left, self->y + P<Rect>(area.a)->top);
    }
    if (self->badge.shown != 0) call_virtual(self.a + 0x428, 0xc, self->x + 0xe6, self->y + 0x22);
    if (self->mark.shown != 0) call_virtual(self.a + 0x4b0, 0xc, self->x + 0x10, self->y + 0x46);
    u32 i = 0;
    u32 part = self.a + 0x168;
    do {
        call_virtual(part, 0xc, i + self->x + 0x10, self->y + 0x5e);
        i += 0x32;
        part += 0x88;
    } while (i < 200);
    if (self->has_pointer != 0 && (cx != x || cy != y)) {
        StackBuf pt(8);
        // DECOMP_EXTERN s32 0x004aad24: the view origin declared here: its sort key above cx/cy keeps `cx - g + px`
        // DECOMP_EXTERN s32 0x004aad28: (as above for y)
        P<Point>(pt.a)->x = cx - G<s32>(0x004aad24) + self->pointer_x;
        P<Point>(pt.a)->y = cy - G<s32>(0x004aad28) + self->pointer_y;
        call_import(0x00477378, *P<u32>(G<u32>(0x004aa4a0) + 8), pt.a);
        call_import(0x00477250, P<Point>(pt.a)->x, P<Point>(pt.a)->y);
        G<u32>(0x00485558) = ((u32)(u16)((s16)(cy - G<s32>(0x004aad28)) + (s16)self->pointer_y) << 16) | (u16)((s16)(cx - G<s32>(0x004aad24)) + (s16)self->pointer_x);
        u32 mouse = 0x004854c8u;
        call_this(0x00410a20, mouse);
    }
}
DECOMP_THISCALL(0x0045a500, Panel_MoveTo);

// DECOMP_SYMBOLS 44: STAND-IN, register choices of 0045a740: the names the constructor 00434500 lost in front of it when it became one class with its destructor (multiples of 4 from 36 to 56 match, measured 0-59)
struct Panel45a {
    u32 vtable;
    u8 pad04[4];
    s32 x, y;           // +08h, +0Ch
    u8 pad10[0x88 - 0x10];
    u8 enabled;         // +88h
    u8 pad89[7];
    u8 dragging;        // +90h
    u8 pad91[3];
    s32 grabX, grabY;   // +94h, +98h
    u8 pad9c[0xe0 - 0x9c];
    u32 partE0;         // +E0h: embedded object
    u8 padE4[0x428 - 0xe4];
    u32 part428;        // +428h: embedded object
    u8 pad42c[0x44c - 0x42c];
    u8 has428;          // +44Ch
    u8 pad44d[0x4b0 - 0x44d];
    u32 part4b0;        // +4B0h: embedded object
    u8 pad4b4[4];
    s32 left4b8;        // +4B8h
    u8 pad4bc[0x4d4 - 0x4bc];
    u8 has4b0;          // +4D4h
    u8 pad4d5[0x4f0 - 0x4d5];
    P<u8> label;        // +4F0h
    u8 pad4f4[0x540 - 0x4f4];
    P<u8> mark540;      // +540h
    u8 pad544[0x5a4 - 0x544];
    P<u8> mark5a4;      // +5A4h
    u8 pad5a8[4];
    P<u8> mark5ac;      // +5ACh
};

// 0045a740: mouse press at (x, y) on the panel: starts a drag when the title part takes it (remembering
// the offset of the pointer 00485574/78), lets the part at +428h take it (and close it), else
// marks the part under it (+54h = 1) and passes it on (004549e0). Returns whether it was used.
// One 004549e0 call after the marks (VC5 copies it into the +5A4h arm) gives x and the part the
// original's registers; a return in that arm swapped them.
static bool Panel45a_Click(P<Panel45a> self, s32 x, s32 y) {
    if (self->enabled != 1) return false;
    if (self->dragging != 0) {
        self->dragging = 0;
        return true;
    }
    if (call_virtual<bool>((u32)self + 0xe0, 8, x, y)) {
        self->grabX = G<s32>(0x00485574) - self->x;
        self->grabY = G<s32>(0x00485578) - self->y;
        self->dragging = 1;
        return true;
    }
    if (self->has428 != 0) {
        P<u32> part = (P<u32>)((u32)self + 0x428);
        if (call_virtual<bool>(part, 8, x, y)) {
            call_virtual(part, 0x1c, 1u);
            return true;
        }
    }
    *P<u8>(self->mark540 + 0x58) = 0;
    if (self->has4b0 != 0 && self->label != 0) {
        if (call_virtual<bool>((u32)self + 0x4b0, 8, x, y)) {
            if (x < self->left4b8 + (*P<u16>(self->label + 0x14) >> 1)) {
                *P<u16>(self->mark5a4 + 0x54) = 1;
            } else {
                *P<u16>(self->mark5ac + 0x54) = 1;
            }
        }
    }
    return call_this<bool>(0x004549e0, self, x, y);
}
DECOMP_THISCALL(0x0045a740, Panel45a_Click);

// 0045a880: the held-object path of the 2C09h arm falling through to the arm's
// `return true` and storing `true` (a bool constant): the original reuses EBX = 1 from the arm's start.
struct EventInfo {  // what an item reports: its event code at +4
    u8 pad0[4];
    s32 code;  // +4
};
struct EventHolder {  // the owner's extra object: a word at +4
    u8 pad0[4];
    s32 word;  // +4
};
struct EventItem {  // a UI item: info at +44h, state at +48h, result at +54h, flags at +56h and +58h
    u32 vtable;
    u8 pad0[0x44 - 4];
    P<EventInfo> info;  // +44h
    s16 state;  // +48h
    u8 pad1[0x54 - 0x4a];
    s16 result;  // +54h
    u8 enabled;  // +56h
    u8 pad2;
    u8 marked;  // +58h
};
struct EventBoard {  // the board: mode word at +398h, holder at +538h, current item at +540h
    u8 pad0[0x398];
    s16 mode;  // +398h
    u8 pad1[0x538 - 0x39a];
    u32 holder;  // +538h
    u8 pad2[4];
    P<EventItem> current;  // +540h
};

// 0045a880: advances an item on an event: nothing for a missing or disabled item or when its
// own handler (virtual 8) says no; otherwise by the event code of its info, moves it from state 1
// (through 0040d170 with 2) to a result state, or marks the current item (code 2C09h).
static bool Item_Advance(P<EventBoard> self, P<EventItem> item, s32 a, s32 b) {
    if (item == 0 || item->enabled == 0) return false;
    if (!call_virtual<bool>(item, 8, a, b)) return false;
    switch (item->info->code) {
    case 0x2c09:
        if (item == self->current) {
            if (self->mode != 6) {
                self->current->marked = 1;
                return true;
            }
            P<EventHolder> held = *P<u32>(self->holder + 0x44c);
            if (held != 0 && held->word == 0) {
                self->current->marked = true;
            }
        } else if (item->state == 1) {
            call_this(0x0040d170, item, 2u);
            item->result = 1;
            return true;
        }
        return true;
    case 0x2c07:
    case 0x2c08:
        if (item->state == 1) {
            call_this(0x0040d170, item, 2u);
            item->result = 3;
            return false;
        }
        return false;
    case 0x3803: {
        s16 st = item->state;
        if (st == 1) {
            call_this(0x0040d170, item, 2u);
            break;
        }
        if (st == 2) {
            call_this(0x0040d170, item, 1u);
            item->result = 1;
            return true;
        }
        break;
    }
    default:
        if (item->state == 1) {
            call_this(0x0040d170, item, 2u);
            item->result = 6;
            return true;
        }
        return true;
    case 0x380f:
        if (item->state == 1) call_this(0x0040d170, item, 2u);
        break;
    case 0x380e:
    case 0x3810: {
        s16 st = item->state;
        if (st == 1) {
            call_this(0x0040d170, item, 2u);
            break;
        }
        if (st == 2) {
            call_this(0x0040d170, item, 3u);
            item->result = 1;
            return true;
        }
        if (st == 3) call_this(0x0040d170, item, 2u);
        break;
    }
    }
    item->result = 1;
    return true;
}
DECOMP_THISCALL(0x0045a880, Item_Advance);

// 0045aa50: handles a button of the train-and-sounds panel once its click has finished (counter +54h
// runs down to 0, then virtual 1Ch): by the button's id (+44h's +4) it pages the lists, picks sounds and
// music for the selected item, switches the open dialog's options (+538h's +44Ch) or redraws the panel
// (004597E0). False while the button is still counting down, else true. One `return 1` at the end
// (every handled path jumps there) keeps 1 in EBX for the whole switch, as a single `return r` does.
static u8 SoundPanel_OnButton(P<u8> self, P<u8> btn) {
    Point pa;
    Point pb;
    if (btn == 0) return 0;
    if (*P<s16>(btn + 0x54) >= 0) { *P<s16>(btn + 0x54) -= 1; }
    call_virtual(btn, 0x1c);
    if (*P<s16>(btn + 0x54) != 0) return 0;
    switch (*P<s32>(*P<u32>(btn + 0x44) + 4)) {
    case 0x2c09:
        if (*P<s16>(btn + 0x48) == 2) {
            call_this(0x0040d170, btn, 1u);
            switch (*P<u16>(self + 0x398)) {
            case 7: {
                for (u8 i = 0; i < 8; i++) {
                    if (*P<u32>(self + i * 4 + 0x544) == btn.a) {
                        call_this(0x0042d040, 0x004852a0u, call_virtual(0x00485494u, 0x20, *P<u32>(self + 0x53c) + i));
                        goto done;
                    }
                }
                goto done;
            }
            case 2:
            case 4: {
                for (u8 i = 0; i < 8; i++) {
                    if (*P<u32>(self + i * 4 + 0x544) == btn.a) {
                        call_this(0x0042d040, 0x004852a0u, *P<u32>(*P<u32>(self + 0x538) + i * 4 + 0x90));
                        goto done;
                    }
                }
                goto done;
            }
            case 6: {
                u32 list = *P<u32>(*P<u32>(self + 0x538) + 0x44c);
                for (u8 i = 0; i < 8; i++) {
                    if (*P<u32>(self + i * 4 + 0x544) == btn.a) {
                        call_this(0x0042d040, 0x004852a0u, *P<u32>(list + i * 4 + 0x38));
                        goto done;
                    }
                }
                goto done;
            }
            }
        }
        break;
    case 0x2c08:
        call_this(0x0040d170, btn, 1u);
        if (*P<u16>(self + 0x398) == 7) {
            call_this(0x0045a330, self, *P<s32>(self + 0x53c) + 1);
            if (*P<s16>(btn + 0x48) == 1) {
                pa = call_this<Point>(0x00436a40, self, G<u32>(0x00485564), G<u32>(0x00485568));
                if (call_virtual<bool>(btn, 8, pa.x, pa.y) && G<u8>(0x004855ae) != 0) {
                    call_this(0x0040d170, btn, 2u);
                    *P<u16>(btn + 0x54) = 6;
                    goto done;
                }
            }
        }
        break;
    case 0x2c07:
        if (*P<s16>(btn + 0x48) == 2) {
            call_this(0x0040d170, btn, 1u);
            if (*P<u16>(self + 0x398) == 7) {
                call_this(0x0045a330, self, *P<s32>(self + 0x53c) - 1);
                if (*P<s16>(btn + 0x48) == 1) {
                    pb = call_this<Point>(0x00436a40, self, G<u32>(0x00485564), G<u32>(0x00485568));
                if (call_virtual<bool>(btn, 8, pb.x, pb.y) && G<u8>(0x004855ae) != 0) {
                        call_this(0x0040d170, btn, 2u);
                        *P<u16>(btn + 0x54) = 6;
                        goto done;
                    }
                }
            }
        }
        break;
    case 0x3802:
        if (*P<s16>(btn + 0x48) == 2) {
            call_this(0x0040d170, btn, 1u);
            u32 other = *P<u32>(self + 0xd4);
            if (other != 0 && *P<s16>(other + 0x48) == 2) call_this(0x0040d170, other, 1u);
            if (self[0x44c] != 0) {
                call_this(0x00459180, self, *P<u32>(self + 0x538));
                goto done;
            }
            call_this(0x00459180, self, 0u);
            goto done;
        }
        break;
    case 0x3803: {
        s16 state = *P<s16>(btn + 0x48);
        if (state == 1) {
            self[0x39c] = 0;
            call_this(0x004597e0, self);
            goto done;
        }
        if (state == 2) {
            self[0x39c] = 1;
            call_this(0x004597e0, self);
            goto done;
        }
        call_this(0x004597e0, self);
        goto done;
    }
    case 0x3865: {
        call_this(0x0040d170, btn, 1u);
        u32 game = *P<u32>(self + 0x538);
        if (game != 0) {
            u32 train = *P<u32>(game + 0x120);
            if (train != 0) {
                u8 kind = *P<u8>(train + 0x78);
                u16 id = *P<u16>(train + 0x7a);
                call_this(0x0044e800, 0x004a98b0u, train);
                call_this(0x0044e630, 0x004a98b0u, *P<u32>(game + 0x120));
                call_this(0x0044d8a0, 0x004a98b0u, (u32)id, (u8)kind, (u8)1);
                *P<u8>(game + 0x128) = 1;
                call_this(0x004597e0, self);
                goto done;
            }
        }
        call_this(0x004597e0, self);
        goto done;
    }
    case 0x3864: {
        call_this(0x0040d170, btn, 1u);
        u32 game = *P<u32>(self + 0x538);
        if (game != 0) {
            u32 train = *P<u32>(game + 0x120);
            if (train != 0) {
                call_this(0x0044c170, train, game, (u8)1);
                if (*P<u32>(train + 8) == 0) {
                    call_this(0x0042d040, 0x004852a0u, *P<u32>(train + 0x10));
                    goto done;
                }
                call_this(0x0042d040, 0x004852a0u, *P<u32>(train + *P<u16>(train + 0xc) * 4 + 0xc));
                goto done;
            }
        }
        break;
    }
    case 0x3867:
        call_this(0x0040d170, btn, 1u);
        if (self[0x44c] != 0) {
            u32 codes = self.a + 0x388;
            *P<s32>(codes) = *P<s32>(self + 0x1bc) * 2 + 0x1804;
            P<s32> src = self + 0x244;
            P<s32> dst = self + 0x38c;
            s32 n = 3;
            do {
                if (*src != 0) *dst = *src * 2 + 0x1864;
                else *dst = 0;
                if (*dst == 0x1871) *dst = 0x1870;
                dst++;
                src += 0x22;
            } while (--n != 0);
            u32 game = *P<u32>(self + 0x538);
            if (game != 0 && *P<u32>(game + 0x120) == 0) {
                call_this(0x0044dc10, 0x004a98b0u, game, codes);
                call_this(0x00459180, 0x004a9ef0u, 0u);
                goto done;
            }
            call_this(0x00459180, 0x004a9ef0u, 0u);
            goto done;
        }
        self[0x39d] = 1;
        call_this(0x004597e0, self);
        goto done;
    case 0x3866:
        call_this(0x0040d170, btn, 1u);
        if (self[0x44c] != 0) {
            u32 codes = self.a + 0x388;
            *P<s32>(codes) = *P<s32>(self + 0x1bc) * 2 + 0x1804;
            P<s32> src = self + 0x244;
            P<s32> dst = self + 0x38c;
            s32 n = 3;
            do {
                if (*src != 0) *dst = *src * 2 + 0x1864;
                else *dst = 0;
                if (*dst == 0x1871) *dst = 0x1870;
                dst++;
                src += 0x22;
            } while (--n != 0);
            u32 game = *P<u32>(self + 0x538);
            if (game != 0 && *P<u32>(game + 0x120) != 0) call_this(0x0044dea0, 0x004a98b0u, game, codes);
            call_this(0x00459180, 0x004a9ef0u, 0u);
            goto done;
        }
        self[0x39d] = 1;
        call_this(0x004597e0, self);
        goto done;
    case 0x3868:
        call_this(0x0040d170, btn, 1u);
        for (u8 i = 0; i < 4; i++) {
            if (*P<u32>(self + i * 4 + 0x584) == btn.a) {
                P<u8> slot = self + i * 0x88;
                s32 cur = *P<s32>(slot + 0x190);
                if (cur > 0) {
                    call_virtual(slot.a + 0x168, 0x1c, cur - 1);
                    goto done;
                }
                call_virtual(slot.a + 0x168, 0x1c, (u32)(*P<u16>(*P<u32>(slot + 0x1a8) + 0x1a)) - 1);
                goto done;
            }
        }
        goto done;
    case 0x3869:
        call_this(0x0040d170, btn, 1u);
        for (u8 i = 0; i < 4; i++) {
            if (*P<u32>(self + i * 4 + 0x594) == btn.a) {
                P<u8> slot = self + i * 0x88;
                s32 cur = *P<s32>(slot + 0x190);
                if (cur < (s32)((u32)(*P<u16>(*P<u32>(slot + 0x1a8) + 0x1a)) - 1)) {
                    call_virtual(slot.a + 0x168, 0x1c, cur + 1);
                    goto done;
                }
                call_virtual(slot.a + 0x168, 0x1c, 0u);
                goto done;
            }
        }
        goto done;
    case 0x380e: {
        u32 opt = *P<u32>(*P<u32>(self + 0x538) + 0x44c);
        if (opt == 0) break;
        s32 mode = *P<s32>(opt + 0x5c);
        s32 side = *P<s32>(opt + 8);
        s16 pos = *P<s16>(opt + 0x58);
        if (mode == 2) {
            if (side == 1) {
                if (pos == *P<s16>(opt + 0x24)) {
                    call_this(0x0044d6c0, opt, (s16)(*P<s16>(opt + 0x26)));
                    goto done;
                }
                break;
            }
            if (pos == *P<s16>(opt + 0x26)) {
                call_this(0x0044d6c0, opt, (s16)(*P<s16>(opt + 0x24)));
                goto done;
            }
            call_this(0x0044d720, opt, 0u);
            goto done;
        }
        if (mode != 1) {
            call_this(0x0044d5e0, opt, 1u, (u8)0);
            call_this(0x0044d6c0, opt, (s16)(*P<s16>(opt + 0x24)));
            call_this(0x0044d720, opt, 2u);
            break;
        }
        if (side == 1) break;
        call_this(0x0044d720, opt, 0u);
        call_this(0x0044d5e0, opt, 1u, (u8)0);
        call_this(0x0044d6c0, opt, (s16)(*P<s16>(opt + 0x24)));
        call_this(0x0044d720, opt, 2u);
        break;
    }
    case 0x380f: {
        u32 opt = *P<u32>(*P<u32>(self + 0x538) + 0x44c);
        if (opt != 0 && (*P<s32>(opt + 0x5c) == 2 || *P<s32>(opt + 0x5c) == 1)) {
            call_this(0x0044d720, opt, 0u);
            goto done;
        }
        break;
    }
    case 0x3810: {
        u32 opt = *P<u32>(*P<u32>(self + 0x538) + 0x44c);
        if (opt == 0) break;
        s32 mode = *P<s32>(opt + 0x5c);
        s32 side = *P<s32>(opt + 8);
        s16 pos = *P<s16>(opt + 0x58);
        if (mode == 2) {
            if (side == 0) {
                if (pos == *P<s16>(opt + 0x24)) {
                    call_this(0x0044d6c0, opt, (s16)(*P<s16>(opt + 0x26)));
                    goto done;
                }
                break;
            }
            if (pos == *P<s16>(opt + 0x26)) {
                call_this(0x0044d6c0, opt, (s16)(*P<s16>(opt + 0x24)));
                goto done;
            }
            call_this(0x0044d720, opt, 0u);
            goto done;
        }
        if (mode != 1) {
            call_this(0x0044d5e0, opt, 0u, (u8)0);
            call_this(0x0044d6c0, opt, (s16)(*P<s16>(opt + 0x24)));
            call_this(0x0044d720, opt, 2u);
            break;
        }
        if (side == 0) break;
        call_this(0x0044d720, opt, 0u);
        call_this(0x0044d5e0, opt, 0u, (u8)0);
        call_this(0x0044d6c0, opt, (s16)(*P<s16>(opt + 0x24)));
        call_this(0x0044d720, opt, 2u);
        break;
    }
    }
done:
    return 1;
}
DECOMP_THISCALL(0x0045aa50, SoundPanel_OnButton);

struct KeyPart {
    u8 pad0[0x48];
    u16 mode;       // 48
    u8 pad4a[0xa];
    u16 target;     // 54
    u8 enabled;     // 56
};
struct KeyView {
    u8 pad0[0x398];
    u16 state;      // 398
    u8 pad39a[0x538 - 0x39a];
    u32 target;     // 538
    u32 pad53c;
    u32 entry;      // 540
    u8 pad544[0x56c - 0x544];
    P<KeyPart> up;  // 56c
    P<KeyPart> down; // 570
};

// 0045b3a0: handles a key press: the base handler (00454ae0) first, then for the up (26h) and down (28h)
// keys the part at +56Ch / +570h, otherwise the entry at +540h; if nobody took it the shared handler at
// 004852A0 gets it. When handled, the target at +538h (or the one inside +44Ch of it in state 6) is told the
// entry's id (virtual slot 34h); in state 7 the 00485448 object is refreshed and 0045a330 runs too.
// Returns the handled flag. The id call nested in call_virtual keeps the vtable in EDI/EBP across it,
// so EBP is saved anyway and 6 (three uses) goes into it; one `return r` keeps 1 shared with r.
// DECOMP_PLAIN
static s8 KeyView_Key(P<KeyView> self, u32 key) {
    s8 r = call_this<s8>(0x00454ae0, self, key);
    if (r == 0) {
        switch (key) {
        case 0x26:
            r = 1;
            if (self->up != 0 && self->up->enabled != 0 && self->up->mode == 1) {
                call_this(0x0040d170, self->up, 2u);
                self->up->target = 6;
            }
            break;
        case 0x28:
            r = 1;
            if (self->down != 0 && self->down->enabled != 0 && self->down->mode == 1) {
                call_this(0x0040d170, self->down, 2u);
                self->down->target = 6;
            }
            break;
        default:
            r = call_this<s8>(0x00449100, self->entry, key);
            break;
        }
    }
    if (r != 0) {
        switch (self->state) {
        default:
            call_virtual(self->target, 0x34, call_this(0x004490d0, self->entry));
            break;
        case 7:
            call_virtual(self->target, 0x34, call_this(0x004490d0, self->entry));
            call_this(0x00434870, 0x00485448u);
            call_this(0x0045a330, self, *P<u32>(self.a + 0x53c));
            break;
        case 6: {
            u32 t = *P<u32>(self->target + 0x44c);
            call_virtual(*P<u32>(t + 0x10), 0x34, call_this(0x004490d0, self->entry));
            break;
        }
        }
    } else {
        r = call_this<s8>(0x00454ae0, 0x004852a0u, key);
    }
    return r;
}
DECOMP_THISCALL(0x0045b3a0, KeyView_Key);

struct SurfaceDesc {  // DDSURFACEDESC (7Ch bytes)
    u32 size;           // +0
    u32 flags;          // +4
    u32 height;         // +8
    u32 width;          // +0Ch
    u8 pad10[0x58 - 0x10];
    u32 redMask;        // +58h
    u32 greenMask;      // +5Ch
    u32 blueMask;       // +60h
    u8 pad64[0x68 - 0x64];
    u32 caps;           // +68h
    u8 pad6c[0x7c - 0x6c];
};

// 0045b500: sets up DirectDraw: creates the object (004A9908), asks it for the interface
// kept at 485440, sets the cooperative level (exclusive full screen for the main window
// when 4A9918 is 1), creates the primary surface (4FD3C0) and the back surface (4FD3C4,
// the screen size, tried twice), reads its pixel format into the 5-6-5 / 5-5-5 globals
// (485274..485290), sets the source color key (magenta) and attaches a clipper for the
// main window. Any failure is reported through 0045bbc0 and returns false. The two gray stores are
// written in each arm, as the color key's below: VC5 sinks them to the join (one register for both).
static bool DDraw_Init() {
    s32 err = call_fn<s32>(0x004637cc, 0u, 0x004a9908u, 0u);
    if (err != 0) {
        rt_call(0x0045bbc0, err);
        return false;
    }
    err = call_iface<s32>(G<u32>(0x004a9908), 0, 0x004785e8u, 0x00485440u);
    if (err != 0) {
        rt_call(0x0045bbc0, err);
        return false;
    }
    if (G<u32>(0x004a9918) != 1)
        err = call_iface<s32>(G<u32>(0x00485440), 0x50, 0u, 8u);
    else
        err = call_iface<s32>(G<u32>(0x00485440), 0x50, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x15u);
    if (err != 0) {
        rt_call(0x0045bbc0, err);
        return false;
    }
    StackBuf descb(0x7c);
    StackBuf sizeb(4);
    StackBuf keyb(8);
    P<SurfaceDesc> desc(descb.a);
    mem_set(descb.a, 0, 0x7c);
    desc->size = 0x7c;
    desc->caps = 0x200;
    desc->flags = 1;
    err = call_iface<s32>(G<u32>(0x00485440), 0x18, descb.a, 0x004fd3c0u, 0u);
    if (err != 0) {
        rt_call(0x0045bbc0, err);
        return false;
    }
    desc->width = G<u32>(0x004aad0c);
    desc->height = G<u32>(0x004aad10);
    desc->flags = 7;
    desc->caps = 0x840;
    err = call_iface<s32>(G<u32>(0x00485440), 0x18, descb.a, 0x004fd3c4u, 0u);
    if (err != 0) {
        rt_call(0x0045bbc0, err);
        desc->caps = 0x840;
        err = call_iface<s32>(G<u32>(0x00485440), 0x18, descb.a, 0x004fd3c4u, 0u);
        if (err != 0) {
            rt_call(0x0045bbc0, err);
            return false;
        }
    }
    rt_call(0x004014e0, G<u32>(0x004fd3c4), sizeb.a, sizeb.a + 2);
    call_iface(G<u32>(0x004fd3c4), 0x58, descb.a);
    u32 red = desc->redMask;
    if (red == 0x7c00) {
        G<u32>(0x00485274) = 0x22b;
        G<u32>(0x00485278) = 10;
        G<u32>(0x0048527c) = 5;
        G<u16>(0x00485280) = 0x3def;
        G<u16>(0x00485284) = 0x3def;
    } else {
        G<u32>(0x00485274) = 0x235;
        G<u32>(0x00485278) = 0xb;
        G<u32>(0x0048527c) = 6;
        G<u16>(0x00485280) = 0x7bef;
        G<u16>(0x00485284) = 0x7bef;
    }
    u32 surf = G<u32>(0x004fd3c4);
    G<u32>(0x00485288) = red;
    G<u32>(0x0048528c) = desc->greenMask;
    G<u32>(0x00485290) = desc->blueMask;
    call_iface(surf, 0x58, descb.a);
    P<u32> key(keyb.a);
    if (G<u32>(0x00485274) == 0x22b) {
        key[0] = 0x7c1f;
        key[1] = 0x7c1f;
    } else if (G<u32>(0x00485274) == 0x235) {
        key[0] = 0xf81f;
        key[1] = 0xf81f;
    }
    call_iface(surf, 0x74, 8u, keyb.a);
    P<u32> clip(keyb.a);
    *clip = 0;
    u32 hwnd = *P<u32>(G<u32>(0x004aa4a0) + 8);
    if (call_iface<s32>(G<u32>(0x004fd3c0), 0x3c, keyb.a) == (s32)0x88760238) {
        call_iface(G<u32>(0x00485440), 0x10, 0u, keyb.a, 0u);
    } else {
        call_iface(G<u32>(0x004fd3c0), 0x70, 0u);
    }
    call_iface(*clip, 0x20, 0u, hwnd);
    call_iface(G<u32>(0x004fd3c0), 0x70, *clip);
    call_iface(*clip, 8);
    return true;
}
DECOMP_CDECL(0x0045b500, DDraw_Init);

// 0045b7e0: creates the 0B8h-byte main object (constructor 00412BD0) into 004FD3BC when there is none
// yet; it opens with 00412C50(0x10, ...) and on failure deletes it again. Then it places it
// (004130A0) and sizes it from three [..] settings (default 4Bh, 4Bh, 4Eh) with 00413630.
static bool Main_Create() {
    if (G<u32>(0x004fd3bc)) return false;
    u32 obj = new_object(0xb8, 0x00412bd0);
    G<u32>(0x004fd3bc) = obj;
    if (!obj) return false;
    bool ok = call_this<bool>(0x00412c50, obj, 0x10u, *P<u32>(G<u32>(0x004aa4a0) + 8));
    if (!ok) {
        if (G<u32>(0x004fd3bc)) call_virtual(G<u32>(0x004fd3bc), 0, 1u);
        G<u32>(0x004fd3bc) = 0;
        return false;
    }
    call_this(0x004130a0, G<u32>(0x004fd3bc), G<u32>(0x004aad0c), G<u32>(0x004aad10));
    u32 a, b, c;
    if (G<u32>(0x004a9eec)) {
        a = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e2c0u, 0x0047f164u, 0x4bu);
        b = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e2c0u, 0x0047f158u, 0x4bu);
        c = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e2c0u, 0x0047f14cu, 0x4eu);
    } else {
        b = 0x4b;
        c = 0x4e;
        a = b;
    }
    call_this(0x00413630, G<u32>(0x004fd3bc), a, b, c, c);
    return true;
}
DECOMP_CDECL(0x0045b7e0, Main_Create);

// 0045b940: asks the surface object (004FD3C0) for a new one (slot 3Ch); if that answers
// 88760238 it creates one through 00485440 (slot 10h), else slot 70h with 0. Then the new
// object (slot 20h) takes arg, the old one's slot 70h gets it, and it is released (slot 8).
static void Surface_Swap(u32 arg) {
    u32 surf = 0;
    if (call_iface(G<u32>(0x004fd3c0), 0x3c, &surf) == 0x88760238u) {
        call_iface(G<u32>(0x00485440), 0x10, 0u, &surf, 0u);
    } else {
        call_iface(G<u32>(0x004fd3c0), 0x70, 0u);
    }
    call_iface(surf, 0x20, 0u, arg);
    call_iface(G<u32>(0x004fd3c0), 0x70, surf);
    call_iface(surf, 8);
}
DECOMP_CDECL(0x0045b940, Surface_Swap);

// 0045b9b0: asks the surface `surf` (interface slot 58h) about the pixel format `desc`; when
// `query` is set, stores the color layout in 00485274..00485290: the 555 values (red mask 7C00 at +58h)
// or the 565 ones, the masks at +58h/+5Ch/+60h of the description, and the same
// 16-bit constant twice (00485280, 00485284).
static void Pixel_FormatNote(u32 surf, P<u8> desc, s8 query) {
    call_iface(surf, 0x58, desc.a);
    if (query != 0) {
        u32 bits;
        if (*P<u32>(desc + 0x58) == 0x7c00) {
            G<u32>(0x00485274) = 0x22b;
            G<u32>(0x00485278) = 10;
            G<u32>(0x0048527c) = 5;
            bits = 0x3def;
        } else {
            G<u32>(0x00485274) = 0x235;
            G<u32>(0x00485278) = 11;
            G<u32>(0x0048527c) = 6;
            bits = 0x7bef;
        }
        G<u16>(0x00485280) = (u16)bits;
        G<u16>(0x00485284) = (u16)bits;
        G<u32>(0x00485288) = *P<u32>(desc + 0x58);
        G<u32>(0x0048528c) = *P<u32>(desc + 0x5c);
        G<u32>(0x00485290) = *P<u32>(desc + 0x60);
    }
}
DECOMP_CDECL(0x0045b9b0, Pixel_FormatNote);

// 0045ba50: sets the color key of the surface `surf` (cdecl): after its method 58h with `arg`, the
// key (low and high) is 7C1Fh when the display mode (00485274) is 22Bh, F81Fh when it is 235h
// (otherwise it stays unset); then method 74h with 8 and the key.
static void Surface_SetColorKey(u32 surf, u32 arg) {
    StackBuf key(8);
    u32 color;
    call_iface(surf, 0x58, arg);
    if (G<u32>(0x00485274) == 0x22b) {
        color = 0x7c1f;
    } else {
        if (G<u32>(0x00485274) != 0x235) goto send;
        color = 0xf81f;
    }
    P<u32>(key.a)[0] = color;
    P<u32>(key.a)[1] = color;
send:
    call_iface(surf, 0x74, 8u, key.a);
}
DECOMP_CDECL(0x0045ba50, Surface_SetColorKey);

// 0045baa0: shuts down the sound system objects: releases (virtual slot 8) the objects held in
// 004FD3C0 and 004FD3C4, runs 0045c970, stops (slot 50h with 0, 8) and releases the one in
// 00485440, then releases the main one in 004A9908. Each global is cleared.
static void Audio_Shutdown() {
    if (G<u32>(0x004a9908) != 0) {
        if (G<u32>(0x004fd3c0) != 0) {
            call_iface(G<u32>(0x004fd3c0), 8);
            G<u32>(0x004fd3c0) = 0;
        }
        if (G<u32>(0x004fd3c4) != 0) {
            call_iface(G<u32>(0x004fd3c4), 8);
            G<u32>(0x004fd3c4) = 0;
        }
        rt_call(0x0045c970);
        if (G<u32>(0x00485440) != 0) {
            call_iface(G<u32>(0x00485440), 0x50, 0u, 8u);
            call_iface(G<u32>(0x00485440), 8);
            G<u32>(0x00485440) = 0;
        }
        call_iface(G<u32>(0x004a9908), 8);
        G<u32>(0x004a9908) = 0;
    }
}
DECOMP_CDECL(0x0045baa0, Audio_Shutdown);

// 0045bb20: saves the three volume settings (Sound/VolumeLow, VolumeMed, VolumeHigh) from the
// object in 004FD3BC to the ini 004A9EEC (when there is one), runs 00412ee0 with the field at
// +8 of 004AA4A0, deletes the object and clears the global.
static void Volumes_SaveAndFree() {
    if (G<u32>(0x004fd3bc) != 0) {
        if (G<u32>(0x004a9eec) != 0) {
            call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047e2c0u, 0x0047f164u, *P<u32>(G<u32>(0x004fd3bc) + 0x10));
            call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047e2c0u, 0x0047f158u, *P<u32>(G<u32>(0x004fd3bc) + 0xc));
            call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047e2c0u, 0x0047f14cu, *P<u32>(G<u32>(0x004fd3bc) + 8));
        }
        call_this(0x00412ee0, G<u32>(0x004fd3bc), *P<u32>(G<u32>(0x004aa4a0) + 8));
        if (G<u32>(0x004fd3bc) != 0) call_virtual(G<u32>(0x004fd3bc), 0, 1u);
        G<u32>(0x004fd3bc) = 0;
    }
}
DECOMP_CDECL(0x0045bb20, Volumes_SaveAndFree);

// 0045bbc0: DirectDraw / Direct3D error code to its message text (address of the string).
// Cases are listed by descending string address, which is the order the original's block layout follows.
static u32 ErrorText(s32 code) {
    switch (code) {
    case (s32)0x80004001u: return 0x00480f7c;
    case (s32)0x80004005u: return 0x00480f68;
    case (s32)0x8007000eu: return 0x00480f24;
    case (s32)0x8876017cu: return 0x00480f24;
    case (s32)0x80070057u: return 0x00480edc;
    case (s32)0x88760005u: return 0x00480eb4;
    case (s32)0x8876000au: return 0x00480e78;
    case (s32)0x88760014u: return 0x00480e38;
    case (s32)0x88760028u: return 0x00480e10;
    case (s32)0x88760037u: return 0x00480dc8;
    case (s32)0x8876005au: return 0x00480d84;
    case (s32)0x8876005fu: return 0x00480d30;
    case (s32)0x88760064u: return 0x00480cec;
    case (s32)0x8876006eu: return 0x00480cb8;
    case (s32)0x88760078u: return 0x00480c84;
    case (s32)0x88760082u: return 0x00480c3c;
    case (s32)0x88760091u: return 0x00480c10;
    case (s32)0x88760096u: return 0x00480bec;
    case (s32)0x887600a0u: return 0x00480b9c;
    case (s32)0x887600aau: return 0x00480b80;
    case (s32)0x887600b4u: return 0x00480b14;
    case (s32)0x887600cdu: return 0x00480afc;
    case (s32)0x887600d2u: return 0x00480a94;
    case (s32)0x887600d4u: return 0x00480a38;
    case (s32)0x887600d7u: return 0x00480a0c;
    case (s32)0x887600dcu: return 0x004809a4;
    case (s32)0x887600e1u: return 0x00480934;
    case (s32)0x887600e6u: return 0x00480904;
    case (s32)0x887600f0u: return 0x004808e8;
    case (s32)0x887600fau: return 0x00480890;
    case (s32)0x887600ffu: return 0x00480870;
    case (s32)0x88760104u: return 0x00480810;
    case (s32)0x88760118u: return 0x004807a0;
    case (s32)0x88760122u: return 0x00480740;
    case (s32)0x88760136u: return 0x004806e4;
    case (s32)0x88760140u: return 0x00480684;
    case (s32)0x8876013du: return 0x0048060c;
    case (s32)0x8876013cu: return 0x004805a0;
    case (s32)0x8876014au: return 0x00480538;
    case (s32)0x8876014fu: return 0x004804c0;
    case (s32)0x88760154u: return 0x00480460;
    case (s32)0x8876015eu: return 0x004803e0;
    case (s32)0x88760168u: return 0x00480390;
    case (s32)0x8876017eu: return 0x0048035c;
    case (s32)0x88760180u: return 0x0048031c;
    case (s32)0x88760183u: return 0x004802b8;
    case (s32)0x88760190u: return 0x00480288;
    case (s32)0x8876019au: return 0x0048023c;
    case (s32)0x887601a4u: return 0x004801e4;
    case (s32)0x887601aeu: return 0x00480180;
    case (s32)0x887601b8u: return 0x00480144;
    case (s32)0x887601c2u: return 0x0048009c;
    case (s32)0x887601ccu: return 0x00480074;
    case (s32)0x887601d6u: return 0x00480044;
    case (s32)0x887601e0u: return 0x0047ffec;
    case (s32)0x887601eau: return 0x0047ffbc;
    case (s32)0x887601feu: return 0x0047ff84;
    case (s32)0x88760208u: return 0x0047ff3c;
    case (s32)0x88760219u: return 0x0047ff1c;
    case (s32)0x8876021cu: return 0x0047fea8;
    case (s32)0x88760230u: return 0x0047fe60;
    case (s32)0x8876023eu: return 0x0047fe04;
    case (s32)0x88760249u: return 0x0047fddc;
    case (s32)0x88760247u: return 0x0047fd88;
    case (s32)0x88760237u: return 0x0047fd28;
    case (s32)0x88760232u: return 0x0047fccc;
    case (s32)0x88760245u: return 0x0047fc74;
    case (s32)0x8876023bu: return 0x0047fbf8;
    case (s32)0x8876023au: return 0x0047fb88;
    case (s32)0x8876024cu: return 0x0047fb38;
    case (s32)0x88760231u: return 0x0047fae4;
    case (s32)0x88760243u: return 0x0047fa7c;
    case (s32)0x8876023fu: return 0x0047fa5c;
    case (s32)0x88760238u: return 0x0047fa2c;
    case (s32)0x8876024au: return 0x0047fa00;
    case (s32)0x88760240u: return 0x0047f9e0;
    case (s32)0x88760233u: return 0x0047f978;
    case (s32)0x88760235u: return 0x0047f954;
    case (s32)0x88760239u: return 0x0047f8ec;
    case (s32)0x88760242u: return 0x0047f868;
    case (s32)0x8876023cu: return 0x0047f838;
    case (s32)0x8876023du: return 0x0047f804;
    case (s32)0x88760244u: return 0x0047f7bc;
    case (s32)0x88760246u: return 0x0047f778;
    case (s32)0x88760248u: return 0x0047f6f8;
    case (s32)0x8876024du: return 0x0047f6c0;
    case (s32)0x88760241u: return 0x0047f67c;
    case (s32)0x88760234u: return 0x0047f644;
    case (s32)0x88760236u: return 0x0047f60c;
    case (s32)0x8876024bu: return 0x0047f5bc;
    case (s32)0x887602bcu: return 0x0047f5a4;
    case (s32)0x887602bdu: return 0x0047f58c;
    case (s32)0x887602c6u: return 0x0047f56c;
    case (s32)0x887602cau: return 0x0047f554;
    case (s32)0x887602cbu: return 0x0047f538;
    case (s32)0x887602c7u: return 0x0047f518;
    case (s32)0x887602c8u: return 0x0047f4fc;
    case (s32)0x887602c9u: return 0x0047f4dc;
    case (s32)0x887602ccu: return 0x0047f4c4;
    case (s32)0x887602cdu: return 0x0047f4a4;
    case (s32)0x887602d0u: return 0x0047f488;
    case (s32)0x887602d8u: return 0x0047f46c;
    case (s32)0x887602d7u: return 0x0047f454;
    case (s32)0x887602d1u: return 0x0047f434;
    case (s32)0x887602d2u: return 0x0047f414;
    case (s32)0x887602d3u: return 0x0047f3f8;
    case (s32)0x887602d4u: return 0x0047f3d8;
    case (s32)0x887602d5u: return 0x0047f3bc;
    case (s32)0x887602dau: return 0x0047f39c;
    case (s32)0x887602dbu: return 0x0047f37c;
    case (s32)0x887602dcu: return 0x0047f35c;
    case (s32)0x887602deu: return 0x0047f33c;
    case (s32)0x887602e4u: return 0x0047f31c;
    case (s32)0x887602e5u: return 0x0047f2fc;
    case (s32)0x887602e6u: return 0x0047f2dc;
    case (s32)0x887602eeu: return 0x0047f2c0;
    case (s32)0x8876030du: return 0x0047f2ac;
    case (s32)0x8876030eu: return 0x0047f298;
    case (s32)0x8876030fu: return 0x0047f284;
    case (s32)0x88760310u: return 0x0047f270;
    case (s32)0x88760311u: return 0x0047f25c;
    case (s32)0x88760312u: return 0x0047f244;
    case (s32)0x88760313u: return 0x0047f228;
    case (s32)0x88760314u: return 0x0047f214;
    case (s32)0x88760315u: return 0x0047f200;
    case (s32)0x88760316u: return 0x0047f1ec;
    case (s32)0x88760317u: return 0x0047f1d0;
    case (s32)0x88760318u: return 0x0047f1b4;
    case (s32)0x88760319u: return 0x0047f198;
    case (s32)0x00000000u: return 0x0047f18c;
    }
    return 0x0047f170;
}
DECOMP_CDECL(0x0045bbc0, ErrorText);

// 0045c2e0: the text for a DirectSound result code ("Channel error DSERR_...").
static char* Sound_ErrorText(s32 code) {
    switch (code) {
    case (s32)0x80004001: return str_ptr(0x00481110);
    case (s32)0x80004002: return str_ptr(0x00481130);
    case (s32)0x80004005: return str_ptr(0x00481150);
    case (s32)0x8007000e: return str_ptr(0x004810f0);
    case (s32)0x80070057: return str_ptr(0x004810cc);
    case (s32)0x8878000a: return str_ptr(0x004810ac);
    case (s32)0x8878001e: return str_ptr(0x00481088);
    case (s32)0x88780032: return str_ptr(0x00481068);
    case (s32)0x88780046: return str_ptr(0x00481044);
    case (s32)0x88780064: return str_ptr(0x00481024);
    case (s32)0x88780078: return str_ptr(0x00481004);
    case (s32)0x88780082: return str_ptr(0x00480fdc);
    case (s32)0x887800a0: return str_ptr(0x00480f94);
    case (s32)0x887800aa: return str_ptr(0x00480fb8);
    case 0: return str_ptr(0x0047f18c);
    }
    return str_ptr(0x0047f170);
}
DECOMP_CDECL(0x0045c2e0, Sound_ErrorText);
