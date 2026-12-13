// obj48_00441b40: object 48 of the game code, functions 00441b40..004421d0; where it starts: stand-in (config/files.tsv)
#include "game/functions.h"

// 00441b40: updates the controls of the dialog by the kind at +28h (or +1Ch when the flag at +8
// is set) of the global 004FD3A8: shows or hides the text window at +1D8h and enables the
// buttons at +1B8h, +1BCh and +1C0h that the flags at +1E0h and +1E1h call for.
void Dialog_UpdateControls(P<u8> self) {
    Strip_DrawFrame(*P<u32>(self + 0x1c8), 0u, 0u);
    if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) {
        ShowWindow(*P<u32>(self + 0x1d8), 0u);
        if (*P<u8>(self + 0x1e0) != 0) {
            if (*P<u32>(G<u32>(0x004fd3a8) + 0x1c) == 4) Strip_DrawFrame(*P<u32>(self + 0x1b8), 1u, 0u);
            else Strip_DrawFrame(*P<u32>(self + 0x1b8), 0u, 0u);
        }
        if (*P<u8>(self + 0x1e1) == 0) return;
        if (*P<u32>(G<u32>(0x004fd3a8) + 0x1c) == 2) Strip_DrawFrame(*P<u32>(self + 0x1bc), 1u, 0u);
        else Strip_DrawFrame(*P<u32>(self + 0x1bc), 0u, 0u);
    } else {
        if (*P<u8>(self + 0x1e0) != 0) {
            if (*P<u32>(G<u32>(0x004fd3a8) + 0x28) == 4) {
                Strip_DrawFrame(*P<u32>(self + 0x1b8), 1u, 0u);
                ShowWindow(*P<u32>(self + 0x1d8), 0u);
            } else {
                Strip_DrawFrame(*P<u32>(self + 0x1b8), 0u, 0u);
            }
        }
        if (*P<u8>(self + 0x1e1) == 0) return;
        if (*P<u32>(G<u32>(0x004fd3a8) + 0x28) == 2) {
            Strip_DrawFrame(*P<u32>(self + 0x1c0), 0u, 0u);
            Strip_DrawFrame(*P<u32>(self + 0x1bc), 1u, 0u);
            ShowWindow(*P<u32>(self + 0x1d8), 5u);
            SetFocus(*P<u32>(self + 0x1d8));
            return;
        }
        ShowWindow(*P<u32>(self + 0x1d8), 0u);
        Strip_DrawFrame(*P<u32>(self + 0x1bc), 0u, 0u);
    }
}
DECOMP_THISCALL(0x00441b40, Dialog_UpdateControls);

// 00441c80: a click (x, y packed in lparam) on a dialog with three buttons and two
// arrows: pressing button 1B0h stores the typed name and posts state 3, button 1B4h
// posts state 7, the arrows (1B8h, 1BCh, when enabled) set the selection to 4 or 2
// and redraw, and the area at 19Ch plays a sound chosen from a random number.
u32 NameDialog_OnClick(P<u8> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    u32 x = lparam & 0xffff;
    u32 y = lparam >> 16;
    if (self[0x148] != 0) {
        if ((u32)PtInRect(*P<u32>(self + 0x1b0) + 4, x, y)) {
            Strip_DrawFrame(*P<u32>(self + 0x1b0), 1u, 0u);
            Handle_Notify(0x004855e8u, 0x5015u);
            Window_ForwardRect(self, *P<Rect>(*P<u32>(self + 0x1b0) + 4));
            Sleep(0x96u);
            call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
            GetWindowTextA(*P<u32>(self + 0x1d8), G<u32>(0x004fd3a8) + 0x6c, 0x40u);
            if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) *P<u8>(G<u32>(0x004fd3a8) + 0x18) = 1;
            else *P<u8>(G<u32>(0x004fd3a8) + 0x24) = 1;
            NetSettings_Save(G<u32>(0x004fd3a8));
            Screen_SetMode(G<u32>(0x004fd378), 3u);
            return 0;
        }
        if ((u32)PtInRect(*P<u32>(self + 0x1b4) + 4, x, y)) {
            Strip_DrawFrame(*P<u32>(self + 0x1b4), 1u, 0u);
            Handle_Notify(0x004855e8u, 0x5015u);
            Window_ForwardRect(self, *P<Rect>(*P<u32>(self + 0x1b4) + 4));
            Sleep(0x96u);
            call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
            Screen_SetMode(G<u32>(0x004fd378), 7u);
            return 0;
        }
        if ((u32)PtInRect(*P<u32>(self + 0x1b8) + 4, x, y) && self[0x1e0] != 0) {
            if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) *P<u32>(G<u32>(0x004fd3a8) + 0x1c) = 4;
            else *P<u32>(G<u32>(0x004fd3a8) + 0x28) = 4;
            Dialog_UpdateControls(self);
            Handle_Notify(0x004855e8u, 0x5015u);
            DragWin_Redraw(self, *P<u32>(self + 8), 0u, 0u, 0u);
            return 0;
        }
        if ((u32)PtInRect(*P<u32>(self + 0x1bc) + 4, x, y) && self[0x1e1] != 0) {
            if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) *P<u32>(G<u32>(0x004fd3a8) + 0x1c) = 2;
            else *P<u32>(G<u32>(0x004fd3a8) + 0x28) = 2;
            Dialog_UpdateControls(self);
            Handle_Notify(0x004855e8u, 0x5015u);
            DragWin_Redraw(self, *P<u32>(self + 8), 0u, 0u, 0u);
            return 0;
        }
        if ((u32)PtInRect(self.a + 0x19c, x, y)) {
            s32 r = (s32)(crt_rand()) / 0x1fff + 0x500f;
            Sounds_Play(0x004855e8u, r, x, y, 4u);
        }
    }
    return 0;
}
DECOMP_THISCALL(0x00441c80, NameDialog_OnClick);

