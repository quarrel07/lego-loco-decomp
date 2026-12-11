// obj63_0044bcd0: object 63 of the game code, functions 0044bcd0..0044d740; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 0044bcd0: does this item accept the given id? Yes for 0, for its own id
// (16-bit, offset 636h), for own id + 1 when it has a second id (offset 638h),
// and for that second id.
static bool Item_AcceptsId(P<u8> self, s16 id) {
    if (id == 0) return true;
    u32 own = *P<u16>(self + 0x636);
    s32 want = id;
    u16 second;
    if (want == (s32)own || ((second = *P<u16>(self + 0x638)) != 0 && (want == (s32)(own + 1) || want == (s32)second)))
        return true;
    return false;
}
DECOMP_THISCALL(0x0044bcd0, Item_AcceptsId);

// 0044bd10 / 0044bd50 / 0044bd70: tests of the item's kind (byte at 63Ah).
static bool Item_IsKind1to4(P<u8> self) {
    u8 k = self[0x63a];
    if (k == 1 || k == 3 || k == 2 || k == 4) return true;
    return false;
}
DECOMP_THISCALL(0x0044bd10, Item_IsKind1to4);

// 00463a80 / 00464550: C runtime iostream constructor steps: set the virtual
// base's vtable (found through the base table pointer at -0Ch), then continue
// with the common step 004648e0, whose result they return.

// 0046a850: C runtime: sets up a stream-like record's defaults (+50h, +14h). Returns it.

// ---- Small state setters and getters ----

// 0044bd30: is the item's kind (byte at 63Ah) 7, 8, 9 or 10?
static bool Item_IsKind7to10(P<u8> self) {
    u8 k = self[0x63a];
    if (k == 7 || k == 9 || k == 8 || k == 0x0a) return true;
    return false;
}
DECOMP_THISCALL(0x0044bd30, Item_IsKind7to10);
static bool Item_IsKindE_F(P<u8> self) {
    u8 k = self[0x63a];
    if (k == 0x0e || k == 0x0f) return true;
    return false;
}
DECOMP_THISCALL(0x0044bd50, Item_IsKindE_F);
static bool Item_IsKind10_11(P<u8> self) {
    u8 k = self[0x63a];
    if (k == 0x10 || k == 0x11) return true;
    return false;
}
DECOMP_THISCALL(0x0044bd70, Item_IsKind10_11);

// 0044bd90: is the kind byte at +63Ah 12h or 13h?
static bool Obj_KindIs1213(P<u8> self) {
    u8 k = *P<u8>(self + 0x63a);
    if (k == 0x12 || k == 0x13) return true;
    return false;
}
DECOMP_THISCALL(0x0044bd90, Obj_KindIs1213);
#pragma pack(1)
struct EdgeBoard {
    u8 _0[0x169];
    u8 lo;          // +169
    u8 _16a;
    u8 mid;         // +16B
    u8 hi;          // +16C
    u8 _16d[0x63a - 0x16d];
    u8 mode;        // +63A
};
#pragma pack()
// BEGIN 0044bdb0
// 0044bdb0: true when the move (a, b) lands on the edge for the board mode at +63Ah: mode 1 with
// a == 0, mode 3 with b equal to the span (+16Ch minus +169h), mode 2 with a + the byte at +16Bh
// equal to the stored x 004AAD46, mode 4 with b + the byte at +16Ch equal to the stored y 004AAD48.
// DECOMP_SYMBOLS 34: STAND-IN, register choices of 0044bdb0 in this file
static bool Edge_Hit(P<EdgeBoard> self, s16 a, s16 b) {
    bool hit = false;
    u8 span = self->hi - self->lo;
    u8 mode = self->mode;
    if (mode == 1 && a == 0) hit = true;
    else if (mode == 3 && b - span == 0) hit = true;
    else if (mode == 2 && self->mid + a == G<s16>(0x004aad46)) hit = true;
    else if (mode == 4 && b + self->hi == G<s16>(0x004aad48)) hit = true;
    return hit;
}
// END 0044bdb0
DECOMP_THISCALL(0x0044bdb0, Edge_Hit);

// 0044be50: the start copy through struct fields (+58h re-read from +24h, which VC5
// forwards as `mov cx, dx`), the 00440610 kind passed as its one-byte struct type (Byte1, built in a local:
// it goes through its stack slot), the count as `++*P<s32>(game + 0x7e8)`, the route object read before the
// number store, and the zero stores around the 38h clear and before the placed test as raw `self.a` sums.
// DECOMP_BYVAL Byte1
struct Byte1 {  // a one-byte kind passed by value (00440610)
    u8 v;
};
struct TrainStart {  // the train fields the start copy writes
    u8 pad0[0x24];
    s16 start_x;  // +24h
    s16 start_y;  // +26h
    u8 pad28[0x58 - 0x28];
    s16 pos_x;  // +58h
};

// 0044be50: builds a 94h-byte train (vtable 0047836C) of kind `kind` for `owner`: fields cleared,
// a 20h-byte route object (0040b500) at +20h and its 450h-byte engine (0040d500) at +10h. A
// loaded engine (+18h is 1) is tied to the train and placed: its start (+7A8h, +7AAh), a fresh
// number from the railway (004FD3AC +7E8h) when not `placed`, which also registers it (00440610);
// any other engine is deleted.
static P<u8> Train_Construct(P<u8> self, s32 kind, u32 owner, u8 placed, u8 x88) {
    *P<s16>(self + 0x2e) = -1;
    *P<s16>(self + 0x30) = -1;
    *P<s16>(self + 0x32) = -1;
    *P<s16>(self + 0x34) = -1;
    self[0x88] = x88;
    *P<u32>(self + 4) = owner;
    *P<u32>(self) = 0x0047836c;
    self[0x5a] = 0;
    self[0x90] = 0;
    self[0x2c] = 0;
    *P<u32>(self.a + 0x8c) = 0;
    *P<u32>(self.a + 0x68) = 0;
    *P<u32>(self.a + 0x70) = 0;
    mem_set(self + 0x38, 0, 0x20);
    mem_set(self + 0x10, 0, 0x10);
    *P<u32>(self + 0x60) = 0;
    *P<u32>(self + 0x20) = new_object(0x20, 0x0040b500, (u8)placed);
    *P<u32>(self + 0x28) = 0;
    mem_set(self + 0x10, 0, 0x10);
    *P<u16>(self + 0xc) = 0;
    *P<u32>(self + 0x10) = new_object(0x450, 0x0040d500, kind, 2u, (u8)placed);
    u32 engine = *P<u32>(self + *P<u16>(self + 0xc) * 4 + 0x10);
    if (engine != 0 && *P<u8>(engine + 0x18) == 1) {
        *P<u32>(engine + 0x44c) = self;
        u32 info = *P<u32>(*P<u32>(self + 0x10) + 0x40);
        P<TrainStart>(self)->start_x = *P<s16>(info + 0x7a8);
        P<TrainStart>(self)->start_y = *P<s16>(info + 0x7aa);
        P<TrainStart>(self)->pos_x = P<TrainStart>(self)->start_x;
        *P<u32>(self + 8) = 0;
        call_this(0x0044d740, self, 0u);
        *P<u16>(self + 0x36) = 0;
        u32 rail = G<u32>(0x004fd3ac);
        if (*P<s32>(rail + 0x7c4) == 2) {
            u32 v = *P<u32>(rail + 0x7d0);
            self[0x78] = (u8)v;
            self[0x7c] = (u8)v;
        } else {
            self[0x78] = 1;
            self[0x7c] = 1;
        }
        if (placed == 0) {
            u32 game = G<u32>(0x004fd3ac);
            s32 num = ++*P<s32>(game + 0x7e8);
            u32 route = *P<u32>(self + 0x20);
            *P<u16>(self + 0x7a) = (u16)num;
            call_this(0x0040b740, route, -1, -1, 0u);
            s32 y = *P<s32>(*P<u32>(self + 0x20) + 0xc) + 0xc;
            call_this(0x0040d890, *P<u32>(self + 0x10), y, -1);
            s16 row;
            if (y < 0) row = -1;
            else row = (s16)(y >> 4);
            Byte1 k;
            k.v = self[0x78];
            call_this(0x00440610, G<u32>(0x004fd3ac), (u32)*P<u16>(self + 0x7a), *P<Byte1>(&k), (u8)self[0x7c], (s32)row, -1);
        }
        *P<u8>(self.a + 0x89) = 0;
        *P<u8>(self.a + 0x8a) = 0;
        *P<u32>(self.a + 0x70) = 0;
        if (placed == 0) {
            *P<u32>(self + 0x64) = 2;
            *P<u32>(self + 0x60) = 0;
            call_this(0x0044d500, self, (u8)0);
        } else {
            *P<u32>(self + 0x60) = 2;
            *P<u32>(self + 0x64) = 0;
            call_this(0x0044d500, self, (u8)1);
        }
    } else if (engine != 0) {
        call_virtual(engine, 0, 1u);
        *P<u32>(self + *P<u16>(self + 0xc) * 4 + 0x10) = 0;
    }
    return self;
}
DECOMP_CONSTRUCTOR(0x0044be50, Train_Construct);

