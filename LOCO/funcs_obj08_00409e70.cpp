// obj08_00409e70: object 8 of the game code, functions 00409e70..0040b4c0; where it starts: likely (config/files.tsv)
#include "decomp/decomp.h"

// 00409e70 NameList_Load. The forms it needs: the
// `this` marker of a destructor's funclet with only `owner` plain (a whole-function DECOMP_PLAIN rewrote the marker), the next link
// stored back through self, the byte count as its own local, `(u8)` on the stream state test, and `i`
// declared at the top (the base/index order of `[buf + i]` follows the locals' declaration order).
static inline bool NL_Archive_IsOpen() { return G<u32>(0x00485600) != 0; }

// The state of a stream (its ios, the virtual base: offset at [vbtable + 4], state at +8).
static inline u32 NL_Stream_State(u32 f) { return *P<u32>(*P<u32>(*P<u32>(f) + 4) + f + 8); }

// 00409e70: reloads the name list at +ECh from "<dir 004A99C8>..." (format 0047E33C), from
// the open archive (0045cd00, reader 00464490) or from disk (ifstream 00463970): frees the
// old entries (12 bytes: next, -, text), reads up to 2000h bytes, and makes an entry with
// a 100h-byte copy of each line of 5 or more characters. A missing stream or memory
// throws a message, which the catch drops. With `reset`, clears +F4h and calls 0040aa20.
struct NameNode {  // an entry: next, -, its text (100h bytes)
    u32 next;
    u32 pad4;
    u32 text;
};
struct NameOwner {
    u8 pad0[0xec];
    u32 names;  // +ECh, a NameNode
    u32 padf0;
    u32 selected;  // +F4h
};
// DECOMP_PLAIN owner
static void NameList_Load(P<NameOwner> self, u8 reset) {
    /*@this:P<NameOwner>:self*/
    u32 i;
    u32 next;
    P<NameOwner> owner = self;  // a second name for self: the next links are read through it
    u32 buf = 0;
    u32 stream = 0;
    u32 entry = 0;
    StackVar<u32> size;
    StackBuf path(0x504);
    *P<u32>(size.a) = 0;
    while (self->names != 0) {
        next = P<NameNode>(owner->names)->next;
        if (P<NameNode>(self->names)->text != 0) rt_call(0x00465cd0, P<NameNode>(self->names)->text);
        rt_call(0x00465cd0, self->names);
        self->names = next;
    }
    call_import(0x00477370, path.a, 0x0047e33cu, 0x004a99c8u);
    if (NL_Archive_IsOpen()) {
        entry = call_this(0x0045cd00, 0x00485600u, path.a + str_len(0x004a99c8u), size.a);
        if (entry != 0) stream = new_object(0x5c, 0x00464490, entry, *P<u32>(size.a), 1u);
    }
    if (stream == 0) stream = new_object(0x5c, 0x00463970, path.a, 0xa0u, G<u32>(0x00479190), 1u);
    try {
        if (stream == 0) throw str_ptr(0x0047e31c);
        if ((u8)NL_Stream_State(stream) & 5) throw str_ptr(0x0047e30c);
        buf = rt_call(0x00465ce0, 0x2000u);
        if (buf == 0) throw str_ptr(0x0047e2f0);
        mem_set(buf, 0, 0x2000);
        call_this(0x00463810, stream, buf, 0x2000u);
        u32 count = *P<u32>(stream + 8);
        u32 start = 0;
        for (i = 0; i < count; i++) {
            u8 c = *P<u8>(buf + i);
            if (c == '\n') {
                start = i + 1;
                continue;
            }
            if ((c == '\r' || c == 0) && i - start >= 5) {
                *P<u8>(buf + i) = 0;
                u32 e = rt_call(0x00465ce0, 0xcu);
                *P<u32>(e) = self->names;
                self->names = e;
                P<NameNode>(self->names)->text = rt_call(0x00465ce0, 0x100u);
                str_copy(P<NameNode>(self->names)->text, buf + start);
                start = i + 1;
            }
        }
    } catch (char* message) {
    }
    if (entry != 0) rt_call(0x00466c70, entry);
    if (stream != 0) call_virtual(stream + *P<u32>(*P<u32>(stream) + 4), 0, 1u);
    if (buf != 0) rt_call(0x00465cd0, buf);
    if (reset) {
        self->selected = 0;
        call_this(0x0040aa20, self, 0u);
    }
}
DECOMP_THISCALL(0x00409e70, NameList_Load);

