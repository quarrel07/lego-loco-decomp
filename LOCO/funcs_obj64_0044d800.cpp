// obj64_0044d800: object 64 of the game code, functions 0044d800..0044d9b0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 0044d800: constructor (vtable 00478370): clears the fields at +4..+14h and the 16 values at +18h.
static P<u32> Group_Init(P<u32> self) {
    P<u32> p = self + 6;
    self[0] = 0x478370;
    *P<u16>(self + 1) = 0;
    *P<u16>(self.a + 6) = 0;
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
    self[5] = 0;
    s32 n;
    for (n = 0x10; n != 0; n--) {
        *p = 0;
        p = p + 1;
    }
    return self;
}
DECOMP_THISCALL(0x0044d800, Group_Init);

// STAND-IN FUNCTION StandIn_0044d830_fold: INFERRED, made up (INFERRED.md, "Functions that the linker merged"). LINK keeps one of
// several identical functions, and which one depends on the size, the number of references and the place of every
// function in the link, dropped ones included. One of a set of 12 dropped functions.
// Known: nothing but the set's result. This one: 160 bytes with 2 references to a variable, in front of 0044d830.
#ifndef __clang__  // context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_0044d830_fold(u32 *p) { G<u32>(0x004fd378) = 1; G<u32>(0x004fd37c) = 2; p[1] = 1; p[2] = 2; p[3] = 3; p[4] = 4; p[5] = 5; p[6] = 6; p[7] = 7; p[8] = 8; p[9] = 9; p[10] = 10; p[11] = 11; p[12] = 12; p[13] = 13; p[14] = 14; p[15] = 15; p[16] = 16; p[17] = 17; p[18] = 18; }
#endif

// 0044d830: scalar-deleting destructor (vtable 00478370, then 0044D9B0).
static P<u32> Group_Destroy(P<u32> self, u8 flags) {
    self[0] = 0x478370;
    call_this(0x0044d9b0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0044d830, Group_Destroy);

// 0044d860: destructor body: resets the vtable and runs 0044D9B0.
static void Group_Free(P<u32> self) {
    self[0] = 0x478370;
    call_this(0x0044d9b0, self);
}
DECOMP_THISCALL(0x0044d860, Group_Free);

struct GroupFields {  // the fields 0044d870 clears
    u32 vt;
    u16 a4;
    u16 a6;
    u32 x8;
    u32 xc;
    u32 x10;
    u32 x14;
    u32 slots[0x10];  // +18h
};

// 0044d870: clears the group (the same fields as its constructor, without the vtable). The slot
// pointer taken between the stores places the original's `lea edi` (a real shape, not a stand-in).
static void Group_Clear(P<GroupFields> self) {
    GroupFields* g = self.n();
    g->a4 = 0;
    g->a6 = 0;
    g->x8 = 0;
    u32* p = &g->slots[0];
    g->xc = 0;
    g->x10 = 0;
    g->x14 = 0;
    for (s32 i = 0; i < 0x10; i++) p[i] = 0;
}
DECOMP_THISCALL(0x0044d870, Group_Clear);

struct GroupChild {
    u32 vt;
    u32 f4;  // +4: nonzero for a networked child
    u8 pad8[8];
    u32 f10;  // +10h
    u8 pad14[0x78 - 0x14];
    u8 kind;  // +78h
    u8 pad79;
    u16 id;   // +7Ah
};
struct ChildGroup {
    u8 pad0[4];
    s16 count;     // +4
    s16 local;     // +6
    P<GroupChild> children[4];  // +8
};
struct GameState7c4 {
    u8 pad0[0x7c4];
    s32 state;  // +7C4h
};
// 0044d8a0: finds the child (4 slots at +8) with this id and kind and removes it from the group:
// first tells 0042D040 / 00459180 when it is the one at 00485380 and the game (004408B0); a local
// child (+4 clear) is deleted; a networked one is handed to 0043E560 when `notify` is set in game
// state 2, else deleted. False when there is no such child.
// The slot clear and count drop written once after the if-chain: VC5 copies them into each arm
// (and gives id and self the original's registers).
static bool ChildGroup_Remove(P<ChildGroup> self, u32 id, u8 kind, u8 notify) {
    for (u8 i = 0; i < 4; i++) {
        if (self->children[i] != 0u && self->children[i]->id == id && self->children[i]->kind == kind) {
            P<GroupChild> c = self->children[i];
            P<P<GroupChild> > slot = &self->children[i];
            if (G<u32>(0x00485380) == c->f10) {
                call_this(0x0042d040, 0x004852a0u, 0u);
                call_this(0x00459180, 0x004a9ef0u, 0u);
            }
            call_this(0x004408b0, G<u32>(0x004fd3ac), c);
            if (c->f4 == 0) {
                self->local--;
                if (c != 0u) call_virtual(c, 0, 1u);
            } else if (G<u32>(0x004fd3ac) != 0 && ((P<GameState7c4>)G<u32>(0x004fd3ac))->state == 2 && notify != 0) {
                call_this(0x0043e560, G<u32>(0x004fd3ac), 0u, 0u, c);
            } else if (c != 0u) {
                call_virtual(c, 0, 1u);
            }
            *slot = 0u;
            self->count--;
            return true;
        }
    }
    return false;
}
DECOMP_THISCALL(0x0044d8a0, ChildGroup_Remove);

// 0044d9b0: tears down the group: for each of the four objects at +8, frees its 8 attachments
// (at +38h, through 004336A0), runs 0044E630 on it and 0044D8A0 with its id (+7Ah), kind (+78h) and 1;
// then deletes the two global objects 00485268 and 0048526C.
static void Group_Release(P<u8> self) {
    s32 left = 4;
    P<u32> slot = self + 8;
    do {
        if (*slot != 0) {
            P<u32> att = *slot + 0x38;
            s32 n = 8;
            do {
                if (*att != 0) {
                    call_this(0x004336a0, *att);
                    *att = 0;
                }
                att = att + 1;
                n--;
            } while (n != 0);
            call_this(0x0044e630, self, *slot);
            call_this(0x0044d8a0, self, (u32)*P<u16>(*slot + 0x7a), (u8)*P<u8>(*slot + 0x78), 1u);
        }
        slot = slot + 1;
        left--;
    } while (left != 0);
    if (G<u32>(0x00485268) != 0) {
        u32 slot1 = *P<u32>(G<u32>(0x00485268)) + 8;
        call_import(slot1, G<u32>(0x00485268));
        G<u32>(0x00485268) = 0;
    }
    if (G<u32>(0x0048526c) != 0) {
        u32 slot2 = *P<u32>(G<u32>(0x0048526c)) + 8;
        call_import(slot2, G<u32>(0x0048526c));
        G<u32>(0x0048526c) = 0;
    }
}
DECOMP_THISCALL(0x0044d9b0, Group_Release);
