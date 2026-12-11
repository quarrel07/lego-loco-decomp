// obj45_0043fe30: object 45 of the game code, functions 0043fe30..00440a80; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// A position of two 16-bit values, passed by value in one argument slot.
struct Pos16 {
    s16 x, y;
#ifdef __clang__
    Pos16() {}
    Pos16(u32 v) : x((s16)v), y((s16)(v >> 16)) {}
#endif
};
// One of the nine player entries of the board (4Ch bytes from +518h).
struct PlayerEntry {
    s32 id;  // +0
    u8 pad0;
    char name[0x32 - 5];  // +5
    Pos16 pos;  // +32h
    u8 pad1[0x48 - 0x36];
    u32 f48;  // +48h
};
struct PlayerBoard {
    u8 pad0[0x518];
    PlayerEntry players[9];  // +518h
    u8 pad1[0x7c8 - 0x7c4];
    u8 refresh;  // +7C8h
    u8 pad2[3];
    P<PlayerEntry> current;  // +7CCh
    s32 current_slot;  // +7D0h
    s32 current_id;  // +7D4h
};

// 0043fe30: puts player `id` (or, when id is -1, the one named `name`) at entry `slot` with `pos`:
// already there, only the position changes; an empty slot takes the name, id and position (and
// becomes current when its id is the current one) and the player's old entry is cleared; with the
// slot taken, a player not yet listed goes to the first empty entry. Refreshes (00440070) when +7C8h.
static void Players_Set(P<PlayerBoard> self, s32 id, s32 slot, u32 name, Pos16 pos) {
    s32 found = -2;
    s32 i;
    if (id != -1) {
        for (i = 0; i < 9; i++) {
            if (self->players[i].id == id) {
                found = i;
                break;
            }
        }
    } else {
        for (i = 0; i < 9; i++) {
            if (str_cmp(name, P<char>(self->players[i].name)) == 0) {
                found = i;
                break;
            }
        }
    }
    if (found != slot) {
        P<PlayerEntry> p = &self->players[slot];
        if (self->players[slot].id == 0 && slot >= 0) {
            str_copy(P<char>(self->players[slot].name), name);
            p->id = id;
            self->players[slot].pos.x = pos.x;
            self->players[slot].pos.y = pos.y;
            self->players[slot].f48 = 0;
            if (p->id == self->current_id) {
                self->current = p;
                self->current_slot = slot;
            }
            if (found >= 0) {
                self->players[found].name[0] = 0;
                self->players[found].id = 0;
                self->players[found].f48 = 0;
            }
        } else if (found < 0) {
            for (i = 0; i < 9; i++) {
                if (self->players[i].id == 0 && self->players[i].name[0] == 0) {
                    str_copy(P<char>(self->players[i].name), name);
                    self->players[i].id = id;
                    self->players[i].pos.x = pos.x;
                    self->players[i].pos.y = pos.y;
                    self->players[i].f48 = 0;
                    break;
                }
            }
        }
    } else {
        self->players[found].pos.x = pos.x;
        self->players[found].pos.y = pos.y;
        self->players[found].f48 = 0;
    }
    if (self->refresh != 0) call_this(0x00440070, self);
}
DECOMP_THISCALL(0x0043fe30, Players_Set);


