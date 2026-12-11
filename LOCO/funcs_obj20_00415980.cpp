// obj20_00415980: object 20 of the game code, functions 00415980..00418210; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 00415980: constructor of the screen class with vtable 00477930: the window base
// (00425870), then its setup (00415a00).
static P<u8> Screen477930_Construct(P<u8> self, u32 a, u32 b) {
    base_ctor(0x00425870, self, a, b);
    *P<u32>(self) = 0x00477930;
    call_this(0x00415a00, self);
    return self;
}
DECOMP_CONSTRUCTOR(0x00415980, Screen477930_Construct);

// 004159e0: scalar deleting destructor around 004166b0.
// DECOMP_COMPILER_MADE M_00415980: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static u32 Obj4166b0_Delete(P<u8> self, u32 flags) {
    call_this(0x004166b0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004159e0, Obj4166b0_Delete);
#pragma pack(1)
struct EditScreen {  // the layout editor's screen (made by 00415980, 740h bytes)
    u8 pad_0[0xe8 - 0x0];
    u32 e8;  // +E8h
    u32 ec;  // +ECh
    u8 f0;  // +F0h
    u8 pad_f1[0xf4 - 0xf1];
    u32 f4;  // +F4h
    u8 pad_f8[0x148 - 0xf8];
    u32 sprite148;  // +148h
    u32 sprite14c;  // +14Ch
    u8 pad_150[0x170 - 0x150];
    u32 f170;  // +170h
    u32 f174;  // +174h
    u8 pad_178[0x184 - 0x178];
    u32 f184;  // +184h
    u8 f188;  // +188h
    u8 pad_189[0x18c - 0x189];
    u32 f18c;  // +18Ch
    u8 pad_190[0x194 - 0x190];
    u8 f194;  // +194h
    u8 pad_195[0x198 - 0x195];
    u32 f198;  // +198h
    u32 f19c;  // +19Ch
    u8 pad_1a0[0x1c0 - 0x1a0];
    u32 sprite1c0;  // +1C0h
    u32 sprite1c4;  // +1C4h
    u8 pad_1c8[0x1e8 - 0x1c8];
    u32 f1e8;  // +1E8h
    u32 f1ec;  // +1ECh
    u32 f1f0;  // +1F0h
    u32 swatch[10];  // +1F4h
    u8 pad_21c[0x22c - 0x21c];
    u8 colors[10][3];  // +22Ch
    u8 pad_24a[0x24c - 0x24a];
    u32 f24c;  // +24Ch
    u8 pad_250[0x2a4 - 0x250];
    u32 sprite2a4;  // +2A4h
    u32 sprite2a8;  // +2A8h
    u32 sprite2ac;  // +2ACh
    u8 f2b0;  // +2B0h
    u8 f2b1;  // +2B1h
    u8 f2b2;  // +2B2h
    u8 f2b3;  // +2B3h
    u8 f2b4;  // +2B4h
    u8 f2b5;  // +2B5h
    u8 pad_2b6[0x2b8 - 0x2b6];
    u32 f2b8;  // +2B8h
    u32 f2bc;  // +2BCh
    u8 f2c0;  // +2C0h
    u8 pad_2c1[0x2c4 - 0x2c1];
    u32 sprite2c4;  // +2C4h
    u32 sprite2c8;  // +2C8h
    u32 sprite2cc;  // +2CCh
    u8 pad_2d0[0x2e0 - 0x2d0];
    u32 sprite2e0;  // +2E0h
    u32 sprite2e4;  // +2E4h
    u32 sprite2e8;  // +2E8h
    u32 sprite2ec;  // +2ECh
    u32 sprite2f0;  // +2F0h
    u32 sprite2f4;  // +2F4h
    u8 pad_2f8[0x308 - 0x2f8];
    u32 sprite308;  // +308h
    u32 sprite30c;  // +30Ch
    u32 sprite310;  // +310h
    u32 sprite314;  // +314h
    u32 sprite318;  // +318h
    u32 sprite31c;  // +31Ch
    u8 pad_320[0x330 - 0x320];
    u32 brick[16];  // +330h
    u8 order[12];  // +370h
    u32 sprite37c;  // +37Ch
    u32 brush;  // +380h
    u32 f384;  // +384h
    u8 f388;  // +388h
    u8 pad_389[0x48c - 0x389];
    u32 table[0x40];  // +48Ch
    u32 f58c;  // +58Ch
    u32 f590;  // +590h
    u8 f594;  // +594h
    u8 pad_595[0x598 - 0x595];
    u32 f598;  // +598h
    u8 f59c;  // +59Ch
    u8 f59d;  // +59Dh
    u8 pad_59e[0x6f0 - 0x59e];
    u32 f6f0;  // +6F0h
    u32 f6f4;  // +6F4h
    u32 strings[16];  // +6F8h
    u32 f738;  // +738h
    u32 f73c;  // +73Ch
};
#pragma pack()

static inline bool Pack_IsOpen() {
    return G<u32>(0x00485600) != 0;
}

