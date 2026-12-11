// obj62_0044b0b0: object 62 of the game code, functions 0044b0b0..0044b4f0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 0044b0b0: maps the state at +110h to the value passed to method 1Ch: for kind 0Ch objects
// 0 -> 1, 1 -> 2, 2 -> 0; for kind 0Bh objects (unless 0044E160 of 004A98B0 says so) 4 -> 0, 5 -> 1.
static bool Obj_ApplyState(P<u8> self) {
    if (*P<u8>(*P<u32>(self + 0x40) + 0x63a) == 0xc) {
        switch (*P<s32>(self + 0x110)) {
        case 0: call_virtual(self, 0x1c, 1u); break;
        case 1: call_virtual(self, 0x1c, 2u); break;
        case 2: call_virtual(self, 0x1c, 0u);
        }
    }
    if (*P<u8>(*P<u32>(self + 0x40) + 0x63a) == 0xb) {
        if (!call_this<bool>(0x0044e160, 0x004a98b0u, self)) {
            switch (*P<s32>(self + 0x110)) {
            case 4: call_virtual(self, 0x1c, 0u); break;
            case 5: call_virtual(self, 0x1c, 1u);
            }
        }
    }
    return true;
}
DECOMP_THISCALL(0x0044b0b0, Obj_ApplyState);

// The type record of 0044b130 (kind at +63Ah) and the object (state +10Ch, target +110h).
struct TargetKind { u8 pad[0x63a]; u8 kind; };
struct TargetObj {
    u8 pad0[0x40];
    P<TargetKind> type;  // +40h
    u8 pad44[0x10c - 0x44];
    s32 state;  // +10Ch
    u32 target;  // +110h
};

// 0044b130: sets the state at +110h from the argument for the objects of kind 0Bh or in state 7
// (0 -> 5, 1 -> 4, else unchanged), or to it when the state at +10Ch is 1; then runs 00405A20.
static void Obj_SetTarget(P<TargetObj> self, u32 v) {
    if (self->type->kind == 0xb || self->state == 7) {
        if (v == 0) self->target = 5;
        else if (v == 1) self->target = 4;
    } else if (self->state == 1) {
        self->target = v;
    }
    call_this(0x00405a20, self, v);
}
DECOMP_THISCALL(0x0044b130, Obj_SetTarget);

// 0044b190: constructor of the class with vtable 00478358: its base (0041e570 with the first
// argument and 0), clears +630h, then its setup (0044b290).
struct Obj478358 {
    u32 vtable;
    u8 pad[0x62c];
    u32 field_630;
};
static P<Obj478358> Obj478358_Construct(P<Obj478358> self, u32 a, u32 b) {
    base_ctor(0x0041e570, self, a, 0u);
    self->vtable = 0x00478358;
    self->field_630 = 0;
    call_this(0x0044b290, self, a, b);
    return self;
}
DECOMP_CONSTRUCTOR(0x0044b190, Obj478358_Construct);

// 0044b200: scalar-deleting destructor: runs 0044b220, then frees the object when bit 0 of the flags is set.
// DECOMP_COMPILER_MADE M_0044b190: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Obj_0044b200_Destroy(P<u32> self, u8 flags) {
    call_this(0x0044b220, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0044b200, Obj_0044b200_Destroy);

// 0044b220: destructor of the class with vtable 00478358: frees the block at +630h,
// then its base (0041e620).
static void Obj478358_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00478358;
    if (*P<u32>(self + 0x630) != 0) {
        rt_call(0x00465cd0, *P<u32>(self + 0x630));
        *P<u32>(self + 0x630) = 0;
    }
    base_dtor(0x0041e620, self);
}
DECOMP_DESTRUCTOR(0x0044b220, Obj478358_Destroy);

static inline bool Archive_IsOpen() { return G<u32>(0x00485600) != 0; }
// The state of a stream (its ios, the virtual base: offset at [vbtable + 4], state at +8).
static inline u32 Stream_State(u32 f) { return *P<u32>(*P<u32>(*P<u32>(f) + 4) + f + 8); }

struct DataObject {  // an object loaded from "<dir><name>.dat" with its picture "<dir><name>.bmp"
    u32 vtbl;
    u8 pad0[0x48 - 4];
    char picture[0x162 - 0x48];  // +48h
    u8 loaded;  // +162h
    u8 pad1[0x63a - 0x163];
    u8 kind;  // +63Ah
};

