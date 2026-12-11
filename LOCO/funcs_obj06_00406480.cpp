// obj06_00406480: object 6 of the game code, functions 00406480..00408a30; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// The window rectangle 00485200 is one RECT global; reading it as Rect fields gives the clamps their lea order.
struct ConfigObj {
    u8 pad0[4];
    u32 desktop;
    u8 pad1[0x11 - 8];
    u8 minVehicle, minBuilding, minMinifig, minFlying;
};

// Rect g_00485200_Rect;
// 00406480: reads the desktop size and the saved window rectangle (clamped to the desktop) and the
// minimum frame rates, and sets the clean-exit flag from the ini (then clears it for this run).
static void Config_Load(P<ConfigObj> self) {
    self->desktop = call_import(0x00477364);
    G<s32>(0x004851d8) = call_import(0x00477338, 0u);
    G<s32>(0x00485214) = call_import(0x00477338, 1u);
    G<s32>(0x004851f8) = G<s32>(0x004851d8) / 2;
    G<s32>(0x004851fc) = G<s32>(0x00485214) / 2;
    call_import(0x00477384, 0x004851e0u, 0u, 0u, G<s32>(0x004851d8), G<s32>(0x00485214));
    G<u8>(0x004851f0) = 0;
    G<u8>(0x00485238) = 0;
    G<u8>(0x00485210) = 0;
    G<Rect>(0x00485200).left = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e1a0u, 0x0047e1b4u, 0x32u);
    G<Rect>(0x00485200).top = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e1a0u, 0x0047e198u, 0x32u);
    G<Rect>(0x00485200).right = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e1a0u, 0x0047e18cu, G<s32>(0x004851d8) - 0x32);
    G<Rect>(0x00485200).bottom = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e1a0u, 0x0047e180u, G<s32>(0x00485214) - 0x32);
    if (G<Rect>(0x00485200).left < 0 || G<Rect>(0x00485200).left > G<s32>(0x004851d8)) G<Rect>(0x00485200).left = 10;
    if (G<Rect>(0x00485200).right - G<Rect>(0x00485200).left > G<s32>(0x004851d8) - 10) G<Rect>(0x00485200).right = G<s32>(0x004851d8) - 10 + G<Rect>(0x00485200).left;
    if (G<Rect>(0x00485200).top < 0 || G<Rect>(0x00485200).top > G<s32>(0x00485214)) G<Rect>(0x00485200).top = 10;
    if (G<Rect>(0x00485200).bottom - G<Rect>(0x00485200).top > G<s32>(0x00485214) - 10) G<Rect>(0x00485200).bottom = G<s32>(0x00485214) - 10 + G<Rect>(0x00485200).top;
    self->minVehicle = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e164u, 0x0047e170u, 0x14u);
    self->minBuilding = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e164u, 0x0047e154u, 0x12u);
    self->minMinifig = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e164u, 0x0047e144u, 0x10u);
    self->minFlying = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e164u, 0x0047e134u, 0xeu);
    G<u8>(0x00485218) = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e120u, 0x0047e128u, 1u);
    call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047e120u, 0x0047e128u, 0u);
}
DECOMP_THISCALL(0x00406480, Config_Load);

// 00406680: checks the display: reads the color planes (GetDeviceCaps 18h; stored 0C result in
// 0048521C) of the window at +4; when they allow it and the system has a mouse (metric 13h) and
// the screen is wide enough (004851D8 at least 800), returns true; otherwise shows the text
// 7Ah (or 7Bh without a mouse) from the table 004855E8 in a message box and returns false.
static bool Display_Check(P<u8> self) {
    StackBuf text(0x100);
    u32 dc = call_import(0x0047732c, *P<u32>(self + 4));
    s32 planes = call_import(0x00477068, dc, 0x18u);
    G<s32>(0x0048521c) = call_import(0x00477068, dc, 0xcu);
    call_import(0x00477330, *P<u32>(self + 4), dc);
    if (planes > -1 || G<s32>(0x0048521c) > 0x10) {
        call_this(0x00447330, 0x004855e8u, 0x7au, text.a, 0x100u);
        call_import(0x00477334, 0u, text.a, 0x0047e1c0u, 0u);
        return false;
    }
    if (call_import(0x00477338, 0x13u) == 0) {
        call_this(0x00447330, 0x004855e8u, 0x7bu, text.a, 0x100u);
        call_import(0x00477334, 0u, text.a, 0x0047e1c0u, 0u);
        return false;
    }
    if (G<s32>(0x004851d8) > 0x500) {
        call_this(0x00447330, 0x004855e8u, 0x7au, text.a, 0x100u);
        call_import(0x00477334, 0u, text.a, 0x0047e1c0u, 0u);
        return false;
    }
    if (G<s32>(0x004851d8) < 800) {
        call_this(0x00447330, 0x004855e8u, 0x7au, text.a, 0x100u);
        call_import(0x00477334, 0u, text.a, 0x0047e1c0u, 0u);
        return false;
    }
    return true;
}
DECOMP_THISCALL(0x00406680, Display_Check);

