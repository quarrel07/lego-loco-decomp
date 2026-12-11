// obj43_00438890: object 43 of the game code, functions 00438890..004391a0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

struct Dialog {
    u32 vt;
    u8 pad4[0x118 - 4];
    u8 confirmed;  // +118h
    u8 pad119[3];
    u32 param;  // +11Ch
    u8 shown;  // +120h
    u8 pad121[3];
    u32 kind;  // +124h
};

// 00438890: after a click on the dialog's button: plays sound 5015h, then posts message 401h
// to the main window (004AA4A0 +8) with the button kind (kind 8 sends the confirmed flag, the
// other kinds below 14 send the stored param, only if confirmed), closes the dialog
// (virtual slot 4), and clears the shown flag; kinds of 14 and up do nothing but that.
static u32 Dialog_OnButton(P<Dialog> self, u32 msg, u32 wparam, u32 unused, u32 lparam) {
    self->confirmed = 0;
    call_this(0x00447930, 0x004855e8u, 0x5015u);
    switch (self->kind) {
    case 8:
        call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x401u, 8u, (u32)self->confirmed);
        call_virtual(self, 4);
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 9: case 10: case 11: case 12: case 13:
        if (self->confirmed != 0) {
            call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x401u, self->kind, self->param);
        }
        call_virtual(self, 4);
        break;
    default:
        break;
    }
    self->shown = 0;
    return 0;
}
DECOMP_THISCALL(0x00438890, Dialog_OnButton);

static const u32 DefWindowProcA = 0x00477358;   // import table slots
static const u32 OutputDebugStringA = 0x00477090;

struct Anim438 {
    u32 vtable;
    u32 pad4;
    u32 hwnd;           // +08h
    u8 pad0c[0x38 - 0x0c];
    u32 surface;        // +38h
    u8 pad3c[0x120 - 0x3c];
    u8 ready;           // +120h
    u8 pad121[0x12c - 0x121];
    s32 fl, ft, fr, fb; // +12Ch: the frame rectangle
    u8 pad13c[0x174 - 0x13c];
    u32 piece;          // +174h
    u8 pad178[0x1a0 - 0x178];
    u16 f1a0;
    u8 pad1a2[6];
    s32 start;          // +1A8h
    s32 cur;            // +1ACh
    s32 first;          // +1B0h
    s32 last;           // +1B4h
    u32 ticks;          // +1B8h
};


// 00438940: window messages of the frame animation: while it has a frame to show, steps it
// to the next one (wrapping from last to first) and draws the piece of the picture
// (0042b050; "Error drawing mb bitmap" if that fails); everything goes on to DefWindowProc.
// DECOMP_PLAIN
static u32 Anim438_Message(P<Anim438> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    if (self->ready == 0) return 0;
    if (hwnd == self->hwnd) {
        P<Anim438> b = self;
        if (b->f1a0 == 0 && b->ticks >= 0x28u) {
            b->ticks = 0;
            call_this(0x00438280, self, 3u);
        }
        call_this(0x00438590, self, 1u);
        s32 cur = b->cur;
        if (cur != b->start) {
            s32 first = b->first;
            s32 last = b->last;
            if (first != last) {
                cur++;
                b->cur = cur;
                if (cur > last) b->cur = first;
                u32 piece = b->piece;
                s32 now = b->cur;
                if (self->ready != 0) {
                    StackBuf box(16);
                    s32 w = self->fr - self->fl;
                    s32 h = self->fb - self->ft;
                    *P<s32>(box.a) = 0;
                    *P<s32>(box.a + 4) = 0;
                    *P<s32>(box.a + 8) = w;
                    *P<s32>(box.a + 12) = h;
                    if (now != 0) call_import(0x00477374, box.a, (self->fr - self->fl) * now, 0u);
                    if (!call_this<bool>(0x0042b050, piece, *P<Rect>(&self->fl), b->surface, *P<Rect>(box.a), 1u))
                        call_import(OutputDebugStringA, 0x0047e99cu);
                }
                call_this(0x00414c20, self, self->hwnd, 0u, 0u);
            }
        }
    }
    return call_import(DefWindowProcA, hwnd, msg, wparam, lparam);
}
DECOMP_THISCALL(0x00438940, Anim438_Message);