struct ScreenMsg {  // a 1Ch-byte message
    u32 type;
    u32 pad4;
    u32 a;  // +8
    u32 padc[3];
    u32 next;  // +18h
};
// A message as new builds it: +8 and next (+18h) cleared.
static P<ScreenMsg> ScreenMsg_Construct(P<ScreenMsg> self) {
    self->a = 0;
    self->next = 0;
    return self;
}
struct ScreenListNode {
    u32 next;  // +0
    u32 pad4;
    u32 data;  // +8: an owned block
};
struct ListScreen {
    u8 pad0[8];
    u32 window;  // +8
    u8 padc[0xf0 - 0xc];
    P<ScreenListNode> list;  // +F0h: -1 for none
    u8 padf4[0x10c - 0xf4];
    u8 closed;  // +10Ch
};
// 0040a150: once per screen (flag at +10Ch): resets the game object at 4FD3AC (+4 cleared,
// 0043EFA0, 0043F070, 0043F030), empties the list at +F0h (each node and its block), then posts a
// new message (kind 2, window at +8) to the queue at 4FD3A4 and sets the flag.
// DECOMP_PLAIN
static void ListScreen_PostClose(P<ListScreen> self) {
    P<ListScreen> holder;
    u32 next;
    P<ListScreen> screen = self;
    if (self->closed == 0) {
        *P<u8>(G<u32>(0x004fd3ac) + 4) = 0;  // the game object's active flag, written raw (rule r1: one temporary)
        call_this(0x0043efa0, G<u32>(0x004fd3ac));
        call_this(0x0043f070, G<u32>(0x004fd3ac));
        call_this(0x0043f030, G<u32>(0x004fd3ac));
        if ((s32)(u32)self->list == -1) self->list = 0u;
        holder = self;
        while (holder->list != 0) {
            next = self->list->next;
            if (screen->list->data != 0) rt_call(0x00465cd0, screen->list->data);
            rt_call(0x00465cd0, self->list);
            holder->list = next;
        }
        P<ScreenMsg> msg = new_object(0x1c, ScreenMsg_Construct);
        msg->type = 2;
        msg->a = self->window;
        call_this(0x004393d0, G<u32>(0x004fd3a4), msg);
        self->closed = 1;
    }
}
DECOMP_THISCALL(0x0040a150, ListScreen_PostClose);

// 0040a220: calls virtual slot 10h (0,0,0,0,1), then 0043efa0 / 0043d2b0(3) on the object at 4FD3AC, 004208f0(7) on the one at 4FD378, clears the byte at 114h.
static void Obj_Reset(P<u8> self) {
    call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
    call_this(0x0043efa0, G<u32>(0x004fd3ac));
    call_this(0x0043d2b0, G<u32>(0x004fd3ac), 3u);
    call_this(0x004208f0, G<u32>(0x004fd378), 7u);
    self[0x114] = 0;
}
DECOMP_THISCALL(0x0040a220, Obj_Reset);

// 0040a260: refreshes the screen: resets the object at 4FD3AC; when the flag at +8 of the one at 4FD3A8 is clear, runs 0040a150, clears the byte at +4 of the 4FD3AC object, 004094b0 with the value at F0h, fetches string 6Fh into the buffer at 120h (128 bytes) and runs 00409770; otherwise more steps on the 4FD3AC object and 00409e70(1); then 00409980 and 00426b90.
static void Screen_Refresh(P<u8> self) {
    call_this(0x0043efa0, G<u32>(0x004fd3ac));
    if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) {
        call_this(0x0043efa0, G<u32>(0x004fd3ac));
        call_this(0x0043f070, G<u32>(0x004fd3ac));
        call_this(0x0043f030, G<u32>(0x004fd3ac));
        call_this(0x00409e70, self, 1u);
    } else {
        call_this(0x0040a150, self);
        *P<u8>(G<u32>(0x004fd3ac) + 4) = 0;
        call_this(0x004094b0, self, *P<u32>(self + 0xf0));
        call_this(0x00447330, 0x004855e8u, 0x6fu, self + 0x120, 0x80u);
        call_this(0x00409770, self);
    }
    call_this(0x00409980, self);
    call_this(0x00426b90, self, *P<u32>(self + 8), 0u, 0u, 0u);
}
DECOMP_THISCALL(0x0040a260, Screen_Refresh);

// 0040a300: when the byte at 1B8h is set: (if the flag at +8 of the object at 4FD3A8 is set, set the byte at +4 of the one at 4FD3AC and run 00409360), then 00409980, 00426b90 and 0040ac50(0).
static void Obj_Refresh(P<u8> self) {
    if (self[0x1b8] != 0) {
        if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) {
            *P<u8>(G<u32>(0x004fd3ac) + 4) = 1;
            call_this(0x00409360, self);
        }
        call_this(0x00409980, self);
        call_this(0x00426b90, self, *P<u32>(self + 8), 0u, 0u, 0u);
        call_this(0x0040ac50, self, 0u);
    }
}
DECOMP_THISCALL(0x0040a300, Obj_Refresh);

struct EntryScreen {
    u8 pad000[0x8];
    u32 hwnd;  // 8
    u8 pad00c[0xe4];
    u32 entries;  // F0
    s32 selected;  // F4
    u32 selected_value;  // F8
    u8 pad0fc[0x10];
    u8 busy;  // 10C
    u8 pad10d[0xb];
    u32 timer50;  // 118
    u32 timer52;  // 11C
    u8 pad120[0x90];
    u32 phase;  // 1B0
};
// 0040a350: restarts: clears the byte at 10Ch; with the flag at +8 of the object at 4FD3A8 set it resets the object at 4FD3AC (0043d130(0)) and runs 00409e70(1), else 0040aaf0 with the value at F4h plus 1; then virtual slot 20h(0) and two timers (ids 50h and 52h, 50 and 75 ms) stored at 118h / 11Ch; state at 1B0h = 2.
static void Obj_Restart(P<EntryScreen> self) {
    self->busy = 0;
    if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) {
        call_this(0x0043d130, G<u32>(0x004fd3ac), 0u);
        call_this(0x00409e70, self, 1u);
    } else {
        call_this(0x0040aaf0, self, self->selected + 1);
    }
    call_virtual(self, 0x20, 0u);
    self->timer50 = call_import(0x00477300, self->hwnd, 0x50u, 0x32u, 0u);
    self->timer52 = call_import(0x00477300, self->hwnd, 0x52u, 0x4bu, 0u);
    self->phase = 2;
}
DECOMP_THISCALL(0x0040a350, Obj_Restart);

