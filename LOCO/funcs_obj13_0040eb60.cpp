// obj13_0040eb60: object 13 of the game code, functions 0040eb60..0040f090; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
#include <math.h>
#include <stdlib.h>

// 0040eb60: the kind (1..4) of a command id, or 0.
static u32 CommandKind(s32 id) {
    switch (id) {
    case 0x1804:
    case 0x1806:
    case 0x1808:
        return 1;
    case 0x1866:
    case 0x1868:
    case 0x186a:
        return 2;
    case 0x186c:
    case 0x186e:
        return 3;
    case 0x1870:
    case 0x1871:
        return 4;
    default:
        return 0;
    }
}
DECOMP_CDECL(0x0040eb60, CommandKind);

// 0040ec30 / 0040ec70: set a record to its defaults.
static P<u32> Rec_Init_A(P<u32> r) {
    r[0] = 0;
    *P<u8>(r + 1) = 0;
    r[2] = 2;
    r[3] = 100;
    r[4] = 1;
    r[5] = 0;
    r[8] = 0;
    r[9] = 0;
    r[6] = 0;
    r[7] = 0;
    r[0xe] = 0;
    return r;
}
DECOMP_THISCALL(0x0040ec30, Rec_Init_A);
static void Rec_Init_B(P<u32> r) {
    r[2] = 2;
    r[0] = 0;
    *P<u8>(r + 1) = 0;
    r[3] = 100;
    r[4] = 1;
    r[5] = 0;
    r[8] = 0;
    r[9] = 0;
    r[6] = 0;
    r[7] = 0;
    r[0xe] = 0;
}
DECOMP_THISCALL(0x0040ec70, Rec_Init_B);

// 0040eca0: stops and releases the player at 14h (virtual slots 48h and 8), clears the pointer at 0 and its target, state at 10h = 1, field 38h = 0.
static void Player_Release(P<u32> r) {
    P<u32> p = r[5];
    if (p != 0) {
        rt_call(*P<u32>(*p + 0x48), p);
        rt_call(*P<u32>(*P<u32>(r[5]) + 8), r[5]);
        r[5] = 0;
    }
    if (r[0] != 0) {
        *P<u32>(r[0]) = 0;
        r[0] = 0;
    }
    r[4] = 1;
    r[0xe] = 0;
}
DECOMP_THISCALL(0x0040eca0, Player_Release);

// ---- Two-way links: a pointer field whose target points back ----

// 0040ecf0: breaks the link: clears the partner's back pointer and our own.
// Returns the old partner (0 when there was none).
static u32 Link_Clear(P<u32> self) {
    u32 partner = self[0];
    if (partner) {
        *P<u32>(partner) = 0;
        self[0] = 0;
    }
    return partner;
}
DECOMP_THISCALL(0x0040ecf0, Link_Clear);

// 0040ed10: links to a partner (or to nothing), pointing it back at us.
static u32 Link_Set(P<u32> self, u32 partner) {
    self[0] = partner;
    if (partner) *P<u32>(partner) = self;
    return partner;
}
DECOMP_THISCALL(0x0040ed10, Link_Set);

// STAND-IN FUNCTION StandIn_0040ed20_fold: INFERRED, made up (INFERRED.md, "Functions that the linker merged"). LINK keeps one of
// several identical functions, and which one depends on the size, the number of references and the place of every
// function in the link, dropped ones included. One of a set of 12 dropped functions.
// Known: nothing but the set's result. This one: 208 bytes with 1 reference to a variable, in front of 0040ed20.
#ifndef __clang__  // context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_0040ed20_fold(u32 *p) { G<u32>(0x004fd378) = 1; p[1] = 1; p[2] = 2; p[3] = 3; p[4] = 4; p[5] = 5; p[6] = 6; p[7] = 7; p[8] = 8; p[9] = 9; p[10] = 10; p[11] = 11; p[12] = 12; p[13] = 13; p[14] = 14; p[15] = 15; p[16] = 16; p[17] = 17; p[18] = 18; p[19] = 19; p[20] = 20; p[21] = 21; p[22] = 22; p[23] = 23; p[24] = 24; p[25] = 25; p[26] = 26; }
#endif

