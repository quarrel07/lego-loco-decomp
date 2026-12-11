// obj44_00439240: object 44 of the game code, functions 00439240..0043fc50; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

struct WorkerMsg {  // a queued message: kind, data at +8, next at +18h
    u32 kind;
    u32 pad4;
    u32 data;  // +8
    u8 padc[0x18 - 0xc];
    P<WorkerMsg> next;  // +18h
};
struct WorkerTimer {  // a chain entry with a countdown at +74h, next at +70h
    u8 pad0[0x70];
    P<WorkerTimer> next;  // +70h
    s16 count;  // +74h
};
struct Worker {
    u8 pad0[0xd];
    u8 stop;  // +0Dh
    u8 pade[0x14 - 0xe];
    P<WorkerTimer> timers;  // +14h
    u8 pad18[0x20 - 0x18];
    s32 steps;  // +20h
    s32 period;  // +24h
    u32 busy;  // +28h
};

// 00439240: the worker loop of the game object `w` (+0Dh = stop flag): runs 004396C0 while the
// mode (0048525C +D50h) is on, hands every queued message (list 004FD39C, next at +18h, lock
// 004FD394) to 00439550 and frees it; on stop it drops the rest of the queue (the entry's data at +8:
// deleted through slot 0 for kinds 0Eh / 10h, else freed) and returns. Otherwise counts +20h (reset
// and 0043BB00 every +24h steps), else runs 00439DF0 (+28h set), counts down the +74h timers of the
// chain at +14h (when the owner's mode 004FD3AC +7C4h is 1; 0 runs 0043AC10 and 0043CBE0), and sleeps.
static void Worker_Run(P<Worker> w) {
    while (1) {
        if (G<u32>(0x0048525c) != 0 && *P<u8>(G<u32>(0x0048525c) + 0xd50) != 0) call_this(0x004396c0, w);
        P<WorkerMsg> e;
        do {
            e = 0u;
            call_this(0x00449410, G<u32>(0x004fd394));
            if (G<u32>(0x004fd39c) != 0) {
                e = G<u32>(0x004fd39c);
                G<u32>(0x004fd39c) = e->next.a;
            }
            call_this(0x00449420, G<u32>(0x004fd394));
            if (e != 0) {
                call_this(0x00439550, w, e);
                rt_call(0x00465cd0, e);
            }
        } while (e != 0 && w->stop == 0);
        if (w->stop != 0) break;
        w->steps = w->steps + 1;
        if (w->steps % w->period == 0) {
            w->steps = 0;
            call_this(0x0043bb00, w);
        } else {
            if (G<u32>(0x0048525c) != 0 && *P<u8>(G<u32>(0x0048525c) + 0xd50) != 0 && w->busy != 0) call_this(0x00439df0, w);
            if (w->timers != 0 && *P<s32>(G<u32>(0x004fd3ac) + 0x7c4) == 1 && G<u32>(0x0048525c) != 0 && *P<u8>(G<u32>(0x0048525c) + 0xd50) != 0) {
                for (P<WorkerTimer> c = w->timers; c != 0; c = c->next) {
                    c->count = c->count - 1;
                    if (c->count == 0) {
                        call_this(0x0043ac10, w);
                        call_this(0x0043cbe0, w);
                    }
                }
            }
            call_import(0x004770c4, *P<u32>(G<u32>(0x004fd3a8) + 0xc));
        }
    }
    call_this(0x00449410, G<u32>(0x004fd394));
    while (G<u32>(0x004fd39c) != 0) {
        u32 d = P<WorkerMsg>(G<u32>(0x004fd39c))->data;
        P<WorkerMsg> next = P<WorkerMsg>(G<u32>(0x004fd39c))->next;
        if (d != 0) {
            switch (P<WorkerMsg>(G<u32>(0x004fd39c))->kind) {
            case 0xe:
            case 0x10:
                {
                    u32 again = P<WorkerMsg>(G<u32>(0x004fd39c))->data;
                    if (again != 0) call_virtual(again, 0, 1u);
                }
                P<WorkerMsg>(G<u32>(0x004fd39c))->data = 0;
                break;
            default:
                rt_call(0x00465cd0, d);
                P<WorkerMsg>(G<u32>(0x004fd39c))->data = 0;
                break;
            }
        }
        rt_call(0x00465cd0, G<u32>(0x004fd39c));
        G<u32>(0x004fd39c) = next.a;
    }
    call_this(0x00449420, G<u32>(0x004fd394));
}
DECOMP_CDECL(0x00439240, Worker_Run);

static inline bool ModeIs10() { return G<u32>(0x004851f4) == 10; }

struct QueueMsg {  // a queued message: kind at +0, body at +8, flag at +10h, next at +18h
    s32 kind;  // +0
    u8 pad0[4];
    u32 body;  // +8
    u8 pad1[4];
    s32 flag;  // +10h
    u8 pad2[4];
    u32 next;  // +18h
};
struct QueueOwner {  // the queue's owner: a flag at +0Dh
    u8 pad0[0xd];
    u8 closed;  // +0Dh
};

// 004393d0: files or drops a message. In mode 10 (except kind 8) its body is freed (kinds 0Eh and
// 10h through the virtual delete) and the message freed; otherwise, when the owner is closed
// both are freed; else the message goes to the end of the list at 004FD39C (under the lock at
// 004FD394: 00449410 / 00449420), unless the list already has 5 or more and it is a kind 6 with
// +10h clear, which is dropped.
static inline void Obj_Delete(u32 obj) {
    if (obj != 0) call_virtual(obj, 0, 1u);
}
static void Queue_Add(P<QueueOwner> self, P<QueueMsg> msg) {
    u32 body;
    u32 held;
    s32 count;
    u32 last;
    if (ModeIs10() && msg->kind != 8) {
        body = msg->body;
        if (body == 0) goto free_msg;
        switch (msg->kind) {
        case 0xe:
        case 0x10:
            Obj_Delete(msg->body);
            goto clear_body;
        default:
            rt_call(0x00465cd0, body);
            goto clear_body;
        }
    } else {
        if (self->closed != 0) {
            if (msg->body != 0) {
                rt_call(0x00465cd0, msg->body);
                rt_call(0x00465cd0, msg);
                return;
            }
            goto free_msg;
        }
        msg->next = 0;
        call_this(0x00449410, G<u32>(0x004fd394));
        if (G<u32>(0x004fd39c) != 0) {
            count = 1;
            for (last = G<u32>(0x004fd39c); P<QueueMsg>(last)->next != 0; last = P<QueueMsg>(last)->next) count++;
        } else {
            G<u32>(0x004fd39c) = msg.a;
            call_this(0x00449420, G<u32>(0x004fd394));
            return;
        }
        if (count > 5 && msg->kind == 6 && msg->flag == 0) {
            call_this(0x00449420, G<u32>(0x004fd394));
            held = msg->body;
            if (held == 0) goto free_msg;
            rt_call(0x00465cd0, held);
        clear_body:
            msg->body = 0;
        free_msg:
            rt_call(0x00465cd0, msg);
            return;
        }
        P<QueueMsg>(last)->next = msg.a;
        call_this(0x00449420, G<u32>(0x004fd394));
        return;
    }
}
DECOMP_THISCALL(0x004393d0, Queue_Add);

// 004394e0: when the thread object in 004fd398 reports running (00461710), posts a
// kind 8 message to `queue`, then waits (Sleep 10 ms at a time) until it stops.
static void Queue_StopAndWait(P<u32> queue) {
    if (call_this<bool>(0x00461710, G<u32>(0x004fd398))) {
        P<u32> m = rt_call(0x00465ce0, 0x1cu);
        if (m != 0) {
            m[2] = 0;
            m[6] = 0;
        } else {
            m = 0u;
        }
        m[0] = 8;
        call_this(0x004393d0, queue, m);
    }
    while (call_this<bool>(0x00461710, G<u32>(0x004fd398))) call_import(0x004770c4, 10u);
}
DECOMP_THISCALL(0x004394e0, Queue_StopAndWait);


// 00439550: handles one queued request (kind at +0 of the record): 0 starts the worker if
// needed, passes the flag/value to 0045e700 and clears the pointer at +8; 1 / 2 / 3 run the
// connect, list and server steps (0043a760, 0043a8b0, 0043aa00); 6 sends through 00460d40
// when the connection is up and frees the buffer at +8; 8 marks the object (+0Dh) and, like
// 5, shuts down (0043ac10); 0Eh, 10h place a held object (0043c410, 0043ad00); 19h moves
// the entries of the cell at +7D0h of the global 004FD3AC and releases pending ones.
static void Queue_Handle(P<u8> self, P<u8> req) {
    switch (*P<u32>(req)) {
    case 0:
        if (G<u32>(0x0048525c) == 0) call_this(0x004391a0, self);
        call_this(0x0045fc30, G<u32>(0x0048525c));
        call_this(0x0045e700, G<u32>(0x0048525c), *P<u32>(req + 8) != 0, *P<u32>(req + 0x10), 0u, 1u);
        *P<u32>(req + 8) = 0;
        return;
    case 1:
        call_this(0x0043a760, self, req);
        return;
    case 2:
        call_this(0x0043a8b0, self, req);
        return;
    case 3:
        call_this(0x0043aa00, self);
        return;
    case 6: {
        u32 f = 1;
        if (G<u32>(0x0048525c) != 0 && *P<u8>(G<u32>(0x0048525c) + 0xd50) != 0) {
            if (*P<u32>(req + 0x10) == 0) f = 0;
            call_this(0x00460d40, G<u32>(0x0048525c), *P<u32>(req + 0xc), *P<u32>(req + 8), *P<u32>(req + 4), f);
        }
        if (*P<u32>(req + 8) != 0) {
            rt_call(0x00465cd0, *P<u32>(req + 8));
            *P<u32>(req + 8) = 0;
            return;
        }
        break;
    }
    case 0xe:
        call_this(0x0043c410, self, req);
        return;
    case 0x10:
        call_this(0x0043ad00, self, req);
        return;
    case 8:
        *P<u8>(self + 0xd) = 1;
    case 5:
        call_this(0x0043ac10, self);
        return;
    case 0x19:
        call_this(0x0043a6d0, self, *P<u32>(G<u32>(0x004fd3ac) + 2000));
        call_this(0x0043b770, self, 0u);
    }
}
DECOMP_THISCALL(0x00439550, Queue_Handle);

// 004396c0 must stay after another function in its file: tail copy sizes a frame reload by the
// encoder state the previous function left (3 bytes when first in a file, 4 after), and the original keeps
// case 3F4's 21-byte join. `off` is declared first so its operand-order key stays below the field's.
// A message body from the network queue: its type first.
struct NetBody396 {
    u16 type;
    u16 f2;
    u32 value;      // +4
    u8 b8, b9;      // +8, +9
};

// A received network message: sender and body.
struct NetMsg396 {
    u32 from;
    P<NetBody396> body;
};

// A game event posted to the game (0043F140), 1Ch bytes.
struct Event396 {
    u32 type;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u8 f14, f15;
    u8 pad16[2];
    u32 f18;
};

// The network side of a game session (004396C0).
struct Session396 {
    u8 pad0[0xd];
    u8 closed;      // +Dh
    u8 padE[2];
    u32 host;       // +10h
    u32 trains;     // +14h: a list linked through +70h
    u8 pad18[0x30 - 0x18];
    u8 started;     // +30h
    u8 pad31[3];
    s32 files;      // +34h
};

// 004396c0: handles every message waiting in the network queue (004606D0 on 0048525C): game
// events become posted events (0043F140) or calls of the session's handlers; picture files
// are written to the clip-art folder. Each message and its body are freed after.
// DECOMP_SYMBOLS 62716: STAND-IN, names in front of 004396c0: the operand-order key is the 16-bit fold (lo ^ hi) of a name counter, so this count wraps it and off's key lands below the field's (window 0x41..0x3c0 of the key)
// DECOMP_PLAIN ev
static void Session396_Poll(P<Session396> self) {
    s32 off;
    StackBuf path(0x504);
    StackVar<u32> written;
    if (self->closed == 0 && G<u32>(0x0048525c) != 0) {
    while (1) {
        if (G<u32>(0x0048525c) == 0) break;
        P<NetMsg396> msg = call_this(0x004606d0, G<u32>(0x0048525c));
        if (msg == 0) break;
        P<NetBody396> body = msg->body;
        P<Event396> ev;
        u32 mem;
        switch (body->type) {
        case 10:
            call_this(0x0043ac10, self);
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;
            ev->type = 5;
            call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
            if (*P<s32>(G<u32>(0x004fd3ac) + 0x7c4) == 1) {
                while (self->trains != 0) {
                    mem = rt_call(0x00465ce0, 0x1cu);
                    if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;
                    ev->type = 0xf;
                    ev->f8 = self->trains;
                    *P<u8>(self->trains + 0x88) = 0;
                    self->trains = *P<u32>(self->trains + 0x70);
                    *P<u32>(ev->f8 + 0x70) = 0;
                    call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
                }
            }
            break;
        case 0x14:
            call_this(0x0043a5c0, self, body->value);
            break;
        case 0x3c:
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;
            ev->type = 0xc;
            ev->fc = self->host;
            self->host = *P<u32>(G<u32>(0x0048525c) + 0x924);
            call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
            break;
        case 1000: {
            self->host = msg->from;
            for (u32 t = self->trains; t != 0; t = *P<u32>(t + 0x70)) *P<u16>(t + 0x74) = 32000;
            P<u32> reply = rt_call(0x00465ce0, 0x18u);
            *P<u16>(reply) = 0x3e9;
            reply[1] = *P<u32>(G<u32>(0x004aa4a8) + 0x14);
            reply[2] = *P<u32>(G<u32>(0x004aa4a0) + 0x18);
            reply[3] = *P<u32>(G<u32>(0x004aa4a0) + 0x1c);
            reply[4] = *P<u32>(G<u32>(0x004aa4a0) + 0x20);
            reply[5] = *P<u32>(G<u32>(0x004aa4a0) + 0x24);
            call_this(0x00460d40, G<u32>(0x0048525c), self->host, reply, 0x18u, 1u);
            rt_call(0x00465cd0, reply);
            break;
        }
        case 0x3f8: {
            u32 from = msg->from;
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;
            ev->type = 0x1a;
            ev->f4 = 0;
            ev->f8 = *P<u8>((u32)body + 4);
            ev->fc = from;
            call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
            call_this(0x0043a6d0, self, (u32)*P<u8>((u32)body + 4));
            break;
        }
        case 0x3fd:
            call_this(0x0043a5c0, self, msg->from);
            break;
        case 0x3f1: {
            self->host = msg->from;
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;
            ev->type = 9;
            ev->f8 = rt_call(0x00465ce0, 0x2acu);
            ev->f10 = body->value;
            ev->f14 = body->b8;
            ev->f15 = body->b9;
            off = 0;
            for (s32 i = 0; off < 0x2ac; i++) { call_this(0x004426d0, ev->f8 + off, (u32)body + 0xc + i * 0x3c); off += 0x4c; }

            call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
            break;
        }
        case 0x3f0:
            if (*P<u8>(G<u32>(0x0048525c)) != 0) {
                mem = rt_call(0x00465ce0, 0x1cu);
                if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;
                ev->type = 4;
                ev->f8 = rt_call(0x00465ce0, 0xdu);
                str_copy(ev->f8, (u32)body + 8);
                ev->fc = msg->from;
                ev->f10 = body->value;
                ev->f14 = *P<u8>((u32)body + 0x16);
                ev->f15 = *P<u8>((u32)body + 0x18);
                call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
            }
            break;
        case 0x3ea: {
            u8 start = body->b8;
            u32 value = body->value;
            for (u32 t = self->trains; t != 0; t = *P<u32>(t + 0x70)) *P<u16>(t + 0x74) = 32000;
            if (start != 0) self->started = 1;
            u32 gs = G<u32>(0x004aa4a8);
            if (gs == 0) { }  // STAND-IN: makes the pointer the allocator's (no rotation step), as the original
            *P<u32>(gs + 0x14) = value;
            call_this(0x004532a0, G<u32>(0x004aa4a8));
            call_this(0x0043ccc0, self);
            break;
        }
        case 0x3eb:
            call_this(0x0043c860, self, body);
            break;
        case 0x3ec:
            call_this(0x0043ce10, self, body);
            break;
        case 0x3f2:
            call_this(0x0043b240, self, body, msg->from);
            break;
        case 0x3f3:
            call_this(0x0043b6d0, self, body, msg->from);
            break;
        case 0x3f4:
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;

            ev->type = 0x13;
            ev->f8 = 0;
            ev->f10 = call_this(0x0043d230, G<u32>(0x004fd3ac), msg->from);
            call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
            break;
        case 0x3f5:
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;
            ev->type = 0x14;
            ev->f8 = 0;
            ev->f10 = call_this(0x0043d230, G<u32>(0x004fd3ac), msg->from);
            call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
            break;
        case 0x3f6:
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;
            ev->type = 0x15;
            ev->f8 = (u32)msg->body;
            call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
            break;
        case 0x3f9:
            if ((s32)call_this(0x0043d230, G<u32>(0x004fd3ac), msg->from) >= 0) {
                mem = rt_call(0x00465ce0, 0x1cu);
                if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;
                ev->type = 0x16;
                ev->f8 = (u32)msg->body;
                ev->f10 = call_this(0x0043d230, G<u32>(0x004fd3ac), msg->from);
                call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
            }
            break;
        case 0x3f7:
            { u32 who = call_this(0x0043d230, G<u32>(0x004fd3ac), msg->from); call_this(0x0043a4b0, self, (u32)msg->body, who); }
            break;
        case 0x3fa:
            call_this(0x0043d520, G<u32>(0x004fd3ac), msg->from);
            break;
        case 0x3fb:
            call_this(0x00439d00, self, body, msg->from);
            break;
        case 0x3fc:
            call_this(0x0043a140, self, body, msg->from);
            break;
        case 0x3ee:
            if (body != 0) {
                call_this(0x00445700, G<u32>(0x004fd3b0), (u8)*P<u8>((u32)body + 5), (u8)*P<u8>((u32)body + 4), path.a);
                u32 file = call_import(0x004770b4, path.a, 0x40000000u, 0u, 0u, 1u, 0x80u, 0u);
                if (file != 0xffffffff) {
                    call_import(0x004770a4, file, (u32)body + 0xc, *P<u32>((u32)body + 8), written.a, 0u);
                    call_import(0x004770a0, file);
                    self->files--;
                }
                if (self->files == 0) call_this(0x0045fc30, G<u32>(0x0048525c));
            }
            break;
        }
        s32 type = body->type;
        if (type < 0x3f6 || (type > 0x3f7 && type != 0x3f9)) {
            call_import(0x004770e4, call_import(0x004770e8), 0u, msg->body);
        }
        call_import(0x004770e4, call_import(0x004770e8), 0u, msg);
    }
    }
}
DECOMP_THISCALL(0x004396c0, Session396_Poll);

struct FileNode {
    u32 kind;  // +0
    u16 number;  // +4
    u16 variant;  // +6
    u32 pad8;
    u32 file;  // +Ch: the open file handle
    u8 b10;  // +10h
    u8 pad11;
    u16 w12;  // +12h
    u8 b14;  // +14h
    u8 pad15[3];
    P<FileNode> next;  // +18h
};
struct FileList {
    u8 pad0[0x28];
    P<FileNode> head;  // +28h
};
struct FileSource {
    u32 pad0;
    u16 number;  // +4
    u16 variant;  // +6
};
// 00439d00: opens the file named for `src` (its number, kind 4, name made by 00445400 on 004FD3B0)
// for reading and appends a node (kind, number, variant, the handle at +Ch) to the list at +28h;
// when the file can't be opened the node is freed.
// DECOMP_SYMBOLS 68355: STAND-IN, with the 62716 before 004396c0 a total of 2 x 65536 - 1, the count at which every later function of the file of 00439240 keeps its key order (2 x 65536: 0043bb00, 0043d820 differ)
// DECOMP_PLAIN last node
static void FileList_Add(P<FileList> self, P<FileSource> src, u32 kind) {
    P<FileNode> last = self->head;
    StackBuf name(0x504);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(name.a + 1, 0, 0x503);
    P<FileNode> node = rt_call(0x00465ce0, 0x1cu);
    node->kind = kind;
    node->file = 0;
    node->number = src->number;
    node->variant = src->variant;
    node->b10 = 0;
    node->w12 = 0;
    node->b14 = 0;
    node->next = 0u;
    call_this(0x00445400, G<u32>(0x004fd3b0), (s16)node->number, 4u, name.a);
    u32 file = call_import(0x004770b4, name.a, 0x80000000u, 1u, 0u, 4u, 0x8000000u, 0u);
    node->file = file;
    if (file == 0xffffffff) {
        rt_call(0x00465cd0, node);
        return;
    }
    if (self->head != 0) {
        while (last->next != 0) last = last->next;
        last->next = node;
    } else {
        self->head = node;
    }
}
DECOMP_THISCALL(0x00439d00, FileList_Add);

// A file being sent by 00439df0: its peer +0, file number +4, its id +6, the open file +Ch, the
// step (0 first block, 1 more blocks, else open it) +10h, the block count +12h, the wait +14h.
struct SendFile {
    u32 peer;
    u16 number;  // +4
    u16 id;  // +6
    u32 f8;
    u32 file;  // +Ch
    u8 step;  // +10h
    u8 pad11;
    u16 blocks;  // +12h
    u8 wait;  // +14h
    u8 pad15[3];
    u32 next;  // +18h
};
// The message 00439df0 sends: 3FCh, the data size, the file id, the block number, the kind.
struct SendBlock {
    u16 magic;
    u16 pad2;
    u32 size;  // +4
    u16 id;  // +8
    u16 block;  // +Ah
    u8 kind;  // +Ch
};
// Plain pointers on Visual C++ (P<> on the Mac): with P<> locals the compiler kept three loads
// below the store just above them, where the original loads first; plain pointers give its order.
#ifdef __clang__
typedef P<SendFile> SendFileRef;
typedef P<SendBlock> SendBlockRef;
#else
typedef SendFile* SendFileRef;
typedef SendBlock* SendBlockRef;
#endif
struct SendQueue {
    u8 pad[0x28];
    P<SendFile> files;  // +28h
};

// 00439df0: sends the next block of each queued file whose wait (14h turns) is over: step 0 reads
// 7FDCh bytes and sends them as kind 0 (then step 1); step 1 sends the next block as kind 1, or at
// the end moves to step 2; any other step opens the file named by 00445510 and sends its first 400h
// bytes as kind 2, then closes it, calls 004451A0 and drops it. Files that fail to read are dropped.
static void SendQueue_Run(P<SendQueue> self) {
    StackBuf path(0x504);
    StackVar<u32> got;
    P<u8>(path.a)[0] = G<u8>(0x004851d0);
    mem_set(path.a + 1, 0, 0x503);
    SendFileRef node = SendFileRef((u32)self->files);
    SendFileRef prev = 0;
    *P<u32>(got.a) = 0;
    while (node != 0) {
        if (node->wait > 0) {
            node->wait--;
            goto advance;
        }
        node->wait = 0x14;
        switch (node->step) {
        case 0: {
            SendBlockRef b = SendBlockRef(rt_call(0x00465ce0, 0x7fecu));
            if (call_import(0x004770bc, node->file, (u32)b + 0xd, 0x7fdcu, got.a, 0u) != 0) {
                b->id = node->id;
                b->kind = 0;
                b->block = 0;
                b->size = *P<u32>(got.a);
                b->magic = 0x3fc;
                call_this(0x00460d40, G<u32>(0x0048525c), node->peer, (u32)b, *P<u32>(got.a) + 0x10, 1u);
                rt_call(0x00465cd0, (u32)b);
                node->step = 1;
                return;
            }
            call_import(0x004770a0, node->file);
            node->file = 0;
            rt_call(0x00465cd0, (u32)b);
            if (prev != 0) {
                prev->next = node->next;
                rt_call(0x00465cd0, (u32)node);
                node = prev;
                goto advance;
            }
            self->files = node->next;
            rt_call(0x00465cd0, (u32)node);
            node = SendFileRef((u32)self->files);
            continue;
        }
        case 1: {
            SendBlockRef b = SendBlockRef(rt_call(0x00465ce0, 0x7fecu));
            if (call_import(0x004770bc, node->file, (u32)b + 0xd, 0x7fdcu, got.a, 0u) != 0) {
                if (*P<u32>(got.a) > 0) {
                    b->id = node->id;
                    b->kind = 1;
                    b->block = ++node->blocks;
                    b->size = *P<u32>(got.a);
                    b->magic = 0x3fc;
                    call_this(0x00460d40, G<u32>(0x0048525c), node->peer, (u32)b, *P<u32>(got.a) + 0x10, 1u);
                    rt_call(0x00465cd0, (u32)b);
                    return;
                }
                node->step = 2;
                call_import(0x004770a0, node->file);
                node->file = 0;
                rt_call(0x00465cd0, (u32)b);
                goto advance;
            }
            call_import(0x004770a0, node->file);
            node->file = 0;
            rt_call(0x00465cd0, (u32)b);
            if (prev != 0) {
                prev->next = node->next;
                rt_call(0x00465cd0, (u32)node);
                node = prev;
                goto advance;
            }
            self->files = node->next;
            rt_call(0x00465cd0, (u32)node);
            node = SendFileRef((u32)self->files);
            continue;
        }
        default: {
            call_this(0x00445510, G<u32>(0x004fd3b0), (s16)node->number, 4u, path.a);
            SendBlockRef b = SendBlockRef(rt_call(0x00465ce0, 0x410u));
            node->file = call_import(0x004770b4, path.a, 0x80000000u, 1u, 0u, 4u, 0x8000000u, 0u);
            if (node->file == 0xffffffff) {
                node->file = 0;
                rt_call(0x00465cd0, (u32)b);
                b = 0;
                if (prev != 0) {
                    prev->next = node->next;
                    rt_call(0x00465cd0, (u32)node);
                    node = prev;
                } else {
                    self->files = node->next;
                    rt_call(0x00465cd0, (u32)node);
                    node = SendFileRef((u32)self->files);
                    continue;
                }
            }
            if (call_import(0x004770bc, node->file, (u32)b + 0xd, 0x400u, got.a, 0u) != 0) {
                b->id = node->id;
                b->kind = 2;
                b->block = ++node->blocks;
                b->size = *P<u32>(got.a);
                b->magic = 0x3fc;
                call_this(0x00460d40, G<u32>(0x0048525c), node->peer, (u32)b, *P<u32>(got.a) + 0x10, 1u);
                rt_call(0x00465cd0, (u32)b);
            }
            call_import(0x004770a0, node->file);
            node->file = 0;
            call_this(0x004451a0, G<u32>(0x004fd3b0), 4u, (s16)node->number);
            if (prev != 0) {
                prev->next = node->next;
                rt_call(0x00465cd0, (u32)node);
                return;
            }
            self->files = node->next;
            rt_call(0x00465cd0, (u32)node);
            node = SendFileRef((u32)self->files);
            prev = 0;
            continue;
        }
        }
    advance:
        prev = node;
        node = SendFileRef(node->next);
    }
}
DECOMP_THISCALL(0x00439df0, SendQueue_Run);

