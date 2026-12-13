// obj14_0040f1c0: object 14 of the game code, functions 0040f1c0..00410280; where it starts: stand-in (config/files.tsv)
#include "game/functions.h"

// 0040f1c0: constructor of the class with vtable 00477680: its base (00413ab0 with a, b),
// the vtable, clears its fields, sets -0Ah at +11Ch and empties the rectangle at +115Ch.
struct Obj477680 {
    u32 vtbl;
    u8 pad0[0x11c - 4];
    s32 f11c;
    u32 f120;
    u32 f124;
    u8 pad1[0x12c - 0x128];
    u8 f12c;
    u8 f12d;
    u8 pad2[0x130 - 0x12e];
    u32 f130;
    u32 f134;
    u8 pad3[0x14c - 0x138];
    u32 f14c;
    u32 f150;
    u32 f154;
    u32 f158;
    u32 f15c;
    u8 pad4[0x1154 - 0x160];
    u32 f1154;
    u32 f1158;
    u8 rect[0x116c - 0x115c];
    u32 f116c;
    u32 f1170;
};
P<Obj477680> Obj477680_Construct(P<Obj477680> self, u32 a, u32 b) {
    base_ctor(Obj477898_Init, self, a, b);
    self->vtbl = 0x00477680;
    self->f150 = 0;
    self->f12c = 0;
    self->f12d = 0;
    self->f124 = 0;
    self->f134 = 0;
    self->f130 = 0;
    self->f14c = 0;
    self->f11c = 0xfffffff6;
    self->f1158 = 0;
    self->f116c = 0;
    self->f1170 = 0;
    self->f1154 = 0;
    SetRectEmpty((u32)self + 0x115c);
    return self;
}
DECOMP_CONSTRUCTOR(0x0040f1c0, Obj477680_Construct);
// DECOMP_COMPILER_MADE M_0040f1c0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
P<u32> Obj_Delete_0040f290(P<u32> self, u32 flags) {
    Obj_Dtor_477680(self);
    if (flags & 1) crt_delete(self);
    return self;
}
DECOMP_THISCALL(0x0040f270, Obj_Delete_0040f290);
void Obj_Dtor_477680(P<u32> self) {
    self[0] = 0x00477680;
    base_dtor(Obj477898_Destroy, self);
}
DECOMP_DESTRUCTOR(0x0040f290, Obj_Dtor_477680);

struct SurfaceDesc {  // a 7Ch-byte surface description
    u32 size;
    u32 flags;  // +4
    u32 height;  // +8
    u32 width;  // +0Ch
    u32 pad10[0x12];
    u32 rgb_bits;  // +58h
    u32 pad5c[3];
    u32 caps;  // +68h
    u32 pad6c[4];
};
struct OpenWin {
    u32 vtable;
    u32 pad4;
    u32 hwnd;  // +8
    u8 pad0c[0x118 - 0xc];
    s32 x118;  // +118h
    s32 x11c;  // +11Ch
    s32 x120;  // +120h
    u32 timer;  // +124h
    u32 item;  // +128h
    u8 pad12c;
    u8 flag12d;  // +12Dh
    u8 pad12e[0x148 - 0x12e];
    u16 color;  // +148h
    u16 pad14a;
    u32 buffer;  // +14Ch
};

// 0040f2a0: opens the window: 00413d10, 0040f6a0, virtual slot 18h, ShowWindow(1), SetFocus, a 50 ms timer
// (id 7Ah, kept at 124h); resets the counter at 118h..128h (16, -10, 160, item 1) and runs 0040fe50. When there
// is no buffer at 14Ch yet, asks the device at 485440 (slot 18h) to create one from a 7Ch-byte description
// (type 7, 196 x 216, flags 840h); on success picks the value 6B94h (when the answer's field at +58h is 7C00h)
// or D714h into 148h and runs 0040f980 with the item at 128h.
void Win_Open(P<OpenWin> self) {
    u32 hwnd = self->hwnd;
    Window_Open(self);
    Panel_Setup(self);
    call_virtual(self, 0x18);
    ShowWindow(hwnd, 1u);
    SetFocus(hwnd);
    self->timer = (u32)SetTimer(hwnd, 0x7au, 0x32u, 0u);
    self->flag12d = 0;
    self->x118 = 0x10;
    self->x11c = -10;
    self->x120 = 0xa0;
    self->item = 1;
    Credits_Load(self);
    if (self->buffer == 0) {
        SurfaceDesc desc;
        mem_set(P<SurfaceDesc>(&desc), 0, 0x7c);
        desc.size = 0x7c;
        desc.caps = 0x840;
        desc.width = 0xd8;
        desc.height = 0xc4;
        desc.flags = 7;
        if (call_iface(G<u32>(0x00485440), 0x18, P<SurfaceDesc>(&desc), P<u32>(&self->buffer), 0u) == 0) {
            if (desc.rgb_bits == 0x7c00) {
                self->color = 0x6b94;
            } else {
                self->color = 0xd714;
            }
            Credits_DrawPage(self, self->item);
        }
    }
}
DECOMP_THISCALL(0x0040f2a0, Win_Open);