// 0040a3d0: frees the linked list at F0h (each node: next at +0, an owned block at +8), then either
// (list == 0) marks it "none" (-1) and, when E8h is set, runs 0040a150, or installs the new list,
// selects entry 0 (0040aaf0) and, when 1B8h is set, runs 004094b0 and redraws.
struct ScreenNode {  // a node of the screen's list: next, -, an owned block
    u32 next;
    u32 pad_4;
    u32 data;
};
struct Screen {
    u8 pad_0[8];
    u32 window;  // +8
    u8 pad_c[0xe8 - 0xc];
    u8 active;  // +E8h
    u8 pad_e9[0xf0 - 0xe9];
    P<ScreenNode> list;  // +F0h
    u8 pad_f4[0x10c - 0xf4];
    u8 f10c;  // +10Ch
    u8 pad_10d[0x1b8 - 0x10d];
    u8 shown;  // +1B8h
};
// DECOMP_PLAIN
static void Screen_SetList(P<Screen> self, P<ScreenNode> list) {
    P<Screen> holder;  // third name for self: the loop test, the store, the tail
    u32 next;
    P<Screen> screen = self;  // a second name for self: the node's block is read through it
    self->f10c = 0;
    if ((s32)(u32)self->list == -1) self->list = 0u;
    holder = self;
    while (holder->list != 0) {
        next = self->list->next;
        rt_call(0x00465cd0, screen->list->data != 0 ? (rt_call(0x00465cd0, screen->list->data), (u32)self->list)
                                                    : (u32)holder->list);
        holder->list = next;
    }
    if (list == 0) {
        self->list = 0xffffffffu;
        if (self->active != 0) call_this(0x0040a150, self);
    } else {
        self->list = list;
        call_this(0x0040aaf0, holder, 0u);
        if (holder->shown != 0) {
            call_this(0x004094b0, holder, holder->list);
            call_this(0x00426b90, holder, holder->window, 0u, 0u, 0u);
        }
    }
}
DECOMP_THISCALL(0x0040a3d0, Screen_SetList);

// 0040a4a0: stores the value at 110h; when the flag at +8 of the object at 4FD3A8 is clear and the byte at 1B8h is set, runs 00409360 and 00426b90.
static void Obj_SetValueRedraw(P<u8> self, u32 v) {
    *P<u32>(self + 0x110) = v;
    if (*P<u8>(G<u32>(0x004fd3a8) + 8) == 0 && self[0x1b8] != 0) {
        call_this(0x00409360, self);
        call_this(0x00426b90, self, *P<u32>(self + 8), 0u, 0u, 0u);
    }
}
DECOMP_THISCALL(0x0040a4a0, Obj_SetValueRedraw);

static const u32 PtInRect = 0x0047734c;  // import table slots
static const u32 Sleep = 0x004770c4;

struct GameState {  // the object at 4FD3ACh: the flags this file reads
    u8 pad0[4];
    u8 running;  // +4
    u8 pad1[0x7c8 - 5];
    u8 ready;  // +7C8h
};
struct NetState {  // the object at 4FD3A8h
    u8 pad0[8];
    u8 online;  // +8
};
struct LoadScreen {  // the save/load screen's fields used by its click handler
    u8 pad0[0x3c];
    u8 busy;  // +3Ch
    u8 pad1[0xec - 0x3d];
    u32 net_list;  // +ECh
    u32 list;  // +F0h
    s32 selected;  // +F4h
    u8 pad2[0x100 - 0xf8];
    s32 row_height;  // +100h
    s32 row_count;  // +104h
    u8 pad3[0x114 - 0x108];
    u8 open;  // +114h
    u8 pad4[0x1b8 - 0x115];
    u8 shown;  // +1B8h
    u8 pad5[0x1dc - 0x1b9];
    Rect rows;  // +1DCh
    Rect scroll;  // +1ECh
    u8 pad6[0x20c - 0x1fc];
    Rect logo;  // +20Ch
    u8 pad7[0x220 - 0x21c];
    u32 btn_ok;  // +220h
    u32 btn_cancel;  // +224h
    u32 btn_delete;  // +228h
    u32 btn_back;  // +22Ch
};