// 00406790: reads the command line's words (strtok, separators at 0047E204): the first three
// known words (0047E200, 0047E1FC, 0047E1F8) switch on a flag that sets 004A9918 to 1 at the
// end; the theme names Easter, Desert, Halloween, Winter and the one at 0047E1CC set the
// theme number 00485230 to 1..5 (0 when none).
static void CommandLine_Parse(u32 text) {
    bool flag = false;
    G<u32>(0x00485230) = 0;
    u32 word = rt_call(0x004663a0, text, 0x0047e204u);
    while (word != 0) {
        if (rt_call(0x00471480, word, 0x0047e200u) == 0 || rt_call(0x00471480, word, 0x0047e1fcu) == 0 ||
            rt_call(0x00471480, word, 0x0047e1f8u) == 0) {
            flag = true;
        } else if (rt_call(0x00471480, word, 0x0047e1f0u) == 0) {
            G<u32>(0x00485230) = 1;
        } else if (rt_call(0x00471480, word, 0x0047e1e8u) == 0) {
            G<u32>(0x00485230) = 2;
        } else if (rt_call(0x00471480, word, 0x0047e1dcu) == 0) {
            G<u32>(0x00485230) = 3;
        } else if (rt_call(0x00471480, word, 0x0047e1d4u) == 0) {
            G<u32>(0x00485230) = 4;
        } else if (rt_call(0x00471480, word, 0x0047e1ccu) == 0) {
            G<u32>(0x00485230) = 5;
        }
        word = rt_call(0x004663a0, 0u, 0x0047e204u);
    }
    if (flag) G<u32>(0x004a9918) = 1;
}
DECOMP_CDECL(0x00406790, CommandLine_Parse);
// 004068d0: finds the game's folders at start: the install folder is the registry value
// HKEY_LOCAL_MACHINE\<47E238> (read access 20019h), else the current folder (_getcwd),
// which is then stored there (REG_SZ). The settings file "<folder>\<47E228>" is opened as a
// 10Ch-byte object 00452ce0 (kept at 004A9EEC) and its entries 47E220 (to 004A99C8) and
// 47E208 (to 004A97A8, cleared when 004A9918 is 1) of section 47E214 read (00452d80). Both
// folders end in "\"; true when the first one exists (_stat) and is longer than 2 characters.
static bool Config_FindFolders() {
    StackBuf key(4);
    StackBuf size(4);
    StackBuf path(0x500);
    StackBuf data(0x504);
    *P<u32>(size.a) = 0x504;
    s32 err = call_import(0x00477010, 0x80000002u, 0x0047e238u, 0u, 0x20019u, key.a);
    if (err == 0) {
        StackBuf type(4);
        *P<u32>(type.a) = 0;
        u32 r = call_import(0x00477008, *P<u32>(key.a), 0u, 0u, type.a, data.a, size.a);
        call_import(0x0047700c, *P<u32>(key.a));
        if (r == 0) {
            str_copy(path.a, data.a);
            goto found;
        }
    }
    *P<u8>(path.a) = 0;
    rt_call(0x00466950, path.a, 0x100u);
    {
        u32 len = str_len(path.a) + 1;
        s32 err2 = call_import(0x00477004, 0x80000002u, 0x0047e238u, 0u, 0u, 0u, 0xf003fu, 0u, key.a, 0u);
        if (err2 == 0) {
            call_import(0x00477000, *P<u32>(key.a), 0u, 0u, 1u, path.a, len);
            call_import(0x0047700c, *P<u32>(key.a));
        }
    }
found:
    str_cat(path.a, 0x0047e234u);
    str_cat(path.a, 0x0047e228u);
    G<u32>(0x004a9eec) = new_object(0x10c, 0x00452ce0, path.a);
    call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047e214u, 0x0047e220u, 0x0047e224u, 0x004a99c8u, 0x100u);
    call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047e214u, 0x0047e208u, 0x004851d0u, 0x004a97a8u, 0x100u);
    if (G<s32>(0x004a9918) == 1) G<u8>(0x004a97a8) = 0;
    u32 n = str_len(0x004a97a8u);
    if (n == 0 || G<u8>(0x004a97a7 + n) != '\\') str_cat(0x004a97a8u, 0x0047e234u);
    n = str_len(0x004a99c8u);
    if (G<u8>(0x004a99c7 + n) == '\\') {
        G<u8>(0x004a99c7 + n) = 0;
        n--;
    }
    bool ok;
    {
        StackBuf st(0x24);  // the stat buffer in its own block: the type slot is then shared with the new temporary
        ok = rt_call(0x00466590, 0x004a99c8u, st.a) == 0 && n > 2;
    }
    str_cat(0x004a99c8u, 0x0047e234u);
    return ok;
}
DECOMP_CDECL(0x004068d0, Config_FindFolders);

// DROPPED (STAND-IN): a function the original's linker dropped called vsprintf (or
// _vsnprintf) between the first use of _getcwd (004068d0) and the first use of free (00409e70's file).
// Evidence: the C runtime's _flsbuf.obj and output.obj stand in the exe (0046b8f0, 0046ba20) where LINK's list has
// the names of a member loaded after getcwd.obj and before free.obj, ahead of sprintf.obj's own turn; only
// vsprintf.obj and vsnprint.obj list both names, and their one function is dropped with its caller. INFERRED:
// which of the two, the function's place inside that range, and what else it did (a debug print, most likely).
#ifndef __clang__  // context only (VC5): dropped by the linker, only the names it lists count
extern "C" int __cdecl vsprintf(char *, const char *, char *);
void Dropped_00406ba0(const char *format, ...) {
    char text[256];
    vsprintf(text, format, (char *)(&format + 1));
}
#endif

// 00406ba0: starts the game: 00408130(0), seeds rand() with the time, clears the game
// globals at 004FD378-004FD3A4, makes the game's objects (004FD394, 004FD3A8, 004FD3AC,
// 004FD3B0, 004AA4A8, 004FD3B4), reads three numbers of section 47E27C from the settings
// file (00452d60, to 004855C4-004855CC), then sets up the window (00406ed0), screen,
// strings, sounds (00446050), the rest (00406f90, whose error code it returns), the default
// backdrop and the thumbnail palette, the event 47E290 (004A990C) and the 28 ms timer
// (timeBeginPeriod 14, timeSetEvent to 0045c520, 00485438). -1 when a step fails, else 0.
static s32 Game_Start(u32 self) {
    rt_call(0x00408130, 0u);
    rt_call(0x00466140, rt_call(0x00466af0, 0u));
    G<u32>(0x004fd378) = 0;
    G<u32>(0x004fd37c) = 0;
    G<u32>(0x004fd388) = 0;
    G<u32>(0x004fd380) = 0;
    G<u32>(0x004fd384) = 0;
    G<u32>(0x004fd398) = 0;
    G<u32>(0x004fd39c) = 0;
    G<u32>(0x004fd3a0) = 0;
    G<u32>(0x004fd3a4) = 0;
    G<u32>(0x004fd394) = new_object(0x1c, 0x004493a0);
    G<u32>(0x004fd3a8) = new_object(0xb0, 0x00440c60);
    G<u32>(0x004fd3ac) = new_object(0x804, 0x0043d0a0);
    G<u32>(0x004fd3b0) = new_object(0xbe4, 0x00443000);
    G<u32>(0x004aa4a8) = new_object(0x124, 0x00452e10);
    G<u32>(0x004fd3b4) = new_object(0x18, 0x00401620);
    G<u32>(0x004855c4) = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e27cu, 0x0047e284u, 0u);
    G<u32>(0x004855c8) = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e27cu, 0x0047e270u, 0u);
    G<u32>(0x004855cc) = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e27cu, 0x0047e264u, 0u);
    if (!call_this<bool>(0x00406ed0, self)) return -1;
    call_this(0x00454e60, 0x004aad08u, 0u);
    call_this(0x0041f5e0, 0x004a99b0u, 0x0047e29cu);
    bool ok = call_this<bool>(0x00446050, 0x004855e8u);
    if (ok == false) return -1;
    s32 r = call_this(0x00406f90, self);
    if (r != 0) return r;
    call_this(0x00429ef0, 0x004aa818u, 0x004851d0u);
    ok = call_fn<bool>(0x0045c8a0);
    if (ok == false) return -1;
    G<u32>(0x004a990c) = call_import(0x004770d0, 0u, 1u, 0u, 0x0047e290u);
    if (G<u32>(0x004a990c) == 0) return -1;
    u32 err = call_import(0x004773bc, 0xeu);
    if (err == 0)
        G<u32>(0x00485438) = call_import(0x004773b0, 0x1cu, 0xeu, 0x0045c520u, 0u, 1u);
    return 0;
}
DECOMP_THISCALL(0x00406ba0, Game_Start);

// 00406e80: shuts down the main objects: 0043f7b0 on the one at 4FD3AC, flag at +10h of the object at 4AA4A0, 004135b0(1) on the one at 4FD3BC, then 00454fe0 and 0044d870 on two static objects and 00408130(2).
static void Game_ShutdownStep() {
    if (G<u32>(0x004fd3ac) != 0) call_this(0x0043f7b0, G<u32>(0x004fd3ac));
    *P<u8>(G<u32>(0x004aa4a0) + 0x10) = 1;
    if (G<u32>(0x004fd3bc) != 0) call_this(0x004135b0, G<u32>(0x004fd3bc), 1u);
    call_this(0x00454fe0, 0x004aad08u);
    call_this(0x0044d870, 0x004a98b0u);
    rt_call(0x00408130, 2u);
}
DECOMP_CDECL(0x00406e80, Game_ShutdownStep);