struct FadeWin {
    u8 pad000[0x8];
    u32 hwnd;  // 8
    u8 pad00c[0x10c];
    s32 shown;  // 118
    s32 speed;  // 11C
    s32 value;  // 120
    u8 pad124[0x4];
    s32 item;  // 128
};
// 0040f3c0: one step of the counter at 11Ch..128h: speeds up (+2 while below 15); while positive adds the speed to the value at 120h, and when that would pass 1000 restarts (118h = 0, speed -10, 120h = 0), moves to the next item at 128h (0040f980; back to item 1 when there is none), then stores the value / 10 at 118h, runs 00410280 and 00414c20.
void Fade_Step(P<FadeWin> self) {
    if (self->speed < 0xf) self->speed = self->speed + 2;
    s32 speed = self->speed;
    if (speed > 0) {
        s32 v = self->value;
        if (v < 1000 - speed) {
            self->value = v + speed;
        } else {
            s32 next = self->item + 1;
            self->shown = 0;
            self->speed = -10;
            self->value = 0;
            self->item = next;
            if ((s8)Credits_DrawPage(self, next) == 0) {
                self->item = 1;
                Credits_DrawPage(self, 1u);
            }
        }
        self->shown = self->value / 10;
        FadeScreen_Draw(self);
        FloatWin_Redraw(self, self->hwnd, 0u, 0u);
    }
}
DECOMP_THISCALL(0x0040f3c0, Fade_Step);

// 0040f480: closes the window: 00414290(1), 00413c10; when the flag at 12Ch is set releases the object at 134h (virtual slot 8), deletes the one at 1158h, releases the one at 116Ch; kills the timer (124h), clears 12Dh and releases the object at 14Ch (its slot 8, called with itself as the argument).
void Win_Close(P<u8> self) {
    FloatWindow_SetPointerOwner(self, 1u);
    Window_HideFloating(self);
    if (self[0x12c] != 0) {
        call_virtual(*P<u32>(self + 0x134), 0x08);
        P<u32> deleted = *P<u32>(self + 0x1158);
        *P<u32>(self + 0x134) = 0;
        if (deleted != 0) call_virtual(deleted, 0x00, 1u);
        P<u32> released = *P<u32>(self + 0x116c);
        *P<u32>(self + 0x1158) = 0;
        if (released != 0) {
            call_virtual(released, 0x08);
            *P<u32>(self + 0x116c) = 0;
        }
        self[0x12c] = 0;
    }
    KillTimer(*P<u32>(self + 8), *P<u32>(self + 0x124));
    P<u32> com = *P<u32>(self + 0x14c);
    self[0x12d] = 0;
    if (com != 0) {
        rt_call(*P<u32>(*com + 8), com);
        *P<u32>(self + 0x14c) = 0;
    }
}
DECOMP_THISCALL(0x0040f480, Win_Close);

// 0040f510: creates a window of fixed size 248 x 232 (icon 65h stored at 150h); true on success. The desktop rectangle is read and passed to 00425a50 with the fixed one (as the original does).
bool Window_CreateFixed(P<u8> self, u32 arg) {
    StackBuf desk(16);
    StackBuf fixed(16);
    u32 icon = (u32)LoadIconA(*P<u32>(self + 4), 0x65u);
    *P<u32>(self + 0x150) = icon;
    GetClientRect((u32)GetDesktopWindow(), desk.a);
    P<s32> f(fixed.a);
    f[0] = 0;
    f[2] = 0xf8;
    f[1] = 0;
    f[3] = 0xe8;
    Rect_CenterIn(desk.a, fixed.a);
    u8 ok = (u8)SurfaceWindow_Create(self, 0u, arg, f[0], f[1], f[2] - f[0], f[3] - f[1], 0u, *P<u32>(self + 0x150), 0u, 0x86000000u, 0u, 0u);
    return ok != 0 ? true : false;
}
DECOMP_THISCALL(0x0040f510, Window_CreateFixed);