// 0043a140 Receiver_Block: the message-and-drop tail is
// written out in each place it happens. Case 0's "already started" path has its own copy: C2's
// tail merge then moves that copy's free label between case 1's and the create-failed copy's, so
// case 1's copy (A) shares only its else arm with the create-failed one, as in the original.
// Two STAND-IN second reads of t->handle (`if (h == 0) { }`) stay: they take the
// default case's last CloseHandle and case 1's out-of-sequence one out of the scratch rotation. Each sits in a
// one-pass loop on a variable: a bare empty test survives only in the first function compiled in a file.
// A game pointer read as a plain C pointer that is null when the game's is 0 (on the Mac a
// P<T>'s n() of 0 is the arena's base, not null).
#ifdef __clang__
#define RAW_PTR(T, x) ((u32)(x) != 0 ? (T*)(g_arena + (u32)(x)) : (T*)0)
#else
#define RAW_PTR(T, x) ((T*)(x))
#endif
#pragma pack(1)
struct Transfer {
    u8 pad0[6];
    u16 id;             // +06h
    u8 x08;             // +08h
    u8 pad9;
    u16 x0a;            // +0Ah
    u32 handle;         // +0Ch
    u8 pad10[2];
    u16 count;          // +12h
    u8 pad14[4];
    u32 next;           // +18h
};
struct Block {
    u32 x0;
    u32 size;
    u16 id;
    u16 seq;
    u8 kind;
    u8 data[1];
};
#pragma pack()
struct Receiver {
    u8 pad0[0x2c];
    u32 list;
};
// 0043a140: takes a received file block (kind 0 first, 1 interim, else final): finds its
// transfer by id; the first block creates the file (name 00445400) and writes, an interim block
// in sequence appends, the final one writes the file named by 00445510. Out of sequence, on a
// failed write and after the final block it posts message 18h and drops the transfer.
static void Receiver_Block(P<Receiver> self, P<Block> m, u32 unused) {
    StackBuf name(0x504);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(name.a + 1, 0, 0x503);
    Transfer* prev = 0;
    Transfer* t;
    StackVar<u32> written;
    *P<u32>(written.a) = 0;
    u32* msg;
    u32 mem;
    switch (m->kind) {
    default:
        for (t = RAW_PTR(Transfer, self->list); t != 0; t = RAW_PTR(Transfer, t->next)) {
            if (t->id == m->id) {
                if (t->handle != 0) {
                    call_import(0x004770a0, t->handle);
                    t->handle = 0;
                }
                break;
            }
            prev = t;
        }
        if (t == 0) return;
        t->count++;
        if (t->count != m->seq) {
            call_import(0x00477090, 0x0047ea48u);
            call_import(0x004770a0, t->handle);
            goto closed;
        }
        call_this(0x00445510, G<u32>(0x004fd3b0), (u16)t->id, 5u, name.a);
        t->handle = call_import(0x004770b4, name.a, 0x40000000u, 1u, 0u, 1u, 0x8000000u, 0u);
        if (t->handle == 0xffffffff) goto failed;
        call_import(0x004770a4, t->handle, P<u8>(&m->data[0]), m->size, written.a, 0u);
        {
            u32 h = t->handle;  // STAND-IN: a second use keeps h out of the scratch rotation
            s32 once = 0; do { if (h == 0) { } } while (once);
            call_import(0x004770a0, h);
        }
        goto failed;
    case 1:
        for (t = RAW_PTR(Transfer, self->list); t != 0; t = RAW_PTR(Transfer, t->next)) {
            if (t->id == m->id) {
                t->count++;
                if (t->count != m->seq) {
                    call_import(0x00477090, 0x0047ea08u);
                    {
                        u32 h = t->handle;  // STAND-IN: as above
                        s32 once = 0; do { if (h == 0) { } } while (once);
                        call_import(0x004770a0, h);
                    }
                    t->handle = 0;
                    {
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) {
                *P<u32>(mem + 8) = 0;
                *P<u32>(mem + 0x18) = 0;
                msg = P<u32>(mem).n();
            } else {
                msg = 0;
            }
            goto send;
        }
                }
                if (call_import(0x004770a4, t->handle, P<u8>(&m->data[0]), m->size, written.a, 0u) != 0) return;
                call_import(0x004770a0, t->handle);
            closed:
                t->handle = 0;
                {
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) {
                *P<u32>(mem + 8) = 0;
                *P<u32>(mem + 0x18) = 0;
                msg = P<u32>(mem).n();
            } else {
                msg = 0;
            }
            msg[0] = 0x18;
            msg[6] = 0;
            msg[4] = t->x0a;
            ((u8*)msg)[0x14] = t->x08;
            call_this(0x0043f140, G<u32>(0x004fd3ac), P<u32>(msg));
            if (prev != 0) prev->next = t->next;
            else self->list = t->next;
            rt_call(0x00465cd0, P<Transfer>(t));
        }
                return;
            }
            prev = t;
        }
        return;
    case 0:
        for (t = RAW_PTR(Transfer, self->list); t != 0; t = RAW_PTR(Transfer, t->next)) {
            if (t->id == m->id) {
                if (t->count != 0) {
                    call_import(0x00477090, 0x0047e9c8u);
                {
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) {
                *P<u32>(mem + 8) = 0;
                *P<u32>(mem + 0x18) = 0;
                msg = P<u32>(mem).n();
            } else {
                msg = 0;
            }
            msg[0] = 0x18;
            msg[6] = 0;
            msg[4] = t->x0a;
            ((u8*)msg)[0x14] = t->x08;
            call_this(0x0043f140, G<u32>(0x004fd3ac), P<u32>(msg));
            if (prev != 0) prev->next = t->next;
            else self->list = t->next;
            rt_call(0x00465cd0, P<Transfer>(t));
        }
                return;
                } else {
                    call_this(0x00445400, G<u32>(0x004fd3b0), (u16)t->id, 5u, name.a);
                    t->handle = call_import(0x004770b4, name.a, 0x40000000u, 1u, 0u, 1u, 0x8000000u, 0u);
                    if (t->handle == 0xffffffff) goto drop;
                        if (call_import(0x004770a4, t->handle, P<u8>(&m->data[0]), m->size, written.a, 0u) != 0) return;
                        call_import(0x004770a0, t->handle);
                    failed:
                        t->handle = 0;
                        {
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) {
                *P<u32>(mem + 8) = 0;
                *P<u32>(mem + 0x18) = 0;
                msg = P<u32>(mem).n();
            } else {
                msg = 0;
            }
            send:
            msg[0] = 0x18;
            msg[6] = 0;
            msg[4] = t->x0a;
            ((u8*)msg)[0x14] = t->x08;
            call_this(0x0043f140, G<u32>(0x004fd3ac), P<u32>(msg));
            if (prev != 0) prev->next = t->next;
            else self->list = t->next;
            rt_call(0x00465cd0, P<Transfer>(t));
        }
                        return;
                }
            drop:
                {
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) {
                *P<u32>(mem + 8) = 0;
                *P<u32>(mem + 0x18) = 0;
                msg = P<u32>(mem).n();
            } else {
                msg = 0;
            }
            msg[0] = 0x18;
            msg[6] = 0;
            msg[4] = t->x0a;
            ((u8*)msg)[0x14] = t->x08;
            call_this(0x0043f140, G<u32>(0x004fd3ac), P<u32>(msg));
            if (prev != 0) prev->next = t->next;
            else self->list = t->next;
            rt_call(0x00465cd0, P<Transfer>(t));
        }
                return;
            }
            prev = t;
        }
        return;
    }
}
DECOMP_THISCALL(0x0043a140, Receiver_Block);

// 0043a4b0: posts message 17h (item `item`, value `value`) to the game's message queue
// (0043f140 on 004FD3AC) and, when the item belongs to the current player (byte +8 =
// the player number at 004FD3AC+7D0h), takes the entry with its number (+4) out of the
// pending list at +14h (next at +70h, id at +7Ah), turns it by a quarter (the angle at
// +74h goes 0 -> 0B4h -> 0 and 5Ah -> 10Eh -> 5Ah), sets its owner (+7Ch), clears +88h
// and posts message 11h for it.
static void Game_ClaimPending(P<u8> self, P<u8> item, u32 value) {
    P<u32> msg = rt_call(0x00465ce0, 0x1cu);
    if (msg != 0) {
        msg[2] = 0;
        msg[6] = 0;
    } else {
        msg = 0u;
    }
    msg[0] = 0x17;
    msg[2] = item;
    msg[4] = value;
    call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
    if (*P<u8>(item + 8) == *P<u32>(G<u32>(0x004fd3ac) + 0x7d0)) {
        for (P<u8> e = *P<u32>(self + 0x14); e != 0; e = *P<u32>(e + 0x70)) {
            if (*P<u16>(e + 0x7a) == *P<u32>(item + 4)) {
                *P<u32>(self + 0x14) = *P<u32>(e + 0x70);
                u32 angle = *P<u16>(e + 0x74);
                *P<u32>(e + 0x70) = 0;
                switch ((s32)angle) {
                case 0: *P<u16>(e + 0x74) = 0xb4; break;
                case 0x5a: *P<u16>(e + 0x74) = 0x10e; break;
                case 0xb4: *P<u16>(e + 0x74) = 0; break;
                case 0x10e: *P<u16>(e + 0x74) = 0x5a; break;
                }
                u32 owner = *P<u32>(G<u32>(0x004fd3ac) + 0x7d0);
                *P<u8>(e + 0x7c) = owner;
                msg = rt_call(0x00465ce0, 0x1cu);
                if (msg != 0) {
                    msg[2] = 0;
                    msg[6] = 0;
                } else {
                    msg = 0u;
                }
                msg[0] = 0x11;
                msg[2] = e;
                *P<u8>(e + 0x88) = 0;
                call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
                break;
            }
        }
    }
}
DECOMP_THISCALL(0x0043a4b0, Game_ClaimPending);
#pragma pack(1)
struct PostMsg {  // a 1Ch-byte message
    u32 type;
    u32 pad4;
    u32 a;  // +8
    u32 b;  // +0Ch
    u32 c;  // +10h
    u8 d;  // +14h
    u8 pad15[3];
    u32 next;  // +18h
};
struct PlayerNode {  // an entry of the handle list at +2Ch
    s32 id;  // +0
    u32 pad4;
    u8 kind;  // +8
    u8 pad9;
    u16 num;  // +0Ah
    u32 handle;  // +0Ch
    u32 pad10[2];
    P<PlayerNode> next;  // +18h
};
#pragma pack()

// A message as new builds it: +8 and next (+18h) cleared.
static P<PostMsg> PostMsg_Construct(P<PostMsg> self) {
    self->a = 0;
    self->next = 0;
    return self;
}

// 0043a5c0: removes player `player` from the game: asks 0043d230 (on 004FD3AC) for its
// slot, resets the current-player field (+10h) to 1 when it was that player, runs 0043a6d0
// and 0043b770, then takes every entry for that player out of the handle list at +2Ch
// (id at +0, next at +18h, handle at +0Ch, closed here; posts message 18h with its
// fields and frees it) and finally posts message 0Bh.
static void Game_RemovePlayer(P<u8> self, s32 player) {
    P<PlayerNode> prev = 0u;
    u32 slot = call_this(0x0043d230, G<u32>(0x004fd3ac), player);
    if (player == *P<s32>(self + 0x10)) *P<u32>(self + 0x10) = 1;
    call_this(0x0043a6d0, self, slot);
    call_this(0x0043b770, self, player);
    P<PlayerNode> e = *P<u32>(self + 0x2c);
    while (e != 0) {
        if (e->id == player) {
            if (prev != 0) prev->next = e->next;
            else *P<u32>(self + 0x2c) = e->next;
            u32 h = e->handle;
            e->next = 0u;
            if (h != 0) {
                call_import(0x004770a0, h);
                e->handle = 0;
            }
            P<PostMsg> msg = new_object(0x1c, PostMsg_Construct);
            msg->type = 0x18;
            msg->next = 0;
            msg->c = e->num;
            msg->d = e->kind;
            call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
            rt_call(0x00465cd0, (u32)e);
            prev = 0u;
            e = *P<u32>(self + 0x2c);
        } else {
            prev = e;
            e = e->next;
        }
    }
    P<PostMsg> msg = new_object(0x1c, PostMsg_Construct);
    msg->type = 0x0b;
    msg->a = 0;
    msg->b = player;
    call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
}
DECOMP_THISCALL(0x0043a5c0, Game_RemovePlayer);

// 0043a6d0: takes every entry of player `who` (+78h) out of the chain at +1Ch
// (chained through +70h). When `who` is the current player (+7D0h of the object in
// 004fd3ac) the entry is put at the front of the chain at +14h with its byte at +7Ch set to
// that player; otherwise it is deleted (virtual destructor, flag 1).
static void Obj_MoveEntriesOf(P<u8> self, u32 who) {
    u32 current = *P<u32>(G<u32>(0x004fd3ac) + 0x7d0);
    P<u8> prev = 0u;
    P<u8> e = *P<u32>(self + 0x1c);
    while (e != 0) {
        if (*P<u8>(e + 0x78) == who) {
            if (prev != 0) {
                *P<u32>(prev + 0x70) = *P<u32>(e + 0x70);
                if (who == current) {
                    e[0x7c] = (u8)current;
                    *P<u32>(e + 0x70) = *P<u32>(self + 0x14);
                    *P<u32>(self + 0x14) = e;
                    e = *P<u32>(prev + 0x70);
                } else {
                    if (e != 0) call_virtual(e, 0x00, 1u);
                    e = *P<u32>(prev + 0x70);
                }
            } else {
                *P<u32>(self + 0x1c) = *P<u32>(e + 0x70);
                if (who == current) {
                    e[0x7c] = (u8)current;
                    *P<u32>(e + 0x70) = *P<u32>(self + 0x14);
                    *P<u32>(self + 0x14) = e;
                    e = *P<u32>(self + 0x1c);
                } else {
                    if (e != 0) call_virtual(e, 0x00, 1u);
                    e = *P<u32>(self + 0x1c);
                }
            }
        } else {
            prev = e;
            e = *P<u32>(e + 0x70);
        }
    }
}
DECOMP_THISCALL(0x0043a6d0, Obj_MoveEntriesOf);

// 0043a760: builds the address text and protocol for a connection and hands them to
// 0045f390 with the stored port (value 7AB7h by default). With a live connection (flag
// byte set) the protocol is the value at +1Ch of the global 004FD3A8 (its number at +20h
// written as digits when it is 3); otherwise in mode 1 of the global 004FD3AC the fixed
// server name is read from the configuration (protocol 2 by default), else the kind at +28h
// picks the name text at +2Ch or +6Ch, or the number at +ACh as digits.
static void Connection_Open(P<u8> self, u32 unused) {
    StackBuf addr(1024);
    *P<u8>(addr.a) = G<u8>(0x004851d0);
    mem_set(addr.a + 1, 0, 0x3ff);
    u32 port = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047eab0u, 0x0047eac0u, 0x7ab7u);
    u32 proto;
    if (*P<u8>(G<u32>(0x0048525c)) != 0) {
        if (*P<u32>(G<u32>(0x004fd3a8) + 0x1c) == 3) rt_call(0x00467ea0, *P<u32>(G<u32>(0x004fd3a8) + 0x20), addr.a, 10u);
        proto = *P<u32>(G<u32>(0x004fd3a8) + 0x1c);
    } else if (*P<u32>(G<u32>(0x004fd3ac) + 0x7c4) != 1) {
        switch (*P<u32>(G<u32>(0x004fd3a8) + 0x28)) {
        case 1:
            str_copy(addr.a, G<u32>(0x004fd3a8) + 0x2c);
            break;
        case 2:
            str_copy(addr.a, G<u32>(0x004fd3a8) + 0x6c);
            break;
        case 3:
            rt_call(0x00467ea0, *P<u32>(G<u32>(0x004fd3a8) + 0xac), addr.a, 10u);
            break;
        }
        proto = *P<u32>(G<u32>(0x004fd3a8) + 0x28);
    } else {
        proto = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047eab0u, 0x0047eaa4u, 2u);
        call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047eab0u, 0x0047ea88u, 0x0047ea90u, addr.a, 0x400u);
    }
    call_this(0x0045f390, G<u32>(0x0048525c), proto, addr.a, port);
}
DECOMP_THISCALL(0x0043a760, Connection_Open);
struct NameNode {
    P<NameNode> next;  // +0
    u32 p4;
    P<u8> name;        // +8
};
struct ServerMsg {
    u32 kind;          // +0
    u32 p4;
    u32 data;          // +8
    u8 pad0c[0xc];
    u32 x18;           // +18h
};
// Does the connection have a server list (count at +1588h)?
static inline bool Conn_HasList(u32 conn) { return *P<u32>(conn + 0x1588) != 0; }
// A new message: its data (+8) and +18h cleared.
static P<ServerMsg> ServerMsg_Init(P<ServerMsg> self) {
    self->data = 0;
    self->x18 = 0;
    return self;
}

// 0043a8b0: builds the list of server names other than the configured one (the
// "LEGO International Train Server" text) from the connection's list (head from 0045f090 when the
// count at +1588h is set; entries: next at +0, name at +8) as fresh nodes of 12 bytes with their own
// 256-byte name copies, and posts it in a message of kind 2 (0043f140 of the global 004FD3AC).
static void Servers_Post(P<u8> self, u32 req) {
    StackBuf cfg(256);
    P<NameNode> cur;
    if (!Conn_HasList(G<u32>(0x0048525c))) cur = 0u;
    else cur = call_this(0x0045f090, G<u32>(0x0048525c), 0u);
    call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047eab0u, 0x0047e73cu, 0x0047eac8u, cfg.a, 0x100u);
    P<NameNode> head = 0u;
    P<NameNode> tail = 0u;
    while (cur != 0) {
        if (str_cmp(cur->name, cfg.a) == 0) { cur = cur->next; continue; }
        P<NameNode> node = rt_call(0x00465ce0, 0xcu);
        node->next = 0u;
        node->name = 0u;
        if (tail != 0) tail->next = node;
        else head = node;
        if (cur->name != 0) {
            node->name = rt_call(0x00465ce0, 0x100u);
            str_copy(node->name, cur->name);
        }
        cur = cur->next;
        tail = node;
    }
    P<ServerMsg> msg = new_object(0x1c, ServerMsg_Init);
    msg->kind = 2;
    msg->data = head;
    call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
}
DECOMP_THISCALL(0x0043a8b0, Servers_Post);

static inline bool IsSet(u32 v) { return v != 0; }

// 0043aa00: connects the network session (0048525C) to the server: builds the server
// name (from the player name when the session's first byte is set, else from the
// configuration), tries up to three times and posts message 3 (connected, with the
// session's +924h) on success; when there is no session data, or it fails, posts
// message 5. Returns whether it connected.
static bool Net_ConnectToServer(P<u8> self) {
    if (self[0xd] != 0 || G<u32>(0x0048525c) == 0) return false;
    P<u32> msg;
    if (!IsSet(*P<u32>(G<u32>(0x0048525c) + 0x1588))) {
        msg = rt_call(0x00465ce0, 0x1cu);
        if (msg != 0) {
            msg[2] = 0;
            msg[6] = 0;
        } else {
            msg = 0u;
        }
        msg[0] = 5;
        msg[2] = 0;
        call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
        return false;
    }
    *P<u32>(self + 0x10) = 0;
    StackBuf line(256);
    StackBuf cfg(1024);
    if (*P<u8>(G<u32>(0x0048525c)) != 0) {
        call_import(0x00477370, line.a, 0x0047eae8u, *P<u32>(*P<u32>(G<u32>(0x004fd378) + 0x220) + 0xfc), G<u32>(0x004aa4a8) + 6);
        call_this(0x0045e730, G<u32>(0x0048525c), G<u32>(0x004aa4a8) + 6, line.a, 0u);
    } else if (*P<u32>(G<u32>(0x004fd3ac) + 0x7c4) != 1) {
        call_this(0x0045e730, G<u32>(0x0048525c), G<u32>(0x004aa4a8) + 6, *P<u32>(*P<u32>(G<u32>(0x004fd378) + 0x220) + 0xf8), 0u);
    } else {
        call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047eab0u, 0x0047e73cu, 0x0047eac8u, cfg.a, 0x400u);
        call_this(0x0045e730, G<u32>(0x0048525c), G<u32>(0x004aa4a8) + 6, cfg.a, 0u);
        if (*P<u8>(G<u32>(0x0048525c) + 0xd50) == 0) {
            call_import(0x004770c4, 1000u);
            call_this(0x0045e730, G<u32>(0x0048525c), G<u32>(0x004aa4a8) + 6, cfg.a, 0u);
        }
        if (*P<u8>(G<u32>(0x0048525c) + 0xd50) == 0) {
            call_import(0x004770c4, 2000u);
            call_this(0x0045e730, G<u32>(0x0048525c), G<u32>(0x004aa4a8) + 6, cfg.a, 0u);
        }
    }
    if (*P<u8>(G<u32>(0x0048525c) + 0xd50) == 0) {
        msg = rt_call(0x00465ce0, 0x1cu);
        if (msg != 0) {
            msg[2] = 0;
            msg[6] = 0;
        } else {
            msg = 0u;
        }
        msg[0] = 5;
        msg[2] = 0;
        call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
        return false;
    }
    msg = rt_call(0x00465ce0, 0x1cu);
    if (msg != 0) {
        msg[2] = 0;
        msg[6] = 0;
    } else {
        msg = 0u;
    }
    msg[0] = 3;
    msg[2] = 0;
    msg[3] = *P<u32>(G<u32>(0x0048525c) + 0x924);
    call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
    return true;
}
DECOMP_THISCALL(0x0043aa00, Net_ConnectToServer);

// 0043ac10: shuts down the network helper object in 0048525c (message 3FDh to
// peers first when its flag +0D50h is set and the state at +7C4h is 2), then, in
// state 2 or 0, deletes every entry of the chains at +14h, +18h and +1Ch
// (chained through +70h). Returns true.
static bool Obj_ShutDown(P<u8> self) {
    StackBuf msg(4);
    if (G<u32>(0x0048525c) != 0) {
        if (*P<u8>(G<u32>(0x0048525c) + 0xd50) != 0 && *P<u32>(G<u32>(0x004fd3ac) + 0x7c4) == 2) {
            *P<u16>(msg.a) = 0x3fd;
            call_this(0x00460d40, G<u32>(0x0048525c), 0u, msg.a, 4u, 1u);
            call_import(0x004770c4, 10u);
        }
        call_this(0x0045fc30, G<u32>(0x0048525c));
        u32 obj = G<u32>(0x0048525c);
        if (obj != 0) {
            call_this(0x0045e5a0, obj);
            rt_call(0x00465cd0, obj);
        }
        G<u32>(0x0048525c) = 0;
    }
    s32 state = *P<s32>(G<u32>(0x004fd3ac) + 0x7c4);
    if (state == 2 || state == 0) {
        P<u32> e = *P<u32>(self + 0x14);
        while (e != 0) {
            *P<u32>(self + 0x14) = e[0x1c];
            if (e != 0) call_virtual(e, 0x00, 1u);
            e = *P<u32>(self + 0x14);
        }
        e = *P<u32>(self + 0x18);
        while (e != 0) {
            *P<u32>(self + 0x18) = e[0x1c];
            if (e != 0) call_virtual(e, 0x00, 1u);
            e = *P<u32>(self + 0x18);
        }
        e = *P<u32>(self + 0x1c);
        while (e != 0) {
            *P<u32>(self + 0x1c) = e[0x1c];
            if (e != 0) call_virtual(e, 0x00, 1u);
            e = *P<u32>(self + 0x1c);
        }
    }
    return true;
}
DECOMP_THISCALL(0x0043ac10, Obj_ShutDown);