// DECOMP_SYMBOLS 800: the base/index order of self->order[j] and the row pointer needs at least
// about 610 names declared in front; matches from 620 to at least 4000
// 00415a00: sets the editor screen up: clears its state, makes its brush and its sprites
// (00454B50, ids 3C8Ch on), reads the ten swatch colors (three numbers each) from
// "post\Edit colour.dat" (from the data pack 00485600 when open, else the file), picks 12
// different random numbers 1..31 and sets the string ids 526Ch on.
static void EditScreen_Setup(P<EditScreen> self) {
    u32 text;
    s32 i;
    s32 j;
    s32 k;
    s32 at;
    StackBuf size(4);
    StackBuf path(0x504);
    *P<u8>(path.a) = G<u8>(0x004851d0);
    mem_set(path.a + 1, 0, 0x503);
    self->f59d = 0;
    self->f4 = 0;
    self->ec = 0;
    self->e8 = 0;
    self->f184 = 0;
    self->f2c0 = 0;
    self->f2b0 = 1;
    self->f2b1 = 1;
    self->f2b2 = 0;
    self->f2b3 = 0;
    self->f2b8 = -1;
    self->f2bc = -1;
    self->f384 = -1;
    self->f24c = 0;
    self->f188 = 1;
    self->f0 = 1;
    self->f388 = 0;
    self->f18c = 0;
    self->f19c = 0;
    self->f198 = 0;
    P<u8> stream = 0u;
    u32 data = 0;
    self->f194 = 0;
    self->brush = call_import(0x00477070, 0xe8e8e8u);
    self->sprite2c4 = new_object(0x24, 0x00454b50, 0x3c8cu);
    self->sprite2c8 = new_object(0x24, 0x00454b50, 0x3c8eu);
    self->sprite2e0 = new_object(0x24, 0x00454b50, 0x3c8fu);
    self->sprite2e4 = new_object(0x24, 0x00454b50, 0x3c90u);
    self->sprite2e8 = new_object(0x24, 0x00454b50, 0x3cacu);
    self->sprite2ec = new_object(0x24, 0x00454b50, 0x3cbcu);
    self->sprite1c0 = new_object(0x24, 0x00454b50, 0x3cbeu);
    self->sprite1c4 = new_object(0x24, 0x00454b50, 0x3cc2u);
    self->sprite2cc = new_object(0x24, 0x00454b50, 0x3cc3u);
    self->sprite148 = new_object(0x24, 0x00454b50, 0x3cbau);
    self->sprite14c = new_object(0x24, 0x00454b50, 0x3cbbu);
    self->f1ec = 0;
    self->f1f0 = 0;
    self->f73c = 0;
    self->sprite2f0 = new_object(0x24, 0x00454b50, 0x3c92u);
    self->sprite2f4 = new_object(0x24, 0x00454b50, 0x3c93u);
    self->f170 = 0;
    self->f174 = 0;
    self->sprite308 = new_object(0x24, 0x00454b50, 0x3c94u);
    self->sprite30c = new_object(0x24, 0x00454b50, 0x3c95u);
    self->sprite310 = new_object(0x24, 0x00454b50, 0x3c96u);
    self->sprite314 = new_object(0x24, 0x00454b50, 0x3c97u);
    self->sprite318 = new_object(0x24, 0x00454b50, 0x3c98u);
    self->sprite31c = new_object(0x24, 0x00454b50, 0x3c99u);
    self->sprite2a4 = new_object(0x24, 0x00454b50, 0x3cbfu);
    self->sprite2a8 = new_object(0x24, 0x00454b50, 0x3cc0u);
    self->sprite2ac = new_object(0x24, 0x00454b50, 0x3cc1u);
    for (i = 0; i < 16; i++) self->brick[i] = new_object(0x24, 0x00454b50, i + 0x3c9a);
    self->sprite37c = new_object(0x24, 0x00454b50, 0x3cabu);
    for (i = 0; i < 0x40; i++) self->table[i] = 0;
    self->f58c = 0;
    self->f590 = 0;
    self->f598 = 0;
    self->f2b4 = 0;
    self->f2b5 = 0;
    self->f594 = 0;
    self->f59c = 0;
    for (i = 0; i < 10; i++) {
        self->swatch[i] = new_object(0x24, 0x00454b50, i + 0x3cad);
        self->colors[i][0] = 0;
        self->colors[i][1] = 0;
        self->colors[i][2] = 0;
    }
    self->f1e8 = 0;
    call_import(0x00477370, path.a, 0x0047e44cu, 0x004a99c8u);
    text = rt_call(0x00465ce0, 0x2000u);
    if (Pack_IsOpen()) {
        data = call_this(0x0045cd00, 0x00485600u, path.a + str_len(0x004a99c8u), size.a);
        if (data != 0) stream = new_object(0x5c, 0x00464490, data, *P<u32>(size.a), 1u);
    }
    if (stream == 0) {
        stream = new_object(0x5c, 0x00463970, path.a, 0xa0u, G<u32>(0x00479190), 1u);
    }
    if (stream != 0 && *P<u32>(stream + *P<s32>(*P<u32>(stream) + 4) + 8) == 0) {
        call_this(0x00463810, stream, text, 0x2000u);
        if (*P<s32>(stream + 8) != 0 && *P<s32>(stream + 8) < 0x2000) {
            at = 0;
            for (k = 0; k < 10; k++) {
                for (j = 0; j < 3; j++) {
                    while (*P<u8>(text + at) == ' ' || *P<u8>(text + at) == '\n' || (*P<u8>(text + at) == '\r' && at < 0x2000)) at++;
                    self->colors[k][j] = rt_call<u8>(0x00466390, text + at);
                    while (*P<u8>(text + at) != ' ' && *P<u8>(text + at) != '\n' && *P<u8>(text + at) != '\r' && at < 0x2000) at++;
                }
            }
        }
    }
    if (text != 0) rt_call(0x00465cd0, text);
    if (stream != 0) call_virtual(stream + *P<s32>(*P<u32>(stream) + 4), 0, 1u);
    if (data != 0) rt_call(0x00466c70, data);
    for (i = 0; i < 12; i++) {
        s32 pick = (s32)rt_call(0x00466150) / 0x421 + 1;
        for (j = 0; j < i; j++) {
            if (self->order[j] == pick) {
                pick = (s32)rt_call(0x00466150) / 0x421 + 1;
                j = -1;
            }
        }
        self->order[i] = (u8)pick;
    }
    self->f6f0 = -1;
    self->f6f4 = 999;
    self->strings[0] = 0x526c;
    self->strings[1] = 0x526d;
    self->strings[2] = 0x526e;
    self->strings[3] = 0x526f;
    self->strings[4] = 0x5270;
    self->strings[5] = 0x527e;
    self->strings[6] = 0x527f;
    self->strings[7] = 0x5280;
    self->strings[8] = 0x5281;
    self->strings[9] = 0x5282;
    self->strings[10] = 0x5283;
    self->strings[11] = 0x5284;
    self->strings[12] = 0x5285;
    self->strings[13] = 0x5286;
    self->strings[14] = 0x5287;
    self->strings[15] = 0x5288;
    self->f738 = 0x5289;
}
DECOMP_THISCALL(0x00415a00, EditScreen_Setup);

// 00416460: builds the 500h x 400h picture at +1E8h once (a 20h-byte picture 0042a110, sized
// by 0042a850) and draws the four resources 3CAAh, 3CC4h, 3CC5h and 3CC6h (from 004855E8,
// 00446ea0; opened and closed through their slots 4 and 8) into it with 0042b960.
struct BigPictureOwner {
    u8 pad0[0x1e8];
    u32 picture;    // +1E8h
};
static void BigPicture_Build(P<BigPictureOwner> self) {
    if (self->picture == 0) {
        StackBuf area(16);
        call_import(0x00477384, area.a, 0u, 0u, 0x500u, 0x400u);
        self->picture = new_object(0x20, 0x0042a110);
        call_this(0x0042a850, self->picture, 0x500u, 0x400u, 1u, 0u, 0u);
        u32 res = call_this(0x00446ea0, 0x004855e8u, 0x3caau);
        u32 img;
        img = call_virtual(res, 4, 0u, 0u);
        call_this(0x0042b960, img, *P<Rect>(area.a), self->picture, *P<Rect>(area.a), 0u);
        call_virtual(res, 8);
        res = call_this(0x00446ea0, 0x004855e8u, 0x3cc4u);
        img = call_virtual(res, 4, 0u, 0u);
        call_this(0x0042b960, img, *P<Rect>(area.a), self->picture, *P<Rect>(area.a), 0u);
        call_virtual(res, 8);
        res = call_this(0x00446ea0, 0x004855e8u, 0x3cc5u);
        img = call_virtual(res, 4, 0u, 0u);
        call_this(0x0042b960, img, *P<Rect>(area.a), self->picture, *P<Rect>(area.a), 0u);
        call_virtual(res, 8);
        res = call_this(0x00446ea0, 0x004855e8u, 0x3cc6u);
        img = call_virtual(res, 4, 0u, 0u);
        call_this(0x0042b960, img, *P<Rect>(area.a), self->picture, *P<Rect>(area.a), 0u);
        call_virtual(res, 8);
    }
}
DECOMP_THISCALL(0x00416460, BigPicture_Build);

