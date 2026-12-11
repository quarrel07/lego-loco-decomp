// obj56_00448030: object 56 of the game code, functions 00448030..00448970; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 00448030: is the 16-bit value at +0B0h equal to 8?
static bool Obj_Is8(P<u8> self) { return *P<s16>(self + 0xb0) == 8; }
DECOMP_THISCALL(0x00448030, Obj_Is8);

// 00448040: resets the fields and creates the solid brush 00A8C4D8 (CreateSolidBrush) kept at +18h.
static P<u32> Obj_InitBrush(P<u32> self) {
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
    self[5] = 0x400;
    self[0] = 0;
    *P<u8>(self.a + 4) = 0;
    self[0x1c] = 0;
    self[0x1d] = 0;
    self[0x1e] = 0;
    self[6] = call_import(0x00477070, 0xa8c4d8u);
    return self;
}
DECOMP_THISCALL(0x00448040, Obj_InitBrush);

// 00448080: deletes the brush at +18h, destroys the window at +0 and frees the library at +78h.
static void Obj_ReleaseBrush(P<u32> self) {
    call_import(0x00477048, self[6]);
    u32 w = self[0];
    self[6] = 0;
    if (w != 0) {
        call_import(0x004772a8, w);
        self[0] = 0;
    }
    if (self[0x1e] != 0) {
        call_import(0x004770f8, self[0x1e]);
        self[0x1e] = 0;
    }
}
DECOMP_THISCALL(0x00448080, Obj_ReleaseBrush);

// 004480c0: when the counter 004A9918 is 1: runs 004487f0, and unless the setting
// ScreenSaver/Sound (from the ini 004A9EEC, default 0) is set, plays the sound file
// "<folder>video\music.wav" asynchronously. Returns true.
static bool ScreenSaver_StartSound(P<u8> self) {
    StackBuf path(0x504);
    switch (G<s32>(0x004a9918)) {
    case 1:
        call_this(0x004487f0, self);
        if (call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e2b4u, 0x0047e2c0u, 0u) == 0) {
            call_import(0x00477370, path.a, 0x0047e6a0u, 0x004a99c8u);
            call_import(0x004773b8, path.a, 0u, 9u);
        }
    }
    return true;
}
DECOMP_THISCALL(0x004480c0, ScreenSaver_StartSound);

// 00448120: every 800h steps while active (+8 = 1, counter +14h), sends each
// of the first three trains of the game's group (004A98B8) a random choice
// through 0044d6c0: its +24h value with chance 3 in 8 (rand() / 4095 below 3,
// rand() being 0-32767), else its +26h value.
static void Trains_RandomEvent(P<u8> self) {
    if (*P<u32>(self + 8) != 1) return;
    if ((s32)(*P<u32>(self + 0x14) += 1) < 0x800) return;
    *P<u32>(self + 0x14) = 0;
    P<u32> slot = &G<u32>(0x004a98b8);
    for (int k = 3; k != 0; k--, slot++) {
        if (*slot != 0) {
            switch ((s32)rt_call(0x00466150) / 4095) {
                case 0: case 1: case 2:
                    call_this(0x0044d6c0, *slot, (u16)*P<u16>(*slot + 0x24));
                    break;
                case 3: case 4: case 5: case 6:
                default:
                    call_this(0x0044d6c0, *slot, (u16)*P<u16>(*slot + 0x26));
                    break;
            }
        }
    }
}
DECOMP_THISCALL(0x00448120, Trains_RandomEvent);

// A layout entry of 004481b0 (from 00448390): its name at +0, the next entry at +504h.
struct LayoutEntry {
    u8 name[1];
    u8 pad[0x504 - 1];
    P<LayoutEntry> next;
};

