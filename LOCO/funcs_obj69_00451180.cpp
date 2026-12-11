// obj69_00451180: object 69 of the game code, functions 00451180..00452c00; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

// 00451180: resets the menu screen: clears its flags, builds its nine buttons (24h-byte
// objects 00454b50 with pictures 3D01h, 3CFFh, 3D00h, 3CFDh, 0, 3CFEh, 0, 0, 0), clears
// the 200 entries' first bytes (3Ch each from +168h), sets the ten selections from +3040h to
// -1, clears the 3000-dword table at +15Ch and sets kind +3074h to 3.
struct MenuEntry {
    u8 used;
    u8 pad[0x3b];
};
#pragma pack(1)
struct MenuReset {
    u8 pad0[0x118];
    u32 button118;      // +118h
    u8 flag11c;         // +11Ch
    u8 pad1[3];
    u32 button120;      // +120h
    u8 flag124;         // +124h
    u8 pad2[3];
    u32 button128;      // +128h
    u8 flag12c;         // +12Ch
    u8 pad3[3];
    u32 button130;      // +130h
    u32 button134;      // +134h
    u32 button138;      // +138h
    u32 button13c;      // +13Ch
    u32 button140;      // +140h
    u8 flag144;         // +144h
    u8 pad4[3];
    u32 button148;      // +148h
    u8 flag14c;         // +14Ch
    u8 pad5;
    u8 flag14e;         // +14Eh
    u8 pad6;
    u32 x150;           // +150h
    u32 x154;           // +154h
    u32 x158;           // +158h
    u32 table[3];       // +15Ch: 3000 dwords, holding the entries from +168h
    MenuEntry entries[199];  // +168h: 200 entries, the last one overlapping +303Ch
    u8 pad7[0x303c - 0x168 - 199 * 0x3c];
    u8 x303c;           // +303Ch
    u8 pad8[3];
    s32 sel[6];         // +3040h
    u32 x3058;          // +3058h
    s32 sel305c;        // +305Ch
    s32 sel3060;        // +3060h
    s32 sel3064;        // +3064h
    s32 entry_count;    // +3068h
    u32 x306c;          // +306Ch
    u32 x3070;          // +3070h
    u32 kind;           // +3074h
};
#pragma pack()
static void MenuReset_Reset(P<MenuReset> self) {
    self->x154 = 0;
    self->x158 = 0;
    self->flag14e = 0;
    self->flag14c = 0;
    self->flag11c = 1;
    self->flag124 = 1;
    self->flag12c = 1;
    self->flag144 = 0;
    self->entry_count = 1;
    self->x3058 = 0;
    self->button128 = new_object(0x24, 0x00454b50, 0x3d01u);
    self->button118 = new_object(0x24, 0x00454b50, 0x3cffu);
    self->button120 = new_object(0x24, 0x00454b50, 0x3d00u);
    self->button130 = new_object(0x24, 0x00454b50, 0x3cfdu);
    self->button134 = new_object(0x24, 0x00454b50, 0u);
    self->button148 = new_object(0x24, 0x00454b50, 0x3cfeu);
    self->button138 = new_object(0x24, 0x00454b50, 0u);
    self->button13c = new_object(0x24, 0x00454b50, 0u);
    self->button140 = new_object(0x24, 0x00454b50, 0u);
    for (s32 i = 0; i < 200; i++) self->entries[i].used = 0;
    self->sel[0] = -1;
    self->sel305c = -1;
    self->sel3060 = -1;
    self->sel[1] = -1;
    self->sel[2] = -1;
    self->sel[3] = -1;
    self->sel[4] = -1;
    self->sel[5] = -1;
    self->sel3064 = -1;
    self->entry_count = -1;
    self->x303c = 0;
    self->x150 = 0;
    self->kind = 3;
    mem_set(P<u32>(self->table), 0, 12000);
    self->x306c = 0;
    self->x3070 = 0;
}
DECOMP_THISCALL(0x00451180, MenuReset_Reset);

// 00451440: deletes the nine child objects at +128h, +118h, +120h, +130h, +134h, +148h, +138h, +13Ch
// and +140h (clearing each slot), then clears the flag at +14Eh.
static void Dialog_FreeChildren(P<u8> self) {
    if (*P<u32>(self + 0x128) != 0) {
        call_virtual(*P<u32>(self + 0x128), 0, 1u);
        *P<u32>(self + 0x128) = 0;
    }
    if (*P<u32>(self + 0x118) != 0) {
        call_virtual(*P<u32>(self + 0x118), 0, 1u);
        *P<u32>(self + 0x118) = 0;
    }
    if (*P<u32>(self + 0x120) != 0) {
        call_virtual(*P<u32>(self + 0x120), 0, 1u);
        *P<u32>(self + 0x120) = 0;
    }
    if (*P<u32>(self + 0x130) != 0) {
        call_virtual(*P<u32>(self + 0x130), 0, 1u);
        *P<u32>(self + 0x130) = 0;
    }
    if (*P<u32>(self + 0x134) != 0) {
        call_virtual(*P<u32>(self + 0x134), 0, 1u);
        *P<u32>(self + 0x134) = 0;
    }
    if (*P<u32>(self + 0x148) != 0) {
        call_virtual(*P<u32>(self + 0x148), 0, 1u);
        *P<u32>(self + 0x148) = 0;
    }
    if (*P<u32>(self + 0x138) != 0) {
        call_virtual(*P<u32>(self + 0x138), 0, 1u);
        *P<u32>(self + 0x138) = 0;
    }
    if (*P<u32>(self + 0x13c) != 0) {
        call_virtual(*P<u32>(self + 0x13c), 0, 1u);
        *P<u32>(self + 0x13c) = 0;
    }
    if (*P<u32>(self + 0x140) != 0) {
        call_virtual(*P<u32>(self + 0x140), 0, 1u);
        *P<u32>(self + 0x140) = 0;
    }
    *P<u8>(self + 0x14e) = 0;
}
DECOMP_THISCALL(0x00451440, Dialog_FreeChildren);