struct WindowClass {  // WNDCLASSA
    u32 style;
    u32 wndproc;
    s32 cls_extra;
    s32 wnd_extra;
    u32 instance;
    u32 icon;
    u32 cursor;
    u32 background;
    u32 menu_name;
    u32 class_name;
};
struct MainApp {
    u8 pad0[8];
    u32 hwnd;      // +8
    u32 instance;  // +0Ch
};
// 00406ed0: registers the LEGO LOCO window class (style 0Bh, icon 65h) and creates the main window
// (topmost when 004A9918 is 1; stored at +8, instance at +0Ch); false when creation fails, else
// reads its client rectangle into 485220.
static bool MainApp_CreateWindow(P<MainApp> self) {
    StackBuf wcb(0x28);
    mem_set(wcb.a, 0, 0x28);
    P<WindowClass> wc = wcb.a;
    wc->style = 0xb;
    wc->wndproc = 0x004618c0;
    wc->cls_extra = 0;
    wc->wnd_extra = 0;
    wc->instance = self->instance;
    wc->icon = call_import(0x0047736c, self->instance, 0x65u);
    wc->cursor = 0;
    wc->background = 0;
    wc->menu_name = 0;
    wc->class_name = 0x0047e1c0;
    call_import(0x00477324, wcb.a);
    u32 ex;  // topmost (WS_EX_TOPMOST) when 4A9918 is 1: an if/else assignment loads it first
    if (G<u32>(0x004a9918) == 1) ex = 8; else ex = 0;
    self->hwnd = call_import(0x00477328, ex, 0x0047e1c0u, 0x0047e1c0u, 0x82000000u, 0u, 0u,
                             G<u32>(0x004851d8), G<u32>(0x00485214), 0u, 0u, self->instance, 0u);
    if (self->hwnd == 0) return false;
    call_import(0x00477368, self->hwnd, 0x00485220u);
    return true;
}
DECOMP_THISCALL(0x00406ed0, MainApp_CreateWindow);

struct GameApp {
    u32 f0;
    u32 f4;
    u32 window;  // +8: the main window
    u32 instance;  // +Ch
};

// 00406f90: makes the game's eight main screens (004FD378, 004FD37C, 004FD388, 00485258,
// 004FD384, 004FD380, 004FD38C, 004FD390) and opens each on the main window; when one fails,
// deletes those made so far and returns its error code (-2 to -17), else 0.
static s32 Game_MakeScreens(P<GameApp> self) {
    G<u32>(0x004fd378) = new_object(0x224, 0x004202f0, self->instance, 0x1f8u);
    if (G<u32>(0x004fd378) == 0) {
        return -2;
    }
    if (!call_this<bool>(0x004204d0, G<u32>(0x004fd378), self->window)) {
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        return -3;
    }
    G<u32>(0x004fd37c) = new_object(0x6e0, 0x0042e900, self->instance, 0x1f5u);
    if (G<u32>(0x004fd37c) == 0) {
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        return -4;
    }
    if (!call_this<bool>(0x0042edb0, G<u32>(0x004fd37c), self->window)) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        return -5;
    }
    G<u32>(0x004fd388) = new_object(0x2c4, 0x00430a90, self->instance, 0x1f7u);
    if (G<u32>(0x004fd388) == 0) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        return -6;
    }
    if (!call_this<bool>(0x00402520, G<u32>(0x004fd388), self->window)) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        if (G<u32>(0x004fd388) != 0) call_virtual(G<u32>(0x004fd388), 0, 1u);
        return -7;
    }
    G<u32>(0x00485258) = new_object(0x1d4, 0x00436b20, self->instance, 0x1fcu);
    if (G<u32>(0x00485258) == 0) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        if (G<u32>(0x004fd388) != 0) call_virtual(G<u32>(0x004fd388), 0, 1u);
        return -8;
    }
    if (!call_this<bool>(0x00436c50, G<u32>(0x00485258), self->window)) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        if (G<u32>(0x004fd388) != 0) call_virtual(G<u32>(0x004fd388), 0, 1u);
        if (G<u32>(0x00485258) != 0) call_virtual(G<u32>(0x00485258), 0, 1u);
        return -9;
    }
    G<u32>(0x004fd384) = new_object(0x254, 0x00401f50, self->instance, 0x1fbu);
    if (G<u32>(0x004fd384) == 0) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        if (G<u32>(0x004fd388) != 0) call_virtual(G<u32>(0x004fd388), 0, 1u);
        if (G<u32>(0x00485258) != 0) call_virtual(G<u32>(0x00485258), 0, 1u);
        return -10;
    }
    if (!call_this<bool>(0x00402520, G<u32>(0x004fd384), self->window)) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        if (G<u32>(0x004fd388) != 0) call_virtual(G<u32>(0x004fd388), 0, 1u);
        if (G<u32>(0x00485258) != 0) call_virtual(G<u32>(0x00485258), 0, 1u);
        if (G<u32>(0x004fd384) != 0) call_virtual(G<u32>(0x004fd384), 0, 1u);
        return -11;
    }
    G<u32>(0x004fd380) = new_object(0x740, 0x00415980, self->instance, 0x1fau);
    if (G<u32>(0x004fd380) == 0) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        if (G<u32>(0x004fd388) != 0) call_virtual(G<u32>(0x004fd388), 0, 1u);
        if (G<u32>(0x00485258) != 0) call_virtual(G<u32>(0x00485258), 0, 1u);
        if (G<u32>(0x004fd384) != 0) call_virtual(G<u32>(0x004fd384), 0, 1u);
        return -12;
    }
    if (!call_this<bool>(0x004169e0, G<u32>(0x004fd380), self->window)) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        if (G<u32>(0x004fd388) != 0) call_virtual(G<u32>(0x004fd388), 0, 1u);
        if (G<u32>(0x00485258) != 0) call_virtual(G<u32>(0x00485258), 0, 1u);
        if (G<u32>(0x004fd384) != 0) call_virtual(G<u32>(0x004fd384), 0, 1u);
        if (G<u32>(0x004fd380) != 0) call_virtual(G<u32>(0x004fd380), 0, 1u);
        return -13;
    }
    G<u32>(0x004fd38c) = new_object(0x3078, 0x0044f490, self->instance, 0x1feu);
    if (G<u32>(0x004fd38c) == 0) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        if (G<u32>(0x004fd388) != 0) call_virtual(G<u32>(0x004fd388), 0, 1u);
        if (G<u32>(0x00485258) != 0) call_virtual(G<u32>(0x00485258), 0, 1u);
        if (G<u32>(0x004fd384) != 0) call_virtual(G<u32>(0x004fd384), 0, 1u);
        if (G<u32>(0x004fd380) != 0) call_virtual(G<u32>(0x004fd380), 0, 1u);
        return -14;
    }
    if (!call_this<bool>(0x00450ca0, G<u32>(0x004fd38c), self->window)) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        if (G<u32>(0x004fd388) != 0) call_virtual(G<u32>(0x004fd388), 0, 1u);
        if (G<u32>(0x00485258) != 0) call_virtual(G<u32>(0x00485258), 0, 1u);
        if (G<u32>(0x004fd384) != 0) call_virtual(G<u32>(0x004fd384), 0, 1u);
        if (G<u32>(0x004fd380) != 0) call_virtual(G<u32>(0x004fd380), 0, 1u);
        if (G<u32>(0x004fd38c) != 0) call_virtual(G<u32>(0x004fd38c), 0, 1u);
        return -15;
    }
    G<u32>(0x004fd390) = new_object(0x1184, 0x0040f1c0, self->instance, 0x1fdu);
    if (G<u32>(0x004fd390) == 0) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        if (G<u32>(0x004fd388) != 0) call_virtual(G<u32>(0x004fd388), 0, 1u);
        if (G<u32>(0x00485258) != 0) call_virtual(G<u32>(0x00485258), 0, 1u);
        if (G<u32>(0x004fd384) != 0) call_virtual(G<u32>(0x004fd384), 0, 1u);
        if (G<u32>(0x004fd380) != 0) call_virtual(G<u32>(0x004fd380), 0, 1u);
        if (G<u32>(0x004fd38c) != 0) call_virtual(G<u32>(0x004fd38c), 0, 1u);
        return -16;
    }
    if (!call_this<bool>(0x0040f510, G<u32>(0x004fd390), self->window)) {
        if (G<u32>(0x004fd37c) != 0) call_virtual(G<u32>(0x004fd37c), 0, 1u);
        if (G<u32>(0x004fd378) != 0) call_virtual(G<u32>(0x004fd378), 0, 1u);
        if (G<u32>(0x004fd388) != 0) call_virtual(G<u32>(0x004fd388), 0, 1u);
        if (G<u32>(0x00485258) != 0) call_virtual(G<u32>(0x00485258), 0, 1u);
        if (G<u32>(0x004fd384) != 0) call_virtual(G<u32>(0x004fd384), 0, 1u);
        if (G<u32>(0x004fd380) != 0) call_virtual(G<u32>(0x004fd380), 0, 1u);
        if (G<u32>(0x004fd38c) != 0) call_virtual(G<u32>(0x004fd38c), 0, 1u);
        if (G<u32>(0x004fd390) != 0) call_virtual(G<u32>(0x004fd390), 0, 1u);
        return -17;
    }
    return 0;
}
DECOMP_THISCALL(0x00406f90, Game_MakeScreens);