// 004166b0: destructor of the view with vtable 00477930: deletes its objects (slot 0 with
// 1), clearing each pointer, deletes the GDI object at +380h, closes the open part when +2C0h
// is set (004180a0), deletes the arrays at +330h (16), +48Ch (64) and +1F4h (10), releases
// the two COM objects at +590h and +598h (slot 8), then the base class (00425910).
struct View477930 {  // the view with vtable 00477930
    u8 pad0[0x148 - 0x0];
    u32 f148;         // +148h
    u32 f14c;         // +14Ch
    u8 pad1[0x184 - 0x150];
    u32 f184;         // +184h
    u8 pad2[0x1c0 - 0x188];
    u32 f1c0;         // +1C0h
    u32 f1c4;         // +1C4h
    u8 pad3[0x1e8 - 0x1c8];
    u32 f1e8;         // +1E8h
    u8 pad4[0x1f4 - 0x1ec];
    u32 f1f4[10];     // +1F4h
    u8 pad5[0x2a4 - 0x21c];
    u32 f2a4;         // +2A4h
    u32 f2a8;         // +2A8h
    u32 f2ac;         // +2ACh
    u8 pad6[0x2c0 - 0x2b0];
    u8 f2c0;          // +2C0h
    u8 pad7[0x2c4 - 0x2c1];
    u32 f2c4;         // +2C4h
    u32 f2c8;         // +2C8h
    u32 f2cc;         // +2CCh
    u8 pad8[0x2e0 - 0x2d0];
    u32 f2e0;         // +2E0h
    u32 f2e4;         // +2E4h
    u32 f2e8;         // +2E8h
    u32 f2ec;         // +2ECh
    u32 f2f0;         // +2F0h
    u32 f2f4;         // +2F4h
    u8 pad9[0x308 - 0x2f8];
    u32 f308;         // +308h
    u32 f30c;         // +30Ch
    u32 f310;         // +310h
    u32 f314;         // +314h
    u32 f318;         // +318h
    u32 f31c;         // +31Ch
    u8 pad10[0x330 - 0x320];
    u32 f330[16];     // +330h
    u8 pad11[0x37c - 0x370];
    u32 f37c;         // +37Ch
    u32 f380;         // +380h
    u8 pad12[0x48c - 0x384];
    u32 f48c[64];     // +48Ch
    u8 pad13[0x590 - 0x58c];
    u32 f590;         // +590h
    u8 pad14[0x598 - 0x594];
    u32 f598;         // +598h
};
static void View477930_Destroy(P<View477930> self) {
    *P<u32>(self) = 0x00477930;
    if (self->f184 != 0) {
        call_virtual(self->f184, 0, 1u);
        self->f184 = 0;
    }
    if (self->f380 != 0) {
        call_import(0x00477048, self->f380);
        self->f380 = 0;
    }
    if (self->f1e8 != 0) {
        call_virtual(self->f1e8, 0, 1u);
        self->f1e8 = 0;
    }
    if (self->f2c0 != 0) call_this(0x004180a0, self);
    if (self->f2c4 != 0) call_virtual(self->f2c4, 0, 1u);
    self->f2c4 = 0;
    if (self->f2c8 != 0) call_virtual(self->f2c8, 0, 1u);
    self->f2c8 = 0;
    if (self->f2e0 != 0) call_virtual(self->f2e0, 0, 1u);
    self->f2e0 = 0;
    if (self->f2e4 != 0) call_virtual(self->f2e4, 0, 1u);
    self->f2e4 = 0;
    if (self->f2e8 != 0) call_virtual(self->f2e8, 0, 1u);
    self->f2e8 = 0;
    if (self->f2ec != 0) call_virtual(self->f2ec, 0, 1u);
    self->f2ec = 0;
    if (self->f1c0 != 0) call_virtual(self->f1c0, 0, 1u);
    self->f1c0 = 0;
    if (self->f1c4 != 0) call_virtual(self->f1c4, 0, 1u);
    self->f1c4 = 0;
    if (self->f2cc != 0) call_virtual(self->f2cc, 0, 1u);
    self->f2cc = 0;
    if (self->f2f0 != 0) call_virtual(self->f2f0, 0, 1u);
    self->f2f0 = 0;
    if (self->f2f4 != 0) call_virtual(self->f2f4, 0, 1u);
    self->f2f4 = 0;
    if (self->f148 != 0) {
        call_virtual(self->f148, 0, 1u);
        self->f148 = 0;
    }
    if (self->f14c != 0) {
        call_virtual(self->f14c, 0, 1u);
        self->f14c = 0;
    }
    if (self->f308 != 0) call_virtual(self->f308, 0, 1u);
    self->f308 = 0;
    if (self->f30c != 0) call_virtual(self->f30c, 0, 1u);
    self->f30c = 0;
    if (self->f310 != 0) call_virtual(self->f310, 0, 1u);
    self->f310 = 0;
    if (self->f314 != 0) call_virtual(self->f314, 0, 1u);
    self->f314 = 0;
    if (self->f318 != 0) call_virtual(self->f318, 0, 1u);
    self->f318 = 0;
    if (self->f31c != 0) call_virtual(self->f31c, 0, 1u);
    self->f31c = 0;
    if (self->f2a4 != 0) call_virtual(self->f2a4, 0, 1u);
    self->f2a4 = 0;
    if (self->f2a8 != 0) call_virtual(self->f2a8, 0, 1u);
    self->f2a8 = 0;
    if (self->f2ac != 0) call_virtual(self->f2ac, 0, 1u);
    self->f2ac = 0;
    for (s32 i = 0; i < 16; i++) {
        if (self->f330[i] != 0) call_virtual(self->f330[i], 0, 1u);
        self->f330[i] = 0;
    }
    if (self->f37c != 0) {
        call_virtual(self->f37c, 0, 1u);
        self->f37c = 0;
    }
    for (s32 i48c = 0; i48c < 64; i48c++) {
        if (self->f48c[i48c] != 0) {
            call_virtual(self->f48c[i48c], 0, 1u);
            self->f48c[i48c] = 0;
        }
    }
    for (s32 i1f4 = 0; i1f4 < 10; i1f4++) {
        if (self->f1f4[i1f4] != 0) {
            call_virtual(self->f1f4[i1f4], 0, 1u);
            self->f1f4[i1f4] = 0;
        }
    }
    if (self->f590 != 0) {
        call_iface(self->f590, 8);
        self->f590 = 0;
    }
    if (self->f598 != 0) {
        call_iface(self->f598, 8);
        self->f598 = 0;
    }
    base_dtor(0x00425910, self);
}
DECOMP_DESTRUCTOR(0x004166b0, View477930_Destroy);

// 004169e0: creates the screen window over the desktop's client rectangle (icon 65h kept at
// +0E8h; 00417f20 first, then 00425b70): when that succeeds, creates the child window (class
// name 0047E464, id 411h, rectangle at +0F8h..+104h) kept at +0F4h, posts it WM_SETFONT (30h,
// with 004855F4) and EM_SETLIMITTEXT-like 0C5h (4Fh), subclasses it with 00416b00 (the old
// procedure kept at +73Ch) and finishes with 004180a0.
struct ScreenWin {
    u32 vtbl;
    u32 hinst;
    u32 hwnd;
    u8 pad0[0xe8 - 0xc];
    u32 icon;
    u8 pad1[0xf4 - 0xec];
    u32 child;
    Rect area;
    u8 pad2[0x73c - 0x108];
    u32 oldProc;
};
static bool Screen_CreateWindows(P<ScreenWin> self, u32 parent) {
    StackBuf rc(16);
    u32 desktop = call_import(0x00477364);
    call_import(0x00477368, desktop, rc.a);
    u32 icon = call_import(0x0047736c, self->hinst, 0x65u);
    self->icon = icon;
    call_this(0x00417f20, self);
    P<s32> r(rc.a);
    u8 ok = call_this<u8>(0x00425b70, self, 0u, parent, r[0], r[1], r[2] - r[0], r[3] - r[1], 0u, self->icon, 0u, 0x81000000u, 0u);
    if (ok == 0) return false;
    u32 child = call_import(0x00477328, 0x200u, 0x0047e464u, 0x004851d0u, 0x40001004u, self->area.left, self->area.top,
                            self->area.right - self->area.left, self->area.bottom - self->area.top,
                            self->hwnd, 0x411u, self->hinst, 0u);
    self->child = child;
    call_import(0x00477340, child, 0x30u, G<u32>(0x004855f4), 1u);
    call_import(0x00477340, self->child, 0xc5u, 0x4fu, 0u);
    self->oldProc = call_import(0x00477314, self->child, 0xfffffffcu, 0x00416b00u);
    call_this(0x004180a0, self);
    return true;
}
DECOMP_THISCALL(0x004169e0, Screen_CreateWindows);