// 00451520: forwards its four arguments to the object's method 34h.
static void Obj_Forward34(P<u32> self, u32 a, u32 b, u32 c, u32 d) { call_virtual(self, 0x34, a, b, c, d); }
DECOMP_THISCALL(0x00451520, Obj_Forward34);

// 00451540: window message handler of the menu screen (stdcall, ret 10h). While not armed (+14Ch)
// it forwards to 00422ea0; otherwise the clicked button (0451e90) plays its press animation
// and then goes to the next screen.
static u32 Menu_HandleMessage(P<u8> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    if (*P<u8>(self + 0x14c) == 0) return call_this(0x00422ea0, self, hwnd, msg, wparam, lparam);
    switch (call_this(0x00451e90, self, lparam & 0xffff, lparam >> 16)) {
    case 1:
        call_this(0x004527b0, self, 1u);
        call_this(0x00414c20, self, *P<u32>(self + 8), 0u, 0u);
        call_import(0x004770c4, 0x96u);
        call_this(0x00451fb0, self, 1u);
        call_this(0x00451920, self);
        call_this(0x00414c20, self, *P<u32>(self + 8), 0u, 0u);
        if (G<u32>(0x004fd3bc) == 0) return 0;
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        return 0;
    case 2:
        call_this(0x004527b0, self, 2u);
        call_this(0x00414c20, self, *P<u32>(self + 8), 0u, 0u);
        call_import(0x004770c4, 0x96u);
        call_this(0x00451fb0, self, 2u);
        if (G<u32>(0x004fd3bc) != 0) call_this(0x00447930, 0x004855e8u, 0x5015u);
        call_this(0x00451c60, self);
        call_this(0x00414c20, self, *P<u32>(self + 8), 0u, 0u);
        return 0;
    case 3:
        call_this(0x004527b0, self, 3u);
        call_this(0x00414c20, self, *P<u32>(self + 8), 0u, 0u);
        call_import(0x004770c4, 0x96u);
        call_this(0x00451fb0, self, 3u);
        if (G<u32>(0x004fd3bc) != 0) call_this(0x00447930, 0x004855e8u, 0x5015u);
        call_this(0x00414c20, self, *P<u32>(self + 8), 0u, 0u);
        call_virtual(self, 4);
        switch (*P<s32>(self + 0x3070)) {
        case 1: break;
        case 2: rt_call(0x00408130, 6u); return 0;
        case 3: rt_call(0x00408130, 7u); return 0;
        default: rt_call(0x00408130, *P<u32>(self + 0x3074)); return 0;
        }
        rt_call(0x00408130, 5u);
        return 0;
    case 7: {
        s32 id = *P<s32>(*P<u32>(*P<u32>(self + 0x134) + 0x14) + 4);
        switch (id) {
        case 0x3d01:
            call_virtual(self, 4);
            switch (*P<s32>(self + 0x3070)) {
            case 1: break;
            case 2: rt_call(0x00408130, 6u); return 0;
            case 3: rt_call(0x00408130, 7u); return 0;
            default: rt_call(0x00408130, *P<u32>(self + 0x3074)); return 0;
            }
            rt_call(0x00408130, 5u);
            break;
        case 0x3d06:
            call_virtual(self, 4);
            switch (*P<s32>(self + 0x3070)) {
            case 1: break;
            case 2: rt_call(0x00408130, 6u); return 0;
            case 3: rt_call(0x00408130, 7u); return 0;
            default: rt_call(0x00408130, *P<u32>(self + 0x3074)); return 0;
            }
            rt_call(0x00408130, 5u);
            break;
        }
        return 0;
    }
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
        return 0;
    default:
        return 0;
    }
}
DECOMP_THISCALL(0x00451540, Menu_HandleMessage);

// 004517b0: mouse event on the dialog (when enabled at +14Ch): lets 00414A80 see it, asks 00451E90
// which part was hit (1..4, from the low and high halves of the last argument) and tells method 0Ch
// either the pair at +9Ch/+0A4h (some button of that group is down) or the pair at +90h/+98h. Always 0.
static u32 Dialog_OnMouse(P<u32> self, u32 a, u32 b, u32 c, u32 pos) {
    if (*P<u8>(self.a + 0x14c) == 0) return 0;
    call_this(0x00414a80, self, a, b, c, pos);
    u32 part = call_this(0x00451e90, self, pos & 0xffff, pos >> 16);
    switch (part) {
    case 1:
        if (*P<u8>(self.a + 0x11c) == 1) goto pressed;
        break;
    case 2:
        break;
    case 3:
        goto l3;
    case 4:
        goto l4;
    default:
        goto idle;
    }
    if (*P<u8>(self.a + 0x124) != 1) {
    l3:
        if (*P<u8>(self.a + 0x12c) != 1) {
        l4:
            if (*P<u8>(self.a + 0x144) != 1) {
            idle:
                call_virtual(self, 0xc, self[0x90 / 4], self[0x98 / 4], 0u, 1u);
                return 0;
            }
        }
    }
pressed:
    call_virtual(self, 0xc, self[0x9c / 4], self[0xa4 / 4], 0u, 1u);
    return 0;
}
DECOMP_THISCALL(0x004517b0, Dialog_OnMouse);
// argument is its window/id at +8 and the third is 54h, it calls 00450450. Returns 0.
static u32 Hook_00451880(P<u8> self, s32 id, u32 /*unused*/, s32 code, u32 /*unused*/) {
    if (self[0x14c] && id == *P<s32>(self + 8) && code == 0x54) call_this(0x00450450, self);
    return 0;
}
DECOMP_THISCALL(0x00451880, Hook_00451880);

static const u32 DefWindowProcA = 0x00477358;