// `delete p` of an object with a virtual destructor (scalar deleting destructor in vtable slot 0, flag 1). The original's
// deletes are real `delete`s: the flag push is then the compiler's own, not a constant of the function, and the zero
// register ends up in EDI with the Sleep import in ESI (written as call_virtual(.., 0, 1u) the constant 1 is a lifetime
// in every block and the zero register takes ESI). The Mac port has no such class: slot 0 with the flag, skipped for 0.
#ifdef __clang__
#define DELETE_OBJ(p) do { u32 delete_target = (p); if (delete_target != 0) call_virtual(delete_target, 0, 1u); } while (0)
#else
struct DeletedObject {
    virtual ~DeletedObject();
};
#define DELETE_OBJ(p) delete (DeletedObject*)(u32)(p)
#endif

// 004077a0: shutdown: saves the window rectangle and the clean-exit flag to the ini file (004a9eec), waits for
// the worker (004a9ad0) to finish, tears down the global objects (each deleted through its first virtual
// method and cleared), closes the handle and timer, then runs the destructors of the static objects.
static void App_Shutdown() {
    call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047e1a0u, 0x0047e1b4u, G<u32>(0x00485200));
    call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047e1a0u, 0x0047e198u, G<u32>(0x00485204));
    call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047e1a0u, 0x0047e18cu, G<u32>(0x00485208));
    call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047e1a0u, 0x0047e180u, G<u32>(0x0048520c));
    call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047e120u, 0x0047e128u, 1u);
    if (G<u32>(0x004fd398) != 0) {
        call_this(0x004394e0, G<u32>(0x004fd3a4));
        if (G<u32>(0x004fd398) != 0) call_virtual(G<u32>(0x004fd398), 0, 1u);
        G<u32>(0x004fd398) = 0;
    }
    while (call_this<bool>(0x00461710, 0x004a9ad0u)) call_import(0x004770c4, 100u);
    call_this(0x0044d9b0, 0x004a98b0u);
    call_this(0x0044d870, 0x004a98b0u);
    call_this(0x00454fe0, 0x004aad08u);
    if (G<u32>(0x004fd378) != 0) {
        DELETE_OBJ(G<u32>(0x004fd378));
        G<u32>(0x004fd378) = 0;
    }
    if (G<u32>(0x004fd37c) != 0) {
        DELETE_OBJ(G<u32>(0x004fd37c));
        G<u32>(0x004fd37c) = 0;
    }
    if (G<u32>(0x004fd384) != 0) {
        DELETE_OBJ(G<u32>(0x004fd384));
        G<u32>(0x004fd384) = 0;
    }
    if (G<u32>(0x004fd380) != 0) {
        DELETE_OBJ(G<u32>(0x004fd380));
        G<u32>(0x004fd380) = 0;
    }
    if (G<u32>(0x004fd388) != 0) {
        DELETE_OBJ(G<u32>(0x004fd388));
        G<u32>(0x004fd388) = 0;
    }
    if (G<u32>(0x00485258) != 0) {
        DELETE_OBJ(G<u32>(0x00485258));
        G<u32>(0x00485258) = 0;
    }
    if (G<u32>(0x004fd38c) != 0) {
        DELETE_OBJ(G<u32>(0x004fd38c));
        G<u32>(0x004fd38c) = 0;
    }
    if (G<u32>(0x004fd390) != 0) {
        DELETE_OBJ(G<u32>(0x004fd390));
        G<u32>(0x004fd390) = 0;
    }
    if (G<u32>(0x004fd3a4) != 0) {
        DELETE_OBJ(G<u32>(0x004fd3a4));
        G<u32>(0x004fd3a4) = 0;
    }
    if (G<u32>(0x004fd3a8) != 0) {
        DELETE_OBJ(G<u32>(0x004fd3a8));
        G<u32>(0x004fd3a8) = 0;
    }
    if (G<u32>(0x004fd3ac) != 0) {
        DELETE_OBJ(G<u32>(0x004fd3ac));
        G<u32>(0x004fd3ac) = 0;
    }
    if (G<u32>(0x004fd3b0) != 0) {
        DELETE_OBJ(G<u32>(0x004fd3b0));
        G<u32>(0x004fd3b0) = 0;
    }
    if (G<u32>(0x004fd3b4) != 0) {
        DELETE_OBJ(G<u32>(0x004fd3b4));
        G<u32>(0x004fd3b4) = 0;
    }
    if (G<u32>(0x004fd394) != 0) {
        DELETE_OBJ(G<u32>(0x004fd394));
        G<u32>(0x004fd394) = 0;
    }
    if (G<u32>(0x004aa4a8) != 0) {
        DELETE_OBJ(G<u32>(0x004aa4a8));
        G<u32>(0x004aa4a8) = 0;
    }
    if (G<u32>(0x004a9eec) != 0) {
        DELETE_OBJ(G<u32>(0x004a9eec));
        G<u32>(0x004a9eec) = 0;
    }
    if (G<u32>(0x004fd3d4) != 0) {
        DELETE_OBJ(G<u32>(0x004fd3d4));
        G<u32>(0x004fd3d4) = 0;
    }
    if (G<u32>(0x004fd3d8) != 0) {
        DELETE_OBJ(G<u32>(0x004fd3d8));
        G<u32>(0x004fd3d8) = 0;
    }
    if (G<u32>(0x004fd3c8) != 0) {
        call_virtual(G<u32>(0x004fd3c8), 8);
        if (*P<s32>(G<u32>(0x004fd3c8) + 4) == -1 && G<u32>(0x004fd3c8) != 0) call_virtual(G<u32>(0x004fd3c8), 0, 1u);
        G<u32>(0x004fd3c8) = 0;
    }
    call_fn<u32>(0x0042a5f0);
    if (G<u32>(0x004a990c) != 0) {
        call_import(0x004770a0, G<u32>(0x004a990c));
        G<u32>(0x004a990c) = 0;
    }
    call_import(0x004773b4, G<u32>(0x00485438));
    call_import(0x004773ac, 0xeu);
    call_this(0x00454de0, 0x004aad08u);
    call_this(0x0042cdd0, 0x004852a0u);
    call_this(0x00458bb0, 0x004a9ef0u);
    call_this(0x004495b0, 0x004aa5b8u);
    call_this(0x00423a90, 0x004fd220u);
    call_this(0x0041f4e0, 0x004a99b0u);
    call_this(0x0041d310, 0x004a9990u);
    call_this(0x00410700, 0x004854c8u);
    call_this(0x00446340, 0x004855e8u);
    call_fn<u32>(0x00470650);
}
DECOMP_CDECL(0x004077a0, App_Shutdown);

