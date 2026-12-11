// obj54_00445f70: object 54 of the game code, functions 00445f70..00446340; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

// The 16384-entry table object of 00445f70: a member at +18h (0045CA10), the first table at +2Ch
// whose entries point at the matching slots of the second (+10030h, 4001h entries).
struct Table16K {
    u32 vtable;
    u32 f4, f8, fc, f10;  // +4
    u8 pad14[4];
    u8 member[0x14];  // +18h
    P<u32> first[0x4000];  // +2Ch
    u32 pad1002c;
    u32 second[0x4001];  // +10030h
};

// 00445f70: constructor of the 16384-entry table object (vtable 00478270; member 0045CA10 at +18h): clears
// the second table (+10030h) and points each entry of the first (+2Ch) at the second's matching slot.
static P<u8> Table16K_Init(P<u8> obj) {
    member_ctor(0x0045ca10, obj + 0x18);
    *P<u32>(obj) = 0x00478270;
    P<Table16K> self = obj;
    mem_set(P<u32>(&self->second[0]), 0, 0x10004);
    for (u32 i = 0; i < 0x4000; i++) self->first[i] = P<u32>(&self->second[i]);
    self->f10 = 0;
    self->fc = 0;
    self->f8 = 0;
    self->f4 = 0;
    return obj;
}
DECOMP_CONSTRUCTOR(0x00445f70, Table16K_Init);

// 00445fc0: scalar-deleting destructor that runs 00445fe0 first.
// DECOMP_COMPILER_MADE M_00445f70 M_00445fe0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> ObjB_Destroy(P<u32> self, u8 flags) {
    call_this(0x00445fe0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00445fc0, ObjB_Destroy);

// 00445fe0: destructor of the table object (vtable 00478270): empties it (00446340),
// then destroys the list at +18h (0045ca20).
static void Table478270_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00478270;
    call_this(0x00446340, self);
    member_dtor(0x0045ca20, self + 0x18);
}
DECOMP_DESTRUCTOR(0x00445fe0, Table478270_Destroy);

// 00446030: bits 10-17 of v as a byte when below 16, else 0. Returns a
// byte (callers read AL only).
static u8 PackedValueFilter(s32 v) {
    u8 k = (u8)(v >> 10);
    if (k < 0x10) return k;
    return 0;
}
DECOMP_CDECL(0x00446030, PackedValueFilter);

struct Resources {  // the game's resource manager (004855E8)
    u32 p0;
    u32 fonts[5];       // +4..+14h
    u32 file;           // +18h: the resource file (0045caa0)
    u8 pad1c[0x28 - 0x1c];
    s32 x28;            // +28h
    u8 pad2c[0x11030 - 0x2c];
    s32 textState[0x3c01]; // +11030h: per text id 400h..4000h, -1 when missing
    u8 pad[0x241b8 - 0x11030 - 0x3c01 * 4];
    u32 language;       // +241B8h
};

static inline bool IsSet(u32 v) { return v != 0; }
static inline bool ModeIs10() { return G<u32>(0x004851f4) == 10; }