struct HeldCell { u32 first; u8 pad[0x48]; };
struct HeldGame {
    u8 p0[0xc];
    s32 width;          // +0Ch
    u8 p1[0x518 - 0x10];
    HeldCell cells[9];  // +518h
    u32 mode;           // +7C4h
    u8 p2[8];
    s32 pos;            // +7D0h
};
struct HeldObj { u32 vt; u32 val; u8 p0[0x68]; P<HeldObj> next; };
struct HeldRec { u32 p0[2]; P<HeldObj> obj; u32 p1; s32 angle; };
struct HeldOwner { u8 p0[0x18]; P<HeldObj> chain; };

// Hands the object to the cell's entry (0043ae20); when it refuses, appends it to the chain.
// The 0043cc40 call written once after the if/else (VC5 copies it into each arm, as the original).
static inline void Owner_Take(P<HeldOwner> self, u32 first, P<HeldObj> obj, s32 angle) {
    if (!call_this<bool>(0x0043ae20, self, first, obj, angle, 0u)) {
        P<HeldObj> last = self->chain;
        if (last != 0) {
            while (last->next != 0) last = last->next;
            obj->next = 0u;
            last->next = obj;
        } else {
            obj->next = 0u;
            self->chain = obj;
        }
        call_this(0x0043cc40, self);
    }
}

// The game state at 004FD3AC, read again at each use (a `game` local puts it in EDX, not EDI).
static inline P<HeldGame> Game() { return G<u32>(0x004fd3ac); }

// 0043ad00: places the object held at +8 of a record. Outside mode 2 (global 004FD3AC, +7C4h)
// or when the object's value at +4 is 1, the object is deleted and cleared. Otherwise the cell
// next to the global's position (+7D0h, moved by 1 or by the width at +0Ch, by the record's
// angle at +10h) is looked up (cells at +518h, 4Ch bytes each); if the cell holds an entry
// 0043ae20 is tried and, when it refuses, the object is appended to the chain at +18h (next
// link at +70h) and 0043cc40 runs; with no entry 0043b8c0 takes it.
static void Obj_PlaceHeld(P<HeldOwner> self, P<HeldRec> rec) {
    P<HeldObj> obj = rec->obj;
    s32 angle = rec->angle;
    if (Game()->mode != 2) {
        if (obj != 0) call_virtual(obj, 0x00, 1u);
        rec->obj = 0u;
        return;
    }
    if (obj->val == 1) {
        if (obj != 0) call_virtual(obj, 0x00, 1u);
        rec->obj = 0u;
        return;
    }
    s32 pos = Game()->pos;
    s32 cell;
    switch (angle) {
    case 0:
        cell = pos - Game()->width;
        break;
    case 0x5a:
        cell = pos + 1;
        break;
    case 0xb4:
        cell = Game()->width + pos;
        break;
    case 0x10e:
        cell = pos - 1;
        break;
    default:
        cell = 0;
        break;
    }
    P<HeldCell> slot;
    if (cell >= 0) slot = &Game()->cells[cell];
    else slot = P<HeldCell>(0u);
    if (slot->first <= 0u) {
        call_this(0x0043b8c0, self, obj, angle, cell);
        return;
    }
    Owner_Take(self, slot->first, obj, angle);
}
DECOMP_THISCALL(0x0043ad00, Obj_PlaceHeld);

// A train on the layout as 0043ae20 moves it: parts (engine at +10h, cars after), the
// number of cars at +0Ch, next in a list at +70h, facing angle at +74h.
struct Train43a {
    u32 vtable;
    u32 remote;     // +4
    u32 id;         // +8
    u16 cars;       // +0C
    u16 fe;
    u32 parts[4];   // +10
    u8 pad20[0x58 - 0x20];
    u16 track;      // +58
    u8 pad5a[0x70 - 0x5a];
    u32 next;       // +70
    u16 angle;      // +74
    u16 f76;
    u8 kind;        // +78
    u8 f79;
    u16 speed;      // +7A
    u8 owner;       // +7C
    u8 pad7d[0x88 - 0x7d];
    u8 moving;      // +88
    u8 f89;
    u8 placed;      // +8A
};

// The owner of the train lists: parked at +14h, waiting at +18h.
struct Yard43a {
    u8 pad[0x14];
    u32 parked;     // +14
    u32 waiting;    // +18
};

struct Blob39c { u32 d[0xe7]; };

// One part of a train message, 3A8h bytes.
struct MsgPart43a {
    u32 id;         // +0
    u32 model;      // +4
    u8 has;         // +8
    u8 p9[3];
    Blob39c data;   // +C
};

// The train message sent over the network, B1Ch bytes.
struct TrainMsg43a {
    u16 type;
    u16 f2;
    u16 angle;      // +4
    u16 speed;      // +6
    u16 track;      // +8
    u8 kind;        // +A
    u8 fb;
    u32 id;         // +C
    u32 engine;     // +10
    u8 count;       // +14
    u8 p15[3];
    MsgPart43a parts[3];  // +18
    u8 name[12];    // +B10
};

static P<u8> TrainMsg43a_Construct(P<u8> self) {
    member_array_ctor(0x0043b220, self + 0x18, 0x3a8, 3, 0x0043b230);
    return self;
}

// The angle turned half a circle.
static inline s32 Angle43a_Flip(s32 a) {
    switch (a) {
    case 0: return 0xb4;
    case 0x5a: return 0x10e;
    case 0xb4: return 0;
    case 0x10e: return 0x5a;
    }
    return a;
}

static inline void Train43a_Face(P<Train43a> t, s32 a) {
    t->angle = a;
    s32 b = a;
    switch (a) {
    case 0: b = 0xb4; break;
    case 0x5a: b = 0x10e; break;
    case 0xb4: b = 0; break;
    case 0x10e: b = 0x5a; break;
    }
    t->angle = b;
}

static inline u32 Own43a() { return *P<u32>(G<u32>(0x004fd3ac) + 0x7d0); }

static inline void Yard43a_Wait(P<Yard43a> self, P<Train43a> t) {
    if (self->waiting != 0) {
        P<Train43a> last = self->waiting;
        while (last->next != 0) last = last->next;
        t->next = 0;
        last->next = t;
    } else {
        t->next = 0;
        self->waiting = t;
    }
}

// 0043ae20: a train is handed to player `who`. For this machine's own player it turns and
// waits in the list at +18h; for another, its parts go out as a message (3F2h); if that fails
// the train turns, waits and each waiting train is posted as event 11h; else it is parked.
static bool Yard43a_Hand(P<Yard43a> self, u32 who, P<Train43a> train, s32 angle, u32 unused) {
    u32 mine = *P<u32>(G<u32>(0x004fd3ac) + 0x7d0);
    if (mine == call_this(0x0043d230, G<u32>(0x004fd3ac), who)) {
        Train43a_Face(train, Angle43a_Flip(angle));
        Yard43a_Wait(self, train);
        call_this(0x0043cc40, self);
        return true;
    }
    P<TrainMsg43a> msg = new_object(0xb1c, TrainMsg43a_Construct);
    *P<u32>(msg) = 0;
    msg->type = 0x3f2;
    msg->angle = angle;
    msg->speed = train->speed;
    msg->kind = train->kind;
    msg->track = train->track;
    msg->id = train->id;
    msg->engine = call_this(0x0040e0d0, train->parts[0]);
    msg->count = 0;
    str_copy(P<u8>(msg->name), train->parts[0] + 0x7c);
    for (angle = 1; angle <= train->cars; angle++) {
        if (train->parts[angle] != 0) {
            msg->parts[msg->count].id = call_this(0x0040e0d0, train->parts[angle]);
            msg->parts[msg->count].model = *P<u32>(train->parts[angle] + 0x42c);
            u32 data = call_this(0x0040d750, train->parts[angle]);
            if (data != 0) {
                msg->parts[msg->count].has = 1;
                msg->parts[msg->count].data = *P<Blob39c>(data);
            } else {
                msg->parts[msg->count].has = 0;
            }
            msg->count++;
        }
    }
    if (call_this(0x00460d40, G<u32>(0x0048525c), who, msg, 0xb1cu, 1u) == 0) {
        if (msg != 0) {
            delete_member_array(msg, 0x18, 3, 0x3a8, 0x0043b230);
        }
        s32 a = train->angle;
        train->angle = a;
        switch (a) {
        case 0: a = 0xb4; break;
        case 0x5a: a = 0x10e; break;
        case 0xb4: a = 0; break;
        case 0x10e: a = 0x5a; break;
        }
        train->angle = a;
        Yard43a_Wait(self, train);
        while (self->waiting != 0) {
            u32 mem = rt_call(0x00465ce0, 0x1cu);
            P<u32> ev;
            if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;
            ev[0] = 0x11;
            ev[2] = self->waiting;
            *P<u8>(self->waiting + 0x88) = 0;
            P<Train43a> w = self->waiting;
            w->owner = Own43a();
            w->next = 0;
            w->moving = 0;
            self->waiting = P<Train43a>(self->waiting)->next;
            call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
        }
        return true;
    }
    if (msg != 0) {
        delete_member_array(msg, 0x18, 3, 0x3a8, 0x0043b230);
    }
    train->owner = call_this(0x0043d230, G<u32>(0x004fd3ac), who);
    u32 remote = train->remote;
    train->placed = 0;
    if (remote == 0) {
        train->next = self->parked;
        self->parked = train;
    } else {
        train->moving = 1;
        if (train != 0) call_virtual(train, 0, 1u);
    }
    return true;
}
DECOMP_THISCALL(0x0043ae20, Yard43a_Hand);

// 0043b220: the sub-object at +0Ch is constructed by 00442850; returns this.
static u32 Obj_InitMember0C(u32 self) {
    call_this(0x00442850, self + 0xc);
    return self;
}
DECOMP_THISCALL(0x0043b220, Obj_InitMember0C);

// 0043b230: the sub-object at +0Ch gets its vtable (00442a00).
static void Obj_InitMember0C_NoRet(u32 self) { call_this(0x00442a00, self + 0xc); }
DECOMP_THISCALL(0x0043b230, Obj_InitMember0C_NoRet);
#pragma pack(1)
struct Chars21 {
    u8 c[21];
};
struct Chars20 {
    u8 c[20];
};
struct Bytes80 {
    u8 b[80];
};
struct Slots300 {
    u8 b[0x300];
};
struct CarSetup {  // a car's settings (39Ch bytes, made by 00442850, destroyed by 00442A00)
    u32 vtable;
    u16 kind;  // +4
    u16 pad_6;
    u32 f8;  // +8
    u32 fc;  // +Ch
    Chars21 name;  // +10h: the owner player's name
    Chars20 target;  // +25h: the receiving player's name
    u8 pad_39;
    s16 link;  // +3Ah: the network link id, 0 for none
    u32 f3c;  // +3Ch
    u8 f40;
    u8 f41;
    u8 f42;
    Bytes80 f43;  // +43h
    u8 f93;
    u8 f94;
    u8 f95;
    Slots300 slots;  // +96h
    u8 pad_396[2];
    u32 f398;  // +398h
};
struct CarEntry {  // 3A8h bytes
    u32 a;
    u32 b;
    bool used;  // +8
    u8 pad_9[3];
    CarSetup setup;  // +Ch
};
struct TrainRecord {  // a train as saved or sent
    u32 f0;
    u16 number;  // +4
    u16 id;  // +6
    s16 f8;  // +8
    u8 owner;  // +Ah
    u8 pad_b;
    u32 fc;  // +Ch
    u32 f10;  // +10h
    u8 count;  // +14h: cars used
    u8 pad_15[3];
    CarEntry cars[3];  // +18h
    u8 tail[4];  // +B10h
};
struct Train {  // 94h bytes, made by 0044BE50
    u32 vtable;
    u32 f4;  // +4
    u32 f8;  // +8
    u32 fc;
    u32 engine;  // +10h: an object with a vtable
    u32 cars[0x17];  // +14h
    P<Train> next;  // +70h
    u16 number;  // +74h
    u16 pad_76;
    u8 owner;  // +78h
    u8 pad_79;
    u16 id;  // +7Ah
    u8 player;  // +7Ch
    u8 pad_7d[0x88 - 0x7d];
    u8 f88;
    u8 links;  // +89h
    u8 f8a;
};
struct PlayerSlot {  // 4Ch bytes at 518h in the game state
    u32 address;
    u8 f4;
    u8 name[0x47];  // +5
};
struct GameState {  // the game state 004FD3AC
    u8 pad_0[8];
    s32 count;  // +8: player slots
    u8 pad_c[0x518 - 0xc];
    PlayerSlot players[8];  // +518h
    u8 pad_778[0x7d0 - 0x778];
    u32 me;  // +7D0h: this machine's player number
};
struct TrainLink {  // 1Ch bytes
    u32 address;
    u16 f4;
    u16 f6;
    u8 owner;  // +8
    u8 pad_9;
    u16 id;  // +Ah
    u32 fc;
    u8 f10;
    u8 pad_11;
    u16 f12;
    u32 f14;
    P<TrainLink> next;  // +18h
};
struct NetMsg8 {
    u16 type;
    u16 pad_2;
    s16 link;  // +4
    u16 port;  // +6
};
struct NetMsg10 {
    u16 type;
    u16 pad_2;
    u16 id;  // +4
    u8 owner;  // +6
    u8 player;  // +7
    u16 number;  // +8
};
#pragma pack()
struct TrainEvent {
    u32 kind;
    u32 f4;
    P<Train> train;  // +8
    u32 fc[3];
    u32 f18;
};
struct TrainList {
    u8 pad_0[0x14];
    P<Train> trains;  // +14h
    u8 pad_18[0x2c - 0x18];
    P<TrainLink> links;  // +2Ch
};

static inline u32 Game_Me() {
    return P<GameState>(G<u32>(0x004fd3ac))->me;
}

static P<TrainEvent> TrainEvent_Init(P<TrainEvent> self) {
    self->train = 0u;
    self->f18 = 0;
    return self;
}

// 0043b240: adds a train from a record (a load or another player): makes it (0044BE50) with the
// record's numbers, adds its cars (0044C220) and copies each used car's settings into it
// (0040D770); a car linked to another player gets a network link (message 3FBh to that player,
// a TrainLink on the list at 2Ch). A train of this machine's player replaces the old one with the
// same id. Then tells everyone (message 3F3h) and queues event 11h for it.
static void Trains_AddFromRecord(P<TrainList> self, P<TrainRecord> rec, u32) {
    LocalObject setup(0x39c, 0x00442850, 0x00442a00);
    P<CarSetup> cur = setup.a;
    P<PlayerSlot> to;
    P<Train> train = new_object(0x94, 0x0044be50, rec->f10, 2u, (u8)1, 1u);
    train->number = rec->number;
    train->id = rec->id;
    train->owner = rec->owner;
    call_this(0x0044d6c0, train, (s16)rec->f8);
    s32 n = 0;
    train->f8 = rec->fc;
    for (s32 i = 0; i < rec->count; i++) {
        P<CarEntry> e = &rec->cars[i];
        call_this(0x0044c220, train, e->a, e->b, (u8)1);
        if (e->used) {
            P<CarSetup> from = &e->setup;
            cur->kind = from->kind;
            cur->f8 = from->f8;
            cur->fc = from->fc;
            cur->name = from->name;
            cur->target = from->target;
            cur->link = from->link;
            cur->f3c = from->f3c;
            cur->f40 = from->f40;
            cur->f41 = from->f41;
            cur->f42 = from->f42;
            cur->f43 = from->f43;
            cur->f93 = from->f93;
            cur->f94 = from->f94;
            cur->f95 = from->f95;
            cur->slots = from->slots;
            cur->f398 = from->f398;
            if (cur->link != 0 && str_cmp(P<u8>(&cur->name.c[0]), call_this(0x0043d210, G<u32>(0x004fd3ac)) + 5) == 0) {
                P<NetMsg8> msg = rt_call(0x00465ce0, 8u);
                msg->type = 0x3fb;
                msg->link = cur->link;
                msg->port = call_this<u16>(0x00445f20, G<u32>(0x004fd3b0));
                to = 0u;
                for (s32 k = 0; k < P<GameState>(G<u32>(0x004fd3ac))->count; k++) {
                    if (P<GameState>(G<u32>(0x004fd3ac))->players[k].address != 0 && str_cmp(P<u8>(&P<GameState>(G<u32>(0x004fd3ac))->players[k].name[0]), P<u8>(&cur->target.c[0])) == 0) {
                        to = &P<GameState>(G<u32>(0x004fd3ac))->players[k];
                        break;
                    }
                }
                if (to != 0) {
                    call_this(0x00460d40, G<u32>(0x0048525c), to->address, msg, 8u, 1u);
                    cur->link = msg->port;
                    train->links++;
                    P<TrainLink> link = rt_call(0x00465ce0, 0x1cu);
                    link->address = to->address;
                    link->fc = 0;
                    link->f4 = msg->port;
                    link->f6 = msg->port;
                    link->f10 = 0;
                    link->f12 = 0;
                    link->next = 0u;
                    link->owner = train->owner;
                    link->id = train->id;
                    link->next = self->links;
                    self->links = link;
                } else {
                    cur->link = 0;
                }
                rt_call(0x00465cd0, msg);
            }
            call_this(0x0040d770, train->cars[n], setup.a);
            n++;
        }
    }
    call_virtual(train->engine, 0x34, (u32)rec + 0xb10);
    if (train->owner == P<GameState>(G<u32>(0x004fd3ac))->me) {
        train->f4 = 0;
        P<Train> prev = 0u;
        for (P<Train> t = self->trains; t != 0; t = t->next) {
            if (t->id == train->id) {
                if (prev != 0) prev->next = t->next;
                else self->trains = t->next;
                if (t != 0) call_virtual(t, 0, 1u);
                break;
            }
            prev = t;
        }
    }
    P<NetMsg10> note = rt_call(0x00465ce0, 0xau);
    note->type = 0x3f3;
    note->id = train->id;
    note->owner = train->owner;
    note->player = (u8)Game_Me();
    note->number = train->number;
    call_this(0x00460d40, G<u32>(0x0048525c), 0u, note, 0xau, 1u);
    rt_call(0x00465cd0, note);
    train->player = (u8)Game_Me();
    train->f8a = 0;
    P<TrainEvent> ev = new_object(0x1c, TrainEvent_Init);
    ev->kind = 0x11;
    ev->train = train;
    train->f88 = 0;
    call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
}
DECOMP_THISCALL(0x0043b240, Trains_AddFromRecord);

struct QMsg {
    u32 kind;  // 0
    u32 size;  // 4
    u32 data;  // 8
    u32 xc;  // C
    u32 x10;  // 10
    u8 b14;  // 14
    u8 b15;  // 15
    u8 pad16[2];
    u32 x18;  // 18
};
struct UEntry {
    u8 pad00[0x70];
    u32 next;  // 70
    u8 pad74[4];
    s8 kind;  // 78
    u8 pad79;
    s16 id;  // 7A
    u8 flag;  // 7C
    u8 pad7d[0xf];
    u32 value;  // 8C
};
struct URec {
    u8 pad0[4];
    s16 id;  // 4
    s8 kind;  // 6
    u8 flag;  // 7
    u16 extra;  // 8
};
struct UOwner {
    u8 pad0[0x14];
    u32 entries;  // 14
};
// A message as new builds it: data (+8) and +18h cleared.
static P<QMsg> QMsg_Construct(P<QMsg> self) {
    self->data = 0;
    self->x18 = 0;
    return self;
}

// 0043b6d0: finds the entry (list at +14h, chained through +70h) whose id (+7Ah)
// and kind (+78h) equal the ones in `rec` (+4, +6) and stores x at +8Ch and
// rec's byte +7 at +7Ch; then posts a kind 12h message describing rec.
static void Obj_UpdateEntryAndPost(P<UOwner> self, P<URec> rec, u32 x) {
    P<UEntry> e = self->entries;
    while (e != 0) {
        if (e->id == rec->id && e->kind == rec->kind) {
            e->value = x;
            e->flag = rec->flag;
            break;
        }
        e = e->next;
    }
    P<QMsg> m = new_object(0x1c, QMsg_Construct);
    m->data = 0;
    m->kind = 0x12;
    m->x10 = (u16)rec->id;
    m->b14 = rec->kind;
    m->b15 = rec->flag;
    m->size = rec->extra;
    call_this(0x0043f140, G<u32>(0x004fd3ac), m);
}
DECOMP_THISCALL(0x0043b6d0, Obj_UpdateEntryAndPost);

struct PendingUnit {  // an entry of the pending list (next at +70h)
    u8 pad0[0xc];
    u16 count;  // +0Ch
    u16 pad0e;
    u32 pad10;
    u32 parts[23];  // +14h
    P<PendingUnit> next;  // +70h
    u16 angle;  // +74h
    u16 pad76;
    u8 slotA;  // +78h
    u8 pad79[3];
    u8 owner;  // +7Ch
    u8 pad7d[0x88 - 0x7d];
    u8 flag88;  // +88h
    u8 pad89[3];
    s32 target;  // +8Ch
};
struct PendingHolder {  // the object whose +14h is the pending list head
    u8 pad0[0x14];
    P<PendingUnit> head;
};

// 0043b770: for the player `player` (0: the current one, slot at 004FD3AC+7D0h) in a
// mode-2 game (004FD3AC+7C4h): takes every pending entry belonging to that slot out of
// the list at +14h, turns its angle by a quarter (as in 0043a4b0), hands its slot to
// the current player, releases its parts (0040d770) and posts message 11h for it.
static void Game_ReleasePending(P<PendingHolder> self, s32 player) {
    if (*P<s32>(G<u32>(0x004fd3ac) + 0x7c4) == 2) {
        u32 slot;
        if (player != 0) slot = call_this(0x0043d230, G<u32>(0x004fd3ac), player);
        else slot = *P<u32>(G<u32>(0x004fd3ac) + 0x7d0);
        if ((s32)slot >= 0) {
            P<PendingUnit> e = self->head;
            while (e != 0) {
                if ((e->owner == slot && player != 0) || (e->slotA == slot && player == 0) || e->target == player) {
                    self->head = e->next;
                    u32 angle = e->angle;
                    e->next = 0u;
                    switch ((s32)angle) {
                    case 0: e->angle = 0xb4; break;
                    case 0x5a: e->angle = 0x10e; break;
                    case 0xb4: e->angle = 0; break;
                    case 0x10e: e->angle = 0x5a; break;
                    }
                    s32 n = 1;
                    u32 cur = *P<u32>(G<u32>(0x004fd3ac) + 0x7d0);
                    e->owner = cur;
                    if (e->count >= n) {
                        P<u32> part = &e->parts[0];
                        do {
                            call_this(0x0040d770, *part, 0u);
                            n++;
                            part++;
                        } while (n <= (s32)e->count);
                    }
                    P<u32> msg = rt_call(0x00465ce0, 0x1cu);
                    if (msg != 0) {
                        msg[2] = 0;
                        msg[6] = 0;
                    } else {
                        msg = 0u;
                    }
                    msg[0] = 0x11;
                    msg[2] = e;
                    e->flag88 = 0;
                    call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
                    e = self->head;
                } else {
                    e = e->next;
                }
            }
        }
    }
}
DECOMP_THISCALL(0x0043b770, Game_ReleasePending);
struct Pt16 {
    s16 x, y;
};

// A train on a lane (0043b8c0): next at +70h, direction words at +74h/+76h, its piece +78h/+7Ah, lane
// +7Ch, its cell +7Eh/+80h, the partial step +82h..+86h.
struct LaneTrain {
    u8 pad0[0x70];
    P<LaneTrain> next;  // +70h
    u16 heading;  // +74h
    u16 dir;  // +76h
    u8 b78;  // +78h
    u8 pad1;
    u16 w7a;  // +7Ah
    u8 lane;  // +7Ch
    u8 pad2;
    s16 cell_x, cell_y;  // +7Eh
    u8 step;  // +82h
    u8 pad3;
    s16 step_x, step_y;  // +84h
};
struct LanePlayer {  // 4Ch bytes
    u8 pad0[0x44];
    u32 link;  // +44h
    u8 pad48[0x4c - 0x48];
};
struct LaneGame {
    u8 pad0[0x518];
    LanePlayer players[9];  // +518h
    u8 pad7c4[0x7d4 - 0x7c4];
    u32 x7d4;  // +7D4h
};
struct LaneSet {
    u8 pad0[0x18];
    P<LaneTrain> waiting;  // +18h
    P<LaneTrain> leaving;  // +1Ch
};
struct LaneMsg {  // the 10-byte message 3F3h
    u16 type;
    u16 pad;
    u16 w4;
    u8 b6, b7;
    u16 dir;
};
typedef Pt16 XY16;