// Rect g_00485220_Rect;
// Rect g_004aad14_Rect;
// BEGIN 00407ae0
// 00407ae0: scrolls the map view vertically by `delta` (second argument): the range is
// (00485220 - 00485228) + 004AAD0C; the position 004AAD24 is clamped to 0..range, moved by delta
// within it, then the view is redrawn (00454fa0, 00455840 with the rectangle 004AAD14..) and, when
// the scroll bar exists (00485238), its range and position are updated.
static void Map_ScrollDown(u32 unused, s32 delta) {
    Rect area = G<Rect>(0x00485220);
    s32 range = (area.left - area.right) + G<s32>(0x004aad0c);
    if (range <= 0) return;
    if (delta > 0) {
        if (G<s32>(0x004aad24) > range) {
            G<s32>(0x004aad24) = range;
            delta = 1;
        }
        if (G<s32>(0x004aad24) <= range) {
            if (G<s32>(0x004aad24) + delta > range) delta = range - G<s32>(0x004aad24);
            G<s32>(0x004aad24) += delta;
        }
    } else {
        if (G<s32>(0x004aad24) < 0) G<s32>(0x004aad24) = 0;
        if (G<s32>(0x004aad24) > 0) {
            if (G<s32>(0x004aad24) + delta < 0) delta = -G<s32>(0x004aad24);
            G<s32>(0x004aad24) += delta;
        }
    }
    call_this(0x00454fa0, 0x004aad08u);
    call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
    if (G<u8>(0x00485238) != 0) {
        call_import(0x00477390, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u, 0u, range, 0u);
        call_import(0x00477320, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u, G<s32>(0x004aad24), 1u);
    }
}
// END 00407ae0
DECOMP_STDCALL(0x00407ae0, Map_ScrollDown);

// BEGIN 00407bf0
// 00407bf0: scrolls the map view horizontally by `delta` (second argument), the twin of 00407ae0:
// the range is (00485224 - 0048522C) + 004AAD10; the position 004AAD28 is clamped to 0..range, moved
// by delta within it, then the view is redrawn (00454fa0, 00455840 with the rectangle 004AAD14..) and,
// when the scroll bar exists (00485238), its range and position are updated.
static void Map_ScrollAcross(u32 self, u32 unused, s32 delta) {
    Rect area = G<Rect>(0x00485220);
    s32 range = (area.top - area.bottom) + G<s32>(0x004aad10);
    if (range <= 0) return;
    if (delta > 0) {
        if (G<s32>(0x004aad28) > range) {
            G<s32>(0x004aad28) = range;
            delta = 1;
        }
        if (G<s32>(0x004aad28) <= range) {
            if (G<s32>(0x004aad28) + delta > range) delta = range - G<s32>(0x004aad28);
            G<s32>(0x004aad28) += delta;
        }
    } else {
        if (G<s32>(0x004aad28) < 0) G<s32>(0x004aad28) = 0;
        if (G<s32>(0x004aad28) > 0) {
            if (G<s32>(0x004aad28) + delta < 0) delta = -G<s32>(0x004aad28);
            G<s32>(0x004aad28) += delta;
        }
    }
    call_this(0x00454fa0, 0x004aad08u);
    call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
    if (G<u8>(0x00485238) != 0) {
        call_import(0x00477390, *P<u32>(G<u32>(0x004aa4a0) + 8), 1u, 0u, range, 0u);
        call_import(0x00477320, *P<u32>(G<u32>(0x004aa4a0) + 8), 1u, G<s32>(0x004aad28), 1u);
    }
}
// END 00407bf0
DECOMP_THISCALL(0x00407bf0, Map_ScrollAcross);

// 00407d00: calls 00407d20 with 0 or 1 by the flag at 485210.
static void Game_ApplyFlag() {
    if (G<u8>(0x00485210) == 0) rt_call(0x00407d20, 0u);
    else rt_call(0x00407d20, 1u);
}
DECOMP_CDECL(0x00407d00, Game_ApplyFlag);
// 00407d20 MainWnd_SetFullScreen, matched with no
// stand-in. The forms it needs: the zero as a plain `u32 after = 0;` (const 0 takes
// EBX, used often enough to pay for a register, and `after` joins it), the client rectangle 00485220 read through P<Rect> in the centering sums
// (operand order), the shrunk arm as dx/dy then left = x, top = y, right += dx, bottom += dy, a plain
// `!= 1` flags test, and both SetWindowPos calls through call_import.
// The loader's progress state (004851F4): 1 when done, 0Ah when cancelled.
static inline bool LoadStateIs(s32 state) { return G<s32>(0x004851f4) == state; }