// 0044b290: loads the object's data "<dir 004A99C8><name>.dat" (sprintf 00466d60) and names its
// picture "<dir><name>.bmp" (+48h): from the open archive ("<name>.dat", 0045cd00, a reader
// 00464490 deleted after) or else from disk through an ifstream (00463890, open 00463aa0, close
// 00463b10). Each source is read by 0041e9f0, checked by 00424e00 and virtual slot 0Ch.
static void DataObject_Load(P<DataObject> self, u32, u32 name) {
    StackBuf size(4);
    LocalObjectV file(0x5c, 0xc, 0x00463890, 0x00463a80, 0x00464620);
    StackBuf entry_name(0x108);
    StackBuf path(0x108);
    self->kind = 0;
    self->loaded = 0;
    if (name == 0) return;
    rt_call(0x00466d60, path.a, 0x0047e368u, 0x004a99c8u, name);
    rt_call(0x00466d60, (u32)self + 0x48, 0x0047e35cu, 0x004a99c8u, name);
    if (Archive_IsOpen()) {
        rt_call(0x00466d60, entry_name.a, 0x0047e354u, name);
        u32 entry = call_this(0x0045cd00, 0x00485600u, entry_name.a, size.a);
        if (entry != 0) {
            u32 r = new_object(0x5c, 0x00464490, entry, *P<u32>(size.a), 1u);
            if (r != 0 && (Stream_State(r) & 4) == 0) {
                self->loaded = call_this<bool>(0x0041e9f0, self, r);
                self->loaded = self->loaded && call_this<bool>(0x00424e00, self, r);
                self->loaded = self->loaded && call_virtual<bool>(self, 0xc, r);
                call_virtual(r + *P<u32>(*P<u32>(r) + 4), 0, 1u);
            }
            rt_call(0x00466c70, entry);
        }
    }
    if (self->loaded == 0) {
        call_this(0x00463aa0, file.a, path.a, 0x20u, G<u32>(0x00479190));
        if ((Stream_State(file.a) & 4) == 0) {
            self->loaded = call_this<bool>(0x0041e9f0, self, file.a);
            self->loaded = self->loaded && call_this<bool>(0x00424e00, self, file.a);
            self->loaded = self->loaded && call_virtual<bool>(self, 0xc, file.a);
            call_this(0x00463b10, file.a);
        }
    }
}
DECOMP_THISCALL(0x0044b290, DataObject_Load);

struct ShortPair {  // two 16-bit values read from a stream
    s16 a;
    s16 b;
};
struct PieceShape {  // a track piece's shape data
    u8 pad_0[0x630];
    P<ShortPair> points;  // +630h: first the outline, then the second list
    u8 pad_634[2];
    s16 last_point;  // +636h
    s16 last_extra;  // +638h
    u8 kind;  // +63Ah
};
struct TextStream {  // the game's istream: virtual base offset table first
    u32 offsets;
};