// 00416b00: window procedure hook (object 004FD380, window at +08, old procedure at +73C): cursor message 0x20 loads
// the cursor 7F01 and sets it, result 1; the Escape key (0x1B in message 0x100) is forwarded to the window by
// import 00477340, result 0; the rest goes to the old procedure.
static u32 MainWnd_EscHook(u32 hwnd, u32 msgFull, u32 wparam, u32 lparam) {
    s32 msg = msgFull & 0xffff;
    switch (msg) {
    case 0x20:
        call_import(0x004772fc, call_import(0x004772e0, 0, 0x7f01));
        return 1;
    case 0x100:
        if (wparam == 0x1b) {
            call_import(0x00477340, *P<u32>(G<u32>(0x004fd380) + 8), 0x100, wparam, lparam);
            return 0;
        }
        break;
    }
    return call_import(0x00477298, *P<u32>(G<u32>(0x004fd380) + 0x73c), hwnd, msg, wparam, lparam);
}
DECOMP_STDCALL(0x00416b00, MainWnd_EscHook);

struct SurfaceDesc {  // DDSURFACEDESC (7Ch bytes)
    u32 size;           // +0
    u32 flags;          // +4
    u32 height;         // +8
    u32 width;          // +0Ch
    u8 pad10[0x58 - 0x10];
    u32 redMask;        // +58h
    u32 greenMask;      // +5Ch
    u32 blueMask;       // +60h
    u8 pad64[0x68 - 0x64];
    u32 caps;           // +68h
    u8 pad6c[0x7c - 0x6c];
};
struct EditWindow {  // the layout editor window
    u32 vt;
    u32 p4;
    u32 hwnd;           // +8
    u8 pad0c[0xe4 - 0xc];
    u8 open;            // +E4h
    u8 pade5[0xec - 0xe5];
    u32 xec;            // +ECh
    u8 padf0[4];
    u32 nameEdit;       // +F4h: the name field's window
    u8 padf8[0x180 - 0xf8];
    u8 x180;            // +180h
    u8 pad181[3];
    u32 layout;         // +184h
    u8 pad188[0x19c - 0x188];
    u32 timer;          // +19Ch
    u8 pad1a0[0x1b0 - 0x1a0];
    Rect view;          // +1B0h
    u8 pad1c0[0x298 - 0x1c0];
    u32 color[3];       // +298h
    u8 pad2a4[0x2b1 - 0x2a4];
    u8 x2b1, x2b2, x2b3; // +2B1h
    u8 pad2b4[4];
    s32 x2b8, x2bc;     // +2B8h
    u8 pad2c0[0x384 - 0x2c0];
    s32 x384;           // +384h
    u8 pad388[0x48c - 0x388];
    u32 pieces[0x40];   // +48Ch
    u32 x58c;           // +58Ch
    u32 surface1;       // +590h
    u8 ready1;          // +594h
    u8 pad595[3];
    u32 surface2;       // +598h
    u8 ready2;          // +59Ch
};

// 00416b80: opens the layout editor (unless open, +E4h) with `layout` (or keeps / makes the
// current one): readies the window (00417f20, method 1Ch, 004259c0), shows it maximized,
// hides the name field and takes the focus, resets the state, deletes the 64 pieces at +48Ch,
// creates two off-screen surfaces of the view size (+590h, +598h; a debug message when that
// fails) and clears them (0045b9b0, 0045ba50). A given layout replaces the old one: its name
// (+43h) goes into the name field, its colors (+40h..+42h) to +298h..+2A0h and the player name
// (4AA4A8 +6) into it at +25h. Finally 00416e00 and a 50 ms timer (id 53h).
static void EditWindow_Open(P<EditWindow> self, u32 layout) {
    if (self->open != 0) return;
    call_this(0x00417f20, self);
    call_virtual(self, 0x1c);
    self->x180 = 0;
    call_this(0x004259c0, self);
    call_import(0x0047735c, self->hwnd, 3u);
    call_import(0x0047735c, self->nameEdit, 0u);
    call_import(0x00477360, self->hwnd);
    self->xec = 1;
    self->x2b1 = 1;
    self->x2b2 = 0;
    self->x2b3 = 0;
    self->x2b8 = -1;
    self->x2bc = -1;
    self->x384 = -1;
    P<u32> piece = P<u32>(&self->pieces[0]);
    for (s32 n = 0x40; n != 0; n--) {
        if (*piece != 0) {
            call_virtual(*piece, 0, 1u);
            *piece = 0;
        }
        piece++;
    }
    StackBuf descb(0x7c);
    P<SurfaceDesc> desc(descb.a);
    mem_set(descb.a, 0, 0x7c);
    desc->width = self->view.right - self->view.left;
    desc->height = self->view.bottom - self->view.top;
    desc->size = 0x7c;
    desc->caps = 0x840;
    desc->flags = 7;
    u32 slot = P<u32>(&self->surface1);
    s32 hr = call_iface<s32>(G<u32>(0x00485440), 0x18, descb.a, slot, 0u);  // named: `cmp eax, ebx` (a named result is compared with the zero register)
    if (hr != 0)
        call_import(0x00477090, 0x0047e498u);
    rt_call(0x0045b9b0, *P<u32>(slot), descb.a, 0u);
    rt_call(0x0045ba50, *P<u32>(slot), descb.a);
    slot = P<u32>(&self->surface2);
    hr = call_iface<s32>(G<u32>(0x00485440), 0x18, descb.a, slot, 0u);
    if (hr != 0)
        call_import(0x00477090, 0x0047e46cu);
    rt_call(0x0045b9b0, *P<u32>(slot), descb.a, 0u);
    rt_call(0x0045ba50, *P<u32>(slot), descb.a);
    self->ready1 = 0;
    self->ready2 = 0;
    self->x58c = 0;
    if (layout != 0) {
        if (self->layout != 0) {
            call_virtual(self->layout, 0, 1u);
            self->layout = 0;
        }
        self->layout = layout;
        call_import(0x00477294, self->nameEdit, layout + 0x43);
        *P<u16>(self->layout + 0x3a) = 0;
        *P<u32>(self->layout + 0x3c) = 1;
        u32 l = self->layout;
        self->color[0] = *P<u8>(l + 0x40);
        self->color[1] = *P<u8>(l + 0x41);
        self->color[2] = *P<u8>(l + 0x42);
        str_copy(l + 0x25, G<u32>(0x004aa4a8) + 6);
    } else if (self->layout == 0) {
        call_this(0x0041a0e0, self);
        call_import(0x00477294, self->nameEdit, 0x004851d0u);
    }
    call_this(0x00416e00, self);
    self->timer = call_import(0x00477300, self->hwnd, 0x53u, 0x32u, 0u);
}
DECOMP_THISCALL(0x00416b80, EditWindow_Open);

struct PlayerSlot {  // 4Ch bytes from +518h of the game state 004FD3AC
    u32 active;
    u8 pad4;
    char name[0x47];  // +5
};
struct GameStateNames {
    u8 pad0[0x518];
    PlayerSlot players[9];  // +518h
    s32 mode;               // +7C4h
    u8 pad7c8[8];
    s32 local;              // +7D0h: the local player's slot
};
struct SavedNames {  // 004FD3B0
    u8 pad0[0xb13];
    char names[16][13];     // +B13h
};
struct NameList {
    u8 pad0[0x59e];
    char names[26][13];     // +59Eh
    u8 pad6f0[4];
    s32 count;              // +6F4h
};