// 0040f5c0: lays out the active floating window (byte +12Ch): runs 004140a0, fits the
// rectangle (0, 0, w, h) of the picture at +134h (size at +14h, +16h) to the desktop's client
// rectangle (00425a50) and places the window at +8 there; then sets the rectangle at +138h to
// (15, 20, 241, 218) and the one at +115Ch to the size of the object at +1158h, moved to the
// first one's corner.
void Window_LayoutFloating(P<u8> self) {
    if (*P<u8>(self + 0x12c) != 0) {
        StackBuf fit(16);
        StackBuf desk(16);
        Window_ReadRect(self);
        GetClientRect((u32)GetDesktopWindow(), desk.a);
        P<s32> f(fit.a);
        P<u8> pic = *P<u32>(self + 0x134);
        f[0] = 0;
        f[2] = (u32)*P<u16>(pic + 0x14);
        f[1] = 0;
        f[3] = (u32)*P<u16>(pic + 0x16);
        Rect_CenterIn(desk.a, fit.a);
        SetWindowPos(*P<u32>(self + 8), 0u, f[0], f[1], f[2] - f[0], f[3] - f[1], 0x90u);
        SetRect(self + 0x138, 0xfu, 0x14u, 0xf1u, 0xdau);
        P<u8> obj = *P<u32>(self + 0x1158);
        SetRect(self + 0x115c, 0u, 0u, *P<u32>(obj + 8), *P<u32>(obj + 0xc));
        OffsetRect(self + 0x115c, *P<s32>(self + 0x138), *P<s32>(self + 0x13c));
    }
}
DECOMP_THISCALL(0x0040f5c0, Window_LayoutFloating);

// 0040f6a0: once (byte +12Ch): looks up the object 3DAFh in the table 004855E8 (00446EA0), keeps
// it at +134h and its slot-4 result at +130h, builds a 20h-byte object (0042A110) at +1158h,
// sets it up (0042A850 with D8h, C4h; 0042AA90 with 9) and sets the flag.
struct Panel {
    u8 pad0[0x12c];
    u8 ready;  // +12Ch
    u32 f130;  // +130h
    u32 f134;  // +134h
    u8 pad1[0x1158 - 0x138];
    u32 child;  // +1158h
};
void Panel_Setup(P<Panel> self) {
    if (self->ready == 1) return;
    self->f134 = Text_GetByPointer(0x004855e8u, 0x3dafu);
    self->f130 = call_virtual(self->f134, 4, 0u, 0u);
    self->child = new_object(0x20, Ctor_477d28);
    Surface_Create(self->child, 0xd8u, 0xc4u, 0u, 0u, 0u);
    Surface_Fill(self->child, 9u, 0u);
    self->ready = 1;
}
DECOMP_THISCALL(0x0040f6a0, Panel_Setup);

// ---- More small ones ----

// True while the global mode at 4851F4 is 10.
static inline bool ModeIs10() { return G<u32>(0x004851f4) == 10; }

// 0040f760: window message step: refuses (returns 0) while the object at 4AA4A0 exists and the mode at 4851F4 is not 10; otherwise passes the message on to 00414b80.
u32 Win_ForwardUnlessBusy(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    if (G<u32>(0x004aa4a0) != 0 && !ModeIs10()) return 0;
    return Window_OnMessageC(self, a, b, c, d);
}
DECOMP_THISCALL(0x0040f760, Win_ForwardUnlessBusy);

// 0040f7a0: window message step: while the flag at 12Dh is clear defer to 00422ea0; otherwise clear it, call virtual slot 4, post 5015 to the table at 4855E8 (00447930), return 0.
u32 Win_DeactivateOrForward(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    if (self[0x12d] == 0) return Forward_Import477358(self, a, b, c, d);
    self[0x12d] = 0;
    call_virtual(self, 0x04);
    Handle_Notify(0x004855e8u, 0x5015u);
    return 0;
}
DECOMP_THISCALL(0x0040f7a0, Win_DeactivateOrForward);