// 00438ad0: mouse move over the button (when its flag +120h is set): the position
// (low and high 16 bits of lparam) inside the rectangle at +12Ch moves the object to
// (+9Ch, +0A4h) with state 1, inside +13Ch to the same place with state 2, otherwise to
// (+90h, +98h); then (outside +15Ch while the value at +1A0h is 1 or 2) state 0. A
// state change goes through 00438280. Everything else is handed on to 00414a80.
static u32 Button_MouseMove(P<u8> self, u32 a, u32 b, u32 c, u32 lparam) {
    u32 x = lparam & 0xffff;
    u32 y = lparam >> 16;
    if (*P<u8>(self + 0x120) == 0) return 0;
    if (call_import(0x0047734c, self + 0x12c, x, y) != 0) {
        call_virtual(self, 0x0c, *P<u32>(self + 0x9c), *P<u32>(self + 0xa4), 0u, 1u);
        call_this(0x00438280, self, 1u);
    } else if (call_import(0x0047734c, self + 0x13c, x, y) != 0) {
        call_virtual(self, 0x0c, *P<u32>(self + 0x9c), *P<u32>(self + 0xa4), 0u, 1u);
        call_this(0x00438280, self, 2u);
    } else {
        call_virtual(self, 0x0c, *P<u32>(self + 0x90), *P<u32>(self + 0x98), 0u, 1u);
        if (call_import(0x0047734c, self + 0x15c, x, y) == 0 && (*P<u16>(self + 0x1a0) == 1 || *P<u16>(self + 0x1a0) == 2))
            call_this(0x00438280, self, 0u);
    }
    return call_this(0x00414a80, self, a, b, c, lparam);
}
DECOMP_THISCALL(0x00438ad0, Button_MouseMove);

struct Obj4781c4 {
    u32 vt;
    u32 a, b;
    u8 c;
    u8 d;
    u8 p0[2];
    u32 f10, f14, f18, f1c, f20, f24, f28, f2c;
    u8 p1[4];
    u32 f34;
};
struct DigitNode { P<DigitNode> next; u32 val; };
struct DigitTable {
    u8 pad00[0x10];
    P<DigitNode> list;  // 10
    u8 digits[4];  // 14
};
// 00438bc0: constructor of the object with vtable 4781c4 (args stored at +4 and +8). Unless
// the global at 004A9918 is 1, it starts the worker (004391a0), copies the list the worker
// returns (0045eab0) into reversed nodes of 8 bytes at +10h of the global 004FD3A8 and
// fills the four digit-name slots at +14h from the names "0" to "3" (0045ee60). The node value is
// copied through plain pointers (load before the next store) and the table read into a local once.
static P<Obj4781c4> Obj4781c4_Construct(P<Obj4781c4> self, u32 a, u32 b) {
    StackBuf name(12);
    self->vt = 0x004781c4u;
    self->f10 = 0;
    self->a = a;
    self->b = b;
    self->d = 0;
    self->f14 = 0;
    self->f18 = 0;
    self->f1c = 0;
    self->f20 = 0;
    self->f24 = 0x14;
    self->c = 0;
    self->f34 = 0;
    G<u32>(0x0048525c) = 0;
    if (G<u32>(0x004a9918) != 1) {
        call_this(0x004391a0, self);
        P<DigitNode> src = P<DigitNode>(call_this(0x0045eab0, G<u32>(0x0048525c)));
        P<DigitNode> prev = P<DigitNode>(0u);
        for (; src != 0; src = src->next) {
            P<DigitNode> node = P<DigitNode>(rt_call(0x00465ce0, 8u));
            DigitNode* n = node.n();
            n->val = src.n()->val;
            n->next = prev;
            prev = node;
        }
        P<DigitTable> tbl = P<DigitTable>(G<u32>(0x004fd3a8));
        tbl->list = prev;
        for (s8 c = 0; c < 4; c++) {
            *P<u8>(name.a) = c + '0';
            *P<u8>(name.a + 1) = 0;
            P<DigitTable>(G<u32>(0x004fd3a8))->digits[c] = call_this<u8>(0x0045ee60, G<u32>(0x0048525c), name.a);
        }
    }
    self->f28 = 0;
    self->f2c = 0;
    return self;
}
DECOMP_THISCALL(0x00438bc0, Obj4781c4_Construct);