// 00446050: starts the resources: DirectDraw (0045b500), the resource file named in the ini
// file (DIRECTORIES / ResFile), the five Arial fonts (+4..+14h), the text tables (0041f7e0,
// 0041f970) and the pictures 5000h..6060h (00446cc0), then loads the texts 400h..4000h
// (until the game mode is 10): ids 100-500 come from the language's range first (+241B8h),
// each found text goes to 00446840 and a missing one marks its slot at +11030h with -1.
static bool Resources_Init(P<Resources> self) {
    if (!call_fn<bool>(0x0045b500)) return false;
    StackBuf path(0x104);
    call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047e214u, 0x0047ed9cu, 0x004851d0u, path.a, 0x104u);
    call_this(0x0045caa0, P<u32>(&self->file), path.a);
    if (!IsSet(self->file)) return false;
    StackBuf face(0x34);
    str_copy(face.a, 0x0047ed94u);
    self->fonts[0] = call_import(0x00477084, 0xcu, 0u, 0u, 0u, 800u, 0u, 0u, 0u, 1u, 0u, 0u, 2u, 0u, face.a);
    self->fonts[1] = call_import(0x00477084, 0xeu, 0u, 0u, 0u, 700u, 0u, 0u, 0u, 1u, 0u, 0u, 2u, 0u, face.a);
    self->fonts[2] = call_import(0x00477084, 0x10u, 0u, 0u, 0u, 700u, 0u, 0u, 0u, 1u, 0u, 0u, 2u, 0u, face.a);
    self->fonts[3] = call_import(0x00477084, 0x18u, 0u, 0u, 0u, 700u, 0u, 0u, 0u, 1u, 0u, 0u, 2u, 0u, face.a);
    self->fonts[4] = call_import(0x00477084, 0x14u, 0u, 0u, 0u, 900u, 0u, 0u, 0u, 1u, 0u, 0u, 2u, 0u, face.a);
    call_this(0x0041f7e0, 0x004a99b0u, 0x0047e29cu);
    call_this(0x0041f970, 0x004a99b0u);
    StackBuf start(4);
    rt_call(0x00466af0, start.a);
    call_this(0x00446cc0, self, 0x5000u, 0x6060u);
    s32 found = 0;
    StackBuf text(0x108);
    s32 id = 0x400;
    P<s32> state = P<s32>(&self->textState[0]);
    for (; id <= 0x4000; id++, state++) {
        if (ModeIs10()) break;
        s32 sid;
        if (id < 100 || id > 500) {
            sid = id;
        } else {
            switch (self->language) {
            case 0: sid = id; break;
            case 1: sid = id + 0x6cfc; break;
            case 2: sid = id + 0x652c; break;
            case 4: sid = id + 0x6338; break;
            case 5: sid = id + 0x6144; break;
            case 6: sid = id + 0x6914; break;
            case 7: sid = id + 0x6720; break;
            case 8: sid = id + 0x6ef0; break;
            case 9: sid = id + 0x6b08; break;
            default: sid = id; break;
            }
        }
        s32 n = call_import(0x0047738c, call_import(0x004770cc, 0u), sid, text.a, 0x104u);
        if (sid != id && n == 0) n = call_import(0x0047738c, call_import(0x004770cc, 0u), id, text.a, 0x104u);
        if (n != 0) found += call_this<u8>(0x00446840, self, id, text.a);
        else *state = -1;
    }
    StackBuf end(4);
    rt_call(0x00466af0, end.a);
    self->x28 = -1;
    return true;
}
DECOMP_THISCALL(0x00446050, Resources_Init);

// 00446340: shuts down: tells the object 004FD3BC (when there is one), clears the tables
// (004467e0), runs 0045baa0 and 0045bb20, then deletes the five GDI objects at +4..+14h.
static bool Gdi_Release(P<u32> self) {
    if (G<u32>(0x004fd3bc) != 0) call_this(0x00413140, G<u32>(0x004fd3bc));
    call_this(0x004467e0, self);
    rt_call(0x0045baa0);
    rt_call(0x0045bb20);
    if (self[1] != 0) {
        call_import(0x00477048, self[1]);
        self[1] = 0;
    }
    if (self[2] != 0) {
        call_import(0x00477048, self[2]);
        self[2] = 0;
    }
    if (self[3] != 0) {
        call_import(0x00477048, self[3]);
        self[3] = 0;
    }
    if (self[4] != 0) {
        call_import(0x00477048, self[4]);
        self[4] = 0;
    }
    if (self[5] != 0) {
        call_import(0x00477048, self[5]);
        self[5] = 0;
    }
    return true;
}
DECOMP_THISCALL(0x00446340, Gdi_Release);