// 004518b0: window message handler: on a system command of type F140h it calls
// virtual slot 4, then ends the game through 00408130 with a code chosen by the
// mode at 3070h (1 -> 5, 2 -> 6, 3 -> 7, else the value at 3074h) and 00463670.
// Everything is passed on to DefWindowProcA.
static void Window_SysCommand(P<u8> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    if (msg == 0x112 && (wparam & 0xfff0) == 0xf140) {
        call_virtual(self, 4);
        u32 mode = *P<u32>(self + 0x3070);
        switch (mode) {
        case 1: rt_call(0x00408130, 5); break;
        case 2: rt_call(0x00408130, 6); break;
        case 3: rt_call(0x00408130, 7); break;
        default: rt_call(0x00408130, *P<u32>(self + 0x3074)); break;
        }
        rt_call(0x00463670);
    }
    call_import(DefWindowProcA, hwnd, msg, wparam, lparam);
}
DECOMP_THISCALL(0x004518b0, Window_SysCommand);

struct MenuTail {
    u32 current, count;
};

// 00451920: like 00451c60 but for the entry at +3048h: when it is already current just redraws,
// otherwise switches, searches (00450850) how many steps the new entry needs, then refreshes.
static void Menu_SelectPrev(P<u8> self) {
    s32 target = *P<s32>(self + 0x3048);
    if (target != -1) {
        s32 cur = *P<s32>(self + 0x3040);
        if (target == cur) {
            *P<u32>(self + 0x3044) = *P<u32>(self + 0x3050);
            call_this(0x00450520, self, cur);
            if (G<u32>(0x004fd3bc) != 0) {
                P<u32> slot = self + 0x158;
                u32 pic = *P<u32>(self + *P<s32>(self + 0x3040) * 0x3c + 0x174);
                if (*slot != 0) {
                    u32 old = *P<u32>(*slot + 0x38);
                    if (old != 0) call_this(0x00448ee0, call_this(0x004472b0, 0x004855e8u, old));
                    call_this(0x0040eca0, *slot);
                }
                if (pic != 0) {
                    call_this(0x00448d60, call_this(0x004472b0, 0x004855e8u, pic));
                    call_this(0x004131c0, G<u32>(0x004fd3bc), pic, slot);
                }
            }
            if (*P<u8>(self + 0x14c) != 0) {
                call_this(0x00451fb0, self, 6u);
                call_this(0x00451fb0, self, 8u);
                call_this(0x00451fb0, self, 1u);
                call_this(0x00451fb0, self, 2u);
                call_this(0x00451fb0, self, 3u);
                call_this(0x00451fb0, self, 7u);
                call_this(0x00451fb0, self, 4u);
                call_this(0x00451fb0, self, 9u);
                call_this(0x00451fb0, self, 5u);
                call_import(0x004772f0, *P<u32>(self + 8), *P<u32>(self + 0x3058));
                *P<u32>(self + 0x3058) = call_import(0x00477300, *P<u32>(self + 8), 0x54u, 10u, 0u);
                return;
            }
        } else {
            call_this(0x00450520, self, target);
            StackBuf local(4);
            *P<s32>(local.a) = call_this(0x00414bb0, self, *P<u32>(self + 8));
            s32 steps = 0;
            if (*P<u8>(self + 0x303c) == 0) {
                steps = 1;
            } else {
                s32 r = call_this(0x00450850, self, 0u, local.a);
                while (r > -1 && steps < 200) {
                    steps++;
                    r = call_this<s32>(0x00450850, self, steps, local.a);
                }
            }
            call_this(0x00414c20, self, *P<u32>(self + 8), *P<s32>(local.a), 1u);
            if (steps > 1) {
                P<MenuTail> t = self + 0x3040;
                t->count = steps - 1;
                call_this(0x00450520, self, t->current);
                if (*P<u8>(self + 0x14c) != 0) {
                    call_this(0x00451fb0, self, 6u);
                    call_this(0x00451fb0, self, 8u);
                    call_this(0x00451fb0, self, 1u);
                    call_this(0x00451fb0, self, 2u);
                    call_this(0x00451fb0, self, 3u);
                    call_this(0x00451fb0, self, 7u);
                    call_this(0x00451fb0, self, 4u);
                    call_this(0x00451fb0, self, 9u);
                    call_this(0x00451fb0, self, 5u);
                    call_import(0x004772f0, *P<u32>(self + 8), *P<u32>(self + 0x3058));
                    *P<u32>(self + 0x3058) = call_import(0x00477300, *P<u32>(self + 8), 0x54u, 10u, 0u);
                }
            }
            if (G<u32>(0x004fd3bc) != 0) {
                P<u32> slot = self + 0x158;
                u32 pic = *P<u32>(self + *P<s32>(self + 0x3040) * 0x3c + 0x174);
                if (*slot != 0) {
                    u32 old = *P<u32>(*slot + 0x38);
                    if (old != 0) call_this(0x00448ee0, call_this(0x004472b0, 0x004855e8u, old));
                    call_this(0x0040eca0, *slot);
                }
                if (pic != 0) {
                    call_this(0x00448d60, call_this(0x004472b0, 0x004855e8u, pic));
                    call_this(0x004131c0, G<u32>(0x004fd3bc), pic, slot);
                }
            }
            if (*P<u8>(self + 0x14c) != 0) {
                call_this(0x00451fb0, self, 6u);
                call_this(0x00451fb0, self, 8u);
                call_this(0x00451fb0, self, 1u);
                call_this(0x00451fb0, self, 2u);
                call_this(0x00451fb0, self, 3u);
                call_this(0x00451fb0, self, 7u);
                call_this(0x00451fb0, self, 4u);
                call_this(0x00451fb0, self, 9u);
                call_this(0x00451fb0, self, 5u);
                call_import(0x004772f0, *P<u32>(self + 8), *P<u32>(self + 0x3058));
                *P<u32>(self + 0x3058) = call_import(0x00477300, *P<u32>(self + 8), 0x54u, 10u, 0u);
            }
        }
    }
}
DECOMP_THISCALL(0x00451920, Menu_SelectPrev);

