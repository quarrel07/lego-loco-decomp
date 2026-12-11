// obj29_00426140: object 29 of the game code, functions 00426140..004272f0; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"
#include <stdlib.h>

static const u32 DefWindowProcA = 0x00477358;
static const u32 SetCapture = 0x004772d0;
static const u32 ShowCursor = 0x004772c8;
static const u32 ReleaseCapture = 0x004772dc;
static const u32 GetCursorPos = 0x004772d4;
static const u32 WindowFromPoint = 0x004772e4;
static const u32 SetForegroundWindow = 0x004772bc;

// Window object: +8 its window, +14h active, +20h/+24h a tick period and
// counter, +34h/+38h the pointer position at the last tick, +3Ch the pointer is
// the system's (1) or the game's (0, captured and hidden), +3Dh, +40h a
// countdown, +44h.

struct GameWin {
    u32 vtbl, f04, hwnd, f0c, f10, active, f18, f1c;
    s32 period, ticks;  // +20h, +24h
    u32 f28, f2c, f30;
    s32 lastX, lastY;  // +34h, +38h
    u8 systemPointer, idle, pad3e[2];  // +3Ch, +3Dh
    u32 countdown;  // +40h
    u8 painted;  // +44h
};

// Gives the pointer back to Windows: release the capture, show it.
static void Window_ReleasePointer(P<GameWin> self) {
    self->systemPointer = 1;
    call_import(ReleaseCapture);
    while ((s32)call_import(ShowCursor, 1u) < 0) {
    }
}

// Redraws around 00426eb0(1), with 0045b940 first for this window and then for
// the main window (004AA4A0, its +8).
static void Window_RedrawPointer(P<GameWin> self) {
    rt_call(0x0045b940, self->hwnd);
    call_this(0x00426eb0, self, 1u);
    rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
}