// 0040a4e0: mouse click on the load screen (lParam: x low, y high): the four buttons (+220h..+22Ch,
// each with its rectangle at +4) play sound 5015h, show pressed for 150 ms and act; the logo rectangle
// (+20Ch) plays a random sound; the list rows (+1DCh) select a row; the scroll area (+1ECh) scrolls.
static u32 LoadScreen_Click(P<LoadScreen> self, u32 msg, u32 wparam, u32 unused, u32 lparam) {
    if (self->busy == 0 && self->shown != 0) {
        u32 x = lparam & 0xffff;
        u32 y = lparam >> 16;
        if (call_import(PtInRect, self->btn_ok + 4, x, y) != 0 && P<GameState>(G<u32>(0x004fd3ac))->ready != 0 &&
            P<GameState>(G<u32>(0x004fd3ac))->running != 0) {
            call_this(0x00447930, 0x004855e8u, 0x5015u);
            call_this(0x00454c30, self->btn_ok, 1u, 0u);
            call_this(0x00426b70, self, *P<Rect>(self->btn_ok + 4));
            call_import(Sleep, 0x96u);
            call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
            call_this(0x0043d2b0, G<u32>(0x004fd3ac), 2u);
            if (P<NetState>(G<u32>(0x004fd3a8))->online != 0) {
                if (P<GameState>(G<u32>(0x004fd3ac))->ready == 0) {
                    call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
                    call_this(0x0043efa0, G<u32>(0x004fd3ac));
                    call_this(0x0043d2b0, G<u32>(0x004fd3ac), 3u);
                    call_this(0x004208f0, G<P<u8>>(0x004fd378), 7u);  // STAND-IN: 4FD378h read under another type (its own g_ name) keeps this tail apart from the +224h one (no cross-jump, as the original)
                    self->open = 0;
                    return 0;
                }
            } else {
                if (P<GameState>(G<u32>(0x004fd3ac))->ready == 0) {
                    call_this(0x0040a220, self);
                    return 0;
                }
                if (P<GameState>(G<u32>(0x004fd3ac))->running == 0) return 0;
            }
            call_this(0x004208f0, G<u32>(0x004fd378), 6u);
            return 0;
        }
        if (call_import(PtInRect, self->btn_cancel + 4, x, y) != 0) {
            call_this(0x00447930, 0x004855e8u, 0x5015u);
            call_this(0x00454c30, self->btn_cancel, 1u, 0u);
            call_this(0x00426b70, self, *P<Rect>(self->btn_cancel + 4));
            call_import(Sleep, 0x96u);
            call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
            call_this(0x0043efa0, G<u32>(0x004fd3ac));
            call_this(0x0043d2b0, G<u32>(0x004fd3ac), 3u);
            call_this(0x004208f0, G<u32>(0x004fd378), 7u);
            self->open = 0;
            return 0;
        }
        if (call_import(PtInRect, self->btn_delete + 4, x, y) != 0) {
            call_this(0x00447930, 0x004855e8u, 0x5015u);
            call_this(0x00454c30, self->btn_delete, 1u, 0u);
            call_this(0x00426b70, self, *P<Rect>(self->btn_delete + 4));
            call_import(Sleep, 0x96u);
            if (P<NetState>(G<u32>(0x004fd3a8))->online != 0) {
                call_this(0x0043efa0, G<u32>(0x004fd3ac));
                call_this(0x0043f070, G<u32>(0x004fd3ac));
                call_this(0x0043f030, G<u32>(0x004fd3ac));
                call_this(0x00409e70, self, (u8)1);
            } else {
                call_this(0x0040a150, self);
                P<GameState>(G<u32>(0x004fd3ac))->running = 0;
                call_this(0x004094b0, self, self->list);
                call_this(0x00447330, 0x004855e8u, 0x6fu, self.a + 0x120, 0x80u);
                call_this(0x00409770, self);
            }
            call_this(0x00409980, self);
            call_this(0x00426b90, self, *P<u32>(self.a + 8), 0u, (u8)0, 0u);
            call_this(0x00454c30, self->btn_delete, 0u, 0u);
            call_this(0x00426b90, self, *P<u32>(self.a + 8), 0u, (u8)0, 0u);
            return 0;
        }
        if (call_import(PtInRect, P<Rect>(&self->logo), x, y) != 0) {
            s32 sound = call_fn<s32>(0x00466150) / 0x1999 + 0x50f3;
            call_this(0x004479d0, 0x004855e8u, sound, x, y, 4u);
            return 0;
        }
        if (call_import(PtInRect, self->btn_back + 4, x, y) != 0) {
            call_this(0x00447930, 0x004855e8u, 0x5015u);
            call_this(0x00454c30, self->btn_back, 1u, 0u);
            call_this(0x00426b70, self, *P<Rect>(self->btn_back + 4));
            call_import(Sleep, 0x96u);
            call_this(0x0043efa0, G<u32>(0x004fd3ac));
            call_this(0x0043d2b0, G<u32>(0x004fd3ac), 3u);
            call_this(0x004208f0, G<u32>(0x004fd378), 2u);
            return 0;
        }
        if (call_import(PtInRect, P<Rect>(&self->rows), x, y) != 0) {
            s32 row = (s32)(y - self->rows.top - 0xc) / self->row_height;
            if (row != self->selected && row < self->row_count) {
                call_this(0x00447930, 0x004855e8u, 0x5015u);
                if (P<NetState>(G<u32>(0x004fd3a8))->online == 0) {
                    call_this(0x0040aaf0, self, row);
                } else if (P<GameState>(G<u32>(0x004fd3ac))->ready != 0) {
                    self->selected = row;
                    call_this(0x0040aa20, self, row);
                }
                if (P<NetState>(G<u32>(0x004fd3a8))->online != 0) call_this(0x004094b0, self, self->net_list);
                else call_this(0x004094b0, self, self->list);
                call_this(0x00409980, self);
                call_this(0x00426b90, self, *P<u32>(self.a + 8), 0u, 0u, 0u);  // 0u, not (u8)0: no cross-jump with the +228h tail
                return 0;
            }
        } else if (call_import(PtInRect, P<Rect>(&self->scroll), x, y) != 0 && P<GameState>(G<u32>(0x004fd3ac))->running != 0 &&
                   P<GameState>(G<u32>(0x004fd3ac))->ready != 0) {
            call_this(0x00447930, 0x004855e8u, 0x5015u);
            call_this(0x0040aba0, self, x, y);
        }
    }
    return 0;
}
DECOMP_THISCALL(0x0040a4e0, LoadScreen_Click);