// 00451c60: moves the menu to the entry at +304Ch (when it differs from the current one at
// +3040h; otherwise keeps the running count), swaps the shown picture, and re-arms the
// 10 ms timer after refreshing the nine buttons when the buttons are on.
static void Menu_SelectEntry(P<u8> self) {
    s32 target = *P<s32>(self + 0x304c);
    if (target != -1) {
        s32 cur = *P<s32>(self + 0x3040);
        if (target == cur) {
            *P<u32>(self + 0x3044) = *P<u32>(self + 0x3054);
            call_this(0x00450520, self, cur);
            if (G<u32>(0x004fd3bc) != 0) {
                P<u32> slot = self + 0x158;
                u32 pic = *P<u32>(self + *P<s32>(self + 0x3040) * 0x3c + 0x174);
                if (*slot != 0) {
                    u32 old = *P<u32>(*slot + 0x38);
                    if (old != 0) call_this(0x00448ee0, call_this(0x004472b0, 0x004855e8u, old));
                    call_this(0x0040eca0, *slot);
                }
                if (pic != 0) {
                    call_this(0x00448d60, call_this(0x004472b0, 0x004855e8u, pic));
                    call_this(0x004131c0, G<u32>(0x004fd3bc), pic, slot);
                }
            }
            if (*P<u8>(self + 0x14c) != 0) {
                call_this(0x00451fb0, self, 6u);
                call_this(0x00451fb0, self, 8u);
                call_this(0x00451fb0, self, 1u);
                call_this(0x00451fb0, self, 2u);
                call_this(0x00451fb0, self, 3u);
                call_this(0x00451fb0, self, 7u);
                call_this(0x00451fb0, self, 4u);
                call_this(0x00451fb0, self, 9u);
                call_this(0x00451fb0, self, 5u);
                call_import(0x004772f0, *P<u32>(self + 8), *P<u32>(self + 0x3058));
                *P<u32>(self + 0x3058) = call_import(0x00477300, *P<u32>(self + 8), 0x54u, 10u, 0u);
                return;
            }
        } else {
            *P<u32>(self + 0x3044) = 0;
            call_this(0x00450520, self, target);
            if (G<u32>(0x004fd3bc) != 0) {
                P<u32> slot = self + 0x158;
                u32 pic = *P<u32>(self + *P<s32>(self + 0x3040) * 0x3c + 0x174);
                if (*slot != 0) {
                    u32 old = *P<u32>(*slot + 0x38);
                    if (old != 0) call_this(0x00448ee0, call_this(0x004472b0, 0x004855e8u, old));
                    call_this(0x0040eca0, *slot);
                }
                if (pic != 0) {
                    call_this(0x00448d60, call_this(0x004472b0, 0x004855e8u, pic));
                    call_this(0x004131c0, G<u32>(0x004fd3bc), pic, slot);
                }
            }
            if (*P<u8>(self + 0x14c) != 0) {
                call_this(0x00451fb0, self, 6u);
                call_this(0x00451fb0, self, 8u);
                call_this(0x00451fb0, self, 1u);
                call_this(0x00451fb0, self, 2u);
                call_this(0x00451fb0, self, 3u);
                call_this(0x00451fb0, self, 7u);
                call_this(0x00451fb0, self, 4u);
                call_this(0x00451fb0, self, 9u);
                call_this(0x00451fb0, self, 5u);
                call_import(0x004772f0, *P<u32>(self + 8), *P<u32>(self + 0x3058));
                *P<u32>(self + 0x3058) = call_import(0x00477300, *P<u32>(self + 8), 0x54u, 10u, 0u);
            }
        }
    }
}
DECOMP_THISCALL(0x00451c60, Menu_SelectEntry);

// 00451e90: which part of the control is at (x, y)? 1: the rectangle of the object at +118h (if
// the flag +11Ch is set), 2: the one at +120h (flag +124h), 3: +128h, 7: +134h, 6: +130h, 4: +138h,
// 5: +13Ch, 8: +148h; 0 if none. Each rectangle starts at +4 of its object.
static u32 Control_PartAt(P<u8> self, s32 x, s32 y) {
    if (*P<u8>(self + 0x11c) != 0) {
        if (call_import(0x0047734c, *P<u32>(self + 0x118) + 4, x, y) != 0) return 1;
    }
    if (*P<u8>(self + 0x124) != 0) {
        if (call_import(0x0047734c, *P<u32>(self + 0x120) + 4, x, y) != 0) return 2;
    }
    if (call_import(0x0047734c, *P<u32>(self + 0x128) + 4, x, y) != 0) return 3;
    if (call_import(0x0047734c, *P<u32>(self + 0x134) + 4, x, y) != 0) return 7;
    if (call_import(0x0047734c, *P<u32>(self + 0x130) + 4, x, y) != 0) return 6;
    if (call_import(0x0047734c, *P<u32>(self + 0x138) + 4, x, y) != 0) return 4;
    if (call_import(0x0047734c, *P<u32>(self + 0x13c) + 4, x, y) != 0) return 5;
    return call_import(0x0047734c, *P<u32>(self + 0x148) + 4, x, y) != 0 ? 8 : 0;
}
DECOMP_THISCALL(0x00451e90, Control_PartAt);

