// obj12_0040e600: object 12 of the game code, functions 0040e600..0040e950; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 0040e600: constructor of the class with vtable 00477610: its base (00424af0 with a, 0,
// 1), then its setup (0040e690 with a, b).
static P<u8> Obj477610_Construct(P<u8> self, u32 a, u32 b) {
    base_ctor(0x00424af0, self, a, 0u, 1u);
    *P<u32>(self) = 0x00477610;
    call_this(0x0040e690, self, a, b);
    return self;
}
DECOMP_CONSTRUCTOR(0x0040e600, Obj477610_Construct);
// DECOMP_COMPILER_MADE M_0040e600: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Obj_Delete_0040e680(P<u32> self, u32 flags) {
    call_this(0x0040e680, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0040e660, Obj_Delete_0040e680);

// 0040e680 / 0040f290: sets the vtable, then continues with the base step.
static void Obj_Dtor_477610(P<u32> self) {
    *P<u32>(self) = 0x00477610;
    base_dtor(0x00424ba0, self);
}
DECOMP_DESTRUCTOR(0x0040e680, Obj_Dtor_477610);
// DECOMP_VARARGS 0x00477370: wsprintfA, declared once as varargs (the original keeps it in a register)

struct SceneryObject {
    u32 vtbl;
    u8 pad4[0x48 - 4];
    char picture[0x162 - 0x48];     // +48h: "<dir><name>.bmp"
    u8 loaded;                      // +162h
    u8 pad163[0x7a8 - 0x163];
    u16 x7a8;
    u16 x7aa;
};

static inline bool Archive_Open() { return G<u32>(0x00485600) != 0; }

// 0040e690: loads the object `name` ("<dir><name>.dat", picture "<dir><name>.bmp" at +48h): from the
// open archive (0045cd00, a reader 00464490 deleted after) or else from disk through an ifstream
// (open 00463aa0, close 00463b10); each source is read by virtual slot 0Ch and checked by 00424e00.
static void SceneryObject_Load(P<SceneryObject> self, u32, u32 name) {
    StackBuf size(4);
    LocalObjectV file(0x5c, 0xc, 0x00463890, 0x00463a80, 0x00464620);
    StackBuf entry_name(0x108);
    StackBuf path(0x108);
    *P<u32>(size.a) = 0;
    self->x7a8 = 0;
    self->x7aa = 0;
    self->loaded = 0;
    if (name == 0) return;
    rt_call(0x00466d60, path.a, 0x0047e368u, 0x004a99c8u, name);
    rt_call(0x00466d60, (u32)P<char>(self->picture), 0x0047e35cu, 0x004a99c8u, name);
    if (Archive_Open()) {
        rt_call(0x00466d60, entry_name.a, 0x0047e354u, name);
        u32 entry = call_this(0x0045cd00, 0x00485600u, entry_name.a, size.a);
        if (entry != 0) {
            u32 r = new_object(0x5c, 0x00464490, entry, *P<u32>(size.a), 1u);
            if (r != 0) {
                self->loaded = call_virtual<bool>(self, 0xc, r);
                self->loaded = self->loaded && call_this<bool>(0x00424e00, self, r);
                call_virtual(r + *P<u32>(*P<u32>(r) + 4), 0, 1u);
            }
            rt_call(0x00466c70, entry);
        }
    }
    if (self->loaded == 0) {
        call_this(0x00463aa0, file.a, path.a, 0x20u, G<u32>(0x00479190));
        if (*P<s32>(*P<u32>(*P<u32>(*P<u32>(file.a) + 4) + file.a + 4) + 0x4c) != -1) {
            self->loaded = call_virtual<bool>(self, 0xc, file.a);
            self->loaded = self->loaded && call_this<bool>(0x00424e00, self, file.a);
            call_this(0x00463b10, file.a);
        }
    }
}
DECOMP_THISCALL(0x0040e690, SceneryObject_Load);

// 0040e8b0: runs two steps on the sub-object at +0Ch.
// DECOMP_COMPILER_MADE ifstream: VC5 makes this (ifstream's destructor with its virtual base ios, ??_Difstream) where a local ifstream is destroyed, as the original's compiler did; this text is for compilers that don't make it themselves
static void Obj_SubStreamSteps(P<u8> self) {
    call_this(0x00463a80, self + 0xc);
    call_this(0x00464620, self + 0xc);
}
DECOMP_THISCALL(0x0040e8b0, Obj_SubStreamSteps);