struct SlotsMsg {  // a 1Ch-byte message
    u32 type;
    u32 size;  // +4
    u32 body;  // +8
    u32 d;     // +0Ch
    u32 e;     // +10h
    u32 pad14;
    u32 next;  // +18h
};
// A message as new builds it: body (+8) and next (+18h) cleared.
static P<SlotsMsg> SlotsMsg_Construct(P<SlotsMsg> self) {
    self->body = 0;
    self->next = 0;
    return self;
}
struct SlotsEntry { u8 b[0x3c]; };
struct SlotsBody {  // 228h bytes
    u16 kind;  // +0: 3F1h
    u16 pad2;
    u32 a;  // +4
    u8 b;   // +8
    u8 c;   // +9
    u16 padA;
    SlotsEntry entries[9];  // +0Ch
};
struct SlotsPlayer { u8 b[0x4c]; };
struct SlotsGame {
    u8 pad0[8];
    u32 a;  // +8
    u8 b;   // +0Ch
    u8 padD[3];
    u8 c;   // +10h
    u8 pad11[0x518 - 0x11];
    SlotsPlayer players[9];  // +518h
};
struct MainWindowObj {
    u8 pad0[8];
    u32 hwnd;  // +8
};
struct MainWindowHolder {
    u8 pad0[0x220];
    P<MainWindowObj> window;  // +220h
};
// The main window object (+220h of the object at 4FD378); the global typed as a struct pointer gives the
// original's registers (a u32 global with a cast puts the window in eax for IsWindowVisible).
static inline P<MainWindowObj> MainWindow() { return G<P<struct MainWindowHolder> >(0x004fd378)->window; }
// 00440070: sends the nine player entries (+518h, 4Ch each, copied by 004427D0 into 3Ch-byte
// records) with the game's +8, +0Ch and +10h in a 228h-byte message (kind 3F1h) through the queue
// at 4FD3A4 (message 6), then redraws the main window when it is visible.
static void SlotsGame_PostPlayers(P<SlotsGame> self) {
    P<SlotsBody> body = rt_call(0x00465ce0, 0x228u);
    body->kind = 0x3f1;
    body->a = self->a;
    body->b = self->b;
    body->c = self->c;
    for (u32 i = 0; i < 9; i++) call_this(0x004427d0, P<SlotsEntry>(&body->entries[i]), P<SlotsPlayer>(&self->players[i]));
    P<SlotsMsg> msg = new_object(0x1c, SlotsMsg_Construct);
    msg->type = 6;
    msg->size = 0x228;
    msg->body = body;
    msg->d = 0;
    msg->e = 1;
    call_this(0x004393d0, G<u32>(0x004fd3a4), msg);
    if (call_import(0x00477388, MainWindow()->hwnd) != 0) {
        call_this(0x00409970, MainWindow());
        P<MainWindowObj> w = MainWindow();
        call_this(0x00426b90, w, w->hwnd, 0u, 0u, 0u);
    }
}
DECOMP_THISCALL(0x00440070, SlotsGame_PostPlayers);
// DECOMP_BYVAL Byte1
struct Byte1 {  // a one-byte kind passed by value (00440610)
    u8 v;
};

struct BoardNode {
    u8 pad0[0x10];
    P<BoardNode> next;
};
struct BoardSlot {  // 4Ch bytes
    u8 pad0[0x38];
    P<BoardNode> head;
    u8 pad1[0x4c - 0x3c];
};
struct BoardWin {
    u8 pad0[0x518];
    BoardSlot slots[9];
};
#pragma pack(1)
struct BoardEntry {  // 8 bytes
    u16 id;
    u16 a, b;
    u8 kind, slot;
};
struct BoardFill {  // message 15h's block
    u8 pad0[4];
    u8 index;  // +4
    u8 pad5;
    u16 count;  // +6
    u8 clear;  // +8
    BoardEntry entries[1];  // +9
};
#pragma pack()
struct BoardPick {  // message 17h's block
    u8 pad0[4];
    u32 slot;  // +4
    u8 a, b;  // +8, +9
};
struct BoardMsg {
    s32 code;
    u32 dir;  // +4
    u32 data;  // +8
    u8 pad0[4];
    u32 id;  // +10h
    u8 kind, slot;  // +14h, +15h
};
struct Pt16 {
    s16 x, y;
};
typedef Pt16 BoardPt;
// The slot with that index (none for a negative one).
static inline P<BoardSlot> BoardWin_SlotAt(P<BoardWin> board, s32 index) {
    if (index >= 0) return &board->slots[index];
    return (P<BoardSlot>)0u;
}
// 00440150: handles the board message. 12h: places the entry (id, kind, slot) with the offset of the
// direction kind (0: 0041D950, 5Ah: 0041D920, 0B4h: 0041D980, 10Eh: 0041D8F0 on 004A9990; the word
// at +0 or +2 of the result is one higher) through 00440610. 15h: the block's slot (clear it first
// when the block says so) gets each entry of the block placed. 17h: the block's entry (+4: slot,
// +8, +9) goes to 004404C0; for 15h and 17h the block is freed (4770E8, 4770E4) and cleared.
static void BoardWin_OnMessage(P<BoardWin> self, P<BoardMsg> msg) {
    switch (msg->code) {
    case 0x17: {
        P<BoardPick> pick = msg->data;
        call_this(0x004404c0, self, pick->slot, (u8)pick->a, (u8)pick->b);
        call_import(0x004770e4, call_import(0x004770e8), 0u, msg->data);
        msg->data = 0;
        return;
    }
    case 0x15: {
        P<BoardFill> block = msg->data;
        P<BoardSlot> slot = BoardWin_SlotAt(self, block->index);
        if (block->clear != 0) {
            while (slot->head != 0) {
                P<BoardNode> node = slot->head;
                slot->head = node->next;
                rt_call(0x00465cd0, node);
            }
        }
        for (s32 n = 0; n < block->count; n++) {
            P<BoardEntry> e = &block->entries[n];
            call_this(0x00440610, self, e->id, *P<Byte1>(&e->kind), (u8)e->slot, e->a, e->b);
        }
        call_import(0x004770e4, call_import(0x004770e8), 0u, block);
        msg->data = 0;
        return;
    }
    case 0x12: {
        BoardPt pt;
        pt.x = 0;
        pt.y = 0;
        switch (msg->dir) {
        case 0:
            pt = call_this<Pt16>(0x0041d950, 0x004a9990u);
            pt.x++;
            break;
        case 0x5a:
            pt = call_this<Pt16>(0x0041d920, 0x004a9990u);
            pt.y++;
            break;
        case 0xb4:
            pt = call_this<Pt16>(0x0041d980, 0x004a9990u);
            pt.x++;
            break;
        case 0x10e:
            pt = call_this<Pt16>(0x0041d8f0, 0x004a9990u);
            pt.y++;
            break;
        }
        call_this(0x00440610, self, msg->id, *P<Byte1>(&msg->kind), (u8)msg->slot, (s32)pt.x, (s32)pt.y);
        return;
    }
    }
}
DECOMP_THISCALL(0x00440150, BoardWin_OnMessage);