// 00451fb0: a click on part `part` of the control: parts 1, 2, 3 redraw the button at +118h,
// +120h or +128h (state 0 when its flag +11Ch, +124h, +12Ch is 1; for 1 and 2 state 2 otherwise);
// 4, 5 and 9 open the dialogs 00452230, 00452570 and 004526b0 on the position from 00414bb0 (5
// and 9 then 00414c20); 6 runs 00452c00; 7 and 8 press the buttons at +134h and +148h.
static void Control_PartClicked(P<u8> self, s32 part) {
    switch (part) {
    case 0:
        break;
    case 9:
        if (*P<u8>(self + 0x144) == 1) {
            part = call_this(0x00414bb0, self, *P<u32>(self + 8));
            call_this(0x004526b0, self, PARAM_ADDR(part, 0));
            call_this(0x00414c20, self, *P<u32>(self + 8), part, (s8)1);
            return;
        }
        break;
    case 1:
        if (*P<u8>(self + 0x11c) == 1) {
            call_this(0x00454c30, *P<u32>(self + 0x118), 0u, *P<u32>(self + 0x38));
            return;
        }
        call_this(0x00454c30, *P<u32>(self + 0x118), 2u, *P<u32>(self + 0x38));
        return;
    case 2:
        if (*P<u8>(self + 0x124) == 1) {
            call_this(0x00454c30, *P<u32>(self + 0x120), 0u, *P<u32>(self + 0x38));
            return;
        }
        call_this(0x00454c30, *P<u32>(self + 0x120), 2u, *P<u32>(self + 0x38));
        return;
    case 3:
        if (*P<u8>(self + 0x12c) == 1) {
            call_this(0x00454c30, *P<u32>(self + 0x128), 0u, *P<u32>(self + 0x38));
            return;
        }
        break;
    case 4:
        part = call_this(0x00414bb0, self, *P<u32>(self + 8));
        call_this(0x00452230, self, PARAM_ADDR(part, 0));
        return;
    case 5:
        part = call_this(0x00414bb0, self, *P<u32>(self + 8));
        call_this(0x00452570, self, PARAM_ADDR(part, 0));
        call_this(0x00414c20, self, *P<u32>(self + 8), part, (s8)1);
        return;
    case 6:
        call_this(0x00452c00, self, *P<u32>(self + 0x150));
        return;
    case 7:
        if (*P<u32>(*P<u32>(self + 0x134) + 0x14) != 0 && *P<u32>(*P<u32>(self + 0x134) + 0x18) != 0) {
            call_this(0x00454c30, *P<u32>(self + 0x134), 0u, *P<u32>(self + 0x38));
            u32 item = *P<u32>(*P<u32>(*P<u32>(self + 0x134) + 0x14) + 0x20);
            if (item != 0 && *P<u8>(item + 0x17) == 1) {
                call_this(0x00454c30, *P<u32>(self + 0x134), 1u, *P<u32>(self + 0x38));
                return;
            }
        }
        break;
    case 8:
        call_this(0x00454c30, *P<u32>(self + 0x148), 0u, *P<u32>(self + 0x38));
        break;
    }
}
DECOMP_THISCALL(0x00451fb0, Control_PartClicked);
static const u32 SetTextColor = 0x00477060;
static const u32 SetBkMode = 0x00477064;
static const u32 SelectObject = 0x0047703c;
static const u32 DrawTextA = 0x00477348;
static const u32 OffsetRect = 0x00477374;
static const u32 SetRect = 0x00477384;

// 00452170: draws the one-character text at 0047f06c in a 217x150 box moved to
// (42, 35) on the window's device context (got from 00414bb0), in color 0xff5c00
// with a transparent background and the font at 004855f4; puts everything back,
// hands the context back (00414c20) and returns DrawTextA's result.
static u32 Window_DrawLabel(P<u8> self) {
    StackBuf box(16);
    u32 dc = call_this(0x00414bb0, self, *P<u32>(self + 8));
    u32 oldColor = call_import(SetTextColor, dc, 0xff5c00u);
    u32 oldMode = call_import(SetBkMode, dc, 1u);
    u32 oldFont = call_import(SelectObject, dc, G<u32>(0x004855f4));
    call_import(SetRect, box.a, 0u, 0u, 0xd9u, 0x96u);
    call_import(OffsetRect, box.a, 0x2au, 0x23u);
    u32 result = call_import(DrawTextA, dc, 0x0047f06cu, 1u, box.a, 0x18c10u);
    call_import(SelectObject, dc, oldFont);
    call_import(SetBkMode, dc, oldMode);
    call_import(SetTextColor, dc, oldColor);
    call_this(0x00414c20, self, *P<u32>(self + 8), dc, 1u);
    return result;
}
DECOMP_THISCALL(0x00452170, Window_DrawLabel);
static const u32 CopyRect = 0x00477354;
struct NotePage {  // 3Ch bytes per page of the list window, from +15Ch
    u8 pad0[8];
    u32 text;  // +8: the page's text (string id)
    u8 pad1[0x3c - 0xc];
};
struct NotePart {
    u32 pad0;
    Rect rect;  // +4
};
struct NoteBack {
    u8 pad0[0x18];
    u32 image;  // +18h
};
struct NoteWindow {
    u32 vtable;
    u32 pad0;
    u32 hwnd;  // +8
    u8 pad1[0x38 - 0xc];
    u32 surface;  // +38h
    u8 pad2[0x138 - 0x3c];
    P<NotePart> part;  // +138h
    u8 pad3[0x148 - 0x13c];
    P<NoteBack> back;  // +148h
    u8 pad4[0x15c - 0x14c];
    NotePage pages[(0x303c - 0x15c) / 0x3c];  // +15Ch
    u8 visible;  // +303Ch
    u8 pad5[0x3040 - 0x303d];
    s32 page;  // +3040h
    s32 line;  // +3044h
};