// 0044c0b0: scalar-deleting destructor: runs 0044c0d0, then frees the object when bit 0 of the flags is set.
static P<u32> Obj_0044c0b0_Destroy(P<u32> self, u8 flags) {
    call_this(0x0044c0d0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0044c0b0, Obj_0044c0b0_Destroy);

// 0044c0d0: destructor body (vtable 0047836C): releases the registration with 004FD3AC unless
// +88h is set, deletes the objects at +10h..(count at +0Ch) and the one at +20h.
static void Obj_Release(P<u8> self) {
    *P<u32>(self) = 0x47836c;
    if (G<u32>(0x004fd3ac) != 0 && *P<u8>(self + 0x88) == 0)
        call_this(0x00440410, G<u32>(0x004fd3ac), *P<u16>(self + 0x7a), (u8)*P<u8>(self + 0x78), (u8)*P<u8>(self + 0x7c));
    s32 i = 0;
    if (i <= (s32)*P<u16>(self + 0xc)) {
        P<u32> p = self + 0x10;
        do {
            P<u32> obj = *p;
            if (obj.a != 0) {
                call_virtual(obj, 0, 1u);
                *p = 0;
            }
            i++;
            p = p + 1;
        } while (i <= (s32)*P<u16>(self + 0xc));
    }
    P<u32> last = *P<u32>(self + 0x20);
    if (last.a != 0) {
        call_virtual(last, 0, 1u);
        *P<u32>(self + 0x20) = 0;
    }
}
DECOMP_THISCALL(0x0044c0d0, Obj_Release);

// STAND-IN FUNCTION StandIn_0044c150_fold: INFERRED, made up (INFERRED.md, "Functions that the linker merged"). LINK keeps one of
// several identical functions, and which one depends on the size, the number of references and the place of every
// function in the link, dropped ones included. One of a set of 12 dropped functions.
// Known: nothing but the set's result. This one: 32 bytes with 2 references to a variable, in front of 0044c150.
#ifndef __clang__  // context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_0044c150_fold(u32 *p) { G<u32>(0x004fd378) = 1; G<u32>(0x004fd37c) = 2; }
#endif

// STAND-IN FUNCTION StandIn_0044c150_foldb: INFERRED, made up (INFERRED.md, "Functions that the linker merged"). LINK keeps one of
// several identical functions, and which one depends on the size, the number of references and the place of every
// function in the link, dropped ones included. One of a set of 12 dropped functions.
// Known: nothing but the set's result. This one: 48 bytes with 8 references to a variable, in front of 0044c150.
#ifndef __clang__  // context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_0044c150_foldb(u32 *p) { G<u32>(0x004fd3ac) = G<u32>(0x004fd3c4); G<u32>(0x004fd3b0) = G<u32>(0x004fd378); G<u32>(0x004fd3a8) = G<u32>(0x004fd3bc); G<u32>(0x004fd37c) = G<u32>(0x004fd38c); }
#endif

// 0044c150: stores the value at +64h and runs 0044d500 with 0 when it is 2, else 1.
static void Obj_SetState64(P<u32> self, s32 v) {
    self[0x64 / 4] = v;
    switch (v) {
    case 2:
        call_this(0x0044d500, self, 0u);
        return;
    default:
        call_this(0x0044d500, self, 1u);
    }
}
DECOMP_THISCALL(0x0044c150, Obj_SetState64);

// 0044c170: makes the panel `self` the active one of the owner `owner` (+120h is the current
// panel, +11Ch the mode, +128h a flag) and applies the three 5s to its members, then runs
// 0044d740 (2), 0044d500 and 0044ce10. If another panel is already active, hands over to
// 00412af0 instead.
struct PanelOwner {
    u8 pad[0x88];
    u32 field_88;
    u8 pad2[0x90];
    u32 mode;      // +11Ch
    u32 active;    // +120h
    u8 pad3[4];
    u8 flag;       // +128h
};
static void Panel_Activate(P<u8> self, P<PanelOwner> owner, u32 flag) {
    *P<u32>(self + 0x32) = owner->field_88;
    if (owner->active != 0 && owner->active != self.a) {
        call_this(0x00412af0, owner, self);
        return;
    }
    owner->flag = 1;
    owner->active = self.a;
    *P<u32>(self + 0x64) = 5;
    call_this(0x0044d500, self, (s8)1);
    u32 i = 0;
    P<u32> slot = self + 0x10;
    do {
        i++;
        *P<u32>(*slot + 0x444) = 5;
        *P<u32>(*P<u32>(*slot + 0x430) + 0x1c) = 5;
        *P<u32>(*P<u32>(*slot + 0x434) + 0x1c) = 5;
        slot++;
    } while (i <= *P<u16>(self + 0xc));
    call_this(0x0044d740, self, 2u);
    call_this(0x0044d500, self, (s8)1);
    call_this(0x0044ce10, self, owner, flag);
    owner->mode = 0;
}
DECOMP_THISCALL(0x0044c170, Panel_Activate);

struct Child450 {  // the 450h-byte object made by 0040d500
    P<u32> vtable;
    u8 pad04[0x14];
    u8 ready;  // +18h
    u8 pad19[0x44c - 0x19];
    u32 owner;
};
struct Host450 {  // up to three children in slots 1..3
    u32 vtable;
    u32 pad04, pad08;
    u16 count;  // +0Ch
    u16 pad0e;
    P<Child450> slots[4];  // +10h
};

// 0044c220: makes the next child (0040d500 with the three arguments) in the next free slot; it
// stays only if it reports ready (+18h is 1), and then points back at this host. Else false.
static bool Host450_AddChild(P<Host450> self, u32 a, u32 b, u32 c) {
    u16 i = self->count;
    if (i < 3 && self->slots[i + 1] == 0) {
        self->count = i + 1;
        self->slots[self->count] = (P<Child450>)new_object(0x450, 0x0040d500, a, b, c);
        bool ok = true;
        P<Child450> child = self->slots[self->count];
        if (child != 0 && child->ready == ok) {
            child->owner = self;
            return ok;
        }
        if (child != 0) {
            call_virtual(child, 0, 1u);
            self->slots[self->count] = (P<Child450>)0u;
        }
        self->count--;
    }
    return false;
}
DECOMP_THISCALL(0x0044c220, Host450_AddChild);
#ifdef __clang__
#define DELETE_OBJ(p) do { u32 delete_target = (p); if (delete_target != 0) call_virtual(delete_target, 0, 1u); } while (0)
#else
struct DeletedObject {
    virtual ~DeletedObject();
};
#define DELETE_OBJ(p) delete (DeletedObject*)(u32)(p)
#endif

struct SlotHolder4 {
    u8 pad0[0xc];
    u16 count;  // +0Ch
    u16 padE;
    P<u32> slots[4];  // +10h
};
// 0044c310: deletes the object in slot i (+10h, i 0..3), drops the count at +0Ch and shifts the
// later slots down. False when i is out of range or the slot is empty.
static bool SlotHolder4_Remove(P<SlotHolder4> self, u32 i) {
    SlotHolder4* h = self.n();
    if (i > 3) return false;
    if (h->slots[i] == 0u) return false;
    DELETE_OBJ(h->slots[i]);
    h->slots[i] = 0u;
    h->count--;
    for (; i < 3; i++) {
        h->slots[i] = h->slots[i + 1];
        h->slots[i + 1] = 0u;
    }
    return true;
}
DECOMP_THISCALL(0x0044c310, SlotHolder4_Remove);

struct SlotOwner {
    u8 pad00[0x14];
    u32 slots[3];  // 14
};
struct SlotObj {
    u8 pad000[0x42c];
    s32 state;  // 42C
};
// 0044c370: is any of the three slots at +14h..+1Ch filled with an object whose state (+42Ch) is 2?
static bool Obj_AnySlotState2(P<SlotOwner> self) {
    bool found = false;
    u32 i = 1;
    P<u32> p = &self->slots[0];
    s32 two = 2;
    for (; i < 4; i++, p = p + 1) {
        if (*p != 0 && P<SlotObj>(*p)->state == two) {
            found = true;
            break;
        }
    }
    return found;
}
DECOMP_THISCALL(0x0044c370, Obj_AnySlotState2);

// 0044c3a0: one step of a train (its cars: count - 1 at +0Ch (16-bit), car
// pointers from +10h; its route view at +20h, see 0040c580; state +5Ch: 1
// starting, 2 running, 4 waiting; +60h / +64h: horizontal / vertical arrival
// states, 2 = arrived; +58h: speed, steps per tick; +36h: countdown). Each
// tick, while running or starting with a track piece under the view whose
// +110h isn't 2 (0: also 0044d740(2); 1: also 0044cb10 first), the view moves
// +58h steps (0040bbd0), the cars follow (0040d940, front to back or back to
// front by direction +8), a smoke puff (3883h through 004FD220) is made every
// 10 steps of an engine (id 1808h) in the open, a piece with +10Ch = 1 under
// the view can change the state, and two cars both on a station end
// (+440h / +444h = 2) make it arrive: horizontally it stops for the piece's
// kind (0C42h, 0C44h, 0C46h, 0C48h: stays; otherwise the station 0041e1f0(0) of 004A9990
// takes it, 0044f3a0, or it waits, 0044d740(3)), vertically it stops at the
// shed under it (0044d500, the shed's +120h/+11Ch, the train's +32h).
// Then the cars' smoke (+48h, 0040ef20) follows, an arrived train with no
// track ahead (+2Eh, +30h + 1) goes to a station (0041e1f0(4)) or waits, a
// waiting train counts down +28h and restarts (0044d740 0, then 0044d6c0 with
// +24h, 0044cb10 when 0044d630 agrees, 0044d740 2), the network session is
// told of moves (00440610) and of passing kinds 0C5Ch/0C5Eh/0C60h (00440a50).
namespace {  // Train was also a name in two earlier source files
struct TrainKind { u32 pad0; u32 id; };  // +4
struct TrainRec { u8 pad0[0xc]; s32 x; s32 y; };  // +0Ch, +10h
struct TrainPiece {
    u8 pad0[0x40];
    P<TrainKind> kind;  // +40h
    u8 pad44[0x88 - 0x44];
    s16 col;  // +88h
    s16 row;  // +8Ah
    u8 pad8c[0x10c - 0x8c];
    u32 trigger;  // +10Ch
    u32 action;  // +110h
    u8 pad114[0x11c - 0x114];
    u32 busy;  // +11Ch
};
struct TrainView {
    u8 pad0[0xc];
    s32 x;  // +0Ch
    s32 y;  // +10h
    P<TrainPiece> piece;  // +14h
    u32 hstate;  // +18h
    u32 vstate;  // +1Ch
};
struct TrainCar {
    u8 pad0[8];
    u32 x;  // +8
    u32 y;  // +0Ch
    u8 pad10[0x24 - 0x10];
    u8 outside;  // +24h
    u8 pad25[0x40 - 0x25];
    P<TrainKind> kind;  // +40h
    u8 pad44[4];
    u32 smoke;  // +48h
    u8 pad4c[0x430 - 0x4c];
    P<TrainRec> rec;  // +430h
    u8 pad434[0x440 - 0x434];
    u32 hend;  // +440h
    u32 vend;  // +444h
};
#pragma pack(1)
struct Train {
    u8 pad0[8];
    u32 dir;  // +8
    u16 last;  // +0Ch
    u16 padE;
    P<TrainCar> cars[4];  // +10h
    P<TrainView> view;  // +20h
    u16 track;  // +24h
    u16 pad26;
    u32 wait;  // +28h
    u8 pad2c[2];
    s16 col;  // +2Eh
    s16 row;  // +30h
    u32 shed_id;  // +32h
    u16 countdown;  // +36h
    u8 pad38[0x58 - 0x38];
    u16 speed;  // +58h
    u8 busy;  // +5Ah
    u8 pad5b;
    u32 state;  // +5Ch
    s32 hstate;  // +60h
    s32 vstate;  // +64h
    u32 stay;  // +68h
    u8 smoke;  // +6Ch
    u8 pad6d[0x78 - 0x6d];
    u8 net_a;  // +78h
    u8 pad79;
    u16 net_id;  // +7Ah
    u8 net_b;  // +7Ch
    u8 pad7d[0x90 - 0x7d];
    u8 prepare;  // +90h
};
#pragma pack()
}  // namespace
// 0044cb10 for the train, guarded against re-entry by +5Ah.
static void Train_Prepare(P<Train> self) {
    if (self->busy) return;
    self->busy = 1;
    call_this(0x0044cb10, self);
    self->busy = 0;
}
// 0044c3a0: x
static void Train_Step(P<Train> self) {
    u32 moves = 0;
    if (self->prepare) {
        u32 nd = self->dir == 0;
        u32 dir = self->dir;
        self->prepare = 0;
        if (dir != nd) Train_Prepare(self);  // (always true; likely an inline direction setter)
    }
    if (self->countdown > 0) {
        if (--self->countdown == 1 && self->state == 1) call_this(0x0044d740, self, 2u);
    }
    u32 s = self->state;
    if (s != 0 && s != 4 && self->hstate != 2 && self->hstate != 3 && self->vstate != 2 && self->speed != 0 &&
        self->countdown <= 1 && (s == 2 || s == 1)) {
        bool run;
        P<TrainPiece> piece = self->view->piece;
        if (piece) {
            switch (piece->action) {
                case 1: Train_Prepare(self);  // and as 0
                case 0: call_this(0x0044d740, self, 2u);
                default: run = true; break;
                case 2:
                    if (s != 1) call_this(0x0044d740, self, 1u);
                    run = false;
                    break;
            }
        } else {
            run = false;
        }
        if (!run) goto done;
        for (u32 i = 0; i < self->speed; i++) {
            P<TrainView> view = self->view;
            if (view->hstate == 2 || view->vstate == 2) {
                moves = 1;
            } else {
                if (!call_this<bool>(0x0040bbd0, view, self)) break;
                moves++;
                view = self->view;
                if (view->hstate == 2 || view->hstate == 3) {
                    moves = 1;
                } else if (self->vstate != 2 && view->vstate == 2) {
                    self->vstate = 1;
                    call_this(0x0044d500, self, 1u);
                    moves = 1;
                }
            }
            if (self->state == 2) {
                P<TrainCar> front = self->cars[0];
                P<TrainKind> r = front->kind;
                u32 id = !r ? 0xffffffffu : r->id;
                if (id == 0x1808 && front->outside && !front->vend && !front->hend) {
                    if (self->smoke == 10) {
                        P<TrainRec> rec = front->rec;
                        call_this(0x00423ab0, 0x004fd220u, 0x3883u, 0u, 0x57u, rec->x + 2, rec->y - 0x12, 0u);
                        self->smoke = 0;
                    }
                    self->smoke += 1;
                }
                if (self->dir == 0) {
                    for (u8 b = 0; b < self->last + 1; b++) call_this(0x0040d940, *P<u32>(P<u8>(self) + 0x10 + b * 4), self, moves);
                } else if (self->dir == 1) {
                    for (s8 k = (s8)self->last; k > -1; k--) call_this(0x0040d940, self->cars[k], self, moves);
                }
            }
            piece = self->view->piece;
            if (piece && piece->trigger == 1 && self->state != 0) {
                switch (piece->action) {
                    case 1:
                        Train_Prepare(self);
                        call_this(0x0044d740, self, 2u);
                        break;
                    case 0: call_this(0x0044d740, self, 2u); break;
                    case 2: if (self->state != 1) call_this(0x0044d740, self, 1u); break;
                }
            }
            if (self->hstate == 1) {
                if (self->cars[self->last]->hend == 2 && self->cars[0]->hend == 2) {
                    // arrived (horizontally)
                    Train* t = self.n();
                    t->hstate = 2;
                    t->view->hstate = 2;
                    // STAND-IN: the empty test keeps the piece value out of the rotation (used twice), as in the original;
                    // inside a one-pass loop on a variable it survives wherever the function stands in its file (alone,
                    // only first in a file)
                    { P<TrainPiece> pc = self->view->piece; s32 once = 0; do { if (pc == 0) {} } while (once); pc->busy = 0; }
                    switch (self->view->piece->kind->id) {
                        case 0xc42: case 0xc44: case 0xc46: case 0xc48:  // stays
                            self->hstate = 3;
                            call_this(0x0044d500, self, 0u);
                            self->stay = 1;
                            break;
                        default: {
                            u32 station = call_this(0x0041e1f0, 0x004a9990u, 0u);
                            if (station) call_this(0x0044f3a0, station, self);
                            else call_this(0x0044d740, self, 3u);
                        }
                    }
                    break;  // out of the steps
                }
            } else if (self->vstate == 1 && self->cars[0]->vend == 2 && self->cars[self->last]->vend == 2) {
                // arrived (vertically): into the shed below
                self->vstate = 2;
                call_this(0x0044d500, self, 0u);
                self->view->vstate = 2;
                P<TrainPiece> p = self->view->piece;
                u32 shed = call_this(0x00455620, 0x004aad08u, (s16)p->col, (s16)(p->row + 1), (s16)0);
                if (!shed) return;
                *P<u32>(shed + 0x120) = self;
                call_virtual(shed, 0x1c, 1u);
                *P<u32>(shed + 0x11c) = 1;
                self->shed_id = *P<u32>(shed + 0x88);
                return;
            }
            if (self->vstate == 5 || self->vstate == 4) call_this(0x0044c9b0, self);
        }
        if (self->stay == 0 && self->hstate != 2 && self->hstate != 3) {
            for (u8 b = 0; b < self->last + 1; b++) {
                P<TrainCar> c = self->cars[b];
                if (c->smoke) call_this(0x0040ef20, c->smoke, c->x, c->y);
            }
        }
    }
done:
    s32 s60 = self->hstate;
    if (s60 == 2 || (s60 == 3 && self->stay != 1)) {
        if (!call_this(0x00455620, 0x004aad08u, (s16)self->col, (s16)(self->row + 1), (s16)0)) {
            u32 station = call_this(0x0041e1f0, 0x004a9990u, 4u);
            if (station) {
                call_this(0x0044f3a0, station, self);
            } else {
                call_this(0x0044d740, self, 3u);
                return;
            }
        }
    }
    if (self->state == 4) {
        if (self->wait > 0) {
            self->wait -= 1;
        } else {
            call_this(0x0044d740, self, 0u);
            Train* t = self.n();
            t->wait = 0;
            call_this(0x0044d6c0, self, (u16)t->track);
            u32 dir = self->dir;
            u32 nd = dir == 0;
            // STAND-IN: an empty test (a debug-only check's remains): nd used twice is an allocator value, so it
            // takes ECX without a rotation step, as in the original (in a one-pass loop on a variable: see above).
            { s32 once = 0; do { if (nd == 0) { } } while (once); }
            if (dir != nd && !self->busy && call_this<bool>(0x0044d630, self)) Train_Prepare(self);
            call_this(0x0044d740, self, 2u);
        }
    }
    if (moves && (self->vstate == 0 || (self->vstate > 3 && self->vstate <= 5))) {
        P<TrainView> view = self->view;
        u32 ty = view->y < 0 ? 0xffffffffu : (u32)(view->y >> 4);
        u32 tx = view->x < 0 ? 0xffffffffu : (u32)(view->x >> 4);
        u32 y = (u32)(s32)(s16)ty, x = (u32)(s32)(s16)tx;
        call_this(0x00440610, G<u32>(0x004fd3ac), (u32)self->net_id, *P<Byte1>(&self->net_a), (u8)self->net_b, x, y);
    }
    P<TrainPiece> piece = self->view->piece;
    if (piece && self->vstate != 2 && self->hstate != 2 && self->hstate != 3) {
        switch (piece->kind->id) {
            case 0xc5c: case 0xc5e: case 0xc60: call_this(0x00440a50, G<u32>(0x004fd3ac), self);
        }
    }
}
DECOMP_THISCALL(0x0044c3a0, Train_Step);

// 0044c9b0: when the panel's selected member (mode 0: the last one's second part at +434h;
// mode 1: the first one's first part at +430h) is idle (+1Ch is 0) and its target isn't of kind 4:
// resets +64h, runs 0044d500, clears the owner record found by 00455620 (at 004AAD08 for the
// position at +32h/+34h plus one row) and sets the position to -1.
static void Panel_ResetIfIdle(P<u8> self) {
    P<u8> part;
    if ((*P<u32>(self + 8) == 0 &&
         (part = *P<u32>(*P<u32>(self + *P<u16>(self + 0xc) * 4 + 0x10) + 0x434), *P<u32>(part + 0x1c) == 0) &&
         *P<u32>(*P<u32>(part + 0x14) + 0x10c) != 4) ||
        (*P<u32>(self + 8) == 1 &&
         (part = *P<u32>(*P<u32>(self + 0x10) + 0x430), *P<u32>(part + 0x1c) == 0) &&
         *P<u32>(*P<u32>(part + 0x14) + 0x10c) != 4)) {
        *P<u32>(self + 0x64) = 0;
        call_this(0x0044d500, self, (s8)1);
        P<u8> rec = call_this(0x00455620, 0x004aad08u, (s16)*P<s16>(self + 0x32), (s16)(*P<s16>(self + 0x34) + 1), 0u);
        if (rec != 0) {
            *P<u32>(rec + 0x11c) = 0;
            *P<u8>(rec + 0x128) = 0;
            *P<u32>(rec + 0x120) = 0;
        }
        *P<s16>(self + 0x32) = -1;
        *P<s16>(self + 0x34) = -1;
    }
}
DECOMP_THISCALL(0x0044c9b0, Panel_ResetIfIdle);

struct GroupLink {  // the object at +20h of a group: its target at +14h
    u8 pad0[0x14];
    u32 target;  // +14h
};
struct GroupTarget {
    u8 pad0[0x110];
    s32 state;  // +110h
};
struct GroupState {
    u8 pad0[0x20];
    P<GroupLink> link;  // +20h
    u8 pad24[0x5a - 0x24];
    u8 busy;  // +5Ah
    u8 pad5b;
    s32 mode;  // +5Ch
};

// 0044ca50: reacts to the state at +110h of the object that +20h points to (via +14h): 0 or 1 switch the
// group to mode 2 (state 1 first runs 0044CB10 once, guarded by +5Ah); 2 switches to mode 1 unless it is
// already 1 and gives false. False too when the group has no mode (+5Ch) or no such object.
static bool Group_OnState(P<GroupState> self) {
    s32 mode = self->mode;
    if (mode != 0) {
        P<GroupTarget> o = self->link->target;
        if (o != 0) {
            switch (o->state) {
            case 0:
                call_this(0x0044d740, self, 2u);
                break;
            case 1:
                if (self->busy == 0) {
                    self->busy = 1;
                    call_this(0x0044cb10, self);
                    self->busy = 0;
                }
                call_this(0x0044d740, self, 2u);
                break;
            case 2:
                if (mode == 1) return false;
                call_this(0x0044d740, self, 1u);
                return false;
            }
            return true;
        }
    }
    return false;
}
DECOMP_THISCALL(0x0044ca50, Group_OnState);
// 004557c0 World_ObjectIdAt: compiled in another source file.

// 0044cab0: does any of the object's parts (pointer list at 10h, count - 1 at
// 0Ch) sit on layer 1? Remembers the answer at offset 2Ch.
static u8 Obj_AnyPartOnLayer1(P<u8> self) {
    s32 last = *P<u16>(self + 0xc);
    self[0x2c] = 0;
    for (s32 i = 0; i <= last; i++) {
        if (*P<u16>(*P<u32>(self + 0x10 + i * 4) + 0x448) == 1) {
            self[0x2c] = 1;
            break;
        }
    }
    return self[0x2c];
}
DECOMP_THISCALL(0x0044cab0, Obj_AnyPartOnLayer1);

// 0044caf0: runs 0044cb10 once at a time (flag at +5Ah is set while it runs); false when already running, else its result.
static u8 Obj_RunGuarded(P<u8> self) {
    if (*P<u8>(self + 0x5a)) return 0;
    *P<u8>(self + 0x5a) = 1;
    u8 r = call_this<u8>(0x0044cb10, self);
    *P<u8>(self + 0x5a) = 0;
    return r;
}
DECOMP_THISCALL(0x0044caf0, Obj_RunGuarded);

// 0044cb10: turns a train round: refused (false) while it is moving in or out of a shed (+64h
// 2) or arriving (+60h 2 or 3); swaps the arrival states 1 and 4, flips the direction (+8),
// updates each car's tiles (0040cd60) and states, moves the view (+20h) to the new front
// tile (0040b5d0) and steps it up to 12 times (0040bbd0), then settles the shed state (+64h)
// from the view (+1Ch) and tells 0044d500. Returns the last step's result.
struct TurnTile {
    u8 pad0[0x18];
    s32 horiz;      // +18h
    s32 vert;       // +1Ch
};
struct TurnCar {
    u8 pad0[0x24];
    u8 shown;       // +24h
    u8 pad1[0x430 - 0x25];
    u32 tileA;      // +430h
    u32 tileB;      // +434h
    u8 pad2[0x440 - 0x438];
    s32 hmode;      // +440h
    s32 vmode;      // +444h
};
struct TurnPiece {
    u8 pad0[0x114];
    s16 users;      // +114h
};
struct TurnView {
    u8 pad0[0x14];
    u32 piece;      // +14h
    s32 horiz;      // +18h
    s32 vert;       // +1Ch
};
struct TurnShed {
    u8 pad0[0x11c];
    u32 busy;       // +11Ch
    u32 owner;      // +120h
    u8 pad1[0x128 - 0x124];
    u8 open;        // +128h
};
#pragma pack(1)
struct TurnTrain {
    u8 pad0[8];
    u32 reversed;   // +8
    u16 last;       // +0Ch
    u16 pad1;
    u32 cars[4];    // +10h
    u32 view;       // +20h
    u8 pad2[0x32 - 0x24];
    s16 shedX;      // +32h
    s16 shedY;      // +34h
    u8 pad3[0x60 - 0x36];
    s32 arrive;     // +60h
    s32 shed;       // +64h
};
#pragma pack()
static u8 Train_Turn(P<TurnTrain> self) {
    if (self->shed == 2 || self->arrive == 2 || self->arrive == 3) return 0;
    switch (self->arrive) {
    case 1: self->arrive = 4; break;
    case 4: self->arrive = 1; break;
    }
    self->reversed = self->reversed == 0;
    for (s32 i = 0; i <= self->last; i++) {
        call_this(0x0040cd60, P<TurnCar>(self->cars[i])->tileA, self);
        call_this(0x0040cd60, P<TurnCar>(self->cars[i])->tileB, self);
        P<TurnCar> car = self->cars[i];
        s32 m = car->hmode;
        if (m > 0) {
            if (m > 2) {
                if (m == 4) car->hmode = 1;
            } else {
                car->hmode = 4;
            }
        }
        car = self->cars[i];
        if (P<TurnTile>(car->tileA)->horiz == 1 || P<TurnTile>(car->tileB)->horiz == 1) car->hmode = 1;
        car = self->cars[i];
        switch (car->vmode) {
        case 2:
            car->vmode = 5;
            P<TurnCar>(self->cars[i])->shown = 0;
            break;
        case 1:
            car->vmode = 4;
            break;
        case 5:
            if (P<TurnTile>(car->tileA)->vert != 1 && P<TurnTile>(car->tileB)->vert != 1) {
                car->vmode = 2;
                P<TurnCar>(self->cars[i])->shown = 0;
                break;
            }
        case 4:
            car->vmode = 1;
            call_this(0x0040e440, self->cars[i], self);
            break;
        }
    }
    P<TurnPiece>(P<TurnView>(self->view)->piece)->users--;
    u8 ok;
    if (self->reversed == 1) {
        call_this(0x0040b5d0, self->view, P<TurnCar>(self->cars[self->last])->tileB);
        P<TurnPiece>(P<TurnView>(self->view)->piece)->users++;
        for (s32 n = 12; n != 0; n--) ok = call_this<u8>(0x0040bbd0, self->view, self);
    } else {
        call_this(0x0040b5d0, self->view, P<TurnCar>(self->cars[0])->tileA);
        P<TurnPiece>(P<TurnView>(self->view)->piece)->users++;
        for (s32 k = 0; k < 12; k++) {
            ok = call_this<u8>(0x0040bbd0, self->view, self);
            if (ok == 0) break;
        }
    }
    if (self->arrive == 4 && P<TurnView>(self->view)->horiz == 2) P<TurnView>(self->view)->horiz = 4;
    call_this(0x0040cc20, self->view);
    call_this(0x0040cc90, self->view);
    switch (P<TurnView>(self->view)->vert) {
    case 1:
    case 2:
        self->shed = 1;
        call_this(0x0044d500, self, (s8)1);
        return ok;
    case 0:
        if (P<TurnCar>(self->cars[0])->vmode != 4 && P<TurnCar>(self->cars[0])->vmode != 5) {
            s32 v = P<TurnCar>(self->cars[self->last])->vmode;
            if (v != 4 && v != 5) {
                if (self->shed == 0) break;
                P<TurnShed> shed = call_this(0x00455620, 0x004aad08u, (s16)self->shedX, (s16)(self->shedY + 1), (s16)0);
                if (shed != 0 && shed->owner == self.a) {
                    shed->busy = 0;
                    shed->open = 0;
                    call_virtual(shed, 0x1c, 0u);
                    shed->owner = 0;
                }
                self->shedX = -1;
                self->shedY = -1;
                self->shed = 0;
                call_this(0x0044d500, self, (s8)1);
                return ok;
            }
        }
    case 4:
    case 5:
        self->shed = 4;
        call_this(0x0044d500, self, (s8)1);
        break;
    }
    return ok;
}
DECOMP_THISCALL(0x0044cb10, Train_Turn);

struct RailShape {  // a track piece's shape (see 0044b4f0)
    u8 pad_0[0x630];
    u32 points;  // +630h: 16-bit (x, y) pairs
    u16 x634;
    u16 count;  // +636h
    u16 x638;
    u8 kind;  // +63Ah
};
struct RailPiece {  // a placed track piece
    u32 vtable;
    u8 pad_4[0x40 - 4];
    P<RailShape> shape;  // +40h
    u8 pad_44[0x88 - 0x44];
    s16 x;  // +88h: grid position
    s16 y;  // +8Ah
};
struct RailPos {  // a position on a track piece
    u32 x0;
    u32 from;  // +4
    u32 to;  // +8
    s32 x;  // +Ch
    s32 y;  // +10h
    P<RailPiece> piece;  // +14h
    u32 x18;  // +18h
    u32 x1c;  // +1Ch
};
struct RailCar {  // one car of a train
    u8 pad_0[0x430];
    P<RailPos> front;  // +430h
    P<RailPos> back;  // +434h
    u16 dir;  // +438h
    u8 pad_43a[0x440 - 0x43a];
    u32 x440;  // +440h
};
#pragma pack(1)
struct RailTrain {  // a train placed on a piece
    u32 vtable;
    u32 x4;
    u32 reversed;  // +8
    u16 last;  // +Ch: index of the last car
    u16 pad_e;
    P<RailCar> cars[4];  // +10h
    P<RailPos> lead;  // +20h
    u8 pad_24[0x2e - 0x24];
    u32 x2e;  // +2Eh
};
#pragma pack()

// 0044ce10: puts a train on `piece` (0: false): a depot piece (0044BD10) sets mode 2 and copies the piece's x
// to +2Eh, a tunnel (0044BD30) mode 1 and calls the piece's slot 1Ch; every car's two positions get the piece,
// the mode, the piece's direction (+438h, unless `keep_dir`) and its first and last points; the lead position
// (+20h) takes the last car's and its place on the grid; then the cars are spaced 26h apart along the piece's
// kind (1-4, 7-10), from the first car (+8 == 0) or backwards from the last (+8 == 1). True.
// DECOMP_FUNCS 213: STAND-IN, register choices of 0044ce10 in this file
static bool Train_PlaceOn(P<RailTrain> self, P<RailPiece> piece, u8 keep_dir) {
    u32 mode = 0;
    P<RailPos> front = 0u;
    if (piece == 0) return false;
    P<RailShape> shape = piece->shape;
    if (call_this<bool>(0x0044bd10, shape)) {
        mode = 2;
        self->x2e = *P<u32>(&piece->x);
    } else if (call_this<bool>(0x0044bd30, shape)) {
        mode = 1;
        call_virtual(piece, 0x1c, 1u);
    }
    for (s32 n = 0; n <= self->last; n++) {
        front = self->cars[n]->front;
        P<RailPos> back = self->cars[n]->back;
        front->piece = piece;
        back->piece = piece;
        if (mode == 2) {
            self->cars[n]->x440 = 4;
            front->x18 = 4;
            back->x18 = 4;
        } else {
            front->x1c = 5;
            back->x1c = 5;
        }
        u8 kind = shape->kind;
        if (kind == 1 || kind == 7) {
            if (keep_dir == 0) {
                if (self->reversed == 0) self->cars[n]->dir = 0x40;
                else self->cars[n]->dir = 0;
            }
            front->from = 0;
            front->to = shape->count - 1;
            back->from = 0;
            back->to = shape->count - 1;
        } else if (kind == 2 || kind == 8) {
            if (keep_dir == 0) {
                if (self->reversed == 0) self->cars[n]->dir = 0;
                else self->cars[n]->dir = 0x40;
            }
            front->from = 1;
            front->to = 1;
            back->from = 1;
            back->to = 1;
        } else if (kind == 3 || kind == 9) {
            if (keep_dir == 0) {
                if (self->reversed == 0) self->cars[n]->dir = 0x20;
                else self->cars[n]->dir = 0x60;
            }
            front->from = 1;
            front->to = 1;
            back->from = 1;
            back->to = 1;
        } else if (kind == 4 || kind == 10) {
            if (keep_dir == 0) {
                if (self->reversed == 0) self->cars[n]->dir = 0x60;
                else self->cars[n]->dir = 0x20;
            }
            front->from = 0;
            front->to = shape->count - 1;
            back->from = 0;
            back->to = shape->count - 1;
        }
        front->piece = piece;
        back->piece = piece;
    }
    self->lead->piece = piece;
    self->lead->from = front->from;
    self->lead->to = front->to;
    P<RailShape> lead_shape = self->lead->piece->shape;
    self->lead->x = *P<s16>(lead_shape->points + front->to * 4) + self->lead->piece->x * 16;
    self->lead->y = *P<s16>(lead_shape->points + front->to * 4 + 2) + self->lead->piece->y * 16;
    if (mode == 2) {
        self->lead->x18 = 4;
    } else {
        self->lead->x1c = 5;
    }
    if (self->reversed == 0) {
        for (s32 i = 0; i <= self->last; i++) {
            switch (shape->kind) {
            case 2:
            case 8:
                if (i == 0) self->cars[0]->front->x = self->lead->x + 0xc;
                else self->cars[i]->front->x = self->cars[0]->front->x + i * 0x26;
                self->cars[i]->front->y = self->lead->y;
                self->cars[i]->back->x = self->cars[i]->front->x + 0x16;
                self->cars[i]->back->y = self->lead->y;
                break;
            case 4:
            case 10:
                if (i == 0) self->cars[0]->front->y = self->lead->y + 0xc;
                else self->cars[i]->front->y = self->cars[0]->front->y + i * 0x26;
                self->cars[i]->front->x = self->lead->x;
                self->cars[i]->back->x = self->lead->x;
                self->cars[i]->back->y = self->cars[i]->front->y + 0x16;
                break;
            case 1:
            case 7:
                if (i == 0) self->cars[0]->front->x = self->lead->x - 0xc;
                else self->cars[i]->front->x = self->cars[0]->front->x - i * 0x26;
                self->cars[i]->front->y = self->lead->y;
                self->cars[i]->back->x = self->cars[i]->front->x - 0x16;
                self->cars[i]->back->y = self->lead->y;
                break;
            case 3:
            case 9:
                if (i == 0) self->cars[0]->front->y = self->lead->y - 0xc;
                else self->cars[i]->front->y = self->cars[0]->front->y - i * 0x26;
                self->cars[i]->front->x = self->lead->x;
                self->cars[i]->back->x = self->lead->x;
                self->cars[i]->back->y = self->cars[i]->front->y - 0x16;
                break;
            }
        }
        return true;
    }
    if (self->reversed == 1) {
        s32 j = (s16)self->last;
        if (j >= 0) {
            s32 gap = 0;
            do {
                    switch (shape->kind) {
                    case 2:
                    case 8:
                        if (j == self->last) self->cars[j]->back->x = self->lead->x + 0xc;
                        else self->cars[j]->back->x = self->cars[self->last]->back->x + gap;
                        self->cars[j]->back->y = self->lead->y;
                        self->cars[j]->front->x = self->cars[j]->back->x + 0x16;
                        self->cars[j]->front->y = self->lead->y;
                        break;
                    case 4:
                    case 10:
                        if (j == self->last) self->cars[j]->back->y = self->lead->y + 0xc;
                        else self->cars[j]->back->y = self->cars[self->last]->back->y + gap;
                        self->cars[j]->back->x = self->lead->x;
                        self->cars[j]->front->x = self->lead->x;
                        self->cars[j]->front->y = self->cars[j]->back->y + 0x16;
                        break;
                    case 1:
                    case 7:
                        if (j == self->last) self->cars[j]->back->x = self->lead->x - 0xc;
                        else self->cars[j]->back->x = self->cars[self->last]->back->x - gap;
                        self->cars[j]->back->y = self->lead->y;
                        self->cars[j]->front->x = self->cars[j]->back->x - 0x16;
                        self->cars[j]->front->y = self->lead->y;
                        break;
                    case 3:
                    case 9:
                        if (j == self->last) self->cars[j]->back->y = self->lead->y - 0xc;
                        else self->cars[j]->back->y = self->cars[self->last]->back->y - gap;
                        self->cars[j]->back->x = self->lead->x;
                        self->cars[j]->front->x = self->lead->x;
                        self->cars[j]->front->y = self->cars[j]->back->y - 0x16;
                        break;
                    }
                gap += 0x26;
                j--;
            } while (j >= 0);
        }
    }
    return true;
}
DECOMP_THISCALL(0x0044ce10, Train_PlaceOn);

// 0044d4c0: the train's engine record, when it has one of type 7 (+10Ch):
// found through the first car (+10h, record +430h) or, when the flag at +8 is
// clear, the last car (index 16-bit at +0Ch, record +434h); its +14h. Else 0.
static u32 Train_EngineRecord(P<u8> self) {
    u32 rec;
    if (*P<u32>(self + 8) == 0) {
        u32 last = *P<u32>(self + 0x10 + (u32)*P<u16>(self + 0xc) * 4);
        rec = *P<u32>(last + 0x434);
    } else {
        rec = *P<u32>(*P<u32>(self + 0x10) + 0x430);
    }
    u32 r = *P<u32>(rec + 0x14);
    return *P<u32>(r + 0x10c) == 7 ? r : 0;
}
DECOMP_THISCALL(0x0044d4c0, Train_EngineRecord);

// 0044d500: shows (flag 1) or hides (flag 0) every member of the panel (members from +10h, last
// index at +0Ch) unless the panel's state at +60h is 2 or 3 or +68h is set: a member whose
// shown byte (+24h) changes gets that byte set, its rectangle (+8h) redrawn through 00455840 of
// 004AAD08, and its image object (+48h) shown or hidden (0040EE20 / 0040EE00).
struct PanelMember {
    u8 pad[8];
    u8 area[0x10];   // +8h
    u8 pad2[0xc];
    u8 shown;        // +24h
    u8 pad3[0x23];
    u32 image;       // +48h
};
struct PanelS {
    u8 pad[0xc];
    u16 last;        // +0Ch
    u8 pad1[2];
    P<PanelMember> member[8];  // +10h
    u8 pad2[0x2c];
    u32 kind;        // +5Ch
    u32 state;       // +60h
    u8 pad3[4];
    u32 locked;      // +68h
};
static void Panel_SetShown(P<PanelS> self, s8 flag) {
    if (self->state != 2 && self->state != 3 && self->locked == 0) {
        P<P<PanelMember> > slot = &self->member[0];
        if (self->member[0]->image == 0) call_this(0x0040e130, self->member[0]);
        for (s32 i = 0; i <= self->last; i++, slot++) {
            P<PanelMember> obj = *slot;
            if (obj != 0) {
                if ((flag != 0 && obj->shown == 0) || (flag == 0 && obj->shown != 0)) {
                    obj->shown = flag;
                    call_this(0x00455840, 0x004aad08u, *P<Rect>((*slot).a + 8));
                    u32 image = (*slot)->image;
                    if (image != 0) {
                        u32 kind;
                        if (flag == 0 || (kind = self->kind) == 0 || kind == 1 || kind == 4)
                            call_this(0x0040ee00, image);
                        else
                            call_this(0x0040ee20, image);
                    }
                }
            }
        }
    }
}
DECOMP_THISCALL(0x0044d500, Panel_SetShown);

// 0044d5e0: runs 0044CB10 (guarded by the flag at +5Ah) when the value at +8 differs from the
// argument and (the second argument is set or 0044D630 says yes).
static void Obj_RunIfChanged(P<u8> self, u32 value, u8 force) {
    if (*P<u32>(self + 8) != value && *P<u8>(self + 0x5a) == 0) {
        if (force == 0 && !call_this<bool>(0x0044d630, self)) return;
        if (*P<u8>(self + 0x5a) == 0) {
            *P<u8>(self + 0x5a) = 1;
            call_this(0x0044cb10, self);
            *P<u8>(self + 0x5a) = 0;
        }
    }
}
DECOMP_THISCALL(0x0044d5e0, Obj_RunIfChanged);
struct Link44 { u8 pad[0x40]; u32 value; };
struct Slot44B {  // the two alternate objects at +430h / +434h
    u8 pad[0x14];
    P<Link44> link;
};
struct Owner44 {
    u8 pad[0x14];
    P<Link44> link;
};
struct Holder44 {  // fields at +08, +0C, +10 (array), +20, +5A, +5C
    u8 pad0[8];
    u32 mode;
    u16 index;
    u16 pad_e;
    P<u8> items[4];
    P<Owner44> owner;
    u8 pad24[0x5a - 0x24];
    u8 flag;
    u8 pad5b;
    u32 state;
};
struct Item44 {
    u8 pad[0x430];
    P<Slot44B> a430;
    P<Slot44B> a434;
};

// 0044d630: true unless both this object's owner and the chosen item's own link lead to
// valid values (0044bd10 / 0044bd30) that differ; false when it is in state 4 or flagged.
static bool Holder44_SameLink(P<Holder44> self) {
    bool same = true;
    if (self->state == 4 || self->flag != 0) return false;
    P<Slot44B> item;
    P<Owner44> owner;
    if (self->mode == 0)
        { owner = self->owner; item = P<Item44>(self->items[self->index])->a434; }
    else
        { owner = self->owner; item = P<Item44>(self->items[0])->a430; }
    P<Link44> a = owner->link;
    if (a != 0) {
        u32 va = a->value;
        if (call_this<bool>(0x0044bd10, va) || call_this<bool>(0x0044bd30, va)) {
            P<Link44> b = item->link;
            if (b != 0) {
                u32 vb = b->value;
                if (call_this<bool>(0x0044bd10, vb) || call_this<bool>(0x0044bd30, vb))
                    if (vb != va) same = false;
            }
        }
    }
    return same;
}
DECOMP_THISCALL(0x0044d630, Holder44_SameLink);

// The radio group of 0044d6c0 and its member object (+10h).
struct SelMember { u8 pad0[0x54]; u32 value; };
struct SelGroup { u8 pad0[0x10]; P<SelMember> member; u8 pad14[0x24 - 0x14]; s16 id1; s16 id2; u8 pad28[0x58 - 0x28]; s16 selected; };
// 0044d6c0: selects the button whose id (+24h or +26h) equals `id` on the member object (+10h):
// stores it at +58h, calls the member's method 1Ch (0 for the first id, 1 for the second), then
// method 20h with the member's value at +54h. Returns the id at +58h (0 without a member).
static s16 Group_Select(P<SelGroup> self, s16 id) {
    P<SelMember> m = self->member;
    if (m == 0) return 0;
    if (id == self->id1) {
        self->selected = id;
        u32 saved = m->value;
        call_virtual(m, 0x1c, 0u);
        call_virtual(self->member, 0x20, saved, 0u);
    } else if (id == self->id2) {
        u32 saved = m->value;
        self->selected = id;
        call_virtual(m, 0x1c, 1u);
        call_virtual(self->member, 0x20, saved, 0u);
    }
    return self->selected;
}
DECOMP_THISCALL(0x0044d6c0, Group_Select);

// 0044d720: runs 0044d740 with the new value unless it equals the current one at +5Ch
// (or the current is 1 and the new one is not 0).
static void Obj_SetState5C(P<u32> self, u32 v) {
    u32 cur = self[0x5c / 4];
    if (cur != v && (cur != 1 || v == 0)) call_this(0x0044d740, self, v);
}
DECOMP_THISCALL(0x0044d720, Obj_SetState5C);

// 0044d740: switches the group to a new mode (+5Ch) unless it is the same or locked (+90h): modes
// 0, 4 and 1 reset what they need and run 0040EE00 on the 48h object of each slot at +10h; every
// other mode (when not busy at +68h and not in state 2 or 3 at +60h) runs 0040E130 on the first
// slot if needed and 0040EE20 on each.
static void Group_SetMode(P<u8> self, s32 mode) {
    if (*P<s32>(self + 0x5c) == mode) return;
    if (*P<u8>(self + 0x90) != 0) return;
    *P<s32>(self + 0x5c) = mode;
    switch (mode) {
    default: {
        if (*P<s32>(self + 0x68) != 0) return;
        if (*P<s32>(self + 0x60) == 2) return;
        if (*P<s32>(self + 0x60) == 3) return;
        P<u32> p = self + 0x10;
        if (*P<s32>(*P<u32>(self + 0x10) + 0x48) == 0) call_this(0x0040e130, *P<u32>(self + 0x10));
        for (s32 i = 0; i <= (s32)*P<u16>(self + 0xc);) {
            if (*P<u32>(*p + 0x48) != 0) call_this(0x0040ee20, *P<u32>(*p + 0x48));
            i++;
            p = p + 1;
        }
        return;
    }
    case 0:
        *P<u32>(self + 0x28) = 0;
    case 4:
        *P<u16>(self + 0x36) = 0;
    case 1: {
        s32 i = 0;
        if (i <= (s32)*P<u16>(self + 0xc)) {
            P<u32> p = self + 0x10;
            do {
                if (*P<u32>(*p + 0x48) != 0) call_this(0x0040ee00, *P<u32>(*p + 0x48));
                i++;
                p = p + 1;
            } while (i <= (s32)*P<u16>(self + 0xc));
        }
    }
    }
}
DECOMP_THISCALL(0x0044d740, Group_SetMode);
