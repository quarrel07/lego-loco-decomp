// obj85_004618c0: object 85 of the game code, functions 004618c0..00463670; where it starts: likely (config/files.tsv)
#include "decomp/decomp.h"
// DECOMP_LATE_DECLS: STAND-IN (they change the name count before each function), the tool's declarations for names only later functions use go in front of their first user, not of the file (004618c0)
// DECOMP_SYMBOLS 377: STAND-IN, register choices of 004618c0 with the game calls named (the names and functions before it set them)

static const u32 DefWindowProcA = 0x00477358;
static const u32 PostMessageA = 0x00477340;
static const u32 AdjustWindowRect = 0x0047731c;
static const u32 GetWindowLongA = 0x00477310;
static const u32 GetSystemMetrics = 0x00477338;
static const u32 OffsetRect = 0x00477374;

// Rect g_00485200_Rect;
// Rect g_00485220_Rect;
// Rect g_004aad14_Rect;

struct MapView {
    u32 pad0;
    s32 width;   // +4
    s32 height;  // +8
    Rect view;   // +0Ch
    s32 scrollX; // +1Ch
    s32 scrollY; // +20h
};
static inline bool ModeIs(u32 mode) { return G<u32>(0x004851f4) == mode; }

// 004618c0 part: WM_SIZING.
static inline void MainWindow_Sizing(u32 lparam, Rect& r) {
    P<Rect> rc = P<Rect>(lparam);
    s32 cx = call_import(GetSystemMetrics, 2u);
    s32 cy = call_import(GetSystemMetrics, 3u);
    s32 bottom; // STAND-IN: declared here for its sort key (see the top of the file)
    if (P<Rect>(lparam)->right - P<Rect>(lparam)->left > G<struct MapView>(0x004aad08).width) {
        r.left = 0;
        r.right = G<struct MapView>(0x004aad08).width;
        r.top = 0;
        r.bottom = P<Rect>(lparam)->bottom - P<Rect>(lparam)->top;
        call_import(AdjustWindowRect, P<Rect>(&r), call_import(GetWindowLongA, *P<u32>(G<u32>(0x004aa4a0) + 8), -16), 0u);
        r.right += cx;
        if (r.right - r.left < P<Rect>(lparam)->right - P<Rect>(lparam)->left) P<Rect>(lparam)->right = r.right - r.left + rc->left;
        G<Rect>(0x00485200) = *rc;
    }
    r.right = 0x80;
    r.left = 0;
    r.top = 0;
    r.bottom = rc->bottom - rc->top;
    call_import(AdjustWindowRect, P<Rect>(&r), call_import(GetWindowLongA, *P<u32>(G<u32>(0x004aa4a0) + 8), -16), 0u);
    r.right += cx;
    if (r.right - r.left > rc->right - rc->left) {
        P<Rect>(lparam)->right = r.right - r.left + rc->left;
        G<Rect>(0x00485200) = *rc;
    }
    if (P<Rect>(lparam)->bottom - P<Rect>(lparam)->top > G<struct MapView>(0x004aad08).height) {
        r.left = 0;
        r.bottom = G<struct MapView>(0x004aad08).height;
        r.top = 0;
        r.right = rc->right - rc->left;
        call_import(AdjustWindowRect, P<Rect>(&r), call_import(GetWindowLongA, *P<u32>(G<u32>(0x004aa4a0) + 8), -16), 0u);
        s32 sum = r.bottom + cy;
        if (sum - r.top < rc->bottom - rc->top) rc->bottom = sum - r.top + rc->top;
        G<Rect>(0x00485200) = *rc;
    }
    r.left = 0;
    r.right = rc->right - rc->left;
    r.top = 0;
    r.bottom = 0x80;
    call_import(AdjustWindowRect, P<Rect>(&r), call_import(GetWindowLongA, *P<u32>(G<u32>(0x004aa4a0) + 8), -16), 0u);
    r.bottom += cy;
    if (r.bottom - r.top > rc->bottom - rc->top) {
        rc->bottom = r.bottom - r.top + rc->top;
        G<Rect>(0x00485200) = *rc;
    }
    {
    // DECOMP_SYMBOLS 133: STAND-IN, sets the sort keys of this block's locals (see the top of the file)
    s32 right = rc->right;
    s32 left = rc->left;
    s32 w = G<struct MapView>(0x004aad08).width;
    s32 sx = G<s32>(0x004aad24);
    if (rc->right - rc->left > G<struct MapView>(0x004aad08).width - G<s32>(0x004aad24))
        call_this(0x00407ae0, G<u32>(0x004aa4a0), 0u, w - sx - (right - left));
    else
        call_this(0x00407ae0, G<u32>(0x004aa4a0), 0u, 0);
    }
    {
    bottom = rc->bottom;
    s32 top = rc->top;
    s32 h = G<s32>(0x004aad10);
    s32 sy = G<s32>(0x004aad28);
    if (rc->bottom - rc->top > G<s32>(0x004aad10) - G<s32>(0x004aad28))
        call_this(0x00407bf0, G<u32>(0x004aa4a0), 0u, h - sy - (bottom - top));
    else
        call_this(0x00407bf0, G<u32>(0x004aa4a0), 0u, 0);
    }
    r = G<Rect>(0x00485200);
    r.top = rc->top;
    r.bottom = G<Rect>(0x00485200).top;
    call_import(OffsetRect, P<Rect>(&r), G<s32>(0x004aad24), G<s32>(0x004aad28));
    if (r.top < r.bottom) call_this(0x00455840, 0x004aad08u, r);
    r = G<Rect>(0x00485200);
    r.left = rc->left;
    r.right = G<Rect>(0x00485200).left;
    call_import(OffsetRect, P<Rect>(&r), G<struct MapView>(0x004aad08).scrollX, G<struct MapView>(0x004aad08).scrollY);
    if (r.left < r.right) call_this(0x00455840, 0x004aad08u, r);
    r = G<Rect>(0x00485200);
    r.right = P<Rect>(lparam)->right;
    r.left = G<Rect>(0x00485200).right;
    call_import(OffsetRect, P<Rect>(&r), G<struct MapView>(0x004aad08).scrollX, G<s32>(0x004aad28));
    if (r.left < r.right) call_this(0x00455840, 0x004aad08u, r);
    r = G<Rect>(0x00485200);
    r.bottom = rc->bottom;
    r.top = G<Rect>(0x00485200).bottom;
    call_import(OffsetRect, P<Rect>(&r), G<s32>(0x004aad24), G<s32>(0x004aad28));
    if (r.top < r.bottom) call_this(0x00455840, 0x004aad08u, r);
    call_import(0x0047737c, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x00485200u);
    call_import(0x00477368, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x00485220u);
    call_this(0x00454fa0, 0x004aad08u);
    call_this(0x00456150, 0x004aad08u, (u8)1);
    if (*P<u8>(G<u32>(0x00485258) + 0x1bc) != 0) call_this(0x00436d60, G<u32>(0x00485258));
}