// 00440310: marks the current entry (the one at +7CCh when the state at +7C4h is
// 2, else address 0) with the flag at +36h and posts a kind 6 message
// carrying the 2-byte value 3F4h.
static void Obj_MarkAndPost3F4(P<u8> self) {
    P<u8> entry;
    if (*P<u32>(self + 0x7c4) != 2) entry = 0u;
    else entry = *P<u32>(self + 0x7cc);
    entry[0x36] = 1;
    P<u16> payload = rt_call(0x00465ce0, 4u);
    payload[0] = 0x3f4;
    P<u32> m = rt_call(0x00465ce0, 0x1cu);
    if (m != 0) {
        m[2] = 0;
        m[6] = 0;
    } else {
        m = 0u;
    }
    m[0] = 6;
    m[1] = 4;
    m[2] = payload;
    m[3] = 0;
    m[4] = 1;
    call_this(0x004393d0, G<u32>(0x004fd3a4), m);
}
DECOMP_THISCALL(0x00440310, Obj_MarkAndPost3F4);

// 00440390: clears the flag at +36h of the current entry (state 2) and, when the
// queue exists, posts a kind 6 message carrying the 2-byte value 3F5h.
static void Obj_ClearAndPost3F5(P<u8> self) {
    if (*P<u32>(self + 0x7c4) == 2) {
        P<u8> entry = *P<u32>(self + 0x7cc);
        // STAND-IN: an empty test (no code) makes `entry` an allocator lifetime, so it reuses ECX as in the
        // original wherever the function stands in its file (a value used once is a rotation temporary: EAX)
        if (entry == 0) { }
        entry[0x36] = 0;
    }
    if (G<u32>(0x004fd3a4) != 0) {
        P<u16> payload = rt_call(0x00465ce0, 4u);
        payload[0] = 0x3f5;
        P<u32> m = rt_call(0x00465ce0, 0x1cu);
        if (m != 0) {
            m[2] = 0;
            m[6] = 0;
        } else {
            m = 0u;
        }
        m[0] = 6;
        m[1] = 4;
        m[2] = payload;
        m[3] = 0;
        m[4] = 1;
        call_this(0x004393d0, G<u32>(0x004fd3a4), m);
    }
}
DECOMP_THISCALL(0x00440390, Obj_ClearAndPost3F5);