// the display mode (004851F4) is m
inline bool Mode_Is(u32 m) { return G<u32>(0x004851f4) == m; }

// 00441f20: when 004aa4a0 is set and the display mode is not 10, calls virtual slot
// 10h (0,0,0,0,1) and 004208f0 with 7 on the object in 004fd378, returning 0;
// otherwise hands its four arguments on to 00426a90.
u32 Obj_CloseOrDefault(P<u32> self, u32 a, u32 b, u32 c, u32 d) {
    if (G<u32>(0x004aa4a0) != 0 && !Mode_Is(10)) {
        call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
        Screen_SetMode(G<u32>(0x004fd378), 7u);
        return 0;
    }
    return Handler_Close(self, a, b, c, d);
}
DECOMP_THISCALL(0x00441f20, Obj_CloseOrDefault);

// 00441f80: key press in the name dialog (when the flag at +148h is set): Enter (0Dh) acts
// as button 1B0h (stores the typed name and posts state 3), Escape (1Bh) as button 1B4h
// (posts state 7); other keys go to DefWindowProcA.
u32 NameDialog_OnKey(P<u8> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    if (*P<u8>(self + 0x148) != 0) {
        if (wparam != 0x0d) {
            if (wparam != 0x1b) return (u32)DefWindowProcA(hwnd, msg, wparam, lparam);
            Strip_DrawFrame(*P<u32>(self + 0x1b4), 1u, 0u);
            DragWin_Redraw(self, *P<u32>(self + 8), 0u, 0u, 0u);
            Sleep(0x96u);
            call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
            Screen_SetMode(G<u32>(0x004fd378), 7u);
            return 0;
        }
        Strip_DrawFrame(*P<u32>(self + 0x1b0), 1u, 0u);
        DragWin_Redraw(self, *P<u32>(self + 8), 0u, 0u, 0u);
        Sleep(0x96u);
        call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
        GetWindowTextA(*P<u32>(self + 0x1d8), G<u32>(0x004fd3a8) + 0x6c, 0x40u);
        if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) *P<u8>(G<u32>(0x004fd3a8) + 0x18) = 1;
        else *P<u8>(G<u32>(0x004fd3a8) + 0x24) = 1;
        NetSettings_Save(G<u32>(0x004fd3a8));
        Screen_SetMode(G<u32>(0x004fd378), 3u);
    }
    return 0;
}
DECOMP_THISCALL(0x00441f80, NameDialog_OnKey);

// 00442090: for a mouse position (low and high 16 bits of lparam) inside one of the four
// button rectangles (+1B0h..+1BCh, rectangle at +4; the last two only when their
// flags +1E0h / +1E1h are set) moves to the (+68h, +6Ch) position, otherwise to (+60h,
// +64h), through virtual slot 0Ch. Returns 0.
u32 Window_UpdateHover(P<u8> self, u32 a, u32 b, u32 c, u32 lparam) {
    u32 x = lparam & 0xffff;
    u32 y = lparam >> 16;
    if ((u32)PtInRect(*P<u32>(self + 0x1b0) + 4, x, y) == 0) {
        if ((u32)PtInRect(*P<u32>(self + 0x1b4) + 4, x, y) == 0) {
            if ((u32)PtInRect(*P<u32>(self + 0x1b8) + 4, x, y) == 0 || *P<u8>(self + 0x1e0) == 0) {
                if ((u32)PtInRect(*P<u32>(self + 0x1bc) + 4, x, y) == 0 || *P<u8>(self + 0x1e1) == 0) {
                    call_virtual(self, 0x0c, *P<u32>(self + 0x60), *P<u32>(self + 0x64), 0u, 1u);
                    return 0;
                }
            }
        }
    }
    call_virtual(self, 0x0c, *P<u32>(self + 0x68), *P<u32>(self + 0x6c), 0u, 1u);
    return 0;
}
DECOMP_THISCALL(0x00442090, Window_UpdateHover);