// 00426140: the window object's message handler (stdcall: the object, then the
// window procedure's four arguments). Most messages go to a method of the
// object (its virtual table slot, by message; 2Ch for the rest). Handled here:
// 84h (hit test: inside the window the game takes the pointer, outside it gives
// it back), 200h (mouse move: the same as the pointer crosses the window's
// edge), 113h timer 43h (pointer still: redraw; counts ticks), 215h (capture
// lost to another window), and the clicks bring the window to the front.
// DECOMP_PLAIN self
static u32 Window_HandleMessage(P<GameWin> self, u32 hwnd, u32 msg, u32 wp, u32 lp) {
    switch (msg) {
    case 0x01: return call_virtual(self, 0x34, hwnd, msg, wp, lp);
    case 0x07: return call_virtual(self, 0x60, hwnd, msg, wp, lp);
    case 0x08: return call_virtual(self, 0x64, hwnd, msg, wp, lp);
    case 0x05: return call_virtual(self, 0x68, hwnd, msg, wp, lp);
    case 0x0f: {
        // through a plain pointer: the store and the vtable read don't alias, so the
        // store goes after the pushes as in the original
        GameWin* w = self.n();
        w->painted = 1;
        return call_virtual(w, 0x6c, hwnd, msg, wp, lp);
    }
    case 0x02: return call_virtual(self, 0x7c, hwnd, msg, wp, lp);
    case 0x10: return call_virtual(self, 0x80, hwnd, msg, wp, lp);
    case 0x14: return call_virtual(self, 0x78, hwnd, 0x14u, wp, lp);
    case 0x18: return call_virtual(self, 0x74, hwnd, 0x18u, wp, lp);
    case 0x1c: return call_virtual(self, 0x90, hwnd, 0x1cu, wp, lp);
    case 0x20: return call_virtual(self, 0x70, hwnd, 0x20u, wp, lp);
    case 0x21: return call_virtual(self, 0x5c, hwnd, 0x21u, wp, lp);
    case 0x4e: return call_virtual(self, 0x84, hwnd, 0x4eu, wp, lp);
    case 0x84: {
        u32 hit = call_import(DefWindowProcA, hwnd, msg, wp, lp);
        if (hit == 1) {
            GameWin* w = self.n();
            w->systemPointer = 0;
            call_import(SetCapture, w->hwnd);
            while ((s32)call_import(ShowCursor, 0u) >= 0) {
            }
        } else Window_ReleasePointer(self);
        Window_RedrawPointer(self);
        return hit;
    }
    case 0x100: return call_virtual(self, 0x54, hwnd, 0x100u, wp, lp);
    case 0x101: return call_virtual(self, 0x58, hwnd, msg, wp, lp);
    case 0x111: return call_virtual(self, 0x88, hwnd, 0x111u, wp, lp);
    case 0x113:
        if (wp == 0x43 && self->active != 0 && self->systemPointer == 0 && self->idle == 0) {
            StackBuf pt(8);
            call_import(GetCursorPos, pt.a);
            GameWin* w = self.n();
            s32 period = w->period;
            if (period <= 1) goto done;  // STAND-IN: shares case 215h's return 0 block, as the original
            s32 count = ++w->ticks;
            if (period <= count) {
                w->ticks = 0;
                u32 left = w->countdown;
                if (left != 0) {
                    w->countdown = left - 1;
                    if (w->countdown == 0) w->idle = 1;
                }
            }
            if (*P<s32>(pt.a) == w->lastX && *P<s32>(pt.a + 4) == w->lastY)
                Window_RedrawPointer(self);
            w->lastX = *P<s32>(pt.a);
            w->lastY = *P<s32>(pt.a + 4);
            return 0;
        }
        return call_virtual(self, 0x30, hwnd, 0x113u, wp, lp);
    case 0x200: {
        if (hwnd != self->hwnd) return 0;
        u32 under = call_stdcall(G<u32>(WindowFromPoint), Point(lp & 0xffff, lp >> 16));
        if (self->systemPointer == 0) {
            if (under != self->hwnd) {
                Window_ReleasePointer(self);
                Window_RedrawPointer(self);
                return 0;
            }
        } else {
            if (under != self->hwnd) return 0;
            GameWin* w = self.n();
            w->systemPointer = 0;
            call_import(SetCapture, w->hwnd);
            while ((s32)call_import(ShowCursor, 0u) >= 0) {
            }
            Window_RedrawPointer(self);
        }
        return call_virtual(self, 0x50, hwnd, 0x200u, wp, lp);
    }
    case 0x201:
        call_import(SetForegroundWindow, self->hwnd);
        return call_virtual(self, 0x38, hwnd, msg, wp, lp);
    case 0x202: return call_virtual(self, 0x3c, hwnd, msg, wp, lp);
    case 0x204:
        call_import(SetForegroundWindow, self->hwnd);
        return call_virtual(self, 0x40, hwnd, msg, wp, lp);
    case 0x205: return call_virtual(self, 0x44, hwnd, msg, wp, lp);
    case 0x203:
        call_import(SetForegroundWindow, self->hwnd);
        return call_virtual(self, 0x48, hwnd, msg, wp, lp);
    case 0x206:
        call_import(SetForegroundWindow, self->hwnd);
        return call_virtual(self, 0x4c, hwnd, msg, wp, lp);
    case 0x215:
        if (self->active != 0 && lp != self->hwnd && lp != 0) {
            Window_ReleasePointer(self);
            Window_RedrawPointer(self);
        }
    done:
        return 0;
    case 0x312: return call_virtual(self, 0x8c, hwnd, 0x312u, wp, lp);
    }
    return call_virtual(self, 0x2c, hwnd, msg, wp, lp);
}
DECOMP_STDCALL(0x00426140, Window_HandleMessage);