// DECOMP_BYVAL Pos16: the two 16-bit values the original passes as one 4-byte struct
struct Pos16 {
    s16 x, y;
#ifdef __clang__
    operator u32() const { return (u16)x | (u32)(u16)y << 16; }
#endif
};
struct NameScreen {
    u8 pad000[0x8];
    u32 hwnd;  // 8
    u8 pad00c[0xe0];
    u32 entries;  // EC
    u8 pad0f0[0x4];
    s32 selected;  // F4
    u8 pad0f8[0x4];
    u32 name;  // FC
    u8 pad100[0x10];
    u32 x110;  // 110
    u8 pad114[0xa4];
    u8 redraw;  // 1B8
};
// 0040aa20: selects the entry at index F4h of the list at ECh: stores its name (+8) at FCh, hands it to the object at 4FD3AC (0043d820, 0043fe30 with the two 16-bit globals at 4AAD46 / 4AAD48 packed in one value), clears 110h and redraws when 1B8h is set. The argument is unused.
static void Screen_ShowNamedEntry(P<NameScreen> self, u32) {
    P<u32> p = self->entries;
    call_this(0x0043efa0, G<u32>(0x004fd3ac));
    for (s32 n = self->selected; n != 0; n--) p = *p;
    if (p != 0) {
        u32 name = p[2];
        self->name = name;
        call_this(0x0043d820, G<u32>(0x004fd3ac), name);
        StackBuf packed(4);
        P<Pos16> pair(packed.a);
        pair->x = G<s16>(0x004aad46);
        pair->y = G<s16>(0x004aad48);
        call_this(0x0043fe30, G<u32>(0x004fd3ac), 0xffffffffu, 0u, G<u32>(0x004aa4a8) + 6, *P<Pos16>(packed.a));
        self->x110 = 0;
        call_this(0x0043f070, G<u32>(0x004fd3ac));
        call_this(0x0043f030, G<u32>(0x004fd3ac));
        call_this(0x0043f000, G<u32>(0x004fd3ac));
        if (self->redraw != 0) {
            call_this(0x00409980, self);
            call_this(0x00409360, self);
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        }
    }
}
DECOMP_THISCALL(0x0040aa20, Screen_ShowNamedEntry);

// 0040aaf0: selects entry n of the linked list at F0h (when the flag at +8 of the object at 4FD3A8 is clear): if reachable, stores n at F4h and the entry's value (+8) at F8h and redraws; otherwise clears F4h and runs 0040a150.
static void Screen_SelectEntry(P<EntryScreen> self, s32 n) {
    P<u32> p = self->entries;
    s32 walked = 0;
    if (*P<u8>(G<u32>(0x004fd3a8) + 8) == 0) {
        if (p != 0) {
            for (walked = 0; walked != n; walked++) p = *p;
        }
        if (walked == n && p != 0) {
            self->selected = n;
            self->selected_value = p[2];
            call_this(0x0043efa0, G<u32>(0x004fd3ac));
            call_this(0x00409360, self);
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
            call_this(0x0043f070, G<u32>(0x004fd3ac));
            call_this(0x0043f030, G<u32>(0x004fd3ac));
            call_this(0x0043f000, G<u32>(0x004fd3ac));
            return;
        }
        self->selected = 0;
        call_this(0x0040a150, self);
    }
}
DECOMP_THISCALL(0x0040aaf0, Screen_SelectEntry);

struct GridTable {
    u8 pad0[0xc];
    s32 cols;  // +0Ch
    s32 rows;  // +10h
};
struct GridScreen {
    u8 pad0[8];
    u32 window;  // +8
    u8 padc[0x110 - 0xc];
    s32 current;  // +110h
    u8 pad114[0x1ec - 0x114];
    Rect grid;  // +1ECh: the 3x3 grid rectangle
};
// The cell of v in a span split in three (inline: the original computes each span's left first).
static inline s32 GridCell(s32 v, s32 lo, s32 hi) { return (v - lo) / ((hi - lo) / 3); }
// 0040aba0: a click at (x, y) in the 3x3 grid rectangle (+1ECh): works out the cell and, when it
// is inside the table at 4FD3AC (columns at +0Ch, rows at +10h) and not the current one (+110h),
// selects it (0040ac50) and redraws.
static void GridScreen_Click(P<GridScreen> self, s32 x, s32 y) {
    s32 col = GridCell(x, self->grid.left, self->grid.right) + 1;
    s32 row = GridCell(y, self->grid.top, self->grid.bottom) + 1;
    P<GridTable> t = G<u32>(0x004fd3ac);
    if (col <= t->cols && row <= t->rows) {
        s32 idx = (row - 1) * t->cols + col - 1;
        if (idx != self->current) {
            call_this(0x0040ac50, self, idx);
            call_this(0x00409360, self);
            call_this(0x00409980, self);
            call_this(0x00426b90, self, self->window, 0u, 0u, 0u);
        }
    }
}
DECOMP_THISCALL(0x0040aba0, GridScreen_Click);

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
struct HudNetState { u8 pad0[8]; u8 online; };  // 004FD3A8
struct ScoreBoard { u8 pad0[0x7c8]; u8 flag7c8; u8 pad7c9[0x7d4 - 0x7c9]; s32 slot; };  // 004FD3AC
struct PositionMsg {
    u16 kind;  // 3F0h
    u8 pad2[2];
    u32 value;  // +4
    u8 name[0x0e];  // +8
    s16 x;  // +16h
    s16 y;  // +18h
};
struct Hud { u8 pad0[0x110]; u32 pending; };