// A queued message (1Ch bytes): new clears +8 and next (+18h).
struct QueueMsg {
    u32 type;
    u32 size;  // +4
    u32 data;  // +8
    u32 c;  // +Ch
    u32 d;  // +10h
    u32 p14;
    u32 next;  // +18h
};
static P<QueueMsg> QueueMsg_Construct(P<QueueMsg> self) {
    self->data = 0;
    self->next = 0;
    return self;
}
#pragma pack(1)
struct Report3f7 {
    u16 kind;
    u16 pad2;
    u32 a;  // +4
    u8 b;  // +8
    u8 who;  // +9
    u16 padA;
};
#pragma pack()
struct ReportBoard { u8 pad0[0x7d0]; u32 current; };
struct ReportObj { u8 pad0[0x7c4]; s32 state; };

// 00440410: in state 2, when the current entry (+7D0h of the object in 004FD3AC) equals the low
// byte of `who`, queues (004393D0 on 004FD3A4) a kind 6 message carrying the report 3F7h with `a`,
// `b` and `who`; then continues with 004404C0.
static void Obj_ReportAndContinue(P<ReportObj> self, u32 a, u8 b, u8 who) {
    if (self->state == 2) {
        if (P<ReportBoard>(G<u32>(0x004fd3ac))->current == (who & 0xff)) {
            P<Report3f7> r = rt_call(0x00465ce0, 0xcu);
            r->kind = 0x3f7;
            r->a = a;
            r->b = (u8)b;
            r->who = (u8)who;
            P<QueueMsg> m = new_object(0x1c, QueueMsg_Construct);
            m->type = 6;
            m->size = 0xc;
            m->data = r;
            m->c = 0;
            m->d = 1;
            call_this(0x004393d0, G<u32>(0x004fd3a4), m);
        }
        call_this(0x004404c0, self, a, b, who);
    }
}
DECOMP_THISCALL(0x00440410, Obj_ReportAndContinue);

// 004404c0: removes the entry (id, kind) from the per-slot lists (head at slot +38h, next at +10h, id
// at +0, kind at +0Ch; the nine slots of 4Ch bytes start at +518h): first the list of slot `from`, then
// that of slot `kind`, then every other slot in turn; frees the entry (00465CD0) and stops at the first.
struct QNode { u32 id; u8 pad0[8]; u8 kind; u8 pad1[3]; P<QNode> next; };
struct QSlot { u8 pad[0x38]; P<QNode> head; u8 pad2[0x4c - 0x3c]; };
struct QOwner { u8 pad[0x518]; QSlot slots[9]; };
static inline u32 Owner_Slot(u32 self, s32 i) { return i >= 0 ? self + 0x518 + i * 0x4c : 0; }
static inline void Slot_Unlink(P<QSlot> slot, P<QNode> prev, P<QNode> node) {
    if (prev != 0) prev->next = node->next;
    else slot->head = node->next;
    rt_call(0x00465cd0, node);
}
static void Owner_RemoveEntry(P<QOwner> self, u32 id, u8 kind, u8 from) {
    P<QNode> prev;
    P<QNode> node;
    P<QSlot> slot = (P<QSlot>)Owner_Slot((u32)self, from & 0xff);
    prev = (P<QNode>)0u;
    if (slot != 0) {
        for (node = slot->head; node != 0; node = node->next) {
            if (node->id == id && node->kind == kind) {
                Slot_Unlink(slot, prev, node);
                return;
            }
            prev = node;
        }
    }
    slot = (P<QSlot>)Owner_Slot((u32)self, kind);
    prev = (P<QNode>)0u;
    if (slot != 0) {
        for (node = slot->head; node != 0; node = node->next) {
            if (node->id == id && node->kind == kind) {
                Slot_Unlink(slot, prev, node);
                return;
            }
            prev = node;
        }
    }
    for (s32 i = 0; i < 9; i++) {
        if (i != kind && i != (s32)(from & 0xff)) {
            slot = (P<QSlot>)Owner_Slot((u32)self, i);
            prev = (P<QNode>)0u;
            for (node = slot->head; node != 0; node = node->next) {
                if (node->id == id && node->kind == kind) {
                    Slot_Unlink(slot, prev, node);
                    return;
                }
                prev = node;
            }
        }
    }
}
DECOMP_THISCALL(0x004404c0, Owner_RemoveEntry);