static inline P<LanePlayer> Lane_Player(s32 lane) {
    if (lane >= 0) return &G<P<struct LaneGame> >(0x004fd3ac)->players[lane];
    return (P<LanePlayer>)0u;
}
// 0043b8c0: hands `train` arriving with heading `angle` to lane `lane`: when the lane's player
// (004FD3AC +518h, 4Ch each) has no link (+44h) the train turns round and joins the end of the waiting
// list (+18h), then 0043CC40 runs. Otherwise it joins the leaving list (+1Ch) with that direction, a
// message 3F3h (piece, lane, direction) is sent (00460D40) and handled here (0043B6D0), and its cell
// becomes the neighbor across the edge (0041D950 etc. of 004A9990) with the step reset.
// DECOMP_PLAIN
static void Lane_TakeTrain(P<LaneSet> self, P<LaneTrain> train, s32 angle, s32 lane) {
    if (Lane_Player(lane)->link == 0) {
        u16 back = (u16)angle;
        train->heading = (u16)angle;
        switch (angle) {
        case 0: back = 0xb4; break;
        case 0x5a: back = 0x10e; break;
        case 0xb4: back = 0; break;
        case 0x10e: back = 0x5a; break;
        }
        train->heading = back;
        P<LaneTrain> last = self->waiting;
        if (last != 0) {
            while (last->next != 0) last = last->next;
            train->next = 0u;
            last->next = train;
            call_this(0x0043cc40, self);
            return;
        }
        train->next = 0u;
        self->waiting = train;
        call_this(0x0043cc40, self);
        return;
    }
    train->lane = (u8)lane;
    train->next = self->leaving;
    self->leaving = train;
    switch (angle) {
    case 0: train->dir = 0; break;
    case 0x5a: train->dir = 0x5a; break;
    case 0xb4: train->dir = 0xb4; break;
    case 0x10e: train->dir = 0x10e; break;
    }
    P<LaneMsg> msg = (P<LaneMsg>)rt_call(0x00465ce0, 10u);
    msg->type = 0x3f3;
    msg->w4 = train->w7a;
    msg->b6 = train->b78;
    msg->b7 = train->lane;
    msg->dir = (u16)angle;
    call_this(0x00460d40, G<u32>(0x0048525c), 0u, msg, 10u, 1u);
    call_this(0x0043b6d0, self, msg, G<P<struct LaneGame> >(0x004fd3ac)->x7d4);
    rt_call(0x00465cd0, msg);
    XY16 cell;
    cell.x = 0;
    cell.y = 0;
    switch (train->dir) {
    case 0:
        cell = call_this<Pt16>(0x0041d950, 0x004a9990u);
        cell.x++;
        cell.y--;
        break;
    case 0x5a:
        cell = call_this<Pt16>(0x0041d920, 0x004a9990u);
        cell.y++;
        cell.x++;
        break;
    case 0xb4:
        cell = call_this<Pt16>(0x0041d980, 0x004a9990u);
        cell.x++;
        cell.y++;
        break;
    case 0x10e:
        cell = call_this<Pt16>(0x0041d8f0, 0x004a9990u);
        cell.y++;
        cell.x--;
        break;
    }
    train->cell_x = cell.x;
    train->cell_y = cell.y;
    train->step_x = -1;
    train->step_y = -1;
    train->step = 0;
}
DECOMP_THISCALL(0x0043b8c0, Lane_TakeTrain);

// A train moving on its own over a player's map (0043bb00).
struct Pos3bb { s16 x, y; };
struct Mover3bb {
    u8 pad[0x70];
    u32 next;       // +70
    u16 angle;      // +74
    u16 dir;        // +76
    u8 kind;        // +78
    u8 f79;
    u16 speed;      // +7A
    u8 owner;       // +7C
    u8 f7d;
    Pos3bb pos;     // +7E
    u8 steps;       // +82
    u8 f83;
    Pos3bb last;    // +84
    u8 moving;      // +88
};
// A player's slot (004FD3AC + 518h + 4Ch * n): map size at +40h, map at +44h.
struct Slot3bb {
    u32 busy;       // +0
    u8 pad[0x3c];
    s16 w;          // +40
    s16 h;          // +42
    u32 map;        // +44
};
struct Yard3bb {
    u8 pad[0x18];
    u32 waiting;    // +18
    u32 moving;     // +1C
};
#pragma pack(1)
struct Step3bb { u16 speed; s16 x; s16 y; u8 kind; u8 owner; };
struct StepMsg3bb { u32 d[4]; u16 e; };
#pragma pack()

static inline void Yard3bb_Wait(P<Yard3bb> self, P<Mover3bb> t) {
    if (self->waiting != 0) {
        P<Mover3bb> last = self->waiting;
        while (last->next != 0) last = last->next;
        t->next = 0;
        last->next = t;
    } else {
        t->next = 0;
        self->waiting = t;
    }
}

static inline u32 Own3bb() { return *P<u32>(G<u32>(0x004fd3ac) + 0x7d0); }

// 0043bb00: steps each moving train one square along the track (5) of its owner's map,
// turning where the track turns; a train whose owner has no map goes back to waiting.
// In each direction case the index of the neighbor row is written twice (i or j, then q, the same expression).
// The compiler then computes it once into a temporary of its own and both names become copies of it, so the
// copy + multiply chain is not part of the index's allocator lifetime (weight 168 instead of 424 in cases 0/B4h,
// j below the map pointer in 5Ah/10Eh): the map pointer is placed first (EAX) and the index takes ECX, as in the
// original. Each test still reads a NAMED index, which keeps [index + map] as the operand order.
// DECOMP_PLAIN
static void Yard3bb_Step(P<Yard3bb> self) {
    P<u8> m;
    s32 i;
    s32 j;
    s32 k;
    P<Mover3bb> prev = 0u;
    P<Mover3bb> t = self->moving;
    while (t != 0) {
        s32 n = t->owner;
        P<Slot3bb> slot;
        if (n >= 0) slot = G<u32>(0x004fd3ac) + 0x518 + n * 0x4c; else slot = 0u;
        if (slot->map != 0 && slot->busy == 0) {
            s32 x = t->pos.x;
            s32 y = t->pos.y;
            s32 w = slot->w;
            if (call_this<bool>(0x0043c160, self, prev, t, x, y, w, (s32)slot->h)) return;
            switch (t->dir) {
            case 0: {
                m = slot->map;
                i = w * (y - 1) + x;
                s32 q = w * (y - 1) + x;  // STAND-IN: the row index a second time under its own name (see the function's comment)
                if (m[i] == 5) { y--; break; }
                if (m[i + 1] == 5 && x < slot->w) { y--; x++; break; }
                if (m[q - 1] == 5 && x > 0) { x--; y--; break; }
                s32 j = w * y + x;
                if (m[j - 1] == 5 && x > 0) { x--; break; }
                if (m[j + 1] == 5 && x < slot->w) { x++; t->dir = 0x5a; }
                break;
            }
            case 0x5a: {
                m = slot->map;
                i = w * y + x;
                if (m[i + 1] == 5) { x++; break; }
                j = w * (y - 1) + x;
                s32 q = w * (y - 1) + x;  // STAND-IN: the row index a second time under its own name (see the function's comment)
                if (m[j + 1] == 5 && y > 0) { x++; y--; break; }
                k = w * (y + 1) + x;
                if (m[k + 1] == 5 && y < slot->h) { x++; y++; break; }
                if (m[q] == 5 && y > 0) { y--; break; }
                if (m[k] == 5 && y < slot->h) { y++; t->dir = 0xb4; }
                break;
            }
            case 0xb4: {
                m = slot->map;
                i = w * (y + 1) + x;
                s32 q = w * (y + 1) + x;  // STAND-IN: the row index a second time under its own name (see the function's comment)
                if (m[i] == 5) { y++; break; }
                if (m[i + 1] == 5 && x < slot->w) { y++; x++; break; }
                if (m[q - 1] == 5 && x > 0) { x--; y++; break; }
                s32 j = w * y + x;
                if (m[j - 1] == 5 && x > 0) { x--; break; }
                if (m[j + 1] == 5 && x < slot->w) { x++; t->dir = 0x10e; }
                break;
            }
            case 0x10e: {
                m = slot->map;
                i = w * y + x;
                if (m[i - 1] == 5) { x--; break; }
                j = w * (y - 1) + x;
                s32 q = w * (y - 1) + x;  // STAND-IN: the row index a second time under its own name (see the function's comment)
                if (m[j - 1] == 5 && y > 0) { x--; y--; break; }
                k = w * (y + 1) + x;
                if (m[k - 1] == 5 && y < slot->h) { x--; y++; break; }
                if (m[q] == 5 && y > 0) { y--; break; }
                if (m[k] == 5 && y < slot->h) { y++; t->dir = 0; }
                break;
            }
            }
            if (x == t->pos.x && y == t->pos.y) {
                switch (call_fn<s32>(0x00466150) / 0x1fff) {
                case 0: t->dir = 0x5a; break;
                case 1: t->dir = 0x10e; break;
                case 2: t->dir = 0; break;
                default: t->dir = 0xb4; break;
                }
                t->last.x = -1;
                t->last.y = -1;
                t->steps = 0;
                prev = t;
                t = t->next;
                continue;
            }
            u8 st = t->steps;
            t->pos.x = x;
            t->pos.y = y;
            t->steps = st + 1;
            if (t->steps > call_fn<s32>(0x00466150) / 0x1999 + 3) {
                if (t->pos.x == t->last.x && t->pos.y == t->last.y) {
                    switch (call_fn<s32>(0x00466150) / 0x1fff) {
                    case 0: t->dir = 0x5a; break;
                    case 1: t->dir = 0x10e; break;
                    case 2: t->dir = 0; break;
                    default: t->dir = 0xb4; break;
                    }
                    t->steps = 0;
                    t->last.x = -1;
                    t->last.y = -1;
                }
                t->steps = 0;
                t->last = t->pos;
            }
            P<u8> msg = rt_call(0x00465ce0, 0x2000u);
            StackVar<Step3bb> step;
            P<Step3bb>(step.a)->x = x;
            P<Step3bb>(step.a)->y = y;
            *P<u16>(msg) = 0x3f6;
            msg[4] = t->owner;
            msg[8] = 0;
            *P<u16>(msg + 6) = 1;
            P<Step3bb>(step.a)->speed = t->speed;
            P<Step3bb>(step.a)->kind = t->kind;
            P<Step3bb>(step.a)->owner = t->owner;
            *P<Step3bb>(msg + 9) = *P<Step3bb>(step.a);
            u32 copy = call_import(0x004770ec, call_import(0x004770e8), 0u, 0x12u);
            *P<StepMsg3bb>(copy) = *P<StepMsg3bb>(msg);
            u32 mem = rt_call(0x00465ce0, 0x1cu);
            P<u32> ev;
            if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;
            ev[0] = 0x15;
            ev[2] = copy;
            call_this(0x0043f140, G<u32>(0x004fd3ac), ev);
            mem = rt_call(0x00465ce0, 0x1cu);
            if (mem != 0) { *P<u32>(mem + 8) = 0; *P<u32>(mem + 0x18) = 0; ev = mem; } else ev = 0u;
            ev[0] = 6;
            ev[1] = 0x12;
            ev[2] = msg;
            ev[3] = 0;
            ev[4] = 0;
            call_this(0x004393d0, G<u32>(0x004fd3a4), ev);
            prev = t;
            t = t->next;
        } else {
            P<Mover3bb> gone = t;
            if (prev != 0) prev->next = t->next; else self->moving = t->next;
            t = t->next;
            s32 a = gone->angle;
            gone->next = 0;
            gone->angle = a;
            switch (a) {
            case 0: a = 0xb4; break;
            case 0x5a: a = 0x10e; break;
            case 0xb4: a = 0; break;
            case 0x10e: a = 0x5a; break;
            }
            gone->angle = a;
            Yard3bb_Wait(self, gone);
            while (self->waiting != 0) {
                u32 m2 = rt_call(0x00465ce0, 0x1cu);
                P<u32> e2;
                if (m2 != 0) { *P<u32>(m2 + 8) = 0; *P<u32>(m2 + 0x18) = 0; e2 = m2; } else e2 = 0u;
                e2[0] = 0x11;
                e2[2] = self->waiting;
                *P<u8>(self->waiting + 0x88) = 0;
                P<Mover3bb> wt = self->waiting;
                wt->owner = Own3bb();
                wt->next = 0;
                wt->moving = 0;
                self->waiting = P<Mover3bb>(self->waiting)->next;
                call_this(0x0043f140, G<u32>(0x004fd3ac), e2);
            }
        }
    }
}
DECOMP_THISCALL(0x0043bb00, Yard3bb_Step);

// A lane slot of the traffic table (0x4C bytes each from +518h of the object at 004FD3AC);
// a negative index has none.
static inline P<u32> LaneSlot(s32 i) {
    if (i >= 0) return P<u32>(G<u32>(0x004fd3ac) + i * 0x4c + 0x518);
    return P<u32>(0u);
}

// 0043c160: tries to move a train (node, linked through +70h from the list head at +1Ch
// of this, or from `prev`) one step across the map edge in the direction that its position
// (a, b) against the size (c, d) selects (0B4h, 0, 10Eh or 5Ah degrees), when 0043de30 allows
// it; the train then joins the neighboring lane (0043ae20 when the lane is in use, else
// 0043b8c0) and true is returned. When it can't it turns round (+76h) and its
// partial step (+82h, +84h, +86h) is reset; the result is false only when the position
// is not at an edge at all.
static bool Lane_MoveAcrossEdge(P<u8> self, P<u8> prev, P<u8> node, s32 a, s32 b, s32 c, s32 d) {
    if (b >= d - 1) {
        if (call_this<bool>(0x0043de30, G<u32>(0x004fd3ac), 0xb4u, (u32)node[0x7c])) {
            if (prev != 0) *P<u32>(prev + 0x70) = *P<u32>(node + 0x70);
            else *P<u32>(self + 0x1c) = *P<u32>(node + 0x70);
            *P<u32>(node + 0x70) = 0;
            u32 world = G<u32>(0x004fd3ac);
            s32 lane = (u32)node[0x7c] + (u32)*P<s32>(world + 0xc);
            P<u32> slot = LaneSlot((u32)node[0x7c] + (u32)*P<s32>(world + 0xc));
            if (*slot > 0u && *P<u8>(slot.a + 4) != 0) {
                call_this(0x0043ae20, self, *slot, node, 0xb4u, 0u);
                return true;
            }
            call_this(0x0043b8c0, self, node, 0xb4u, lane);
            return true;
        }
        *P<u16>(node + 0x76) = 0;
    } else if (b <= 0) {
        if (call_this<bool>(0x0043de30, G<u32>(0x004fd3ac), 0u, (u32)node[0x7c])) {
            if (prev != 0) *P<u32>(prev + 0x70) = *P<u32>(node + 0x70);
            else *P<u32>(self + 0x1c) = *P<u32>(node + 0x70);
            *P<u32>(node + 0x70) = 0;
            u32 world = G<u32>(0x004fd3ac);
            s32 lane = (u32)node[0x7c] - (u32)*P<s32>(world + 0xc);
            P<u32> slot = LaneSlot((u32)node[0x7c] - (u32)*P<s32>(world + 0xc));
            if (*slot <= 0u) {
                call_this(0x0043b8c0, self, node, 0u, lane);
                return true;
            }
            call_this(0x0043ae20, self, *slot, node, 0u, 0u);
            return true;
        }
        *P<u16>(node + 0x76) = 0xb4;
    } else if (a <= 0) {
        if (call_this<bool>(0x0043de30, G<u32>(0x004fd3ac), 0x10eu, (u32)node[0x7c])) {
            if (prev != 0) *P<u32>(prev + 0x70) = *P<u32>(node + 0x70);
            else *P<u32>(self + 0x1c) = *P<u32>(node + 0x70);
            *P<u32>(node + 0x70) = 0;
            s32 lane = node[0x7c] - 1;
            P<u32> slot = LaneSlot(node[0x7c] - 1);
            if (*slot <= 0u) {
                call_this(0x0043b8c0, self, node, 0x10eu, lane);
                return true;
            }
            call_this(0x0043ae20, self, *slot, node, 0x10eu, 0u);
            return true;
        }
        *P<u16>(node + 0x76) = 0x5a;
    } else if (a >= c - 1) {
        if (call_this<bool>(0x0043de30, G<u32>(0x004fd3ac), 0x5au, (u32)node[0x7c])) {
            if (prev != 0) *P<u32>(prev + 0x70) = *P<u32>(node + 0x70);
            else *P<u32>(self + 0x1c) = *P<u32>(node + 0x70);
            *P<u32>(node + 0x70) = 0;
            s32 lane = node[0x7c] + 1;
            P<u32> slot = LaneSlot(node[0x7c] + 1);
            if (*slot <= 0u) {
                call_this(0x0043b8c0, self, node, 0x5au, lane);
                return true;
            }
            call_this(0x0043ae20, self, *slot, node, 0x5au, 0u);
            return true;
        }
        *P<u16>(node + 0x76) = 0x10e;
    } else {
        return false;
    }
    node[0x82] = 0;
    *P<s16>(node + 0x84) = -1;
    *P<s16>(node + 0x86) = -1;
    return true;
}
DECOMP_THISCALL(0x0043c160, Lane_MoveAcrossEdge);

struct QueuedTrain {  // a train waiting to be sent to the other player
    u32 vtable;
    u32 kind;  // +4: 1 = not sent
    u8 pad_8[0x70 - 8];
    P<QueuedTrain> next;  // +70h
    s16 wait;  // +74h
    u8 pad_76[0x88 - 0x76];
    u8 active;  // +88h
};
struct TrainOut {  // the queue of trains to send (+14h)
    u32 vtable;
    u32 x4;  // +4: given to the session constructor
    u32 x8;  // +8: copied to the session's +938h
    u8 keep_open;  // +Ch
    u8 pad_d[0x14 - 0xd];
    P<QueuedTrain> head;  // +14h
};
struct SendRequest {  // the request handed to 0043c410
    u32 x0;
    u32 x4;
    P<QueuedTrain> train;  // +8
};
struct NetSession {  // the network session (0048525C), 160Ch bytes
    u8 pad_0[0x938];
    u32 x938;  // +938h
    u8 pad_93c[0x940 - 0x93c];
    u32 x940;  // +940h
    u8 x944;  // +944h
    u8 pad_945[0xd50 - 0x945];
    u8 busy;  // +D50h
    u8 pad_d51[0x1588 - 0xd51];
    u32 x1588;  // +1588h
    bool HasServer() { return x1588 != 0; }  // inline: xor; setne; test (not cmp with the zero register)
};
struct NetMessage {  // a message for 0043F140, 1Ch bytes
    u32 kind;
    u32 x4;
    u32 train;  // +8
    u8 pad_c[0x18 - 0xc];
    u32 x18;  // +18h
};
struct NoticeBox {  // the notice dialog record, 39Ch bytes (constructor 00442850)
    u8 pad_0[0x10];
    u8 sender[0x15];  // +10h
    u8 title[0x1c];  // +25h
    u8 x41;  // +41h
    u8 x42;
    u8 text[0x50];  // +43h
};

// 0043c410: queues a train for sending (in a network game only; otherwise, or when its kind is 1, the
// train is deleted): appended to the list at +14h; when sending is on (004A9918 == 1) or the queue
// stays open (+Ch) every queued train goes out as message Fh (0043F140). The first train otherwise
// opens the network session (0048525C, made once), connects (twice, the second after a second, with
// the server name from [Configuration]), posts message 1Ch, shows notice DFh (00444D00) and sends all.
static void TrainOut_Queue(P<TrainOut> self, P<SendRequest> req) {
    P<QueuedTrain> train = req->train;
    if (*P<u32>(G<u32>(0x004fd3ac) + 0x7c4) != 1) {
        if (train != 0) call_virtual(train, 0, 1u);
        req->train = 0u;
        return;
    }
    u32 kind = train->kind;
    train->wait = 32000;
    if (kind == 1) {
        if (train != 0) call_virtual(train, 0, 1u);
        req->train = 0u;
        return;
    }
    P<QueuedTrain> last = self->head;
    if (last != 0) {
        while (last->next != 0) last = last->next;
        train->next = 0u;
        last->next = train;
        if (G<u32>(0x004a9918) != 1) return;
        while (self->head != 0) {
            P<NetMessage> msg = rt_call(0x00465ce0, 0x1cu);
            if (msg != 0) {
                msg->train = 0;
                msg->x18 = 0;
            } else {
                msg = 0u;
            }
            msg->kind = 0xf;
            msg->train = self->head;
            self->head->active = 0;
            self->head = self->head->next;
            P<QueuedTrain>(msg->train)->next = 0u;
            call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
        }
        return;
    }
    train->next = 0u;
    self->head = train;
    if (G<u32>(0x004a9918) != 1 && self->keep_open == 0) {
        if (G<u32>(0x0048525c) == 0) {
            P<NetSession> s = new_object(0x160c, 0x0045e490, self->x4, 0u);
            G<u32>(0x0048525c) = s;
            s->x940 = 0;
            s->x944 = 0;
            P<NetSession> g = G<u32>(0x0048525c); g->x938 = self->x8;
        }
        if (P<NetSession>(G<u32>(0x0048525c))->busy == 0) {
            StackBuf server(0x200);
            call_this(0x0045fc30, G<u32>(0x0048525c));
            call_this(0x0045e700, G<u32>(0x0048525c), 0u, 1u, 0u, 0u);
            call_this(0x0043a760, self, 0u);
            if (P<NetSession>(G<u32>(0x0048525c))->HasServer()) {
                call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047eab0u, 0x0047e73cu, 0x0047eac8u, server.a, 0x200u);
                call_this(0x0045e730, G<u32>(0x0048525c), G<u32>(0x004aa4a8) + 6, server.a, 0u);
                // nested, not `if (busy) return;`: the session pointer then stays one value (ECX) up to the
                // shared busy test below, and the skip arm jumps past its reload
                if (P<NetSession>(G<u32>(0x0048525c))->busy == 0) {
                    call_this(0x0045fc30, G<u32>(0x0048525c));
                    call_import(0x004770c4, 1000u);
                    call_this(0x0045e700, G<u32>(0x0048525c), 0u, 1u, 0u, 0u);
                    call_this(0x0043a760, self, 0u);
                    call_this(0x0045e730, G<u32>(0x0048525c), G<u32>(0x004aa4a8) + 6, server.a, 0u);
                }
            }
            if (P<NetSession>(G<u32>(0x0048525c))->busy != 0) return;
            P<NetMessage> start = rt_call(0x00465ce0, 0x1cu);
            if (start != 0) {
                start->train = 0;
                start->x18 = 0;
            } else {
                start = 0u;
            }
            start->kind = 0x1c;
            start->x18 = 0;
            start->train = 0;
            call_this(0x0043f140, G<u32>(0x004fd3ac), start);
            P<NoticeBox> box = new_object(0x39c, 0x00442850);
            call_this(0x00447330, 0x004855e8u, 0xdfu, &box->text[0], 0x50u);
            call_this(0x00442c90, box, (u8)5, (u8)1, 5u, Point(0x94, 0x63), 0x48u, 0x48u);
            box->x41 = 0xff;
            str_copy(P<u8>(&box->sender[0]), G<u32>(0x004aa4a8) + 6);
            str_copy(P<u8>(&box->title[0]), 0x0047e1c0u);
            call_this(0x00444d00, G<u32>(0x004fd3b0), box, 1u, 0u);
            if (box != 0) call_virtual(box, 0, 1u);
            while (self->head != 0) {
                P<NetMessage> msg = rt_call(0x00465ce0, 0x1cu);
                if (msg != 0) {
                    msg->train = 0;
                    msg->x18 = 0;
                } else {
                    msg = 0u;
                }
                msg->kind = 0xf;
                msg->train = self->head;
                self->head->active = 0;
                self->head = self->head->next;
                P<QueuedTrain>(msg->train)->next = 0u;
                call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
            }
        } else {
            call_this(0x0043ccc0, self);
        }
    } else {
        while (self->head != 0) {
            P<NetMessage> msg = rt_call(0x00465ce0, 0x1cu);
            if (msg != 0) {
                msg->train = 0;
                msg->x18 = 0;
            } else {
                msg = 0u;
            }
            msg->kind = 0xf;
            msg->train = self->head;
            self->head->active = 0;
            self->head = self->head->next;
            P<QueuedTrain>(msg->train)->next = 0u;
            call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
        }
    }
}
DECOMP_THISCALL(0x0043c410, TrainOut_Queue);

static inline bool Net_IsSet(u32 v) { return v != 0; }
// The server link: a byte at +0Ch, a value at +10h and the waiting trains at +14h (next at +70h).
struct ServerLink {
    u8 pad0[0xc];
    u8 x0c;
    u8 pad1[3];
    u32 x10;
    u32 head;
};