// 0040ac50: reports the player's position (the 16-bit globals 4AAD46 and 4AAD48) with the current
// name (004AA4A8 + 6) and `value`: online, through 0043FE30 on 004FD3AC (its slot at +7D4h when its
// flag at +7C8h is set, else -1), keeping the value at +110h; offline, as a kind 3F0h message
// wrapped in a kind 6 one queued on 004FD3A4.
static void Hud_ReportPosition(P<Hud> self, u32 value) {
    if (P<HudNetState>(G<u32>(0x004fd3a8))->online != 0) {
        StackBuf packed(4);
        P<Pos16> pos(packed.a);
        pos->x = G<s16>(0x004aad46);
        pos->y = G<s16>(0x004aad48);
        if (P<ScoreBoard>(G<u32>(0x004fd3ac))->flag7c8 != 0) {
            call_this(0x0043fe30, G<u32>(0x004fd3ac), P<ScoreBoard>(G<u32>(0x004fd3ac))->slot, value, G<u32>(0x004aa4a8) + 6, *P<Pos16>(packed.a));
        } else {
            call_this(0x0043fe30, G<u32>(0x004fd3ac), 0xffffffffu, value, G<u32>(0x004aa4a8) + 6, *P<Pos16>(packed.a));
        }
        self->pending = value;
        return;
    }
    P<PositionMsg> pm = rt_call(0x00465ce0, 0x1cu);
    pm->kind = 0x3f0;
    pm->value = value;
    str_copy(P<u8>(&pm->name[0]), G<u32>(0x004aa4a8) + 6);
    pm->x = G<s16>(0x004aad46);
    pm->y = G<s16>(0x004aad48);
    P<QueueMsg> m = new_object(0x1c, QueueMsg_Construct);
    m->type = 6;
    m->data = pm;
    m->size = 0x1c;
    m->c = *P<u32>(G<u32>(0x004fd3a4) + 0x10);
    m->d = 1;
    *P<u8>(G<u32>(0x004fd3ac) + 4) = 0;
    call_this(0x004393d0, G<u32>(0x004fd3a4), m);
}
DECOMP_THISCALL(0x0040ac50, Hud_ReportPosition);

// ---- More small ones ----

// True while the global mode at 4851F4 is 10.
static inline bool ModeIs10() { return G<u32>(0x004851f4) == 10; }

// 0040ada0: window message step: when the object at 4AA4A0 exists and the mode is not 10, resets the screen as 0040a220 does and returns 0; otherwise passes the message on to 00426a90.
static u32 Screen_MessageOrReset(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    if (G<u32>(0x004aa4a0) != 0 && !ModeIs10()) {
        call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
        call_this(0x0043efa0, G<u32>(0x004fd3ac));
        call_this(0x0043d2b0, G<u32>(0x004fd3ac), 3u);
        call_this(0x004208f0, G<u32>(0x004fd378), 7u);
        self[0x114] = 0;
        return 0;
    }
    return call_this(0x00426a90, self, a, b, c, d);
}
DECOMP_THISCALL(0x0040ada0, Screen_MessageOrReset);

static const u32 DefWindowProcA = 0x00477358;