// 0040f7f0: window message step: when the flag at 12Dh is set, clears it, calls virtual slot 4 and posts 5015 to the table at 4855E8 (00447930). Returns 0.
u32 Win_DeactivateIfActive(P<u8> self, u32, u32, u32, u32) {
    if (self[0x12d] != 0) {
        self[0x12d] = 0;
        call_virtual(self, 0x04);
        Handle_Notify(0x004855e8u, 0x5015u);
    }
    return 0;
}
DECOMP_THISCALL(0x0040f7f0, Win_DeactivateIfActive);

// 0040f820: clears the flag at 12Dh and calls virtual slot 4. Returns 0 (4 unused message arguments).
u32 Win_Deactivate(P<u8> self, u32, u32, u32, u32) {
    self[0x12d] = 0;
    call_virtual(self, 0x04);
    return 0;
}
DECOMP_THISCALL(0x0040f820, Win_Deactivate);

// 0040f840: passes the message on to 00414a80 only while the flag at 12Dh is set.
u32 Win_ForwardIfActive(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    if (self[0x12d] == 0) return 0;
    return Window_OnMessageA(self, a, b, c, d);
}
DECOMP_THISCALL(0x0040f840, Win_ForwardIfActive);

// 0040f870: when active (flag at 12Dh) and the argument equals the value at 8, calls 0040f3c0. Returns 0.
u32 Win_HandleIfMatch(P<u8> self, s32 id, u32, u32, u32) {
    if (self[0x12d] != 0 && id == *P<s32>(self + 8)) Fade_Step(self);
    return 0;
}
DECOMP_THISCALL(0x0040f870, Win_HandleIfMatch);
#pragma pack(1)
struct Panel_u5b {
    u32 vtbl;
    u32 f4;
    u32 f8;                 // +08
    u8 _c[0x38 - 0xc];
    u32 target;             // +38
    u8 _3c[0x90 - 0x3c];
    u32 x;                  // +90
    u8 _94[4];
    u32 y;                  // +98
    u8 _9c[0x104 - 0x9c];
    s32 area_left, area_top, area_right, area_bottom;   // +104
    u8 _114[0x12c - 0x114];
    u8 shown;               // +12C
    u8 drawn;               // +12D
    u8 _12e[2];
    u32 image;              // +130
};
#pragma pack()
// 0040f890: redraws the panel when shown (+12Ch): marks it drawn (+12Dh), draws the image at +130h
// from the area at +104h onto the target (+38h) in a box of the area's size, then 00410280, virtual
// slot 0Ch with the position (+90h, +98h) and 00414c20 with +8.
void Panel_Redraw(P<Panel_u5b> self, u32 /*unused*/) {
    if (self->shown != 0) {
        if (self->drawn == 0) self->drawn = 1;
        u32 img = self->image;
        if (self->drawn != 0) {
            Rect box;
            // STAND-IN (not the original's form; the real one, maybe a Rect class with a constructor, is
            // unknown). Never runs. The original keeps the box's four stores in its frame; VC5 does that only
            // for a local whose address reaches a call somewhere in the function, even dead code.
            if (0) IsRectEmpty(&box);
            box.left = 0;
            box.top = 0;
            box.right = self->area_right - self->area_left;
            box.bottom = self->area_bottom - self->area_top;
            Image_Draw(img, *P<Rect>(self.a + 0x104), self->target, box, 0u);
        }
        FadeScreen_Draw(self);
        call_virtual(self, 0xc, self->x, self->y, 0u, 1u);
        FloatWin_Redraw(self, self->f8, 0u, (u8)0);
    }
}
DECOMP_THISCALL(0x0040f890, Panel_Redraw);
// 0040f980 Credits_DrawPage. The forms it needs:
// the strchr result in its own local q, scanned and copied back to p (the page counter then takes ESI with
// the function's zero, and the null test is `test edi,edi`); the first character named before the line count;
// the Blt rectangle and the color key as ONE 20-byte local (the frame packer orders by weight per byte, and
// only together do they land where the original has them: rectangle -2Ch, key -1Ch, throw -18h, this -14h).
// 0040f980: clears the credits surface at +14Ch to the color at +148h, finds page `page` of the
// credits text at +154h ('*' separates pages; a missing page throws), takes an optional "<n>" picture
// number into +1154h, centers the page vertically in 13 lines and draws it with the picture
// (+116Ch image, +1170h bitmap, +1174h rectangle). Returns false for an empty page.
struct CreditsPage { u8 pad0[0x148]; u16 color; u8 pad14a[2]; u32 surface; u8 pad150[0x1154 - 0x150]; s32 picture;
    u8 pad1158[0x116c - 0x1158]; u32 image; u32 bitmap; Rect area; };