// 0043c860: connects to the train server named at `info` +9: with bit 0 of `info` +8, through the
// network session (0048525C: protocol from the configuration, the server's name, one retry after
// 1 s) and returns when connected; otherwise opens "http:\<name>" in the browser when the name has
// only letters, digits and , - . : ; @ \ _. On failure it stops the session, posts message 1Ch,
// shows text DFh as a record from "LEGO LOCO" (00444d00) and posts message 0Fh for each waiting train.
static void ServerLink_Connect(P<ServerLink> self, P<u8> info) {
    StackBuf url(0x200);
    StackBuf cfg(0x4b4);
    u32 proto;
    u8 bad;
    if (str_len(info + 9) != 0) {
        if ((info[8] & 1) == 1) {
            call_this(0x0045fc30, G<u32>(0x0048525c));
            call_import(0x004770c4, 10u);
            call_this(0x0045e700, G<u32>(0x0048525c), 0u, 0u, 0u, 0u);
            proto = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047eab0u, 0x0047eaa4u, 2u);
            call_this(0x0045f390, G<u32>(0x0048525c), proto, info + 9, 0u);
            if (Net_IsSet(*P<u32>(G<u32>(0x0048525c) + 0x1588))) {
                call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047eab0u, 0x0047e73cu, 0x0047eac8u, cfg.a, 0x4b4u);
                call_this(0x0045e730, G<u32>(0x0048525c), G<u32>(0x004aa4a8) + 6, cfg.a, 0u);
                if (*P<u8>(G<u32>(0x0048525c) + 0xd50) == 0) {
                    call_this(0x0045fc30, G<u32>(0x0048525c));
                    call_import(0x004770c4, 1000u);
                    call_this(0x0045e700, G<u32>(0x0048525c), 0u, 1u, 0u, 0u);
                    call_this(0x0045f390, G<u32>(0x0048525c), proto, info + 9, 0u);
                    call_this(0x0045e730, G<u32>(0x0048525c), G<u32>(0x004aa4a8) + 6, cfg.a, 0u);
                }
                if (*P<u8>(G<u32>(0x0048525c) + 0xd50) != 0) return;
            }
        } else {
            self->x0c = 1;
            call_import(0x00477370, url.a, 0x0047eaf8u, info + 9);
            bad = 0;
            for (P<s8> p = url.a; *p != 0; p++) {
                if (call_import(0x0047733c, (u8)*p) == 0) {
                    switch (*p) {
                    case 0x2c: case 0x2d: case 0x2e: case 0x3a: case 0x3b: case 0x40: case 0x5c: case 0x5f:
                    case 0x2f2f:
                        break;
                    default:
                        bad = 1;
                    }
                    if (bad != 0) break;
                }
            }
            if (bad == 0) call_import(0x00477248, 0u, 0x0047eaf0u, url.a, 0u, 0u, 0u);
        }
    }
    call_this(0x0045fc30, G<u32>(0x0048525c));
    self->x10 = 0;
    P<u32> msg = rt_call(0x00465ce0, 0x1cu);
    if (msg != 0) {
        msg[2] = 0;
        msg[6] = 0;
    } else {
        msg = 0u;
    }
    msg[0] = 0x1c;
    msg[6] = 0;
    msg[2] = 0;
    call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
    u32 rec = new_object(0x39c, 0x00442850);
    call_this(0x00447330, 0x004855e8u, 0xdfu, rec + 0x43, 0x50u);
    *P<u8>(rec + 0x41) = 0xff;
    str_copy(rec + 0x10, G<u32>(0x004aa4a8) + 6);
    str_copy(rec + 0x25, 0x0047e1c0u);
    call_this(0x00444d00, G<u32>(0x004fd3b0), rec, 1u, 0u);
    if (rec != 0) call_virtual(rec, 0, 1u);
    while (self->head != 0) {
        msg = rt_call(0x00465ce0, 0x1cu);
        if (msg != 0) {
            msg[2] = 0;
            msg[6] = 0;
        } else {
            msg = 0u;
        }
        msg[0] = 0xf;
        msg[2] = self->head;
        *P<u8>(self->head + 0x88) = 0;
        self->head = *P<u32>(self->head + 0x70);
        *P<u32>(msg[2] + 0x70) = 0;
        call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
    }
}
DECOMP_THISCALL(0x0043c860, ServerLink_Connect);

// 0043cbe0: while the object has a first entry (+14h, entries chained through
// +70h), detaches it (clears its flag at +88h), posts a kind 0Fh message
// carrying it and clears the entry's link.
static void Obj_ReleaseEntries(P<u8> self) {
    u32 head = *P<u32>(self + 0x14);
    while (head != 0) {
        P<u32> m = rt_call(0x00465ce0, 0x1cu);
        if (m != 0) {
            m[2] = 0;
            m[6] = 0;
        } else {
            m = 0u;
        }
        m[0] = 0x0f;
        m[2] = *P<u32>(self + 0x14);
        *P<u8>(*P<u32>(self + 0x14) + 0x88) = 0;
        *P<u32>(self + 0x14) = *P<u32>(*P<u32>(self + 0x14) + 0x70);
        *P<u32>(m[2] + 0x70) = 0;
        call_this(0x0043f140, G<u32>(0x004fd3ac), m);
        head = *P<u32>(self + 0x14);
    }
}
DECOMP_THISCALL(0x0043cbe0, Obj_ReleaseEntries);

struct ChainMsg {  // a 1Ch-byte message for the queue at 4FD3AC
    u32 kind;  // +0
    u32 size;  // +4
    u32 data;  // +8
    u32 param;  // +Ch
    u32 flag;  // +10h
    u8 pad14[4];
    u32 next;  // +18h
};
struct PostEntry {  // an entry of the chain at +18h
    u8 pad0[0x70];
    u32 next;  // +70h
    u8 pad74[8];
    u8 turn;  // +7Ch
    u8 pad7d[0x88 - 0x7d];
    u8 busy;  // +88h
};
struct PostBoard {  // the object at 4FD3AC
    u8 pad0[0x7d0];
    u32 turn;  // +7D0h
};
struct PostChain {
    u8 pad0[0x18];
    P<PostEntry> head;  // +18h
};

static inline P<ChainMsg> PostMsg_Init(P<ChainMsg> m) {
    m->data = 0;
    m->next = 0;
    return m;
}

static inline u32 Board_Turn() { return P<PostBoard>(G<u32>(0x004fd3ac))->turn; }

static inline void ChainEntry_Reset(P<PostEntry> e) {
    e->turn = (u8)Board_Turn();
    e->next = 0;
    e->busy = 0;
}

// 0043cc40: posts each entry of the chain at +18h to the object at 4FD3AC (0043f140) as a
// kind-11h message, resetting the entry (turn from 4FD3AC +7D0h, no next, not busy) on the way.
static void Chain_PostAll(P<PostChain> self) {
    while (self->head != 0) {
        P<ChainMsg> mem = rt_call(0x00465ce0, 0x1cu);
        P<ChainMsg> msg;
        if (mem != 0) msg = PostMsg_Init(mem);
        else msg = 0u;
        msg->kind = 0x11;
        msg->data = self->head;
        self->head->busy = 0;
        ChainEntry_Reset(self->head);
        self->head = self->head->next;
        call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
    }
}
DECOMP_THISCALL(0x0043cc40, Chain_PostAll);

struct ItemList {
    u8 pad0[0xc];
    u16 count;
    u16 pad1;
    u32 items[1];
};
struct Item {
    u8 pad0[0x3a];
    u16 mark;
};
struct SendBlock_a1 {
    u16 kind;
    u16 pad;
    u32 from;
    u32 count1;
    u32 count2;
    u8 records[1];
};
struct Sender {
    u8 pad0[0x10];
    u32 target;
    P<ItemList> list;
};

// 0043ccc0: counts the entries of the list (+14h) that pass 0040D750, builds a block of that many
// 390h-byte records (header: kind 3ECh, the sender id from 004AA4A8+14h, the count twice), fills it
// with a copy of each passing entry's record (00442A10; the entry's mark +3Ah is cleared first;
// the temporary is deleted and the entry released, 0040D770), sends it (00460D40 on 0048525C) and
// frees it.
static void Sender_SendBlock(P<Sender> self) {
    u16 n = 0;
    P<ItemList> list = self->list;
    u16 index;
    for (index = 1; index <= list->count; index++) {
        if (call_this(0x0040d750, list->items[index])) n++;
    }
    u32 size = (n & 0xffff) * 0x390 + 0x14;
    P<SendBlock_a1> block = rt_call(0x00465ce0, size);
    block->kind = 0x3ec;
    block->from = *P<u32>(G<u32>(0x004aa4a8) + 0x14);
    block->count2 = n & 0xffff;
    // STAND-IN (not the original's form, which is unknown): an if whose two arms are the same store.
    // VC5 merges the arms and keeps only the original's dead `cmp word ptr [esp+10h], 3`.
    if (n > 3) {
        block->count1 = n & 0xffff;
    } else {
        block->count1 = n & 0xffff;
    }
    u32 out = 0;
    for (index = 1; index <= list->count; index++) {
        P<u32> slot = P<u32>(&list->items[index]);
        if (call_this(0x0040d750, *slot)) {
            P<Item> item = call_this(0x0040d750, *slot);
            item->mark = 0;
            u32 rec = call_this(0x00442a10, item);
            mem_copy(block.a + 0x10 + (out & 0xffff) * 0x390, rec, 0x390);
            out++;
            if (rec != 0) call_virtual(rec, 0, 1u);
            call_this(0x0040d770, *slot, 0u);
        }
    }
    call_this(0x00460d40, G<u32>(0x0048525c), self->target, block, size, 1u);
    rt_call(0x00465cd0, block);
}
DECOMP_THISCALL(0x0043ccc0, Sender_SendBlock);

// 0043ce10: takes the cars of a received train: marks every waiting train (+14h, next at +70h)
// with 32000 at +74h; when the record lists cars (+0Ch), builds a 94h-byte train
// (0044be50, kind 1804h + 2 * (rand() % 3)), names it, and for each 390h-byte car record
// from +10h makes the car (00442fa0), names it after the player (004AA4A8 +6), adds it
// (0044c220, 0040d770, 00438e40) and deletes the record object, then posts message 0Fh
// for the train. The first waiting train is posted too; then either the rest wait
// (0043ccc0) or, with none left, 0045fc30 runs (unless +34h) and all are posted.
struct CarRecords {
    u8 pad0[0xc];
    s32 count;          // +0Ch
    u8 records[1];      // +10h, 390h bytes each
};
struct WaitingTrain {
    u8 pad0[0x10];
    u32 name;           // +10h (an object, slot 34h sets its text)
    u32 cars[24];       // +14h
    s16 x74, x76;       // +74h
    u8 pad1[0x7e - 0x78];
    s16 x7e, x80;       // +7Eh
    u8 x82;             // +82h
    u8 pad2;
    s16 x84, x86;       // +84h
    u8 active;          // +88h
};
struct TrainQueue {
    u8 pad0[0x14];
    u32 head;           // +14h (WaitingTrain, next at +70h)
    u8 pad1[0x34 - 0x18];
    u32 keep;           // +34h
};
static void TrainQueue_Receive(P<TrainQueue> self, P<CarRecords> rec) {
    for (u32 t = self->head; t != 0; t = *P<u32>(t + 0x70)) *P<s16>(t + 0x74) = 32000;
    if (rec->count != 0) {
        P<WaitingTrain> train = new_object(0x94, 0x0044be50, (s32)rt_call(0x00466150) % 3 * 2 + 0x1804, 1u, (u8)1, (u8)1);
        call_virtual(train->name, 0x34, 0x0047e1c0u);
        train->x74 = 0;
        train->x76 = 0;
        train->x7e = 0;
        train->x80 = 0;
        train->x82 = 0;
        train->x84 = 0;
        train->x86 = 0;
        u32 src = rec.a + 0x10;
        for (s32 i = 0; i < rec->count; i++) {
            P<u8> car = call_this(0x00442fa0, src);
            src += 0x390;
            str_copy(car + 0x10, G<u32>(0x004aa4a8) + 6);
            *P<u16>(car + 0x3a) = 0;
            call_this(0x0044c220, train, 0x1871u, 4u, (u8)1);
            call_this(0x0040d770, train->cars[i], car);
            call_this(0x00438e40, self, car);
            if (car != 0) call_virtual(car, 0, 1u);
        }
        P<u32> msg = rt_call(0x00465ce0, 0x1cu);
        if (msg != 0) {
            msg[2] = 0;
            msg[6] = 0;
        } else {
            msg = 0u;
        }
        msg[0] = 0xf;
        msg[2] = train;
        train->active = 0;
        call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
    }
    u32 first = self->head;
    if (first != 0) {
        self->head = *P<u32>(first + 0x70);
        *P<u32>(first + 0x70) = 0;
        P<u32> msg = rt_call(0x00465ce0, 0x1cu);
        if (msg != 0) {
            msg[2] = 0;
            msg[6] = 0;
        } else {
            msg = 0u;
        }
        msg[0] = 0xf;
        msg[2] = first;
        *P<u8>(first + 0x88) = 0;
        call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
    }
    if (self->head != 0) {
        call_this(0x0043ccc0, self);
    } else {
        if (self->keep == 0) call_this(0x0045fc30, G<u32>(0x0048525c));
        while (self->head != 0) {
            P<u32> msg = rt_call(0x00465ce0, 0x1cu);
            if (msg != 0) {
                msg[2] = 0;
                msg[6] = 0;
            } else {
                msg = 0u;
            }
            msg[0] = 0xf;
            msg[2] = self->head;
            *P<u8>(self->head + 0x88) = 0;
            self->head = *P<u32>(self->head + 0x70);
            *P<u32>(msg[2] + 0x70) = 0;
            call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
        }
    }
}
DECOMP_THISCALL(0x0043ce10, TrainQueue_Receive);

// 0043d0a0: constructor (vtable 004781c8): runs 0043d130 with 1, then sets the state
// fields. Returns `this`.
static P<u32> Ctor_4781c8(P<u32> self) {
    self[0] = 0x004781c8;
    call_this(0x0043d130, self, (u8)1);
    self[0x1f1] = 3;
    self[0x1f5] = 0;
    *P<u8>(self + 0x1f2) = 0;
    self[0x1f7] = 0;
    self[0x1f8] = 0;
    self[0x1f9] = 0;
    self[0x1fb] = 0;
    self[0x1fa] = 0;
    self[0x1fd] = 0;
    self[0x200] = 0;
    self[0x1fe] = 0xf;
    self[0x1ff] = 0x960;
    return self;
}
DECOMP_THISCALL(0x0043d0a0, Ctor_4781c8);

// 0043d110: scalar deleting destructor through 0043dc30.
static P<u32> Delete_Via0043dc30(P<u32> self, u8 flags) {
    call_this(0x0043dc30, self);
    if ((flags & 1) != 0) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0043d110, Delete_Via0043dc30);

// 0043d130: resets the board: kind 9 at +8, the name "Default" (0047EB04) at +14h, clears
// +4, sets +0Ch/+10h to 3, clears +7CCh and +7D0h = -1; then the nine 4Ch-byte slots
// from +518h: clears their flags and, unless `keep`, frees each slot's chain (next at
// +10h) and its block at +0Ch; each slot takes the position 004AAD46/004AAD48.
static void Board_Reset(P<u8> self, s8 keep) {
    *P<u32>(self + 8) = 9;
    str_copy(self + 0x14, 0x0047eb04u);
    *P<u8>(self + 4) = 0;
    *P<u32>(self + 0xc) = 3;
    *P<u32>(self + 0x10) = 3;
    *P<u32>(self + 0x7cc) = 0;
    *P<u32>(self + 0x7d0) = 0xffffffff;
    P<u32> slot = self + 0x550;
    s32 n = 9;
    do {
        slot[-0xe] = 0;
        *P<u8>(slot.a - 0x33) = 0;
        *P<u8>(slot.a - 0x26) = 0;
        *P<u8>(slot.a - 0x34) = 0;
        if (keep != 0) {
            *slot = 0;
            slot[3] = 0;
        } else {
            while (*slot != 0) {
                u32 node = *slot;
                *slot = *P<u32>(node + 0x10);
                rt_call(0x00465cd0, node);
            }
            if (slot[3] != 0) {
                rt_call(0x00465cd0, slot[3]);
                slot[3] = 0;
            }
        }
        *P<u16>(slot.a - 6) = G<u16>(0x004aad46);
        *P<u16>(slot.a - 4) = G<u16>(0x004aad48);
        *P<u8>(slot.a - 2) = 0;
        slot[1] = 0;
        *P<u16>(slot.a + 8) = 0;
        *P<u16>(slot.a + 10) = 0;
        slot[4] = 0;
        slot = slot + 0x13;
    } while (--n != 0);
}
DECOMP_THISCALL(0x0043d130, Board_Reset);

// 0043d210: the value at +7CCh when the state at +7C4h is 2, else 0.
static u32 Obj_ValueIfState2(P<u32> self) {
    if (self[0x7c4 / 4] != 2) return 0;
    return self[0x7cc / 4];
}
DECOMP_THISCALL(0x0043d210, Obj_ValueIfState2);

// 0043d230: index (0-8) of the 4Ch-byte entry from +518h whose first value is x, or -1.
static s32 Obj_FindEntryIndex(P<u32> self, u32 x) {
    s32 i = 0;
    self += 0x518 / 4;
    for (; i < 9; i++, self += 0x13) {
        if (self[0] == x) return i;
    }
    return -1;
}
DECOMP_THISCALL(0x0043d230, Obj_FindEntryIndex);

// 0043d250: posts a kind 6 message (size 4, value 1) whose payload is a new
// 2-byte block holding 3FAh and whose +0Ch is x.
static void Queue_PostKind6(u32 x) {
    P<u16> payload = rt_call(0x00465ce0, 4u);
    payload[0] = 0x3fa;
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
    m[3] = x;
    m[4] = 1;
    call_this(0x004393d0, G<u32>(0x004fd3a4), m);
}
DECOMP_STDCALL(0x0043d250, Queue_PostKind6);

struct StateSlot {  // one of the nine 4Ch-byte slots from +518h
    s32 id;
    u8 pad[0x4c - 4];
};
struct StateBoard {
    u8 pad0[0x518];
    StateSlot slots[9];  // +518h
    s32 state;  // +7C4h
    u8 pad7c8[4];
    P<StateSlot> cur;  // +7CCh
    s32 cur_index;  // +7D0h
    s32 wanted;  // +7D4h
    u8 pad7d8[0x7f0 - 0x7d8];
    u32 timer;  // +7F0h
};

// 0043d2b0: changes the state at +7C4h (0 and 3 do nothing more; 1 sets the timer
// at +7F0h to 500; 2 looks up the entry at +518h whose first value equals the one at
// +7D4h, makes it the current one (+7D0h index, +7CCh address), sets the timer to
// 20 and posts a kind 6 message; anything else becomes 3).
static void Obj_SetState(P<StateBoard> self, s32 state) {
    if (state != self->state) {
        self->state = state;
        switch (state) {
        case 0:
        case 3:
            break;
        case 2: {
            s32 i = 0;
            P<StateSlot> p = &self->slots[0];
            for (; i < 9; i++, p = p + 1) {
                if (p->id == self->wanted) {
                    self->cur = &self->slots[i];
                    self->cur_index = i;
                    break;
                }
            }
            self->timer = 0x14;
            call_this(0x0043d250, self, 0u);
            return;
        }
        case 1:
            self->timer = 500;
            return;
        default:
            self->state = 3;
        }
    }
}
DECOMP_THISCALL(0x0043d2b0, Obj_SetState);

// DECOMP_SYMBOLS 5: 0043d350's size multiply (w*h for the message) takes the original's operand order only
// DECOMP_SYMBOLS 5: STAND-IN, register choices of 0043d350 with the library functions named (the names and functions before it set them)
// at some name counts (3-7, 11-15, 19-23 ... with nothing else above it)
struct PalObj { u32 vtbl; u8 pad0[0x8 - 4]; u32 w; u32 h; u8 pad1[0x18 - 0x10]; u32 pixels; };
struct PicMsg { u16 type; u16 pad0; u16 pad1; s16 w; s16 h; u16 pad2; u32 id; u32 size; u8 data[1]; };
struct PicSlot { u8 pad0[0x3c]; u32 size; u32 pair; u32 pixels; u32 num; };
struct PicRec { u8 pad0[4]; u8 flag; u8 pad1[0x48 - 5]; u32 num; };
struct PicHost { u8 pad0[0x7c4]; s32 mode; u32 pad1; P<PicRec> rec; s32 slot; };
// 0043d350: when the session mode (+7C4h) is 2: sets the byte +4 of the record at +7CCh, fills a
// palette object (20h bytes, 0042A110) from 004AAD08 (00457080) and builds a message (type 3F9h,
// w*h + 28h bytes) with the picture size (+6h, +8h), the record's number (+48h) and a copy of the
// pixels (+18h of the palette); when the slot +7D0h is not negative it keeps the same pixels
// (+55Ch, size +554h, size pair +558h, number + 1 at +560h). The message goes to the queue
// (004393D0 on 004FD3A4) and the palette is deleted. The pixel count multiplies the two sizes read
// back from the message (as 16-bit values), which gives the original's registers.
// DECOMP_SYMBOLS 4: STAND-IN, register choices of 0043d350 in this file (4, 5 and 7 of 0-9 match)
static void Picture_Send(P<PicHost> self, u32 arg) {
    P<PicRec> rec;
    if (self->mode != 2) rec = (P<PicRec>)0u; else rec = self->rec;
    if (self->mode == 2) {
        rec->flag = 1;
        P<PalObj> pal = (P<PalObj>)new_object(0x20, 0x0042a110);
        call_this(0x00457080, 0x004aad08u, pal, 0u);
        if (pal != 0) {
            P<PicMsg> msg = (P<PicMsg>)rt_call(0x00465ce0, ((P<u32>)(u32)pal)[2] * ((P<u32>)(u32)pal)[3] + 0x28);
            msg->type = 0x3f9;
            msg->w = (s16)pal->w;
            msg->h = (s16)pal->h;
            u32 count = msg->w * msg->h;
            msg->size = count;
            s32 idx = self->slot;
            u32 num = rec->num + 1;
            u32 src = pal->pixels;
            u32 pair = *P<u32>((u32)msg + 6);
            if (idx >= 0) {
                P<PicSlot> slot = P<PicSlot>((u32)self + 0x518) + idx;
                if (slot->pixels != 0) rt_call(0x00465cd0, slot->pixels);
                slot->pixels = rt_call(0x00465ce0, count);
                slot->size = count;
                mem_copy(slot->pixels, src, count);
                slot->pair = pair;
                slot->num = num;
            }
            msg->id = rec->num;
            count = msg->size;
            src = pal->pixels;
            mem_copy((u32)msg + 20, src, count);
            P<u32> env = (P<u32>)rt_call(0x00465ce0, 0x1cu);
            if (env != 0) {
                env[2] = 0;
                env[6] = 0;
            } else {
                env = (P<u32>)0u;
            }
            env[0] = 6;
            u32 size = msg->size;
            env[2] = (u32)msg;
            env[3] = arg;
            env[1] = size + 0x19;
            env[4] = 1;
            call_this(0x004393d0, G<u32>(0x004fd3a4), env);
            call_virtual(pal, 0, 1u);
        }
    }
}
DECOMP_THISCALL(0x0043d350, Picture_Send);

struct BoardPicture {
    u8 pad0[0x3c];
    u32 size;  // +3Ch
    s16 width;  // +40h
    s16 height;  // +42h
    P<u8> pixels;  // +44h
    u32 value;  // +48h
};
struct PicBlob {
    u16 kind;  // +0
    u8 pad2[4];
    s16 width;  // +6
    s16 height;  // +8
    u8 padA[2];
    u32 value;  // +Ch
    u32 length;  // +10h
    u8 data[1];  // +14h
};
struct PicMsg_g3 {  // a 1Ch-byte message for the queue at 4FD3A4 / 4FD3AC
    u32 kind;  // +0
    u32 size;  // +4
    u32 data;  // +8
    u32 param;  // +Ch
    u32 flag;  // +10h
    u8 pad14[4];
    u32 next;  // +18h
};
struct PicBoardView {
    u8 pad0[0x7c4];
    u32 state;  // +7C4h
    u8 pad7c8[4];
    P<BoardPicture> pic;  // +7CCh
};

// 0043d520: in state 2 sends the picture at +7CCh (a message of kind 3F9h made of its size,
// width, height, value and a copy of its pixels, wrapped in a kind-6 message with `param`) to
// the object at 4FD3A4; with no pixels sends a kind-1Bh message to the object at 4FD3AC.
static void BoardView_SendPicture(P<PicBoardView> self, u32 param) {
    u32 state = self->state;
    P<BoardPicture> pic;
    if (state != 2) pic = 0u;
    else pic = self->pic;
    if (state == 2) {
        if (pic->pixels != 0) {
            P<PicBlob> blobp = rt_call(0x00465ce0, pic->size + 0x28);
            PicBlob* blob = blobp.n();
            blob->kind = 0x3f9;
            blob->width = pic->width;
            blob->height = pic->height;
            blob->length = blob->width * blob->height;
            blob->value = pic->value;
            mem_copy(P<u8>(&blob->data[0]), pic->pixels, blob->length);
            P<PicMsg_g3> msgp = rt_call(0x00465ce0, 0x1cu);
            if (msgp != 0) {
                msgp->data = 0;
                msgp->next = 0;
            } else {
                msgp = 0u;
            }
            PicMsg_g3* msg = msgp.n();
            msg->kind = 6;
            msg->size = blob->length + 0x19;
            msg->data = blobp;
            msg->param = param;
            msg->flag = 1;
            call_this(0x004393d0, G<u32>(0x004fd3a4), msgp);
            return;
        }
        P<PicMsg_g3> msg = rt_call(0x00465ce0, 0x1cu);
        if (msg != 0) {
            msg->data = 0;
            msg->next = 0;
        } else {
            msg = 0u;
        }
        msg->kind = 0x1b;
        msg->size = 0;
        msg->data = 0;
        msg->param = 0;
        call_this(0x0043f140, G<u32>(0x004fd3ac), msg);
    }
}
DECOMP_THISCALL(0x0043d520, BoardView_SendPicture);