// 004481b0: chooses the screen saver layout name into `out`. With the "Random" setting of
// [ScreenSaver] (00452D60) it takes the saved layouts (00448390), seeds the random generator
// (00466140 with the time), picks the entry number (a random one of the count, or when the count is
// 0 a random one of 2 minus the count, as the original has it), keeps that entry's name, frees the
// list, and prints "ScrSaver_%s"-style text into `out` (wsprintf 0047EE30); else it reads the
// "Layout" key (default "ScrSaver_saver_sav", 80h bytes) and copies it to `out`.
static void Saver_PickLayout(P<u8> self, P<u8> out) {
    StackBuf name(0x80);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(name.a + 1, 0, 0x7f);
    s32 index = 0;
    s32 saved = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e2b4u, 0x0047ee58u, 0u);
    if (saved != index) {
        P<LayoutEntry> list = call_this(0x00448390, self, 1u);
        call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047e2b4u, 0x0047ee3c, 0x0047ee44u, name.a, 0x80u);
        s32 count = 0;
        P<LayoutEntry> walk = list;
        while (walk != 0) {
            count++;
            walk = walk->next;
        }
        rt_call(0x00466140, rt_call(0x00466af0, 0u));
        s32 pick;
        s32 last = count - 1;
        if (last >= 0) {
            if (count == 0) pick = 0;
            else pick = (s32)rt_call(0x00466150) % count;
        } else {
            s32 rest = 2 - count;
            if (rest == 0) pick = last;
            else pick = (s32)rt_call(0x00466150) % rest + count - 1;
        }
        while (list != 0) {
            if (index == pick) str_copy(name.a, P<u8>(&list->name[0]));
            P<LayoutEntry> done = list;
            list = list->next;
            rt_call(0x00465cd0, done);
            index++;
        }
        call_import(0x00477370, out, 0x0047ee30u, name.a);
        return;
    }
    call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047e2b4u, 0x0047ee3cu, 0x0047ee44u, name.a, 0x80u);
    str_copy(out, name.a);
}
DECOMP_THISCALL(0x004481b0, Saver_PickLayout);

// 00448350: sets up the global objects for a new state: flags byte +7 of 004FD3A8, resets 004FD378
// (00422820), 50 into +0Ch of 004FD3A8, 0043d2b0(1) on 004FD3AC, 004616c0(-1) on 004FD398, then 0045b7e0.
static void Globals_Reset() {
    *P<u8>(G<u32>(0x004fd3a8) + 7) = 1;
    call_this(0x00422820, G<u32>(0x004fd378));
    u32 flags = G<u32>(0x004fd3a8);
    *P<u32>(flags + 0xc) = 0x32;
    call_this(0x0043d2b0, G<u32>(0x004fd3ac), 1u);
    call_this(0x004616c0, G<u32>(0x004fd398), 0xffffffffu);
    rt_call(0x0045b7e0);
}
DECOMP_CDECL(0x00448350, Globals_Reset);

// 00448390: lists the files of the save folder (pattern "<folder>SaveGame*.sav", or the screensaver one when
// the flag is set; the folder is 004A99C8) as a chain of 508h-byte nodes (name at +0, next at +504h; "."
// entries are skipped). Returns the last node made (the head of the chain), or 0.
static u32 Saves_List(s8 saver) {
    StackBuf fd(0x118);
    StackBuf path(0x504);
    StackBuf spare(0x504);
    *P<u8>(path.a) = G<u8>(0x004851d0);
    mem_set(path.a + 1, 0, 0x503);
    mem_set(spare.a + 1, 0, 0x503);
    u32 last = 0;
    if (saver != 0) {
        call_import(0x00477370, path.a, 0x0047ee74u, 0x004a99c8u);
    } else {
        call_import(0x00477370, path.a, 0x0047ee60u, 0x004a99c8u);
    }
    u32 h = rt_call(0x00467a20, path.a, fd.a);
    if (h != 0xffffffff) {
        do {
            if (*P<u8>(fd.a + 0x14) != 0x2e) {
                u32 node = rt_call(0x00465ce0, 0x508u);
                *P<u8>(node) = 0;
                *P<u32>(node + 0x504) = 0;
                str_copy(node, fd.a + 0x14);
                *P<u32>(node + 0x504) = last;
                last = node;
            }
        } while (!rt_call(0x00467b50, h, fd.a));
        rt_call(0x00467c70, h);
    }
    return last;
}
DECOMP_STDCALL(0x00448390, Saves_List);