// 00452230: draws the text of page `page` from line `line` (00450850 gives each line's first character) into
// the list window: restores the background (00414c20), draws the page picture, then the text in orange.
// Each early exit has its own restore block (VC5 merges the page, id and empty-text ones).
static void Note_DrawText(P<NoteWindow> self, u32 dc) {
    StackBuf box(16);
    StackBuf area(16);
    StackBuf text(0x200);
    StackBuf line(0x200);
    u32 color = call_import(SetTextColor, *P<u32>(dc), 0xff5c00u);
    u32 mode = call_import(SetBkMode, *P<u32>(dc), 1u);
    u32 font = call_import(SelectObject, *P<u32>(dc), G<u32>(0x004855f4));
    *P<u8>(line.a) = G<u8>(0x004851d0);
    mem_set(line.a + 1, 0, 0x1ff);
    *P<u8>(text.a) = G<u8>(0x004851d0);
    mem_set(text.a + 1, 0, 0x1ff);
    if (self->visible == 0) {
        call_import(SelectObject, *P<u32>(dc), font);
        call_import(SetBkMode, *P<u32>(dc), mode);
        call_import(SetTextColor, *P<u32>(dc), color);
        call_this(0x00414c20, self, self->hwnd, *P<u32>(dc), 1u);
        return;
    }
    if (self->page < 0) {
        call_import(SelectObject, *P<u32>(dc), font);
        call_import(SetBkMode, *P<u32>(dc), mode);
        call_import(SetTextColor, *P<u32>(dc), color);
        call_this(0x00414c20, self, self->hwnd, *P<u32>(dc), 1u);
        return;
    }
    u32 id = self->pages[self->page].text;
    if (id == 0) {
        call_import(SelectObject, *P<u32>(dc), font);
        call_import(SetBkMode, *P<u32>(dc), mode);
        call_import(SetTextColor, *P<u32>(dc), color);
        call_this(0x00414c20, self, self->hwnd, *P<u32>(dc), 1u);
        return;
    }
    call_this(0x00447330, 0x004855e8u, id, text.a, 0x200u);
    if (*P<u8>(text.a) == 0) {
        call_import(SelectObject, *P<u32>(dc), font);
        call_import(SetBkMode, *P<u32>(dc), mode);
        call_import(SetTextColor, *P<u32>(dc), color);
        call_this(0x00414c20, self, self->hwnd, *P<u32>(dc), 1u);
        return;
    }
        s32 n = call_this(0x00450850, self, self->line, dc);
        s32 end = call_this(0x00450850, self, self->line + 1, dc);
        if (end == -1) end = str_len(text.a);
        s32 i = 0;
        if (end > 0) {
            u32 to = line.a;
            do {
                if (i >= n) {
                    *P<u8>(to) = *P<u8>(text.a + i);
                    to++;
                }
                i++;
            } while (i < end);
        }
        *P<u8>(line.a + end) = 0;
        n = str_len(line.a);
        call_import(CopyRect, area.a, P<Rect>(&self->part->rect));
        call_import(SelectObject, *P<u32>(dc), font);
        call_import(SetBkMode, *P<u32>(dc), mode);
        call_import(SetTextColor, *P<u32>(dc), color);
        call_this(0x00414c20, self, self->hwnd, *P<u32>(dc), (u8)1);
        call_import(SetRect, box.a, 0u, 0u, 0xd9u, 0x96u);
        call_import(OffsetRect, box.a, 0x2au, 0x23u);
        call_this(0x0042b050, self->back->image, *P<Rect>(&self->part->rect), self->surface, *P<Rect>(box.a), 0u);
        call_this(0x00451fb0, self, 7u);
        u32 hdc = call_this(0x00414bb0, self, self->hwnd);
        *P<u32>(dc) = hdc;
        color = call_import(SetTextColor, hdc, 0xff5c00u);
        mode = call_import(SetBkMode, *P<u32>(dc), 1u);
        font = call_import(SelectObject, *P<u32>(dc), G<u32>(0x004855f4));
        call_import(OffsetRect, area.a, 1u, 0xffffffffu);
        call_import(DrawTextA, *P<u32>(dc), line.a, n, area.a, 0x18910u);
        call_import(SelectObject, *P<u32>(dc), font);
        call_import(SetBkMode, *P<u32>(dc), mode);
        call_import(SetTextColor, *P<u32>(dc), color);
        call_this(0x00414c20, self, self->hwnd, *P<u32>(dc), (u8)1);
}
DECOMP_THISCALL(0x00452230, Note_DrawText);

struct CaptionEntry {  // 3Ch bytes per entry from +15Ch
    u8 pad0[4];
    u32 text_id;  // +4
    u8 pad1[0x3c - 8];
};
struct CaptionPanel {
    u8 pad0[0x13c];
    u32 frame;  // +13Ch: its rectangle at +4
    u8 pad1[0x15c - 0x140];
    CaptionEntry entries[(0x303c - 0x15c) / 0x3c];  // +15Ch
    u8 has_caption;  // +303Ch
    u8 pad3[3];
    s32 index;  // +3040h
};
// 00452570: draws the selected entry's caption text (id at +4 of the 3Ch-byte entry +3040h, from +15Ch) in
// the frame's rectangle with the surface's color, mode and font set, then restores them. Each early exit
// restores on its own (VC5 merges the copies into one block, but their temporaries keep the original's order).
static void Entry_DrawCaption(P<CaptionPanel> self, P<u32> surface) {
    StackBuf text(0x200);
    StackBuf rect(0x10);
    u32 color = call_import(0x00477060, *surface, 0x00461effu);
    u32 mode = call_import(0x00477064, *surface, 1u);
    u32 font = call_import(0x0047703c, *surface, G<u32>(0x004855f4));
    *P<u8>(text.a) = G<u8>(0x004851d0);
    mem_set(text.a + 1, 0, 0x1ff);
    u32 id;
    if (self->has_caption == 0) {
        call_import(0x0047703c, *surface, font);
        call_import(0x00477064, *surface, mode);
        call_import(0x00477060, *surface, color);
        return;
    }
    id = self->entries[self->index].text_id;
    if (id == 0) {
        call_import(0x0047703c, *surface, font);
        call_import(0x00477064, *surface, mode);
        call_import(0x00477060, *surface, color);
        return;
    }
    call_this(0x00447330, 0x004855e8u, id, text.a, 0x200u);
    call_import(0x00477354, rect.a, self->frame + 4);
    u32 len = str_len(text.a);
    call_import(0x00477348, *surface, text.a, len, rect.a, 0x911u);
    call_import(0x0047703c, *surface, font);
    call_import(0x00477064, *surface, mode);
    call_import(0x00477060, *surface, color);
}
DECOMP_THISCALL(0x00452570, Entry_DrawCaption);