// 0040e8d0: reads the stored number pair from a text stream: skips when its error bit (4) is
// set, otherwise reads a field into a temporary buffer (004649f0), two 16-bit values into
// +7A8h and +7AAh (00464750) and a last value (004646c0); true when that last value is -9.
// Always finishes through 0040e950.
static u8 Obj_ReadPair(P<u8> self, P<u32> stream) {
    StackBuf last(4);
    StackBuf text(0x108);
    *P<u32>(last.a) = 0;
    u8 ok = 0;
    if ((*P<u8>(*P<u32>(*stream + 4) + 8 + stream.a) & 4) == 0) {
        ok = 1;
        call_this(0x004646c0, call_this(0x00464750, call_this(0x00464750, call_this(0x004649f0, stream, text.a), self + 0x7a8), self + 0x7aa), last.a);
        if (*P<s32>(last.a) != -9) ok = 0;
    }
    call_this(0x0040e950, self);
    return ok;
}
DECOMP_THISCALL(0x0040e8d0, Obj_ReadPair);

// The open archive (00485600) has data.
static inline bool Archive_HasData() { return G<u32>(0x00485600) != 0; }
// The ios state of a stream (the virtual base: offset at [vbtable + 4], state at +8).
static inline u32 Stream_Status(u32 f) { return *P<u32>(*P<u32>(*P<u32>(f) + 4) + f + 8); }
static inline u8 Stream_Bits(u32 f) { return *P<u8>(*P<u32>(*P<u32>(f) + 4) + f + 8); }

// 0040e950: clears the two tables of 200 point pairs at +168h and +488h and reads 160 of each
// (four shorts a step: a[i].x, a[i].y, b[i].x, b[i].y) from "<dir>trains\train.dat", from
// the open archive (0045cd00, reader 00464490) or else from disk (ifstream 00463970). False
// if the file is missing or short.
struct ShortPair { s16 x, y; };
struct TrainTables {
    u8 pad0[0x168];
    ShortPair a[200];   // +168h
    ShortPair b[200];   // +488h
};
static bool TrainTables_Load(P<TrainTables> self) {
    mem_set(P<ShortPair>(self->a), 0, 800);
    mem_set(P<ShortPair>(self->b), 0, 800);
    u32 stream = 0;
    bool ok = true;
    u32 data = 0;
    StackBuf size(4);
    StackBuf path(256);
    *P<u32>(size.a) = 800;
    rt_call(0x00466d60, path.a, 0x0047e374u, 0x004a99c8u, 0x0047e37cu, 0x0047e384u);
    if (Archive_HasData()) {
        data = call_this(0x0045cd00, 0x00485600u, path.a + str_len(0x004a99c8u), size.a);
        if (data != 0) stream = new_object(0x5c, 0x00464490, data, *P<u32>(size.a), 1u);
    }
    if (stream == 0) stream = new_object(0x5c, 0x00463970, path.a, 0xa0u, G<u32>(0x00479190), 1u);
    if (stream != 0 && Stream_Status(stream) == 0) {
        for (s32 i = 0; i < 0xa0; i++) {
            call_this(0x00464bc0, stream, &self->a[i].x);
            if ((Stream_Bits(stream) & 6) != 0) { ok = false; break; }
            call_this(0x00464bc0, stream, &self->a[i].y);
            if ((Stream_Bits(stream) & 6) != 0) { ok = false; break; }
            call_this(0x00464bc0, stream, &self->b[i].x);
            if ((Stream_Bits(stream) & 6) != 0) { ok = false; break; }
            call_this(0x00464bc0, stream, &self->b[i].y);
            if ((Stream_Bits(stream) & 6) != 0) { ok = false; break; }
        }
    } else {
        ok = false;
    }
    if (stream != 0) call_virtual(stream + *P<u32>(*P<u32>(stream) + 4), 0, 1u);
    if (data != 0) rt_call(0x00466c70, data);
    return ok;
}
DECOMP_THISCALL(0x0040e950, TrainTables_Load);