// 004618c0: the main window's procedure. Messages for other windows and those the 4A9910 handler
// (004484a0) takes go their own way; 7Eh (display change) to another mode shows message 14Bh and quits.
// In modes 0-2 (front end) a few messages are handled or swallowed; in the other modes the game reacts
// to painting, sizing (214h keeps the window inside the map, 0x80 at least, and redraws the uncovered
// strips), scrolling, keys, mouse buttons, and the game's own messages 401h-408h.
static u32 MainWindow_Proc(u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    StackBuf text(0x100);
    *P<u8>(text.a) = G<u8>(0x004851d0);
    mem_set(text.a + 1, 0, 0xff);
    if (hwnd != *P<u32>(G<u32>(0x004aa4a0) + 8)) return call_import(DefWindowProcA, hwnd, msg, wparam, lparam);
    switch (G<u32>(0x004a9918)) {
    case 1:
        switch (call_this<s32>(0x004484a0, 0x004a9910u, hwnd, msg, wparam, lparam)) {
        case 0:
            break;
        case 2:
            return 0;
        case 3:
            return 1;
        default:
            return call_import(DefWindowProcA, hwnd, msg, wparam, lparam);
        }
        break;
    }
    if (msg == 0x7e) {
        if (G<u8>(0x004ff138) != 0) return 0;
        u32 width = lparam & 0xffff;
        u32 height = lparam >> 16;
        if (width == G<u32>(0x004851d8) && height == G<u32>(0x00485214) && wparam == G<u32>(0x0048521c)) return 0;
        call_import(0x0047735c, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u);
        call_this(0x00447330, 0x004855e8u, 0x14bu, text.a, 0x100u);
        G<u8>(0x004ff138) = 1;
        call_import(0x00477334, 0u, text.a, 0x0047e1c0u, 0u);
        rt_call(0x00463430);
        G<u8>(0x004ff138) = 0;
        return 0;
    }
    StackBuf paint(0x40);
    Rect r;
    if (ModeIs(1) || ModeIs(0) || ModeIs(2)) {
        switch (msg) {
        case 1:
            return 0;
        case 2:
            return 0;
        case 0xf:
            call_import(0x004772b4, hwnd, paint.a);
            rt_call(0x00401280, paint.a + 8, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u, (u8)0);
            call_import(0x004772b8, hwnd, paint.a);
            return 0;
        case 0x10:
            if (wparam != 0) {
                StackBuf quit(0x200);
                *P<u8>(quit.a) = G<u8>(0x004851d0);
                mem_set(quit.a + 1, 0, 0x1ff);
                *P<u8>(quit.a) = G<u8>(0x004851d0);
                mem_set(quit.a + 1, 0, 0x1ff);
                call_this(0x00447330, 0x004855e8u, 0x14au, quit.a, 0x200u);
                call_import(0x00477334, 0u, quit.a, 0x0047e1c0u, 0x30u);
                rt_call(0x00463430);
                return 0;
            }
            rt_call(0x00463430);
            return 0;
        case 0x20:
        case 0x200:
            call_import(0x004772fc, 0u);
            return 0;
        case 0x112:
            if ((wparam & 0xfff0) == 0xf140) {
                rt_call(0x00463670);
                return call_import(DefWindowProcA, hwnd, 0x112u, wparam, lparam);
            }
            break;
        case 0x113:
            if (wparam == 0x47) G<u8>(0x004aa4a4) = 1;
            return 0;
        case 0x100:
        case 0x201:
        case 0x203:
        case 0x204:
        case 0x207:
            return 0;
        case 0x405:
            call_import(0x004770c4, 0x14u);
            rt_call(0x0045e400);
            return 0;
        case 0x407:
            rt_call(0x0045e210, (u8)wparam);
            return 0;
        }
    }
    if (!(ModeIs(1) || ModeIs(0) || ModeIs(2))) {
        switch (msg) {
        case 2:
            return 0;
        case 3:
            return 0;
        case 5:
            switch (wparam) {
            case 0:
                G<u8>(0x004851f0) = 0;
                if (!ModeIs(10)) call_this(0x00447930, 0x004855e8u, 0x5467u);
                break;
            case 1:
                G<u8>(0x004851f0) = 1;
                if (!ModeIs(10)) call_this(0x00447930, 0x004855e8u, 0x5465u);
                break;
            case 2:
                G<u8>(0x004851f0) = ModeIs(0);
                if (G<u8>(0x00485210) != 0) {
                    call_import(0x00477260, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x112u, 0xf120u, 0u);
                    call_import(PostMessageA, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x112u, 0xf030u, 0u);
                    return 0;
                }
                break;
            }
            if (*P<u8>(G<u32>(0x00485258) + 0x1bc) != 0) call_this(0x00436d60, G<u32>(0x00485258));
            return 0;
        case 0xf:
            call_import(0x004772b4, hwnd, paint.a);
            call_import(0x004772b8, hwnd, paint.a);
            r = G<Rect>(0x00485220);
            call_import(OffsetRect, P<Rect>(&r), G<s32>(0x004aad24), G<s32>(0x004aad28));
            rt_call(0x00401280, P<Rect>(&r), *P<u32>(G<u32>(0x004aa4a0) + 8), 0x004aad24u, (u8)0);
            return 0;
        case 0x10:
            if (G<u32>(0x004851f4) != 10 && G<u32>(0x004a9918) != 1) {
                call_this(0x00436ec0, G<u32>(0x00485258), 0u, 0u);
                return 0;
            }
            rt_call(0x00463430);
            return 0;
        case 0x14:
            return 1;
        case 0x48:
            if (wparam == 1) {
                if (G<u32>(0x004aa4a0) != 0) call_this(0x00406e80, G<u32>(0x004aa4a0));
                rt_call(0x00463670);
                return 1;
            }
            break;
        case 0x84: {
            u32 hit = call_import(DefWindowProcA, hwnd, 0x84u, wparam, lparam);
            if (G<u8>(0x004ff13c) == 0) {
                if (hit == 1) {
                    if (G<u8>(0x004854ec) == 0) call_this(0x00411dc0, 0x004854c8u, (u8)1, (u8)1, (u8)0);
                } else if (G<u8>(0x004854ec) != 0) {
                    call_this(0x00411dc0, 0x004854c8u, (u8)0, (u8)1, (u8)0);
                }
            }
            return hit;
        }
        case 0x100:
            if (wparam < 0x20 || wparam > 0x5a) {
                if (G<u32>(0x004fd3e0) != 0 && call_virtual<bool>(G<u32>(0x004fd3e0), 0x40, wparam)) return 0;
                if (wparam != 0xd) {
                    if (wparam != 0x1b && wparam != 0x564b5f51) return 0;
                post_close:
                    call_import(PostMessageA, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x10u, 0u, 0u);
                    return 0;
                }
                if (!ModeIs(3)) return 0;
                call_this(0x00454680, 0x004aa5b8u, 0x2400u, 1u, (u8)0);
                G<u16>(0x004aacf8) = 1;
                rt_call(0x00408130, 4u);
                return 0;
            }
            break;
        case 0x102:
            if (wparam >= 0x20 && wparam <= 0x7e) {
                if (wparam >= 0x61 && wparam <= 0x7a) wparam = rt_call(0x00467710, wparam);
                if (G<u32>(0x004fd3e0) == 0 || !call_virtual<bool>(G<u32>(0x004fd3e0), 0x40, wparam)) {
                    if (wparam == 0x51) goto post_close;
                    if (wparam == 0x57) {
                        rt_call(0x00407d00);
                        break;
                    }
                }
            }
            break;
        case 0x112:
            switch (wparam & 0xfff0) {
            case 0xf030:
                if (G<u8>(0x00485210) == 0) return 0;
                rt_call(0x00407d20, (u8)1);
                return 0;
            case 0xf060:
                call_import(PostMessageA, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x10u, 0u, 0u);
                return 0;
            case 0xf140:
                rt_call(0x00463670);
                return call_import(DefWindowProcA, hwnd, 0x112u, wparam, lparam);
            }
            break;
        case 0x114: {
            s16 pos = (s16)(wparam >> 16);
            switch (wparam & 0xffff) {
            case 0:
                call_this(0x00407ae0, G<u32>(0x004aa4a0), lparam, -4);
                break;
            case 1:
                call_this(0x00407ae0, G<u32>(0x004aa4a0), lparam, 4);
                break;
            case 2:
                call_this(0x00407ae0, G<u32>(0x004aa4a0), lparam, -0x100);
                break;
            case 3:
                call_this(0x00407ae0, G<u32>(0x004aa4a0), lparam, 0x100);
                break;
            case 4:
                call_this(0x00407ae0, G<u32>(0x004aa4a0), lparam, pos - G<s32>(0x004aad24));
                break;
            }
            break;
        }
        case 0x115: {
            s16 pos = (s16)(wparam >> 16);
            switch (wparam & 0xffff) {
            case 0:
                call_this(0x00407bf0, G<u32>(0x004aa4a0), lparam, -4);
                break;
            case 1:
                call_this(0x00407bf0, G<u32>(0x004aa4a0), lparam, 4);
                break;
            case 2:
                call_this(0x00407bf0, G<u32>(0x004aa4a0), lparam, -0x100);
                break;
            case 3:
                call_this(0x00407bf0, G<u32>(0x004aa4a0), lparam, 0x100);
                break;
            case 4:
                call_this(0x00407bf0, G<u32>(0x004aa4a0), lparam, pos - G<s32>(0x004aad28));
                break;
            }
            break;
        }
        case 0x200:
            if (G<u32>(0x004851f4) == 8) {
                call_import(PostMessageA, *P<u32>(G<u32>(0x004fd38c) + 8), 0x200u, wparam, lparam);
                break;
            }
            G<u8>(0x00485556) = 1;
            G<u32>(0x00485558) = lparam;
            if (ModeIs(4) && G<u32>(0x00485508) != 0 && call_fn<u8>(0x00446030, *P<u32>(G<u32>(0x00485508) + 4)) != 5) {
                call_this(0x00410840, 0x004854c8u);
                break;
            }
            break;
        case 0x201:
        case 0x203:
            call_import(0x00477360, *P<u32>(G<u32>(0x004aa4a0) + 8));
            call_import(0x004772bc, *P<u32>(G<u32>(0x004aa4a0) + 8));
            G<u8>(0x004855ae) = 1;
            G<u8>(0x0048556c) = 1;
            G<u32>(0x00485570) = lparam;
            break;
        case 0x202:
            G<u8>(0x004855ae) = 0;
            G<u8>(0x0048558c) = 1;
            G<u32>(0x00485590) = lparam;
            break;
        case 0x204:
        case 0x206:
            G<u8>(0x0048557c) = 1;
            G<u32>(0x00485580) = lparam;
            break;
        case 0x205:
            G<u8>(0x0048559c) = 1;
            G<u32>(0x004855a0) = lparam;
            break;
        case 0x214: {
            if (G<u8>(0x00485210) != 0) {
                MainWindow_Sizing(lparam, r);
            }
            return 1;
        }
        case 0x215:
            if (G<u8>(0x004854ec) == 0) return 0;
            if (lparam == *P<u32>(G<u32>(0x004aa4a0) + 8)) return 0;
            if (lparam == *P<u32>(G<u32>(0x004fd38c) + 8)) return 0;
            call_this(0x00411dc0, 0x004854c8u, (u8)0, (u8)1, (u8)0);
            return 0;
        case 0x216:
            if (*P<u8>(G<u32>(0x00485258) + 0x1bc) == 0) return 0;
            if (G<u8>(0x00485210) == 0) return 0;
            call_this(0x00436d60, G<u32>(0x00485258));
            return 0;
        case 0x218:
            if (wparam == 4) {
                if (G<u32>(0x004aa4a0) != 0) call_this(0x00406e80, G<u32>(0x004aa4a0));
                rt_call(0x00463670);
                return 1;
            }
            break;
        case 0x231:
            G<u8>(0x004ff13c) = 1;
            return 0;
        case 0x232:
            G<u8>(0x004ff13c) = 0;
            if (G<u8>(0x00485210) == 0) return 0;
            call_import(0x0047737c, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x00485200u);
            call_import(0x00477368, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x00485220u);
            call_this(0x00454fa0, 0x004aad08u);
            call_this(0x00407ae0, G<u32>(0x004aa4a0), 0u, 0);
            call_this(0x00407bf0, G<u32>(0x004aa4a0), 0u, 0);
            call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
            call_this(0x00456150, 0x004aad08u, (u8)1);
            return 0;
        case 0x401:
            switch (wparam) {
            case 8:
                if (lparam == 0) return 0;
                *P<u8>(G<u32>(0x004fd37c) + 0x604) = 1;
                rt_call(0x00408130, 5u);
                return 0;
            case 0:
                call_this(0x0044a9d0, 0x004aa5b8u, (u8)0);
                call_this(0x0042d040, 0x004852a0u, 0u);
                call_this(0x00459180, 0x004a9ef0u, 0u);
                if (G<u32>(0x004aa4a0) != 0) {
                    call_this(0x00406e80, G<u32>(0x004aa4a0));
                    return 0;
                }
                rt_call(0x00408130, 0xau);
                return 0;
            case 5:
                call_this(0x00429a10, 0x004aa818u);
                return 0;
            case 6:
                call_this(0x00429b20, 0x004aa818u);
                return 0;
            case 7:
                call_this(0x00429dd0, 0x004aa818u);
                return 0;
            case 9:
                call_this(0x0041d9b0, 0x004a9990u, 0x0047e2a0u);
                call_this(0x00429ef0, 0x004aa818u, lparam);
                call_this(0x0041d320, 0x004a9990u, 0x0047e2a0u);
                return 0;
            case 10:
                call_this(0x00405520, G<u32>(0x004fd384));
                return 0;
            case 11:
                if (lparam != 0) {
                    u32 obj = *P<u32>(lparam + 0x120);
                    if (obj != 0) {
                        u8 kind = *P<u8>(obj + 0x78);
                        u16 id = *P<u16>(obj + 0x7a);
                        call_this(0x0044e800, 0x004a98b0u, obj);
                        call_this(0x0044e630, 0x004a98b0u, *P<u32>(lparam + 0x120));
                        call_this(0x0044d8a0, 0x004a98b0u, (u32)id, (s8)kind, (u8)1);
                    }
                }
                call_this(0x00459180, 0x004a9ef0u, G<u32>(0x00485380));
                return 0;
            }
            return 0;
        case 0x402:
            if (!ModeIs(10) && wparam != 0) {
                G<u32>(0x004ff12c) = G<u32>(0x004ff12c) + 1;
                call_virtual(wparam, 0x3c, lparam);
                break;
            }
            break;
        case 0x403:
            if (!ModeIs(10)) {
                G<u32>(0x004ff118) = G<u32>(0x004ff118) + 1;
                call_this(0x00434d70, 0x00485448u, wparam);
                break;
            }
            break;
        case 0x408:
            if (!ModeIs(10) && wparam != 0) {
                call_virtual(wparam, 0x48);
                break;
            }
            break;
        case 0x404:
            if (!ModeIs(10)) {
                G<u32>(0x004ff128) = G<u32>(0x004ff128) + 1;
                call_this(0x004202b0, 0x004a99b0u, wparam);
                break;
            }
            break;
        case 0x406:
            if (!ModeIs(10)) call_this(0x00447400, 0x004855e8u, wparam, 0u);
            break;
        }
    }
    return call_import(DefWindowProcA, hwnd, msg, wparam, lparam);
}
DECOMP_STDCALL(0x004618c0, MainWindow_Proc);