// 0043d620: posts two messages: kind 6 (a 6-byte payload: 3F8h and the byte at
// +7D0h) and kind 19h.
static void Queue_PostSelection(P<u8> self) {
    P<u16> payload = rt_call(0x00465ce0, 6u);
    payload[0] = 0x3f8;
    u32 sel = *P<u32>(self + 2000);
    *P<u8>(payload + 2) = (u8)sel;
    P<u32> m = rt_call(0x00465ce0, 0x1cu);
    if (m != 0) {
        m[2] = 0;
        m[6] = 0;
    } else {
        m = 0u;
    }
    m[0] = 6;
    m[1] = 6;
    m[2] = payload;
    m[3] = 0;
    m[4] = 1;
    call_this(0x004393d0, G<u32>(0x004fd3a4), m);
    m = rt_call(0x00465ce0, 0x1cu);
    if (m != 0) {
        m[2] = 0;
        m[6] = 0;
    } else {
        m = 0u;
    }
    m[0] = 0x19;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    call_this(0x004393d0, G<u32>(0x004fd3a4), m);
}
DECOMP_THISCALL(0x0043d620, Queue_PostSelection);

// 0043d6c0: reloads the picture of slot `n` (4Ch bytes each from +52Ah: name, byte count +2Ah,
// width +2Eh, height +30h, pixels +32h, +36h): frees the old pixels and clears the slot, then, when
// the name isn't empty, loads "<dir>Layouts\\<name>" (0047EB0C) into a local picture object (1D8h
// bytes, 00447B20 / 00447B90, load 00447BA0) and keeps its size and a copy of its pixels (+1C4h).
static void Slot_Reload(P<u8> self, s32 n) {
    LocalObject pic(0x1d8, 0x00447b20, 0x00447b90);
    StackBuf path(0x504);
    P<u8> slot = self + n * 0x4c;
    if (*P<u32>(slot + 0x55c) != 0) {
        rt_call(0x00465cd0, *P<u32>(slot + 0x55c));
        *P<u32>(slot + 0x55c) = 0;
        *P<u32>(slot + 0x554) = 0;
        *P<u16>(self + (n + 0x12) * 0x4c) = 0;
        *P<u16>(slot + 0x55a) = 0;
        *P<u32>(slot + 0x560) = 0;
    }
    if (str_len(slot + 0x52a) != 0) {
        call_import(0x00477370, path.a, 0x0047eb0cu, 0x004a99c8u, slot + 0x52a);
        if (call_this<bool>(0x00447ba0, pic.a, path.a)) {
            *P<s16>(self + (n + 0x12) * 0x4c) = *P<s16>(pic.a + 0xb2);
            *P<s16>(slot + 0x55a) = *P<s16>(pic.a + 0xb4);
            *P<u32>(slot + 0x554) = *P<s16>(slot + 0x55a) * *P<s16>(self + (n + 0x12) * 0x4c);
            *P<u32>(slot + 0x55c) = rt_call(0x00465ce0, *P<u32>(slot + 0x554));
            mem_copy(*P<u32>(slot + 0x55c), *P<u32>(pic.a + 0x1c4), *P<u32>(slot + 0x554));
        }
    }
}
DECOMP_THISCALL(0x0043d6c0, Slot_Reload);
// DECOMP_SYMBOLS 248: STAND-IN, register choices of 0043d820 with the library functions named (the names and functions before it set them)

// ---- 0043d820: a layout file read under try/catch(char*) ----

// The board layout: its name (+14h), how many pictures (+8h) in how many rows (+Ch) and columns
// (+10h), and a 4Ch-byte slot per picture from +518h (its name at +12h, +52Ah for slot 0).
struct BoardLayout {
    u32 vtbl;
    u8 loaded;  // 4
    u8 pad5[3];
    s32 count;  // 8
    s32 rows;  // C
    s32 cols;  // 10
    u8 name[0x504];  // 14
};
// Whether the resource pack (00485600) is open.
static inline bool LayoutPack_IsOpen() { return G<u32>(0x00485600) != 0; }
// 0043d820: reads the layout `name` ("<dir>Layouts\<name>.lay", from the resource pack through a memory
// stream when it holds it, else the file): the first three digits are the picture count, rows and
// columns, then after the line end one picture name per line (at most 20h characters) into each slot.
// A count, row or column number out of range, or a shape other than 2x1, 3x1, 2x2, 3x2 or 3x3 for
// its count, gives the 9-picture 3x3 layout. Each slot without a picture is loaded (0043d6c0). False
// when the stream, its state or the buffer fails (each throws its message).
static bool BoardLayout_Load(P<BoardLayout> self, u32 name) {
    s32 i;
    u32 buffer = 0;
    u32 stream = 0;
    u32 entry = 0;
    StackVar<u32> size;
    *P<u32>(size.a) = 0;
    bool ok;
    StackBuf path(0x504);
    // the dead store makes the compiler order cols x rows as the original (multiply below)
    self->cols = 0;
    self->rows = 3;
    self->cols = 3;
    self->count = 9;
    self->loaded = 0;
    str_copy(P<u8>(&self->name[0]), name);
    call_import(0x00477370, path.a, 0x0047eb38u, 0x004a99c8u, P<u8>(&self->name[0]));
    if (LayoutPack_IsOpen()) {
        u32 key = path.a + str_len(0x004a99c8u);
        entry = call_this(0x0045cd00, 0x00485600u, key, size.a);
        if (entry != 0) stream = new_object(0x5c, 0x00464490, entry, *P<u32>(size.a), 1u);
    }
    if (stream == 0) stream = new_object(0x5c, 0x00463970, path.a, 0xa0u, G<u32>(0x00479190), 1u);
    try {
        if (stream == 0) throw str_ptr(0x0047e31c);
        if ((*P<u8>(*P<u32>(*P<u32>(stream) + 4) + stream + 8) & 5) != 0) throw str_ptr(0x0047e30c);
        buffer = rt_call(0x00465ce0, 0x2000u);
        if (buffer == 0) throw str_ptr(0x0047eb1c);
        mem_set(buffer, 0, 0x2000);
        call_this(0x00463810, stream, buffer, 0x2000u);
        *P<u32>(size.a) = *P<u32>(stream + 8);
        for (i = 0; *P<s8>(buffer + i) < '0' || *P<s8>(buffer + i) > '9'; i++) {
        }
        self->count = *P<s8>(buffer + i) - '0';
        do {
            i++;
        } while (*P<s8>(buffer + i) < '0' || *P<s8>(buffer + i) > '9');
        self->rows = *P<s8>(buffer + i) - '0';
        do {
            i++;
        } while (*P<s8>(buffer + i) < '0' || *P<s8>(buffer + i) > '9');
        self->cols = *P<s8>(buffer + i) - '0';
        do {
            i++;
        } while (*P<s8>(buffer + i) != '\n');
        i++;
        for (s32 n = 0; n < self->count; n++) {
            s32 start = i;
            while (*P<s8>(buffer + i) != '\r') {
                *P<s8>(path.a + i - start) = *P<s8>(buffer + i);
                i++;
            }
            *P<s8>(path.a + i - start) = 0;
            if (str_len(path.a) > 0x20) *P<u8>(path.a + 0x1f) = 0;
            i += 2;
            str_copy(self.a + n * 0x4c + 0x52a, path.a);
        }
        if (self->count > 9) self->count = 9;
        if (self->rows > 3) self->rows = 3;
        if (self->cols > 3) self->cols = 3;
        if (self->rows * self->cols > self->count) {
            self->count = 9;
            self->rows = 3;
            self->cols = 3;
        }
        switch (self->count) {
        case 2:
            if (self->rows == 2 && self->cols == 1) break;
        case 3:
            if (self->rows == 3 && self->cols == 1) break;
        case 4:
            if (self->rows == 2 && self->cols == 2) break;
        case 6:
            if (self->rows == 3 && self->cols == 2) break;
        case 9:
            if (self->rows == 3 && self->cols == 3) break;
        default:
            self->count = 9;
            self->rows = 3;
            self->cols = 3;
        }
        for (s32 k = 0; k < self->count; k++) {
            if (*P<u32>(self.a + k * 0x4c + 0x518) == 0) call_this(0x0043d6c0, self, k);
        }
        ok = true;
    } catch (char* message) {
        ok = false;
    }
    if (entry != 0) rt_call(0x00466c70, entry);
    if (stream != 0) call_virtual(stream + *P<u32>(*P<u32>(stream) + 4), 0, 1u);
    if (buffer != 0) rt_call(0x00465cd0, buffer);
    return ok;
}
DECOMP_THISCALL(0x0043d820, BoardLayout_Load);
// 0043dc30 Holder4781c8_Destroy: the queue head read from 004FD3A0 at the
// top of each turn (the entry a block local, the global set to `next` at the end) leaves `this` the weaker
// lifetime, so `this` takes EBP and `next` EDI as in the original.
struct EntryRec {  // a pending-entry record (the queue at 004FD3A0)
    u32 kind;  // +0
    u8 pad4[4];
    P<u8> data;  // +8
    u8 padc[0x18 - 0xc];
    P<EntryRec> next;  // +18h
};
struct EntryChunk {  // a chunk of the kind-2 list: next at +0, its buffer at +8
    P<EntryChunk> next;
    u8 pad4[4];
    P<u8> buf;
};
struct HolderNode {  // a deletable list entry: next at +70h
    u8 pad0[0x70];
    P<HolderNode> next;
};
struct RowNode {
    u8 pad0[0x10];
    P<RowNode> next;  // +10h
};
struct Row4c {  // the rows start at +550h; this view starts at the buffer pointer of each row (+0Ch)
    P<u8> buf;
    u8 pad4[0x4c - 4];
};
struct Holder4781c8 {
    u32 vt;
    u8 pad4[0x7dc - 4];  // holds the nine rows (Row4c) from +550h
    P<HolderNode> listA;  // +7DCh
    P<HolderNode> listB;  // +7E0h
};

// 0043dc30: destructor, vtable 004781C8: empties the pending-entry queue at 004FD3A0, freeing the data of
// each entry by its kind (kind 2 a list of chunks, 0Fh and 11h a deletable object taken from the entry at
// 004FD39C, 15h and 17h a heap block, any other a plain block) and then the entry, bracketed by 00449410 and
// 00449420 on the manager 004FD394; then deletes the two lists at +7DCh and +7E0h (slot 0 with 1) and
// empties the nine rows at +550h.
static void Holder4781c8_Destroy(P<Holder4781c8> self) {
    P<EntryRec> next;
    self->vt = 0x004781c8;
    call_this(0x00449410, G<u32>(0x004fd394));
    if (G<u32>(0x004fd3a0) != 0u) do {
        P<EntryRec> e = G<u32>(0x004fd3a0);
        P<u8> data = e->data;
        next = e->next;
        if (data != 0u) {
            switch (e->kind) {
            case 0xf:
            case 0x11: {
                P<EntryRec> cur = G<u32>(0x004fd39c);
                if (cur->data != 0u) call_virtual(cur->data, 0, 1u);
                P<EntryRec>(G<u32>(0x004fd39c))->data = 0u;
                break;
            }
            case 0x15:
            case 0x17:
                call_import(0x004770e4, call_import(0x004770e8), 0u, data);
                P<EntryRec>(G<u32>(0x004fd3a0))->data = 0u;
                break;
            case 2: {
                P<EntryChunk> c = e->data;
                while (c != 0u) {
                    P<EntryChunk> cur = c;
                    c = c->next;
                    if (cur->buf != 0u) {
                        rt_call(0x00465cd0, cur->buf);
                        cur->buf = 0u;
                    }
                    rt_call(0x00465cd0, cur);
                }
                P<EntryRec>(G<u32>(0x004fd3a0))->data = 0u;
                break;
            }
            default:
                rt_call(0x00465cd0, data);
                P<EntryRec>(G<u32>(0x004fd3a0))->data = 0u;
                break;
            }
        }
        rt_call(0x00465cd0, G<u32>(0x004fd3a0));
        G<u32>(0x004fd3a0) = next;
    } while (next != 0u);
    call_this(0x00449420, G<u32>(0x004fd394));
    while (self->listA != 0u) {
        P<HolderNode> n = self->listA;
        self->listA = n->next;
        if (n != 0u) call_virtual(n, 0, 1u);
    }
    while (self->listB != 0u) {
        P<HolderNode> n = self->listB;
        self->listB = n->next;
        if (n != 0u) call_virtual(n, 0, 1u);
    }
    P<Row4c> r = (u32)self + 0x55c;
    for (s32 i = 9; i != 0; i--) {
        P<P<RowNode> > head((u32)r - 0xc);
        while (*head != 0u) {
            P<RowNode> h = *head;
            *head = h->next;
            rt_call(0x00465cd0, h);
        }
        if (r->buf != 0u) {
            rt_call(0x00465cd0, r->buf);
            r->buf = 0u;
        }
        r++;
    }
}
DECOMP_DESTRUCTOR(0x0043dc30, Holder4781c8_Destroy);

// 0043ddf0 / 0043de00 / 0043de10 / 0043de20: call 0043de30 with a fixed angle
// (5Ah, 10Eh, 0, B4h) and -1.
static bool Obj_Turn5A(u32 self) { return call_this<bool>(0x0043de30, self, 0x5au, 0xffffffffu); }
DECOMP_THISCALL(0x0043ddf0, Obj_Turn5A);
// 0043de00: see above (10Eh).
static bool Obj_Turn10E(u32 self) { return call_this<bool>(0x0043de30, self, 0x10eu, 0xffffffffu); }
DECOMP_THISCALL(0x0043de00, Obj_Turn10E);
// 0043de10: see above (0).
static bool Obj_Turn0(u32 self) { return call_this<bool>(0x0043de30, self, 0u, 0xffffffffu); }
DECOMP_THISCALL(0x0043de10, Obj_Turn0);
// 0043de20: see above (B4h).
static bool Obj_TurnB4(u32 self) { return call_this<bool>(0x0043de30, self, 0xb4u, 0xffffffffu); }
DECOMP_THISCALL(0x0043de20, Obj_TurnB4);

// 0043de30: can the cell move in the direction `angle` (angle / 40 is 0, 2, 4 or 6:
// up, right, down, left)? The cell is `cell` (the one at +7D0h when negative); the
// grid is +0Ch wide and +10h high.
static bool Grid_CanMove(P<u8> self, s32 angle, s32 cell) {
    s32 sector = angle / 0x28;
    if (cell < 0) cell = *P<s32>(self + 2000);
    s32 width = *P<s32>(self + 0xc);
    s32 row = cell / width;
    s32 col = cell - row * width;
    switch (sector) {
    case 0:
        if (0 < row) return true;
        break;
    case 2:
        if (col < width - 1) return true;
        break;
    case 4:
        if (row < *P<s32>(self + 0x10) - 1) return true;
        break;
    case 6:
        if (0 < col) return true;
    }
    return false;
}
DECOMP_THISCALL(0x0043de30, Grid_CanMove);

static const u32 malloc_ = 0x00465ce0;  // C runtime malloc (cdecl)

// 0043ded0: while a network game runs (+7C4h = 2), every +7F8h-th call sends
// the other players this player's list of pieces (+7CCh, its list at +38h),
// when at least one other player slot (+54Eh, 4Ch bytes each, +8 slots; this
// player's own index at +7D0h) is in use. The message (id 3F6h) holds, per
// piece, 8 bytes packed from its fields at +0, +4, +8 (16-bit) and +0Ch, +0Dh;
// it is queued through 004393D0 of the global sender 004FD3A4 in a 1Ch-byte
// envelope (type 6, size, data).
// One piece in the message: the fields of +0, +4, +8 (16-bit), +0Ch, +0Dh.
struct PieceEntry {
    u16 a, b, c;
    u8 d, e;
};
static u32 Envelope_Init(u32 env) {
    *P<u32>(env + 8) = 0;
    *P<u32>(env + 0x18) = 0;
    return env;
}
static void Net_SendPieceList(P<u8> self) {
    u32 me = *P<u32>(self + 0x7d0);
    if (*P<u32>(self + 0x7c4) != 2) return;
    s32 tick = (s32)(*P<u32>(self + 0x7f4) += 1);
    if (tick % *P<s32>(self + 0x7f8) != 0) return;
    u32 pieces = *P<u32>(self + 0x7cc);
    *P<u32>(self + 0x7f4) = 0;
    u32 node = *P<u32>(pieces + 0x38);
    if (!node) return;
    s32 players = *P<s32>(self + 8);
    s32 i;
    for (i = 0; i < players; i++)
        if ((u32)i != me && self[0x54e + i * 0x4c] != 0) goto found;
    return;
found:
    P<u8> msg(rt_call(malloc_, 0x8000u));
    *P<u16>(msg.a) = 0x3f6;
    s32 player = *P<s32>(self + 0x7d0);
    msg[4] = (u8)player;
    msg[8] = 1;
    P<u16> count(msg.a + 6);
    *count = 0;
    do {
        *count += 1;
        PieceEntry e;
        e.b = *P<u16>(node + 4);
        e.c = *P<u16>(node + 8);
        e.a = *P<u16>(node);
        e.d = *P<u8>(node + 0xc);
        e.e = *P<u8>(node + 0xd);
        *P<PieceEntry>(msg.a + (u32)*count * 8 + 1) = e;
        node = *P<u32>(node + 0x10);
    } while (node);
    u32 size = (u32)*count * 8 + 10;
    u32 raw = rt_call(malloc_, 0x1cu);
    u32 env = raw ? Envelope_Init(raw) : 0;
    *P<u32>(env) = 6;
    *P<u32>(env + 4) = size;
    *P<u32>(env + 8) = msg;
    *P<u32>(env + 0xc) = 0;
    *P<u32>(env + 0x10) = 0;
    call_this(0x004393d0, G<u32>(0x004fd3a4), env);
}
DECOMP_THISCALL(0x0043ded0, Net_SendPieceList);

struct QueueNamed {  // an object found by 0040D750: name at +10h, link at +3Ch, id word at +3Ah
    u8 pad0[0x10];
    u8 name[0x3a - 0x10];  // +10h
    u16 id;  // +3Ah
    u32 link;  // +3Ch
};
struct QueueItem {  // a queued item: vtable, 16-bit count at +0Ch, member ids from +14h, next at +70h, slot at +78h, done flag at +89h
    u32 vtable;
    u8 pad0[0xc - 4];
    u16 count;  // +0Ch
    u8 pad1[0x14 - 0xe];
    u32 members[(0x70 - 0x14) / 4];  // +14h
    u32 next;  // +70h
    u8 pad2[4];
    u8 slot;  // +78h
    u8 pad3[0x89 - 0x79];
    u8 busy;  // +89h
};
struct QueueBoard {  // the board object: slots at +518h, mode +7C4h, queue head +7E0h, counter +7ECh, period +7F0h
    u8 pad0[0x518];
    u8 slots[0x7c4 - 0x518];
    s32 mode;  // +7C4h
    u8 pad1[0x7e0 - 0x7c8];
    P<QueueItem> head;  // +7E0h
    u8 pad2[0x7ec - 0x7e4];
    s32 counter;  // +7ECh
    s32 period;  // +7F0h
};

// 0043e010 (inline): the address of slot record i (4Ch bytes each from +518h); 0 for a negative i.
static inline u32 Queue_SlotAt(P<QueueBoard> self, s32 i) {
    if (i >= 0) return self.a + 0x518 + i * 0x4c;
    return 0;
}

// 0043e010 (inline): takes the first idle item (flag +89h clear) off the queue starting at `cur`
// (`prev` its predecessor, kept in the caller); 0 when there is none.
static inline P<QueueItem> Queue_TakeIdle(P<QueueBoard> self, P<QueueItem> cur, u32& prev) {
    while (cur != 0) {
        if (cur->busy == 0) {
            if (prev != 0) P<QueueItem>(prev)->next = cur->next;
            else self->head = cur->next;
            cur->next = 0;
            break;
        }
        prev = cur.a;
        cur = cur->next;
    }
    return cur;
}

// 0043e010: every period-th call (+7ECh modulo +7F0h) takes the first idle item (flag +89h clear) off the
// queue at +7E0h. In mode 2 an item whose slot is unused is deleted; otherwise 0043e1d0 may refuse it
// (it goes back to the head). Accepted, it looks through its members (0040D750) for one named like the
// current player name (004AA4A8 + 6) with no link and an id, and if found announces it
// (00445400 with that id and 5, then 00447A70 with 4).
static void Queue_Tick(P<QueueBoard> self) {
    StackBuf text(0x504);
    *P<u8>(text.a) = G<u8>(0x004851d0);
    mem_set(text.a + 1, 0, 0x503);
    P<QueueItem> head = self->head;
    u32 prev = 0;
    if (self->counter % self->period == 0) {
        self->counter = 0;
        P<QueueItem> cur = Queue_TakeIdle(self, head, prev);
        if (cur != 0) {
            if (self->mode == 2 && *P<u32>(Queue_SlotAt(self, cur->slot)) == 0) {
                call_virtual(cur, 0, 1u);
                return;
            }
            if (!call_this<bool>(0x0043e1d0, self, cur)) {
                cur->next = self->head;
                self->head = cur;
                return;
            }
            for (s32 i = 1; i <= (s32)cur->count; i++) {
                u32 found = call_this(0x0040d750, cur->members[i - 1]);
                if (found != 0) {
                    if (str_cmp(found + 0x10, G<u32>(0x004aa4a8) + 6) == 0 && P<QueueNamed>(found)->link == 0 && P<QueueNamed>(found)->id != 0) {
                        call_this(0x00445400, G<u32>(0x004fd3b0), (u16)P<QueueNamed>(found)->id, 5u, text.a);
                        call_this(0x00447a70, 0x004855e8u, text.a, G<u32>(0x004aad2c), G<u32>(0x004aad30), 4u);
                        return;
                    }
                }
            }
        }
    }
}
DECOMP_THISCALL(0x0043e010, Queue_Tick);
typedef Pt16 KeyPt;
struct KeyEvent { u8 pad0[0x74]; u16 code; };  // +74h
struct KeyOwner { u8 pad0[0x7c4]; s32 mode; };  // +7C4h

// 0043e1d0: for the event (code at +74h): when the state 004851F4 is 3, 5 or 9, picks the screen
// position and kind from the code (0: kind 4 at 0041D950's point, 5Ah: 1 at 0041D920's, B4h: 3 at
// 0041D980's, 10Eh: 2 at 0041D8F0's) and asks 0044DF40 on 004A98B0. When +7C4h is 1 it asks with
// position and kind 0. Returns that answer; the two asks share the final `return true` through a goto
// (the original's false paths return AL as the call left it, the true path is one shared exit).
static bool Key_Handle(P<KeyOwner> self, P<KeyEvent> ev) {
    s32 kind = ev->code;
    switch (G<u32>(0x004851f4)) {
    case 3:
    case 5:
    case 9:
        break;
    default:
        return false;
    }
    KeyPt pos;
    if (self->mode == 1) {
        pos.x = 0;
        pos.y = 0;
        if (!call_this<bool>(0x0044df40, 0x004a98b0u, ev, *P<u32>(&pos), 0)) return false;
        goto yes;
    } else {
        KeyPt pt;
        switch (kind) {
        case 0:
            kind = 4;
            pt = call_this<Pt16>(0x0041d950, 0x004a9990u);
            break;
        case 0x5a:
            kind = 1;
            pt = call_this<Pt16>(0x0041d920, 0x004a9990u);
            break;
        case 0xb4:
            kind = 3;
            pt = call_this<Pt16>(0x0041d980, 0x004a9990u);
            break;
        case 0x10e:
            kind = 2;
            pt = call_this<Pt16>(0x0041d8f0, 0x004a9990u);
            break;
        }
        pos.x = pt.x;
        pos.y = pt.y;
    }
    if (!call_this<bool>(0x0044df40, 0x004a98b0u, ev, *P<u32>(&pos), kind)) return false;
yes:
    return true;
}
DECOMP_THISCALL(0x0043e1d0, Key_Handle);

struct ChainEntry {  // an entry of a chain (next at +70h, busy flag at +88h)
    u32 vt;
    u8 pad4[0x70 - 4];
    P<ChainEntry> next;  // +70h
    u8 pad74[0x88 - 0x74];
    u8 busy;  // +88h
};
struct EntryMsg {  // a message carrying an entry at +8
    u32 kind;
    u32 size;
    P<ChainEntry> entry;  // +8
};
struct EntryBoard {
    u8 pad0[0x7c4];
    s32 state;  // +7C4h
    u8 pad7c8[0x7e0 - 0x7c8];
    P<ChainEntry> chain;  // +7E0h
    u8 pad7e4[0x7ec - 0x7e4];
    s32 x7ec;  // +7ECh
    s32 x7f0;  // +7F0h
};

