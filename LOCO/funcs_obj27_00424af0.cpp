// obj27_00424af0: object 27 of the game code, functions 00424af0..00424e00; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
#include <stdlib.h>

// An object that owns two sub-objects (+10h, +24h) and a buffer (+20h).
struct OwnerObj {
    u32 vtable;       // 00
    u32 f04, f08, f0c;
    u32 child;        // 10: owned object, deleted through its virtual destructor
    u32 f14;
    u8 flag18;        // 18
    u8 pad19[7];
    u32 f20;          // 20: owned buffer
    u32 child2;       // 24: owned object
    u8 pad28[10];
    u16 f32, f34;     // 32, 34
    u8 pad36[0x122];
    u16 f158;         // 158
    u8 pad15a[8];
    u8 flag162;       // 162
    u8 pad163;
    u32 f164;         // 164
};
#pragma intrinsic(abs)

// 00424af0: constructor: clears the fields, sets vtable 00477C18, then runs 00424bf0.
static P<OwnerObj> OwnerObj_Construct(P<OwnerObj> self, u32 a, u32 b, u32 /*unused*/) {
    *P<u32>(self) = 0x00477c18;
    self->child = 0;
    self->child2 = 0;
    self->f20 = 0;
    self->flag18 = 0;
    self->f158 = 0;
    self->f164 = 0;
    self->f32 = 0;
    self->f34 = 0;
    call_this(0x00424bf0, self, a, b);
    return self;
}
DECOMP_CONSTRUCTOR(0x00424af0, OwnerObj_Construct);

// 00424b40: deleting destructor of OwnerObj.
// DECOMP_COMPILER_MADE M_00424af0: VC5 makes this deleting destructor itself (with the class's vtable and its destructor 00424ba0 inlined), as the original's compiler did; this text is for compilers that don't make it themselves
static P<OwnerObj> OwnerObj_Destroy(P<OwnerObj> self, u32 flags) {
    P<u32> c = self->child;
    self->vtable = 0x00477c18;
    self->flag162 = 0;
    if (c) {
        call_virtual(c, 0, 1u);
        self->child = 0;
    }
    if (self->f20) {
        rt_call(0x00465cd0, self->f20);
        self->f20 = 0;
    }
    P<u32> c2 = self->child2;
    if (c2) {
        call_virtual(c2, 0, 1u);
        self->child2 = 0;
    }
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00424b40, OwnerObj_Destroy);

// 00424ba0: the destructor body of OwnerObj without the delete.
// DECOMP_INLINE_DESTRUCTOR: inlined in the compiler-made 00424b40, out of line here (STAND-IN reference, rule in tools/decomp_match.py destructor_head)
static void OwnerObj_Release(P<OwnerObj> self) {
    *P<u32>(self) = 0x00477c18;
    P<u32> c = self.n()->child;
    self->flag162 = 0;
    if (c) {
        call_virtual(c, 0, 1u);
        self->child = 0;
    }
    if (self->f20) {
        rt_call(0x00465cd0, self->f20);
        self->f20 = 0;
    }
    P<u32> c2 = self->child2;
    if (c2) {
        call_virtual(c2, 0, 1u);
        self->child2 = 0;
    }
}
DECOMP_DESTRUCTOR(0x00424ba0, OwnerObj_Release);

static inline bool Archive_Open() { return G<u32>(0x00485600) != 0; }

struct PieceData {
    u32 vtbl;
    u32 id;             // +4
    u8 kind;            // +8
    u8 pad9[3];
    u32 xc;
    u8 pad10[4];
    u16 x14;
    u16 x16;
    u8 x18;
    u8 pad19;
    u16 x1a;
    u16 x1c;
    u16 x1e;
    u8 pad20[8];
    u16 x28;
    u16 x2a;
    u16 x2c;
    u8 pad2e[0x38 - 0x2e];
    u32 x38;
    u32 x3c;
    s32 x40;
    s32 x44;
    char picture[0x14d - 0x48];     // +48h: "<dir><name>.bmp"
    u8 x14d;
    u8 pad14e[0x15c - 0x14e];
    s32 x15c;
    u16 x160;
    u8 loaded;                      // +162h
    u8 x163;
};
#pragma function(abs)