// 004526b0: draws the fixed text at 0047F070 centered (DrawText flags 812h) in a copy of the
// rectangle at +4 of the object at +140h, in color 00FF5C00 with a transparent background and the
// font 004855EC, on the device context in *surface; the old color, mode and font are restored.
static void Caption_Draw(P<u8> self, P<u32> surface) {
    u32 color = call_import(0x00477060, *surface, 0x00ff5c00u);
    u32 mode = call_import(0x00477064, *surface, 1u);
    u32 font = call_import(0x0047703c, *surface, G<u32>(0x004855ec));
    StackBuf text(0x200);
    *P<u8>(text.a) = G<u8>(0x004851d0);
    mem_set(text.a + 1, 0, 0x1ff);
    str_copy(text.a, 0x0047f070u);
    Rect area;
    call_import(0x00477354, P<Rect>(&area), *P<u32>(self + 0x140) + 4);
    u32 len = str_len(text.a);
    call_import(0x00477348, *surface, text.a, len, P<Rect>(&area), 0x812u);
    call_import(0x0047703c, *surface, font);
    call_import(0x00477064, *surface, mode);
    call_import(0x00477060, *surface, color);
}
DECOMP_THISCALL(0x004526b0, Caption_Draw);

// 004527b0: redraws the part of a panel named by `part`: buttons 1-3 (only when
// their flag byte, at +11Ch/+124h/+12Ch, is 1), 6, 7 (only when its strip is
// set up) and 8 are drawn with 00454c30; 9 draws the label text (004526b0) on the
// window's device context when the flag at +144h is 1.
static void Panel_DrawPart(P<u8> self, s32 part) {
    switch (part) {
    case 9:
        if (self[0x144] == 1) {
            part = call_this(0x00414bb0, self, *P<u32>(self + 8));
            call_this(0x004526b0, self, PARAM_ADDR(part, 0));
            call_this(0x00414c20, self, *P<u32>(self + 8), part, 1u);
        }
        break;
    case 1:
        if (self[0x11c] == 1) call_this(0x00454c30, *P<u32>(self + 0x118), 1u, *P<u32>(self + 0x38));
        break;
    case 2:
        if (self[0x124] == 1) call_this(0x00454c30, *P<u32>(self + 0x120), 1u, *P<u32>(self + 0x38));
        break;
    case 3:
        if (self[300] == 1) call_this(0x00454c30, *P<u32>(self + 0x128), 1u, *P<u32>(self + 0x38));
        break;
    case 6:
        call_this(0x00454c30, *P<u32>(self + 0x130), 0u, *P<u32>(self + 0x38));
        break;
    case 7: {
        P<u32> strip(*P<u32>(self + 0x134));
        if (strip[0x14 / 4] != 0 && strip[0x18 / 4] != 0) call_this(0x00454c30, strip, 0u, *P<u32>(self + 0x38));
        break;
    }
    case 8:
        call_this(0x00454c30, *P<u32>(self + 0x148), 0u, *P<u32>(self + 0x38));
        break;
    case 0:
    case 4:
    case 5:
        break;
    }
}
DECOMP_THISCALL(0x004527b0, Panel_DrawPart);

static const u32 KillTimer = 0x004772f0;

struct ListPage {  // 3Ch bytes per page of the list window, from +15Ch
    u8 pad0[0x18];
    u32 sound;  // +18h
    u8 pad1[0x3c - 0x1c];
};
struct ListWindow {  // the list window's fields used when it is shown
    u32 vtable;
    u8 pad0[8 - 4];
    u32 hwnd;  // +8
    u8 pad1[0x38 - 0xc];
    u32 surface;  // +38h
    u8 pad2[0x90 - 0x3c];
    u32 cursor;  // +90h
    u8 pad3[0x98 - 0x94];
    u32 cursor_hot;  // +98h
    u8 pad4[0x14c - 0x9c];
    u8 started;  // +14Ch
    u8 pad5;
    u8 open;  // +14Eh
    u8 pad6[0x158 - 0x14f];
    u32 playing;  // +158h
    ListPage pages[(0x303c - 0x15c) / 0x3c];  // +15Ch
    u8 visible;  // +303Ch
    u8 pad9[0x3040 - 0x303d];
    s32 page;  // +3040h
    u8 pad10[0x3058 - 0x3044];
    u32 timer;  // +3058h
};
static const u32 SetCursorPos = 0x00477250;
static const u32 GetWindowRect = 0x0047737c;
static const u32 SetTimer = 0x00477300;