// 00426900: window message forward: when the message is for this object's window, redraws the
// pointer (0045b940, 00426eb0(1), 0045b940 of the main window); then DefWindowProcA.
static u32 Window_ForwardMessage(P<u8> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    u32 own = *P<u32>(self + 8);
    if (hwnd == own) {
        rt_call(0x0045b940, own);
        call_this(0x00426eb0, self, 1u);
        rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
    }
    return call_import(0x00477358, hwnd, msg, wparam, lparam);
}
DECOMP_THISCALL(0x00426900, Window_ForwardMessage);
#pragma intrinsic(abs)

// 00426950: a four-argument message handler that returns 0.
static u32 Handler_ReturnZero(P<u8> self, u32 a, u32 b, u32 c, u32 d) { return 0; }
DECOMP_THISCALL(0x00426950, Handler_ReturnZero);

// 00426960: if the flag at +ABh is set, runs virtual method 1Ch; returns 0.
static u32 Handler_CallIfFlag(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    if (self[0xab]) call_virtual(self, 0x1c);
    return 0;
}
DECOMP_THISCALL(0x00426960, Handler_CallIfFlag);

struct CursorPt {
    u32 x, y;
};
#pragma function(abs)

// 00426980: paint message: redraws the pointer (0045B940), and when the window has an update
// rectangle and BeginPaint gives a device it ends the paint, redraws the pointer of the main
// window and answers 1. Otherwise ends the paint, runs the view's slot 20h (with the paint
// record) and 24h, enables the window, and posts a mouse-move (200h) at the current pointer
// position. Answers 0.
static u32 Window_Paint(P<u8> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    StackBuf pos(8);
    StackBuf upd(16);
    StackBuf ps(0x40);
    rt_call(0x0045b940, *P<u32>(self + 8));
    if (call_import(0x004772b0, hwnd, upd.a, 0u) && !call_import(0x004772b4, hwnd, ps.a)) {
        call_import(0x004772b8, hwnd, ps.a);
        rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
        return 1;
    }
    call_import(0x004772b8, hwnd, ps.a);
    call_virtual(self, 0x20, ps.a);
    call_virtual(self, 0x24);
    rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
    call_import(0x00477304, *P<u32>(self + 8), 1u);
    call_import(0x004772d4, pos.a);
    P<CursorPt> pt(pos.a);
    call_import(0x00477340, *P<u32>(self + 8), 0x200u, 0u,
                (u32)(((u16)pt->x) | (((u32)(u16)pt->y) << 16)));
    return 0;
}
DECOMP_THISCALL(0x00426980, Window_Paint);
#pragma intrinsic(abs)

// 00426a60: window procedure: returns 1 for the object's own window (handle at +8),
// otherwise passes the message to DefWindowProc.
static u32 Window_ProcOther(P<u8> self, u32 hwnd, u32 msg, u32 wp, u32 lp) {
    if (hwnd != *P<u32>(self + 8)) return call_import(DefWindowProcA, hwnd, msg, wp, lp);
    return 1;
}
DECOMP_THISCALL(0x00426a60, Window_ProcOther);

// STAND-IN FUNCTION StandIn_00426a90_fold: INFERRED, made up (INFERRED.md, "Functions that the linker merged"). LINK keeps one of
// several identical functions, and which one depends on the size, the number of references and the place of every
// function in the link, dropped ones included. One of a set of 12 dropped functions.
// Known: nothing but the set's result. This one: 48 bytes with 2 references to a variable, in front of 00426a90.
#ifndef __clang__  // context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_00426a90_fold(u32 *p) { G<u32>(0x004fd378) = 1; G<u32>(0x004fd37c) = 2; p[1] = 1; p[2] = 2; }
#endif
static const u32 DestroyWindow = 0x004772a8;
static const u32 PostQuitMessage = 0x004772ac;

// 00426a90: clears the flag at +ABh, destroys the window (handle at +8), and posts
// a quit message when the field at +0Ch is zero; returns 0.
static u32 Handler_Close(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    u32 hwnd = *P<u32>(self + 8);
    self[0xab] = 0;
    call_import(DestroyWindow, hwnd);
    if (*P<u32>(self + 0xc) == 0) call_import(PostQuitMessage, 0u);
    return 0;
}
DECOMP_THISCALL(0x00426a90, Handler_Close);