// 00424bf0: sets up the piece data of `id` (kind from 00446030, all state reset) and loads it from
// "<dir><name>.dat" (picture "<dir><name>.bmp" at +48h): from the open archive (0045cd00, a reader
// 00464490 deleted after) or else from disk through an ifstream; virtual slot 0Ch reads it.
static void PieceData_Load(P<PieceData> self, u32 id, u32 name) {
    StackBuf size(4);
    LocalObjectV file(0x5c, 0xc, 0x00463890, 0x00463a80, 0x00464620);
    StackBuf entry_name(0x108);
    StackBuf path(0x108);
    self->id = id;
    self->kind = call_fn<u8>(0x00446030, id);
    self->xc = 0;
    self->x38 = 0;
    self->x3c = 0;
    self->x14 = 0;
    self->x16 = 0;
    self->x160 = 1;
    self->x1a = 0;
    self->x1c = 0;
    self->x1e = 0;
    self->x28 = 0;
    self->x2a = 0;
    self->x2c = 0;
    self->x40 = -1;
    self->x44 = -1;
    self->x18 = 0;
    self->x163 = 1;
    self->loaded = 0;
    self->x14d = 0;
    self->x15c = -1;
    if (name == 0) return;
    rt_call(0x00466d60, path.a, 0x0047e368u, 0x004a99c8u, name);
    rt_call(0x00466d60, (u32)P<char>(self->picture), 0x0047e35cu, 0x004a99c8u, name);
    if (Archive_Open()) {
        rt_call(0x00466d60, entry_name.a, 0x0047e354u, name);
        u32 entry = call_this(0x0045cd00, 0x00485600u, entry_name.a, size.a);
        if (entry != 0) {
            u32 r = new_object(0x5c, 0x00464490, entry, *P<u32>(size.a), 1u);
            if (r != 0) {
                self->loaded = call_virtual<u8>(self, 0xc, r);
                call_virtual(r + *P<u32>(*P<u32>(r) + 4), 0, 1u);
            }
            rt_call(0x00466c70, entry);
        }
    }
    if (self->loaded == 0) {
        call_this(0x00463aa0, file.a, path.a, 0x20u, G<u32>(0x00479190));
        if (*P<s32>(*P<u32>(*P<u32>(*P<u32>(file.a) + 4) + file.a + 4) + 0x4c) != -1) {
            self->loaded = call_virtual<u8>(self, 0xc, file.a);
            call_this(0x00463b10, file.a);
        }
    }
}
DECOMP_THISCALL(0x00424bf0, PieceData_Load);


struct FrameSet {  // 18h bytes: a frame set of an animation
    u16 first;     // +0
    u16 last;      // +2
    u16 speed;     // +4
    u16 pad6;
    s32 sound;     // +8
    s16 next;      // +0Ch
    s16 nextAlt;   // +0Eh
    s32 value10;   // +10h
    u16 value14;   // +14h
    u8 flag16;     // +16h
    u8 flag17;     // +17h
};
struct AnimDef {
    u8 pad0[0xc];
    s32 shadowId;        // +0Ch
    u8 pad10[0x1a - 0x10];
    u16 setCount;        // +1Ah
    s16 cursorSet;       // +1Ch
    s16 cursorDefault;   // +1Eh
    P<FrameSet> sets;    // +20h
    P<u32> image;        // +24h
    u16 frameWidth;      // +28h
    u16 frameHeight;     // +2Ah
    u16 buttonFrames;    // +2Ch
    s16 buttonX;         // +2Eh
    s16 buttonY;         // +30h
    s16 hotX;            // +32h
    s16 hotY;            // +34h
    u16 pad36;
    s32 shadowX;         // +38h
    s32 shadowY;         // +3Ch
    s32 must;            // +40h
    s32 cant;            // +44h
    char file[0x14d - 0x48];  // +48h
    char name[10];       // +14Dh
    u8 nameEnd;          // +157h
    u8 pad158[4];
    s32 maxInstances;    // +15Ch
    u16 frames;          // +160h
    u16 pad162;
    u32 flags;           // +164h
};