// The board of 00440610: mode at +7C4h, nine 4Ch-byte slots from +518h whose chain of 14h-byte nodes
// starts at +38h of the slot. A node: id (+0), two values (+4, +8), kind (+0Ch), slot (+0Dh), next (+10h).
struct SlotNode {
    s32 id;
    s32 a;
    s32 b;
    u8 kind;
    u8 slot;
    u8 pad[2];
    P<SlotNode> next;
};
struct ChainSlot {
    u8 pad[0x38];
    P<SlotNode> head;
    u8 pad2[0x4c - 0x3c];
};
struct ChainBoard {
    u8 pad0[0x518];
    ChainSlot slots[9];
    s32 mode;
};

// The slot with that index (none for a negative one).
static inline P<ChainSlot> ChainBoard_SlotAt(P<ChainBoard> board, s32 index) {
    if (index >= 0) return &board->slots[index];
    return (P<ChainSlot>)0u;
}

// 00440610: (only in mode 2) finds the node (id, kind) with 00440750, or makes one (14h bytes) and
// puts it at the head of the chain of the slot `slot`; an existing node gets the new values and, when
// its slot differs, is unlinked from the chain of its old slot and put at the head of the new one.
// The existing node goes through a raw pointer local (`node.n()`): with it the compiler sees the +4/+0/+8 stores and the
// +0Dh read as separate fields and moves the read and compare up between them, as the original.
static void ChainBoard_Place(P<ChainBoard> self, s32 id, Byte1 kind, u8 slot, s32 a, s32 b) {
    if (self->mode == 2) {
        P<SlotNode> node = call_this(0x00440750, self, id, kind.v, slot);
        if (node != 0) {
            SlotNode* n = node.n();
            n->a = a;
            n->id = id;
            n->b = b;
            if (n->slot != (u8)slot) {
                P<ChainSlot> old = ChainBoard_SlotAt(self, n->slot);
                P<SlotNode> cur = old->head;
                P<SlotNode> prev = (P<SlotNode>)0u;
                if (cur != 0) {
                    do {
                        if (cur->id == id && cur->kind == kind.v) break;
                        prev = cur;
                        cur = cur->next;
                    } while (cur != 0);
                    if (cur != 0) {
                        if (prev != 0) {
                            prev->next = n->next;
                            n->next = (P<SlotNode>)0u;
                        } else {
                            old->head = n->next;
                        }
                    }
                }
                n->slot = slot;
                P<ChainSlot> now = ChainBoard_SlotAt(self, (u8)slot);
                n->next = now->head;
                now->head = n;
            }
        } else {
            node = rt_call(0x00465ce0, 0x14u);
            P<ChainSlot> target = ChainBoard_SlotAt(self, (u8)slot);
            if (target != 0) {
                node->id = id;
                node->kind = kind.v;
                node->a = a;
                node->slot = slot;
                node->b = b;
                node->next = target->head;
                target->head = node;
            }
        }
    }
}
DECOMP_THISCALL(0x00440610, ChainBoard_Place);

// 00440750: looks for the record with value `a` and byte `b` (record: value at +0,
// byte at +0Ch, next at +10h) in the list at +38h of the slot (4Ch bytes each from
// +518h) of player `c` (low byte), then of player `b`, then of the other slots; returns
// it, or 0.
static P<u32> Obj_FindRecord(P<u8> self, s32 a, u8 b, u8 c) {
    s32 first = (s32)(c & 0xff);
    P<u8> slot;
    if (first >= 0) slot = self + first * 0x4c + 0x518;
    else slot = 0u;
    if (slot != 0) {
        for (P<u32> r = *P<u32>(slot + 0x38); r != 0; r = r[4]) {
            if (r[0] == a && *P<u8>((u32)r + 12) == b) return r;
        }
    }
    s32 second = (s32)b & 0xff;
    if (second >= 0) slot = self + second * 0x4c + 0x518;
    else slot = 0u;
    if (slot != 0) {
        for (P<u32> r = *P<u32>(slot + 0x38); r != 0; r = r[4]) {
            if (r[0] == a && *P<u8>((u32)r + 12) == b) return r;
        }
    }
    for (s32 i = 0; i < 9; i++) {
        if (i != second && i != first) {
            if (i >= 0) slot = self + i * 0x4c + 0x518; else slot = 0u;
            P<u32> r = *P<u32>(slot + 0x38);
            for (; r != 0; r = r[4]) {
                if (r[0] == a && *P<u8>((u32)r + 12) == b) return r;
            }
        }
    }
    return 0;
}
DECOMP_THISCALL(0x00440750, Obj_FindRecord);

