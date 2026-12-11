// obj58_00448d60: object 58 of the game code, functions 00448d60..004491d0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"


struct SoundSlot {
    u8 pad0[9];
    u8 loaded;          // 9
    u8 padA[2];
    u32 buffer;         // C: the sound buffer interface
    u8 pad10[8];
    u8 name[0x108];     // 18
    s32 tries;          // 120
    u8 pad124[4];
    u8 stream;          // 128
};

// 00448d60: loads the sound of the file name at +18h into a buffer object (+0Ch): counts the attempt (+120h),
// done when +0Ch is already set; reads the file (00413660), makes the buffer (00413070 with a 14h-byte
// description: flags CAh, 80CAh when +128h is set; failing when the format has under 8 bits), locks it
// (slot 2Ch), copies the sound data in, unlocks it (slot 4Ch), frees the file data and sets +9.
static bool Sound_Load(P<SoundSlot> self) {
    StackBuf len(4);
    StackBuf data(4);
    StackBuf desc(0x14);
    StackBuf info(0x20);
    *P<u32>(data.a) = 0;
    *P<u32>(len.a) = 0;
    if (G<u32>(0x004fd3bc) == 0) return false;
    self->tries = self->tries + 1;
    if (self->buffer != 0) return true;
    self->loaded = 0;
    mem_set(info.a, 0, 0x20);
    if (rt_call(0x00413660, P<u8>(&self->name[0]), info.a) != 0) return false;
    if (*P<u32>(info.a + 0x1c) == 0) return false;
    mem_set(desc.a, 0, 0x14);
    *P<u32>(desc.a) = 0x14;
    *P<u32>(desc.a + 4) = 0xca;
    if (self->stream != 0) *P<u32>(desc.a + 4) = 0x80ca;
    *P<u32>(desc.a + 8) = *P<u32>(info.a + 0x18);
    *P<u32>(desc.a + 0x10) = info.a + 4;
    s32 hr;
    if (*P<u16>(info.a + 0x12) >= 8) hr = call_this(0x00413070, G<u32>(0x004fd3bc), desc.a, P<u32>(&self->buffer), 0u);
    else hr = (s32)0x80004001;
    if (hr != 0) {
        rt_call(0x0045c2e0, hr);
        return false;
    }
    hr = call_iface(self->buffer, 0x2c, 0u, 0u, data.a, len.a, 0u, 0u, 2u);
    if (hr != 0) return false;
    mem_copy(*P<u32>(data.a), *P<u32>(info.a + 0x1c), *P<u32>(len.a));
    call_iface(self->buffer, 0x4c, *P<u32>(data.a), *P<u32>(len.a), 0u, 0u);
    if (*P<u32>(info.a + 0x1c) != 0) rt_call(0x00466c70, *P<u32>(info.a + 0x1c));
    self->loaded = 1;
    return true;
}
DECOMP_THISCALL(0x00448d60, Sound_Load);

// 00448ee0: drops one use of the counter at +120h; when it reaches 0 and the object at +0Ch is
// not flagged (+8 == 1), releases it (method 48h, then delete through slot 8). Always true.
static bool Obj_Unuse(P<u32> self) {
    if (*P<s32>(self + 0x120 / 4) > 0) self[0x120 / 4] = self[0x120 / 4] - 1;
    if (self[0x120 / 4] == 0) {
        P<u32> sub = self[3];
        if (sub.a != 0 && *P<u8>(self.a + 8) != 1) {
            u32 slot = *P<u32>(sub) + 0x48;
            call_import(slot, sub);
            P<u32> again = self[3];
            u32 slot2 = *P<u32>(again) + 8;
            call_import(slot2, again);
            self[3] = 0;
        }
    }
    return true;
}
DECOMP_THISCALL(0x00448ee0, Obj_Unuse);