// 004528e0: shows the list window: on the first call puts the pointer at 4851F8h/4851FCh and switches the
// page sound (stops the one playing at +158h, starts the page's); then copies the 576 x 368 back buffer to
// the window (restoring the surfaces once when that fails), redraws the nine parts on the first call and
// restarts the 10 ms timer 54h, repaints and sets the pointer.
static void ListWindow_Show(P<ListWindow> self, u32 unused) {
    if (self->open == 0) return;
    if (self->started == 0) {
        self->started = 1;
        call_import(SetCursorPos, G<u32>(0x004851f8), G<u32>(0x004851fc));
        if (G<u32>(0x004fd3bc) != 0) {
            P<u32> playing = &self->playing;
            u32 sound = self->pages[self->page].sound;
            if (*playing != 0) {
                u32 id = *P<u32>(*playing + 0x38);
                if (id != 0) call_this(0x00448ee0, call_this(0x004472b0, 0x004855e8u, id));
                call_this(0x0040eca0, *playing);
            }
            if (sound != 0) {
                call_this(0x00448d60, call_this(0x004472b0, 0x004855e8u, sound));
                call_this(0x004131c0, G<u32>(0x004fd3bc), sound, playing);
            }
        }
    }
    if (self->visible == 0) return;
    StackBuf src(16);
    StackBuf dst(16);
    call_import(GetWindowRect, self->hwnd, dst.a);
    P<Rect>(src.a)->right = 0x240;
    P<Rect>(src.a)->left = 0;
    P<Rect>(src.a)->top = 0;
    P<Rect>(src.a)->bottom = 0x170;
    u8 was_ok = G<u8>(0x004fd218);
    if (G<u8>(0x004fd218) != 0 && call_iface(G<u32>(0x004fd3c4), 0x80, 0u) == 0) G<u8>(0x004fd218) = 0;
    call_iface(self->surface, 0x14, src.a, G<u32>(0x004fd3c4), dst.a, 0x1000000u, 0u);
    if (was_ok != 0 && G<u8>(0x004fd218) == 0) {
        mem_set(0x004fd19cu, 0, 0x7c);
        G<u32>(0x004fd19c) = 0x7c;
        if (call_iface(G<u32>(0x004fd3c4), 0x64, 0u, 0x004fd19cu, 0u, 0u) == 0) G<u8>(0x004fd218) = 1;
    }
    if (self->started != 0) {
        call_this(0x00451fb0, self, 6u);
        call_this(0x00451fb0, self, 8u);
        call_this(0x00451fb0, self, 1u);
        call_this(0x00451fb0, self, 2u);
        call_this(0x00451fb0, self, 3u);
        call_this(0x00451fb0, self, 7u);
        call_this(0x00451fb0, self, 4u);
        call_this(0x00451fb0, self, 9u);
        call_this(0x00451fb0, self, 5u);
        call_import(KillTimer, self->hwnd, self->timer);
        self->timer = call_import(SetTimer, self->hwnd, 0x54u, 10u, 0u);
    }
    call_this(0x00414c20, self, self->hwnd, 0u, (u8)0);
    call_virtual(self, 0xc, self->cursor, self->cursor_hot, 0u, 1u);
}
DECOMP_THISCALL(0x004528e0, ListWindow_Show);

// DECOMP_SYMBOLS 160: Drawer_Draw matches with about 90 to 230+ names declared before it
// 00452b00: draws the bitmap of the window at +38h into the main display surface (004FD3C4): the
// window rectangle (from its left/top) is given the size of E8h x 130h, the surface is restored first (slot 80h) when it was
// marked usable (004FD218) and, when the draw (slot 14h) lost it, locked again (slot 64h with the
// 7Ch-byte descriptor 004FD19C) to set the mark back.
struct Drawer { u8 pad0[8]; u32 hwnd; u8 pad1[0x38 - 0xc]; u32 surface; };
static void Drawer_Draw(P<Drawer> self) {
    Rect box;
    Rect area;
    call_import(0x00477384, P<Rect>(&box), 0u, 0u, 0xe8u, 0x130u);
    call_import(0x0047737c, self->hwnd, P<Rect>(&area));
    area.right = area.left + (box.right - box.left);
    area.bottom = area.top + (box.bottom - box.top);
    u8 was_ok = G<u8>(0x004fd218);
    if (G<u8>(0x004fd218) != 0 && call_iface(G<u32>(0x004fd3c4), 0x80, 0u) == 0) G<u8>(0x004fd218) = 0;
    if (call_iface(self->surface, 0x14, P<Rect>(&box), G<u32>(0x004fd3c4), P<Rect>(&area), 0x1000000u, 0u) != 0)
        call_import(0x00477090, 0x0047f074u);
    if (was_ok != 0 && G<u8>(0x004fd218) == 0) {
        mem_set(0x004fd19cu, 0, 0x7c);
        G<u32>(0x004fd19c) = 0x7c;
        if (call_iface(G<u32>(0x004fd3c4), 0x64, 0u, 0x004fd19cu, 0u, 0u) == 0) G<u8>(0x004fd218) = 1;
    }
}
DECOMP_THISCALL(0x00452b00, Drawer_Draw);

struct StripHdr {  // a strip's header: frame width at +14h
    u8 pad0[0x14];
    u16 frame_w;  // +14h
};
struct Strip {  // a picture strip: its rectangle at +4, header at +14h, surface at +18h
    u32 vt;
    Rect area;  // +4
    P<StripHdr> hdr;  // +14h
    u32 surface;  // +18h
};
struct MainPanel {
    u8 pad0[0x38];
    u32 target;  // +38h
    u8 pad3c[0x130 - 0x3c];
    P<Strip> strip;  // +130h
    u8 pad134[0x14c - 0x134];
    u8 enabled;  // +14Ch
};

// 00452c00: when the flag at +14Ch is set: refreshes the panel (00452b00), then draws frame `frame`
// of the strip at +130h onto the surface at +38h: the source rectangle is the strip's size, moved
// right by frame * the strip header's frame width. Reports a failure to the debugger log
// ("Error drawing tw bitmap"). The drawing result in a named `ok` keeps 0 as immediates:
// with the call in the condition VC5 holds 0 in EBX for the whole function.
static void MainPanel_Draw(P<MainPanel> self, s32 frame) {
    if (self->enabled != false) {
        call_this(0x00452b00, self);
        Rect box;
        box.left = 0;
        box.top = 0;
        box.right = self->strip->area.right - self->strip->area.left;
        box.bottom = self->strip->area.bottom - self->strip->area.top;
        if (frame != 0) call_import(0x00477374, PARAM_ADDR(box, 0), self->strip->hdr->frame_w * frame, 0u);
        bool ok = call_this<bool>(0x0042b050, self->strip->surface, *P<Rect>(&self->strip->area), self->target, box, 0u);
        if (!ok)
            call_import(0x00477090, 0x0047f074u);
    }
}
DECOMP_THISCALL(0x00452c00, MainPanel_Draw);
