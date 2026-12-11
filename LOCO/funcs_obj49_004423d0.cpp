// obj49_004423d0: object 49 of the game code, functions 004423d0..004427d0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 004423d0: paints a scrolling caption (text at +0F0h) that bounces around the
// frame rectangle at +18Ch: draws the background strip when present (+1ACh), moves the text
// rectangle (+130h) one step in the current direction (+140h: 0 left, 1 right, 2 up,
// 3 down), draws the text clipped to it and turns round when the rectangle reaches
// the frame's edge. Other messages go to the base handler (00422ea0).
static u32 Caption_OnPaint(P<u8> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    if (self[0xe8] == 0 || wparam != 0x50) return call_this(0x00422ea0, self, hwnd, msg, wparam, lparam);
    StackBuf frameb(16), srcb(16), dstb(16), clipb(16);
    *P<Rect>(frameb.a) = *P<Rect>(self + 0x18c);
    if (self[0x1ac] != 0) {
        call_import(0x00477354, dstb.a, frameb.a);
        call_import(0x00477354, srcb.a, frameb.a);
        call_import(0x00477374, dstb.a, *P<u32>(self + 0xd4), *P<u32>(self + 0xd8));
        call_import(0x00477374, srcb.a, *P<u32>(self + 0x14c), *P<u32>(self + 0x150));
        call_this(0x0042b050, *P<u32>(self + 0x1d0), *P<Rect>(dstb.a), G<u32>(0x004fd3c4), *P<Rect>(srcb.a), 1u);
    }
    u32 hdc = call_this(0x00426b00, self, *P<u32>(self + 8));
    switch (*P<u32>(self + 0x140)) {
    case 0: call_import(0x00477374, self.a + 0x130, 0xffffffffu, 0u); break;
    case 1: call_import(0x00477374, self.a + 0x130, 1u, 0u); break;
    case 2: call_import(0x00477374, self.a + 0x130, 0u, 0xffffffffu); break;
    default: call_import(0x00477374, self.a + 0x130, 0u, 1u); break;
    }
    P<s32> text(self.a + 0x130);
    call_import(0x0047726c, clipb.a, text.a, self.a + 0x18c);
    u32 oldfont = call_import(0x0047703c, hdc, G<u32>(0x004855fc));
    u32 oldmode = call_import(0x00477064, hdc, 1u);
    u32 oldcolor = call_import(0x00477060, hdc, 0x32c8fau);
    if (*P<s32>(self + 0x130) < *P<s32>(self + 0x18c)) call_import(0x00477348, hdc, self.a + 0xf0, 0xffffffffu, clipb.a, 0x22u);
    else if (*P<s32>(self + 0x134) < *P<s32>(self + 0x190)) call_import(0x00477348, hdc, self.a + 0xf0, 0xffffffffu, clipb.a, 0x28u);
    else if (*P<s32>(self + 0x13c) > *P<s32>(self + 0x198)) call_import(0x00477348, hdc, self.a + 0xf0, 0xffffffffu, clipb.a, 0x20u);
    else call_import(0x00477348, hdc, self.a + 0xf0, 0xffffffffu, clipb.a, 0x20u);
    call_import(0x00477064, hdc, oldmode);
    call_import(0x0047703c, hdc, oldfont);
    call_import(0x00477060, hdc, oldcolor);
    call_this(0x00426b90, self, *P<u32>(self + 8), hdc, 1u, 0u);
    call_this(0x00454c30, *P<u32>(self + 0x1c4), 0u, 0u);
    if (text[0] >= *P<s32>(self + 0x194) && *P<u32>(self + 0x140) == 1) {
        *P<u32>(self + 0x140) = 2;
        call_this(0x004421d0, self);
    } else if (*P<s32>(self + 0x13c) <= *P<s32>(self + 0x190) && *P<u32>(self + 0x140) == 2) {
        *P<u32>(self + 0x140) = 0;
        call_this(0x004421d0, self);
    } else if (*P<s32>(self + 0x138) <= *P<s32>(self + 0x18c) && *P<u32>(self + 0x140) == 0) {
        *P<u32>(self + 0x140) = 3;
        call_this(0x004421d0, self);
    } else if (*P<s32>(self + 0x134) >= *P<s32>(self + 0x198) && *P<u32>(self + 0x140) == 3) {
        *P<u32>(self + 0x140) = 1;
        call_this(0x004421d0, self);
    }
    call_this(0x00426b70, self, *P<Rect>(self.a + 0x18c));
    return 0;
}
DECOMP_THISCALL(0x004423d0, Caption_OnPaint);

// 004426d0: fills the entry from a source record: its value (+0), byte +3Ah, the two
// names at +0Ch and +19h (to +05h and +12h), the value at +4 (to +32h), byte +39h
// (to +36h) and the value at +8 (to +48h).
static void Entry_FillFrom(P<u8> self, P<u8> src) {
    *P<u32>(self) = *P<u32>(src);
    *P<u8>(self + 4) = *P<u8>(src + 0x3a);
    str_copy(self + 5, src + 0xc);
    str_copy(self + 0x12, src + 0x19);
    *P<u32>(self + 0x32) = *P<u32>(src + 4);
    *P<u8>(self + 0x36) = *P<u8>(src + 0x39);
    *P<u32>(self + 0x48) = *P<u32>(src + 8);
}
DECOMP_THISCALL(0x004426d0, Entry_FillFrom);

// 00442750: copies an entry from another entry of the same layout: the value at +0,
// byte +4, the names at +5 and +12h, the value at +32h, byte +36h and the value at +48h.
static void Entry_CopyFrom(P<u8> self, P<u8> src) {
    *P<u32>(self) = *P<u32>(src);
    *P<u8>(self + 4) = *P<u8>(src + 4);
    str_copy(self + 5, src + 5);
    str_copy(self + 0x12, src + 0x12);
    *P<u32>(self + 0x32) = *P<u32>(src + 0x32);
    *P<u8>(self + 0x36) = *P<u8>(src + 0x36);
    *P<u32>(self + 0x48) = *P<u32>(src + 0x48);
}
DECOMP_THISCALL(0x00442750, Entry_CopyFrom);
#pragma pack(1)
struct EntrySrc {  // the record 004426d0 fills (the source here)
    u32 value;  // +0
    u8 kind;  // +4
    char nameA[0xd];  // +5
    char nameB[0x20];  // +12h
    u32 f32;  // +32h
    u8 f36;  // +36h
    u8 pad[0x48 - 0x37];
    u32 f48;  // +48h
};
struct EntryDst {  // the entry record
    u32 value;  // +0
    u32 f4;  // +4
    u32 f8;  // +8
    char nameA[0xd];  // +0Ch
    char nameB[0x20];  // +19h
    u8 f39;  // +39h
    u8 f3a;  // +3Ah
};
#pragma pack()

// 004427d0: fills the entry from a source record (see 004426d0, the other direction).
static void Entry_CopyFrom_c7(P<EntryDst> self, P<EntrySrc> src) {
    self->value = src->value;
    self->f3a = src->kind;
    str_copy((u32)P<char>(self->nameA), (u32)P<char>(src->nameA));
    str_copy((u32)P<char>(self->nameB), (u32)P<char>(src->nameB));
    self->f4 = src->f32;
    self->f39 = src->f36;
    self->f8 = src->f48;
}
DECOMP_THISCALL(0x004427d0, Entry_CopyFrom_c7);
