// obj36_0042fdf0: object 36 of the game code, functions 0042fdf0..004309b0; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"
#include <stdlib.h>
#pragma intrinsic(abs)

// 0042fdf0: once (flag at +5FAh), loads resource 3CF7h from the global resource table
// 004855E8, stores it at +644h and the result of its method 4 at +648h.
static void Window6_LoadResource(P<u8> self) {
    if (self[0x5fa] == 0) {
        P<u32> r = call_this(0x00446ea0, 0x004855e8, 0x3cf7u);
        *P<u32>(self + 0x644) = r;
        *P<u32>(self + 0x648) = call_virtual(r, 4, 0u, 0u);
        self[0x5fa] = 1;
    }
}
DECOMP_THISCALL(0x0042fdf0, Window6_LoadResource);

// The main menu window: resource objects at +64Ch.., button objects at +6A4h..
struct MenuWin {
    u32 vtable;  // 0
    u8 pad004[4];
    u32 hwnd;  // 8
    u8 pad00c[84];
    s32 rectLeft;  // 60
    s32 rectTop;  // 64
    u8 pad068[128];
    u8 flagE8;  // E8
    u8 pad0e9[1284];
    u8 flag5ed;  // 5ED
    u8 pad5ee[11];
    u8 flag5f9;  // 5F9
    u8 pad5fa[2];
    u32 timer;  // 5FC
    u8 pad600[6];
    u8 flag606;  // 606
    u8 flag607;  // 607
    P<u32> record;  // 608
    u32 f60c;  // 60C
    u8 pad610[60];
    u32 res64c;  // 64C
    u32 res650;  // 650
    u8 pad654[16];
    u32 res664;  // 664
    u32 res668;  // 668
    u8 pad66c[48];
    u32 res69c;  // 69C
    u32 res6a0;  // 6A0
    u32 btn6a4;  // 6A4
    u32 btn6a8;  // 6A8
    u32 btn6ac;  // 6AC
    u32 btn6b0;  // 6B0
    u32 btn6b4;  // 6B4
    u32 btn6b8;  // 6B8
    u32 btn6bc;  // 6BC
    u32 btn6c0;  // 6C0
};

// 0042fe30: once (flag at +5F9h clear): runs 00454BF0 on the eight objects at +6A4h..+6C0h,
// loads resources 3CF8h, 3CFBh, 3CFAh from the table 004855E8 (object kept at +64Ch,
// +664h, +69Ch; the result of its method 4 kept next to it), and sets the flag.
static void MenuWin_LoadResources(P<MenuWin> self) {
    if (self->flag5f9 == 0) {
        call_this(0x00454bf0, self->btn6a4);
        call_this(0x00454bf0, self->btn6a8);
        call_this(0x00454bf0, self->btn6ac);
        call_this(0x00454bf0, self->btn6b0);
        call_this(0x00454bf0, self->btn6b4);
        call_this(0x00454bf0, self->btn6b8);
        call_this(0x00454bf0, self->btn6bc);
        call_this(0x00454bf0, self->btn6c0);
        P<u32> r = call_this(0x00446ea0, 0x004855e8, 0x3cf8u);
        self->res64c = r;
        self->res650 = call_virtual(r, 4, 0u, 0u);
        r = call_this(0x00446ea0, 0x004855e8, 0x3cfbu);
        self->res664 = r;
        self->res668 = call_virtual(r, 4, 0u, 0u);
        r = call_this(0x00446ea0, 0x004855e8, 0x3cfau);
        self->res69c = r;
        self->res6a0 = call_virtual(r, 4, 0u, 0u);
        self->flag5f9 = 1;
    }
}
DECOMP_THISCALL(0x0042fe30, MenuWin_LoadResources);

static const u32 PostMessageA = 0x00477340;  // import table slots
static const u32 SetWindowPos = 0x00477344;

// A pass-through to 00422EA0 is a member call on the same object (ECX stays `this`).
struct Window6 {
    u8 pad000[0x5ed];
    u8 pending;  // 5ED
};
// 0042ff20: with the flag at +5EDh set, posts message 7 to the main window and resizes
// it (SetWindowPos flags 3); otherwise passes the message on to 00422EA0.
static u32 Window6_Message(P<Window6> self, u32 a, u32 b, u32 c, u32 d) {
    if (self->pending != 0) {
        call_import(PostMessageA, *P<u32>(G<u32>(0x004fd38c) + 8), 7u, 0u, 0u);
        call_import(SetWindowPos, *P<u32>(G<u32>(0x004fd38c) + 8), 0u, 0u, 0u, 0u, 0u, 3u);
        return 0;
    }
    return call_this(0x00422ea0, self, a, b, c, d);
}
DECOMP_THISCALL(0x0042ff20, Window6_Message);