// 00416e00: builds the list of 0Dh-byte names at +59Eh: the first is the default name (string 6Eh,
// or in mode 2 of the game state every other active player's name), then the saved names of
// 004FD3B0 (00443260 loads them) that are not empty; the count goes to +6F4h and unused names
// up to 26 are cleared.
static void Names_Build(P<NameList> self) {
    StackBuf name(13);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(name.a + 1, 0, 12);
    call_this(0x00447330, 0x004855e8u, 0x6eu, name.a, 0xdu);
    s32 count = 0;
    if (P<GameStateNames>(G<u32>(0x004fd3ac))->mode == 2) {
        for (s32 i = 0; i < 9; i++) {
            if (i != P<GameStateNames>(G<u32>(0x004fd3ac))->local && P<GameStateNames>(G<u32>(0x004fd3ac))->players[i].active != 0) {
                str_copy(P<char>(&self->names[count][0]), P<char>(&P<GameStateNames>(G<u32>(0x004fd3ac))->players[i].name[0]));
                count++;
            }
        }
    } else {
        str_copy(P<char>(&self->names[0][0]), name.a);
        count = 1;
    }
    self->count = count;
    call_this(0x00443260, G<u32>(0x004fd3b0));
    for (s32 j = 0; j < 16; j++) {
        if (P<SavedNames>(G<u32>(0x004fd3b0))->names[j][0] != 0) {
            str_copy(P<char>(&self->names[count][0]), P<char>(&P<SavedNames>(G<u32>(0x004fd3b0))->names[j][0]));
            count++;
        }
    }
    for (; count < 26; count++) self->names[count][0] = 0;
}
DECOMP_THISCALL(0x00416e00, Names_Build);
#ifdef __clang__
#define DELETE_OBJ(p) do { u32 delete_target = (p); if (delete_target != 0) call_virtual(delete_target, 0, 1u); } while (0)
#else
struct DeletedObject {
    virtual ~DeletedObject();
};
#define DELETE_OBJ(p) delete (DeletedObject*)(u32)(p)
#endif
// 00416f70: when the flag at +E4 is set, closes the screen: runs 00425990 and 004180a0, clears the state +EC,
// kills the timers at +18C and +19C (import 004772F0 on the window at +08), releases the interfaces at +590 and
// +598 (Release is slot 2 of the interface), deletes the 64 objects at +48C (virtual slot 0 with 1) and clears the
// slots, runs 00443440 on 004FD3B0 and sets the flags +188 and +F0.
static void Screen_Shutdown(P<u8> self) {
    if (self[0xe4]) {
        call_this(0x00425990, self);
        call_this(0x004180a0, self);
        u32 timer = *P<u32>(self + 0x18c);
        *P<u32>(self + 0xec) = 0;
        if (timer) {
            call_import(0x004772f0, *P<u32>(self + 8), timer);
            *P<u32>(self + 0x18c) = 0;
        }
        timer = *P<u32>(self + 0x19c);
        if (timer) {
            call_import(0x004772f0, *P<u32>(self + 8), timer);
            *P<u32>(self + 0x19c) = 0;
        }
        u32 iface = *P<u32>(self + 0x590);
        if (iface) {
            call_import((*P<u32>(iface) + 8), iface);
            *P<u32>(self + 0x590) = 0;
        }
        iface = *P<u32>(self + 0x598);
        if (iface) {
            call_import((*P<u32>(iface) + 8), iface);
            *P<u32>(self + 0x598) = 0;
        }
        P<u32> slot = self + 0x48c;
        for (u32 n = 0x40; n; n--, slot++) {
            if (*slot) {
                DELETE_OBJ(*slot);
                *slot = 0;
            }
        }
        call_this(0x00443440, G<u32>(0x004fd3b0));
        self[0x188] = 1;
        self[0xf0] = 1;
    }
}
DECOMP_THISCALL(0x00416f70, Screen_Shutdown);

struct PressButton {
    u32 f0;
    Rect area;  // +4
};
struct FramePress {
    u8 pad0[0xec];
    s32 mode;  // +0ECh
    u8 padf0[0x1d8 - 0xf0];
    s32 offX;  // +1D8h
    s32 offY;  // +1DCh
    u8 pad1e0[0x1e8 - 0x1e0];
    u32 pic;  // +1E8h
    u8 pad1ec[0x2c4 - 0x1ec];
    P<PressButton> button;  // +2C4h
};
// 00417040 helper: a rectangle from its four sides, stored left, right, top, bottom.
static inline Rect FramePress_Make(s32 l, s32 t, s32 r, s32 b) {
    Rect v;
    v.left = l;
    v.right = r;
    v.top = t;
    v.bottom = b;
    return v;
}
// 00417040: window procedure of the color dialog's frame: unless in mode 8 or 10, Enter (0Dh) or
// Escape (1Bh) shows the first button (+2C4h) pressed (its picture copied to its place, 00454C30,
// 00426B70 on its area), waits 150 ms, calls virtual 4 and 00408130 with 3; other keys go to
// DefWindowProcA. The moved rectangle is built left, right, top, bottom; the no-op change of
// area.left keeps the area's fields in registers as the original does.
static u32 FramePress_Key(P<FramePress> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    if (self->mode != 8 && self->mode != 10) {
        if (wparam != 0xd && wparam != 0x1b)
            return call_import(0x00477358, hwnd, msg, wparam, lparam);
        Rect area = self->button->area;
        area.left++;
        area.left--;
        Rect dst = FramePress_Make(area.left + self->offX, area.top + self->offY, self->offX + area.right, self->offY + area.bottom);
        call_this(0x0042b050, self->pic, area, G<u32>(0x004fd3c4), dst, 1u);
        call_this(0x00454c30, self->button, 1u, 0u);
        call_this(0x00426b70, self, *P<Rect>(&self->button->area));
        call_import(0x004770c4, 0x96u);
        call_virtual(self, 4);
        rt_call(0x00408130, 3u);
    }
    return 0;
}
DECOMP_THISCALL(0x00417040, FramePress_Key);

static const u32 OffsetRect = 0x00477374;

static const u32 InflateRect = 0x00477290;

struct LayoutPicInfo {
    u8 pad0[0x14];
    u16 width;       // 14
    u16 height;      // 16
};
struct LayoutPic {
    u32 vtbl;
    Rect rect;       // 04
    P<LayoutPicInfo> info; // 14
};
struct OwnerSize {
    u8 pad0[8];
    s32 width;       // 08
    s32 height;      // 0c
};
struct LayoutPanel {
    u8 pad0[0xb4];
    s32 width;          // b4
    u8 padb8[0x1c];
    Rect area;          // d4
    u8 pade4[0x14];
    Rect textArea;      // f8
    Rect textFrame;     // 108
    Rect textFrame2;    // 118
    Rect listArea;      // 128
    Rect listFrame;     // 138
    P<LayoutPic> listUp;      // 148
    P<LayoutPic> listDown;    // 14c
    Rect scrollArea;    // 150
    Rect upArea;        // 160
    u8 pad170[0x30];
    Rect frame;         // 1a0
    Rect bar;           // 1b0
    P<LayoutPic> pic1c0;      // 1c0
    P<LayoutPic> pic1c4;      // 1c4
    Rect screen;        // 1c8
    Rect ownerRect;     // 1d8
    P<OwnerSize> owner; // 1e8
    u8 pad1ec[8];
    P<LayoutPic> column[10];  // 1f4
    Rect columnArea;    // 21c
    u8 pad22c[0x2c];
    Rect r258;          // 258
    Rect r268;          // 268
    Rect r278;          // 278
    Rect r288;          // 288
    u8 pad298[0xc];
    P<LayoutPic> pic2a4;      // 2a4
    P<LayoutPic> pic2a8;      // 2a8
    P<LayoutPic> pic2ac;      // 2ac
    u8 pad2b0[0x10];
    u8 ready;           // 2c0
    u8 pad2c1[3];
    P<LayoutPic> pic2c4;      // 2c4
    P<LayoutPic> pic2c8;      // 2c8
    P<LayoutPic> pic2cc;      // 2cc
    Rect r2d0;          // 2d0
    P<LayoutPic> pic2e0;      // 2e0
    P<LayoutPic> pic2e4;      // 2e4
    P<LayoutPic> pic2e8;      // 2e8
    P<LayoutPic> pic2ec;      // 2ec
    P<LayoutPic> pic2f0;      // 2f0
    P<LayoutPic> pic2f4;      // 2f4
    Rect r2f8;          // 2f8
    P<LayoutPic> row[6];      // 308
    Rect r320;          // 320
    P<LayoutPic> grid[16];    // 330
    u8 pad370[0xc];
    P<LayoutPic> pic37c;      // 37c
};