// 0043e2e0: while the state at +7C4h is 1, appends the entry held at +8 of `msg`
// to the chain starting at +7E0h (chained through +70h, flag at +88h cleared; the
// first entry also sets +7ECh to the value at +7F0h minus 20h). In any other state the
// entry is taken out of `msg` and deleted (virtual destructor, flag 1).
static void EntryBoard_Append(P<EntryBoard> self, P<EntryMsg> msg) {
    if (self->state != 1) {
        P<ChainEntry> e = msg->entry;
        msg->entry = 0u;
        if (e != 0) call_virtual(e, 0, 1u);
        return;
    }
    if (self->chain == 0) {
        self->chain = msg->entry;
        self->chain->next = 0u;
        self->chain->busy = 0;
        self->x7ec = self->x7f0 - 0x20;
        return;
    }
    P<ChainEntry> last = self->chain;
    while (last->next != 0) last = last->next;
    P<ChainEntry> e = msg->entry;
    last->next = e;
    e->next = 0u;
    e->busy = 0;
}
DECOMP_THISCALL(0x0043e2e0, EntryBoard_Append);
// DECOMP_BYVAL Byte1
struct Byte1 {  // a one-byte kind passed by value (00440610)
    u8 v;
};
#pragma pack(1)
struct Pair16 {  // two 16-bit values read as one dword
    s16 lo;
    s16 hi;
};
#pragma pack()
struct EnqItem {  // a queued item: member count at +0Ch, member objects from +14h, next at +70h, kind at +74h
    u32 vtable;
    u8 pad0[0xc - 4];
    u16 count;  // +0Ch
    u8 pad1[0x14 - 0xe];
    u32 members[(0x70 - 0x14) / 4];  // +14h
    u32 next;  // +70h
    u16 kind;  // +74h
    u8 pad2[0x78 - 0x76];
    u8 b78;  // +78h
    u8 pad3;
    u16 w7a;  // +7Ah
    u8 b7c;  // +7Ch
    u8 pad4[0x88 - 0x7d];
    u8 b88;  // +88h
};
struct EnqMsg {  // the message: the item at +8
    u8 pad0[8];
    P<EnqItem> item;  // +8
};
struct EnqBoard {  // mode at +7C4h, queue head at +7E0h
    u8 pad0[0x7c4];
    s32 mode;  // +7C4h
    u8 pad1[0x7e0 - 0x7c8];
    P<EnqItem> head;  // +7E0h
};

// 0043e370: appends the message's item to the queue at +7E0h (in mode 2; otherwise the item is deleted
// at once). The item's kind picks a nudge: kind 0 and 0B4h come from the 004A9990 helpers 0041D950 and
// 0041D980 (low word + 1), 5Ah and 10Eh from 0041D920 and 0041D8F0 (high word + 1), other kinds leave
// the position unset. Then 00440610 is told about the item (word at +7Ah, bytes at +78h and +7Ch, the
// position). Finally the item's members (0040D750 knows one of them or not) are switched: when some
// member is known, members whose 0040E0D0 is 1870h become 1871h; otherwise 1871h become 1870h
// (virtual 3Ch to change the kind, 20h to put its own value back).
static void Queue_Add_c5(P<EnqBoard> self, P<EnqMsg> msg) {
    u32 slot = PARAM_ADDR(msg, 0);
    if (self->mode != 2) {
        P<EnqItem> old = msg->item;
        msg->item = 0u;
        if (old != 0) call_virtual(old, 0, 1u);
        return;
    }
    u32 where;
    P<EnqItem> last = self->head;
    if (last == 0) {
        self->head = msg->item;
        where = P<P<EnqItem> >(&msg->item);
    } else {
        while (last->next != 0) last = last->next;
        where = P<P<EnqItem> >(&msg->item);
        last->next = *P<u32>(where);
    }
    P<EnqItem> item = *P<u32>(where);
    s32 kind = item->kind;
    item->b88 = 0;
    switch (kind) {
    case 0:
        *P<Pt16>(slot) = call_this<Pt16>(0x0041d950, 0x004a9990u);
        P<Pair16>(slot)->lo = P<Pair16>(slot)->lo + 1;
        break;
    case 0x5a:
        *P<Pt16>(slot) = call_this<Pt16>(0x0041d920, 0x004a9990u);
        P<Pair16>(slot)->hi = P<Pair16>(slot)->hi + 1;
        break;
    case 0x10e:
        *P<Pt16>(slot) = call_this<Pt16>(0x0041d8f0, 0x004a9990u);
        P<Pair16>(slot)->hi = P<Pair16>(slot)->hi + 1;
        break;
    case 0xb4:
        *P<Pt16>(slot) = call_this<Pt16>(0x0041d980, 0x004a9990u);
        P<Pair16>(slot)->lo = P<Pair16>(slot)->lo + 1;
        break;
    }
    call_this(0x00440610, self, item->w7a, *P<Byte1>(&item->b78), (u8)item->b7c, (s32)P<Pair16>(slot)->lo, (s32)P<Pair16>(slot)->hi);
    bool known = false;
    for (s32 i = 1; i <= (s32)item->count; i++) {
        if (call_this(0x0040d750, item->members[i - 1]) != 0) {
            known = true;
            break;
        }
    }
    if (!known) {
        s32 j = 1;
        if (item->count >= 1) {
            P<u32> member = &item->members[0];
            do {
                if (call_this(0x0040e0d0, *member) == 0x1871) {
                    P<u32> obj = *member;
                    u32 v = obj[0x15];
                    call_virtual(obj, 0x3c, 0x1870u, 0xffffffffu);
                    call_virtual(*member, 0x20, v, 1u);
                }
                j++;
                member = member + 1;
            } while (j <= (s32)item->count);
        }
    } else {
        s32 j = 1;
        if (item->count >= 1) {
            P<u32> member = &item->members[0];
            do {
                if (call_this(0x0040e0d0, *member) == 0x1870) {
                    P<u32> obj = *member;
                    u32 v = obj[0x15];
                    call_virtual(obj, 0x3c, 0x1871u, 0xffffffffu);
                    call_virtual(*member, 0x20, v, 1u);
                }
                j++;
                member = member + 1;
            } while (j <= (s32)item->count);
        }
    }
}
DECOMP_THISCALL(0x0043e370, Queue_Add_c5);

struct PlaceItem {  // a board item: kind at +4, link at +70h, slot at +78h
    u32 vtable;
    s32 kind;  // +4
    u8 pad0[0x70 - 8];
    u32 next;  // +70h
    u8 pad1[4];
    u8 slot;  // +78h
};
struct PlaceBoard {  // the board: 4Ch-byte slots from +518h, mode at +7C4h, item list head at +7E0h
    u8 pad0[0x518];
    u8 slots[0x7c4 - 0x518];
    s32 mode;  // +7C4h
    u8 pad1[0x7e0 - 0x7c8];
    u32 head;  // +7E0h
};
struct NetObj {  // the object at 4FD3A8h
    u8 pad0[0x10];
    s32 flag;  // +10h
};
static inline u32 Board_SlotAt(P<PlaceBoard> self, s32 i) {
    if (i >= 0) return (u32)self + 0x518 + i * 0x4c;
    return 0;
}

// 0043e560: places a new item on the board: 0044e800 (on 004A98B0) and 004408b0 see it first; a
// kind-1 item is deleted. Otherwise it is linked at the head of the list at +7E0h, unless
// 0043e690 says no (mode 1 only) or, in mode 1, 0043ee80, or, in mode 2, 0043eec0 refuse
// it or its slot is unused (then it is deleted). Always true.
static bool Board_Place(P<PlaceBoard> self, s32 a, s32 b, P<PlaceItem> item) {
    call_this(0x0044e800, 0x004a98b0u, item);
    call_this(0x004408b0, self, item);
    if (item->kind != 1) {
        if (call_this<bool>(0x0043e690, self, item) && self->mode == 1) {
            item->next = self->head;
            self->head = item.a;
            return true;
        }
        if (P<NetObj>(G<u32>(0x004fd3a8))->flag == 0) {
            item->next = self->head;
            self->head = item.a;
            return true;
        }
        switch (self->mode) {
        case 1:
            if (!call_this<bool>(0x0043ee80, self, item)) {
                item->next = self->head;
                self->head = item.a;
            }
            break;
        case 2: {
            u32 slot = Board_SlotAt(self, item->slot);
            if (*P<u32>(slot) != 0) {
                if (!call_this<bool>(0x0043eec0, self, a, b, item)) {
                    item->next = self->head;
                    self->head = item.a;
                }
            } else {
                if (item != 0) call_virtual(item, 0, 1u);
            }
            break;
        }
        default:
            item->next = self->head;
            self->head = item.a;
        }
    } else {
        if (item != 0) call_virtual(item, 0, 1u);
    }
    return true;
}
DECOMP_THISCALL(0x0043e560, Board_Place);
struct Consist {
    u32 vtbl;
    u8 pad4[0xc - 4];
    u16 count;          // +Ch
    u8 pade[2];
    u32 cars[4];        // +10h (index from 1)
    u8 pad20[0x58 - 0x20];
    s16 x58;
    u8 pad5a[0x60 - 0x5a];
    u32 x60;
    u8 pad64[0x70 - 0x64];
    u32 next;           // +70h
    u16 x74;
    u16 x76;
    u8 pad78[2];
    u16 number;         // +7Ah
    u8 pad7c[2];
    u16 x7e;
    u16 x80;
    u8 x82;
    u8 pad83;
    u16 x84;
    u16 x86;
};

struct Railway {
    u8 pad0[0x7c4];
    s32 mode;           // +7C4h
    u8 pad7c8[0x7e0 - 0x7c8];
    P<Consist> trains;  // +7E0h
    u8 pad7e4[4];
    s32 numbers;        // +7E8h
};

// 0043e690: unloads `train` at the station: each car's load (0040d750) is taken off; a load that can
// move on (+24h) is turned into a cargo (0043e900). With any cargo a new 94h-byte train (0044be50, a
// random one of three engines 1804h/1806h/1808h) takes the cargos as its cars (named after the
// player, 0044c220) and joins the list at +7E0h. Then 004408b0; true when no load stayed and the
// mode is 1.
// The new train's fields go through a raw pointer local (`made.n()`): the compiler then schedules the
// cargo loop's `lea eax,[esp+28h]` right after the 0044d6c0 call, as the original.
static bool Railway_Unload(P<Railway> self, P<Consist> train) {
    s32 i;
    StackBuf found(16);
    P<u32> load = P<u32>(found.a);
    bool stayed = false;
    bool moved = false;
    mem_set(found.a, 0, 16);
    for (i = 1; i <= train->count; i++) {
        u32 car = call_this(0x0040d750, train->cars[i]);
        load[i] = car;
        if (car != 0) {
            if (*P<u8>(car + 0x24) != 0) {
                call_this(0x0040d770, train->cars[i], 0u);
                load[i] = call_this(0x0043e900, self, car);
                if (load[i] != 0) moved = true;
            } else {
                stayed = true;
                load[i] = 0;
            }
        }
    }
    if (moved) {
        P<Consist> made = new_object(0x94, 0x0044be50, (s32)rt_call(0x00466150) % 3 * 2 + 0x1804, 1u, (u8)1, (u8)0);
        Consist* m = made.n();
        s32 num = ++((P<Railway>)G<u32>(0x004fd3ac))->numbers;
        u32 engine = m->cars[0];
        m->number = (u16)num;
        call_virtual(engine, 0x34, 0x0047e1c0u);
        call_this(0x0044d6c0, made, (s16)train->x58);
        m->x74 = 0;
        m->x76 = 0;
        m->x7e = 0;
        m->x80 = 0;
        m->x82 = 0;
        m->x84 = 0;
        m->x86 = 0;
        s32 n = 0;
        for (s32 k = 1; k < 4; k++) {
            if (load[k] != 0) {
                u32 cargo = load[k];
                str_copy(cargo + 0x10, G<u32>(0x004aa4a8) + 6);
                *P<u16>(cargo + 0x3a) = 0;
                call_this(0x0044c220, made, 0x1871u, 4u, (u8)1);
                call_this(0x0040d770, m->cars[++n], cargo);
                if (cargo != 0) call_virtual(cargo, 0, 1u);
                load[k] = 0;
            }
        }
        m->x60 = 2;
        call_this(0x0044d740, made, 0u);
        m->next = (u32)self->trains;
        self->trains = made;
    }
    call_this(0x004408b0, self, train);
    if (!stayed && self->mode == 1) return true;
    return false;
}
DECOMP_THISCALL(0x0043e690, Railway_Unload);

// 0043e900: makes a cargo object for `car`: finds the car's name (+10h) among the 16 names of 13
// bytes at +B13h of 004FD3B0 (its number as text), builds the two text-file paths for it (00445620),
// picks a random line of each (the first line holds the count; CR ends a line), opens the object
// named by the first line (00444c70), names it after the car, and fills its text (+43h, 50h bytes)
// from the second line with "//" for "/", "/n" for a line break and "/?" for the player name. Tries up
// to 20 times until the text fits; then 00442bf0(1, -1). Returns the object, 0 on a file error.
// CreateFileA is read into a local once per turn: as a cached import it lost EBX to CloseHandle.
static u32 Railway_MakeCargo(P<u8> self, u32 car) {
    StackVar<u32> got;
    s32 tries;
    u32 obj = 0;
    u8 found;
    u8 done;
    u32 size;
    StackBuf first(12);
    StackBuf second(0x50);
    StackBuf text(0x320);
    StackBuf num(0x200);
    StackBuf path1(0x504);
    StackBuf path2(0x504);
    StackBuf buf(0x8000);
    *P<u8>(num.a) = G<u8>(0x004851d0);
    mem_set(num.a + 1, 0, 0x1ff);
    *P<u32>(got.a) = 0;
    done = 0;
    tries = 0;
    call_this(0x00443260, G<u32>(0x004fd3b0));
    for (; !done; tries++) {
        if (tries >= 20) break;
        found = 0;
        *P<u8>(num.a) = 0;
        for (u32 i = 0; i < 16; i++) {
            u32 base = G<u32>(0x004fd3b0);
            if (str_cmp(car + 0x10, base + 0xb13 + i * 13) == 0) {
                found = 1;
                rt_call(0x00467ea0, i + 1, num.a, 10u);
            }
            if (found) break;
        }
        call_this(0x00445620, G<u32>(0x004fd3b0), num.a, 1u, path1.a);
        call_this(0x00445620, G<u32>(0x004fd3b0), num.a, 0u, path2.a);
        u32 open = G<u32>(0x004770b4);
        u32 h = call_stdcall(open, path1.a, 0x80000000u, 1u, 0u, 3u, 0x8000000u, 0u);
        if (h == 0xffffffff) return 0;
        if (call_import(0x004770bc, h, buf.a, 0x8000u, got.a, 0u) == 0) {
            call_import(0x004770a0, h);
            return 0;
        }
        call_import(0x004770a0, h);
        *P<u8>(buf.a + 2) = 0;
        s32 lines = (s32)rt_call(0x00466390, buf.a);
        s32 line = (s32)rt_call(0x00466150) / (0x7fff / lines);
        u32 k;
        size = *P<u32>(got.a);
        for (k = 4; k < size && line != 0; k++)
            if (*P<u8>(buf.a + k) == '\n') line--;
        for (u32 j = k + 1; j < size; j++)
            if (*P<u8>(buf.a + j) == '\r') *P<u8>(buf.a + j) = 0;
        str_copy(first.a, buf.a + k);
        h = call_stdcall(open, path2.a, 0x80000000u, 1u, 0u, 3u, 0x8000000u, 0u);
        if (h == 0xffffffff) return 0;
        if (call_import(0x004770bc, h, buf.a, 0x8000u, got.a, 0u) == 0) {
            call_import(0x004770a0, h);
            return 0;
        }
        call_import(0x004770a0, h);
        *P<u8>(buf.a + 2) = 0;
        lines = (s32)rt_call(0x00466390, buf.a);
        line = (s32)rt_call(0x00466150) / (0x7fff / lines);
        size = *P<u32>(got.a);
        for (k = 4; k < size && line != 0; k++)
            if (*P<u8>(buf.a + k) == '\n') line--;
        for (u32 j2 = k + 1; j2 < size; j2++)
            if (*P<u8>(buf.a + j2) == '\r') *P<u8>(buf.a + j2) = 0;
        str_copy(second.a, buf.a + k);
        u32 cut = str_len(path1.a);
        cut += -4 - str_len(num.a);
        *P<u8>(path1.a + cut) = 0;
        str_cat(path1.a, first.a);
        str_cat(path1.a, 0x0047eb4cu);
        obj = call_this(0x00444c70, G<u32>(0x004fd3b0), path1.a);
        if (obj == 0) return 0;
        str_copy(obj + 0x25, car + 0x10);
        *P<u8>(text.a + 0) = 0;
        *P<u16>(obj + 0x3a) = 0;
        *P<u32>(obj + 0x3c) = 1;
        P<u8> p = P<u8>(second.a);
        P<u8> q = P<u8>(second.a + 1);
        u32 n;
        for (n = 0; n < 0x50; n++) {
            u8 c = *p;
            if (c == 0) {
                *P<u8>(text.a + n) = 0;
                break;
            }
            if (c == '/') {
                c = *q;
                if (c == '/') {
                    q += 2;
                    *P<u8>(text.a + n) = c;
                    p += 2;
                } else if (c == 'n') {
                    *P<u8>(text.a + n) = '\r';
                    *P<u8>(text.a + n + 1) = '\n';
                    n++;
                    q += 2;
                    p += 2;
                } else if (c == '?') {
                    *P<u8>(text.a + n) = 0;
                    str_cat(text.a, G<u32>(0x004aa4a8) + 6);
                    q += 2;
                    n = str_len(text.a);
                    p += 2;
                    *P<u8>(text.a + n) = ' ';
                } else {
                    goto skip;
                }
            } else {
                *P<u8>(text.a + n) = c;
            skip:
                q++;
                p++;
            }
        }
        if (str_len(text.a) < 0x50) {
            str_copy(obj + 0x43, text.a);
            done = 1;
        } else {
            *P<u8>(text.a + 0x4f) = 0;
            str_copy(obj + 0x43, text.a);
        }
    }
    call_this(0x00442bf0, obj, 1u, -1);
    return obj;
}
DECOMP_THISCALL(0x0043e900, Railway_MakeCargo);

// 0043ee80: posts a kind 0Eh message about the object and sets its flag at +88h;
// returns true.
static bool Queue_PostKind0E(P<u8> obj) {
    P<u32> m = rt_call(0x00465ce0, 0x1cu);
    if (m != 0) {
        m[2] = 0;
        m[6] = 0;
    } else {
        m = 0u;
    }
    m[0] = 0x0e;
    m[2] = obj;
    obj[0x88] = 1;
    call_this(0x004393d0, G<u32>(0x004fd3a4), m);
    return true;
}
DECOMP_STDCALL(0x0043ee80, Queue_PostKind0E);

// 0043eec0: picks a direction from a and b (0 when b is 0, 10Eh when a is 0, else 5Ah
// or B4h by comparing them); when 0043de30 doesn't allow it, tries 0, 10Eh and 5Ah in
// turn. Posts a kind 10h message for `obj` with the direction (also stored at +74h, flag
// at +88h) and returns true, or returns false when none is allowed.
static bool Queue_PostMove(s32 a, s32 b, P<u8> obj) {
    s32 dir;
    if (b == 0) dir = 0;
    else if (a == 0) dir = 0x10e;
    else dir = ((a <= b) - 1 & 0xffffffa6) + 0xb4;
    if (!call_this<bool>(0x0043de30, G<u32>(0x004fd3ac), dir, 0xffffffffu)) {
        dir = 0;
        if (!call_this<bool>(0x0043de30, G<u32>(0x004fd3ac), dir, 0xffffffffu)) {
            dir = 0x10e;
            if (!call_this<bool>(0x0043de30, G<u32>(0x004fd3ac), dir, 0xffffffffu)) {
                dir = 0x5a;
                if (!call_this<bool>(0x0043de30, G<u32>(0x004fd3ac), dir, 0xffffffffu)) return false;
            }
        }
    }
    P<u32> m = rt_call(0x00465ce0, 0x1cu);
    if (m != 0) {
        m[2] = 0;
        m[6] = 0;
    } else {
        m = 0u;
    }
    m[0] = 0x10;
    m[2] = obj;
    m[4] = dir;
    *P<s16>(obj + 0x74) = (s16)dir;
    obj[0x88] = 1;
    call_this(0x004393d0, G<u32>(0x004fd3a4), m);
    return true;
}
DECOMP_STDCALL(0x0043eec0, Queue_PostMove);

struct BoardScreen {
    u8 pad0[0x7c8];
    u8 flag7c8;  // +7C8h
};

// 0043efa0: clears the byte at 7C8h, resets the board with keep = 0 (0043d130), and posts a
// message of kind 5 (28 bytes, fields +8 and +18h cleared) to the object at 4FD3A4.
static void Board_ResetAndPost(P<BoardScreen> self) {
    self->flag7c8 = 0;
    call_this(0x0043d130, self, (u8)0);
    P<u32> msg = rt_call(0x00465ce0, 0x1cu);
    if (msg != 0) {
        msg[2] = 0;
        msg[6] = 0;
    } else {
        msg = 0u;
    }
    msg[0] = 5;
    call_this(0x004393d0, G<u32>(0x004fd3a4), msg);
}
DECOMP_THISCALL(0x0043efa0, Board_ResetAndPost);

// 0043f000: queues a new 1Ch-byte message of kind 3 (value 0) on the queue at 004fd3a4.
static void Queue_PostKind3() {
    P<u32> m = rt_call(0x00465ce0, 0x1cu);
    if (m != 0) {
        m[2] = 0;
        m[6] = 0;
    } else {
        m = 0u;
    }
    m[0] = 3;
    m[2] = 0;
    call_this(0x004393d0, G<u32>(0x004fd3a4), m);
}
DECOMP_CDECL(0x0043f000, Queue_PostKind3);

// 0043f030: queues a new 1Ch-byte message of kind 1 carrying the byte at +8 of
// the object in 004fd3a8, on the queue at 004fd3a4.
static void Queue_PostKind1() {
    P<u32> m = rt_call(0x00465ce0, 0x1cu);
    if (m != 0) {
        m[2] = 0;
        m[6] = 0;
    } else {
        m = 0u;
    }
    m[0] = 1;
    m[2] = *P<u8>(G<u32>(0x004fd3a8) + 8);
    call_this(0x004393d0, G<u32>(0x004fd3a4), m);
}
DECOMP_CDECL(0x0043f030, Queue_PostKind1);

// 0043f070: posts a kind 0 message: +8 is 1 when the byte at +8 of the object in
// 004fd3a8 is set, else 0; +10h is the value at +8 of the argument object.
static void Queue_PostKind0(P<u8> src) {
    P<u32> m = rt_call(0x00465ce0, 0x1cu);
    if (m != 0) {
        m[2] = 0;
        m[6] = 0;
    } else {
        m = 0u;
    }
    m[0] = 0;
    if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) m[2] = 1;
    else m[2] = 0;
    m[4] = *P<u32>(src + 8);
    call_this(0x004393d0, G<u32>(0x004fd3a4), m);
}
DECOMP_THISCALL(0x0043f070, Queue_PostKind0);

// 0043f0c0: the network session's step: counts steps (+7ECh), handles each
// received message queued at 004FD3A0 (chained through +18h; the queue is
// guarded by the lock object 004FD394, 00449410 / 00449420) with 0043f2b0 and
// frees it (00465cd0), then runs 0043e010 when +7E0h is set and sends the piece
// list (0043ded0). (If the queue empties between the check and the lock, the
// original handles the previous message again; kept as is.)
static void Net_Step(P<u8> self) {
    u32 msg = 0;
    *P<u32>(self + 0x7ec) += 1;
    while (G<u32>(0x004fd3a0)) {
        call_this(0x00449410, G<u32>(0x004fd394));
        if (G<u32>(0x004fd3a0)) {
            msg = G<u32>(0x004fd3a0);
            G<u32>(0x004fd3a0) = *P<u32>(msg + 0x18);
        }
        call_this(0x00449420, G<u32>(0x004fd394));
        if (msg) {
            call_this(0x0043f2b0, self, msg);
            rt_call(0x00465cd0, msg);
        }
    }
    if (*P<u32>(self + 0x7e0)) call_this(0x0043e010, self);
    call_this(0x0043ded0, self);
}
DECOMP_THISCALL(0x0043f0c0, Net_Step);