// Game mode (004851F4) checks, kept as calls so the compiler tests a flag (sete; test).
static inline bool GameModeIs(s32 mode) { return G<s32>(0x004851f4) == mode; }

// Fills `text` (0x200 bytes) with string 14Ah of the string table (004855E8, 00447330) and
// shows it in a "LEGO LOCO" warning box.
static inline void WinMain_ErrorBox(u32 text) {
    *P<u8>(text) = G<u8>(0x004851d0);
    mem_set(text + 1, 0, 0x1ff);
    *P<u8>(text) = G<u8>(0x004851d0);
    mem_set(text + 1, 0, 0x1ff);
    call_this(0x00447330, 0x004855e8u, 0x14au, text, 0x200u);
    call_import(0x00477334, 0u, text, 0x0047e1c0u, 0x30u);
}

// Deletes the application object (004AA4A0, scalar deleting destructor) and ends COM.
static inline void WinMain_DropApp() {
    u32 app = G<u32>(0x004aa4a0);
    if (app != 0) call_virtual(app, 0, 1u);
    G<u32>(0x004aa4a0) = 0;
    call_import(0x004773d8);
}

// 00462e90: WinMain. Shows the splash dialog (71h) centered with its title (string 1),
// creates the application (28h bytes, 004061e0), starts COM and the game (004068d0,
// 00406790 command line, 004480c0, 00406480, 00406680), gives way to a running copy
// ("LEGO LOCO" window), opens the main window (00406ba0) and runs the message loops:
// while in mode 2 waiting for messages, then polling (every 14th turn a full pass), with
// the per-frame work and the frame-rate measure (00481170) each turn. Returns the quit
// message's wParam, or 1, 0, -1, -2, -3 or the window error on the ways out.
static s32 WinMain_Run(u32 instance, u32 prev, u32 cmdline, s32 show) {
    s32 frames = 0;
    s32 last = 0;
    s32 countdown = 0;
    StackBuf msg(0x1c);
    StackBuf text(0x200);
    StackBuf title(100);
    u32 splash = call_import(0x0047728c, instance, 0x71u, 0u, 0u, 0u);
    if (splash != 0) {
        call_import(0x0047738c, instance, 1u, title.a, 100u);
        call_import(0x00477344, splash, 0u, (s32)(call_import(0x00477338, 0x10u) - 0x2a3) / 2,
                    (s32)(call_import(0x00477338, 0x11u) - 0x1c2) / 2, 0x2a3u, 0x1c2u, 0u);
        call_import(0x0047730c, splash);
        call_import(0x0047735c, splash, 1u);
        call_import(0x00477294, splash, title.a);
    }
    G<u32>(0x004a991c) = instance;
    G<u32>(0x004aa4a0) = new_object(0x28, 0x004061e0, instance);
    if (G<u32>(0x004aa4a0) == 0) {
        WinMain_ErrorBox(text.a);
        return -2;
    }
    call_import(0x004773dc, 0u, 0u);
    u32 started = call_this<u8>(0x004068d0, G<u32>(0x004aa4a0));
    call_this(0x004463c0, 0x004855e8u);
    if (started == 0) {
        WinMain_DropApp();
        WinMain_ErrorBox(text.a);
        return -1;
    }
    rt_call(0x00406790, cmdline);
    if (!call_this<bool>(0x004480c0, 0x004a9910u)) {
        WinMain_DropApp();
        return 0;
    }
    call_this(0x00406480, G<u32>(0x004aa4a0));
    if (!call_this<bool>(0x00406680, G<u32>(0x004aa4a0))) {
        WinMain_DropApp();
        return -3;
    }
    if (G<u32>(0x004a9918) == 0) {
        u32 other = call_import(0x00477288, 0x0047e1c0u, 0x0047e1c0u);
        if (other != 0) {
            call_import(0x004772bc, other);
            WinMain_DropApp();
            return 1;
        }
    }
    if (splash != 0) call_import(0x0047730c, splash);
    s32 err = call_this(0x00406ba0, G<u32>(0x004aa4a0));
    if (err != 0) {
        WinMain_ErrorBox(text.a);
        call_this(0x004077a0, G<u32>(0x004aa4a0));
        WinMain_DropApp();
        return err;
    }
    if (splash != 0) call_import(0x0047730c, splash);
    if (G<u32>(0x004a9918) == 0) {
        rt_call(0x00408130, 2u);
    } else {
        call_this(0x00448350, 0x004a9910u);
        rt_call(0x00408130, 1u);
    }
    call_import(0x0047735c, *P<u32>(G<u32>(0x004aa4a0) + 8), 1u);
    *P<u32>(msg.a + 4) = 0;
    call_import(0x00477340, splash, 0x10u, 0u, 0u);
    call_import(0x004772a8, splash);
    while (*P<u32>(msg.a + 4) != 0x12 && GameModeIs(2)) {
        if ((s32)call_import(0x004772a0, msg.a, 0u, 0u, 0u) > 0) {
            call_import(0x004772f8, msg.a);
            call_import(0x00477394, msg.a);
        }
        if (G<u32>(0x004fd3ac) != 0) call_this(0x0043f0c0, G<u32>(0x004fd3ac));
    }
    while (*P<u32>(msg.a + 4) != 0x12) {
        G<u32>(0x004ff12c) = 0;
        G<u32>(0x004ff118) = 0;
        G<u32>(0x004ff128) = 0;
        if (countdown <= 0) {
            countdown = 0xe;
            while ((s32)call_import(0x004772f4, msg.a, 0u, 0u, 0u, 0u) > 0) {
                call_import(0x004772a0, msg.a, 0u, 0u, 0u);
                call_import(0x004772f8, msg.a);
                call_import(0x00477394, msg.a);
            }
        } else {
            countdown--;
            while ((s32)call_import(0x004772f4, msg.a, 0u, 0u, 0u, 1u) > 0) {
                call_import(0x004772f8, msg.a);
                call_import(0x00477394, msg.a);
            }
        }
        if (G<u8>(0x004aa4a4) != 0) rt_call(0x0045e1e0, 0u);
        call_import(0x00477284, 0u, 0u, 0u, 3u, 0xbfu);
        if (G<u8>(0x00485444) != 0) {
            frames++;
            rt_call(0x0045c3c0);
            call_import(0x0047714c, G<u32>(0x004a990c));
        }
        if (frames >= G<s32>(0x00481914)) {
            if (G<s32>(0x00481914) < 100) G<s32>(0x00481914)++;
            s32 now = rt_call(0x00466af0, 0u);
            if (last != now && GameModeIs(3))
                G<double>(0x00481170) = (double)frames / ((double)now - (double)last);
            frames = 0;
            last = now;
        }
    }
    WinMain_DropApp();
    return *P<s32>(msg.a + 8);
}
DECOMP_STDCALL(0x00462e90, WinMain_Run);