// 00438ca0: scalar deleting destructor.
static P<u32> Delete_Via00438cc0(P<u32> self, u8 flags) {
    call_this(0x00438cc0, self);
    if ((flags & 1) != 0) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00438ca0, Delete_Via00438cc0);


struct Chain70 { u32 vt; u8 p[0x6c]; P<Chain70> next; };
struct HandleNode { u32 p0, p4, p8; u32 handle; u32 p10, p14; P<HandleNode> next; };
struct Obj4781c4_a1 {
    u32 vt, a, b, c, d;
    P<Chain70> list5, list6, list7;
    u32 p20;
    u8 p24[4];
    P<HandleNode> files1, files2;
};

// 00438cc0: closes the object with vtable 4781c4: when the worker thread (004FD398) is still running it
// waits for it (004394e0), frees the connection object 0048525C (0045e5a0), deletes the entries of
// the three lists at +14h, +18h and +1Ch (next at +70h), drains the global message list 004FD39C
// under its lock (004FD394; data of kind 0Eh is a deleted object, other data a freed buffer)
// and closes and frees the nodes of the two handle lists at +28h and +2Ch. The data store written in each arm
// (VC5 merges them) sets the register rotation.
static void Obj4781c4_Close(P<Obj4781c4_a1> self) {
    self->vt = 0x004781c4u;
    if (G<u32>(0x004fd398) != 0) {
        if (call_this<u8>(0x00461710, G<u32>(0x004fd398)) != 0) call_this(0x004394e0, G<u32>(0x004fd3a4));
    }
    u32 conn = G<u32>(0x0048525c);
    if (conn != 0) {
        call_this(0x0045e5a0, conn);
        rt_call(0x00465cd0, conn);
        G<u32>(0x0048525c) = 0;
    }
    P<Chain70> e = self->list5;
    while (e != 0) {
        self->list5 = e->next;
        if (e != 0) call_virtual(e, 0x00, 1u);
        e = self->list5;
    }
    e = self->list6;
    while (e != 0) {
        self->list6 = e->next;
        if (e != 0) call_virtual(e, 0x00, 1u);
        e = self->list6;
    }
    e = self->list7;
    while (e != 0) {
        self->list7 = e->next;
        if (e != 0) call_virtual(e, 0x00, 1u);
        e = self->list7;
    }
    call_this(0x00449410, G<u32>(0x004fd394));
    while (G<u32>(0x004fd39c) != 0) {
        P<u8> data = *P<u32>(G<u32>(0x004fd39c) + 8);
        P<u32> next = *P<u32>(G<u32>(0x004fd39c) + 0x18);
        if (data != 0) {
            if (*P<u32>(G<u32>(0x004fd39c)) != 0xe) {
                rt_call(0x00465cd0, data);
                *P<u32>(G<u32>(0x004fd39c) + 8) = 0;
            } else {
                P<u8> again = *P<u32>(G<u32>(0x004fd39c) + 8);
                if (again != 0) call_virtual(again, 0x00, 1u);
                *P<u32>(G<u32>(0x004fd39c) + 8) = 0;
            }
        }
        rt_call(0x00465cd0, G<u32>(0x004fd39c));
        G<u32>(0x004fd39c) = (u32)next;
    }
    call_this(0x00449420, G<u32>(0x004fd394));
    u32 h = (u32)self->files1;
    while (h != 0) {
        if (*P<u32>(h + 0xc) != 0) {
            call_import(0x004770a0, *P<u32>(h + 0xc));
            *P<u32>((u32)self->files1 + 0xc) = 0;
        }
        u32 cur = (u32)self->files1;
        self->files1 = *P<u32>(cur + 0x18);
        rt_call(0x00465cd0, cur);
        h = (u32)self->files1;
    }
    h = (u32)self->files2;
    while (h != 0) {
        if (*P<u32>(h + 0xc) != 0) {
            call_import(0x004770a0, *P<u32>(h + 0xc));
            *P<u32>((u32)self->files2 + 0xc) = 0;
        }
        u32 cur = (u32)self->files2;
        self->files2 = *P<u32>(cur + 0x18);
        rt_call(0x00465cd0, cur);
        h = (u32)self->files2;
    }
}
DECOMP_THISCALL(0x00438cc0, Obj4781c4_Close);