// 00417180 LayoutPanel_Layout: lays out the panel at 800x600: its frame, text and list areas, and every picture's rectangle.
// DECOMP_PLAIN
static void LayoutPanel_Layout(P<LayoutPanel> self) {
    call_this(0x00425d30, self);
    if (self->ready) {
    StackBuf rc(16);
    *P<Rect>(rc.a) = self->area;
    if (self->owner != 0) {
        self->ownerRect.left = 0;
        self->ownerRect.right = self->owner->width;
        self->ownerRect.top = 0;
        self->ownerRect.bottom = self->owner->height;
        rt_call(0x00425a50, (u32)P<Rect>(&self->ownerRect), rc.a);
        self->ownerRect = *P<Rect>(rc.a);
    }
    self->screen.left = 0;
    self->screen.top = 0;
    self->screen.right = 800;
    self->screen.bottom = 600;
    rt_call(0x00425a50, (u32)P<Rect>(&self->area), (u32)P<Rect>(&self->screen));
    self->frame.left = 0;
    self->frame.right = 300;
    self->frame.top = 0;
    self->frame.bottom = 200;
    rt_call(0x00425a50, (u32)P<Rect>(&self->screen), (u32)P<Rect>(&self->frame));
    call_import(OffsetRect, (u32)P<Rect>(&self->frame), 0u, (u32)-0x1f);
    self->textArea.left = self->frame.left + 10;
    self->textArea.right = (self->frame.right - self->frame.left) / 2 - 0x14 + self->textArea.left;
    self->textArea.top = self->frame.top + 10;
    self->textArea.bottom = self->frame.bottom - 10;
    self->textFrame = self->textArea;
    call_import(InflateRect, (u32)P<Rect>(&self->textFrame), 2u, 2u);
    self->textFrame.top += 1;
    self->textFrame2 = self->textFrame;
    self->listArea.right = self->frame.right - 8;
    self->listArea.left = self->listArea.right - (self->frame.right - self->frame.left) / 2 + 0x10;
    self->listArea.top = self->frame.top + 10;
    self->listArea.bottom = self->frame.bottom - 10;

    P<Rect>(rc.a)->top = self->listArea.top + 2;
    P<Rect>(rc.a)->bottom = self->listUp->info->height + P<Rect>(rc.a)->top;
    P<Rect>(rc.a)->left = self->listArea.left + 1;
    P<Rect>(rc.a)->right = self->listArea.right - 1;
    self->listUp->rect = *P<Rect>(rc.a);
    self->upArea.top = P<Rect>(rc.a)->bottom;
    self->upArea.bottom = P<Rect>(rc.a)->bottom + 0x18;
    self->upArea.left = P<Rect>(rc.a)->left;
    self->upArea.right = P<Rect>(rc.a)->right;

    P<Rect>(rc.a)->bottom = self->listArea.bottom - 2;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->listDown->info->height;
    P<Rect>(rc.a)->left = self->listArea.left + 1;
    P<Rect>(rc.a)->right = self->listArea.right - 1;
    self->listDown->rect = *P<Rect>(rc.a);
    self->scrollArea.bottom = self->listDown->rect.top - 4;
    self->scrollArea.top = self->upArea.bottom;
    self->scrollArea.left = self->listArea.left + 2;
    self->scrollArea.right = self->listArea.right - 2;
    self->listFrame = self->upArea;
    self->listFrame.left = self->scrollArea.left;
    self->listFrame.top += 0x20;
    self->listFrame.bottom += 0x2d;

    P<Rect>(rc.a)->top = self->frame.top - (self->pic2e8->info->height >> 1);
    P<Rect>(rc.a)->bottom = self->pic2e8->info->height + P<Rect>(rc.a)->top;
    P<Rect>(rc.a)->left = self->frame.right + 10;
    P<Rect>(rc.a)->right = self->pic2e8->info->width + P<Rect>(rc.a)->left;
    self->pic2e8->rect = *P<Rect>(rc.a);

    self->r258.left = self->frame.left + 0x1d;
    self->r258.right = self->r258.left + 0x15;
    self->r258.bottom = self->frame.top - 0x3d;
    self->r258.top = self->r258.bottom - 0x23;
    P<Rect>(rc.a)->left = self->r258.right + 8;
    P<Rect>(rc.a)->right = self->pic2a4->info->width + P<Rect>(rc.a)->left;
    P<Rect>(rc.a)->top = self->r258.top - 0x1c;
    P<Rect>(rc.a)->bottom = self->pic2a4->info->height + P<Rect>(rc.a)->top;
    self->pic2a4->rect = *P<Rect>(rc.a);
    self->r268.left = self->r258.right + 0x56;
    self->r268.right = self->r268.left + 0x15;
    self->r268.bottom = self->r258.bottom;
    self->r268.top = self->r258.top;
    P<Rect>(rc.a)->left = self->r268.right + 8;
    P<Rect>(rc.a)->right = self->pic2a8->info->width + P<Rect>(rc.a)->left;
    P<Rect>(rc.a)->top = self->r268.top - 0x1c;
    P<Rect>(rc.a)->bottom = self->pic2a8->info->height + P<Rect>(rc.a)->top;
    self->pic2a8->rect = *P<Rect>(rc.a);
    self->r278.left = self->r268.right + 0x58;
    self->r278.right = self->r278.left + 0x15;
    self->r278.bottom = self->r258.bottom;
    self->r278.top = self->r258.top;
    P<Rect>(rc.a)->left = self->r278.right + 8;
    P<Rect>(rc.a)->right = self->pic2ac->info->width + P<Rect>(rc.a)->left;
    P<Rect>(rc.a)->top = self->r278.top - 0x1c;
    P<Rect>(rc.a)->bottom = self->pic2ac->info->height + P<Rect>(rc.a)->top;
    self->pic2ac->rect = *P<Rect>(rc.a);
    self->r288.left = self->r258.left;
    self->r288.top = self->pic2ac->rect.top;
    self->r288.right = self->pic2ac->rect.right;
    self->r288.bottom = self->pic2ac->rect.bottom;

    P<Rect>(rc.a)->left = self->screen.left + 0x99;
    P<Rect>(rc.a)->top = self->screen.top + 0x57;
    for (s32 i = 0; i < 10; i++) {
        P<Rect>(rc.a)->bottom = self->column[i]->info->height + P<Rect>(rc.a)->top;
        P<Rect>(rc.a)->right = self->column[i]->info->width + P<Rect>(rc.a)->left;
        self->column[i]->rect = *P<Rect>(rc.a);
        P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom + 1;
    }
    self->columnArea.left = self->column[0]->rect.left;
    self->columnArea.top = self->column[0]->rect.top;
    self->columnArea.right = self->column[9]->rect.right;
    self->columnArea.bottom = self->column[9]->rect.bottom;

    P<Rect>(rc.a)->bottom = self->screen.bottom - 3;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->pic2c8->info->height;
    P<Rect>(rc.a)->left = self->screen.left + 0x10;
    P<Rect>(rc.a)->right = self->pic2c8->info->width + P<Rect>(rc.a)->left;
    self->pic2c8->rect = *P<Rect>(rc.a);
    self->r2d0 = *P<Rect>(rc.a);
    if (self->width > 800) self->r2d0.left = self->screen.left - 0x32;
    else self->r2d0.left = self->screen.left;
    self->r2d0.top -= 10;
    self->r2d0.right += 10;

    P<Rect>(rc.a)->top = self->screen.top + 0x72;
    P<Rect>(rc.a)->bottom = self->pic2e4->info->height + P<Rect>(rc.a)->top;
    P<Rect>(rc.a)->right = self->screen.right - 0x25;
    P<Rect>(rc.a)->left = P<Rect>(rc.a)->right - self->pic2e4->info->width;
    self->pic2e4->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->top = self->screen.top + 0xb9;
    P<Rect>(rc.a)->bottom = self->pic2cc->info->height + P<Rect>(rc.a)->top;
    P<Rect>(rc.a)->right = self->screen.right - 0x25;
    P<Rect>(rc.a)->left = P<Rect>(rc.a)->right - self->pic2cc->info->width;
    self->pic2cc->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->top = self->screen.top + 0x103;
    P<Rect>(rc.a)->bottom = self->pic2e0->info->height + P<Rect>(rc.a)->top;
    P<Rect>(rc.a)->right = self->screen.right - 0x25;
    P<Rect>(rc.a)->left = P<Rect>(rc.a)->right - self->pic2e0->info->width;
    self->pic2e0->rect = *P<Rect>(rc.a);

    P<Rect>(rc.a)->bottom = self->screen.bottom;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->pic2c4->info->height;
    P<Rect>(rc.a)->right = self->screen.right - 0x23;
    P<Rect>(rc.a)->left = P<Rect>(rc.a)->right - self->pic2c4->info->width;
    self->pic2c4->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->bottom = P<Rect>(rc.a)->top - 10;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->pic2ec->info->height;
    P<Rect>(rc.a)->left = P<Rect>(rc.a)->right - self->pic2ec->info->width;
    self->pic2ec->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->bottom = P<Rect>(rc.a)->top - 0xd;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->pic1c0->info->height;
    P<Rect>(rc.a)->right = self->screen.right - 0x4e;
    P<Rect>(rc.a)->left = P<Rect>(rc.a)->right - self->pic1c0->info->width;
    self->pic1c0->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->left = P<Rect>(rc.a)->right + 8;
    P<Rect>(rc.a)->bottom = P<Rect>(rc.a)->bottom - 7;
    P<Rect>(rc.a)->right = self->pic1c4->info->width + P<Rect>(rc.a)->left;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->pic1c4->info->height;
    self->pic1c4->rect = *P<Rect>(rc.a);

    self->bar.left = self->screen.left + 0x90;
    self->bar.right = self->screen.right - 0x90;
    self->bar.bottom = self->screen.bottom - 0x3d;
    self->bar.top = self->bar.bottom - self->pic37c->info->height;
    P<Rect>(rc.a)->bottom = self->bar.bottom;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->pic37c->info->height;
    P<Rect>(rc.a)->left = self->bar.left;
    P<Rect>(rc.a)->right = self->bar.right;
    self->pic37c->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->bottom = self->screen.bottom - 3;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->pic2f4->info->height;
    P<Rect>(rc.a)->right = self->bar.right - 5;
    P<Rect>(rc.a)->left = P<Rect>(rc.a)->right - self->pic2f4->info->width;
    self->pic2f4->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->bottom = self->pic2f4->rect.bottom;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->pic2f0->info->height;
    P<Rect>(rc.a)->left = self->bar.left + 5;
    P<Rect>(rc.a)->right = self->pic2f0->info->width + P<Rect>(rc.a)->left;
    self->pic2f0->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->left = self->bar.left + 0x4d;
    P<Rect>(rc.a)->bottom = self->screen.bottom;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->row[0]->info->height;
    P<Rect>(rc.a)->right = self->row[0]->info->width + P<Rect>(rc.a)->left;
    self->row[0]->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->bottom = self->row[0]->rect.bottom;
    P<Rect>(rc.a)->left = self->row[0]->rect.left + 0x3d;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->row[1]->info->height;
    P<Rect>(rc.a)->right = self->row[1]->info->width + P<Rect>(rc.a)->left;
    self->row[1]->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->bottom = self->row[1]->rect.bottom;
    P<Rect>(rc.a)->left = self->row[1]->rect.left + 0x3d;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->row[2]->info->height;
    P<Rect>(rc.a)->right = self->row[2]->info->width + P<Rect>(rc.a)->left;
    self->row[2]->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->bottom = self->row[2]->rect.bottom;
    P<Rect>(rc.a)->left = self->row[2]->rect.left + 0x3d;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->row[3]->info->height;
    P<Rect>(rc.a)->right = self->row[3]->info->width + P<Rect>(rc.a)->left;
    self->row[3]->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->bottom = self->row[2]->rect.bottom;
    P<Rect>(rc.a)->left = self->row[3]->rect.left + 0x3d;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->row[4]->info->height;
    P<Rect>(rc.a)->right = self->row[4]->info->width + P<Rect>(rc.a)->left;
    self->row[4]->rect = *P<Rect>(rc.a);
    P<Rect>(rc.a)->bottom = self->row[4]->rect.bottom;
    P<Rect>(rc.a)->left = self->row[4]->rect.left + 0x3d;
    P<Rect>(rc.a)->top = P<Rect>(rc.a)->bottom - self->row[5]->info->height;
    P<Rect>(rc.a)->right = self->row[5]->info->width + P<Rect>(rc.a)->left;
    self->row[5]->rect = *P<Rect>(rc.a);
    self->r2f8.left = self->row[0]->rect.left;
    self->r2f8.top = self->row[0]->rect.top;
    self->r2f8.right = self->row[5]->rect.right;
    self->r2f8.bottom = self->row[5]->rect.bottom;

    for (s32 j = 0; j < 8; j++) {
        for (s32 i = 0; i < 2; i++) {
            P<Rect>(rc.a)->top = (self->grid[0]->info->height + 5) * j + self->screen.top + 7;
            P<Rect>(rc.a)->left = (self->grid[0]->info->width + 5) * i + self->screen.left + 0x12;
            P<Rect>(rc.a)->right = self->grid[0]->info->width + P<Rect>(rc.a)->left;
            P<Rect>(rc.a)->bottom = self->grid[0]->info->height + P<Rect>(rc.a)->top;
            self->grid[j * 2 + i]->rect = *P<Rect>(rc.a);
        }
    }
    self->r320.left = self->grid[0]->rect.left;
    self->r320.top = self->grid[0]->rect.top;
    self->r320.right = self->grid[1]->rect.right;
    self->r320.bottom = self->grid[15]->rect.bottom;
    }
}
DECOMP_THISCALL(0x00417180, LayoutPanel_Layout);