struct SoundBuf {  // a sound with a DirectSound buffer (see 0040f090)
    u32 vt;
    u8 looped;  // +4
    u8 pad5[3];
    u32 kind;  // +8
    u32 level;  // +0Ch
    s32 state;  // +10h
    u32 buffer;  // +14h (IDirectSoundBuffer)
    u8 pad18[0x38 - 0x18];
    u32 value;  // +38h
};
struct SoundDesc {  // a sound description: value at +4, the buffer description at +0Ch
    u32 p0;
    u32 value;  // +4
    u32 p8;
    u32 wave;  // +0Ch
};

// 0040ed20: creates the buffer at 14h from description `desc` through the device `dev` (method 14h;
// retried once after 004130f0 when it answers 8878000A; any other failure is reported with 0045C2E0 and
// ends). Stores the kind at 8, runs 0040f090 / 0040ef20, keeps the loop flag at 4 and the description's
// value at 38h; then plays the new buffer (method 30h with (0, 0, looped)) and sets the state at 10h to 2.
static void SoundBuf_Create(P<SoundBuf> self, u32 dev, P<SoundDesc> desc, u32 a, u32 b, u32 kind, u8 looped) {
    P<u32> slot = &self->buffer;
    if (self->buffer != 0) call_import(0x00477090, 0x0047e390u);
    if (desc->wave == 0) call_this(0x00448d60, desc);
    s32 hr = call_iface<s32>(dev, 0x14, desc->wave, slot);
    if (hr == (s32)0x8878000a) {
        call_this(0x004130f0, G<u32>(0x004fd3bc));
        hr = call_iface<s32>(dev, 0x14, desc->wave, slot);
    }
    if (hr < 0) {
        rt_call(0x0045c2e0, hr);
        return;
    }
    self->kind = kind;
    call_this(0x0040f090, self, self->level);
    call_this(0x0040ef20, self, a, b);
    self->looped = looped;
    self->value = desc->value;
    if (looped == 0) call_iface(self->buffer, 0x30, 0u, 0u, 0u);
    else call_iface(self->buffer, 0x30, 0u, 0u, 1u);
    self->state = 2;
}
DECOMP_THISCALL(0x0040ed20, SoundBuf_Create);

// 0040ee00: tells the object at 14h (virtual slot 48h) to stop, if any; state at 10h = 3.
static void Player_Stop(P<u32> self) {
    P<u32> p = self[0x14 / 4];
    if (p != 0) rt_call(*P<u32>(*p + 0x48), p);
    self[0x10 / 4] = 3;
}
DECOMP_THISCALL(0x0040ee00, Player_Stop);

struct Activator {
    u32 vtable;
    u8 looped;      // 4
    u8 pad5[0xb];
    u32 state;      // 10
    u32 buffer;     // 14: a sound buffer interface
};

// 0040ee20 (inline): true when the buffer is not playing (status bit 1 of slot 24h clear).
static inline bool Buffer_Stopped(u32 buf) {
    StackBuf status(4);
    bool stopped = false;
    call_iface(buf, 0x24, status.a);
    if ((*P<u8>(status.a) & 1) == 0) stopped = true;
    return stopped;
}

// 0040ee20: with a buffer at +14h, unless it is in state 2 and still playing: stops it (slot 34h) unless the
// state is 3, plays it (slot 30h, looping when +4 is set), then sets the state to 2.
static void Activator_Play(P<Activator> self) {
    if (self->buffer != 0) {
        if (self->state != 2 || Buffer_Stopped(self->buffer)) {
            if (self->state != 3) call_iface(self->buffer, 0x34, 0u);
            if (self->looped == 0) call_iface(self->buffer, 0x30, 0u, 0u, 0u);
            else call_iface(self->buffer, 0x30, 0u, 0u, 1u);
        }
        self->state = 2;
    }
}
DECOMP_THISCALL(0x0040ee20, Activator_Play);

