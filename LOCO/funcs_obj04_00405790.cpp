// obj04_00405790: object 4 of the game code, functions 00405790..00405900; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

// 00405790: constructor of the class with vtable 00477488: its base (004369d0), the two
// values (c, d) at +74h and +78h, kind 2 at +4, clears its fields, sets +24h to 1, copies the
// string at 004851D0 to +7Ch, and, when a > 0, starts it (00405900 with a, b, 0); byte +70h = 0.
struct Obj477488 {
    u32 vtbl;
    u32 kind;
    u8 pad0[0x24 - 8];
    u8 f24;
    u8 pad1[0x28 - 0x25];
    u32 f28;
    u8 pad2[0x40 - 0x2c];
    u32 f40;
    u32 f44;
    u32 f48;
    u8 pad3[0x54 - 0x4c];
    u32 f54;
    u32 f58;
    u32 f5c;
    u32 f60;
    u8 pad4[0x6c - 0x64];
    u32 f6c;
    u8 f70;
    u8 pad5[0x74 - 0x71];
    u32 f74;
    u32 f78;
    char text[1];
};
static P<Obj477488> Obj477488_Construct(P<Obj477488> self, s32 a, s16 b, u32 c, u32 d) {
    base_ctor(0x004369d0, self);
    *P<u32>(self) = 0x00477488;
    self->f74 = c;
    self->f78 = d;
    self->kind = 2;
    self->f40 = 0;
    self->f44 = 0;
    self->f48 = 0;
    self->f28 = 0;
    self->f54 = 0;
    self->f5c = 0;
    self->f60 = 0;
    self->f6c = 0;
    self->f58 = 0;
    self->f24 = 1;
    str_copy((u32)self + 0x7c, 0x004851d0u);
    if (a > 0) call_this(0x00405900, self, a, (s32)b, 0u);
    self->f70 = 0;
    return self;
}
DECOMP_CONSTRUCTOR(0x00405790, Obj477488_Construct);

// 00405850: deleting destructor, destructor step 00405870.
// DECOMP_COMPILER_MADE M_00405790: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> ObjC_Delete(P<u32> self, u32 flags) {
    call_this(0x00405870, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00405850, ObjC_Delete);

// 00405870: destructor of the class with vtable 00477488: frees the child at +48h (0040ECA0,
// clears +5Ch), closes the part at +40h (when its byte +162h is 1: 00436AB0 on this and
// slot 8 of the part), clears +40h, and frees the view at +44h (00448EE0, +5Ch cleared first);
// the base is 00436A00.
struct Holder {
    u32 vtbl;  // +0
    u8 pad0[0x40 - 4];
    u32 part;  // +40h
    u32 view;  // +44h
    u32 child;  // +48h
    u8 pad1[0x5c - 0x4c];
    u32 f5c;  // +5Ch
};
struct PartFlags { u8 pad[0x162]; u8 open; };
static void Holder_Destroy(P<Holder> self) {
    *P<u32>(self) = 0x00477488;
    if (self->child != 0) {
        call_this(0x0040eca0, self->child);
        self->f5c = 0;
    }
    if (self->part != 0) {
        if (P<PartFlags>(self->part)->open == 1) {
            call_this(0x00436ab0, self);
            call_virtual(self->part, 8);
        }
        self->part = 0;
    }
    if (self->view != 0) {
        self->f5c = 0;
        call_this(0x00448ee0, self->view);
        self->view = 0;
    }
    base_dtor(0x00436a00, self);
}
DECOMP_DESTRUCTOR(0x00405870, Holder_Destroy);


struct SpriteRes {
    u32 vt;
    s32 id;  // +4
    u8 pad8[8];
    u32 frames;  // +10h
    u16 w;  // +14h
    u16 h;  // +16h
    u8 pad18[6];
    s16 first_frame;  // +1Eh
    u8 pad20[0x164 - 0x20];
    u32 f164;  // +164h
};
struct SpriteObj {
    u32 vt;
    u32 pad4;
    Rect area;  // +8
    u8 busy;  // +18h
    u8 pad19[0xf];
    s32 frame;  // +28h
    u32 f2c;    // +2Ch
    Rect frame_rect;  // +30h
    P<SpriteRes> res;  // +40h
    u8 pad44[0x14];
    u32 f58;  // +58h
    u8 pad5c[0x18];
    u32 f74;  // +74h
    u32 f78;  // +78h
};
// 00405900: loads resource `id` into the sprite (record at +40h, from the table at 4855E8) unless it
// is already loaded and `force` is 0: releases the old one, sets the rectangles at +8 and +30h from
// the new one's 16-bit size, then selects frame n (the record's first frame at +1Eh when n < 0)
// through virtual slot 1Ch. Returns whether a frame was selected.
static bool SpriteObj_Load(P<SpriteObj> self, s32 id, s32 n, u8 force) {
    self->f58 = 0;
    if (self->res == 0u || force != 0 || self->res->id != id) {
        self->busy = 1;
        if (self->res != 0u) {
            call_virtual(self, 4);
            call_virtual(self->res, 8);
            self->res = 0u;
        }
        if (id > 0) self->res = call_this(0x00446ea0, 0x004855e8u, id);
        if (self->res == 0u) {
            call_this(0x00405ab0, self, -1);
            self->busy = 0;
            return false;
        }
        call_virtual(self->res, 4, self->f74, self->f78);
        if (self->res->frames == 0) {
            self->busy = 0;
            return false;
        }
        s32 top = self->area.top;
        s32 left = self->area.left;
        call_import(0x00477384, P<Rect>(&self->area), left, top, self->res->w + left, self->res->h + top);
        call_import(0x00477384, P<Rect>(&self->frame_rect), 0u, 0u, (u32)self->res->w, (u32)self->res->h);
        self->frame = -1;
    }
    self->f2c = self->res->f164;
    if (n >= 0) call_virtual(self, 0x1c, n);
    else call_virtual(self, 0x1c, (s32)self->res->first_frame);
    if (self->frame == -1) {
        self->busy = 0;
        return false;
    }
    return true;
}
DECOMP_THISCALL(0x00405900, SpriteObj_Load);