// 00426ac0: a four-argument message handler that returns 1.
static u32 Handler_ReturnOne(P<u8> self, u32 a, u32 b, u32 c, u32 d) { return 1; }
DECOMP_THISCALL(0x00426ac0, Handler_ReturnOne);

// 00426ad0: forgets the window handle (+8) and passes the message to DefWindowProc.
static u32 Window_ForgetAndDefault(P<u8> self, u32 hwnd, u32 msg, u32 wp, u32 lp) {
    *P<u32>(self + 8) = 0;
    return call_import(DefWindowProcA, hwnd, msg, wp, lp);
}
DECOMP_THISCALL(0x00426ad0, Window_ForgetAndDefault);

struct WaitObj {  // an object whose +4Ch word is read back after the surface call settles
    u8 pad0[0x4c];
    u32 value;  // +4Ch
};
#pragma function(abs)

// 00426b00: calls 0045b940(arg), then asks the display surface (004FD3C4) with slot 44h about
// the field at +4Ch until it answers 0; waits 10 ms per try and gives up after 1000 tries
// (00463600(48h), ExitProcess(1)). Returns the field.
static u32 Wait_Surface(P<WaitObj> self, u32 arg) {
    s32 tries = 0;
    P<u32> field = &self->value;
    rt_call(0x0045b940, arg);
    u32 r = call_iface(G<u32>(0x004fd3c4), 0x44, field.a);
    while (r != 0) {
        tries++;
        call_import(0x004770c4, 10u);
        if (tries > 1000) {
            rt_call(0x00463600, 0x48u);
            call_import(0x004770d4, 1u);
        }
        r = call_iface(G<u32>(0x004fd3c4), 0x44, field.a);
    }
    return *field;
}
DECOMP_THISCALL(0x00426b00, Wait_Surface);
#pragma intrinsic(abs)

// 00426b70: forwards to 00426b90 with the window handle (+8), 0, 0 and the
// address of its own first argument.
static void Window_ForwardRect(P<u8> self, Rect r) {
    call_this(0x00426b90, self, *P<u32>(self + 8), 0u, 0u, PARAM_ADDR(r, 0));
}
DECOMP_THISCALL(0x00426b70, Window_ForwardRect);
// 00426b90 DragWin_Redraw (no stand-in). The forms it needs: part.top set ONCE
// after the frames if/else (copy-propagated: pushed from top_skip's home as the original; part's frame weight 2
// gives the original's slot order src, test, both, part, all); the clamps' h and w read back the rect fields just
// stored (`rect.bottom - rect.top`, `rect.right - rect.left`, not self->bounds: the bounds temps' weights drop
// below part.right, so part.right takes EBP first, top_skip is split at part.bottom and takes EBX, the bounds
// temps EBP); the src/part statements in the order the stores issue; `Rect part;` declared before w and h
// (later declared = base: `lea ebp,[eax+edi]`).
struct DragWin {  // a window that can drag a picture with the pointer (fields used by 00426b90)
    u32 vtbl;
    u32 _4;
    u32 hwnd;        // +8
    u8 _c[0x14 - 0xc];
    u32 pic;         // +14h: the dragged picture
    s32 pic_w;       // +18h
    s32 pic_h;       // +1Ch
    s32 frames;      // +20h
    s32 frame;       // +24h
    u8 _28[4];
    s32 grab_x;      // +2Ch
    s32 grab_y;      // +30h
    s32 cur_x;       // +34h
    s32 cur_y;       // +38h
    u8 hidden;       // +3Ch
    u8 _3d[0x48 - 0x3d];
    u32 under;       // +48h: the surface keeping what lies under the picture
    u8 _4c[4];
    Rect last;       // +50h: where the picture was drawn last
    u8 _60[0xd4 - 0x60];
    Rect bounds;     // +D4h
};
#pragma function(abs)