// 0040ae20: key press on the load screen: Enter (0Dh) and Escape (1Bh) act like its first two buttons
// (+220h, +224h: pressed for 150 ms, then the same steps as LoadScreen_Click), Up / Down (26h / 28h) move the
// selected row with wrap-around; other keys go to DefWindowProc.
static u32 LoadScreen_Key(P<LoadScreen> self, u32 hwnd, u32 msg, u32 key, u32 lparam) {
    s32 sel;
    s32 count;
    if (self->shown == 0) return 0;
    switch (key) {
    case 0xd:
        if (P<GameState>(G<u32>(0x004fd3ac))->ready == 0) return 0;
        call_this(0x00454c30, self->btn_ok, 1u, 0u);
        call_this(0x00426b90, self, *P<u32>(self.a + 8), 0u, 0u, 0u);
        call_import(Sleep, 0x96u);
        call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
        call_this(0x0043d2b0, G<u32>(0x004fd3ac), 2u);
        if (P<NetState>(G<u32>(0x004fd3a8))->online != 0) {
            if (P<GameState>(G<u32>(0x004fd3ac))->ready == 0) {
                call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
                call_this(0x0043efa0, G<u32>(0x004fd3ac));
                call_this(0x0043d2b0, G<u32>(0x004fd3ac), 3u);
                call_this(0x004208f0, G<u32>(0x004fd378), 7u);
                self->open = 0;
                return 0;
            }
        } else {
            if (P<GameState>(G<u32>(0x004fd3ac))->ready == 0) {
                call_this(0x0040a220, self);
                return 0;
            }
            if (P<GameState>(G<u32>(0x004fd3ac))->running == 0) goto done;
        }
        call_this(0x004208f0, G<u32>(0x004fd378), 6u);
        return 0;
    case 0x1b:
        call_this(0x00454c30, self->btn_cancel, 1u, 0u);
        call_this(0x00426b90, self, *P<u32>(self.a + 8), 0u, 0u, 0u);
        call_import(Sleep, 0x96u);
        call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
        call_this(0x0043efa0, G<u32>(0x004fd3ac));
        call_this(0x0043d2b0, G<u32>(0x004fd3ac), 3u);
        call_this(0x004208f0, G<u32>(0x004fd378), 7u);
        self->open = 0;
    done:
        return 0;
    case 0x28:
        sel = self->selected + 1;
        count = self->row_count;
        if (sel < count) goto apply;
        sel = 0;
        goto check;
    case 0x26:
        sel = self->selected - 1;
        if (sel < 0) sel = self->row_count - 1;
        if (sel < 0) break;
        count = self->row_count;
    check:
        if (sel >= count) break;
    apply:
        if (P<NetState>(G<u32>(0x004fd3a8))->online == 0) {
            call_this(0x00447930, 0x004855e8u, 0x5015u);
            call_this(0x0040aaf0, self, sel);
        } else if (P<GameState>(G<u32>(0x004fd3ac))->ready != 0) {
            call_this(0x00447930, 0x004855e8u, 0x5015u);
            self->selected = sel;
            call_this(0x0040aa20, self, sel);
        }
        if (P<NetState>(G<u32>(0x004fd3a8))->online != 0) call_this(0x004094b0, self, self->net_list);
        else call_this(0x004094b0, self, self->list);
        call_this(0x00409980, self);
        call_this(0x00426b90, self, *P<u32>(self.a + 8), 0u, 0u, 0u);
        break;
    }
    return call_import(DefWindowProcA, hwnd, msg, key, lparam);
}
DECOMP_THISCALL(0x0040ae20, LoadScreen_Key);

struct HotObj {  // an object with its rectangle at +4
    u32 vt;
    Rect area;  // +4
};
struct HotBoard {  // the object at 4FD3AC
    u32 vt;
    u8 active;  // +4
    u8 pad5[0x7c8 - 5];
    u8 shown;  // +7C8h
};
struct HotScreen {
    u32 vt;
    u8 pad4[0x3c - 4];
    u8 locked;  // +3Ch
    u8 pad3d[0x60 - 0x3d];
    u32 idle_a;  // +60h
    u32 idle_b;  // +64h
    u32 over_a;  // +68h
    u32 over_b;  // +6Ch
    u8 pad70[0x1ec - 0x70];
    Rect hot;  // +1ECh
    u8 pad1fc[0x220 - 0x1fc];
    P<HotObj> objs[4];  // +220h
};

// 0040b0a0: mouse move over the screen: ignored while the byte at 3Ch is set; the cursor is "over" when it is
// inside one of the rectangles of the objects at 220h (only while the byte at +7C8h of the 4FD3AC object is
// set), 224h, 228h, 22Ch, or the rectangle at 1ECh while bytes +4 and +7C8h of that object are set. Asks for
// virtual slot 0Ch with the values at 68h/6Ch when over, 60h/64h when not. Returns 0.
static u32 HotScreen_MouseMove(P<HotScreen> self, u32, u32, u32, u32 pt) {
    if (self->locked != 0) return 0;
    u32 x = pt & 0xffff;
    u32 y = pt >> 16;
    if ((call_import(0x0047734c, P<Rect>(&self->objs[0]->area), x, y) != 0 && P<HotBoard>(G<u32>(0x004fd3ac))->shown != 0) ||
        call_import(0x0047734c, P<Rect>(&self->objs[1]->area), x, y) != 0 ||
        call_import(0x0047734c, P<Rect>(&self->objs[2]->area), x, y) != 0 ||
        call_import(0x0047734c, P<Rect>(&self->objs[3]->area), x, y) != 0 ||
        (call_import(0x0047734c, P<Rect>(&self->hot), x, y) != 0 && P<HotBoard>(G<u32>(0x004fd3ac))->active != 0 &&
         P<HotBoard>(G<u32>(0x004fd3ac))->shown != 0)) call_virtual(self, 0x0c, self->over_a, self->over_b, 0u, 1u);
    else call_virtual(self, 0x0c, self->idle_a, self->idle_b, 0u, 1u);
    return 0;
}
DECOMP_THISCALL(0x0040b0a0, HotScreen_MouseMove);
#pragma pack(1)
struct ScrollText {
    u32 vtbl;
    u32 _4;
    u32 hwnd;                 // +8
    u8 _c[0xd4 - 0xc];
    s32 x;                    // +D4
    s32 y;                    // +D8
    u8 _dc[0xf4 - 0xdc];
    s32 selected;             // +F4
    u8 _f8[0x100 - 0xf8];
    s32 line_height;          // +100
    s32 line_count;           // +104
    u32 lines;                // +108
    u8 _10c[0x114 - 0x10c];
    u8 scrolling;             // +114
    u8 _115[7];
    u32 timer;                // +11C
    char text[0x80];          // +120
    Rect text_rect;           // +1A0
    s32 dir;                  // +1B0: 0 left, 1 right, 2 up, 3 down
    u8 _1b4[0x1cc - 0x1b4];
    s32 board_x;              // +1CC
    s32 board_y;              // +1D0
    u8 _1d4[0x1dc - 0x1d4];
    Rect list_box;            // +1DC
    u8 _1ec[0x1fc - 0x1ec];
    Rect view;                // +1FC
    u8 _20c[0x21c - 0x20c];
    u8 has_backdrop;          // +21C
    u8 _21d[0x230 - 0x21d];
    u32 button;               // +230
    u32 _234;
    u32 board;                // +238
};
#pragma pack()