// 0044b4f0: reads a track piece's shape from a text stream: a name and two counts (operator>> 004649f0,
// 004646C0), that many 16-bit pairs (00464BC0) into a new list at +630h with a marker read in between,
// the marker -9 (else false), then the words that set the kind (+63Ah): tunnel/depot with a side (1-4,
// 7-10), bridge with horizontal/vertical (5, 6), points (Bh), switch (Ch), crosstrack (Dh), levelcrossing
// with four kinds (Eh-11h), station with station_h/station_v (12h, 13h); until the end of the stream or an
// empty word. True then.
static bool PieceShape_Read(P<PieceShape> self, P<TextStream> stream) {
    StackBuf count(4);
    StackBuf extra(4);
    StackBuf side(0x14);
    StackBuf marker(4);
    StackBuf word(0x14);
    StackBuf name(0x108);
    *P<u32>(marker.a) = 0;
    *P<s32>(count.a) = 0;
    *P<s32>(extra.a) = 0;
    if (self->points != 0) {
        rt_call(0x00465cd0, self->points);
        self->points = 0u;
    }
    call_this(0x004646c0, call_this(0x004646c0, call_this(0x004649f0, stream, name.a), count.a), extra.a);
    self->last_point = *P<s32>(count.a) - 1;
    if (*P<s32>(extra.a) != 0) {
        self->last_extra = *P<s32>(extra.a) + *P<s32>(count.a) - 1;
    } else {
        self->last_extra = 0;
    }
    if (*P<s32>(count.a) > 0 || *P<s32>(extra.a) > 0) {
        self->points = rt_call(0x00465ce0, (*P<s32>(extra.a) + *P<s32>(count.a)) * 4);
    }
    s32 i;
    for (i = 0; i < *P<s32>(count.a); i++) {
        call_this(0x00464bc0, call_this(0x00464bc0, stream, &self->points[i].a), &self->points[i].b);
    }
    call_this(0x00464bc0, stream, marker.a);
    if (*P<s32>(extra.a) != 0) {
        for (i = *P<s32>(count.a); i < *P<s32>(extra.a) + *P<s32>(count.a); i++) {
            call_this(0x00464bc0, call_this(0x00464bc0, stream, &self->points[i].a), &self->points[i].b);
        }
    }
    call_this(0x00464bc0, stream, marker.a);
    if (*P<s16>(marker.a) != -9) return false;
    u32 offsets = stream->offsets;  // read before the store below, as the original (its virtual base table)
    *P<u8>(word.a) = 0;
    while ((*P<u8>(*P<u32>(offsets + 4) + stream.a + 8) & 1) == 0) {
        call_this(0x004649f0, stream, word.a);
        if (*P<u8>(word.a) == 0) break;
        if (str_cmp(word.a, 0x0047f028u) == 0) {
            call_this(0x004649f0, stream, side.a);
            if (str_cmp(side.a, 0x0047f020u) == 0) {
                self->kind = 1;
            } else if (str_cmp(side.a, 0x0047f01cu) == 0) {
                self->kind = 3;
            } else if (str_cmp(side.a, 0x0047f014u) == 0) {
                self->kind = 2;
            } else if (str_cmp(side.a, 0x0047f00cu) == 0) {
                self->kind = 4;
            }
        } else if (str_cmp(word.a, 0x0047f004u) == 0) {
            call_this(0x004649f0, stream, side.a);
            if (str_cmp(side.a, 0x0047f020u) == 0) {
                self->kind = 7;
            } else if (str_cmp(side.a, 0x0047f01cu) == 0) {
                self->kind = 9;
            } else if (str_cmp(side.a, 0x0047f014u) == 0) {
                self->kind = 8;
            } else if (str_cmp(side.a, 0x0047f00cu) == 0) {
                self->kind = 10;
            }
        } else if (str_cmp(word.a, 0x0047effcu) == 0) {
            call_this(0x004649f0, stream, side.a);
            if (str_cmp(side.a, 0x0047eff0u) == 0) {
                self->kind = 5;
            } else if (str_cmp(side.a, 0x0047efe4u) == 0) {
                self->kind = 6;
            }
        } else if (str_cmp(word.a, 0x0047efdcu) == 0) {
            self->kind = 0xb;
        } else if (str_cmp(word.a, 0x0047efd4u) == 0) {
            self->kind = 0xc;
        } else if (str_cmp(word.a, 0x0047efc8u) == 0) {
            self->kind = 0xd;
        } else if (str_cmp(word.a, 0x0047efb8u) == 0) {
            call_this(0x004649f0, stream, side.a);
            if (str_cmp(side.a, 0x0047efacu) == 0) {
                self->kind = 0xe;
            } else if (str_cmp(side.a, 0x0047efa0u) == 0) {
                self->kind = 0xf;
            } else if (str_cmp(side.a, 0x0047ef94u) == 0) {
                self->kind = 0x10;
            } else if (str_cmp(side.a, 0x0047ef88u) == 0) {
                self->kind = 0x11;
            }
        } else if (str_cmp(word.a, 0x0047ef80u) == 0) {
            call_this(0x004649f0, stream, side.a);
            if (str_cmp(side.a, 0x0047ef74u) == 0) {
                self->kind = 0x12;
            } else if (str_cmp(side.a, 0x0047ef68u) == 0) {
                self->kind = 0x13;
            }
        }
        offsets = stream->offsets;
    }
    return true;
}
DECOMP_THISCALL(0x0044b4f0, PieceShape_Read);