// 004656b0: C runtime stream buffer check: -1 when the put area isn't full
// (+28h below +2Ch) or the get area has data (+18h below +1Ch), else 0.

// 004648e0: C runtime iostream constructor step: sets the vtable of the object's
// virtual base (found through the base table pointer at -0Ch).

// 0040eea0: is the value at offset 10h equal to 1?
static bool Obj_Field10IsOne(P<u32> self) { return self[4] == 1 ? true : false; }
DECOMP_THISCALL(0x0040eea0, Obj_Field10IsOne);
// STAND-IN FUNCTION StandIn_0040eeb0_fold: INFERRED, made up (INFERRED.md, "Functions that the linker merged"). LINK keeps one of
// several identical functions, and which one depends on the size, the number of references and the place of every
// function in the link, dropped ones included. One of a set of 12 dropped functions.
// Known: nothing but the set's result. This one: 64 bytes with 1 reference to a variable, in front of 0040eeb0.
#ifndef __clang__  // context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_0040eeb0_fold(u32 *p) { G<u32>(0x004fd378) = 1; p[1] = 1; p[2] = 2; p[3] = 3; p[4] = 4; p[5] = 5; p[6] = 6; }
#endif

struct UsableObj {
    u8 pad00[0x10];
    u32 kind;  // 10
    u32 helper;  // 14
};

// 0040eeb0: whether the object may be used: kinds 1 and 4 yes, 3 no, 2 only when its helper
// at +14h exists and its slot 24h does not report bit 0.
static bool Obj_IsUsable(P<UsableObj> self) {
    bool ok = false;
    switch (self->kind) {
    case 3:
        ok = false;
        break;
    case 2: {
        u32 h = self->helper;
        if (h != 0) {
            StackBuf b(4);
            call_iface(h, 0x24, b.a);
            if ((*P<u8>(b.a) & 1) == 0) ok = true;
        }
        break;
    }
    case 1:
    case 4:
        ok = true;
        break;
    }
    return ok;
}
DECOMP_THISCALL(0x0040eeb0, Obj_IsUsable);

struct SizedElem {
    u8 pad00[0xc];
    u32 mode;  // C
    u8 pad10[0x8];
    u32 x;  // 18
    u32 y;  // 1C
    u32 w;  // 20
    u32 h;  // 24
    u32 r28;  // 28
    u32 r2c;  // 2C
    u32 r30;  // 30
    u32 r34;  // 34
};
// 0040ef00: stores a 2-value size at 20h/24h and re-applies the position at 18h/1Ch with 0040ef20.
static void Obj_SetSizeReapply(P<SizedElem> self, u32 a, u32 b) {
    self->w = a;
    self->h = b;
    call_this(0x0040ef20, self, self->x, self->y);
}
DECOMP_THISCALL(0x0040ef00, Obj_SetSizeReapply);

// A sound placed on a w x h area (+20h, +24h): its spot at +18h, +1Ch, the buffer at +14h.
struct SoundSpot {
    u8 pad0[0x14];
    u32 buffer;     // +14 (IDirectSoundBuffer)
    s32 x;          // +18
    s32 y;          // +1C
    s32 width;      // +20
    s32 height;     // +24
};

// log2(1 / (1 - a)) * 10: the pan in decibels for a distance a (0..1) from the center (inline in
// 0040ef20; written as a function so the x87 value of a is freed before the * 100, as the original).
static inline double Log2Tenths(double a) {
    return log(G<double>(0x00477630) / (G<double>(0x00477630) - a)) / log(G<double>(0x00477640)) * G<double>(0x00477648);
}
#pragma intrinsic(abs)