// Is the game state (004851F4) this value?
static inline bool GameStateIs(s32 state) { return G<s32>(0x004851f4) == state; }

// 0042ff80: when 004AA4A0 is set and the game state is not 10, shows string 5015h, runs
// virtual method 4 and 00408130(3); returns 0. Otherwise 00426A90.
static u32 Window6_Close(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    if (G<u32>(0x004aa4a0) != 0 && !GameStateIs(10)) {
        call_this(0x00447930, 0x004855e8, 0x5015u);
        call_virtual(self, 4);
        rt_call(0x00408130, 3u);
        return 0;
    }
    return call_this(0x00426a90, self, a, b, c, d);
}
DECOMP_THISCALL(0x0042ff80, Window6_Close);

static const u32 DefWindowProcA = 0x00477358;   // import table slots

struct Win12 {
    u32 vtable;       // 00
    u32 f04;
    u32 hwnd;         // 08
    u8 pad0c[0x5e4];
    u32 f5f0;         // 5F0
    u8 pad5f4[8];
    u32 timer;        // 5FC
    u32 tick;         // 600
    u8 pad604;
    u8 phase;         // 605
};

// 0042fff0: timer message: while the timer (+5FCh) runs, counts ticks (+600h): in phase 1 it
// goes back to phase 0 with a fresh count, after 20 ticks into phase 1 (each time running
// 0042E4E0 and a redraw 00426B90); also counts down +5F0h to 0. Then default handling.
static void Win12_Timer(P<Win12> self, u32 hwnd, u32 msg, u32 wp, u32 lp) {
    if (self->timer != 0) {
        u32 n = self->tick + 1;
        self->tick = n;
        if (self->phase == 1) {
            self->phase = 0;
            self->tick = 0;
            call_this(0x0042e4e0, self);
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        } else if (n >= 0x14) {
            self->phase = 1;
            call_this(0x0042e4e0, self);
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        }
        if (self->f5f0 != 0) self->f5f0--;
    }
    call_import(DefWindowProcA, hwnd, msg, wp, lp);
}
DECOMP_THISCALL(0x0042fff0, Win12_Timer);

static const u32 PtInRect = 0x0047734c;  // import table slot

// 00430090: which button of the menu holds the point (x, y)? Buttons at +6A4h.. (their
// rectangles start 4 bytes into the objects) give 2 to 7 in order, then the rectangle
// at +67Ch gives 9, and the button at +6BCh gives 8; 0 when none.
static u32 MenuWin_HitButton(P<MenuWin> self, s32 x, s32 y) {
    if (call_import(PtInRect, self->btn6a4 + 4, x, y)) return 2;
    if (call_import(PtInRect, self->btn6a8 + 4, x, y)) return 3;
    if (call_import(PtInRect, self->btn6ac + 4, x, y)) return 4;
    if (call_import(PtInRect, self->btn6b0 + 4, x, y)) return 5;
    if (call_import(PtInRect, self->btn6b4 + 4, x, y)) return 6;
    if (call_import(PtInRect, self->btn6b8 + 4, x, y)) return 7;
    if (call_import(PtInRect, (u32)self + 0x67c, x, y)) return 9;
    return call_import(PtInRect, self->btn6bc + 4, x, y) ? 8 : 0;
}
DECOMP_THISCALL(0x00430090, MenuWin_HitButton);

struct SaveSlotRef {  // the save slot shown on the save screen
    u8 pad_0[0x3a];
    u16 number;  // +3Ah: 0 when empty
};
struct SaveMenu {  // the save and load screen
    u32 vtable;
    u32 x4;
    u32 hwnd;  // +8
    u8 pad_c[0x68 - 0xc];
    s32 home_x;  // +68h
    s32 home_y;  // +6Ch
    u8 pad_70[0xe8 - 0x70];
    u8 asking;  // +E8h: the file dialog is open
    u8 pad_e9[0x5ed - 0xe9];
    u8 busy;  // +5EDh
    u8 pad_5ee[2];
    u32 delay;  // +5F0h
    u8 pad_5f4[4];
    u8 shown;  // +5F8h
    u8 pad_5f9[0x600 - 0x5f9];
    u32 blink;  // +600h
    u8 pad_604;
    u8 toggled;  // +605h
    u8 can_finish;  // +606h
    u8 can_edit;  // +607h
    P<SaveSlotRef> slot;  // +608h
    u32 picked;  // +60Ch: the slot being moved
    u8 flag_610;  // +610h
    u8 pad_611[0x624 - 0x611];
    Rect slot_box;  // +624h
    u8 pad_634[0x66c - 0x634];
    Rect toggle_box;  // +66Ch
    u8 pad_67c[0x68c - 0x67c];
    Rect finish_box;  // +68Ch
    s32 slot_x;  // +69Ch
    s32 slot_y;  // +6A0h
};
#pragma function(abs)