// 00438e40: in a network game (004FD3AC +7C4h == 1), asks the sender (+10h, 00460d40 message
// 3EDh) for every clip-art picture of a received car the player lacks: the 128 picture
// pairs at +96h (6 bytes apart, first unique pairs only), then the pictures +94h (kind 1Eh
// with +95h) and +93h (kind 1Fh with 1), named by 00445910/00445700 and looked for in the
// archive (0045cd00) and on disk; +34h counts the requests.
struct ClipPair {
    u8 first, second;
    u8 pad[6];
    u32 next;       // +8
};
struct ClipCar {
    u8 pad0[0x93];
    u8 pic93;       // +93h
    u8 pic94;       // +94h
    u8 pic95;       // +95h
    u8 pairs[1];    // +96h: 128 pairs, 6 bytes apart
};
struct ClipOwner {
    u8 pad0[0x10];
    u32 sender;     // +10h
    u8 pad1[0x34 - 0x14];
    s32 requests;   // +34h
};
static inline bool Archive_Open2() { return G<u32>(0x00485600) != 0; }
static void ClipOwner_RequestPictures(P<ClipOwner> self, P<ClipCar> car) {
    u32 list = 0;
    if (*P<u32>(G<u32>(0x004fd3ac) + 0x7c4) != 1) return;
    StackBuf path(0x504);
    P<u8> pair = &car->pairs[1];
    for (u32 i = 0; i < 0x80; i++, pair += 6) {
        if (*pair == 0) break;
        bool seen = false;
        for (u32 p = list; p != 0; p = P<ClipPair>(p)->next) {
            if (pair[-1] == P<ClipPair>(p)->first && *pair == P<ClipPair>(p)->second) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            u32 n = rt_call(0x00465ce0, 0xcu);
            P<ClipPair>(n)->first = pair[-1];
            P<ClipPair>(n)->second = *pair;
            P<ClipPair>(n)->next = list;
            list = n;
        }
    }
    while (list != 0) {
        StackBuf size1(4);
        call_this(0x00445700, G<u32>(0x004fd3b0), (u8)P<ClipPair>(list)->first, (u8)P<ClipPair>(list)->second, path.a);
        bool found = false;
        if (Archive_Open2()) {
            u32 e = call_this(0x0045cd00, 0x00485600u, path.a + str_len(0x004a99c8u), size1.a);
            if (e != 0) {
                found = true;
                rt_call(0x00465cd0, e);
            }
        }
        if (!found) {
            if (call_import(0x0047709c, path.a) != 0xffffffff) found = true;
            if (!found) {
                u8 second = P<ClipPair>(list)->second;
                u8 first = P<ClipPair>(list)->first;
                P<u8> msg = rt_call(0x00465ce0, 6u);
                *P<u16>(msg) = 0x3ed;
                msg[4] = second;
                msg[5] = first;
                call_this(0x00460d40, G<u32>(0x0048525c), self->sender, msg, 6u, 1u);
                rt_call(0x00465cd0, msg);
                self->requests++;
            }
        }
        u32 done = list;
        list = P<ClipPair>(list)->next;
        rt_call(0x00465cd0, done);
    }
    if (car->pic94 != 0) {
        StackBuf size2(4);
        u8 kind = call_this<u8>(0x00445910, G<u32>(0x004fd3b0), (u8)0x1e, (u8)car->pic95);
        call_this(0x00445700, G<u32>(0x004fd3b0), (u8)kind, (u8)car->pic94, path.a);
        bool found = false;
        if (Archive_Open2()) {
            u32 e = call_this(0x0045cd00, 0x00485600u, path.a + str_len(0x004a99c8u), size2.a);
            if (e != 0) {
                found = true;
                rt_call(0x00465cd0, e);
            }
        }
        if (!found) {
            if (call_import(0x0047709c, path.a) != 0xffffffff) found = true;
            if (!found) {
                u8 second = car->pic94;
                P<u8> msg = rt_call(0x00465ce0, 6u);
                *P<u16>(msg) = 0x3ed;
                msg[4] = second;
                msg[5] = kind;
                call_this(0x00460d40, G<u32>(0x0048525c), self->sender, msg, 6u, 1u);
                rt_call(0x00465cd0, msg);
                self->requests++;
            }
        }
    }
    if (car->pic93 != 0) {
        StackBuf size3(4);
        u8 kind = call_this<u8>(0x00445910, G<u32>(0x004fd3b0), (u8)0x1f, (u8)1);
        call_this(0x00445700, G<u32>(0x004fd3b0), (u8)kind, (u8)car->pic93, path.a);
        bool found = false;
        if (Archive_Open2()) {
            u32 e = call_this(0x0045cd00, 0x00485600u, path.a + str_len(0x004a99c8u), size3.a);
            if (e != 0) {
                found = true;
                rt_call(0x00465cd0, e);
            }
        }
        if (!found) {
            if (call_import(0x0047709c, path.a) != 0xffffffff) found = true;
            if (!found) {
                u8 second = car->pic93;
                P<u8> msg = rt_call(0x00465ce0, 6u);
                *P<u16>(msg) = 0x3ed;
                msg[4] = second;
                msg[5] = kind;
                call_this(0x00460d40, G<u32>(0x0048525c), self->sender, msg, 6u, 1u);
                rt_call(0x00465cd0, msg);
                self->requests++;
            }
        }
    }
}
DECOMP_THISCALL(0x00438e40, ClipOwner_RequestPictures);