// 0040ef20: places the sound at (x, y), each clamped to the area, and pans the buffer by x:
// p = (x - w/2) / (w/2) gives log2(1 / (1 - |p|)) * 10 * 100 hundredths of a decibel (10000 at
// the edge), negative left of the center (IDirectSoundBuffer::SetPan, slot 40h).
static void Sound_SetSpot(P<SoundSpot> self, s32 x, s32 y) {
    if (x < 0) x = 0;
    s32 w = self->width;
    if (w != 0 && x > w) x = w - 1;
    if (y < 0) y = 0;
    s32 h = self->height;
    if (h != 0 && y > h) y = h - 1;
    self->x = x;
    self->y = y;
    double pan;
    if (w != 0 && h != 0) {
        s32 half = w >> 1;
        double p = ((double)x - (double)half) / (double)half;
        if (p != G<double>(0x00477628)) {
            if (fabs(p) == G<double>(0x00477630)) pan = G<double>(0x00477638);
            else pan = Log2Tenths(fabs(p)) * G<double>(0x00477650);
            if (p < G<double>(0x00477628)) pan = -pan;
        } else pan = G<double>(0x00477628);
    } else pan = G<double>(0x00477628);
    if (self->buffer != 0) call_iface(self->buffer, 0x40, (s32)pan);
}
DECOMP_THISCALL(0x0040ef20, Sound_SetSpot);
#pragma function(abs)

// 0040f040: stores four values at 28h/2Ch/30h/34h and re-applies with 0040f090 using the field at 0Ch.
static void Obj_SetRectReapply(P<SizedElem> self, u32 a, u32 b, u32 c, u32 d) {
    self->r28 = a;
    self->r2c = b;
    self->r30 = c;
    self->r34 = d;
    call_this(0x0040f090, self, self->mode);
}
DECOMP_THISCALL(0x0040f040, Obj_SetRectReapply);

// 0040f070: stores a value at 8 and re-applies with 0040f090 using the field at 0Ch.
// DECOMP_PLAIN
static void Obj_SetAndReapply(P<u32> self, u32 a) {
    u32 c = self[3];
    self[2] = a;
    call_this(0x0040f090, self, c);
}
DECOMP_THISCALL(0x0040f070, Obj_SetAndReapply);

// A sound with a DirectSound buffer: kind at +8 picks one of four level factors (+28h..+34h).
struct SoundLevel {
    u8 pad0[8];
    u32 kind;       // +8
    u32 level;      // +C
    u8 pad10[4];
    u32 buffer;     // +14 (IDirectSoundBuffer)
    u8 pad18[0x28 - 0x18];
    u32 factor[4];  // +28
};
#pragma intrinsic(abs)

// 0040f090: sets the sound's level (0..100 after the kind's factor and 0.01) and the buffer's
// volume in hundredths of a decibel: -10000 at or below 0, 0 from 100, else
// 1 - exp((255 - 2.55 * v) * ln(10000) / 255) (IDirectSoundBuffer::SetVolume, slot 3Ch).
static void Sound_SetLevel(P<SoundLevel> self, u32 level) {
    double v;
    self->level = level;
    switch (self->kind) {
    case 1: v = (double)(u64)(self->factor[0] * level); break;
    case 2: v = (double)(u64)(self->factor[1] * level); break;
    case 3: v = (double)(u64)(self->factor[2] * level); break;
    case 4: v = (double)(u64)(self->factor[3] * level); break;
    default: v = (double)(u64)(self->factor[2] * level); break;
    }
    v = v * G<double>(0x00477658);
    double volume;
    if (v <= G<double>(0x00477628)) volume = G<double>(0x00477660);
    else if (v >= G<double>(0x00477650)) volume = G<double>(0x00477628);
    else volume = -(exp((G<double>(0x00477670) - v * G<double>(0x00477668)) * G<double>(0x00477678)) - G<double>(0x00477630));
    s32 db = (s32)volume;
    if (self->buffer != 0) call_iface(self->buffer, 0x3c, db);
}
DECOMP_THISCALL(0x0040f090, Sound_SetLevel);