bool Credits_DrawPage(P<CreditsPage> self, u32 page) {
    /*@this:P<CreditsPage>:self*/
    Handle_Notify(0x004855e8u, 0x5597u);
    StackBuf fx(0x64);
    StackBuf area(20);  // +0 the rectangle (Blt, then DrawText), +10h the color key
    u32 color = self->color;
    *P<u32>(fx.a) = 0x64;
    *P<u32>(fx.a + 0x50) = color;
    *P<u32>((area.a + 16)) = color;
    call_iface(self->surface, 0x74, 8u, (area.a + 16));
    *P<s32>(area.a) = 0;
    *P<s32>(area.a + 4) = 0;
    *P<s32>(area.a + 8) = 0xd8;
    *P<s32>(area.a + 12) = 0xc4;
    call_iface(self->surface, 0x14, area.a, 0u, 0u, 0x1000400u, fx.a);
    StackBuf text(0x1000);
    mem_set(text.a, 0, 0x1000);
    try {
        u32 p = (u32)self + 0x154;
        for (u32 n = 0; n < page; n++) {
            u32 q = (u32)crt_strchr(p, 0x2a);
            if (q == 0) throw str_ptr(0x0047e3ac);
            while ((*P<u8>(q) == '*' || *P<u8>(q) == '\n') && q < (u32)self + 0x1154) q++;
            p = q;
        }
        str_copy(text.a, p);
        if (*P<u8>(text.a) == '<' && (u32)crt_strchr(text.a, 0x3e) != 0) {
            StackBuf number(0x1000);
            str_copy(number.a, text.a);
            *P<u8>(number.a) = ' ';
            *P<u8>((u32)crt_strchr(number.a, 0x3e)) = 0;
            self->picture = crt_atoi(number.a);
            StackBuf rest(0x1000);
            str_copy(rest.a, (u32)crt_strchr(text.a, 0x3e) + 1);
            str_copy(text.a, rest.a);
        } else {
            self->picture = 0;
        }
        if ((u32)crt_strchr(text.a, 0x2a) != 0) *P<u8>((u32)crt_strchr(text.a, 0x2a)) = 0;
    } catch (char* message) {
    }
    if (*P<u8>(text.a) == 0) return false;
    StackBuf out(0x1000);
    *P<u8>(out.a) = G<u8>(0x004851d0);
    mem_set(out.a + 1, 0, 0xfff);
    u32 lines = 0;
    u8 c = *P<u8>(text.a);
    for (u32 q = text.a; c != 0; c = *P<u8>(++q)) if (c == '\n') lines++;
    u32 pad = 0;
    if (lines < 13) {
        u32 half = (13 - lines) / 2;
        if (half != 0) {
            mem_set(out.a, '\n', half);
            pad = half;
        }
    }
    *P<u8>(out.a + pad) = 0;
    str_cat(out.a, text.a);
    if (self->image != 0) {
        call_virtual(self->image, 8);
        self->image = 0;
    }
    if (self->picture != 0) {
        u32 img = Text_GetByPointer(0x004855e8u, self->picture);
        self->image = img;
        if (img != 0) {
            self->bitmap = call_virtual(img, 4, 0u, 0u);
            SetRect(P<Rect>(&self->area), 0u, 0u, (u32)*P<u16>(self->image + 0x14), (u32)*P<u16>(self->image + 0x16));
            OffsetRect(P<Rect>(&self->area), (0xd8 - (s32)*P<u16>(self->image + 0x14)) / 2,
                (0xc4 - (s32)*P<u16>(self->image + 0x16)) / 2);
        } else {
            self->picture = 0;
        }
    }
    if (self->picture != 0) {
        Image_Draw(self->bitmap, *P<Rect>(&self->area), self->surface,
            Rect(0, 0, *P<u16>(self->image + 0x14), *P<u16>(self->image + 0x16)), 0u);
    }
    call_iface(self->surface, 0x44, PARAM_ADDR(page, 0));
    u32 oldColor = (u32)SetTextColor(page, 0xff5c00u);
    u32 oldMode = (u32)SetBkMode(page, 1u);
    u32 oldFont = (u32)SelectObject(page, G<u32>(0x004855f4));
    *P<s32>(area.a) = 0;
    *P<s32>(area.a + 4) = 0;
    *P<s32>(area.a + 8) = 0xd8;
    *P<s32>(area.a + 12) = 0xc4;
    DrawTextA(page, out.a, -1, area.a, 5u);
    SelectObject(page, oldFont);
    SetBkMode(page, oldMode);
    SetTextColor(page, oldColor);
    call_iface(self->surface, 0x68, page);
    return true;
}
DECOMP_THISCALL(0x0040f980, Credits_DrawPage);
// STAND-IN FUNCTION StandIn_0040fe50_fold: INFERRED, made up (INFERRED.md, "Functions that the linker merged"). LINK keeps one of
// several identical functions, and which one depends on the size, the number of references and the place of every
// function in the link, dropped ones included. One of a set of 12 dropped functions.
// Known: nothing but the set's result. This one: 80 bytes with 2 references to a variable, in front of 0040fe50.
// context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_0040fe50_fold(u32 *p) { G<u32>(0x004fd378) = 1; G<u32>(0x004fd37c) = 2; p[1] = 1; p[2] = 2; p[3] = 3; p[4] = 4; p[5] = 5; p[6] = 6; p[7] = 7; }
// end of context only