struct AppWindow {  // the main window object at 4AA4A0
    u32 field_0, field_4;
    u32 hwnd;  // +8
};

// 00463430: shuts the program down: for modes 1 and 10 hides the main window (window handle
// at +8 of 004AA4A0) and runs 00463670; for any other mode with a main window just asks
// 00408130 (with 10) and returns. Then 004634f0, the window's teardown (004077a0, destroy),
// 00461740 of 004A9AD0, kills the timer 004A97A4, posts the quit message and clears 00485444.
static void Program_Quit() {
    s32 mode = G<s32>(0x004851f4);
    P<AppWindow> app = G<P<struct AppWindow> >(0x004aa4a0);
    switch (mode) {
    case 1:
    case 10:
        if (G<P<struct AppWindow> >(0x004aa4a0) != 0 && G<P<struct AppWindow> >(0x004aa4a0)->hwnd != 0) {
            call_import(0x0047735c, G<P<struct AppWindow> >(0x004aa4a0)->hwnd, 0u);
            rt_call(0x00463670);
        }
        break;
    default:
        if (app != 0) {
            rt_call(0x00408130, 10u);
            return;
        }
    }
    rt_call(0x004634f0);
    if (G<P<struct AppWindow> >(0x004aa4a0) != 0) call_this(0x004077a0, G<P<struct AppWindow> >(0x004aa4a0));
    if (G<P<struct AppWindow> >(0x004aa4a0) != 0 && G<P<struct AppWindow> >(0x004aa4a0)->hwnd != 0) {
        call_import(0x004772a8, G<P<struct AppWindow> >(0x004aa4a0)->hwnd);
        G<P<struct AppWindow> >(0x004aa4a0)->hwnd = 0;
    }
    call_this(0x00461740, 0x004a9ad0u);
    if (G<u32>(0x004a97a4) != 0) {
        if (G<P<struct AppWindow> >(0x004aa4a0) != 0) {
            call_import(0x004772f0, G<P<struct AppWindow> >(0x004aa4a0)->hwnd, G<u32>(0x004a97a4));
            G<u32>(0x004a97a4) = 0;
        }
    }
    call_import(0x004772ac, 0u);
    G<u8>(0x00485444) = 0;
}
DECOMP_CDECL(0x00463430, Program_Quit);

