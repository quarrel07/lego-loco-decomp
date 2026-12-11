// obj67_0044f210: object 67 of the game code, functions 0044f210..0044f340; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// Fields through structs, so the compiler knows which accesses cannot overlap.
struct QueueObj {
    u32 vtable;  // 0
    u32 kind;  // 4
    u8 pad008[0x104];
    u32 state;  // 10C
    u8 pad110[0xc];
    u32 x11c;  // 11C
    u32 special;  // 120
    u32 x124;  // 124
};
// 0044f210: constructor (base 0044AE80, vtable 004783D8): kind 5, state 3 at +10Ch; the ids 0C42h, 0C44h,
// 0C46h and 0C48h set the flag at +120h.
static P<QueueObj> Queue_Init(P<QueueObj> self, s32 id) {
    base_ctor(0x0044ae80, self, id);
    self->vtable = 0x4783d8;
    self->kind = 5;
    self->state = 3;
    self->x11c = 0;
    s32 sw = id;
    switch (sw) {
    case 0xc42:
    case 0xc44:
    case 0xc46:
    case 0xc48:
        self->special = 1;
        break;
    default:
        self->special = 0;
        break;
    }
    self->x124 = 0;
    return self;
}
DECOMP_CONSTRUCTOR(0x0044f210, Queue_Init);

// 0044f2a0: scalar-deleting destructor: runs 0044f2c0, then frees the object when bit 0 of the flags is set.
// DECOMP_COMPILER_MADE M_0044f210 M_0044f2c0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Obj_0044f2a0_Destroy(P<u32> self, u8 flags) {
    call_this(0x0044f2c0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0044f2a0, Obj_0044f2a0_Destroy);

struct ChainNode478 {
    u32 pad_0;
    ChainNode478* next;  // +4
};
struct ChainOwner478 {
    u32 vtbl;
    u8 pad_4[0x124 - 4];
    ChainNode478* head;  // +124h
};

// 0044f2c0: destructor of the class with vtable 004783D8: frees the chain of nodes at +124h
// (next at +4) through a pointer to the head field, then its base (0044b050).
static void Obj4783d8_Destroy(P<u8> self) {
    *P<u32>(self) = 0x004783d8;
    P<ChainOwner478> me = self;
    ChainNode478** hp = &me->head;
    while (*hp != 0) {
        ChainNode478* n = (*hp)->next;
        rt_call(0x00465cd0, *hp);
        *hp = n;
    }
    base_dtor(0x0044b050, self);
}
DECOMP_DESTRUCTOR(0x0044f2c0, Obj4783d8_Destroy);

// 0044f340: runs 00405C40, then, when a queued entry (list at +124h) exists and +11Ch is 0,
// sets +11Ch to 1, pops the entry (freeing it) and starts its object: 0044CE10(this, 0), state 2, mode 4.
static void Queue_StartNext(P<u8> self) {
    call_this(0x00405c40, self);
    P<u32> node = *P<u32>(self + 0x124);
    if (node.a != 0 && *P<u32>(self + 0x11c) == 0) {
        *P<u32>(self + 0x11c) = 1;
        P<u32> next = node[1];
        P<u8> obj = node[0];
        *P<u32>(self + 0x124) = next;
        rt_call(0x00465cd0, node);
        call_this(0x0044ce10, obj, self, 0u);
        call_this(0x0044d740, obj, 2u);
        *P<u32>(obj + 0x60) = 4;
    }
}
DECOMP_THISCALL(0x0044f340, Queue_StartNext);