// 00426b90: redraws the window (00401280 on `clip` or its bounds), with the surface (0045b940)
// swapped to `hwnd` meanwhile; first hands `arg` to the screen surface (slot 68h). While a picture
// is dragged (+14h, not hidden) it draws the picture's current frame at the pointer, clipped to the
// bounds, keeping what lies under it in the surface at +48h, and remembers the place at +50h.
static void DragWin_Redraw(P<DragWin> self, u32 hwnd, u32 arg, u8 skip, u32 clip) {
    s32 top_skip = 0;
    s32 left_skip = 0;
    StackBuf pt(8);
    StackBuf rect(0x10);
    StackBuf src(0x10);
    StackBuf test(0x10);
    StackBuf both(0x10);
    StackBuf all(0x10);
    if (arg != 0) call_iface(G<u32>(0x004fd3c4), 0x68, arg);
    if (skip != 0) {
        rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
        return;
    }
    rt_call(0x0045b940, hwnd);
    if (self->pic != 0 && self->hidden == 0) {
        call_import(0x004772d4, pt.a);
        self->cur_x = P<Point>(pt.a)->x;
        self->cur_y = P<Point>(pt.a)->y;
        P<Point>(pt.a)->x = P<Point>(pt.a)->x - self->grab_x;
        P<Point>(pt.a)->y = P<Point>(pt.a)->y - self->grab_y;
        Rect part;
        s32 w;
        s32 h;
        if (self->pic != 0) {
            h = self->pic_h;
            w = self->pic_w;
        } else {
            h = 0;
            w = 0;
        }
        P<Rect>(rect.a)->bottom = h + P<Point>(pt.a)->y;
        P<Rect>(rect.a)->left = P<Point>(pt.a)->x;
        P<Rect>(rect.a)->top = P<Point>(pt.a)->y;
        P<Rect>(rect.a)->right = w + P<Point>(pt.a)->x;
        if (P<Rect>(rect.a)->right > self->bounds.right) {
            P<Rect>(rect.a)->right = self->bounds.right;
            w = P<Rect>(rect.a)->right - P<Point>(pt.a)->x;
        }
        if (P<Rect>(rect.a)->bottom > self->bounds.bottom) {
            P<Rect>(rect.a)->bottom = self->bounds.bottom;
            h = P<Rect>(rect.a)->bottom - P<Point>(pt.a)->y;
        }
        if (P<Point>(pt.a)->y < self->bounds.top) {
            top_skip = self->bounds.top - P<Point>(pt.a)->y;
            P<Rect>(rect.a)->top = self->bounds.top;
            h = P<Rect>(rect.a)->bottom - P<Rect>(rect.a)->top;
        }
        if (P<Point>(pt.a)->x < self->bounds.left) {
            left_skip = self->bounds.left - P<Point>(pt.a)->x;
            P<Rect>(rect.a)->left = self->bounds.left;
            w = P<Rect>(rect.a)->right - P<Rect>(rect.a)->left;
        }
        if (self->frames > 1) {
            if (self->frame >= self->frames) self->frame = 0;
            part.left = self->pic_w * self->frame;
            part.right = w + part.left;
        } else {
            part.left = 0;
            part.right = w;
        }
        P<Rect>(src.a)->bottom = h;
        part.top = top_skip;
        P<Rect>(src.a)->top = 0;
        P<Rect>(src.a)->right = w;
        P<Rect>(src.a)->left = 0;
        part.bottom = h + top_skip;
        part.left += left_skip;
        part.right += left_skip;
        if (clip != 0) {
            if (call_import(0x0047726c, test.a, clip, rect.a) == 0
                && call_import(0x0047726c, test.a, clip, P<Rect>(&self->last)) == 0) {
                rt_call(0x00401280, clip, self->hwnd, 0u, 1u);
                rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
                return;
            }
            call_import(0x004772a4, both.a, rect.a, clip);
            if (self->last.right != 0) call_import(0x004772a4, all.a, both.a, P<Rect>(&self->last));
        }
        self->last = *P<Rect>(rect.a);
        call_iface(self->under, 0x14, src.a, G<u32>(0x004fd3c4), rect.a, 0x1000000u, 0u);
        call_this(0x0042b050, self->pic, *P<Rect>(rect.a), G<u32>(0x004fd3c4),
                  part, 0u);
        if (clip == 0) rt_call(0x00401280, P<Rect>(&self->bounds), self->hwnd, 0u, 1u);
        else rt_call(0x00401280, all.a, self->hwnd, 0u, 1u);
        call_iface(G<u32>(0x004fd3c4), 0x14, rect.a, self->under, src.a, 0x1000000u, 0u);
    } else {
        if (clip == 0) rt_call(0x00401280, P<Rect>(&self->bounds), self->hwnd, 0u, 1u);
        else rt_call(0x00401280, clip, self->hwnd, 0u, 1u);
    }
    rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
}
DECOMP_THISCALL(0x00426b90, DragWin_Redraw);
// 00426eb0 Cursor426_Draw.