struct LobbyWorker {  // the network worker at 0048525C (160Ch bytes, built by 0045e490)
    u8 pad0[0x938];
    u32 owner_x8;     // +938h
    u8 pad93c[4];
    u32 x940;         // +940h
    u8 x944;          // +944h
};
struct WorkerHost {
    u32 vt;
    u32 x4;           // passed to the worker's constructor
    u32 x8;           // copied to the worker's +938h
};

static inline void LobbyWorker_Clear(LobbyWorker* w) {
    w->x940 = 0;
    w->x944 = 0;
}

// 004391a0: (re)starts the network worker: the old one at 0048525C is shut down (0045e5a0) and
// freed (then the import at 004770C4 with 1); a new one is built (0045e490 with +4 and 0) with
// its +940h and +944h cleared and +938h set from +8.
static void Worker_Restart(P<WorkerHost> self) {
    P<LobbyWorker> old = G<P<struct LobbyWorker> >(0x0048525c);
    if (old != 0) {
        call_this(0x0045e5a0, old);
        rt_call(0x00465cd0, old);
        G<P<struct LobbyWorker> >(0x0048525c) = 0u;
        call_import(0x004770c4, 1u);
    }
    G<P<struct LobbyWorker> >(0x0048525c) = new_object(0x160c, 0x0045e490, self->x4, 0u);
    LobbyWorker_Clear(G<P<struct LobbyWorker> >(0x0048525c).n());
    G<P<struct LobbyWorker> >(0x0048525c)->owner_x8 = self->x8;
}
DECOMP_THISCALL(0x004391a0, Worker_Restart);