// 00448f30: constructor of the text-entry class with vtable 00478280: its base (0040cfa0 with
// the 2nd, 3rd and 5th arguments), the capacity at +5Ch, kind 8 at +4, a text buffer of
// capacity+1 bytes at +60h (00465ce0) holding the empty string, the flag at +58h cleared and the
// 4th argument at +64h.
struct TextEntry {
    u32 vtable;
    u32 kind;
    u8 pad[0x50];
    u8 active;
    u8 pad2[3];
    u32 capacity;
    P<u8> text;
    u32 field_64;
};
static P<TextEntry> TextEntry_Construct(P<TextEntry> self, u32 capacity, u32 a, u32 b, u32 c, u32 d) {
    base_ctor(0x0040cfa0, self, a, b, d);
    self->capacity = capacity;
    self->vtable = 0x00478280;
    self->kind = 8;
    self->text = rt_call(0x00465ce0, capacity + 1);
    if (self->text != 0) str_copy(self->text, 0x004851d0u);
    self->active = 0;
    self->field_64 = c;
    return self;
}
DECOMP_CONSTRUCTOR(0x00448f30, TextEntry_Construct);

// 00448fe0: scalar-deleting destructor: runs 00449000, then frees the object when bit 0 of the flags is set.
// DECOMP_COMPILER_MADE M_00448f30: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Obj_00448fe0_Destroy(P<u32> self, u8 flags) {
    call_this(0x00449000, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00448fe0, Obj_00448fe0_Destroy);

// 00449000: destructor of the class with vtable 00478280: frees the block at +60h,
// then its base (0040d040).
static void Obj478280_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00478280;
    if (*P<u32>(self + 0x60) != 0) {
        rt_call(0x00465cd0, *P<u32>(self + 0x60));
        *P<u32>(self + 0x60) = 0;
    }
    base_dtor(0x0040d040, self);
}
DECOMP_DESTRUCTOR(0x00449000, Obj478280_Destroy);

// The text field object of 00449070 / 004490e0: buffer size at +5Ch, buffer at +60h.
struct TextField {
    u8 unknown[0x5c];
    u32 size;
    P<s8> buf;
};

// 00449070: copies `text` into the buffer (at most `size` characters, 004661f0), ends it
// there, and turns it to upper case (00467710 on each character, last first). Returns
// the buffer.
static u32 Text_SetUpper(P<TextField> self, u32 text) {
    rt_call(0x004661f0, self->buf, text, self->size);
    self->buf[self->size] = 0;
    for (s32 i = (s32)str_len(text) - 1; i >= 0; i--) {
        s8 up = (s8)rt_call(0x00467710, (s32)self->buf[i]);
        self->buf[i] = up;
    }
    return self->buf;
}
DECOMP_THISCALL(0x00449070, Text_SetUpper);

// 004490d0: the value at +60h.
static u32 Obj_Field60(P<u32> self) { return self[0x60 / 4]; }
DECOMP_THISCALL(0x004490d0, Obj_Field60);

// 004490e0: the length of the text at +60h.
static u32 Text_Length(P<u8> self) {
    return str_len(*P<u32>(self + 0x60));
}
DECOMP_THISCALL(0x004490e0, Text_Length);

// 00449100: a typed character for the text entry: backspace (8) or '.' (2Eh) removes the last
// character, a printable one (20h to 7Eh) is appended if there is room; either way the
// redraw method (slot 20h) runs and then (as the original does) the click sound 004479d0 follows.
// Anything else returns at once. Returns false if the entry isn't active, else true.
static inline void TextEntry_AddChar(P<TextEntry> self, u32 ch) {
    u32 len;
    if (ch == 8 || ch == 0x2e) {
        len = str_len(self->text);
        if (len != 0) {
            self->text[len - 1] = 0;
            goto redraw;
        }
    } else {
        len = str_len(self->text);
        if (ch < 0x20 || ch > 0x7e) return;
        if (len < self->capacity) {
            self->text[len] = (u8)ch;
            self->text[len + 1] = 0;
        redraw:
            call_virtual(self, 0x20);
        }
    }
    call_this(0x004479d0, 0x004855e8u, 0x5460u, *P<u32>(self.a + 8), *P<u32>(self.a + 0xc), 4u);
}
static bool TextEntry_Char(P<TextEntry> self, u32 ch) {
    if (self->active == 0) return false;
    TextEntry_AddChar(self, ch);
    return true;
}
DECOMP_THISCALL(0x00449100, TextEntry_Char);