struct Window {
    u32 vt;
    u8 pad4[4];
    u32 hwnd;  // +8
};
struct MainWindow {
    u32 vt;
    u8 pad4[4];
    u32 hwnd;  // +8
    u8 padc[0x210 - 0xc];
    u32 child210;  // +210h
    u8 pad214[0x21c - 0x214];
    P<Window> child21c;  // +21Ch
    P<Window> child220;  // +220h
};

// 004634f0: sends WM_CLOSE (10h) to each of the game's screens (004FD390, 004FD38C, 00485258,
// 004FD380, 004FD37C, 004FD384, 004FD388), then to the two child windows of the main window
// (004FD378: +220h, +21Ch), runs 004208f0(7) when it has a child at +210h and closes the
// main window itself.
static void Screens_Close() {
    u32 send = G<u32>(0x00477260);
    if (G<u32>(0x004fd390) != 0) call_stdcall(send, P<Window>(G<u32>(0x004fd390))->hwnd, 0x10u, 0u, 0u);
    if (G<u32>(0x004fd38c) != 0) call_stdcall(send, P<Window>(G<u32>(0x004fd38c))->hwnd, 0x10u, 0u, 0u);
    if (G<u32>(0x00485258) != 0) call_stdcall(send, P<Window>(G<u32>(0x00485258))->hwnd, 0x10u, 0u, 0u);
    if (G<u32>(0x004fd380) != 0) call_stdcall(send, P<Window>(G<u32>(0x004fd380))->hwnd, 0x10u, 0u, 0u);
    if (G<u32>(0x004fd37c) != 0) call_stdcall(send, P<Window>(G<u32>(0x004fd37c))->hwnd, 0x10u, 0u, 0u);
    if (G<u32>(0x004fd384) != 0) call_stdcall(send, P<Window>(G<u32>(0x004fd384))->hwnd, 0x10u, 0u, 0u);
    if (G<u32>(0x004fd388) != 0) call_stdcall(send, P<Window>(G<u32>(0x004fd388))->hwnd, 0x10u, 0u, 0u);
    if (G<u32>(0x004fd378) != 0) {
        if (P<MainWindow>(G<u32>(0x004fd378))->child220 != 0) {
            call_stdcall(send, P<MainWindow>(G<u32>(0x004fd378))->child220->hwnd, 0x10u, 0u, 0u);
        }
        if (G<u32>(0x004fd378) != 0) {
            if (P<MainWindow>(G<u32>(0x004fd378))->child21c != 0) {
                call_stdcall(send, P<MainWindow>(G<u32>(0x004fd378))->child21c->hwnd, 0x10u, 0u, 0u);
            }
            if (G<u32>(0x004fd378) != 0) {
                if (P<MainWindow>(G<u32>(0x004fd378))->child210 != 0) {
                    call_this(0x004208f0, G<u32>(0x004fd378), 7u);
                }
                call_stdcall(send, P<MainWindow>(G<u32>(0x004fd378))->hwnd, 0x10u, 0u, 0u);
            }
        }
    }
}
DECOMP_CDECL(0x004634f0, Screens_Close);

