// obj22_00419fd0: object 22 of the game code, functions 00419fd0..0041e1f0; where it starts: likely (config/files.tsv)
#include "decomp/decomp.h"
// DECOMP_SYMBOLS 136: STAND-IN, the names the original's headers declared in front of this object's code

// 00419fd0: dialog procedure: on WM_INITDIALOG (110h) fits the parent window's rectangle to the
// desktop's (00425a50) and moves the parent there; returns 0.
static u32 Dialog_CenterParent(u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    if (msg == 0x110) {
        StackBuf rcParent(16);
        StackBuf rcDesk(16);
        u32 parent = call_import(0x0047729c, hwnd);
        call_import(0x0047737c, parent, rcParent.a);
        u32 desktop = call_import(0x00477364);
        call_import(0x0047737c, desktop, rcDesk.a);
        rt_call(0x00425a50, rcDesk.a, rcParent.a);
        P<s32> r(rcParent.a);
        call_import(0x00477258, parent, r[0], r[1], r[2] - r[0], r[3] - r[1], 0u);
    }
    return 0;
}
DECOMP_STDCALL(0x00419fd0, Dialog_CenterParent);

struct ChooseScreen {
    u8 pad000[0x8];
    u32 hwnd;  // 8
    u8 pad00c[0x31];
    u8 moving;  // 3D
    u8 pad03e[0x2];
    u32 move_step;  // 40
    u8 pad044[0x1c];
    u32 home_x;  // 60
    u32 home_y;  // 64
    u8 pad068[0x8];
    u32 away_x;  // 70
    u32 away_y;  // 74
    u8 pad078[0x74];
    u32 state;  // EC
    u8 pad0f0[0x94];
    u32 counter_obj;  // 184
    u8 choosing;  // 188
    u8 pad189[0x3];
    u32 timer;  // 18C
    u32 delay;  // 190
    u8 pad194[0x14c];
    u32 strip;  // 2E0
    u8 pad2e4[0x8c];
    u8 values[16];  // 370
    u8 pad380[0x4];
    u32 choice;  // 384
    u8 opened;  // 388
    u8 pad389[0x103];
    u32 entries[8];  // 48C
};
// 0041a050: switches the screen to state 9 (unless already there): sets the timer value +190 to 200, creates the
// timer at +18C when there is none (import 00477300), runs 00454c30(1, 0) on the control at +2E0, moves through
// virtual slot 0Ch to the position at +70/+74, sets +3D and clears +40, and repaints through 00426b90.
static void Screen_EnterState9(P<ChooseScreen> self) {
    if (self->state != 9) {
        u32 timer = self->timer;
        self->delay = 200;
        if (timer == 0) self->timer = call_import(0x00477300, self->hwnd, 0x44, 200, 0);
        self->choice = 0xffffffff;
        self->state = 9;
        call_this(0x00454c30, self->strip, 1, 0);
        call_virtual(self, 0xc, self->away_x, self->away_y, 0, 1);
        self->moving = 1;
        self->move_step = 0;
        call_this(0x00426b90, self, self->hwnd, 0, 0, 0);
    }
}
DECOMP_THISCALL(0x0041a050, Screen_EnterState9);

// The 39Ch-byte record of 0041a0e0 (constructor 00442850): text at +25h and +43h, bytes at +40h..+42h.
struct Rec39c {
    u8 pad0[0x25];
    u8 text25[0x1b];
    u8 b40, b41, b42;
    u8 text43[1];
};
// The owner of 0041a0e0: the record at +184h, flags at +188h/+189h, values at +298h.. and
// -1 markers at +384h and +6F0h.
struct RecOwner {
    u8 pad0[0x184];
    P<Rec39c> rec;
    u8 f188, f189;
    u8 pad1[0x298 - 0x18a];
    u32 v298, v29c, v2a0;
    u8 pad2[0x384 - 0x2a4];
    u32 f384;
    u8 pad3[0x6f0 - 0x388];
    u32 f6f0;
};

// 0041a0e0: replaces the record at +184h by a new one (deleting the old, virtual slot 0; new
// 39Ch bytes, constructor 00442850) with the texts "0047E4EC" copied to +43h and the one at
// 004AA4A8 + 6 to +25h, takes the record's bytes +40h..+42h into +298h..+2A0h, sets +6F0h and
// +384h to -1, clears +189h and sets +188h when it was clear.
static void RecOwner_NewRecord(P<RecOwner> self) {
    if (self->rec != 0) {
        call_virtual(self->rec, 0, 1u);
        self->rec = (P<Rec39c>)0u;
    }
    self->rec = new_object(0x39c, 0x00442850);
    str_copy(P<u8>(&self->rec->text43[0]), 0x0047e4ecu);
    str_copy(P<u8>(&self->rec->text25[0]), G<u32>(0x004aa4a8) + 6);
    self->v298 = self->rec->b40;
    self->v29c = self->rec->b41;
    self->v2a0 = self->rec->b42;
    self->f6f0 = 0xffffffff;
    self->f384 = 0xffffffff;
    self->f189 = 0;
    if (self->f188 == 0) self->f188 = 1;
}
DECOMP_THISCALL(0x0041a0e0, RecOwner_NewRecord);

struct ResetWin {
    u32 vtbl;
    u8 pad0[4];
    u32 hwnd;
    u8 pad1[0x3d - 0xc];
    u8 f3d;
    u8 pad2[2];
    u32 f40;
    u8 pad3[0x60 - 0x44];
    u32 w60;
    u32 h64;
    u8 pad4[0xec - 0x68];
    u32 fec;
    u8 pad5[0x18c - 0xf0];
    u32 timer;
    u8 pad6[0x2b0 - 0x190];
    u8 f2b0;
    u8 f2b1;
    u8 chosen;
    u8 pad7[0x2b8 - 0x2b3];
    s32 f2b8;
    s32 f2bc;
    u8 pad8[0x2e0 - 0x2c0];
    u32 f2e0;
    u8 pad9[0x384 - 0x2e4];
    s32 f384;
    u8 pad10[0x48c - 0x388];
    u32 items[0x40];
};