// The game mode global 004851F4 equals mode.
static inline bool ReleaseModeIs(s32 mode) { return G<s32>(0x004851f4) == mode; }
struct ReleasedItem {
    u32 kind;  // +0
    u8 pad0[4];
    u32 data;  // +8
    u8 pad1[0x18 - 0xc];
    P<ReleasedItem> next;  // +18h
};
struct ReleasedLink { u32 next; u8 pad[4]; u32 buffer; };
// In mode 10 the queue frees the data of the item by its kind (each kind clears +8 itself; the
// stores give the zero constant EBX), then the item.
static inline void Release_FreeItem(P<ReleasedItem> item) {
    P<ReleasedLink> link;
    P<ReleasedLink> done;
    if (item->data != 0) {
        switch (item->kind) {
        case 0x15: case 0x17:
            call_import(0x004770e4, call_import(0x004770e8), 0u, item->data);
            item->data = 0;
            break;
        case 0xf: case 0x11: {
            u32 obj = item->data;
            if (obj != 0) {
                call_virtual(obj, 0, 1u);
            }
            item->data = 0;
            break;
        }
        case 2:
            link = item->data;
            while (link != 0) {
                done = link;
                link = done->next;
                if (done->buffer != 0) {
                    rt_call(0x00465cd0, done->buffer);
                    done->buffer = 0;
                }
                rt_call(0x00465cd0, done);
            }
            item->data = 0;
            break;
        default:
            rt_call(0x00465cd0, item->data);
            item->data = 0;
            break;
        }
    }
    rt_call(0x00465cd0, item);
}
// 0043f140: releases a queued item. In mode 10 it frees the item's data (+8) by its kind (+0): kind 2
// a chain (next at +0, buffer at +8), kinds 0Fh and 11h an object (slot 0 with 1), 15h and 17h a
// heap block (HeapFree), others plain memory; then clears +8 and frees the item. Otherwise it
// appends the item to the list 004FD3A0 (next at +18h) under the lock 004FD394 (00449410 / 00449420).
static void Queue_Release(u32 self, P<ReleasedItem> item) {
    if (ReleaseModeIs(10)) {
        Release_FreeItem(item);
    } else {
        item->next = (P<ReleasedItem>)0u;
        call_this(0x00449410, G<u32>(0x004fd394));
        P<ReleasedItem> last = G<u32>(0x004fd3a0);
        if (last != 0) {
            while (last->next != 0) last = last->next;
            last->next = item;
        } else {
            G<u32>(0x004fd3a0) = item;
        }
        call_this(0x00449420, G<u32>(0x004fd394));
    }
}
DECOMP_THISCALL(0x0043f140, Queue_Release);
#pragma pack(1)
struct OnMsgPlayer {
    s32 id;                 // +0
    u8 updated;             // +4
    u8 name[0x36 - 5];      // +5
    u8 present;             // +36
    u8 _37[0x3c - 0x37];
    u32 size;               // +3C
    u32 a;                  // +40
    u32 data;               // +44
    u32 b;                  // +48
};

struct OnMsgGame {
    u8 _0[0x518];
    OnMsgPlayer players[9];   // +518
    u32 role;               // +7C4: 0, 1 or 2
    u8 joined;              // +7C8
    u8 _7c9[0x7d4 - 0x7c9];
    s32 player;             // +7D4
    u32 x7d8;               // +7D8
    u8 _7dc[4];
    u32 trains;             // +7E0
};

struct OnMsgMessage {
    s32 type;               // +0
    u32 _4;
    u32 data;               // +8
    s32 a;                  // +C
    s32 b;                  // +10
    u8 c;                   // +14
    u8 d;                   // +15
};

struct OnMsgPacket {
    u8 _0[6];
    u32 a;                  // +6
    u8 _a[2];
    u32 b;                  // +C
    u32 size;               // +10
    u8 bytes[1];            // +14
};

struct OnMsgNode {
    u32 next;               // +0
    u32 _4;
    u32 data;               // +8
};

struct OnMsgTrain {
    u8 _0[0x70];
    u32 next;               // +70
    u8 _74[4];
    u8 owner;               // +78
    u8 _79;
    u16 id;                 // +7A
    u8 _7c[0x89 - 0x7c];
    u8 holds;               // +89
};

struct OnMsgBytePair { u16 lo; u16 hi; };
// 0043fe30's last parameter: two 16-bit values passed as one 4-byte struct (its name as in an earlier source file)
struct Pos16 {
    s16 x, y;
#ifdef __clang__
    operator u32() const { return (u16)x | (u32)(u16)y << 16; }
#endif
};
#pragma pack()

// 0043f2b0 (where the constant zero is kept): the redraw tail is written out in case 4 AND case 11 (VC5 merges the two copies after
// register allocation); with a `goto` into case 11 the zero constant has one region fewer, benefit 1 instead of 0,
// stays in the queue as a byte-class (EBX-only) lifetime and pushes `this` from EBX to EBP.
// 0043f2b0: handles one network message (thiscall, the message): frees or passes on lists and
// packets, records joins, player data (+518h, 4Ch each) and train holds, and redraws the network
// dialog (+220h of the object at 4FD378h) when it is visible.
static void NetGame_OnMessage(P<OnMsgGame> self, P<OnMsgMessage> msg) {
    s32 player;
    switch (msg->type) {
    case 9:
        if (*P<u8>(G<u32>(0x004fd3a8) + 8) == 0) call_this(0x0043fc50, self, msg);
        rt_call(0x00465cd0, msg->data);
        return;
    case 4:
        if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) {
            StackBuf pair(4);
            P<OnMsgBytePair> half = pair.a;
            half->lo = msg->c;
            half->hi = msg->d;
            call_this(0x0043fe30, self, msg->a, msg->b, msg->data, *P<Pos16>(pair.a));
        }
        rt_call(0x00465cd0, msg->data);
        if (call_import(0x00477388, *P<u32>(*P<u32>(G<u32>(0x004fd378) + 0x220) + 8)) != 0) {
            call_this(0x00409970, *P<u32>(G<u32>(0x004fd378) + 0x220));
            call_this(0x00426b90, *P<u32>(G<u32>(0x004fd378) + 0x220), *P<u32>(*P<u32>(G<u32>(0x004fd378) + 0x220) + 8), 0u, 0u, 0u);
            return;
        }
        break;
    case 2:
        if (self->role == 0) {
            call_this(0x0040a3d0, *P<u32>(G<u32>(0x004fd378) + 0x220), msg->data);
            return;
        }
        {
            P<OnMsgNode> node = msg->data;
            while (node != 0) {
                P<OnMsgNode> cur = node;
                node = node->next;
                if (cur->data != 0) {
                    rt_call(0x00465cd0, cur->data);
                    cur->data = 0;
                }
                rt_call(0x00465cd0, cur);
            }
        }
        msg->data = 0;
        return;
    case 11:
        call_this(0x0043f940, self, msg->a);
        if (call_import(0x00477388, *P<u32>(*P<u32>(G<u32>(0x004fd378) + 0x220) + 8)) != 0) {
            call_this(0x00409970, *P<u32>(G<u32>(0x004fd378) + 0x220));
            call_this(0x00426b90, *P<u32>(G<u32>(0x004fd378) + 0x220), *P<u32>(*P<u32>(G<u32>(0x004fd378) + 0x220) + 8), 0u, 0u, 0u);
            return;
        }
        break;
    case 12:
        call_this(0x0043f880, self);
        return;
    case 5:
        call_this(0x0043efa0, self);
        self->x7d8 = 0;
        self->player = 0;
        switch (self->role) {
        case 0:
            if (*P<u8>(*P<u32>(G<u32>(0x004fd378) + 0x220) + 0xe8) != 0) {
                call_this(0x0040a350, *P<u32>(G<u32>(0x004fd378) + 0x220));
                return;
            }
            break;
        case 2: {
            StackBuf text(0x100);
            call_import(0x0047725c, 0x30u);
            call_this(0x00447330, 0x004855e8u, 0x7eu, text.a, 0x100u);
            call_import(0x00477334, *P<u32>(G<u32>(0x004aa4a0) + 8), text.a, 0x0047e1c0u, 0u);
            call_this(0x00406e80, G<u32>(0x004aa4a0));
            return;
        }
        }
        break;
    case 3:
        self->joined = 1;
        self->x7d8 = *P<u32>(G<u32>(0x004fd3a4) + 0x10);
        player = msg->a;
        self->player = player;
        if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) {
            self->players[0].id = player;
            str_copy(P<u8>(&self->players[0].name[0]), G<u32>(0x004aa4a8) + 6);
        }
        if (self->role == 0 && *P<u8>(*P<u32>(G<u32>(0x004fd378) + 0x220) + 0xe8) != 0) {
            call_this(0x0040a300, *P<u32>(G<u32>(0x004fd378) + 0x220));
            return;
        }
        break;
    case 15:
        call_this(0x0043e2e0, self, msg);
        return;
    case 17:
        call_this(0x0043e370, self, msg);
        return;
    case 18:
    case 21:
    case 23:
        call_this(0x00440150, self, msg);
        return;
    case 19:
        if (msg->b >= 0) {
            self->players[msg->b].present = 1;
            return;
        }
        break;
    case 20:
        if (msg->b >= 0) {
            self->players[msg->b].present = 0;
            return;
        }
        break;
    case 22: {
        P<OnMsgPacket> packet = msg->data;
        u32 b = packet->b;
        u32 a = packet->a;
        u32 size = packet->size;
        if (msg->b >= 0) {
            P<OnMsgPlayer> player = &self->players[msg->b];
            if (player->data != 0) rt_call(0x00465cd0, player->data);
            u32 copy = rt_call(0x00465ce0, size);
            player->size = size;
            player->data = copy;
            mem_copy(copy, P<u8>(&packet->bytes[0]), size);
            player->a = a;
            player->b = b;
        }
        if (msg->b >= 0) {
            P<OnMsgPlayer> player = &self->players[msg->b];
            if (player == 0) { }  // STAND-IN: a second use keeps the pointer (`lea ebx,[..]; mov [ebx+4],1`)
            player->updated = 1;
        }
        call_import(0x004770e4, call_import(0x004770e8), 0u, msg->data);
        return;
    }
    case 27:
        call_this(0x0043d350, self, 0u);
        return;
    case 24: {
        P<OnMsgTrain> train = self->trains;
        while (train != 0) {
            if (msg->c == train->owner && (u32)msg->b == train->id) {
                if (train->holds != 0) {
                    train->holds--;
                    return;
                }
                break;
            }
            train = train->next;
        }
        if (train == 0) return;
        break;
    }
    case 26:
        call_this(0x0043fb50, self, msg);
        return;
    case 28:
        call_this(0x00440820, self, 2u);
        break;
    }
}
DECOMP_THISCALL(0x0043f2b0, NetGame_OnMessage);

// 0043f7b0: resets the object: runs 0043efa0, clears +7D4h/+7D8h, deletes every entry
// of the chains at +7DCh and +7E0h (chained through +70h, virtual destructor with
// flag 1), frees the lists and buffers of the nine 4Ch-byte slots from +518h, then runs
// 0043d130 (0), sets state 0 (0043d2b0) and runs 0043efa0 again.
static void Obj_Reset(P<u8> self) {
    call_this(0x0043efa0, self);
    P<u32> e = *P<u32>(self + 0x7dc);
    *P<u32>(self + 0x7d8) = 0;
    *P<u32>(self + 0x7d4) = 0;
    while (e != 0) {
        *P<u32>(self + 0x7dc) = e[0x1c];
        if (e != 0) call_virtual(e, 0x00, 1u);
        e = *P<u32>(self + 0x7dc);
    }
    e = *P<u32>(self + 0x7e0);
    while (e != 0) {
        *P<u32>(self + 0x7e0) = e[0x1c];
        if (e != 0) call_virtual(e, 0x00, 1u);
        e = *P<u32>(self + 0x7e0);
    }
    P<u32> p = self + 0x55c;
    s32 n = 9;
    do {
        P<u32> node = p[-3];
        while (node != 0) {
            p[-3] = node[4];
            rt_call(0x00465cd0, node);
            node = p[-3];
        }
        if (p[0] != 0) {
            rt_call(0x00465cd0, p[0]);
            p[0] = 0;
        }
        p += 0x13;
        n--;
    } while (n != 0);
    call_this(0x0043d130, self, (u8)0);
    call_this(0x0043d2b0, self, 0u);
    call_this(0x0043efa0, self);
}
DECOMP_THISCALL(0x0043f7b0, Obj_Reset);

struct ClearSlot4c {  // 4Ch bytes
    s32 value;
    u8 pad4;
    u8 used;  // +5
    u8 pad6[0x4c - 6];
};
struct SlotClearer {
    u8 pad0[0x518];
    ClearSlot4c sl[9];  // +518h
    s32 state;  // +7C4h
    u8 pad7c8[0x10];
    s32 value;  // +7D8h
};
struct MainWinE8 {
    u8 pad0[8];
    u32 hwnd;  // +8
    u8 padc[0xe8 - 0xc];
    u8 flag;  // +E8h
};
struct MainWinHolder {
    u8 pad0[0x220];
    P<MainWinE8> window;  // +220h
};
struct Flag8Obj {
    u8 pad0[8];
    u8 flag;
};
// The main window (+220h of the object at 4FD378). Read through MainHolder() for the visibility test only:
// that gives the original's registers there (EAX for the holder; the direct read takes ECX).
static inline P<MainWinE8> MainWin() { return G<P<struct MainWinHolder> >(0x004fd378)->window; }
static inline P<MainWinHolder> MainHolder() { return G<P<struct MainWinHolder> >(0x004fd378); }
// 0043f880: frees the nine slots (4Ch bytes each from +518h) that hold the value at +7D8h, clears
// that value, then acts by the state at +7C4h: state 0 runs 0040A260 on the main window (+220h of the
// object at 4FD378) when its flag +E8h is set; state 2 marks the object at 4FD3A8, runs 00440070 and,
// when the main window is visible, redraws it (00409970, 00426B90); other states run 0043EFA0.
static void Obj_ClearSlotsAndUpdate(P<SlotClearer> self) {
    for (u32 i = 0; i < 9; i++) {
        if (self->sl[i].value == self->value) {
            self->sl[i].used = 0;
            self->sl[i].value = 0;
        }
    }
    s32 state = self->state;
    self->value = 0;
    switch (state) {
    case 0:
        if (MainWin()->flag != 0) call_this(0x0040a260, MainWin());
        return;
    case 2:
        G<P<struct Flag8Obj> >(0x004fd3a8)->flag = 1;
        call_this(0x00440070, self);
        if (call_import(0x00477388, MainHolder()->window->hwnd) != 0) {
            call_this(0x00409970, MainWin());
            P<MainWinE8> w = MainWin();
            call_this(0x00426b90, w, w->hwnd, 0u, 0u, 0u);
        }
        return;
    default:
        call_this(0x0043efa0, self);
    }
}
DECOMP_THISCALL(0x0043f880, Obj_ClearSlotsAndUpdate);

// 0043f940 Net_RemovePlayer: removes a player from the network manager. Finds the player's slot in the 9-slot
// table at +518h (4Ch bytes each), tells 004A98B0 about it, deletes that slot's trains from the list at +7E0h,
// frees its pending messages from each slot's list at +550h, clears the slot and frees its buffer, and redraws
// the main window when it is visible. Matched forms: `i` declared before `entry` in the first search (built
// first: `xor eax,eax` ahead of the lea), the message unlink's free and reload written once after the
// prev/head if-else (gives prev ESI, head EDI and the zero's EBP piece from the top), and the second search
// indexed with the slot cleared inside the loop.
static inline s32 Net_FindSlot(P<u8> self, u32 who) {
    s32 i = 0;
    P<u32> entry = self.a + 0x518;
    for (; i < 9; i++, entry += 0x13) {
        if (*entry == who) return i;
    }
    return -1;
}
static void Net_RemovePlayer(P<u8> self, u32 who) {
    s32 slot = Net_FindSlot(self, who);
    if (slot < 0) return;
    call_this(0x0044da50, 0x004a98b0u, slot);
    P<u8> train = *P<u32>(self + 0x7e0);
    P<u8> before = 0u;
    while (train != 0) {
        if (slot == train[0x78]) {
            if (before != 0) *P<u32>(before + 0x70) = *P<u32>(train + 0x70);
            else *P<u32>(self + 0x7e0) = *P<u32>(train + 0x70);
            *P<u32>(train + 0x70) = 0;
            if (train != 0) call_virtual(train, 0x00, 1u);
            call_import(0x00477090, 0x0047eb54u);
            train = *P<u32>(self + 0x7e0);
            before = 0u;
        } else {
            before = train;
            train = *P<u32>(train + 0x70);
        }
    }
    if (*P<s32>(self + 0x7d0) >= 0) {
        P<u32> head = self + 0x550;
        s32 n = 9;
        do {
            P<u8> msg = *head;
            P<u8> prev = 0u;
            while (msg != 0) {
                if ((u32)msg[0xc] == slot) {
                    if (prev != 0) *P<u32>(prev + 0x10) = *P<u32>(msg + 0x10);
                    else *head = *P<u32>(msg + 0x10);
                    rt_call(0x00465cd0, msg);
                    msg = *head;
                } else {
                    prev = msg;
                    msg = *P<u32>(msg + 0x10);
                }
            }
            head += 0x13;
            n--;
        } while (n != 0);
    }
    for (s32 i = 0; i < 9; i++) {
        if (*P<u32>(self + i * 0x4c + 0x518) == who) {
            P<u8> s = self + i * 0x4c;
            s[0x51d] = 0;
            *P<u32>(s + 0x518) = 0;
            s[0x51c] = 0;
            P<u8> buf = *P<u32>(s + 0x55c);
            if (buf != 0) {
                rt_call(0x00465cd0, buf);
                *P<u32>(s + 0x55c) = 0;
                *P<u32>(s + 0x554) = 0;
                *P<u16>(self + (i + 0x12) * 0x4c) = 0;
                *P<u16>(s + 0x55a) = 0;
                *P<u32>(s + 0x560) = 0;
            }
            call_this(0x0043d6c0, self, (u32)i);
            P<u8> m = *P<u32>(s + 0x550);
            while (m != 0) {
                *P<u32>(s + 0x550) = *P<u32>(m + 0x10);
                rt_call(0x00465cd0, m);
                m = *P<u32>(s + 0x550);
            }
            break;
        }
    }
    if (call_import<bool>(0x00477388, *P<u32>(*P<u32>(G<u32>(0x004fd378) + 0x220) + 8))) {
        call_this(0x00409970, *P<u32>(G<u32>(0x004fd378) + 0x220));
        call_this(0x00426b90, *P<u32>(G<u32>(0x004fd378) + 0x220), *P<u32>(*P<u32>(G<u32>(0x004fd378) + 0x220) + 8), 0u, 0u, 0u);
    }
}
DECOMP_THISCALL(0x0043f940, Net_RemovePlayer);

// 0043fb50: for the player `msg[2]`: tells the table in 004a98b0 (0044da50), deletes the
// entry with that player byte (+78h) from the chain at +7E0h (chained through +70h),
// reports every record of the current slot's list (+550h from the 4Ch-byte slots, next
// at +10h) belonging to that player through 00440410 (the list is re-read after each),
// then redraws the main window when it is visible.
static void Obj_RemovePlayer(P<u8> self, P<u32> msg) {
    u32 who = msg[2];
    call_this(0x0044da50, 0x004a98b0u, who);
    P<u32> prev = 0u;
    for (P<u32> e = *P<u32>(self + 0x7e0); e != 0; e = e[0x1c]) {
        if ((s32)who < 0) break;
        if (who == *P<u8>((u32)e + 0x78)) {
            if (prev != 0) prev[0x1c] = e[0x1c];
            else *P<u32>(self + 0x7e0) = e[0x1c];
            e[0x1c] = 0;
            if (e != 0) call_virtual(e, 0x00, 1u);
            break;
        }
        prev = e;
    }
    P<u32> r = *P<u32>(self + *P<s32>(self + 0x7d0) * 0x4c + 0x550);
    while (r != 0) {
        if (*P<u8>((u32)r + 12) == who) {
            call_this(0x00440410, self, r[0], (u8)*P<u8>((u32)r + 12), (u8)*P<u8>((u32)r + 13));
            r = *P<u32>(self + *P<s32>(self + 0x7d0) * 0x4c + 0x550);
        } else {
            r = r[4];
        }
    }
    if (call_import(0x00477388, *P<u32>(*P<u32>(G<u32>(0x004fd378) + 0x220) + 8)) != 0) {
        call_this(0x00409970, *P<u32>(G<u32>(0x004fd378) + 0x220));
        call_this(0x00426b90, *P<u32>(G<u32>(0x004fd378) + 0x220), *P<u32>(*P<u32>(G<u32>(0x004fd378) + 0x220) + 8), 0u, 0u, 0u);
    }
}
DECOMP_THISCALL(0x0043fb50, Obj_RemovePlayer);

// 0043fc50: VC5's strength reduction (0043d93c, traced with
// C2TRACE_SR) pairs the loop's address candidates in order (flag, value, link, the slot itself, the update's offset);
// the slot must be indexed as `self->slots[i]` (a real array) and reach as many uses as the snowballed value base,
// or the update's offset is derived from the value field (`mov ebx,-560h; lea ebx,[ebx+esi+48h]`).
struct BoardUpdSlot {  // a 4Ch-byte board slot: id at +0, flag at +36h, link at +44h, value at +48h
    s32 id;  // +0
    u8 pad0[0x36 - 4];
    u8 flag;  // +36h
    u8 pad1[0x44 - 0x37];
    s32 link;  // +44h
    s32 value;  // +48h
};
struct BoardUpdState {  // the board object (same one as 0043e560's): slots from +518h, 9 of them
    u8 pad0[4];
    u8 started;  // +4
    u8 pad1[3];
    u32 f8;  // +8
    s32 f0c;  // +0Ch
    s32 f10;  // +10h
    u8 pad2[0x518 - 0x14];
    BoardUpdSlot slots[9];  // +518h
    s32 mode;  // +7C4h
    u8 pad3[4];
    P<BoardUpdSlot> chosen;  // +7CCh
    s32 chosen_index;  // +7D0h
    s32 chosen_id;  // +7D4h
    s32 f7d8;  // +7D8h
};
struct BoardUpdMsg {  // the update message: slots at +8, two bytes at +14h and +15h, word at +10h
    u8 pad0[8];
    P<BoardUpdSlot> slots;  // +8
    u32 f0c;
    u32 f10;  // +10h
    u8 b14;  // +14h
    u8 b15;  // +15h
};
struct BoardUpdWindow {  // the object at +220h of 004FD378: window handle at +8
    u8 pad0[8];
    u32 hwnd;  // +8
};
struct BoardUpdApp {
    u8 pad0[0x220];
    P<BoardUpdWindow> window;  // +220h
};

// 0043fc50: takes in a board update: copies its three small fields, then each of the 9 slots
// (0x442750 copies the slot over; the value at +48h is kept) and reacts to what changed: the chosen slot
// (id at +7D4h) toggles by its flag byte (00440310 / 00440390), and is remembered with its
// index; other slots that became empty or whose link/value changed get 0043d6c0 / 0043d250.
// Afterwards it marks the board started (0043d250(0)), re-runs 0043d520 if the chosen slot's
// value changed, tells 0040a4a0 the chosen index in mode 0 and repaints the window when visible.
static void Board_TakeUpdate(P<BoardUpdState> self, P<BoardUpdMsg> msg) {
    s32 chosen = 0;
    self->f0c = msg->b14;
    self->f10 = msg->b15;
    bool changed = false;
    self->f8 = msg->f10;
    s32 i = 0;
    do {
        bool was_empty;
        bool was_used;
        if (self->slots[i].id == 0) {
            was_empty = true;
            was_used = false;
        } else if (self->slots[i].id != 0) {  // STAND-IN: the repeated test gives slots[i] the 8th use that bases the loop's pointer at the slot
            was_used = true;
            was_empty = false;
        }
        u8 old_flag = self->slots[i].flag;
        s32 old_value = self->slots[i].value;
        call_this(0x00442750, P<BoardUpdSlot>(&self->slots[i]), msg->slots + i);
        self->slots[i].value = old_value;
        if (self->slots[i].id == self->chosen_id) {
            if (old_flag != 0) {
                if (self->slots[i].flag == 0) call_this(0x00440310, self);
            } else if (self->slots[i].flag != 0) {
                call_this(0x00440390, self);
            }
            if (self->chosen_index != i) {
                chosen = i;
                self->chosen = &self->slots[i];
                self->chosen_index = i;
            } else {
                s32 want = msg->slots[i].value;
                if (want != self->slots[i].value) changed = true;
            }
        } else if (self->slots[i].id == 0) {
            if (was_used || self->slots[i].link == 0) call_this(0x0043d6c0, self, i);
        } else {
            if (was_empty || old_value != msg->slots[i].value) call_this(0x0043d250, self, self->slots[i].id);
        }
        i++;
    } while (i < 9);
    if (self->started == 0) {
        self->started = 1;
        call_this(0x0043d250, self, 0u);
    }
    if (changed) call_this(0x0043d520, self, self->f7d8);
    if (self->mode == 0) call_this(0x0040a4a0, P<BoardUpdApp>(G<u32>(0x004fd378))->window, chosen);
    if (call_import(0x00477388, P<BoardUpdApp>(G<u32>(0x004fd378))->window->hwnd) != 0) {
        call_this(0x00409970, P<BoardUpdApp>(G<u32>(0x004fd378))->window);
        call_this(0x00426b90, P<BoardUpdApp>(G<u32>(0x004fd378))->window, P<BoardUpdApp>(G<u32>(0x004fd378))->window->hwnd, 0u, 0u, 0u);
    }
}
DECOMP_THISCALL(0x0043fc50, Board_TakeUpdate);