// ---- 0040fe50: the credits text read line by line (inline istream::getline) ----

// Whether the resource pack (00485600) is open.
static inline bool CreditsPack_IsOpen() { return G<u32>(0x00485600) != 0; }
// Locks a stream's ios (its lock count +34h, the lock +38h; 00464d90).
static inline void Ios_Lock(u32 ios) {
    if (*P<s32>(ios + 0x34) < 0) crt_mtlock(ios + 0x38);
}
// istream::getline(buf, 1000h, '\n') as the headers inline it: lock, count the call (+4), get
// (00464c70), unlock (00410260).
static inline void Stream_GetLine(u32 s, u32 buf) {
    Ios_Lock(*P<u32>(*P<u32>(s) + 4) + s);
    *P<u32>(s + 4) += 1;
    IStream_Get(s, buf, 0x1000u, 10u);
    Lock_Leave(*P<u32>(*P<u32>(s) + 4) + s);
}

// 0040fe50: reads "<dir>credits\Credits.dat" (from the resource pack through a memory stream when it
// holds it, else from the file) into the credits text (+154h, 1000h bytes): each line up to the end
// marker (0047E3CC, compared by 00471480) or the end of the stream, each followed by 0047E3C8. In the
// file's loop the stream's lock is a call (00410240): the compiler stopped inlining there.
void Credits_Load(P<u8> self) {
    u32 text = self + 0x154;
    mem_set(text, 0, 0x1000);
    StackBuf path(0x105);
    *P<u8>(path.a) = G<u8>(0x004851d0);
    mem_set(path.a + 1, 0, 0x104);
    bool loaded = false;
    LocalObjectV file(0x5c, 0xc, 0x00463890, 0x00463a80, 0x00464620);
    StackBuf line(0x108);
    StackVar<u32> size;
    u32 s = 0;
    crt_sprintf(path.a, 0x0047e3d0u, 0x004a99c8u, 0x0047e3d8u, 0x0047e3e4u);
    if (CreditsPack_IsOpen()) {
        u32 entry = ResourceFile_Load(0x00485600u, path.a + str_len(0x004a99c8u), size.a);
        if (entry != 0) {
            s = new_object(0x5c, 0x00464490, entry, *P<u32>(size.a), 1u);
            if (s != 0) {
                *P<u8>(text) = 0;
                Stream_GetLine(s, line.a);
                while (crt_stricmp(line.a, 0x0047e3ccu) != 0 &&
                       (*P<u8>(*P<u32>(*P<u32>(s) + 4) + s + 8) & 1) == 0) {
                    str_cat(text, line.a);
                    str_cat(text, 0x0047e3c8u);
                    Stream_GetLine(s, line.a);
                }
                loaded = true;
                call_virtual(s + *P<u32>(*P<u32>(s) + 4), 0, 1u);
            }
            crt_free(entry);
        }
    }
    if (!loaded) {
        IFStream_Open(file.a, path.a, 0x20u, G<u32>(0x00479190));
        *P<u8>(text) = 0;
        Stream_GetLine(file.a, line.a);
        while (crt_stricmp(line.a, 0x0047e3ccu) != 0 &&
               (*P<u8>(*P<u32>(*P<u32>(file.a) + 4) + file.a + 8) & 1) == 0) {
            str_cat(text, line.a);
            str_cat(text, 0x0047e3c8u);
            Lock_Enter(*P<u32>(*P<u32>(file.a) + 4) + file.a);
            *P<u32>(file.a + 4) += 1;
            IStream_Get(file.a, line.a, 0x1000u, 10u);
            Lock_Leave(*P<u32>(*P<u32>(file.a) + 4) + file.a);
        }
        IFStream_Close(file.a);
    }
}
DECOMP_THISCALL(0x0040fe50, Credits_Load);