// One line of the stream into buf (at most 104h bytes), with the stream locked around it.
static inline void Stream_GetLine(u32 stream, u32 buf) {
    u32 ios = stream + *P<s32>(*P<u32>(stream) + 4);
    if (*P<s32>(ios + 0x34) < 0) rt_call(0x00464d90, ios + 0x38);
    *P<u32>(stream + 4) += 1;
    call_this(0x00464c70, stream, buf, 0x104u, 0xau);
    ios = stream + *P<s32>(*P<u32>(stream) + 4);
    if (*P<s32>(ios + 0x34) < 0) rt_call(0x00464da0, ios + 0x38);
}

static inline bool Stream_Failed(u32 stream) {
    return (*P<u8>(*P<s32>(*P<u32>(stream) + 4) + stream + 8) & 1) != 0;
}

// 00424e00: reads an animation definition from the stream up to the end word 0047E3CC: the button
// (frames, x, y), its name (one line, 10 characters, line end cut), the hotspot, shadow id and
// offset, flags (semi transparent 400h, shadows 2), must and cannot have, max instances, the frame
// count and the frame sets (18h bytes each, after the cursor sets); skips the comment lines
// (starting with a slash) after it, then loads the picture named by the file with the last two letters replaced
// (0042a110, 0042ab10; dropped when empty) and works out the frame size. False on a bad value or
// a missing end word, and when the frame sets cannot be allocated.
static bool AnimDef_Read(P<AnimDef> self, u32 stream) {
    StackVar<u16> value;
    bool ok = true;
    s32 i;
    StackBuf word(0x108);
    StackBuf path(0x108);
    call_this(0x004649f0, stream, word.a);
    while (rt_call(0x00471480, word.a, 0x0047e3ccu) != 0 && !Stream_Failed(stream)) {
        if (rt_call(0x00471480, word.a, 0x0047e870u) == 0) {
            call_this(0x004649f0, stream, word.a);
            call_this(0x00464750, call_this<u32>(0x00464bc0, call_this<u32>(0x00464bc0, stream, &self->buttonX), &self->buttonY), &self->buttonFrames);
            if (self->buttonFrames == 0) self->buttonFrames = 3;
        } else if (rt_call(0x00471480, word.a, 0x0047e73cu) == 0) {
            Stream_GetLine(stream, word.a);
            u32 name = self.a + 0x14d;
            rt_call(0x004661f0, name, word.a + 1, 10u);
            self->nameEnd = 0;
            if (self->name[str_len(name) - 1] == '\r' || self->name[str_len(name) - 1] == '\n') self->name[str_len(name) - 1] = 0;
            if (self->name[str_len(name) - 1] == '\r' || self->name[str_len(name) - 1] == '\n') self->name[str_len(name) - 1] = 0;
        } else if (rt_call(0x00471480, word.a, 0x0047e868u) == 0) {
            call_this(0x00464bc0, stream, &self->hotX);
            call_this(0x00464bc0, stream, &self->hotY);
        } else if (rt_call(0x00471480, word.a, 0x0047e85cu) == 0) {
            call_this(0x004646c0, stream, &self->shadowId);
        } else if (rt_call(0x00471480, word.a, 0x0047e84cu) == 0) {
            call_this(0x004646c0, stream, &self->shadowX);
            call_this(0x004646c0, stream, &self->shadowY);
        } else if (rt_call(0x00471480, word.a, 0x0047e840u) == 0) {
        } else if (rt_call(0x00471480, word.a, 0x0047e82cu) == 0) {
            self->flags |= 0x400;
        } else if (rt_call(0x00471480, word.a, 0x0047e824u) == 0) {
            self->flags |= 2;
        } else if (rt_call(0x00471480, word.a, 0x0047e814u) == 0) {
            call_this(0x004646c0, call_this<u32>(0x004646c0, stream, &self->must), &self->cant);
        } else if (rt_call(0x00471480, word.a, 0x0047e804u) == 0) {
            call_this(0x00464f70, stream, &self->maxInstances);
        } else if (rt_call(0x00471480, word.a, 0x0047e7ecu) == 0) {
            call_this(0x00464750, stream, &self->frames);
            if (self->frames == 0) self->frames = 1;
        } else if (rt_call(0x00471480, word.a, 0x0047e7d4u) == 0) {
            call_this(0x00464750, stream, &self->setCount);
            if (self->setCount > 0) {
                self->sets = rt_call(0x00465ce0, self->setCount * 0x18);
                if (self->sets == 0) return false;
            }
        } else if (rt_call(0x00471480, word.a, 0x0047e7c0u) == 0 || rt_call(0x00471480, word.a, 0x0047e7a4u) == 0) {
            call_this(0x00464bc0, call_this<u32>(0x00464bc0, stream, &self->cursorSet), &self->cursorDefault);
            if (self->cursorSet != -1 && self->cursorSet >= (s32)self->setCount) ok = false;
            if (self->cursorDefault != -1 && self->cursorDefault >= (s32)self->setCount) ok = false;
            i = 0;
            if (self->setCount > 0) {
                do {
                    mem_set(self->sets.a + i * 0x18, 0, 0x18);
                    call_this(0x004649f0, stream, word.a);
                    call_this(0x00464750, stream, self->sets.a + i * 0x18);
                    call_this(0x00464750, stream, self->sets.a + i * 0x18 + 2);
                    call_this(0x00464750, stream, self->sets.a + i * 0x18 + 4);
                    call_this(0x00464750, stream, value.a);
                    *P<u8>(self->sets.a + i * 0x18 + 0x17) = *P<u8>(value.a);
                    call_this(0x004646c0, stream, self->sets.a + i * 0x18 + 8);
                    call_this(0x00464bc0, stream, self->sets.a + i * 0x18 + 0xc);
                    call_this(0x00464bc0, stream, self->sets.a + i * 0x18 + 0xe);
                    call_this(0x004646c0, stream, self->sets.a + i * 0x18 + 0x10);
                    call_this(0x00464750, stream, self->sets.a + i * 0x18 + 0x14);
                    call_this(0x00464750, stream, value.a);
                    *P<u8>(self->sets.a + i * 0x18 + 0x16) = *P<u8>(value.a);
                    if (*P<u16>(self->sets.a + i * 0x18 + 4) <= 0) *P<u16>(self->sets.a + i * 0x18 + 4) = 1;
                    if (P<FrameSet>(self->sets.a + i * 0x18)->first == P<FrameSet>(self->sets.a + i * 0x18)->last && P<FrameSet>(self->sets.a + i * 0x18)->next == i) P<FrameSet>(self->sets.a + i * 0x18)->next = -1;
                    if (P<FrameSet>(self->sets.a + i * 0x18)->first >= self->frames || P<FrameSet>(self->sets.a + i * 0x18)->last >= self->frames) ok = false;
                    if (P<FrameSet>(self->sets.a + i * 0x18)->next >= (s32)self->setCount) ok = false;
                    i++;
                } while (i < (s32)self->setCount);
            }
        } else {
            break;
        }
        call_this(0x004649f0, stream, word.a);
    }
    if (rt_call(0x00471480, word.a, 0x0047e3ccu) != 0) ok = false;
    Stream_GetLine(stream, word.a);
    while (*P<u8>(word.a) != '/' && !Stream_Failed(stream)) Stream_GetLine(stream, word.a);
    while (*P<u8>(word.a) == '/' && !Stream_Failed(stream)) Stream_GetLine(stream, word.a);
    if (str_len(self.a + 0x48) > 2) {
        str_copy(path.a, self.a + 0x48);
        str_copy(path.a + str_len(path.a) - 2, 0x0047e7a0u);
        self->image = new_object(0x20, 0x0042a110);
        if (self->image != 0) {
            call_this(0x0042ab10, self->image, path.a, 0u, 0u, 0u);
            P<u32> img = self->image;
            if (img[6] == 0 && img[7] == 0) {
                if (img != 0) call_virtual(img, 0, 1u);
                self->image = 0u;
            }
        }
        P<u32> img = self->image;
        if (img != 0 && self->buttonFrames != 0) {
            self->frameWidth = (u16)(img[2] / self->buttonFrames);
            self->frameHeight = (u16)img[3];
        }
    }
    return ok;
}
DECOMP_THISCALL(0x00424e00, AnimDef_Read);
#pragma intrinsic(abs)