// 00463600: shows a warning box (title "LEGO LOCO", icon 30h) holding text 14Ah of the
// text table (00447330 on 004855E8) read into a 512 byte buffer.
static void Warning_Show(u32) {
    StackBuf text(0x200);
    mem_set(text.a + 1, 0, 0x1ff);
    *P<u8>(text.a) = G<u8>(0x004851d0);
    mem_set(text.a + 1, 0, 0x1ff);
    call_this(0x00447330, 0x004855e8u, 0x14au, text.a, 0x200u);
    call_import(0x00477334, 0u, text.a, 0x0047e1c0u, 0x30u);
}
DECOMP_CDECL(0x00463600, Warning_Show);

// STAND-IN FUNCTION StandIn_00463670_fold: INFERRED, made up (INFERRED.md, "Functions that the linker merged").
// LINK keeps one of several identical functions, and which one depends on the size, the number of references
// and the place of every function in the link, dropped ones included. The library has three groups of identical
// functions (16, 32 and 48 bytes); with this one dropped function LINK keeps the original's copy in all three.
// Known: nothing but that result. Not known: the size (16 bytes here, an empty function), the place (the same
// size works in 155 other places, other sizes in 1,693) and whether it was one function.
#ifndef __clang__  // context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_00463670_fold() {}
#endif