// 00442150: message handler of the window: a system command (112h) with the "screen
// saver" command (F140h) runs 00463670; a static control's color request (133h) for
// the control at +1D8h gets text color FF5C00h, transparent background and the brush
// at +1D4h; everything else goes to DefWindowProc.
u32 Window_HandleMessage2(P<u8> self, u32 wnd, u32 msg, u32 wparam, u32 lparam) {
    switch (msg) {
    case 0x133:
        if (lparam == *P<u32>(self + 0x1d8)) {
            SetTextColor(wparam, 0xff5c00u);
            SetBkMode(wparam, 1u);
            return *P<u32>(self + 0x1d4);
        }
        break;
    case 0x112:
        if ((wparam & 0xfff0) == 0xf140) Windows_MinimizeAll();
    }
    return (u32)DefWindowProcA(wnd, msg, wparam, lparam);
}
DECOMP_THISCALL(0x00442150, Window_HandleMessage2);

struct Label {  // a text label's fields used when its text is laid out
    u8 pad0[8];
    u32 hwnd;  // +8
    u8 pad1[0xd4 - 0xc];
    s32 origin_x;  // +D4h
    s32 origin_y;  // +D8h
    u8 pad2[0xe8 - 0xdc];
    u8 dirty;  // +E8h
    u8 pad3[0xf0 - 0xe9];
    char text[0x40];  // +F0h
    Rect text_rect;  // +130h
    s32 align;  // +140h
    u8 pad4[0x14c - 0x144];
    s32 screen_x;  // +14Ch
    s32 screen_y;  // +150h
    u8 pad5[0x18c - 0x154];
    Rect bounds;  // +18Ch
    u8 pad6[0x1ac - 0x19c];
    u8 copy_back;  // +1ACh
    u8 pad7[0x1d0 - 0x1ad];
    u32 surface;  // +1D0h
};

// 004421d0: lays out a label's text: copies the background under it if asked, measures the text
// with DrawText into text_rect, then aligns text_rect inside the bounds (left, right, bottom, top).
void Label_Layout(P<Label> self) {
    self->dirty = 1;
    StackBuf area(16);
    StackBuf src(16);
    StackBuf dst(16);
    *P<Rect>(area.a) = self->bounds;
    if (self->copy_back != 0) {
        CopyRect(dst.a, area.a);
        CopyRect(src.a, area.a);
        OffsetRect(dst.a, self->origin_x, self->origin_y);
        OffsetRect(src.a, self->screen_x, self->screen_y);
        Image_Draw(self->surface, *P<Rect>(dst.a), G<u32>(0x004fd3c4), *P<Rect>(src.a), 1u);
    }
    u32 dc = Wait_Surface(self, self->hwnd);
    u32 old = (u32)SelectObject(dc, G<u32>(0x004855fc));
    self->text_rect = self->bounds;
    s32 height = (u32)DrawTextA(dc, (u32)self + 0xf0, -1, P<Rect>(&self->text_rect), 0x420u);
    SelectObject(dc, old);
    DragWin_Redraw(self, self->hwnd, dc, (u8)1, 0u);
    self->text_rect.bottom = height - 4 + self->text_rect.top;
    Rect_CenterIn(P<Rect>(&self->bounds), P<Rect>(&self->text_rect));
    switch (self->align) {
    case 0:
        OffsetRect(P<Rect>(&self->text_rect), self->bounds.right - self->text_rect.left, 0);
        return;
    case 1:
        OffsetRect(P<Rect>(&self->text_rect), self->bounds.left - self->text_rect.right, 0);
        return;
    case 2:
        OffsetRect(P<Rect>(&self->text_rect), 0, self->bounds.bottom - self->text_rect.top);
        return;
    default:
        OffsetRect(P<Rect>(&self->text_rect), 0, self->bounds.top - self->text_rect.bottom);
        return;
    }
}
DECOMP_THISCALL(0x004421d0, Label_Layout);