// 00410240 / 00410260: when the count at 34h is negative, calls the critical-section step on the structure at +38h.
void Lock_Enter(P<u8> p) {
    if (*P<s32>(p + 0x34) < 0) crt_mtlock(p + 0x38);
}
DECOMP_CDECL(0x00410240, Lock_Enter);
void Lock_Leave(P<u8> p) {
    if (*P<s32>(p + 0x34) < 0) crt_mtunlock(p + 0x38);
}
DECOMP_CDECL(0x00410260, Lock_Leave);
#pragma pack(1)
struct FadeScreen {
    u8 pad0[0x38];
    u32 surface;          // +38h
    u8 pad1[0x118 - 0x3c];
    s32 step;             // +118h
    u8 pad2[0x138 - 0x11c];
    s32 x, y;             // +138h
    u8 pad3[0x14c - 0x140];
    u32 picture;          // +14Ch
    u8 pad4[0x1158 - 0x150];
    u32 board;            // +1158h
    Rect area;            // +115Ch
};
#pragma pack()

// 00410280: copies the picture area at +115Ch into the surface +38h through 0042b050 of
// +1158h; while the step +118h is within 3 thirds of 10h..54h, blits the D8h x C4h
// picture +14Ch at +138h/+13Ch onto the surface and repeats the copy (flag 400h) once per
// third the step is outside 10h..54h (at most 3).
void FadeScreen_Draw(P<FadeScreen> self) {
    P<Rect> area = &self->area;
    Image_Draw(self->board, *P<Rect>(area), self->surface, Rect(0, 0, self->area.right - self->area.left, self->area.bottom - self->area.top), 1u);
    s32 step = self->step;
    if (step < 0x10) {
        if ((0x10 - step) / 3 > 3) return;
    } else if (step > 0x54) {
        if ((step - 0x54) / 3 > 3) return;
    }
    if ((0x10 - step) / 3 >= 3) return;
    {
    StackBuf dst(16);
    StackBuf src(16);
    SetRect(dst.a, 0u, 0u, 0xd8u, 0xc4u);
    OffsetRect(dst.a, self->x, self->y);
    SetRect(src.a, 0u, 0u, 0xd8u, 0xc4u);
    call_iface(self->surface, 0x14, dst.a, self->picture, src.a, 0x1008000u, 0u);
    }
    step = self->step;
    if (step < 0x10) {
        s32 q = (0x10 - step) / 3;
        s32 n = q < 3 ? q : 3;
        s32 w = self->area.right - self->area.left;
        s32 h = self->area.bottom - self->area.top;
        Rect r = { 0, 0, w, h };
        for (s32 i = 0; i < n; i++)
            Image_Draw(self->board, *P<Rect>(area), self->surface, r, 0x400u);
    } else if (step > 0x54) {
        s32 q = (step - 0x54) / 3;
        s32 n = q < 3 ? q : 3;
        s32 w = self->area.right - self->area.left;
        s32 h = self->area.bottom - self->area.top;
        Rect r = { 0, 0, w, h };
        for (s32 i = 0; i < n; i++)
            Image_Draw(self->board, *P<Rect>(area), self->surface, r, 0x400u);
    }
}
DECOMP_THISCALL(0x00410280, FadeScreen_Draw);