// 0040b180: timer messages of the scrolling caption (timers 50h and 52h while +114h is set; 52h is
// restarted at 50 ms): restores the backdrop under the view (0042b050), moves the text one pixel in
// its direction, draws it clipped to the view (left, top or bottom aligned when it sticks out),
// turns at the view's edges (00409770) and redraws the view (00426b70). Other messages go to
// 00422ea0. Returns 0.
static u32 ScrollText_OnTimer(P<ScrollText> self, u32 hwnd, u32 msg, u32 id, u32 lparam) {
    if (self->scrolling != 0 && id == 0x52) {
        call_import(0x004772f0, self->hwnd, self->timer);
        self->timer = call_import(0x00477300, self->hwnd, id, 0x32u, 0u);
    }
    if (self->scrolling == 0 || (id != 0x50 && id != 0x52))
        return call_this(0x00422ea0, self, hwnd, msg, id, lparam);
    StackBuf clip(0x10);
    StackBuf dst(0x10);
    StackBuf src(0x10);
    StackBuf area(0x10);
    *P<Rect>(area.a) = self->view;
    if (self->has_backdrop != 0) {
        call_import(0x00477354, dst.a, area.a);
        call_import(0x00477354, src.a, area.a);
        call_import(0x00477374, dst.a, self->x, self->y);
        call_import(0x00477374, src.a, self->board_x, self->board_y);
        call_this(0x0042b050, self->board, *P<Rect>(dst.a), G<u32>(0x004fd3c4), *P<Rect>(src.a), 1u);
    }
    u32 dc = call_this(0x00426b00, self, self->hwnd);
    switch (self->dir) {
    case 0: call_import(0x00477374, P<Rect>(&self->text_rect), -1, 0); break;
    case 1: call_import(0x00477374, P<Rect>(&self->text_rect), 1, 0); break;
    case 2: call_import(0x00477374, P<Rect>(&self->text_rect), 0, -1); break;
    default: call_import(0x00477374, P<Rect>(&self->text_rect), 0, 1); break;
    }
    call_import(0x0047726c, clip.a, P<Rect>(&self->text_rect), P<Rect>(&self->view));
    u32 font = call_import(0x0047703c, dc, G<u32>(0x004855fc));
    u32 mode = call_import(0x00477064, dc, 1u);
    u32 color = call_import(0x00477060, dc, 0x32c8fau);
    if (self->text_rect.left < self->view.left)
        call_import(0x00477348, dc, P<char>(self->text), -1, clip.a, 0x22u);
    else if (self->text_rect.top < self->view.top)
        call_import(0x00477348, dc, P<char>(self->text), -1, clip.a, 0x28u);
    else if (self->text_rect.bottom > self->view.bottom)
        call_import(0x00477348, dc, P<char>(self->text), -1, clip.a, 0x20u);
    else
        call_import(0x00477348, dc, P<char>(self->text), -1, clip.a, 0x20u);
    call_import(0x00477064, dc, mode);
    call_import(0x0047703c, dc, font);
    call_import(0x00477060, dc, color);
    call_this(0x00426b90, self, self->hwnd, dc, (u8)1, 0u);
    call_this(0x00454c30, self->button, 0u, 0u);
    if (self->text_rect.left >= self->view.right && self->dir == 1) {
        self->dir = 2;
        call_this(0x00409770, self);
    } else if (self->text_rect.bottom <= self->view.top && self->dir == 2) {
        self->dir = 0;
        call_this(0x00409770, self);
    } else if (self->text_rect.right <= self->view.left && self->dir == 0) {
        self->dir = 3;
        call_this(0x00409770, self);
    } else if (self->text_rect.top >= self->view.bottom && self->dir == 3) {
        self->dir = 1;
        call_this(0x00409770, self);
    }
    call_this(0x00426b70, self, *P<Rect>(&self->view));
    return 0;
}
DECOMP_THISCALL(0x0040b180, ScrollText_OnTimer);

// 0040b4c0: window message step: a system-menu command whose kind (command & FFF0) is F140h (the screen saver) first runs 00463670; the message is then passed to DefWindowProc, whose answer is returned.
static u32 SysCommandStep(u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    if (msg == 0x112 && (wparam & 0xfff0) == 0xf140) rt_call(0x00463670);
    return call_import(0x00477358, hwnd, msg, wparam, lparam);
}
DECOMP_STDCALL(0x0040b4c0, SysCommandStep);