// Rect g_004aad14_Rect;
// 00407d20: switches the main window between windowed (0) and full screen (1): plays the switch
// sound, sets the window style, size and scroll bars (windowed: the saved rectangle 00485200,
// shrunk to the picture 004AAD0C x 004AAD10 when larger; full screen only when the display is not
// smaller than the picture), then refreshes the client rectangle 00485220 and centers the picture.
static void MainWnd_SetFullScreen(bool full) {
    u32 after = 0;
    StackBuf r(0x10);
    call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
    call_this(0x00456150, 0x004aad08u, (u8)1);
    call_import(0x00477310, *P<u32>(G<u32>(0x004aa4a0) + 8), -0x10);
    if (!full) {
        call_this(0x00447930, 0x004855e8u, 0x5465u);
        G<u8>(0x00485210) = 1;
        G<u8>(0x00485238) = 1;
        call_import(0x00477314, *P<u32>(G<u32>(0x004aa4a0) + 8), -0x10, 0x92ff0000u);
        G<s32>(0x004aad24) = after;
        G<s32>(0x004aad28) = after;
        P<Rect>(r.a)->left = G<s32>(0x00485200);
        P<Rect>(r.a)->top = G<s32>(0x00485204);
        P<Rect>(r.a)->right = G<s32>(0x00485208);
        P<Rect>(r.a)->bottom = G<s32>(0x0048520c);
        call_import(0x00477344, *P<u32>(G<u32>(0x004aa4a0) + 8), after, G<s32>(0x00485200), G<s32>(0x00485204),
                    G<s32>(0x00485208) - G<s32>(0x00485200), G<s32>(0x0048520c) - G<s32>(0x00485204), 0x14u);
        call_import(0x00477318, *P<u32>(G<u32>(0x004aa4a0) + 8), 3u, 1u);
        call_import(0x00477368, *P<u32>(G<u32>(0x004aa4a0) + 8), r.a);
        bool shrunk = false;
        if (P<Rect>(r.a)->right - P<Rect>(r.a)->left > G<s32>(0x004aad0c)) {
            P<Rect>(r.a)->right = P<Rect>(r.a)->left + G<s32>(0x004aad0c);
            shrunk = true;
        }
        if (P<Rect>(r.a)->bottom - P<Rect>(r.a)->top > G<s32>(0x004aad10)) {
            P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + G<s32>(0x004aad10);
            shrunk = true;
        }
        if (shrunk) {
            call_import(0x0047731c, r.a, call_import(0x00477310, *P<u32>(G<u32>(0x004aa4a0) + 8), -0x10), 0u);
            P<Rect>(r.a)->bottom += call_import(0x00477338, 3u);
            P<Rect>(r.a)->right += call_import(0x00477338, 2u);
            s32 dx = G<s32>(0x00485200) - P<Rect>(r.a)->left;
            s32 dy = G<s32>(0x00485204) - P<Rect>(r.a)->top;
            P<Rect>(r.a)->left = G<s32>(0x00485200);
            P<Rect>(r.a)->top = G<s32>(0x00485204);
            P<Rect>(r.a)->right += dx;
            P<Rect>(r.a)->bottom += dy;
            call_import(0x00477344, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u, P<Rect>(r.a)->left, P<Rect>(r.a)->top,
                        P<Rect>(r.a)->right - P<Rect>(r.a)->left, P<Rect>(r.a)->bottom - P<Rect>(r.a)->top, 0x14u);
            call_import(0x00477318, *P<u32>(G<u32>(0x004aa4a0) + 8), 3u, 1u);
            G<s32>(0x00485200) = P<Rect>(r.a)->left;
            G<s32>(0x00485204) = P<Rect>(r.a)->top;
            G<s32>(0x00485208) = P<Rect>(r.a)->right;
            G<s32>(0x0048520c) = P<Rect>(r.a)->bottom;
        }
    } else {
        if (G<s32>(0x004aad0c) < G<s32>(0x004851d8)) return;
        if (!LoadStateIs(10)) call_this(0x00447930, 0x004855e8u, 0x5467u);
        G<s32>(0x004aad24) = after;
        G<s32>(0x004aad28) = after;
        G<u8>(0x00485210) = 0;
        u32 style = 0x93000000;
        if (G<s32>(0x004aad0c) > G<s32>(0x004851d8)) {
            if (G<u32>(0x004a9918) == 1) {
                G<u8>(0x00485238) = 0;
                call_import(0x00477318, *P<u32>(G<u32>(0x004aa4a0) + 8), 3u, after);
            } else {
                G<u8>(0x00485238) = 1;
                style = 0x93300000;
                call_import(0x00477318, *P<u32>(G<u32>(0x004aa4a0) + 8), 3u, 1u);
            }
        } else {
            call_import(0x00477318, *P<u32>(G<u32>(0x004aa4a0) + 8), 3u, after);
            G<u8>(0x00485238) = 0;
        }
        call_import(0x00477314, *P<u32>(G<u32>(0x004aa4a0) + 8), -0x10, style);
        call_import(0x00477384, r.a, after, after, G<s32>(0x004851d8), G<s32>(0x00485214));
        call_import(0x0047731c, r.a, call_import(0x00477310, *P<u32>(G<u32>(0x004aa4a0) + 8), -0x10), after);
        u32 flags = 0x10;
        if (G<u32>(0x004a9918) != 1) flags = 0x14;
        else after = 0xffffffff;
        call_import(0x00477344, *P<u32>(G<u32>(0x004aa4a0) + 8), after, P<Rect>(r.a)->left, P<Rect>(r.a)->top,
                    P<Rect>(r.a)->right - P<Rect>(r.a)->left, P<Rect>(r.a)->bottom - P<Rect>(r.a)->top, flags);
    }
    call_import(0x00477368, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x00485220u);
    call_this(0x00454fa0, 0x004aad08u);
    if (G<u8>(0x00485238) == 0 && G<s32>(0x004aad0c) > G<s32>(0x004851d8) && G<u32>(0x004a9918) == 1) {
        G<s32>(0x004aad24) = (G<s32>(0x004aad0c) + P<Rect>(0x00485220)->left - P<Rect>(0x00485220)->right) / 2;
        G<s32>(0x004aad28) = (P<Rect>(0x00485220)->top + G<s32>(0x004aad10) - P<Rect>(0x00485220)->bottom) / 2;
    }
    call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
}
DECOMP_CDECL(0x00407d20, MainWnd_SetFullScreen);

static const u32 PostMessageA = 0x00477340;  // import table slot