// 00449190: when the flag at +56h is set, calls 0040D2F0 and, if that gave false, the mode byte
// at +58h is 1 and the counter at +50h is a multiple of 3, runs method 20h. True when the flag was set.
static bool Obj_TickEvery3(P<u32> self) {
    if (*P<u8>(self.a + 0x56) == 0) return false;
    bool r = call_this<bool>(0x0040d2f0, self);
    if (!r && *P<u8>(self.a + 0x58) == 1 && *P<s32>(self + 0x50 / 4) % 3 == 0) call_virtual(self, 0x20);
    return true;
}
DECOMP_THISCALL(0x00449190, Obj_TickEvery3);
#pragma pack(1)
struct Label {
    u8 _0[8];
    s32 left, top, right, bottom;     // +08
    u8 _18[0x24 - 0x18];
    u32 owner;                        // +24
    u8 _28[0x48 - 0x28];
    s16 state;                        // +48
    u8 _4a[0x56 - 0x4a];
    u8 shown;                         // +56
    u8 _57;
    u8 formatted;                     // +58
    u8 _59[3];
    u32 text_len;                     // +5C
    u32 text;                         // +60
    u32 font;                         // +64
};
#pragma pack()
static void Label_Draw(P<Label> self) {
    StackBuf dc(4);
    StackBuf rc(16);
    if (self->owner != 0) {
        u32 view = *P<u32>(self->owner + 0x40);
        if (view != 0 && self->shown != 0 && *P<u32>(*P<u32>(view + 0x10) + 0x1c) != 0) {
            u32 buf = rt_call(0x00465ce0, self->text_len + 2);
            if (buf != 0) {
                call_this(0x0040d340, self);
                P<Rect> r = rc.a;
                P<Rect> box = self.a + 8;
                *r = *box;
                r->left += 4;
                if (self->state == 2) call_import(0x00477374, rc.a, 0u, -2);
                u32 surf = *P<u32>(*P<u32>(*P<u32>(self->owner + 0x40) + 0x10) + 0x1c);
                if (call_iface(surf, 0x44, dc.a) == 0) {
                    u32 oldMode = call_import(0x00477064, *P<u32>(dc.a), 1u);
                    u32 oldColor;
                    if (self->state == 3) oldColor = call_import(0x00477060, *P<u32>(dc.a), 0x808080u);
                    else oldColor = call_import(0x00477060, *P<u32>(dc.a), 0x202020u);
                    u32 oldFont = call_import(0x0047703c, *P<u32>(dc.a), self->font);
                    if (G<u8>(0x00485264) != 0 && self->formatted != 0 && self->owner == G<u32>(0x004fd3e0)) {
                        rt_call(0x00466d60, buf, 0x0047ef64u, self->text);
                        call_import(0x00477348, *P<u32>(dc.a), buf, -1, rc.a, 0x24u);
                        G<u8>(0x00485264) = 0;
                    } else {
                        call_import(0x00477348, *P<u32>(dc.a), self->text, -1, rc.a, 0x24u);
                        G<u8>(0x00485264) = 1;
                    }
                    call_import(0x00477064, *P<u32>(dc.a), oldMode);
                    call_import(0x00477060, *P<u32>(dc.a), oldColor);
                    call_import(0x0047703c, *P<u32>(dc.a), oldFont);
                    call_iface(*P<u32>(*P<u32>(*P<u32>(self->owner + 0x40) + 0x10) + 0x1c), 0x68, *P<u32>(dc.a));
                }
                rt_call(0x00465cd0, buf);
            }
        }
    }
}
DECOMP_THISCALL(0x004491d0, Label_Draw);