struct PicWin {
    u8 pad0[0x148];
    u32 f148, f14c;
    u8 pad1[0x1c0 - 0x150];
    u32 f1c0, f1c4;
    u8 pad2[0x1ec - 0x1c8];
    u32 pic;
    u32 src;
    u32 f1f4[10];
    u8 pad3[0x2a4 - 0x21c];
    u32 f2a4, f2a8, f2ac;
    u8 pad4[0x2c0 - 0x2b0];
    u8 loaded;
    u8 pad5[3];
    u32 f2c4, f2c8, f2cc;
    u8 pad6[0x2e0 - 0x2d0];
    u32 f2e0, f2e4, f2e8, f2ec, f2f0, f2f4;
    u8 pad7[0x308 - 0x2f8];
    u32 f308, f30c, f310, f314, f318, f31c;
    u8 pad8[0x330 - 0x320];
    u32 f330[16];
    u8 pad9[0x37c - 0x370];
    u32 f37c;
};

// 00417f20: first-use load: fetches the picture and warms every cached sprite once.
static void Pic_Load(P<PicWin> self) {
    if (self->loaded == 0) {
        u32 obj = call_this(0x00446ea0, 0x004855e8u, 0x3cb9u);
        self->src = obj;
        self->pic = call_virtual(obj, 4, 0u, 0u);
        call_this(0x00454bf0, self->f148);
        call_this(0x00454bf0, self->f14c);
        call_this(0x00454bf0, self->f2c4);
        call_this(0x00454bf0, self->f2c8);
        call_this(0x00454bf0, self->f2e0);
        call_this(0x00454bf0, self->f2e4);
        call_this(0x00454bf0, self->f2e8);
        call_this(0x00454bf0, self->f2ec);
        call_this(0x00454bf0, self->f1c0);
        call_this(0x00454bf0, self->f1c4);
        call_this(0x00454bf0, self->f2cc);
        call_this(0x00454bf0, self->f2f0);
        call_this(0x00454bf0, self->f2f4);
        call_this(0x00454bf0, self->f308);
        call_this(0x00454bf0, self->f30c);
        call_this(0x00454bf0, self->f310);
        call_this(0x00454bf0, self->f314);
        call_this(0x00454bf0, self->f318);
        call_this(0x00454bf0, self->f31c);
        call_this(0x00454bf0, self->f2a4);
        call_this(0x00454bf0, self->f2a8);
        call_this(0x00454bf0, self->f2ac);
        for (int i = 0; i < 16; i++) call_this(0x00454bf0, self->f330[i]);
        for (int i = 0; i < 10; i++) call_this(0x00454bf0, self->f1f4[i]);
        call_this(0x00454bf0, self->f37c);
        self->loaded = 1;
    }
}
DECOMP_THISCALL(0x00417f20, Pic_Load);