struct Cursor426 {
    u8 pad[0x14];
    u32 sprite;     // +14
    s32 w;          // +18
    s32 h;          // +1C
    s32 frames;     // +20
    s32 frame;      // +24
    u32 f28;
    s32 hotX;       // +2C
    s32 hotY;       // +30
    s32 f34;        // +34
    s32 f38;        // +38
    u8 hidden;      // +3C
    u8 p3d[7];
    u8 shown;       // +44
    u8 p45[3];
    u32 save;       // +48
    u32 f4c;
    Rect under;     // +50
    u8 p60[0xd4 - 0x60];
    Rect clip;      // +D4
};

// 00426eb0: draws the pointer where the mouse is: clips it, puts back what was under it
// (one blit for both when they are close), saves what is under the new place and draws it.
static void Cursor426_Draw(P<Cursor426> self, u8 restore) {
    bool grown = false;
    s32 sx = 0;
    StackVar<Point> pt;
    s32 h;
    s32 sy = 0;
    StackVar<Rect> u;
    StackVar<Rect> r;
    s32 w;
    StackVar<Rect> t;
    if (self->shown == 0) return;
    P<Rect> up = P<Rect>(u.a);
    P<Rect> rp = P<Rect>(r.a);
    P<Point> pp = P<Point>(pt.a);
    call_import(0x004772d4, pt.a);
    pp->x -= self->hotX;
    pp->y -= self->hotY;
    w = self->w;
    h = self->h;
    rp->left = pp->x;
    rp->top = pp->y;
    rp->right = pp->x + w;
    rp->bottom = pp->y + h;
    if (rp->right > self->clip.right) {
        rp->right = self->clip.right;
        w = self->clip.right - pp->x;
    }
    if (rp->bottom > self->clip.bottom) {
        rp->bottom = self->clip.bottom;
        h = rp->bottom - rp->top;
    }
    if (rp->top < self->clip.top) {
        rp->top = self->clip.top;
        sy = rp->top - pp->y;
        h = rp->bottom - rp->top;
    }
    if (rp->left < self->clip.left) {
        sx = self->clip.left - pp->x;
        rp->left = self->clip.left;
        w = rp->right - rp->left;
    }
    if (self->sprite != 0 && self->under.right != 0 && restore != 0 && self->hidden == 0) {
        call_import(0x004772a4, u.a, P<Rect>(&self->under), r.a);
        if (up->right - up->left < 0x100 && up->bottom - up->top < 0x100) {
            grown = true;
            up->left -= 4;
            up->right += 4;
            up->bottom += 4;
            up->top -= 4;
            if (up->right > self->clip.right) up->right = self->clip.right;
            if (up->bottom > self->clip.bottom) up->bottom = self->clip.bottom;
            if (up->top < self->clip.top) up->top = self->clip.top;
            if (up->left < self->clip.left) up->left = self->clip.left;
        }
    }
    if (self->under.right != 0 && restore != 0 && !grown) {
        call_iface(G<u32>(0x004fd3c0), 0x14, P<Rect>(&self->under), G<u32>(0x004fd3c4), P<Rect>(&self->under), 0x1000000u, 0u);
    }
    self->f34 = -1;
    self->f38 = -1;
    if (self->sprite == 0 || self->hidden != 0) return;
    self->under = *P<Rect>(r.a);
    if (grown) {
        P<Rect>(t.a)->left = 0;
        P<Rect>(t.a)->top = 0;
        P<Rect>(t.a)->right = up->right - up->left;
        P<Rect>(t.a)->bottom = up->bottom - up->top;
        call_iface(self->save, 0x14, t.a, G<u32>(0x004fd3c4), u.a, 0x1000000u, 0u);
        if (self->frames > 1) {
            if (self->frame >= self->frames) self->frame = 0;
            rp->left = self->frame * self->w;
            rp->top = 0;
            rp->right = w + rp->left;
            rp->bottom = h;
        } else {
            rp->left = 0;
            rp->top = 0;
            rp->right = w;
            rp->bottom = h;
        }
        rp->left += sx;
        rp->right += sx;
        rp->top += sy;
        rp->bottom += sy;
        Rect d;
        d.left = self->under.left - up->left;
        d.right = w + d.left;
        d.top = self->under.top - up->top;
        d.bottom = h + d.top;
        call_this(0x0042b050, self->sprite, d, self->save, *P<Rect>(r.a), 0u);
        call_iface(G<u32>(0x004fd3c0), 0x14, u.a, self->save, t.a, 0x1000000u, 0u);
        return;
    }
    P<Rect>(t.a)->left = 0;
    P<Rect>(t.a)->top = 0;
    P<Rect>(t.a)->right = w;
    P<Rect>(t.a)->bottom = h;
    call_iface(self->save, 0x14, t.a, G<u32>(0x004fd3c4), r.a, 0x1000000u, 0u);
    if (self->frames > 1) {
        if (self->frame >= self->frames) self->frame = 0;
        rp->left = self->frame * self->w;
        rp->right = w + rp->left;
        rp->top = 0;
        rp->bottom = h;
    } else {
        *P<Rect>(r.a) = *P<Rect>(t.a);
    }
    rp->left += sx;
    rp->right += sx;
    rp->top += sy;
    rp->bottom += sy;
    call_this(0x0042b050, self->sprite, *P<Rect>(t.a), self->save, *P<Rect>(r.a), 0u);
    call_iface(G<u32>(0x004fd3c0), 0x14, P<Rect>(&self->under), self->save, t.a, 0x1000000u, 0u);
}
DECOMP_THISCALL(0x00426eb0, Cursor426_Draw);

// 004272f0: window procedure shared by the game's windows: finds the C++ object kept in
// the window's user data (GWL_USERDATA, -15h), storing it on WM_NCCREATE (1) from the
// create parameters, falling back to the parent's, and passes the message to its
// interface method 28h (the object pushed as an argument); DefWindowProcA without one.
static u32 Window_Dispatch(u32 hwnd, u32 msg, u32 wparam, P<u32> lparam) {
    u32 obj = call_import(0x00477310, hwnd, 0xffffffebu);
    if (obj == 0) {
        if (msg == 1 && lparam != 0) {
            obj = *lparam;
            call_import(0x00477314, hwnd, 0xffffffebu, obj);
        } else {
            u32 parent = call_import(0x0047729c, hwnd);
            if (parent) obj = call_import(0x00477310, parent, 0xffffffebu);
            if (obj == 0) return call_import(0x00477358, hwnd, msg, wparam, lparam);
        }
    }
    return call_iface(obj, 0x28, hwnd, msg, wparam, lparam);
}
DECOMP_STDCALL(0x004272f0, Window_Dispatch);
#pragma intrinsic(abs)