// 004484a0: the screen saver's message filter (object 004A9910). Deactivation (1Ch with
// wParam 0), keys (100h, 104h..106h), clicks (201h/204h/207h) and the third mouse move (200h)
// end the screen saver once (busy flag +4): when the hook +70h says so (bit 0) the confirm hook
// +74h decides; then WM_CLOSE goes to the main window (004AA4A0 +8) and the move count resets.
// WM_SETCURSOR shows the arrow; SC_CLOSE and SC_TASKLIST are swallowed with a debug message.
// The forms it needs: plain pointers in the inline helpers, one shared
// `count = 0` tail in the quit helper, the caller's own busy test in the 100h group and the
// 200h case calling the helper as a statement (its `return 1` shares the 0x20 case's).
struct QuitFilter {
    u32 pad0;
    u8 busy;        // +4
    u8 pad1[0x70 - 5];
    u32 wantsAsk;   // +70h (stdcall, 1 argument)
    u32 confirm;    // +74h (stdcall, the window)
};
static inline bool QuitFilter_ShouldAsk(QuitFilter* self) {
    if (self->wantsAsk != 0) {
        u32 flags = call_stdcall<u32>(self->wantsAsk, 1u) & 1;
        if ((u8)flags == 1) return true;
    }
    return false;
}
static inline u32 QuitFilter_Quit(QuitFilter* self, u32 result) {
    if (self->busy != 0) return result;
    self->busy = 1;
    if (QuitFilter_ShouldAsk(self)) {
        if (call_stdcall<u32>(self->confirm, *P<u32>(G<u32>(0x004aa4a0) + 8)) != 0)
            call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x10u, 0u, 0u);
        else
            self->busy = 0;
    } else {
        self->busy = 1;
        call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x10u, 0u, 0u);
    }
    G<u32>(0x004a9920) = 0;
    return result;
}
static u32 QuitFilter_Filter(QuitFilter* self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    switch (msg) {
    case 0x10:
        return 0;
    case 0x1c:
        if (wparam == 0) {
            if (self->busy != 0) return 2;
            return QuitFilter_Quit(self, 2);
        }
        break;
    case 0x20:
        call_import(0x004772fc, call_import(0x004772e0, 0u, 0x7f00u));
        while ((s32)call_import(0x004772c8, 1u) < 0) {
        }
        return 1;
    case 0x104:
    case 0x105:
    case 0x106:
        return QuitFilter_Quit(self, 3);
    case 0x100:
    case 0x201:
    case 0x204:
    case 0x207:
        if (self->busy != 0) return 3;
        return QuitFilter_Quit(self, 3);
    case 0x200:
        if (self->busy != 0) return 1;
        if (++G<s32>(0x004a9920) > 2) QuitFilter_Quit(self, 1);
        return 1;
    case 0x112:
        switch (wparam & 0xfff0) {
        case 0xf060:
            call_import(0x00477090, 0x0047ee88u);
            return 3;
        case 0xf130:
            call_import(0x00477090, 0x0047eea0u);
            return 3;
        case 0xf140:
            return 2;
        }
        return 2;
    }
    return 0;
}
DECOMP_THISCALL(0x004484a0, QuitFilter_Filter);

struct PasswordApi {  // the screen-saver password library: function slots at +70h, +74h and module at +78h
    u8 pad0[0x70];
    u32 get_status;  // +70h
    u32 verify;  // +74h
    u32 module;  // +78h
};

// 004487f0: loads the password library (the system folder + "\password.cpl", through
// SetErrorMode 8000h) once, taking the names of its status function from the registry
// (00408a30 on 004AA4A0), and looks up the status function (+70h) and "VerifyScreenSavePwd" (+74h).
static void Password_Load(P<PasswordApi> self) {
    StackBuf provider(0x504);
    StackBuf folder(0x504);
    StackBuf status_name(0x400);
    *P<u8>(provider.a) = G<u8>(0x004851d0);
    mem_set(provider.a + 1, 0, 0x503);
    *P<u8>(folder.a) = G<u8>(0x004851d0);
    mem_set(folder.a + 1, 0, 0x503);
    *P<u8>(status_name.a) = G<u8>(0x004851d0);
    mem_set(status_name.a + 1, 0, 0x3ff);
    if (self->module == 0) {
        call_import(0x00477108, folder.a, 0x504u);
        str_cat(folder.a, 0x0047e234u);
        str_cat(folder.a, 0x0047ef18u);
        call_this(0x00408a30, G<u32>(0x004aa4a0), 0x0047eee0u, provider.a, 0x504u, 0x0047ef28u);
        call_this(0x00408a30, G<u32>(0x004aa4a0), 0x0047eee0u, status_name.a, 0x400u, 0x0047eecc);
        u32 old = call_import(0x00477104, 0x8000u);
        self->module = call_import(0x00477100, folder.a);
        call_import(0x00477104, old);
        if (self->module == 0) return;
    }
    if (self->get_status == 0) self->get_status = call_import(0x004770fc, self->module, status_name.a);
    if (self->verify == 0) self->verify = call_import(0x004770fc, self->module, 0x0047eeb8u);
}
DECOMP_THISCALL(0x004487f0, Password_Load);

// 00448970: posts message 405h to the main window (stored at +8 of the object 004AA4A0).
static void PostMainWindowMsg405() {
    call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x405u, 0u, 0u);
}
DECOMP_CDECL(0x00448970, PostMainWindowMsg405);