// 00463670: minimizes (ShowWindow 7) every open tool window and the main window unless the flag
// 004A9918 is 1: the windows 004FD390 and 004FD38C (when their byte +114h is set), 004FD380, 004FD37C,
// 004FD384 and 004FD388 (byte +E4h), then the panel 004FD378: its children at +220h (byte +E8h)
// and +21Ch (byte +E4h), and itself (byte +E4h; 004208F0 with 7 first when +210h is set); last the
// main window 004AA4A0. Returns true, or false when the flag was 1.
struct Win2 { u8 pad0[8]; u32 hwnd; u8 pad1[0xe4 - 0xc]; u8 shownE4; u8 pad2[3]; u8 shownE8; };
struct WinA { u8 pad0[8]; u32 hwnd; u8 pad1[0x114 - 0xc]; u8 shown114; };
struct Panel378 { u8 pad0[8]; u32 hwnd; u8 pad1[0xe4 - 0xc]; u8 shownE4; u8 pad2[0x210 - 0xe5]; u32 f210; u8 pad3[0x21c - 0x214]; P<Win2> childB; P<Win2> childA; };
static bool Windows_MinimizeAll() {
    if (G<u32>(0x004a9918) != 1) {
        u32 show = G<u32>(0x0047735c);
        P<WinA> a = G<u32>(0x004fd390);
        if (a != 0 && a->shown114 != 0) call_stdcall(show, a->hwnd, 7u);
        a = G<u32>(0x004fd38c);
        if (a != 0 && a->shown114 != 0) call_stdcall(show, a->hwnd, 7u);
        P<Win2> b = G<u32>(0x004fd380);
        if (b != 0 && b->shownE4 != 0) call_stdcall(show, b->hwnd, 7u);
        b = G<u32>(0x004fd37c);
        if (b != 0 && b->shownE4 != 0) call_stdcall(show, b->hwnd, 7u);
        b = G<u32>(0x004fd384);
        if (b != 0 && b->shownE4 != 0) call_stdcall(show, b->hwnd, 7u);
        b = G<u32>(0x004fd388);
        if (b != 0 && b->shownE4 != 0) call_stdcall(show, b->hwnd, 7u);
        if (G<u32>(0x004fd378) != 0) {
            P<Win2> c = P<Panel378>(G<u32>(0x004fd378))->childA;
            if (c != 0 && c->shownE8 != 0) call_stdcall(show, c->hwnd, 7u);
            if (G<u32>(0x004fd378) != 0) {
                c = P<Panel378>(G<u32>(0x004fd378))->childB;
                if (c != 0 && c->shownE4 != 0) call_stdcall(show, c->hwnd, 7u);
                if (G<u32>(0x004fd378) != 0 && P<Panel378>(G<u32>(0x004fd378))->shownE4 != 0) {
                    if (P<Panel378>(G<u32>(0x004fd378))->f210 != 0) call_this(0x004208f0, G<u32>(0x004fd378), 7u);
                    call_stdcall(show, P<Panel378>(G<u32>(0x004fd378))->hwnd, 7u);
                }
            }
        }
        call_stdcall(show, P<Win2>(G<u32>(0x004aa4a0))->hwnd, 7u);
        return true;
    }
    return false;
}
DECOMP_CDECL(0x00463670, Windows_MinimizeAll);
// DECOMP_SYMBOLS 543: STAND-IN, names after the code: the whole file's name count sets 004618c0 (match at 542..544 of 541..548; 546 without the 3 names of the stand-in in front of 00463670)