// 00408130: switches the game to screen `screen` (mode at 004851F4) when it differs: 1 enters the
// main view, 2 and 5..7, 9 open their screen (closing the open windows first), 3 leaves the old one,
// 4 resets the shared state, 8 tells the board the old mode, 10 frees the pending items and quits.
// `old` is read before the test and the test reads the global again: VC5 then loads it into ECX for
// the compare and copies it to ESI for `old`, as the original.
static void Screen_Switch(u32 screen) {
    u32 old = G<u32>(0x004851f4);
    if (G<u32>(0x004851f4) != screen) {
    G<u32>(0x004851f4) = screen;
    switch (screen) {
    case 1:
        rt_call(0x00408350, old);
        return;
    case 2:
        call_this(0x00411dc0, 0x004854c8u, (u8)0, (u8)1, (u8)0);
        call_virtual(G<u32>(0x004fd378), 8);
        return;
    case 3:
        rt_call(0x004086f0, old);
        return;
    case 4:
        call_this(0x004113a0, 0x004854c8u, 0u);
        call_this(0x00434800, 0x00485448u, 0u);
        call_this(0x00423f80, 0x004fd220u, 0u);
        call_this(0x0044dbd0, 0x004a98b0u, (u8)0);
        G<u8>(0x004fd199) = 0;
        return;
    case 5:
        if (G<u32>(0x004fd3bc) != 0) call_this(0x004135b0, G<u32>(0x004fd3bc), (u8)1);
        call_this(0x00411dc0, 0x004854c8u, (u8)0, (u8)0, (u8)0);
        call_virtual(G<u32>(0x004fd37c), 8);
        return;
    case 6:
        if (G<u32>(0x004fd3bc) != 0) call_this(0x004135b0, G<u32>(0x004fd3bc), (u8)1);
        call_this(0x00411dc0, 0x004854c8u, (u8)0, (u8)0, (u8)0);
        call_virtual(G<u32>(0x004fd384), 8);
        return;
    case 7:
        if (G<u32>(0x004fd3bc) != 0) call_this(0x004135b0, G<u32>(0x004fd3bc), (u8)1);
        call_this(0x00411dc0, 0x004854c8u, (u8)0, (u8)0, (u8)0);
        call_this(0x00416b80, G<u32>(0x004fd380), 0u);
        return;
    case 8:
        *P<u32>(G<u32>(0x004fd38c) + 0x3074) = old;
        return;
    case 9:
        if (G<u32>(0x004fd3bc) != 0) call_this(0x004135b0, G<u32>(0x004fd3bc), (u8)1);
        if (old == 4) call_this(0x0043d350, G<u32>(0x004fd3ac), 0u);
        call_this(0x00411dc0, 0x004854c8u, (u8)0, (u8)0, (u8)0);
        call_virtual(G<u32>(0x004fd388), 8);
        return;
    case 10: {
        u32 item = PARAM_ADDR(screen, 0);
        *P<u32>(item) = 0;
        if (G<u32>(0x004fd3bc) != 0) {
            call_this(0x004131c0, G<u32>(0x004fd3bc), 0x5026u, item);
            while (*P<u32>(item) != 0) {
                if (call_this<bool>(0x0040eeb0, *P<u32>(item))) break;
            }
            {
                if (*P<u32>(item) != 0) {
                    call_this(0x0040eca0, *P<u32>(item));
                    *P<u32>(item) = 0;
                }
            }
        }
        if (G<u32>(0x00485440) != 0) call_iface(G<u32>(0x00485440), 0x50, *P<u32>(G<u32>(0x004aa4a0) + 8), 8u);
        call_import(PostMessageA, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x10u, 0u, 0u);
    }
    }
    }
}
DECOMP_CDECL(0x00408130, Screen_Switch);

// 00408350: leaves the current screen for the main view: the 150 ms timer 47h, then either (first
// time, +10h of the app clear) builds every panel with progress steps (0045e1e0, 004085e0) and
// starts the loader 0045DE40, or saves the current layout (the named one from 004481b0, or
// "Layouts\\<name>" of the board's layout, or "_curr") and resets the panels, sound off,
// screen 3 (00408130).
static void Game_EnterMainView(u32) {
    StackBuf layout(0x105);
    *P<u8>(layout.a) = G<u8>(0x004851d0);
    mem_set(layout.a + 1, 0, 0x104);
    StackBuf name(0x105);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(name.a + 1, 0, 0x104);
    G<u32>(0x004a97a4) = call_import(0x00477300, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x47u, 0x96u, 0u);
    if (G<u32>(0x004fd3bc) != 0) call_this(0x004135b0, G<u32>(0x004fd3bc), (u8)1);
    if (*P<u8>(G<u32>(0x004aa4a0) + 0x10) == 0) {
        call_virtual(G<u32>(0x004fd378), 4);
        call_this(0x00411dc0, 0x004854c8u, (u8)0, (u8)1, (u8)0);
        rt_call(0x0045e090);
        call_import(0x00477304, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u);
        call_this(0x004085e0, G<u32>(0x004aa4a0), (u8)1);
        if (G<u32>(0x004a9918) != 1) {
            call_this(0x0042fdf0, G<u32>(0x004fd37c));
            rt_call(0x0045e1e0, 0u);
            call_this(0x004085e0, G<u32>(0x004aa4a0), (u8)1);
            call_this(0x00416460, G<u32>(0x004fd380));
            rt_call(0x0045e1e0, 0u);
            call_this(0x004085e0, G<u32>(0x004aa4a0), (u8)1);
            call_this(0x00404720, G<u32>(0x004fd384));
            rt_call(0x0045e1e0, 0u);
            call_this(0x004085e0, G<u32>(0x004aa4a0), (u8)1);
            if (*P<u32>(G<u32>(0x004fd3ac) + 0x7c4) == 2) {
                call_this(0x00430c20, G<u32>(0x004fd388));
                rt_call(0x0045e1e0, 0u);
                call_this(0x004085e0, G<u32>(0x004aa4a0), (u8)1);
            }
        }
        call_this(0x00461790, 0x004a9ad0u, 0x0045de40u, 0u);
        call_import(0x00477308, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u, 0u);
        call_import(0x0047730c, *P<u32>(G<u32>(0x004aa4a0) + 8));
        return;
    }
    if (G<u32>(0x004a9918) == 1) {
        call_this(0x004481b0, 0x004a9910u, name.a);
        if (!call_this<u8>(0x0041d320, 0x004a9990u, name.a) && G<u8>(0x00485218) != 0)
            call_this(0x0041d320, 0x004a9990u, 0x0047e2a0u);
    } else if (*P<u32>(G<u32>(0x004fd3ac) + 0x7c4) == 2) {
        u32 board_layout = call_this(0x0043d210, G<u32>(0x004fd3ac));
        if (board_layout != 0) {
            call_import(0x00477370, layout.a, 0x0047e2a8u, board_layout + 0x12);
            call_this(0x0041d320, 0x004a9990u, layout.a);
        }
    } else if (G<u8>(0x00485218) != 0) {
        call_this(0x0041d320, 0x004a9990u, 0x0047e2a0u);
    }
    call_virtual(G<u32>(0x004fd378), 4);
    call_this(0x0042fdf0, G<u32>(0x004fd37c));
    call_this(0x00416460, G<u32>(0x004fd380));
    call_this(0x00404720, G<u32>(0x004fd384));
    if (*P<u32>(G<u32>(0x004fd3ac) + 0x7c4) == 2) call_this(0x00430c20, G<u32>(0x004fd388));
    call_import(0x004773b8, 0u, 0u, 0u);
    rt_call(0x00408130, 3u);
}
DECOMP_CDECL(0x00408350, Game_EnterMainView);