// 00430190: a click on the save screen at the point in `lparam` (when shown and not busy): the finish box
// (+68Ch, with a save in the slot) finishes the save (0042F250), the slot box picks the slot up, the toggle box
// flips +605h; otherwise the button under the point (00430090) acts: 2 quits to 00408130(3), 3 leaves through
// 004FD384, 4 hands the picked slot to 00416B80, 5-9 edit, move, delete and cancel (0042E150 presses it, then
// 150 ms). A slot being moved (+60Ch) is dropped first. Always 0.
static u32 SaveMenu_Click(P<SaveMenu> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    u32 x = lparam & 0xffff;
    u32 y = lparam >> 16;
    if (self->shown == 0) return 0;
    if (self->asking != 0) return 0;
    if (self->busy != 0) return 0;
    if (self->slot != 0 && self->slot->number != 0 && call_import(0x0047734c, P<Rect>(&self->finish_box), x, y) != 0) {
        call_this(0x00447930, 0x004855e8u, 0x5464u);
        if (self->can_finish == 0) return 0;
        call_this(0x0042f250, self);
        return 0;
    }
    if (self->slot != 0 && call_import(0x0047734c, P<Rect>(&self->slot_box), x, y) != 0) {
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        self->picked = self->slot;
        call_virtual(self, 0xc, self->slot_y, self->slot_x, 0u, 1u);
        return 0;
    }
    if (call_import(0x0047734c, P<Rect>(&self->toggle_box), x, y) != 0) {
        if (self->delay != 0) return 0;
        self->delay = 8;
        call_this(0x00447930, 0x004855e8u, 0x5114u);
        self->blink = 0x15;
        if (self->toggled == 1) {
            self->toggled = 0;
            self->blink = 0;
            call_this(0x0042e4e0, self);
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        } else {
            self->toggled = 1;
            call_this(0x0042e4e0, self);
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        }
    }
    switch (call_this(0x00430090, self, x, y)) {
    case 0:
    case 1:
        return 0;
    case 2:
        if (self->picked != 0) {
            self->picked = 0;
            call_virtual(self, 0xc, self->home_x, self->home_y, 0u, 1u);
            return 0;
        }
        call_this(0x0042e150, self, 2u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_import(0x004770c4, 0x96u);
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        call_virtual(self, 4);
        rt_call(0x00408130, 3u);
        return 0;
    case 3:
        if (self->picked != 0) {
            call_virtual(self, 0xc, self->home_x, self->home_y, 0u, 1u);
            call_this(0x0042d8a0, self);
            self->picked = 0;
            call_this(0x0042e760, self);
            if (self->can_finish == 0 && self->slot == 0) call_this(0x0042de70, self, 8u);
            call_this(0x0042de70, self, 7u);
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
            return 0;
        }
        call_this(0x0042e150, self, 3u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_import(0x004770c4, 0x96u);
        call_virtual(G<u32>(0x004fd384), 8);
        call_virtual(self, 4);
        return 0;
    case 4:
        if (self->picked != 0) call_virtual(self, 0xc, self->home_x, self->home_y, 0u, 1u);
        call_this(0x0042e150, self, 4u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_import(0x004770c4, 0x96u);
        call_this(0x00416b80, G<u32>(0x004fd380), self->picked);
        if (self->picked != 0) {
            self->picked = 0;
            self->slot = 0u;
        }
        call_virtual(self, 4);
        self->shown = 0;
        return 0;
    case 5:
        if (self->picked != 0) {
            self->picked = 0;
            call_virtual(self, 0xc, self->home_x, self->home_y, 0u, 1u);
        }
        if (self->can_edit == 0) return 0;
        call_this(0x0042e150, self, 5u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_import(0x004770c4, 0x96u);
        call_this(0x0042de70, self, 5u);
        call_this(0x0042dc50, self);
        call_this(0x0042dd50, self);
        call_this(0x0042e5e0, self, (u8)0);
        call_this(0x0042de70, self, 8u);
        call_this(0x0042de70, self, 2u);
        call_this(0x0042de70, self, 3u);
        call_this(0x0042de70, self, 4u);
        call_this(0x0042de70, self, 7u);
        call_this(0x0042de70, self, 6u);
        call_this(0x0042e760, self);
        if (self->can_finish == 0 && self->slot == 0) call_this(0x0042de70, self, 8u);
        break;
    case 6:
        if (self->picked != 0) {
            self->picked = 0;
            call_virtual(self, 0xc, self->home_x, self->home_y, 0u, 1u);
            return 0;
        }
        if (self->can_edit == 0) return 0;
        call_this(0x0042e150, self, 6u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_import(0x004770c4, 0x96u);
        call_this(0x0042de70, self, 6u);
        self->flag_610 = self->flag_610 == 0;
        call_this(0x0042e760, self);
        break;
    case 7:
        if (self->picked != 0) {
            call_virtual(self, 0xc, self->home_x, self->home_y, 0u, 1u);
            call_this(0x0042da10, self);
            self->picked = 0;
            call_this(0x0042e760, self);
            if (self->can_finish == 0 && self->slot == 0) {
                call_this(0x0042de70, self, 8u);
                call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
                return 0;
            }
            goto redraw;
        }
        if (self->can_edit != 0) {  // otherwise on into case 8
            call_this(0x0042e150, self, 7u);
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
            call_import(0x004770c4, 0x96u);
            call_this(0x0042dd50, self);
            call_this(0x0042de70, self, 7u);
            call_this(0x0042de70, self, 8u);
            call_this(0x0042de70, self, 6u);
            call_this(0x0042e760, self);
            break;
        }
    case 8:
        if (self->picked == 0) return 0;
        call_virtual(self, 0xc, self->home_x, self->home_y, 0u, 1u);
        call_this(0x0042db30, self);
        self->picked = 0;
        call_this(0x0042de70, self, 8u);
        call_this(0x0042de70, self, 7u);
        call_this(0x0042e760, self);
    redraw:
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        return 0;
    case 9:
        if (self->picked != 0) {
            self->picked = 0;
            call_virtual(self, 0xc, self->home_x, self->home_y, 0u, 1u);
            return 0;
        }
        if (self->delay != 0) return 0;
        self->delay = 8;
        call_this(0x0042e150, self, 9u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_import(0x004770c4, 0x96u);
        call_this(0x0042de70, self, 9u);
        call_this(0x00447930, 0x004855e8u, 0x5276u);
        break;
    default:
        return 0;
    }
    call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
    return 0;
}
DECOMP_THISCALL(0x00430190, SaveMenu_Click);

struct Win11 {
    u32 vtable;       // 00
    u8 pad04[0x64];
    s32 f68;          // 68
    s32 f6c;          // 6C
    u8 pad70[0x78];
    u8 flagE8;        // E8
    u8 pad_e9[0x60c - 0xe9];
    u32 f60c;         // 60C
};
#pragma intrinsic(abs)

// 004307c0: when the flag at +E8h is clear and the value at +60Ch is set: clears it and
// runs virtual method 0Ch (+68h, +6Ch, 0, 1); returns 0.
static u32 Win11_Refresh(P<Win11> self, u32, u32, u32, u32) {
    if (self->flagE8 == 0 && self->f60c != 0) {
        self->f60c = 0;
        call_virtual(self, 0xc, self->f68, self->f6c, 0u, 1u);
    }
    return 0;
}
DECOMP_THISCALL(0x004307c0, Win11_Refresh);
#pragma pack(1)
struct ClickScreen {
    u32 vtbl;
    u8 _4[0x5c];
    u32 x1, y1;        // +60
    u32 x2, y2;        // +68
    u8 _70[0xe8 - 0x70];
    u8 f_e8;
    u8 _e9[0x5ed - 0xe9];
    u8 f_5ed;
    u8 _5ee[0x5f8 - 0x5ee];
    u8 f_5f8;
    u8 _5f9[0x606 - 0x5f9];
    u8 f_606;
    u8 f_607;
    u8 _608[4];
    u32 f_60c;
};
#pragma pack()
inline u16 Click_Mark(P<ClickScreen> self, u16 n) {
    if (n > 0u) {
        self->f_607 = 1;
        return n;
    }
    self->f_607 = 0;
    return n;
}
#pragma function(abs)
static u32 Screen_Click(P<ClickScreen> self, u32 a, u32 b, u32 c, u32 pos) {
    u16 n;
    u16 r;
    u32 e;
    u32 x = pos & 0xffff;
    u32 y = pos >> 16;
    if (self->f_5ed != 0) return 0;
    if (self->f_e8 != 0) {
        call_virtual(self, 0xc, self->x1, self->y1, 0u, 1u);
        return 0;
    }
    if (self->f_5f8 == 0) return 0;
    switch (call_this(0x00430090, self, x, y)) {
    case 0:
        if (self->f_60c == 0) {
            call_virtual(self, 0xc, self->x1, self->y1, 0u, 1u);
        }
        return 0;
    default:
        return 0;
    case 2:
        if (self->f_60c == 0) {
            call_virtual(self, 0xc, self->x2, self->y2, 0u, 1u);
        }
        return 0;
    case 3:
        if (self->f_60c == 0) {
            call_virtual(self, 0xc, self->x2, self->y2, 0u, 1u);
        }
        return 0;
    case 4:
        if (self->f_60c == 0) {
            call_virtual(self, 0xc, self->x2, self->y2, 0u, 1u);
        }
        return 0;
    case 5:
        n = 0;
        if (self->f_606 != 0) {
            e = call_this(0x004446f0, G<u32>(0x004fd3b0), 1u, 0u);
            while (e != 0) {
                u32 old = e;
                e = *P<u32>(e + 0x504);
                n++;
                rt_call(0x00465cd0, old);
            }
            r = Click_Mark(self, n);
            goto after;
        }
        goto from_list;
    case 6:
        n = 0;
        if (self->f_606 != 0) {
            e = call_this(0x004446f0, G<u32>(0x004fd3b0), 1u, 0u);
            while (e != 0) {
                u32 old = e;
                e = *P<u32>(e + 0x504);
                n++;
                rt_call(0x00465cd0, old);
            }
            r = Click_Mark(self, n);
            goto after;
        }
        goto from_list;
    case 7:
        n = 0;
        if (self->f_606 != 0) {
            e = call_this(0x004446f0, G<u32>(0x004fd3b0), 1u, 0u);
            while (e != 0) {
                u32 old = e;
                e = *P<u32>(e + 0x504);
                n++;
                rt_call(0x00465cd0, old);
            }
            r = Click_Mark(self, n);
            goto after;
        }
        goto from_list;
    case 9:
        if (self->f_60c == 0) {
            call_virtual(self, 0xc, self->x2, self->y2, 0u, 1u);
        }
        return 0;
    }
    return 0;
from_list: {
    u32 list = G<u32>(0x004fd3b0);
    r = call_this<u16>(0x00443670, list);
}
after:
    if (r > 0u) {
        if (self->f_60c == 0) {
            call_virtual(self, 0xc, self->x2, self->y2, 0u, 1u);
        }
    }
    return 0;
}
DECOMP_THISCALL(0x00430800, Screen_Click);

// 004309b0: saves the record at +608h (its first 398h bytes from +4) over every stored copy of
// it: walks the names 004446F0 lists (kind 1 when the byte at +606h is set, else 2), and for
// each whose entry (00444C70) has the record's key (+0Ch) tells 00444FB0, then writes the
// record to that file. The entry is deleted and the name freed as the walk goes.
static void Records_Rewrite(P<u8> self) {
    StackBuf written(4);
    if (*P<u32>(self + 0x608) != 0) {
        u32 name;
        if (self[0x606] != 0) name = call_this(0x004446f0, G<u32>(0x004fd3b0), 1u, 0u);
        else name = call_this(0x004446f0, G<u32>(0x004fd3b0), 2u, 0u);
        while (name != 0) {
            u32 entry = call_this(0x00444c70, G<u32>(0x004fd3b0), name);
            if (*P<u32>(entry + 0xc) == *P<u32>(*P<u32>(self + 0x608) + 0xc)) {
                call_this(0x00444fb0, G<u32>(0x004fd3b0), name);
                u32 h = call_import(0x004770b4, name, 0x40000000u, 1u, 0u, 2u, 0x8000000u, 0u);
                if (h != 0xffffffff) {
                    call_import(0x004770a4, h, *P<u32>(self + 0x608) + 4, 0x398u, written.a, 0u);
                    call_import(0x004770a0, h);
                }
            }
            if (entry != 0) call_virtual(entry, 0, 1u);
            u32 done = name;
            name = *P<u32>(name + 0x504);
            rt_call(0x00465cd0, done);
        }
    }
}
DECOMP_THISCALL(0x004309b0, Records_Rewrite);
#pragma intrinsic(abs)