// 00440820: when the mode at +800h changes, tells every item of the list at 004a9994
// whose record (+40h) has type C5Ch, C5Eh or C60h (virtual slot 1Ch) the new mode: 1, 2
// or 3 as given, 0 for anything else.
static void Obj_SetMode(P<u8> self, s32 mode) {
    if (*P<s32>(self + 0x800) != mode) {
        u32 i = 0;
        if (G<u32>(0x004a99a0) > 0u) {
            do {
                P<u32> item = call_virtual(0x004a9994u, 0x20, i);
                s32 type = *P<s32>(*P<u32>((u32)item + 0x40) + 4);
                if (type == 0xc5c || type == 0xc5e || type == 0xc60) {
                    switch (mode) {
                    case 1: call_virtual(item, 0x1c, 1u); break;
                    case 2: call_virtual(item, 0x1c, 2u); break;
                    case 3: call_virtual(item, 0x1c, 3u); break;
                    default: call_virtual(item, 0x1c, 0u);
                    }
                }
                i++;
            } while (i < G<u32>(0x004a99a0));
        }
        *P<s32>(self + 0x800) = mode;
    }
}
DECOMP_THISCALL(0x00440820, Obj_SetMode);
#pragma pack(1)
struct ItemGroup { u8 _0[0xc]; u16 count; u8 _e[6]; u32 items[1]; };
struct PageObj { u8 _0[0x800]; s32 mode; };
#pragma pack()

// 004408b0: after a change in the group of items (count word at +0Ch, item pointers from +14h):
// items whose 0040D750 result is named like the current player (004AA4A8 +6; the name at +10h of
// the result) are handed to 00444D00 of 004FD3B0 and cleared (0040D770); then, when no item has a
// 0040D750 result, the items of kind 1871h are switched to 1870h (slot 3Ch) and refreshed (slot 20h
// with the item's +54h), else those of kind 1870h to 1871h; at the end the page mode (+800h) 1 goes
// to 00440820 with 3, mode 0 with 2, when some name matched.
static void Group_Sync(P<PageObj> self, P<ItemGroup> group) {
    u32 i;
    bool matched = false;
    for (i = 1; i <= group->count; i++) {
        if (call_this(0x0040d750, group->items[i - 1]) != 0) {
            u32 other = G<u32>(0x004aa4a8) + 6;
            u32 mine = call_this(0x0040d750, group->items[i - 1]) + 0x10;
            s32 same = str_cmp(mine, other);
            if (same == 0) {
                call_this(0x00444d00, G<u32>(0x004fd3b0), call_this(0x0040d750, group->items[i - 1]), 1u, same);
                matched = true;
                call_this(0x0040d770, group->items[i - 1], 0u);
            }
        }
    }
    bool any = false;
    for (i = 1; i <= group->count; i++) {
        if (call_this(0x0040d750, group->items[i - 1]) != 0) {
            any = true;
            break;
        }
    }
    if (!any) {
        for (i = 1; i <= group->count; i++) {
            if (call_this(0x0040e0d0, group->items[i - 1]) == 0x1871) {
                u32 o = group->items[i - 1];
                u32 v = *P<u32>(o + 0x54);
                call_virtual(o, 0x3c, 0x1870u, -1);
                call_virtual(group->items[i - 1], 0x20, v, 1u);
            }
        }
    } else {
        for (i = 1; i <= group->count; i++) {
            if (call_this(0x0040e0d0, group->items[i - 1]) == 0x1870) {
                u32 o = group->items[i - 1];
                u32 v = *P<u32>(o + 0x54);
                call_virtual(o, 0x3c, 0x1871u, -1);
                call_virtual(group->items[i - 1], 0x20, v, 1u);
            }
        }
    }
    if (matched) {
        if (self->mode == 1) {
            call_this(0x00440820, self, 3u);
            return;
        }
        if (self->mode == 0) call_this(0x00440820, self, 2u);
    }
}
DECOMP_THISCALL(0x004408b0, Group_Sync);

// 00440a50: runs 004408b0, then 00440a80 unless the value at +4 of arg is 1;
// stores arg at +7E4h.
static void Obj_SetCurrent(P<u8> self, P<u32> arg) {
    call_this(0x004408b0, self, arg);
    if (arg[1] != 1) call_this(0x00440a80, self, arg);
    *P<u32>(self + 0x7e4) = arg;
}
DECOMP_THISCALL(0x00440a50, Obj_SetCurrent);