struct HideScreen {
    u8 pad000[0x148];
    u32 c148;  // 148
    u32 c14c;  // 14C
    u8 pad150[0x70];
    u32 c1c0;  // 1C0
    u32 c1c4;  // 1C4
    u8 pad1c8[0x24];
    u32 part_kind;  // 1EC
    u32 part;  // 1F0
    u32 small[10];  // 1F4
    u8 pad21c[0x88];
    u32 c2a4;  // 2A4
    u32 c2a8;  // 2A8
    u32 c2ac;  // 2AC
    u8 pad2b0[0x10];
    u8 shown;  // 2C0
    u8 pad2c1[0x3];
    u32 c2c4;  // 2C4
    u32 c2c8;  // 2C8
    u32 c2cc;  // 2CC
    u8 pad2d0[0x10];
    u32 c2e0;  // 2E0
    u32 c2e4;  // 2E4
    u32 c2e8;  // 2E8
    u32 c2ec;  // 2EC
    u32 c2f0;  // 2F0
    u32 c2f4;  // 2F4
    u8 pad2f8[0x10];
    u32 c308;  // 308
    u32 c30c;  // 30C
    u32 c310;  // 310
    u32 c314;  // 314
    u32 c318;  // 318
    u32 c31c;  // 31C
    u8 pad320[0x10];
    u32 big[16];  // 330
    u8 pad370[0xc];
    u32 c37c;  // 37C
};
// 004180a0: when the flag at +2C0 is set, runs 00454bc0 on each of the screen's controls (the ones at the listed
// offsets, the 16 at +330 and the 10 at +1F4, and +37C), releases the object at +1F0 (virtual slot 8), clears
// +1F0 and +1EC and the flag.
static void Screen_HideControls(P<HideScreen> self) {
    if (self->shown) {
        call_this(0x00454bc0, self->c148);
        call_this(0x00454bc0, self->c14c);
        call_this(0x00454bc0, self->c2c4);
        call_this(0x00454bc0, self->c2c8);
        call_this(0x00454bc0, self->c2e0);
        call_this(0x00454bc0, self->c2e4);
        call_this(0x00454bc0, self->c2e8);
        call_this(0x00454bc0, self->c2ec);
        call_this(0x00454bc0, self->c1c0);
        call_this(0x00454bc0, self->c1c4);
        call_this(0x00454bc0, self->c2cc);
        call_this(0x00454bc0, self->c2f0);
        call_this(0x00454bc0, self->c2f4);
        call_this(0x00454bc0, self->c308);
        call_this(0x00454bc0, self->c30c);
        call_this(0x00454bc0, self->c310);
        call_this(0x00454bc0, self->c314);
        call_this(0x00454bc0, self->c318);
        call_this(0x00454bc0, self->c31c);
        call_this(0x00454bc0, self->c2a4);
        call_this(0x00454bc0, self->c2a8);
        call_this(0x00454bc0, self->c2ac);
        for (u32 i = 0; i < 16; i++) call_this(0x00454bc0, self->big[i]);
        for (u32 i = 0; i < 10; i++) call_this(0x00454bc0, self->small[i]);
        call_this(0x00454bc0, self->c37c);
        call_virtual(self->part, 8);
        self->part = 0;
        self->part_kind = 0;
        self->shown = 0;
    }
}
DECOMP_THISCALL(0x004180a0, Screen_HideControls);

// 00418210: redraws the color dialog: draws its picture (+1E8h) from the rectangle at +0D4h to the
// one at +1D8h on the surface 004FD3C4 (0042b050), then 004189a0 and 00419680, releases the ten
// swatches (+1F4h, 00454c30 with 0), applies the color (00418780), refreshes the buttons
// (00419560); with a chosen swatch (+2BCh) it presses it, otherwise it clears the state at
// +594h, +59Ch, +58Ch and goes on with 0041a210; finally, when the focus flag (+0F0h) is
// set, it takes the focus and, if 0044f560 of 004FD38C accepts, sets +0ECh to 10.
struct PaletteWin {
    u8 pad0[0x8];
    u32 hwnd;
    u8 pad1[0xd4 - 0xc];
    Rect src;
    u8 pad2[0xec - 0xe4];
    u32 f_ec;
    u8 f_f0;
    u8 pad3[0x1c0 - 0xf1];
    u32 f1c0;
    u8 pad4[0x1d8 - 0x1c4];
    Rect dst;
    u32 pic;
    u8 pad5[0x1f4 - 0x1ec];
    u32 swatch[10];
    u8 pad6[0x2b2 - 0x21c];
    u8 chosen;
    u8 pad7[0x2bc - 0x2b3];
    s32 f2bc;
    u8 pad8[0x58c - 0x2c0];
    u32 f58c;
    u8 pad9[0x594 - 0x590];
    u8 f594;
    u8 pad10[0x59c - 0x595];
    u8 f59c;
};
static void Palette_Redraw(P<PaletteWin> self, u32 unused) {
    call_this(0x0042b050, self->pic, *P<Rect>((u32)self + 0xd4), G<u32>(0x004fd3c4), *P<Rect>((u32)self + 0x1d8), 1u);
    call_this(0x004189a0, self);
    call_this(0x00419680, self);
    P<u32> slot = (u32)self + 0x1f4;
    s32 n = 10;
    do {
        call_this(0x00454c30, *slot, 0u, 0u);
        slot = slot + 1;
        n--;
    } while (n != 0);
    call_this(0x00418780, self, 1u);
    call_this(0x00419560, self);
    if (self->f2bc < 0) {
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        self->f594 = 0;
        self->f59c = 0;
        self->f58c = 0;
        call_this(0x0041a210, self, (u8)self->chosen, 1u);
    } else {
        call_this(0x00418a90, self, 0u, 0u);
        call_this(0x00454c30, self->f1c0, 0u, 0u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
    }
    if (self->f_f0 != 0) {
        call_import(0x00477360, self->hwnd);
        self->f_f0 = 0;
        if (call_this<u8>(0x0044f560, G<u32>(0x004fd38c), 3u, 0u) != 0) self->f_ec = 10;
    }
}
DECOMP_THISCALL(0x00418210, Palette_Redraw);