// 004085e0: empties the mouse part of the message queue: looks at the next message without
// removing it and, for mouse move (200h) and cursor set (20h) dispatches it (or, with `hold`,
// drops it / hides the cursor), for button down/up messages (201h, 202h, 204h, 205h) drops
// it; stops at any other message or when the queue is empty.
static void Msg_DrainMouse(s8 hold) {
    StackBuf msg(0x1c);
    s32 got = call_import(0x004772f4, msg.a, 0u, 0u, 0u, 0u);
    do {
        if (got <= 0) return;
        bool stop = false;
        switch (*P<u32>(msg.a + 4)) {
        case 0x20:
            if (hold != 0) {
                call_import(0x004772fc, 0u);
            } else {
                call_import(0x004772f4, msg.a, 0u, 0u, 0u, 1u);
                call_import(0x004772f8, msg.a);
                call_import(0x00477394, msg.a);
            }
            break;
        case 0x200:
            if (hold != 0) {
                call_import(0x004772f4, msg.a, 0u, 0u, 0u, 1u);
            } else {
                call_import(0x004772f4, msg.a, 0u, 0u, 0u, 1u);
                call_import(0x004772f8, msg.a);
                call_import(0x00477394, msg.a);
            }
            break;
        case 0x201:
        case 0x202:
        case 0x204:
        case 0x205:
            call_import(0x004772f4, msg.a, 0u, 0u, 0u, 1u);
            break;
        case 0x203:
        default:
            stop = true;
        }
        if (stop) return;
        got = call_import(0x004772f4, msg.a, 0u, 0u, 0u, 0u);
    } while (true);
}
DECOMP_STDCALL(0x004085e0, Msg_DrainMouse);

static const u32 KillTimer = 0x004772f0;

// Rect g_004aad14_Rect;
// 004086f0: leaves the current screen (`screen` 1..9): 1 stops the play (timer, sound, screen saver), 1 and 4
// post message 406h and reset the game view; 2 only asks for mode 2 (4851F4h); 5..7 and 9 close the open
// windows. Then resets the shared state (00434800, 00423f80, 0044dbd0, 00461790) and the pending request.
static void Screen_Leave(u32 screen) {
    StackBuf unused(0x80);
    mem_set(unused.a + 1, 0, 0x7f);
    switch (screen) {
    case 2:
        G<u32>(0x004851f4) = 2;
        return;
    case 5:
    case 6:
    case 7:
        call_virtual(G<u32>(0x004fd37c), 4);
        call_virtual(G<u32>(0x004fd384), 4);
        call_virtual(G<u32>(0x004fd380), 4);
        if (G<u32>(0x004fd3bc) != 0) call_this(0x004135b0, G<u32>(0x004fd3bc), (u8)0);
        call_this(0x00411dc0, 0x004854c8u, (u8)1, (u8)1, (u8)0);
        call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
        break;
    case 9:
        call_virtual(G<u32>(0x004fd388), 4);
        if (G<u32>(0x004fd3bc) != 0) call_this(0x004135b0, G<u32>(0x004fd3bc), (u8)0);
        call_this(0x00411dc0, 0x004854c8u, (u8)1, (u8)1, (u8)0);
        call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
        break;
    case 1:
        if (G<s32>(0x004aad0c) < G<s32>(0x004851d8)) rt_call(0x00407d20, 0u);
        else rt_call(0x00407d20, 1u);
        call_import(KillTimer, *P<u32>(G<u32>(0x004aa4a0) + 8), G<u32>(0x004a97a4));
        G<u32>(0x004a97a4) = 0;
        call_this(0x0043d350, G<u32>(0x004fd3ac), 0u);
        call_import(PostMessageA, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x406u, G<u32>(0x004a99b4), 0u);
        if (G<u32>(0x004a9918) == 1 && G<u32>(0x004fd3bc) != 0) {
            if (call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e2b4u, 0x0047e2c0u, 0u) != 0) call_this(0x00413530, G<u32>(0x004fd3bc), (u8)1);
            else call_this(0x00413530, G<u32>(0x004fd3bc), (u8)0);
        }
        call_this(0x00457320, 0x004aad08u);
        call_this(0x0044f560, G<u32>(0x004fd38c), 5u, 0u);
    case 4:
        call_import(PostMessageA, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x406u, G<u32>(0x004a99b4), 0u);
        call_this(0x0043d350, G<u32>(0x004fd3ac), 0u);
        call_this(0x00411dc0, 0x004854c8u, (u8)1, (u8)1, (u8)0);
        call_this(0x00420000, 0x004a99b0u);
        if (G<u8>(0x004fd199) != 0) {
            call_this(0x00457320, 0x004aad08u);
            call_this(0x00434690, 0x00485448u);
        }
        break;
    }
    call_this(0x00434800, 0x00485448u, 1u);
    call_this(0x00423f80, 0x004fd220u, 1u);
    call_this(0x0044dbd0, 0x004a98b0u, (u8)1);
    call_this(0x00461790, 0x004a9ad0u, 0x0042cc60u, 0u);
    if (G<u32>(0x00485234) != 0) {
        G<u32>(0x00485234) = 0;
        G<u8>(0x004aa7dc) = 0;
        G<u32>(0x00485550) = 0xffffffff;
    }
    call_this(0x00411760, 0x004854c8u);
    if (G<u32>(0x004fd3bc) != 0) call_this(0x004135b0, G<u32>(0x004fd3bc), (u8)0);
}
DECOMP_CDECL(0x004086f0, Screen_Leave);

// 0046c480: C runtime va_arg: advances the argument pointer by 4 and returns
// the 32-bit argument it stepped over.

// 004661a0: does nothing (an empty C runtime hook; EAX untouched).

// 004089d0: switches the global mode (00485234). Mode 0 clears the flag at
// 004AA7DC; modes 1 and 2 set it and the flag at 004FD199; modes 0 and 1 also
// reset 00485550 to -1. Returns nothing; EAX is left as the original's
// arithmetic leaves it: the mode when unchanged, 0 for mode 0, 1 for modes 1 and 2, else mode - 2.
static void SetGameMode(u32 mode) {
    if (G<u32>(0x00485234) != mode) {
        G<u32>(0x00485234) = mode;
        switch (mode) {
            case 0:
                G<u8>(0x004aa7dc) = 0;
                G<u32>(0x00485550) = 0xffffffffu;
                leave_eax(0);
                return;
            case 1:
                G<u32>(0x00485550) = 0xffffffffu;
                G<u8>(0x004fd199) = 1;
                G<u8>(0x004aa7dc) = 1;
                leave_eax(1);
                return;
            case 2:
                G<u8>(0x004fd199) = 1;
                G<u8>(0x004aa7dc) = 1;
                leave_eax(1);
                return;
        }
        leave_eax(mode - 2);
        return;
    }
    leave_eax(mode);
}
DECOMP_CDECL(0x004089d0, SetGameMode);

// 00408a30: reads a string value (name) of a key under HKEY_LOCAL_MACHINE (0x80000002) into buf of size bytes; clears buf[0] when the value is missing; true on success.
static bool Reg_ReadValue(u32 key, P<u8> buf, u32 size, u32 name) {
    u32 keyp = PARAM_ADDR(key, 0);
    u32 sizep = PARAM_ADDR(size, 8);
    StackBuf loc(4);
    u32 r = call_import(0x00477010, 0x80000002u, key, 0u, 0x20019u, keyp);
    if (r == 0) {
        *P<u32>(loc.a) = r;
        u32 q = call_import(0x00477008, key, name, 0u, loc.a, buf, sizep);
        *P<u32>(loc.a) = call_import(0x0047700c, key);
        if (q == 0) return true;
        *buf = 0;
    }
    return false;
}
DECOMP_STDCALL(0x00408a30, Reg_ReadValue);