// 0041a210: restarts the palette with a new chosen color.
static void Palette_Reset(P<ResetWin> self, u8 chosen, u8 force) {
    u32 old = self->chosen;
    self->chosen = chosen;
    self->f2bc = -1;
    self->f2b8 = -1;
    self->f384 = -1;
    if (self->timer != 0) {
        call_import(0x004772f0, self->hwnd, self->timer);
        self->timer = 0;
    }
    self->fec = 1;
    self->f384 = -1;
    self->f3d = 0;
    self->f40 = 0;
    call_this(0x00454c30, self->f2e0, 0u, 0u);
    call_virtual(self, 0xc, self->w60, self->h64, 0u, 1u);
    call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
    for (int i = 0; i < 0x40; i++) {
        u32 o = self->items[i];
        if (o != 0) {
            call_virtual(o, 0, 1u);
            self->items[i] = 0;
        }
    }
    self->f2b1 = 1;
    self->f2b0 = 1;
    u32 r = call_this(0x004442b0, G<u32>(0x004fd3b0), (u8)self->chosen, 2u, 1u, 0u);
    if (r == 0) {
        self->f2b0 = 0;
    } else {
        call_virtual(r, 0, 1u);
    }
    call_this(0x00419560, self);
    call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
    call_this(0x00419260, self, 1u);
    if (old == self->chosen && force == 0) {
        call_this(0x00418a90, self, 0u, 0u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        return;
    }
    call_this(0x00418e20, self, 1u, 1u);
}
DECOMP_THISCALL(0x0041a210, Palette_Reset);

// The choose screen (as ChooseScreen in an earlier source file; a copy under its own name for this file).
struct ChooseScreenB {
    u8 pad000[0x8];
    u32 hwnd;  // 8
    u8 pad00c[0x31];
    u8 moving;  // 3D
    u8 pad03e[0x2];
    u32 move_step;  // 40
    u8 pad044[0x1c];
    u32 home_x;  // 60
    u32 home_y;  // 64
    u8 pad068[0x8];
    u32 away_x;  // 70
    u32 away_y;  // 74
    u8 pad078[0x74];
    u32 state;  // EC
    u8 pad0f0[0x94];
    u32 counter_obj;  // 184
    u8 choosing;  // 188
    u8 pad189[0x3];
    u32 timer;  // 18C
    u32 delay;  // 190
    u8 pad194[0x14c];
    u32 strip;  // 2E0
    u8 pad2e4[0x8c];
    u8 values[16];  // 370
    u8 pad380[0x4];
    u32 choice;  // 384
    u8 opened;  // 388
    u8 pad389[0x103];
    u32 entries[8];  // 48C
};
struct ChooseEntryB {
    u8 pad000[0x8];
    u32 width;  // 8
    u32 height;  // C
};
// 0041a360: picks entry idx (argument): with the flag at +188 set, leaves state 9 if needed (releases the timer
// at +18C, resets to state 1, 00454c30(0, 0) on +2E0, moves via slot 0Ch to +60/+64, repaints), then enters state 2
// with the choice stored at +384 and opens the object at +48C + idx * 4 centered (half its size at +08/+0C) through
// virtual slot 10h; with the flag clear it only raises the counter byte of the object at +184 (+93) to
// the choice's value + 1 and repaints.
// Depends on the names before it: it fails with 128 or more extra names in front (and, without
// 00427370 in this file, also alone). Needs the (u8) cast: `idx & 0xff` gives [edx+esi+370h] here.
static void Screen_Choose(P<ChooseScreenB> self, u32 idx) {
    if (self->choosing) {
        if (self->state == 9) {
            u32 timer = self->timer;
            if (timer) {
                call_import(0x004772f0, self->hwnd, timer);
                self->timer = 0;
            }
            self->state = 1;
            self->moving = 0;
            self->move_step = 0;
            call_this(0x00454c30, self->strip, 0, 0);
            call_virtual(self, 0xc, self->home_x, self->home_y, 0, 1);
            call_this(0x00426b90, self, self->hwnd, 0, 0, 0);
        }
        self->state = 2;
        self->choice = idx;
        P<ChooseEntryB> obj = self->entries[idx];
        StackBuf pos(8);
        *P<u32>(pos.a) = obj->width >> 1;
        *P<u32>(pos.a + 4) = obj->height >> 1;
        call_virtual(self, 0x10, obj, 0, pos.a, 0, 1);
        self->opened = 0;
    } else {
        *P<u8>(self->counter_obj + 0x93) = self->values[(u8)idx] + 1;
        call_this(0x004189a0, self);
        call_this(0x00426b90, self, self->hwnd, 0, 0, 0);
    }
}
DECOMP_THISCALL(0x0041a360, Screen_Choose);
struct ModeWin {
    u32 vtbl;
    u8 pad0[4];
    u32 hwnd;
    u8 pad1[0x3d - 0xc];
    u8 f3d;
    u8 pad2[2];
    u32 f40;
    u8 pad3[0x60 - 0x44];
    u32 w60;
    u32 h64;
    u8 pad4[0xec - 0x68];
    s32 fec;
    u8 pad5[0x18c - 0xf0];
    u32 timer;
    u8 pad6[0x2b0 - 0x190];
    u8 f2b0;
    u8 mode;
    u8 pad7[0x2b8 - 0x2b2];
    s32 f2b8;
    s32 f2bc;
    u8 pad8[0x2e0 - 0x2c0];
    u32 f2e0;
    u8 pad9[0x308 - 0x2e4];
    u32 btn[6];
    u8 pad10[0x384 - 0x320];
    s32 f384;
    u8 pad11[0x48c - 0x388];
    u32 items[0x40];
};

// 0041a460: while the buttons are live, finds which of the six sits under the point and stores its
// number as the mode (+2B1h); when the mode changed, clears the cached items and the timer and redraws.
static void Mode_Update(P<ModeWin> self, s32 x, s32 y) {
    u32 old = self->mode;
    if (self->f2b0 != 0) {
        if (call_import(0x0047734c, self->btn[0] + 4, x, y)) self->mode = 1;
        else if (call_import(0x0047734c, self->btn[1] + 4, x, y)) self->mode = 2;
        else if (call_import(0x0047734c, self->btn[2] + 4, x, y)) self->mode = 3;
        else if (call_import(0x0047734c, self->btn[3] + 4, x, y)) self->mode = 4;
        else if (call_import(0x0047734c, self->btn[4] + 4, x, y)) self->mode = 5;
        else if (call_import(0x0047734c, self->btn[5] + 4, x, y)) self->mode = 6;
        if (old != self->mode) {
            self->f2bc = -1;
            self->f2b8 = -1;
            self->f384 = -1;
            for (int i = 0; i < 0x40; i++) {
                u32 o = self->items[i];
                if (o != 0) {
                    call_virtual(o, 0, 1u);
                    self->items[i] = 0;
                }
            }
            if (self->fec == 9) {
                if (self->timer != 0) {
                    call_import(0x004772f0, self->hwnd, self->timer);
                    self->timer = 0;
                }
                self->fec = 1;
                // STAND-IN: the join's first statements copied into this arm (tail merge folds them back)
                self->f3d = 0;
                self->f40 = 0;
                call_this(0x00454c30, self->f2e0, 0u, 0u);
                call_virtual(self, 0xc, self->w60, self->h64, 0u, 1u);
                call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
                goto redraw;
            } else {
                if (self->timer != 0) {
                    call_import(0x004772f0, self->hwnd, self->timer);
                    self->timer = 0;
                }
                self->fec = 1;
                self->f384 = -1;
            }
            self->f3d = 0;
            self->f40 = 0;
            call_this(0x00454c30, self->f2e0, 0u, 0u);
            call_virtual(self, 0xc, self->w60, self->h64, 0u, 1u);
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        redraw:
            call_this(0x004198b0, self);
            call_this(0x00419260, self, 1u);
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
            call_this(0x00418e20, self, 1u, 1u);
        }
    }
}
DECOMP_THISCALL(0x0041a460, Mode_Update);

struct NameList {  // a scrolling list of names with up and down buttons
    u32 vt;
    u32 p4;
    u32 hwnd;           // +8
    u8 pad0c[0xec - 0xc];
    u32 state;          // +ECh
    u8 padf0[0x148 - 0xf0];
    u32 upButton;       // +148h (its rectangle at +4)
    u32 downButton;     // +14Ch
    Rect rows;          // +150h
    u8 pad160[0x170 - 0x160];
    s32 first;          // +170h
    s32 last;           // +174h
    s32 rowHeight;      // +178h
    s32 page;           // +17Ch
    u8 atEnd;           // +180h
    u8 pad181[3];
    u32 target;         // +184h
    u8 pad188[0x1a0 - 0x188];
    Rect area;          // +1A0h
    u8 pad1b0[0x1ec - 0x1b0];
    u32 x1ec, x1f0;     // +1ECh, +1F0h
    u8 pad1f4[0x59e - 0x1f4];
    u8 names[0x6f0 - 0x59e]; // +59Eh: 13 bytes each
    s32 selected;       // +6F0h
    s32 limit;          // +6F4h
};

// 0041a650: a click at (x, y) on the name list: the up button (+148h) scrolls a page up, the
// down button (+14Ch) one further down (unless at the end), each pressed for 50 ms; a click on
// a row (+150h) selects the name there (+6F0h), copies it into the target (+184h, +10h; its
// flag +24h set from the index past the limit +6F4h) and redraws.
static void NameList_Click(P<NameList> self, s32 x, s32 y) {
    if (call_import(0x0047734c, self->upButton + 4, x, y) != 0) {
        call_this(0x00454c30, self->upButton, 1u, 0u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        if (self->first > 0) {
            s32 f = self->first - self->page;
            self->first = f;
            if (f < 0) self->first = 0;
            call_this(0x00419680, self);
        }
        call_import(0x004770c4, 0x32u);
        call_this(0x00454c30, self->upButton, 0u, 0u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        return;
    }
    if (call_import(0x0047734c, self->downButton + 4, x, y) != 0) {
        call_this(0x00454c30, self->downButton, 1u, 0u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        if (self->atEnd == 0) {
            self->first = self->last + 1;
            call_this(0x00419680, self);
        }
        call_import(0x004770c4, 0x32u);
        call_this(0x00454c30, self->downButton, 0u, 0u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        return;
    }
    if (call_import(0x0047734c, P<Rect>(&self->rows), x, y) != 0) {
        s32 dy = y - self->rows.top;
        if (self->rowHeight != 0) {
            s32 index = dy / self->rowHeight + self->first;
            StackBuf name(16);
            str_copy(name.a, P<u8>(&self->names[index * 13]));
            if (*P<u8>(name.a) != 0) {
                self->selected = index;
                if (self->target != 0) {
                    if (self->limit <= index) *P<u8>(self->target + 0x24) = 1;
                    else *P<u8>(self->target + 0x24) = 0;
                    str_copy(self->target + 0x10, name.a);
                }
                call_virtual(self, 0xc, self->x1ec, self->x1f0, 0u, 1u);
                self->state = 6;
                call_this(0x004189a0, self);
                call_this(0x00426b70, self, *P<Rect>(&self->area));
            }
        }
    }
}
DECOMP_THISCALL(0x0041a650, NameList_Click);

struct TimerWin {
    u8 pad0[8];
    u32 hwnd;
    u8 pad1[0xec - 0xc];
    s32 mode;
    u8 pad2[0x184 - 0xf0];
    u32 hot;
    u8 armed;
    u8 pad3[3];
    u32 timer;
    s32 delay;
    u8 active;
    u8 pad4[3];
    s32 count;
    u8 pad5[0x1a0 - 0x19c];
    s32 areaL;
    s32 areaT;
    u8 pad6[0x250 - 0x1a8];
    u32 f250;
    u8 f254;
};

// 0041a8a0: window message step: timer 44h (hot-spot hover repeat: speeds the timer up while the
// pointer stays over a hot spot), 4Dh and 53h; every message ends in DefWindowProc.
static void Timer_Message(P<TimerWin> self, u32 hwnd, u32 msg, u32 wp, u32 lp) {
    StackBuf pt(8);
    switch (wp) {
    case 0x44:
        if (self->active != 0 && self->mode == 9) {
            call_import(0x004772d4, pt.a);
            call_import(0x004772d8, self->hwnd, pt.a);
            P<Rect> ar = (u32)self + 0x1a0;
            if (call_import(0x0047734c, ar, *P<s32>(pt.a), *P<s32>(pt.a + 4)) != 0 && self->armed != 0) {
                Point d;  // the offset in the hot area, passed by value
                d.x = *P<s32>(pt.a) - ar->left;
                d.y = *P<s32>(pt.a + 4) - self->areaT;
                if ((u8)call_this(0x00442d30, self->hot, *P<PointC>(&d)) != 0) {
                    call_import(0x004772f0, self->hwnd, self->timer);
                    if (self->delay > 0x32) self->delay -= 0x19;
                    self->timer = call_import(0x00477300, self->hwnd, 0x44u, self->delay, 0u);
                    if (self->count <= 0) {
                        self->count = 10;
                        call_this(0x00447930, 0x004855e8u, 0x501fu);
                    }
                    call_this(0x004189a0, self);
                    call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
                } else {
                    self->delay = 200;
                }
            }
        }
        break;
    case 0x4d:
        if (self->mode == 5) call_this(0x00418450, self, self->f250, (u8)self->f254, G<u32>(0x004aad2c), G<u32>(0x004aad30));
        break;
    case 0x53:
        if (self->count != 0) self->count -= 1;
        break;
    }
    call_import(0x00477358, hwnd, msg, wp, lp);
}
DECOMP_THISCALL(0x0041a8a0, Timer_Message);

// 0041aa40: window message handler of a screen object: clears the byte at +194; with state (+EC) 8 or 0Ah does
// nothing; state 5 goes back to state 1, releases the handle at +24C (import 004772F0 on the window at +08), runs
// 00454c30(0, 0) on the controls at +2A4, +2A8 and +2AC and repaints through 00426b90; state 9 clears +3D and
// +24 and sets +40. Result 0.
static u32 Screen_OnMessageA(P<u8> self, u32 /*a*/, u32 /*b*/, u32 /*c*/, u32 /*d*/) {
    u32 state = *P<u32>(self + 0xec);
    self[0x194] = 0;
    if (state == 8 || state == 0xa) return 0;
    if (state == 5) {
        u32 h = *P<u32>(self + 0x24c);
        *P<u32>(self + 0xec) = 1;
        if (h) {
            call_import(0x004772f0, *P<u32>(self + 8), h);
            *P<u32>(self + 0x24c) = 0;
        }
        call_this(0x00454c30, *P<u32>(self + 0x2a4), 0, 0);
        call_this(0x00454c30, *P<u32>(self + 0x2a8), 0, 0);
        call_this(0x00454c30, *P<u32>(self + 0x2ac), 0, 0);
        call_this(0x00426b90, self, *P<u32>(self + 8), 0, 0, 0);
        return 0;
    }
    if (state == 9) {
        self[0x3d] = 0;
        *P<u32>(self + 0x24) = 0;
        *P<u32>(self + 0x40) = 1;
    }
    return 0;
}
DECOMP_THISCALL(0x0041aa40, Screen_OnMessageA);

// 0041aae0: the state-5 part of 0041aa40 alone (no byte at +194, no state 9 case): result 0.
static u32 Screen_OnMessageB(P<u8> self, u32 /*a*/, u32 /*b*/, u32 /*c*/, u32 /*d*/) {
    u32 state = *P<u32>(self + 0xec);
    if (state != 8 && state != 0xa && state == 5) {
        u32 h = *P<u32>(self + 0x24c);
        *P<u32>(self + 0xec) = 1;
        if (h) {
            call_import(0x004772f0, *P<u32>(self + 8), h);
            *P<u32>(self + 0x24c) = 0;
        }
        call_this(0x00454c30, *P<u32>(self + 0x2a4), 0, 0);
        call_this(0x00454c30, *P<u32>(self + 0x2a8), 0, 0);
        call_this(0x00454c30, *P<u32>(self + 0x2ac), 0, 0);
        call_this(0x00426b90, self, *P<u32>(self + 8), 0, 0, 0);
    }
    return 0;
}
DECOMP_THISCALL(0x0041aae0, Screen_OnMessageB);

// 0041ab70: mouse click handler (the position is in the last argument: x in the low word, y in the high word):
// ignored in states 8 and 0Ah; in state 7 a click inside the rectangle at +128 (import 0047734C) goes to state 1,
// runs 004189a0 and 00426b70 with the rectangle at +1A0. Everything else goes to import 00477358.
static u32 Screen_OnClick(P<u8> self, u32 a, u32 b, u32 c, u32 pos) {
    u32 x = pos & 0xffff;
    u32 y = pos >> 16;
    u32 state = *P<u32>(self + 0xec);
    if (state == 8 || state == 0xa) return 0;
    if (state == 7 && call_import(0x0047734c, self + 0x128, x, y)) {
        *P<u32>(self + 0xec) = 1;
        call_this(0x004189a0, self);
        call_this(0x00426b70, self, *P<Rect>(self + 0x1a0));
    }
    return call_import(0x00477358, a, b, c, pos);
}
DECOMP_THISCALL(0x0041ab70, Screen_OnClick);

struct EdRectBuilt {
    s32 left, top, right, bottom;
    EdRectBuilt(s32 l, s32 t, s32 r, s32 b) { left = l; top = t; right = r; bottom = b; }
    operator Rect() const { Rect r; r.left = left; r.top = top; r.right = right; r.bottom = bottom; return r; }
};
enum EdMode { ED_IDLE = 1, ED_LEVEL = 2, ED_NAME = 4, ED_PRESS = 6, ED_LIST = 7, ED_BUSY = 8, ED_BOARD = 9, ED_LOCKED = 10 };
#pragma pack(1)
struct EdScreen {
    u32 vtbl;
    u32 _4;
    u32 hwnd;                 // +8
    u8 _c[0x3d - 0xc];
    u8 dragging;              // +3D
    u8 _3e[2];
    u32 drag_part;            // +40
    u8 _44[0x60 - 0x44];
    s32 x;                    // +60
    s32 y;                    // +64
    u8 _68[0xec - 0x68];
    EdMode mode;              // +EC
    u32 _f0;
    u32 edit;                 // +F4: the name edit box
    u8 _f8[0x118 - 0xf8];
    Rect name_box;            // +118
    Rect list_box;            // +128
    Rect list_close;          // +138
    u8 _148[0x170 - 0x148];
    u32 f170;                 // +170
    u32 f174;                 // +174
    u8 _178[0x180 - 0x178];
    u8 f180;                  // +180
    u8 _181[3];
    u32 record;               // +184
    u8 has_record;            // +188
    u8 busy;                  // +189
    u8 _18a[2];
    u32 timer;                // +18C
    u8 _190[0x194 - 0x190];
    u8 clicked;               // +194
    u8 _195[3];
    s32 f198;                 // +198
    u8 _19c[4];
    Rect board;               // +1A0
    Rect rows_box;            // +1B0
    u32 button1c0;            // +1C0
    u32 button1c4;            // +1C4
    u8 _1c8[0x1d8 - 0x1c8];
    s32 ox;                   // +1D8
    s32 oy;                   // +1DC
    u8 _1e0[0x1e8 - 0x1e0];
    u32 blitter;              // +1E8
    s32 home_x;               // +1EC
    s32 home_y;               // +1F0
    u8 _1f4[0x21c - 0x1f4];
    Rect swatch_box;          // +21C
    u8 _22c[0x258 - 0x22c];
    Rect level_box0;          // +258
    Rect level_box1;          // +268
    Rect level_box2;          // +278
    u8 _288[0x2a4 - 0x288];
    u32 level_button0;        // +2A4
    u32 level_button1;        // +2A8
    u32 level_button2;        // +2AC
    u8 f2b0;                  // +2B0
    u8 f2b1;                  // +2B1
    u8 color;                 // +2B2
    u8 sound_on;              // +2B3
    u8 can_up;                // +2B4
    u8 can_down;              // +2B5
    u8 _2b6[2];
    s32 row_last;             // +2B8
    s32 row_first;            // +2BC
    u8 _2c0[4];
    u32 button2c4;            // +2C4
    u32 button2c8;            // +2C8
    u32 button2cc;            // +2CC
    Rect box2d0;              // +2D0
    u32 close_button;         // +2E0
    u32 button2e4;            // +2E4
    u32 button2e8;            // +2E8
    u32 name_button;          // +2EC
    u32 down_button;          // +2F0
    u32 up_button;            // +2F4
    Rect box2f8;              // +2F8
    u8 _308[0x320 - 0x308];
    Rect palette_box;         // +320
    u32 brick[16];            // +330
    u8 _370[0x384 - 0x370];
    s32 hover;                // +384
    u8 _388[4];
    Rect rows[16];            // +38C
    u32 entries[64];          // +48C
    u8 _58c[0x59d - 0x58c];
    u8 f59d;                  // +59D
    u8 _59e[0x6f8 - 0x59e];
    u32 sounds[17];           // +6F8
};
#pragma pack()

static inline void Ed_BlitMoved(EdScreen* s, Rect from, u32 at, u32 flag) {
    P<Rect>(at)->left = from.left + s->ox;
    P<Rect>(at)->right = from.right + s->ox;
    P<Rect>(at)->top = from.top + s->oy;
    P<Rect>(at)->bottom = from.bottom + s->oy;
    call_this(0x0042b050, s->blitter, from, G<u32>(0x004fd3c4), *P<Rect>(at), flag);
}

// The 2c4 button: `to` is a private local (no address taken), so C2 puts no load->store edges between the
// from copy and its stores; it stays in memory because every register is busy.
static inline void Ed_BlitButtonMoved(EdScreen* s, Rect from, u32 flag) {
    Rect to;
    to.left = from.left + s->ox;
    to.right = from.right + s->ox;
    to.top = from.top + s->oy;
    to.bottom = from.bottom + s->oy;
    // STAND-IN: from rebuilt field by field keeps its four registers alive for the argument (plain `from` is reread from memory)
    call_this(0x0042b050, s->blitter, Rect(from.left, from.top, from.right, from.bottom), G<u32>(0x004fd3c4), to, flag);
}

// 0041ac10: mouse button down on the layout editor screen (the point packed in the fourth argument).
// Nothing in states 8 and 0Ah; state 4 (editing the name) ends first. Then the point is tested against
// the name box, the layout list, the screen's buttons (save, delete, load, exit, help, palette, rows,
// levels, colors) and the board, each with its click sound and action. Returns 0.
static u32 EdScreen_OnButtonDown(P<EdScreen> self, u32 a, u32 b, u32 c, u32 pos) {
    EdScreen* s = self.n();
    { u32 dz0 = s->hwnd; if (dz0 == 0) { } } // STAND-IN: an empty block that leaves no code; it moves the operand order of the 2e8 sums
    StackVar<Point> pt;
    StackBuf rc(16);
    P<Point>(pt.a)->x = pos & 0xffff;
    s->clicked = 1;
    s32 mode = s->mode;
    P<Point>(pt.a)->y = pos >> 16;
    if (mode == 8 || mode == 10) return 0;
    if (mode == 4) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        s->mode = ED_IDLE;
        call_import(0x0047735c, s->edit, 0);
        call_import(0x00477360, s->hwnd);
        call_import(0x004772c0, s->edit, s->record + 0x43, 0x50u);
        call_this(0x004189a0, self);
        call_this(0x00426b70, self, *P<Rect>(&s->board));
    }
    if (call_import(0x0047734c, P<Rect>(&s->name_box), P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 && s->has_record == 0) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        s->mode = ED_NAME;
        if (str_cmp(s->record + 0x43, 0x0047e4ecu) == 0) call_import(0x00477294, s->edit, 0x004851d0u);
        else call_import(0x00477294, s->edit, s->record + 0x43);
        call_import(0x00477260, s->edit, 0xb1u, 0, 0xffffffffu);
        call_import(0x0047735c, s->edit, 5u);
        call_import(0x00477360, s->edit);
        return 0;
    }
    P<Rect> lb = P<Rect>(&s->list_box);
    if (lb == 0) { } // STAND-IN: a second use that leaves no code (the original's lea is first-fit)
    do { } while (lb == 0 && 0); // STAND-IN: the same use where another function was compiled before this one (an empty if is dropped too early there)
    if (call_import(0x0047734c, lb, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 && s->has_record == 0) {
        if (s->mode != 7) {
        if (call_import(0x0047734c, P<Rect>(&s->list_close), P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0) {
            call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
            call_this(0x00416e00, self);
            if (s->timer != 0) {
                call_import(0x004772f0, s->hwnd, s->timer);
                s->timer = 0;
            }
            s->mode = ED_IDLE;
            s->hover = -1;
            s->dragging = 0;
            s->drag_part = 0;
            call_this(0x00454c30, s->close_button, 0, 0);
            call_virtual(self, 0xc, s->x, s->y, 0, 1u);
            call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
            s->mode = ED_LIST;
            s->f180 = 0;
            s->f170 = 0;
            s->f174 = 0;
            call_this(0x00419680, self);
            // STAND-IN: called as returning a byte (same bytes) so C2 keeps this tail apart from the name button's
            call_this_as<u8>(0x00426b70, self, *P<Rect>(&s->board));
            return 0;
        }
        } else {
            call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
            call_this(0x0041a650, self, P<Point>(pt.a)->x, P<Point>(pt.a)->y);
            return 0;
        }
    }
    if (s->mode == 7) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        s->mode = ED_IDLE;
        call_this(0x004189a0, self);
        call_this(0x00426b70, self, *P<Rect>(&s->board));
    }
    if (call_import(0x0047734c, s->button2c4 + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        Ed_BlitButtonMoved(s, *P<Rect>(s->button2c4 + 4), 1u);
        call_this(0x00454c30, s->button2c4, 1u, 0);
        call_this(0x00426b70, self, *P<Rect>(s->button2c4 + 4));
        call_import(0x004770c4, 0x96u);
        call_virtual(self, 4);
        rt_call(0x00408130, 3u);
        return 0;
    }
    if (call_import(0x0047734c, s->name_button + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 &&
        *P<s32>(G<u32>(0x004fd3ac) + 0x7c4) == 2) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        if (*P<u16>(s->record + 0x3a) != 0) {
            call_this(0x00454c30, s->name_button, 0, 0);
            call_this(0x004451a0, G<u32>(0x004fd3b0), 4u, (u16)*P<u16>(s->record + 0x3a));
            *P<u16>(s->record + 0x3a) = 0;
            call_this(0x004189a0, self);
            call_this(0x00426b70, self, *P<Rect>(&s->board));
            call_this(0x00426b70, self, *P<Rect>(s->name_button + 4));
            return 0;
        }
        call_this(0x00454c30, s->name_button, 1u, 0);
        call_this(0x00426b70, self, *P<Rect>(s->name_button + 4));
        if (s->timer != 0) {
            call_import(0x004772f0, s->hwnd, s->timer);
            s->timer = 0;
        }
        s->mode = ED_IDLE;
        s->hover = -1;
        s->dragging = 0;
        s->drag_part = 0;
        call_this(0x00454c30, s->close_button, 0, 0);
        call_virtual(self, 0xc, s->x, s->y, 0, 1u);
        call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
        call_import(0x00477340, s->hwnd, 0x5f5u, 0, 0);
        call_import(0x00477340, s->hwnd, 0x5f6u, 0, 0);
        return 0;
    }
    if (call_import(0x0047734c, s->close_button + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0) {
        if (s->mode == 6) {
            call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
            call_this(0x00454c30, s->close_button, 1u, 0);
            call_this(0x00426b70, self, *P<Rect>(s->close_button + 4));
            if (*P<u16>(s->record + 0x3a) != 0) {
                call_this(0x00454c30, s->name_button, 0, 0);
                call_this(0x004451a0, G<u32>(0x004fd3b0), 4u, (u16)*P<u16>(s->record + 0x3a));
                *P<u16>(s->record + 0x3a) = 0;
            }
            u8 had = s->has_record;
            call_this(0x0041a0e0, self);
            call_this(0x004189a0, self);
            call_this(0x00418780, self, (u8)1);
            if (had == 0) call_this(0x0041a210, self, (u8)s->sound_on, 1u);
            else call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
            call_import(0x004770c4, 100u);
            call_this(0x00454c30, s->close_button, 0, 0);
            call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
            if (s->timer != 0) {
                call_import(0x004772f0, s->hwnd, s->timer);
                s->timer = 0;
            }
            s->mode = ED_IDLE;
            s->hover = -1;
            s->dragging = 0;
            s->drag_part = 0;
            call_this(0x00454c30, s->close_button, 0, 0);
            call_virtual(self, 0xc, s->x, s->y, 0, 1u);
            call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
            return 0;
        }
        if (s->mode != 9) {
            call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
            s->f198 = 0;
            call_this(0x0041a050, self);
            return 0;
        }
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        s->f198 = 0;
        if (s->mode == 9) {
            if (s->timer != 0) {
                call_import(0x004772f0, s->hwnd, s->timer);
                s->timer = 0;
            }
            s->mode = ED_IDLE;
            s->dragging = 0;
            s->drag_part = 0;
            call_this(0x00454c30, s->close_button, 0, 0);
            call_virtual(self, 0xc, s->x, s->y, 0, 1u);
            call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
        }
        return 0;
    }
    if (call_import(0x0047734c, s->button2e4 + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        call_this(0x00454c30, s->button2e4, 1u, 0);
        call_this(0x00426b70, self, *P<Rect>(s->button2e4 + 4));
        call_import(0x004770c4, 0x96u);
        if (s->mode == 6) {
            if (*P<u16>(s->record + 0x3a) != 0) {
                call_this(0x00454c30, s->name_button, 0, 0);
                call_this(0x004451a0, G<u32>(0x004fd3b0), 4u, (u16)*P<u16>(s->record + 0x3a));
                *P<u16>(s->record + 0x3a) = 0;
            }
            call_this(0x00444d00, G<u32>(0x004fd3b0), s->record, 0, 0);
            if (s->timer != 0) {
                call_import(0x004772f0, s->hwnd, s->timer);
                s->timer = 0;
            }
            s->mode = ED_IDLE;
            s->hover = -1;
            s->dragging = 0;
            s->drag_part = 0;
            call_this(0x00454c30, s->close_button, 0, 0);
            call_virtual(self, 0xc, s->x, s->y, 0, 1u);
            call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
            call_this(0x00454c30, s->button2e4, 0, 0);
            u8 had = s->has_record;
            call_this(0x0041a0e0, self);
            call_this(0x004189a0, self);
            call_this(0x00418780, self, (u8)1);
            if (had == 0) {
                call_this(0x0041a210, self, (u8)s->sound_on, 1u);
                return 0;
            }
            call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
            return 0;
        }
        call_virtual(G<u32>(0x004fd384), 8);
        call_virtual(self, 4);
        return 0;
    }
    if (call_import(0x0047734c, s->button2cc + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 && s->mode != 6) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        call_this(0x00454c30, s->button2cc, 1u, 0);
        call_this(0x00426b70, self, *P<Rect>(s->button2cc + 4));
        call_import(0x004770c4, 0x96u);
        call_virtual(G<u32>(0x004fd37c), 8);
        call_virtual(self, 4);
        return 0;
    }
    if (call_import(0x0047734c, P<Rect>(&s->box2d0), P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 ||
        (call_import(0x0047734c, s->button2cc + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 && s->mode == 6)) goto press2c8;
    if (call_import(0x0047734c, s->button2e8 + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 && s->f59d == 0) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        P<Rect>(rc.a)->left = P<Rect>(s->button2e8 + 4)->left + s->ox;
        P<Rect>(rc.a)->right = P<Rect>(s->button2e8 + 4)->right + s->ox;
        P<Rect>(rc.a)->top = P<Rect>(s->button2e8 + 4)->top + s->oy;
        P<Rect>(rc.a)->bottom = P<Rect>(s->button2e8 + 4)->bottom + s->oy;
        call_this(0x0042b050, s->blitter, *P<Rect>(s->button2e8 + 4), G<u32>(0x004fd3c4), *P<Rect>(rc.a), 0);
        call_this(0x00454c30, s->button2e8, 1u, 0);
        call_this(0x00426b70, self, *P<Rect>(s->button2e8 + 4));
        if (s->timer != 0) {
            call_import(0x004772f0, s->hwnd, s->timer);
            s->timer = 0;
        }
        s->mode = ED_IDLE;
        s->hover = -1;
        s->dragging = 0;
        s->drag_part = 0;
        call_this(0x00454c30, s->close_button, 0, 0);
        call_virtual(self, 0xc, s->x, s->y, 0, 1u);
        call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
        call_import(0x004770c4, 0x96u);
        s->has_record = s->has_record == 0;
        call_this(0x004189a0, self);
        call_this(0x00426b70, self, *P<Rect>(&s->board));
        P<Rect>(rc.a)->left = P<Rect>(s->button2e8 + 4)->left + s->ox;
        P<Rect>(rc.a)->right = P<Rect>(s->button2e8 + 4)->right + s->ox;
        P<Rect>(rc.a)->top = P<Rect>(s->button2e8 + 4)->top + s->oy;
        P<Rect>(rc.a)->bottom = P<Rect>(s->button2e8 + 4)->bottom + s->oy;
        call_this(0x0042b050, s->blitter, *P<Rect>(s->button2e8 + 4), G<u32>(0x004fd3c4), *P<Rect>(rc.a), 0);
        call_this(0x00454c30, s->button2e8, 0, 0);
        call_this(0x00426b70, self, *P<Rect>(s->button2e8 + 4));
        if (s->has_record == 0) {
            s->f2b1 = 1;
            s->sound_on = s->color;
            call_this(0x0041a210, self, (u8)0x1f, (u8)0);
        } else {
            call_this(0x0041a210, self, (u8)s->sound_on, (u8)0);
        }
        if (s->has_record != 0) return 0;
        s->mode = ED_NAME;
        u32 rec = s->record;
        if (str_cmp(rec + 0x43, 0x0047e4ecu) == 0) call_import(0x00477294, s->edit, 0x004851d0u);
        else call_import(0x00477294, s->edit, rec + 0x43);
        call_import(0x00477260, s->edit, 0xb1u, 0, 0xffffffffu);
        call_import(0x0047735c, s->edit, 5u);
        call_import(0x00477360, s->edit);
        return 0;
    }
    if (call_import(0x0047734c, s->up_button + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 &&
        s->has_record != 0 && s->can_up != 0) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        if (s->mode == 9) {
            if (s->timer != 0) {
                call_import(0x004772f0, s->hwnd, s->timer);
                s->timer = 0;
            }
            s->mode = ED_IDLE;
            s->dragging = 0;
            s->drag_part = 0;
            call_this(0x00454c30, s->close_button, 0, 0);
            call_virtual(self, 0xc, s->x, s->y, 0, 1u);
            call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
        }
        if (s->timer != 0) {
            call_import(0x004772f0, s->hwnd, s->timer);
            s->timer = 0;
        }
        s->mode = ED_IDLE;
        s->hover = -1;
        s->dragging = 0;
        s->drag_part = 0;
        call_this(0x00454c30, s->close_button, 0, 0);
        call_virtual(self, 0xc, s->x, s->y, 0, 1u);
        call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
        call_this(0x00454c30, s->up_button, 1u, 0);
        call_this(0x00426b70, self, *P<Rect>(s->up_button + 4));
        if (!call_this<bool>(0x00419260, self, (u8)1)) call_import(0x004770c4, 0x96u);
        call_this(0x00418e20, self, (u8)1, 1u);
        return 0;
    }
    if (call_import(0x0047734c, s->down_button + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 &&
        s->has_record != 0 && s->can_down != 0) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        if (s->mode == 9) {
            if (s->timer != 0) {
                call_import(0x004772f0, s->hwnd, s->timer);
                s->timer = 0;
            }
            s->mode = ED_IDLE;
            s->dragging = 0;
            s->drag_part = 0;
            call_this(0x00454c30, s->close_button, 0, 0);
            call_virtual(self, 0xc, s->x, s->y, 0, 1u);
            call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
        }
        if (s->timer != 0) {
            call_import(0x004772f0, s->hwnd, s->timer);
            s->timer = 0;
        }
        s->mode = ED_IDLE;
        s->hover = -1;
        s->dragging = 0;
        s->drag_part = 0;
        call_this(0x00454c30, s->close_button, 0, 0);
        call_virtual(self, 0xc, s->x, s->y, 0, 1u);
        call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
        call_this(0x00454c30, s->down_button, 1u, 0);
        call_this(0x00426b70, self, *P<Rect>(s->down_button + 4));
        if (!call_this<bool>(0x00419260, self, (u8)0)) call_import(0x004770c4, 0x96u);
        call_this(0x00418e20, self, 0, 1u);
        return 0;
    }
    if (call_import(0x0047734c, P<Rect>(&s->box2f8), P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 && s->has_record != 0) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        call_this(0x0041a460, self, P<Point>(pt.a)->x, P<Point>(pt.a)->y);
        return 0;
    }
    if (call_import(0x0047734c, s->button1c4 + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0) {
        call_this(0x00454c30, s->button1c4, 1u, 0);
        call_this(0x00426b70, self, *P<Rect>(s->button1c4 + 4));
        s32 pick = (s32)rt_call(0x00466150) % 10;
        call_this(0x004479d0, 0x004855e8u, pick + 0x5114, P<Rect>(s->button1c4 + 4)->left, P<Rect>(s->button1c4 + 4)->top, 4u);
        call_import(0x004770c4, 0x96u);
        call_this(0x00454c30, s->button1c4, 0, 0);
        call_this(0x00426b70, self, *P<Rect>(s->button1c4 + 4));
        return 0;
    }
    if (call_import(0x0047734c, s->button1c0 + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0) {
        s32 pick = (s32)rt_call(0x00466150) / 0x1999 + 0x526c;
        call_this(0x004479d0, 0x004855e8u, pick, P<Rect>(s->button1c4 + 4)->left, P<Rect>(s->button1c4 + 4)->top, 4u);
        return 0;
    }
    if (call_import(0x0047734c, P<Rect>(&s->palette_box), P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 && s->has_record != 0) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        s32 px = P<Point>(pt.a)->x;
        s32 py = P<Point>(pt.a)->y;
        for (u8 i = 0; i < 0x10; i++) {
            if (call_import(0x0047734c, s->brick[i] + 4, px, py) != 0) {
                if (s->color == i) return 0;
                if (s->f59d != 0) i += 0x10;
                call_this(0x0041a210, self, (u8)i, (u8)0);
                return 0;
            }
        }
        return 0;
    }
    if (call_import(0x0047734c, P<Rect>(&s->rows_box), P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        StackBuf at(8);
        *P<Point>(at.a) = *P<Point>(pt.a);
        if (s->row_last < 0) return 0;
        if (s->row_first < 0) return 0;
        s32 last = s->row_last - s->row_first;
        for (s32 k = 0; k <= last; ) {
            if (call_import(0x0047734c, P<Rect>(&s->rows[k]), P<Point>(at.a)->x, P<Point>(at.a)->y) != 0) {
                k += s->row_first;
                if (k == 0) { } // STAND-IN: a second use that leaves no code; the sum lands in k's EBX
                call_this(0x0041a360, self, k);
                return 0;
            }
            k++;
        }
        return 0;
    }
    if ((call_import(0x0047734c, P<Rect>(&s->level_box2), P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 ||
         call_import(0x0047734c, s->level_button2 + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0) && s->has_record != 0) {
        call_this(0x00418450, self, 2u, (u8)1, P<Point>(pt.a)->x, P<Point>(pt.a)->y);
        return 0;
    }
    if ((call_import(0x0047734c, P<Rect>(&s->level_box0), P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 ||
         call_import(0x0047734c, s->level_button0 + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0) && s->has_record != 0) {
        call_this(0x00418450, self, 0, (u8)1, P<Point>(pt.a)->x, P<Point>(pt.a)->y);
        return 0;
    }
    if ((call_import(0x0047734c, P<Rect>(&s->level_box1), P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 ||
         call_import(0x0047734c, s->level_button1 + 4, P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0) && s->has_record != 0) {
        call_this(0x00418450, self, 1u, (u8)1, P<Point>(pt.a)->x, P<Point>(pt.a)->y);
        return 0;
    }
    if (call_import(0x0047734c, P<Rect>(&s->swatch_box), P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 && s->has_record != 0) {
        call_this(0x004479d0, 0x004855e8u, 0x527au, s->swatch_box.left, s->swatch_box.top, 4u);
        call_this(0x00418340, self, P<Point>(pt.a)->x, P<Point>(pt.a)->y);
        return 0;
    }
    if (call_import(0x0047734c, P<Rect>(&s->board), P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 && s->has_record != 0) {
        if (s->mode == 9) {
            if (s->f198 <= 0) {
                s->f198 = 10;
                call_this(0x00447930, 0x004855e8u, 0x501fu);
            }
            s32 dx = P<Point>(pt.a)->x - s->board.left;
            s32 dy = P<Point>(pt.a)->y - s->board.top;
            if (dy == 0) { } // STAND-IN: an empty test that leaves no code
            PointC d2(dx, dy);
            if (!call_this<bool>(0x00442d30, s->record, d2)) return 0;
            call_this(0x004189a0, self);
            *P<Rect>(rc.a) = s->board;
            call_import(0x00477290, rc.a, 0x32u, 0x32u);
            call_this(0x00426b70, self, *P<Rect>(rc.a));
            return 0;
        } else if (s->mode == 2) {
            s32 pick = (s32)rt_call(0x00466150) % 0x11;
            call_this(0x004479d0, 0x004855e8u, s->sounds[pick], P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
            u16 id = *P<u16>(s->record + 0x3a);
            if (id != 0) {
                call_this(0x004451a0, G<u32>(0x004fd3b0), 4u, (u16)id);
                *P<u16>(s->record + 0x3a) = 0;
                call_this(0x00454c30, s->name_button, 0, 0);
                call_this(0x004189a0, self);
            }
            s32 dx2 = P<Point>(pt.a)->x - s->board.left;
            s32 top2 = s->board.top;
            s32 dy2 = P<Point>(pt.a)->y - top2;
            s32 idx = s->hover - s->row_first;
            if (top2 == 0) { } // STAND-IN: an empty test after idx keeps top2 live across idx, so top2 takes EBX
            do { } while (idx == 0 && 0); // STAND-IN: keeps top2 in EBX where another function was compiled before this one
            u32 entry = s->entries[idx];
            PointC at2(dx2, dy2);
            if (call_this<bool>(0x00442c90, s->record, (u8)s->color, (u8)s->f2b1, (u8)(s->hover + 1),
                                at2,
                                (u8)*P<u8>(entry + 8), (u8)*P<u8>(entry + 0xc)) && s->has_record != 0) {
                s->busy = 1;
                call_this(0x004436c0, G<u32>(0x004fd3b0), s->record, G<u32>(0x004fd3c4), *P<Rect>(&s->board), s->hwnd);
            } else {
                call_this(0x004189a0, self);
            }
            *P<Rect>(rc.a) = s->board;
            call_import(0x00477290, rc.a, 0x32u, 0x32u);
            call_this(0x00426b70, self, *P<Rect>(rc.a));
            return 0;
        }
    }
    if (call_import(0x0047734c, P<Rect>(&s->board), P<Point>(pt.a)->x, P<Point>(pt.a)->y) != 0 && s->mode == 1) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
        call_virtual(self, 0xc, s->home_x, s->home_y, 0, 1u);
        s->mode = ED_PRESS;
        return 0;
    }
    if (s->mode != 6) return 0;
    call_this(0x00447930, 0x004855e8u, 0x5015u);
    if (s->timer != 0) {
        call_import(0x004772f0, s->hwnd, s->timer);
        s->timer = 0;
    }
    s->mode = ED_IDLE;
    s->hover = -1;
    s->dragging = 0;
    s->drag_part = 0;
    call_this(0x00454c30, s->close_button, 0, 0);
    call_virtual(self, 0xc, s->x, s->y, 0, 1u);
    call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
    return 0;
press2c8:
    call_this(0x004479d0, 0x004855e8u, 0x5015u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
    call_this(0x00454c30, s->button2c8, 1u, 0);
    call_this(0x00426b70, self, *P<Rect>(s->button2c8 + 4));
    call_import(0x004770c4, 0x96u);
    if (*P<u8>(s->record + 0x10) == 0) {
        call_import(0x0047725c, 0x30u);
        if (s->timer != 0) {
            call_import(0x004772f0, s->hwnd, s->timer);
            s->timer = 0;
        }
        s->mode = ED_IDLE;
        s->hover = -1;
        s->dragging = 0;
        s->drag_part = 0;
        call_this(0x00454c30, s->close_button, 0, 0);
        call_virtual(self, 0xc, s->x, s->y, 0, 1u);
        call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
        s->f180 = 0;
        s->f170 = 0;
        s->f174 = 0;
        bool had = false;
        if (s->has_record != 0) {
            s->has_record = 0;
            call_this(0x004189a0, self);
            had = true;
        }
        s->mode = ED_LIST;
        call_this(0x00419680, self);
        P<Point>(pt.a)->x = (P<Rect>(&s->list_close) - 1)->left + 0x19;
        P<Point>(pt.a)->y = (P<Rect>(&s->list_close) - 1)->top + 0x46;
        call_import(0x00477378, s->hwnd, pt.a);
        call_import(0x00477250, P<Point>(pt.a)->x, P<Point>(pt.a)->y);
        call_this(0x00426b90, self, s->hwnd, 0, (u8)0, P<Rect>(&s->board));
        if (had) {
            s->sound_on = s->color;
            call_this(0x0041a210, self, (u8)0x1f, (u8)0);
        }
        s->mode = ED_LIST;
        call_this(0x00454c30, s->button2c8, 0, 0);
        call_this(0x00426b70, self, *P<Rect>(s->button2c8 + 4));
        return 0;
    }
    call_this(0x004479d0, 0x004855e8u, 0x5273u, P<Point>(pt.a)->x, P<Point>(pt.a)->y, 4u);
    call_this(0x00444d00, G<u32>(0x004fd3b0), s->record, 2u, 0);
    if (s->timer != 0) {
        call_import(0x004772f0, s->hwnd, s->timer);
        s->timer = 0;
    }
    s->mode = ED_IDLE;
    s->hover = -1;
    s->dragging = 0;
    s->drag_part = 0;
    call_this(0x00454c30, s->close_button, 0, 0);
    call_virtual(self, 0xc, s->x, s->y, 0, 1u);
    call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
    call_this(0x00454c30, s->button2c8, 0, 0);
    call_this(0x00454c30, s->name_button, 0, 0);
    call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
    {
    StackBuf area(16);
    StackVar<u32> surf;
    StackBuf full(16);
    StackBuf desc(0x7c);
    *P<Rect>(area.a) = s->board;
    s32 h = s->board.bottom - s->board.top;
    s32 w = s->board.right - s->board.left;
    P<Rect>(full.a)->top = 0;
    P<Rect>(full.a)->left = 0;
    *P<u32>(surf.a) = 0;
    P<Rect>(full.a)->bottom = h;
    P<Rect>(full.a)->right = w;
    mem_set(desc.a, 0, 0x7c);
    *P<u32>(desc.a) = 0x7c;
    *P<u32>(desc.a + 0x68) = 0x840;
    *P<u32>(desc.a + 8) = h;
    *P<u32>(desc.a + 0xc) = w;
    *P<u32>(desc.a + 4) = 7;
    if (call_iface(G<u32>(0x00485440), 0x18, desc.a, surf.a, 0) != 0) return 0;
    P<Rect> bp = P<Rect>(&s->board);
    Rect span;
    span = *bp;
    span.top -= 0x1e;
    call_iface(*P<u32>(surf.a), 0x14, full.a, G<u32>(0x004fd3c4), bp, 0x1000000u, 0);
    while (P<Rect>(area.a)->bottom - P<Rect>(area.a)->top > 10) {
        StackBuf to(16);
        Ed_BlitMoved(s, EdRectBuilt(s->board.left, s->board.top - 0x1e, s->board.right, s->board.bottom), to.a, 1u);
        call_import(0x00477290, area.a, 0xfffffff8u, 0xfffffffbu);
        call_iface(G<u32>(0x004fd3c4), 0x14, area.a, *P<u32>(surf.a), full.a, 0x1000000u, 0);
        call_this(0x00426b70, self, span);
        call_virtual(self, 0xc, s->x, s->y, 0, 1u);
        call_import(0x004770c4, 5u);
    }
    call_iface(*P<u32>(surf.a), 8);
    *P<u32>(surf.a) = 0;
    call_import(0x004770c4, 0x14u);
    u8 had = s->has_record;
    call_this(0x0041a0e0, self);
    call_this(0x004189a0, self);
    call_this(0x00418780, self, (u8)1);
    if (had == 0) {
        call_this(0x0041a210, self, (u8)s->sound_on, 1u);
        return 0;
    }
    call_this(0x00426b90, self, s->hwnd, 0, (u8)0, 0);
    return 0;
    }
}
DECOMP_THISCALL(0x0041ac10, EdScreen_OnButtonDown);
#pragma pack(1)
struct GaugeWnd {
    u32 vtbl;
    u32 _4;
    u32 hwnd;                 // +8
    u8 _c[0x3d - 0xc];
    u8 dragging;              // +3D
    u8 _3e[2];
    u32 drag_part;            // +40
    u8 _44[0x60 - 0x44];
    s32 x;                    // +60
    s32 y;                    // +64
    u8 _68[0xec - 0x68];
    s32 mode;                 // +EC
    u32 _f0;
    u32 edit;                 // +F4: the name edit box
    u8 _f8[0x184 - 0xf8];
    u32 record;               // +184
    u8 has_record;            // +188
    u8 _189[3];
    u32 timer;                // +18C
    u8 _190[0x1a0 - 0x190];
    Rect name_box;            // +1A0
    u8 _1b0[0x258 - 0x1b0];
    Rect level_box0;          // +258
    Rect level_box1;          // +268
    Rect level_box2;          // +278
    u8 _288[0x2a4 - 0x288];
    u32 level_button0;        // +2A4
    u32 level_button1;        // +2A8
    u32 level_button2;        // +2AC
    u8 _2b0[3];
    u8 sound_on;              // +2B3
    u8 _2b4[0x2e0 - 0x2b4];
    u32 close_button;         // +2E0
    u8 _2e4[8];
    u32 name_button;          // +2EC
    u8 _2f0[0x384 - 0x2f0];
    s32 hover;                // +384
};
#pragma pack()

// 0041ca80: mouse-button release on the gauge window (the point packed in the fourth argument):
// ends a press (state 6), an edit of the name (state 4: hides the edit box and keeps its text at
// +43h of the record) or a name-box press (state 9: clears the record's name sound and reselects);
// otherwise ends any drag and starts adjusting the level whose bar or button holds the point
// (00418450). Nothing in states 8 and 0Ah. Returns 0.
static u32 GaugeWnd_OnButtonUp(P<GaugeWnd> self, u32 a, u32 b, u32 c, u32 pos) {
    u32 x = pos & 0xffff;
    u32 y = pos >> 16;
    s32 mode = self->mode;
    if (mode == 8 || mode == 10) return 0;
    if (mode == 6) {
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        if (self->timer != 0) {
            call_import(0x004772f0, self->hwnd, self->timer);
            self->timer = 0;
        }
        self->mode = 1;
        self->hover = -1;
        self->dragging = 0;
        self->drag_part = 0;
        call_this(0x00454c30, self->close_button, 0u, 0u);
        call_virtual(self, 0xc, self->x, self->y, 0u, 1u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        return 0;
    }
    if (mode == 4) {
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        self->mode = 1;
        call_import(0x0047735c, self->edit, 0u);
        call_import(0x00477360, self->hwnd);
        call_import(0x004772c0, self->edit, self->record + 0x43, 0x50u);
        call_this(0x004189a0, self);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
    }
    if (self->mode == 9) {
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        if (self->mode == 9) {
            if (self->timer != 0) {
                call_import(0x004772f0, self->hwnd, self->timer);
                self->timer = 0;
            }
            self->mode = 1;
            self->dragging = 0;
            self->drag_part = 0;
            call_this(0x00454c30, self->close_button, 0u, 0u);
            call_virtual(self, 0xc, self->x, self->y, 0u, 1u);
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        }
        if (call_import(0x0047734c, P<Rect>(&self->name_box), x, y) != 0) {
            if (*P<u16>(self->record + 0x3a) != 0) {
                call_this(0x00454c30, self->name_button, 0u, 0u);
                call_this(0x004451a0, G<u32>(0x004fd3b0), 4u, (u16)*P<u16>(self->record + 0x3a));
                *P<u16>(self->record + 0x3a) = 0;
            }
            u8 had = self->has_record;
            call_this(0x0041a0e0, self);
            call_this(0x004189a0, self);
            call_this(0x00418780, self, (u8)1);
            if (had == 0) {
                call_this(0x0041a210, self, (u8)self->sound_on, 1u);
                return 0;
            }
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
            return 0;
        }
    } else {
        if (self->timer != 0) {
            call_import(0x004772f0, self->hwnd, self->timer);
            self->timer = 0;
        }
        self->mode = 1;
        self->hover = -1;
        self->dragging = 0;
        self->drag_part = 0;
        call_this(0x00454c30, self->close_button, 0u, 0u);
        call_virtual(self, 0xc, self->x, self->y, 0u, 1u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        if ((call_import(0x0047734c, P<Rect>(&self->level_box2), x, y) != 0 ||
             call_import(0x0047734c, self->level_button2 + 4, x, y) != 0) && self->has_record != 0) {
            call_this(0x00418450, self, 2u, (u8)0, x, y);
            return 0;
        }
        if ((call_import(0x0047734c, P<Rect>(&self->level_box0), x, y) != 0 ||
             call_import(0x0047734c, self->level_button0 + 4, x, y) != 0) && self->has_record != 0) {
            call_this(0x00418450, self, 0u, (u8)0, x, y);
            return 0;
        }
        if ((call_import(0x0047734c, P<Rect>(&self->level_box1), x, y) != 0 ||
             call_import(0x0047734c, self->level_button1 + 4, x, y) != 0) && self->has_record != 0) {
            call_this(0x00418450, self, 1u, (u8)0, x, y);
        }
    }
    return 0;
}
DECOMP_THISCALL(0x0041ca80, GaugeWnd_OnButtonUp);

// 0041cdf0: window message handler: in state 0Ah (+EC) it posts message 7 to the main window (004FD38C, window at
// +08) through import 00477340 and calls import 00477344 on it (flags 3); result 0. Otherwise passes the four
// arguments on to 00422ea0.
static u32 Window_OnMessageD(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    if (*P<u32>(self + 0xec) == 0xa) {
        call_import(0x00477340, *P<u32>(G<u32>(0x004fd38c) + 8), 7, 0, 0);
        call_import(0x00477344, *P<u32>(G<u32>(0x004fd38c) + 8), 0, 0, 0, 0, 0, 3);
        return 0;
    }
    return call_this(0x00422ea0, self, a, b, c, d);
}
DECOMP_THISCALL(0x0041cdf0, Window_OnMessageD);

static const u32 PtInRect = 0x0047734c;  // import table slots

struct GameMode {  // the object at 4FD3ACh: its mode word
    u8 pad0[0x7c4];
    s32 mode;  // +7C4h
};
struct BuildScreen {  // the build screen's fields used to pick the pointer shape
    u8 pad0[0x60];
    u32 cursor_normal;  // +60h, with its hot spot at +64h
    u32 cursor_normal_hot;
    u32 cursor_hand;  // +68h, with its hot spot at +6Ch
    u32 cursor_hand_hot;
    u8 pad1[0xec - 0x70];
    s32 mode;  // +ECh
    u8 pad2[0x150 - 0xf0];
    Rect mode7_area;  // +150h
    u8 pad3[0x188 - 0x160];
    u8 editing;  // +188h
    u8 pad4[0x1a0 - 0x189];
    Rect mode1_area;  // +1A0h
    Rect top_bar;  // +1B0h
    u32 pad_1c0;
    u32 btn_1c4;  // +1C4h
    u8 pad5[0x21c - 0x1c8];
    Rect side_bar;  // +21Ch
    u8 pad6[0x258 - 0x22c];
    Rect area_258;  // +258h
    Rect area_268;  // +268h
    Rect area_278;  // +278h
    u8 pad7[0x294 - 0x288];
    s32 bottom_limit;  // +294h
    u8 pad8[0x2a4 - 0x298];
    u32 btn_2a4;  // +2A4h
    u32 btn_2a8;
    u32 btn_2ac;
    u8 pad9[0x2c4 - 0x2b0];
    u32 btn_2c4;  // +2C4h
    u32 btn_2c8;
    u8 pad10[0x2e0 - 0x2cc];
    u32 btn_2e0;  // +2E0h
    u32 btn_2e4;  // +2E4h: also the right limit of the drawing area (its rect's left)
    u32 btn_2e8;
    u32 btn_2ec;
    u32 btn_2f0;
    u32 btn_2f4;
    u8 pad11[0x308 - 0x2f8];
    u32 btn_308;  // +308h
    u32 btn_30c;
    u32 btn_310;
    u32 btn_314;
    u32 btn_318;
    u32 btn_31c;
    Rect area_320;  // +320h
    u8 pad12[0x384 - 0x330];
    s32 brush;  // +384h
    u8 dragging;  // +388h
    u8 pad13[0x48c - 0x389];
    u32 brush_image[1];  // +48Ch
};

// 0041ce50: mouse move on the build screen (lParam: x low, y high): picks the pointer shape (virtual
// slot 0Ch with the cursor and its hot spot): over the drawing area in mode 2 the brush (virtual slot 10h,
// hot spot at the brush image's center), the hand over buttons and active areas, else the normal arrow.
static u32 BuildScreen_MouseMove(P<BuildScreen> self, u32 msg, u32 wparam, u32 unused, u32 lparam) {
    s32 mode = self->mode;
    u32 x = lparam & 0xffff;
    u32 y = lparam >> 16;
    if (mode == 8 || mode == 10) {
        call_virtual(self, 0xc, self->cursor_normal, self->cursor_normal_hot, 0u, 1u);
        return 0;
    }
    if (mode == 2 && self->editing != 0) {
        if ((s32)y < self->top_bar.top && (s32)y > self->bottom_limit && (s32)x > self->side_bar.right &&
            (s32)x < *P<s32>(self->btn_2e4 + 4)) {
            StackBuf hot(8);
            self->dragging = 1;
            P<u32> image = &self->brush_image[self->brush];
            *P<u32>(hot.a) = *P<u32>(*image + 8) >> 1;
            *P<u32>(hot.a + 4) = *P<u32>(*image + 0xc) >> 1;
            call_virtual(self, 0x10, *image, 0u, hot.a, 0u, 1u);
            return 0;
        }
        if (self->dragging != 0) call_virtual(self, 0xc, self->cursor_normal, self->cursor_normal_hot, 0u, 1u);
        return 0;
    } else {
        if (mode == 9) return 0;
        if (mode == 2) return 0;
        if (mode == 6) return 0;
        if (mode == 7) {
            if (call_import(PtInRect, P<Rect>(&self->mode7_area), x, y) == 0) {
                call_virtual(self, 0xc, self->cursor_hand, self->cursor_hand_hot, 0u, 1u);
                return 0;
            }
            call_virtual(self, 0xc, self->cursor_normal, self->cursor_normal_hot, 0u, 1u);
            return 0;
        }
        if (call_import(PtInRect, self->btn_2c4 + 4, x, y) != 0 ||
            call_import(PtInRect, self->btn_2e4 + 4, x, y) != 0 ||
            call_import(PtInRect, self->btn_2c8 + 4, x, y) != 0 ||
            call_import(PtInRect, self->btn_2e8 + 4, x, y) != 0 ||
            call_import(PtInRect, self->btn_2e0 + 4, x, y) != 0 ||
            call_import(PtInRect, self->btn_2f0 + 4, x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, self->btn_2f4 + 4, x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, self->btn_308 + 4, x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, self->btn_30c + 4, x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, self->btn_310 + 4, x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, self->btn_314 + 4, x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, self->btn_318 + 4, x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, self->btn_31c + 4, x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, P<Rect>(&self->area_320), x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, P<Rect>(&self->top_bar), x, y) != 0 ||
            call_import(PtInRect, self->btn_1c4 + 4, x, y) != 0 ||
            call_import(PtInRect, self->btn_2ec + 4, x, y) != 0 && P<GameMode>(G<u32>(0x004fd3ac))->mode == 2 ||
            call_import(PtInRect, P<Rect>(&self->area_258), x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, P<Rect>(&self->area_268), x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, P<Rect>(&self->area_278), x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, P<Rect>(&self->side_bar), x, y) != 0 && self->editing != 0 ||
            call_import(PtInRect, P<Rect>(&self->mode1_area), x, y) != 0 && self->mode == 1 ||
            call_import(PtInRect, self->btn_2ac + 4, x, y) != 0 ||
            call_import(PtInRect, self->btn_2a4 + 4, x, y) != 0 ||
            call_import(PtInRect, self->btn_2a8 + 4, x, y) != 0) {
            call_virtual(self, 0xc, self->cursor_hand, self->cursor_hand_hot, 0u, 1u);
            return 0;
        }
        call_virtual(self, 0xc, self->cursor_normal, self->cursor_normal_hot, 0u, 1u);
        return 0;
    }
}
DECOMP_THISCALL(0x0041ce50, BuildScreen_MouseMove);

struct Obj4779c8 {
    u32 vtable;
    u32 list_vtable;  // +4: the list part
    P<u32> data;  // +8
    u32 cap;  // +0Ch
    u32 count;  // +10h
    u32 x14;  // +14h
};

// 0041d250: constructor of the object with vtable 004779C8: its list part (+04) gets a zeroed buffer of 10 words
// (+08, size +0C; both cleared when the allocation fails), then the final vtables and +10, +14 are set.
static P<Obj4779c8> Obj4779c8_Init(P<Obj4779c8> self) {
    self->list_vtable = 0x00477798;
    self->cap = 0;
    self->data = 0u;
    P<u32> buf = rt_call(0x00465ce0, 0x28);
    self->data = buf;
    mem_set(buf, 0, 0x28);
    u32 n;
    if (self->data != 0) n = 10;
    else n = 0;
    self->cap = n;
    if (n == 0) self->data = 0u;
    self->list_vtable = 0x00477758;
    self->count = 0;
    self->vtable = 0x004779c8;
    self->x14 = 0;
    return self;
}
DECOMP_THISCALL(0x0041d250, Obj4779c8_Init);


// 0041d2b0: scalar deleting destructor around 0041d2d0.
static u32 Obj4779c8_Delete(P<u8> self, u32 flags) {
    call_this(0x0041d2d0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0041d2b0, Obj4779c8_Delete);

struct BufPart {
    u32 vtable;  // 0
    u32 block;  // 4
    u32 size;  // 8
    u32 used;  // C
};
struct BufOwner {
    u32 vtable;  // 0
    BufPart part;  // 4
};
// 0041d2d0: destructor of the object with vtable 004779C8: sets the vtables (+00, +04), clears +10 and +0C, and
// frees the buffer at +08.
static void Obj4779c8_Destroy(P<BufOwner> self) {
    self->vtable = 0x004779c8;
    P<BufPart> part = &self->part;
    u32 buf = part->block;
    part->used = 0;
    part->vtable = 0x00477798;
    part->size = 0;
    if (buf) rt_call(0x00465cd0, buf);
    part->block = 0;
}
DECOMP_THISCALL(0x0041d2d0, Obj4779c8_Destroy);


// 0041d310: jumps to virtual slot 0Ch.
static u32 Obj_CallSlot0C(P<u8> self) { return call_virtual(self, 0xc); }
DECOMP_THISCALL(0x0041d310, Obj_CallSlot0C);

// DECOMP_BYVAL Coord16: a 16-bit map coordinate passed by value (the original stores it and pushes the dword)
struct Coord16 {
    s16 v;
#ifdef __clang__
    operator u32() const { return (u32)(s32)v; }
#endif
};

struct CoordPair {
    Coord16 x, y;
};

// An item of the board list of 0041d320: its part at +40h (kind byte at +8), state words at +10Ch
// and +120h.
struct BoardItem {
    u8 pad0[0x40];
    u32 part;  // +40h
    u8 pad1[0x10c - 0x44];
    s32 state;  // +10Ch
    u8 pad2[0x120 - 0x110];
    s32 placed;  // +120h
};

// 0041d320: loads the layout `name` (0041D5C0 with 1, 1) and remembers its name at 004AA8F8 unless it
// is "_curr"; then loads the companion layout (the game folder's file named from 004A99C8 with its
// extension replaced by 0047E4F4). In mode 2 of the board (004FD3AC +7C4h) it re-adds the board
// items of kind 3 that are placed (00455AB0) and puts the open sides' edge pieces (0C46h top,
// 0C48h bottom, 0C42h right, 0C44h left, from 0043DE10/0043DE20/0043DDF0/0043DE00) at the middle of
// each edge of the map (004AAD46 x 004AAD48), unlinked. Returns the first load's result.
static u8 Layout_Load(P<u8> self, u32 name) {
    StackBuf path(0x104);
    u8 ok = call_this<u8>(0x0041d5c0, self, name, (u8)1, (u8)1);
    if (ok != 0 && rt_call(0x00471480, name, 0x0047e2a0u) != 0) str_copy(0x004aa8f8u, name);
    str_copy(path.a, G<u32>(0x004fd3c8) + 0x48 + str_len(0x004a99c8u));
    str_copy(path.a + str_len(path.a) - 4, 0x0047e4f4u);
    call_this(0x0041d5c0, self, path.a, (u8)0, (u8)0);
    if (*P<s32>(G<u32>(0x004fd3ac) + 0x7c4) == 2) {
        u32 list = self + 4;
        for (u32 i = 0; i < call_virtual(list, 0x2c); i++) {
            P<BoardItem> item = (P<BoardItem>)call_virtual(list, 0x20, i);
            u8 kind;
            if (item->part == 0) kind = 0;
            else kind = *P<u8>(item->part + 8);
            if (kind == 3 && item->state == 3 && item->placed == 1) call_this(0x00455ab0, 0x004aad08u, item, 1u);
        }
        u8 saved = G<u8>(0x004fd3dc);
        G<u8>(0x004fd3dc) = 1;
        u32 piece;
        StackVar<CoordPair> pos;
        if (call_this<bool>(0x0043de10, G<u32>(0x004fd3ac))) {
            P<Coord16>(pos.a)->v = (s16)((G<s16>(0x004aad46) >> 1) - 1);
            piece = call_this(0x004550c0, 0x004aad08u, 0xc46u, (s16)*P<u32>(pos.a), (s16)0, (u8)0, 1u);
            if (piece != 0) *P<u8>(piece + 0xc0) = 0;
        }
        if (call_this<bool>(0x0043de20, G<u32>(0x004fd3ac))) {
            P<Coord16>(pos.a)->v = (s16)((G<s16>(0x004aad46) >> 1) - 1);
            P<Coord16>(pos.a + 2)->v = (s16)(G<s32>(0x004aad48) - 2);  // the original reads the dword here
            piece = call_this(0x004550c0, 0x004aad08u, 0xc48u, (s16)*P<u32>(pos.a), (s16)*P<u32>(pos.a + 2), (u8)0, 1u);
            if (piece != 0) *P<u8>(piece + 0xc0) = 0;
        }
        if (call_this<bool>(0x0043ddf0, G<u32>(0x004fd3ac))) {
            P<Coord16>(pos.a)->v = (s16)(G<s16>(0x004aad46) - 3);
            P<Coord16>(pos.a + 2)->v = (s16)((G<s16>(0x004aad48) >> 1) - 1);
            piece = call_this(0x004550c0, 0x004aad08u, 0xc42u, (s16)*P<u32>(pos.a), (s16)*P<u32>(pos.a + 2), (u8)0, 1u);
            if (piece != 0) *P<u8>(piece + 0xc0) = 0;
        }
        if (call_this<bool>(0x0043de00, G<u32>(0x004fd3ac))) {
            P<Coord16>(pos.a + 2)->v = (s16)((G<s16>(0x004aad48) >> 1) - 1);
            piece = call_this(0x004550c0, 0x004aad08u, 0xc44u, (s16)0, (s16)*P<u32>(pos.a + 2), (u8)0, 1u);
            if (piece != 0) *P<u8>(piece + 0xc0) = 0;
        }
        G<u8>(0x004fd3dc) = saved;
    }
    return ok;
}
DECOMP_THISCALL(0x0041d320, Layout_Load);

struct LayoutPart {
    u16 id;             // +0
    u8 pad2[2];
    s32 value;          // +4
    char name[0xc];     // +8
};

struct LayoutPiece {
    u16 id;             // +0
    s16 x;              // +2
    s16 y;              // +4
    u8 pad6[2];
    s32 turn;           // +8
    s32 xc;             // +Ch
    char name[0xc];     // +10h
    LayoutPart parts[5];    // +1Ch
};

struct LayoutShift {
    s16 x, y;
};

// 0041d5c0: loads the layout file "<dir><name>" (a 1D8h-byte layout reader 00447B20 / 00447B90,
// open 00447ba0, check 00448030) centered on the world: optionally clears the world (00454fe0),
// takes the backdrop unless the name is "_curr", builds each piece (004550c0) with its name, turn
// and parts, adds the trains (0041e1f0, 0044dc10), and closes the file (00447fb0). False when the
// file did not open.
static bool Layout_Load_d5(P<u8> name, u8 clear, u8 keepLinks) {
    LocalObject file(0x1d8, 0x00447b20, 0x00447b90);
    StackBuf path(0x108);
    str_copy(path.a, 0x004a99c8u);
    str_cat(path.a, name);
    call_this(0x00447ba0, file.a, path.a);
    if (!call_this<bool>(0x00448030, file.a)) {
        call_this(0x00447fb0, file.a);
        return false;
    }
    LayoutShift shift;
    shift.x = (s16)((G<s16>(0x004aad46) - (s32)*P<u16>(file.a + 0xb2)) / 2);
    shift.y = (s16)((G<s16>(0x004aad48) - (s32)*P<u16>(file.a + 0xb4)) / 2);
    if (clear != 0) call_this(0x00454fe0, 0x004aad08u);
    if (rt_call(0x00471480, name, 0x0047e2a0u) != 0) call_this(0x00429ef0, 0x004aa818u, file.a + 0xbe);
    u8 saved = G<u8>(0x004fd3dc);
    G<u8>(0x004fd3dc) = 1;
    for (s32 n = 0; n < *P<s32>(file.a + 0xb8); n++) {
        P<LayoutPiece> rec = (P<LayoutPiece>)call_this(0x00447db0, file.a);
        u32 piece;
        if (rec != 0)
            piece = call_this(0x004550c0, 0x004aad08u, rec->id, (s16)(rec->x + shift.x), (s16)(rec->y + shift.y), (u8)1, 1u);
        else
            piece = 0;
        if (piece != 0) {
            if (keepLinks == 0) *P<u8>(piece + 0xc0) = 0;
            call_virtual(piece, 0x34, (u32)P<char>(rec->name));
            if (rec->id != 0x852 && (call_fn<u8>(0x00446030, rec->id) != 3 || !call_this<bool>(0x0044bd30, *P<u32>(piece + 0x40))))
                call_virtual(piece, 0x1c, rec->turn);
            *P<s32>(piece + 0xbc) = rec->xc;
            for (s32 k = 0; k < 5; k++) {
                P<LayoutPart> part = &rec->parts[k];
                u32 sub;
                if (part->id != 0 && (sub = call_virtual(piece, 0x3c, (u32)part->id)) != 0) {
                    if (rt_call(0x00471480, (u32)P<char>(part->name), 0x0047e4fcu) != 0) call_virtual(sub, 0x34, (u32)P<char>(part->name));
                    *P<s32>(sub + 0x94) = part->value;
                }
            }
        }
    }
    for (s32 j = 0; j < (s32)*P<u16>(file.a + 0xbc); j++) {
        u32 train = call_this(0x00447df0, file.a);
        u32 slot;
        u32 made;
        if (train != 0 && (slot = call_this(0x0041e1f0, 0x004a9990u, 3u)) != 0 &&
            (made = call_this(0x0044dc10, 0x004a98b0u, slot, train)) != 0) {
            call_this(0x0044d500, made, (u8)0);
            call_virtual(*P<u32>(made + 0x10), 0x34, train + 0x20);
        }
    }
    call_this(0x00447fb0, file.a);
    G<u8>(0x004fd199) = 1;
    G<u8>(0x004fd3dc) = saved;
    return true;
}
DECOMP_STDCALL(0x0041d5c0, Layout_Load_d5);

// 0041d8f0: writes the point (width - 3, (height / 2) - 1) through the pointer argument and returns that
// pointer; width and height are the 16-bit values at 004AAD46 and 004AAD48.
struct Pt16 {
    s16 x, y;
};
static Pt16 ScreenPoint_A(P<u8> self) {
    Pt16 p;
    p.x = G<s16>(0x004aad46) - 3;
    p.y = (G<s16>(0x004aad48) >> 1) - 1;
    return p;
}
DECOMP_THISCALL(0x0041d8f0, ScreenPoint_A);

// 0041d920: out = (0, (height / 2) - 1).
static Pt16 ScreenPoint_B(P<u8> self) {
    Pt16 p;
    p.x = 0;
    p.y = (G<s16>(0x004aad48) >> 1) - 1;
    return p;
}
DECOMP_THISCALL(0x0041d920, ScreenPoint_B);

// 0041d950: out = ((width / 2) - 1, height - 2).
static Pt16 ScreenPoint_C(P<u8> self) {
    Pt16 p;
    p.x = (G<s16>(0x004aad46) >> 1) - 1;
    p.y = G<s32>(0x004aad48) - 2;
    return p;
}
DECOMP_THISCALL(0x0041d950, ScreenPoint_C);

// 0041d980: out = ((width / 2) - 1, 0).
static Pt16 ScreenPoint_D(P<u8> self) {
    Pt16 p;
    p.y = 0;
    p.x = (G<s16>(0x004aad46) >> 1) - 1;
    return p;
}
DECOMP_THISCALL(0x0041d980, ScreenPoint_D);
#pragma pack(1)
struct SaveFileObj {
    u8 pad0[0xb0];
    u16 version;        // +B0h
    u16 mapWidth;       // +B2h
    u16 mapHeight;      // +B4h
    u8 pad1[2];
    u32 seed;           // +B8h
    u16 level;          // +BCh
    char title[0x1c4 - 0xbe]; // +BEh
    u8 pad2[0x1d8 - 0x1c4];
};
struct SavePart {
    u16 kind;
    u8 pad0[2];
    u32 value;          // +4
    char name[0xc];     // +8
};
struct SaveItemRec {
    u16 kind;
    u32 b;              // +2
    u8 pad0[2];
    u32 c;              // +8
    u32 d;              // +0Ch
    char name[0xc];     // +10h
    SavePart parts[5];  // +1Ch
};
struct SavePlayerRec {
    u32 kinds[4];
    u32 values[4];      // +10h
    char name[0xc];     // +20h
};
#pragma pack()
struct SavePartObj {
    u8 pad0[0x40];
    P<u8> kobj;         // +40h
    u8 pad1[0x7c - 0x44];
    char name[0xc];     // +7Ch
    u8 pad2[0x94 - 0x88];
    u32 value;          // +94h
};
struct SaveItemObj {
    u8 pad0[0x90];
    P<SavePartObj> parts[5]; // +90h
};
struct SavePlayerObj {
    u8 pad0[0x10];
    u32 things[4];      // +10h
};
// 0041d9b0: saves the game to the file named `name` in the save folder (004A99C8): a header (map size,
// seed, level, version 8, the title 004AA9FD), one 80h-byte record per item of kind 1 in the list at +4
// (its kind, three values, name and up to five parts), one 2Ch-byte record per player (004A98B8..C4),
// then closes the file. Remembers the name (004AA8F8) unless it is 0047E2A0. False when it can't open.
// STAND-IN: `list = 0` at its declaration is a dead store; it numbers `list` before `i` (VC5 orders the
// loop head's spill stores by definition, i first, and the reloads after the save call by symbol, list
// first, as the original has them). A NULL-initialized declaration may well be the original's.
// The record buffers sit at function scope: their addresses reach the save calls in earlier turns, so
// VC5 reloads it->parts[k] after each record store, as the original does.
static bool Game_Save(P<u8> self, u32 name) {
    LocalObject file(0x1d8, 0x00447b20, 0x00447b90);
    StackBuf path(0x108);
    str_copy(path.a, 0x004a99c8u);
    str_cat(path.a, name);
    mem_set(file.a + 0xb0, 0, 0x114);
    P<SaveFileObj>(file.a)->mapWidth = G<u16>(0x004aad46);
    P<SaveFileObj>(file.a)->mapHeight = G<u16>(0x004aad48);
    P<SaveFileObj>(file.a)->seed = *P<u32>(self + 0x14);
    P<SaveFileObj>(file.a)->level = G<u16>(0x004a98b4);
    P<SaveFileObj>(file.a)->version = 8;
    str_copy((u32)P<char>(P<SaveFileObj>(file.a)->title), 0x004aa9fdu);
    if (!call_this<bool>(0x00447e30, file.a, path.a)) return false;
    u32 list = 0;
    StackBuf rec(0x80);
    StackBuf prec(0x2c);
    u32 i = 0;
    list = self + 4;
    for (; i < call_virtual(list, 0x2c); i++) {
        P<u8> item = call_virtual(list, 0x20, i);
        if (item != 0 && item[0xc0] == 1) {
            mem_set(rec.a, 0, 0x80);
            P<SaveItemRec>(rec.a)->kind = *P<u16>(*P<u32>(item + 0x40) + 4);
            P<SaveItemRec>(rec.a)->b = *P<u32>(item + 0x88);
            P<SaveItemRec>(rec.a)->c = *P<u32>(item + 0x28);
            P<SaveItemRec>(rec.a)->d = *P<u32>(item + 0xbc);
            str_copy((u32)P<char>(P<SaveItemRec>(rec.a)->name), item + 0x7c);
            P<SaveItemObj> it(item);
            for (s32 k = 0; k < 5; k++) {
                if (it->parts[k] != 0) {
                    P<SaveItemRec>(rec.a)->parts[k].kind = *P<u16>(it->parts[k]->kobj + 4);
                    P<SaveItemRec>(rec.a)->parts[k].value = it->parts[k]->value;
                    str_copy((u32)P<char>(P<SaveItemRec>(rec.a)->parts[k].name), (u32)P<char>(it->parts[k]->name));
                }
            }
            call_this(0x00447f50, file.a, rec.a);
        }
    }
    for (s32 g = 0x004a98b8; g < 0x004a98c8; g += 4) {
        P<u8> player = *P<u32>(g);
        if (player != 0) {
            mem_set(prec.a, 0, 0x2c);
            for (s32 k = 0; k < 4; k++) {
                if (P<SavePlayerObj>(player)->things[k] != 0) {
                    P<SavePlayerRec>(prec.a)->kinds[k] = *P<u16>(*P<u32>(P<SavePlayerObj>(player)->things[k] + 0x40) + 4);
                    P<SavePlayerRec>(prec.a)->values[k] = *P<u32>(P<SavePlayerObj>(player)->things[k] + 0x42c);
                } else {
                    P<SavePlayerRec>(prec.a)->kinds[k] = 0;
                    P<SavePlayerRec>(prec.a)->values[k] = 0;
                }
            }
            str_copy((u32)P<char>(P<SavePlayerRec>(prec.a)->name), P<SavePlayerObj>(player)->things[0] + 0x7c);
            call_this(0x00447f80, file.a, prec.a);
        }
    }
    call_this(0x00447fb0, file.a);
    if (rt_call(0x00471480, name, 0x0047e2a0u) != 0) str_copy(0x004aa8f8u, name);
    return true;
}
DECOMP_THISCALL(0x0041d9b0, Game_Save);

// 0041dd40: calls virtual slot 28h on every item of the list at +04 (slot 20h item, slot 2Ch count).
static void List_NotifyAll(P<u8> self) {
    P<u8> list = self + 4;
    u32 i = 0;
    if (call_virtual(list, 0x2c) > 0u) {
        do {
            u32 item = call_virtual(list, 0x20, i);
            if (item) call_virtual(item, 0x28);
            i++;
        } while (i < call_virtual(list, 0x2c));
    }
}
DECOMP_THISCALL(0x0041dd40, List_NotifyAll);

struct Piece41d {  // an object the factory makes: ready flag at +18h, a related object at +40h
    u32 vtable;
    u8 pad04[0x14];
    u8 ready;              // +18h
    u8 pad19[0x40 - 0x19];
    P<u8> data;            // +40h
};
struct Maker41d {  // the object that keeps what is made (a list at +4)
    u8 pad0[0x14];
    s32 count;             // +14h
    s32 flagged;           // +18h
};

// 0041dd80: makes the object for `id` (one of four classes by the kind of 00446030 / 0044bd30 /
// 0044bd10), hands it to the list at +4 (virtual 34h) when it is ready and counts it; a
// not-ready one is deleted and 0 returned.
static P<Piece41d> Maker41d_Make(P<Maker41d> self, u32 id) {
    P<Piece41d> made;
    // goto: the states of the four `new`s follow this source order, the code layout puts the last first
    if (call_fn<u8>(0x00446030, id) != 3) goto other;
    {
        u32 kind = call_this(0x00446ea0, 0x004855e8u, id);
        if (call_this<bool>(0x0044bd30, kind))
            made = (P<Piece41d>)new_object(0x12c, 0x00412870, id);
        else if (call_this<bool>(0x0044bd10, kind))
            made = (P<Piece41d>)new_object(0x128, 0x0044f210, id);
        else
            made = (P<Piece41d>)new_object(0x11c, 0x0044ae80, id);
    }
    goto done;
other:
        made = (P<Piece41d>)new_object(0x10c, 0x004580a0, id);
done:
    if (made == 0) return (P<Piece41d>)0u;
    if (made->ready != 1) {
        call_virtual(made, 0, 1u);
        return (P<Piece41d>)0u;
    }
    call_virtual((u32)self + 4, 0x34, made);
    if (*P<u8>(made->data + 0x62c) != 0) self->flagged++;
    self->count++;
    return made;
}
DECOMP_THISCALL(0x0041dd80, Maker41d_Make);

struct PieceInfo {
    u32 x0;
    s32 id;
    u8 kind;
    u8 pad9[0x14 - 9];
    u16 width;
    u16 height;
    u8 pad18[0x62c - 0x18];
    u8 counted;
};

struct DirtyRect {
    s32 left, top, right, bottom;
    void Clear() {
        left = top = right = bottom = 0;
    }
};

struct Piece {
    u32 vtable;
    u32 x4;
    s32 x;
    s32 y;
    u32 x10, x14;
    u8 linked;
    u8 pad19[0x40 - 0x19];
    P<PieceInfo> info;
    u8 pad44[0xc4 - 0x44];
    DirtyRect dirty;
};

struct PieceList {
    u32 vtable;
    u32 items;
    u32 x8, xc, x10;
    s32 count;
    s32 counted;
};

static inline u8 Piece_Kind(P<Piece> p) {
    if (p->info == 0) return 0;
    return p->info->kind;
}

static inline s32 Piece_Id(P<Piece> p) {
    if (p->info == 0) return -1;
    return p->info->id;
}

static inline s32 Piece_CenterX(P<Piece> p) {
    return *P<s32>((u32)p + 8) + (*P<u16>((u32)p->info + 0x14) >> 1);
}

static inline s32 Piece_CenterY(P<Piece> p) {
    return *P<s32>((u32)p + 0xc) + (*P<u16>((u32)p->info + 0x16) >> 1);
}

// 0041def0: removes `piece` from the list at +4 (counts at +14h and +18h), unlinks it from the
// neighbor grid 004AAD08 (an odd joint above 3010h finds a linked kind-3 neighbor that 0044bd90
// accepts, a kind-3 piece an odd-joint neighbor), plays sound 3860h at its center when `sound`,
// and deletes it. The two centers go into locals, y first: computed
// in place, VC5 interleaves them and pushes both at the end.
static void PieceList_Remove(P<PieceList> self, P<Piece> piece, u8 sound) {
    if (piece == 0) return;
    u32 i;
    u32 items = P<u32>(&self->items).a;
    for (i = 0; i < call_virtual(items, 0x2c); i++) {
        if (call_virtual(items, 0x20, i) == (u32)piece) {
            call_virtual(items, 0xc, i);
            self->count = self->count - 1;
            if (piece->info->counted != 0) self->counted--;
            break;
        }
    }
    P<Piece> n;
    if (Piece_Kind(piece) == 0xc && Piece_Id(piece) > 0x3010 && Piece_Id(piece) % 2 != 0) {
        piece->linked = 0;
        for (i = 0; i < 4; i++) {
            n = (P<Piece>)call_this(0x004579d0, 0x004aad08u, piece, i);
            if (n != 0 && n->linked == 1 && Piece_Kind(n) == 3 && call_this<bool>(0x0044bd90, n->info)) goto found;
        }
    } else if (Piece_Kind(piece) == 3 && call_this<bool>(0x0044bd90, piece->info)) {
        piece->linked = 0;
        for (i = 0; i < 4; i++) {
            n = (P<Piece>)call_this(0x004579d0, 0x004aad08u, piece, i);
            if (n != 0 && n->linked == 1 && Piece_Kind(n) == 0xc && Piece_Id(n) > 0x3010 && Piece_Id(n) % 2 != 0) goto found;
        }
    }
    goto done;
found:
    {
        mem_set(P<DirtyRect>(&n->dirty), 0, 0x10);
        call_this(0x00455ab0, 0x004aad08u, n, (u8)sound);
    }
done:
    if (sound != 0) {
        if (G<u32>(0x00485234) == 1) {
            s32 cy = Piece_CenterY(piece);
            s32 cx = Piece_CenterX(piece);
            call_this(0x00423ab0, 0x004fd220u, 0x3860u, 0u, 0x57u, cx, cy, 1u);
        } else {
            s32 cy = Piece_CenterY(piece);
            s32 cx = Piece_CenterX(piece);
            call_this(0x00423ab0, 0x004fd220u, 0x3860u, 1u, 0x57u, cx, cy, 1u);
        }
    }
    call_virtual(piece, 0, 1u);
}
DECOMP_THISCALL(0x0041def0, PieceList_Remove);

// 0041e100: runs 00411580 on table 004854C8, then virtual slot 18h of the part at +04; clears +14 and +18.
static void Obj_Reset(P<u8> self) {
    call_this(0x00411580, 0x004854c8);
    call_virtual(self + 4, 0x18);
    *P<u32>(self + 0x14) = 0;
    *P<u32>(self + 0x18) = 0;
}
DECOMP_THISCALL(0x0041e100, Obj_Reset);


// 0041e120: runs the queued list (+04, count at +14): sets the flag 004FD199, runs 00447930(0x5026),
// 00423d00 and 0044d9b0, then walks the items with 00455ab0 (flag 1 on every tenth round, then 00423d70 and
// 00456150(0)); the index advances only when 00455ab0 says no.
static void Obj_RunQueue(P<u8> self) {
    G<u8>(0x004fd199) = 1;
    call_this(0x00447930, 0x004855e8, 0x5026);
    call_this(0x00423d00, 0x004fd220);
    call_this(0x0044d9b0, 0x004a98b0);
    if (*P<u32>(self + 0x14)) {
        call_this(0x00411dc0, 0x004854c8, 1, 1, 1);
        u32 i = 0;
        if (*P<u32>(self + 0x14)) {
            do {
                u32 item = call_virtual(self + 4, 0x20, i);
                if (*P<u32>(self + 0x14) % 10 != 0) {
                    if (!call_this<u8>(0x00455ab0, 0x004aad08, item, 0)) i++;
                } else {
                    if (!call_this<u8>(0x00455ab0, 0x004aad08, item, 1)) i++;
                    call_this(0x00423d70, 0x004fd220);
                    call_this(0x00456150, 0x004aad08, 0);
                }
            } while (i != *P<u32>(self + 0x14));
        }
        call_this(0x00411dc0, 0x004854c8, 1, 1, 0);
    }
}
DECOMP_THISCALL(0x0041e120, Obj_RunQueue);

// rand() (00466150) between lo and hi, either way round (a macro in the original, as in
// an earlier source file: its arguments are read again where they're used).
#define D3_RANDOM_BETWEEN(lo, hi) \
    ((hi) >= (lo) ? ((hi) - (lo) + 1 == 0 ? (lo) : (s32)rt_call(0x00466150) % ((hi) - (lo) + 1) + (lo)) \
                  : ((lo) - (hi) + 1 == 0 ? (hi) : (s32)rt_call(0x00466150) % ((lo) - (hi) + 1) + (hi)))

// 0041e1f0: picks a random building from the town's list (+4: count slot 2Ch, item slot
// 20h): -1 any of the +14h items; 0, 1 and 4 a finished station (kind 3, state +10Ch 3)
// of side `which` (+120h; 4 = either); 2 one whose object has +62Ch set (+18h of them);
// 3 a finished one 0044bd30 accepts; any other value one of that resource id (004855E8,
// 00446ea0, counted at +158h). 0 when there is none.
struct TownItem {
    u8 pad0[0x40];
    u32 object;         // +40h
    u8 pad1[0x10c - 0x44];
    s32 state;          // +10Ch
    u8 pad2[0x120 - 0x110];
    s32 side;           // +120h
};
struct Town {
    u32 vtable;
    u32 list;           // +4 (an object: count slot 2Ch, item slot 20h)
    u8 pad0[0x14 - 8];
    u32 count;          // +14h
    u32 marked;         // +18h
};
struct TownResource {
    u8 pad0[0x158];
    u16 count;          // +158h
};
static inline u8 TownObject_Kind(u32 o) {
    if (o == 0) return 0;
    return *P<u8>(o + 8);
}
static u32 Town_PickItem(P<Town> self, s32 which) {
    u32 result = 0;
    switch (which) {
    case -1:
        if (self->count != 0) {
            u32 idx = rt_call(0x00466150) % self->count;
            result = call_virtual(P<u32>(&self->list), 0x20, idx);
        }
        break;
    case 0:
    case 1:
    case 4: {
        s32 n = 0;
        P<u32> list = &self->list;
        for (u32 i = 0; i < call_virtual(list, 0x2c); i++) {
            P<TownItem> e = call_virtual(list, 0x20, i);
            if (TownObject_Kind(e->object) == 3 && e->state == 3 && (which == 4 || e->side == which)) n++;
        }
        if (n != 0) {
            s32 pick = D3_RANDOM_BETWEEN(1, n);
            s32 found = 0;
            for (u32 k = 0; k < call_virtual(list, 0x2c) && found != pick; k++) {
                P<TownItem> e = call_virtual(list, 0x20, k);
                if (TownObject_Kind(e->object) == 3 && e->state == 3 && (which == 4 || e->side == which)) {
                    found++;
                    result = e;
                }
            }
        }
        break;
    }
    case 3: {
        s32 n = 0;
        P<u32> list = &self->list;
        for (u32 i = 0; i < call_virtual(list, 0x2c); i++) {
            P<TownItem> e = call_virtual(list, 0x20, i);
            u32 o = e->object;
            if (TownObject_Kind(o) == 3 && call_this<bool>(0x0044bd30, o)) n++;
        }
        if (n != 0) {
            which = D3_RANDOM_BETWEEN(1, n);
            s32 found = 0;
            for (u32 k = 0; k < call_virtual(list, 0x2c) && found != which; k++) {
                P<TownItem> e = call_virtual(list, 0x20, k);
                u32 o = e->object;
                if (TownObject_Kind(o) == 3 && call_this<bool>(0x0044bd30, o)) {
                    found++;
                    result = e;
                }
            }
        }
        break;
    }
    case 2:
        if (self->marked != 0) {
            u32 pick = D3_RANDOM_BETWEEN(1u, self->marked);
            P<u32> list = &self->list;
            u32 found = 0;
            for (u32 k = 0; k < call_virtual(list, 0x2c) && found != pick; k++) {
                P<TownItem> e = call_virtual(list, 0x20, k);
                if (*P<u8>(e->object + 0x62c) != 0) {
                    found++;
                    result = e;
                }
            }
        }
        break;
    default: {
        P<TownResource> res = call_this(0x00446ea0, 0x004855e8u, which);
        if (res != 0 && res->count != 0) {
            s32 pick = D3_RANDOM_BETWEEN(1, (s32)res->count);
            P<u32> list = &self->list;
            s32 found = 0;
            for (u32 k = 0; k < call_virtual(list, 0x2c) && found != pick; k++) {
                P<TownItem> e = call_virtual(list, 0x20, k);
                if (*P<s32>(e->object + 4) == which) {
                    found++;
                    result = e;
                }
            }
        }
    }
    }
    return result;
}
DECOMP_THISCALL(0x0041e1f0, Town_PickItem);