struct ItemKindC6 {
    u32 pad0;
    u32 id;  // +4
};
struct ItemObjC6 {
    u32 vt;
    u8 pad4[0x40 - 4];
    P<ItemKindC6> rec;  // +40h
    u8 pad44[0x54 - 0x44];
    s32 f54;  // +54h
    u8 pad58[0x64 - 0x58];
    s32 f64;  // +64h
    u8 pad68[0x42c - 0x68];
    s32 f42c;  // +42Ch
};
struct ItemGroupC6 {
    u8 pad0[0xc];
    u16 n;  // +0Ch
    u8 pad0e[2];
    P<ItemObjC6> items[0x100];  // +10h (the entries are numbered from 1)
};
struct QueueNodeC6 {
    u8 pad0[0x504];
    P<QueueNodeC6> next;  // +504h
};
struct ScreenF800C6 {
    u8 pad0[0x800];
    s32 mode;  // +800h
};

static inline s32 KindOfC6(P<ItemObjC6> o) { return o->rec == 0u ? -1 : (s32)o->rec->id; }

static inline s32 KindOfV(P<ItemObjC6> o) {
#ifdef __clang__
    u32 r = *P<u32>((u32)o + 0x40);  // the Mac port: the same read from game memory
#else
    u32 r = *(volatile u32 *)((u32)o + 0x40);  // a volatile read stops the reuse of +40h
#endif
    return r == 0 ? -1 : (s32)P<ItemKindC6>(r)->id;
}

// 00440a80: for a group of items: when the manager's check (00443670) passes and at least one
// item is not ready (0040D750 is 0) and some item has kind 1870h or 1871h, each queued entry
// of the manager (004446F0) is replayed: its block (00444C70) is put on the first free item
// (00442BF0, 0040D770), every item of kind 4 not yet 1871h is set to 1871h (slot 0Fh) and
// redone (slot 8); when the queue is used up and 00445170 says so, the screen goes to mode 2
// (when its mode is 3) or 0 (00440820).
static void Items_Replay(P<ScreenF800C6> self, P<ItemGroupC6> g) {
    s16 cnt = 0;
    bool found = false;
    if (call_this<s16>(0x00443670, G<u32>(0x004fd3b0)) != 0) {
        s16 idx = 1;
        s32 i = idx;
        if (i <= g->n) {
            do {
                if (call_this<s32>(0x0040d750, g->items[i]) == 0) cnt++;
                P<ItemObjC6> it = g->items[i];
                if (KindOfC6(it) == 0x1870 || KindOfV(it) == 0x1871) found = true;
                idx++;
                i = idx;
            } while (i <= g->n);
        }
        if (cnt != 0 && found) {
            u32 blk;
            P<QueueNodeC6> node = call_this(0x004446f0, G<u32>(0x004fd3b0), 2u, 0u);
            while (node != 0u && cnt > 0) {
                blk = call_this(0x00444c70, G<u32>(0x004fd3b0), node);
                call_this(0x00444fb0, G<u32>(0x004fd3b0), node);
                s16 j = 1;  // the first free item (the test written in the loop condition)
                while (call_this<s32>(0x0040d750, g->items[j]) != 0) j++;
                call_this(0x00442bf0, blk, 1u, -1);
                call_this(0x0040d770, g->items[j], blk);
                if (blk != 0) call_virtual(blk, 0, 1u);
                u32 k = 0;
                P<ItemObjC6> *p = &g->items[0];
                do {
                    P<ItemObjC6> it = *p;
                    if (it->f42c == 4 && it->f64 != 0x1871) {
                        s32 s = it->f54;
                        call_virtual(it, 0x3c, 0x1871u, -1);
                        call_virtual(*p, 0x20, s, 1u);
                    }
                    k++;
                    p++;
                } while (k <= g->n);
                cnt--;
                P<QueueNodeC6> done = node;
                node = done->next;
                rt_call(0x00465cd0, done);
            }
            if (call_this<s16>(0x00445170, G<u32>(0x004fd3b0)) == 0) {
                if (self->mode == 3) {
                    call_this(0x00440820, self, 2u);
                    return;
                }
                call_this(0x00440820, self, 0u);
            }
        }
    }
}
DECOMP_THISCALL(0x00440a80, Items_Replay);
