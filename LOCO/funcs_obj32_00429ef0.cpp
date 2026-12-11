// obj32_00429ef0: object 32 of the game code, functions 00429ef0..0042c3d0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
// DECOMP_SYMBOLS 352: STAND-IN, the names the original's headers declared in front of this object's code
#include <stdlib.h>

// 00429ef0: loads the backdrop picture "backdrop\<name>" (a 168h-byte object 00424af0) as
// the current backdrop 004FD3C8 after closing the old one (slot 8; deleted when its id +4 is
// -1); a picture not the world size (004AAD0C x 004AAD10) is resized (0042a610) and its
// tile count +14h/+16h set. When it loaded (+10h), the name goes to +1E5h; otherwise the
// built-in backdrop 400h (004855E8, 00446ea0) is used. Then the world redraws its area.
// Rect g_004aad14_Rect;
struct Backdrop {
    u32 vtable;
    s32 id;             // +4
    u8 pad0[0x10 - 8];
    u32 loaded;         // +10h
    u16 columns;        // +14h
    u16 rows;           // +16h
    u8 pad1[0x160 - 0x18];
    u16 tileWidth;      // +160h
};
struct BackdropImage {
    u8 pad0[8];
    u32 width;          // +8
    u32 height;         // +0Ch
};
static inline void Backdrop_Delete(u32 backdrop) {
    if (backdrop != 0) call_virtual(backdrop, 0, 1u);
}
static void World_LoadBackdrop(P<u8> self, u32 name) {
    if (G<u32>(0x004fd3c8) != 0) {
        call_virtual(G<u32>(0x004fd3c8), 8);
        if (P<Backdrop>(G<u32>(0x004fd3c8))->id == -1 && G<u32>(0x004fd3c8) != 0) call_virtual(G<u32>(0x004fd3c8), 0, 1u);
        G<u32>(0x004fd3c8) = 0;
    }
    StackBuf path(0x108);
    str_copy(path.a, 0x0047e8c0u);
    str_cat(path.a, name);
    G<u32>(0x004fd3c8) = new_object(0x168, 0x00424af0, 0xffffffffu, path.a, 1u);
    if (G<u32>(0x004fd3c8) != 0) {
        P<BackdropImage> img = call_virtual(G<u32>(0x004fd3c8), 4, 0u, 0u);
        if (img != 0 && (img->width != G<u32>(0x004aad0c) || img->height != G<u32>(0x004aad10))) {
            call_this(0x0042a610, img, G<u32>(0x004aad0c), G<u32>(0x004aad10));
            P<Backdrop>(G<u32>(0x004fd3c8))->columns = (u16)(img->width / P<Backdrop>(G<u32>(0x004fd3c8))->tileWidth);
            P<Backdrop>(G<u32>(0x004fd3c8))->rows = (u16)img->height;
        }
    }
    if (G<u32>(0x004fd3c8) != 0 && P<Backdrop>(G<u32>(0x004fd3c8))->loaded != 0) {
        str_copy(self + 0x1e5, name);
        goto redraw;
    }
    if (G<u32>(0x004fd3c8) != 0 && P<Backdrop>(G<u32>(0x004fd3c8))->id == -1) {
        Backdrop_Delete(G<u32>(0x004fd3c8));
        G<u32>(0x004fd3c8) = 0;
    }
    G<u32>(0x004fd3c8) = call_this(0x00446ea0, 0x004855e8u, 0x400u);
    if (G<u32>(0x004fd3c8) != 0) call_virtual(G<u32>(0x004fd3c8), 4, 0u, 0u);
redraw:
    call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
}
DECOMP_THISCALL(0x00429ef0, World_LoadBackdrop);

// 0042a110: all fields cleared; counts instances in the global at 00485254.
static P<u8> Ctor_477d28(P<u8> self) {
    *P<u32>(self) = 0x00477d28;
    P<u32> d(self.a);
    d[2] = 0;
    d[3] = 0;
    self[0x10] = 0;
    self[0x11] = 0;
    d[1] = 0;
    d[5] = 0;
    d[6] = 0;
    d[7] = 0;
    G<u32>(0x00485254) += 1;
    return self;
}
DECOMP_CONSTRUCTOR(0x0042a110, Ctor_477d28);

// The 477d28 object: vtable, owned flag at +10h, owned memory at +14h and +18h, interface at +1Ch.
struct Obj477d28 {
    u32 vtable;
    u8 pad4[0xc];
    u8 owned;
    u8 pad11[3];
    u32 buf;
    u32 buf2;
    u32 iface;
};

// 0042a140: the deleting form of the 477d28 object's destructor: the same release as
// 0042a370, then frees the object itself when bit 0 of `flags` is set. Returns the object.
// DECOMP_FUNCS 3: STAND-IN, the functions the hand copy below compiled to before VC5 made it (they set the registers of the functions after them)
// DECOMP_COMPILER_MADE M_0042a110: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<Obj477d28> Obj477d28_Delete(P<Obj477d28> self, u8 flags) {
    u8 owned = self->owned;
    self->vtable = 0x00477d28;
    if (owned == 1 && self->buf != 0) {
        rt_call(0x00465cd0, self->buf);
        self->buf = 0;
        self->owned = 0;
    }
    if (self->buf2 != 0) {
        rt_call(0x00465cd0, self->buf2);
        self->buf2 = 0;
    }
    u32 iface = self->iface;
    if (iface != 0) {
        call_iface(iface, 8);
        self->iface = 0;
    }
    G<u32>(0x00485254) -= 1;
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0042a140, Obj477d28_Delete);

struct Bitmap42a {  // a bitmap: size at +8/+0Ch, flag +10h, palette +14h, pixels +18h, surface +1Ch
    u32 vtable;
    u32 f04;
    s32 width, height;  // +08h, +0Ch
    u8 f10, f11;        // +10h, +11h
    u8 pad12[2];
    P<u32> palette;     // +14h: 256 entries (200h bytes) when f10 is 1
    u32 pixels;         // +18h
    u32 surface;        // +1Ch
};

// 0042a1c0: copy constructor of the bitmap: copies the numbers, the 256-entry palette (when it is
// owned), the pixels (width x height bytes) and makes a new surface (DirectDraw 00485440, virtual
// 18h, 7Ch-byte description with flags 840h) that the source's surface is blitted onto (virtual 14h)
// and given the palette (0045ba50). "LOCOBITMAP_COPY_CONSTRUCTOR..." is printed if no surface was made.
static P<Bitmap42a> Bitmap42a_Copy(P<Bitmap42a> self, P<Bitmap42a> src) {
    *P<u32>(self) = 0x00477d28;
    self->height = 0;  // (dead) mentions height first: the multiplies below then load width first
    self->width = 0;
    self->height = 0;
    self->f10 = 0;
    self->f11 = 0;
    self->f04 = 0;
    self->palette = (P<u32>)0u;
    self->pixels = 0;
    self->surface = 0;
    G<u32>(0x00485254) = G<u32>(0x00485254) + 1;
    self->f04 = src->f04;
    self->width = src->width;
    self->height = src->height;
    self->f10 = src->f10;
    self->f11 = src->f11;
    if (src->f10 == 1 && src->palette != 0) {
        self->palette = (P<u32>)rt_call(0x00465ce0, 0x200u);
        mem_copy(self->palette, src->palette, 0x200);
    } else {
        self->palette = src->palette;
    }
    if (src->pixels != 0) {
        self->pixels = rt_call(0x00465ce0, self->width * self->height);
        mem_copy(self->pixels, src->pixels, self->width * self->height);
    }
    if (src->surface != 0) {
        StackBuf rc(16);
        StackBuf desc(0x7c);
        mem_set(desc.a, 0, 0x7c);
        *P<s32>(desc.a + 12) = self->width;
        *P<s32>(desc.a + 8) = self->height;
        *P<u32>(desc.a) = 0x7c;
        *P<u32>(desc.a + 4) = 7;
        *P<u32>(desc.a + 0x68) = 0x840;
        s32 hr = call_iface(G<u32>(0x00485440), 0x18, desc.a, (u32)self + 0x1c, 0u);
        if (hr != 0) {
            *P<u32>(desc.a + 0x68) = 0x840;
            if (call_iface(G<u32>(0x00485440), 0x18, desc.a, (u32)self + 0x1c, 0u) != 0) {
                call_import(0x00477090, 0x0047e8ecu);
                return self;
            }
        }
        *P<s32>(rc.a + 8) = self->width;
        *P<s32>(rc.a + 12) = self->height;
        *P<u32>(rc.a + 4) = 0;
        *P<u32>(rc.a) = 0;
        call_iface(self->surface, 0x14, rc.a, src->surface, rc.a, 0x1000000u, 0u);
        rt_call(0x0045ba50, self->surface, desc.a);
    }
    return self;
}
DECOMP_THISCALL(0x0042a1c0, Bitmap42a_Copy);

// 0042a370: releases the 477d28 object's owned memory (+14h when flag +10h is 1, +18h) and
// its interface object (+1Ch, released through slot 8), then counts it out at 00485254.
// DECOMP_INLINE_DESTRUCTOR: inlined in the compiler-made 0042a140 and in 0042a610, out of line here (STAND-IN reference)
static void Obj477d28_Release(P<Obj477d28> self) {
    u8 owned = self->owned;
    self->vtable = 0x00477d28;
    if (owned == 1 && self->buf != 0) {
        rt_call(0x00465cd0, self->buf);
        self->buf = 0;
        self->owned = 0;
    }
    if (self->buf2 != 0) {
        rt_call(0x00465cd0, self->buf2);
        self->buf2 = 0;
    }
    u32 iface = self->iface;
    if (iface != 0) {
        call_iface(iface, 8);
        self->iface = 0;
    }
    G<u32>(0x00485254) -= 1;
}
DECOMP_DESTRUCTOR(0x0042a370, Obj477d28_Release);

struct BitmapSurf {  // a bitmap that can become a DirectDraw surface
    u32 vt;
    u32 mode;  // +4: 1 once converted
    s32 width;  // +8
    s32 height;  // +0Ch
    u8 owns;  // +10h: the pixels at +14h are owned
    u8 pad11[3];
    u32 pixels;  // +14h
    u32 bits;  // +18h
    u32 surface;  // +1Ch (IDirectDrawSurface)
};

// 0042a3d0: turns the bitmap into a DirectDraw surface (+1Ch) of its size: describes it (size 7Ch,
// flags 7, caps 840h), creates it through the DirectDraw object 00485440 (slot 18h; on failure
// OutputDebugString 0047E924), fills it (0045BA50), locks it (slot 64h), copies the pixels with
// 0042B9C0, unlocks it (slot 80h) and, when that succeeds, sets the mode at +4 to 1 and frees the
// pixel buffers it owns (+14h when +10h is 1, and +18h).
static void Surface_Convert(P<BitmapSurf> self) {
    StackBuf desc(0x7c);
    StackBuf lock(0x7c);
    P<u32> slot = &self->surface;
    if (self->surface != 0) return;
    mem_set(desc.a, 0, 0x7c);
    *P<u32>(desc.a + 0xc) = self->width;
    *P<u32>(desc.a + 8) = self->height;
    *P<u32>(desc.a) = 0x7c;
    *P<u32>(desc.a + 0x68) = 0x840;
    *P<u32>(desc.a + 4) = 7;
    if (call_iface(G<u32>(0x00485440), 0x18, desc.a, slot, 0u) != 0) {
        call_import(0x00477090, 0x0047e924u);
        return;
    }
    rt_call(0x0045ba50, *slot, desc.a);
    Rect area;
    area.top = 0;
    area.left = 0;
    area.right = self->width;
    area.bottom = self->height;
    mem_set(lock.a, 0, 0x7c);
    *P<u32>(lock.a) = 0x7c;
    if (call_iface(*slot, 0x64, 0u, lock.a, 1u, 0u) != 0) return;
    call_this(0x0042b9c0, self, area, *P<u32>(lock.a + 0x24), *P<u32>(lock.a + 0x10), area);
    s32 hr = call_iface<s32>(*slot, 0x80, 0u);
    if (hr != 0) return;
    self->mode = 1;
    if (self->owns == 1 && self->pixels != 0) {
        rt_call(0x00465cd0, self->pixels);
        self->pixels = 0;
        self->owns = 0;
    }
    if (self->bits != 0) {
        rt_call(0x00465cd0, self->bits);
        self->bits = 0;
    }
}
DECOMP_THISCALL(0x0042a3d0, Surface_Convert);

struct MaskSurface {  // a surface with a byte bitmap
    u32 vt;
    u32 locked;       // +4: plain when 0
    s32 pitch;        // +8: bytes per row
    u8 pad0c[0xc];
    u32 bits;         // +18h
};

// 0042a540: do the bitmaps of two plain (unlocked: +4 = 0) surfaces overlap in a non-zero pixel
// pair? Walks `area` of this one against the other surface's pixels from (at.left, at.top). True at
// the first pair whose bits meet.
static bool Surface_Overlaps(P<MaskSurface> self, Rect area, P<MaskSurface> other, Rect at) {
    if (other != 0 && self->locked == 0 && other->locked == 0) {
        s32 rows = area.bottom - area.top;
        s32 width = area.right - area.left;
        u32 a = area.top * self->pitch + self->bits + area.left;
        u32 b = at.top * other->pitch + other->bits + at.left;
        for (s32 y = 0; y < rows; y++) {
            for (s32 x = 0; x < width; x++) {
                if ((*P<u8>(b) & *P<u8>(a)) != 0) return true;
                a++;
                b++;
            }
            a += self->pitch - width;
            b += other->pitch - width;
        }
    }
    return false;
}
DECOMP_THISCALL(0x0042a540, Surface_Overlaps);
#pragma intrinsic(abs)

// 0042a5f0: frees the global buffer at 0048524C and clears the pointer.
static void FreeGlobalBuffer() {
    if (G<u32>(0x0048524c)) {
        rt_call(0x00465cd0, G<u32>(0x0048524c));
        G<u32>(0x0048524c) = 0;
    }
}
DECOMP_CDECL(0x0042a5f0, FreeGlobalBuffer);
#pragma function(abs)

// 0042a610: resizes the picture to width x height (0042a980) keeping a copy of the old one
// (0042a1c0): the new pixels (+18h, width +8h x height +Ch) are filled with 8, or the surface
// (+1Ch) cleared to color A0C0D1h (Blt with a color fill); then the old picture's area within
// the world rectangle (004AAD14) is drawn back (0042c3d0 into pixels, 0042b050 onto the surface).
// DECOMP_SYMBOLS 39: STAND-IN, register choices of 0042a610 and the functions after it in this file (only 39 of 36-40 matches all of them)
static void Picture_Resize(P<u8> self, u32 width, u32 height) {
    StackBuf clip(0x10);
    StackBuf area(0x10);
    LocalObject old(0x20, 0x0042a1c0, 0x0042a370, self);
    StackBuf full(0x10);
    StackBuf fx(0x64);
    call_this(0x0042a980, self, width, height);
    if (*P<u32>(self + 4) == 0 && *P<u32>(self + 0x18) != 0) {
        mem_set(*P<u32>(self + 0x18), 8, *P<u32>(self + 0xc) * *P<u32>(self + 8));
    } else {
        u32 surface = *P<u32>(self + 0x1c);
        if (surface != 0) {
            *P<u32>(fx.a) = 0x64;
            *P<u32>(fx.a + 0x50) = 0xa0c0d1;
            call_iface(surface, 0x14, 0u, 0u, 0u, 0x1000400u, fx.a);
        }
    }
    call_import(0x00477384, full.a, 0u, 0u, *P<u32>(old.a + 8), *P<u32>(old.a + 0xc));
    call_import(0x0047726c, clip.a, 0x004aad14u, full.a);
    rt_call(0x00425a50, full.a, clip.a);
    *P<Rect>(area.a) = *P<Rect>(clip.a);
    rt_call(0x00425a50, 0x004aad14u, area.a);
    if (*P<u32>(self + 4) == 0)
        call_this(0x0042c3d0, old.a, *P<Rect>(area.a), *P<u32>(self + 0x18), *P<u32>(self + 8), *P<Rect>(clip.a));
    else
        call_this(0x0042b050, old.a, *P<Rect>(area.a), *P<u32>(self + 0x1c), *P<Rect>(clip.a), 1u);
}
DECOMP_THISCALL(0x0042a610, Picture_Resize);

// DECOMP_SYMBOLS 1: STAND-IN, register choices of 0042a850 with the library functions named (the names and functions before it set them)
struct Surface {
    u32 vtbl;
    s32 mode;           // +04
    s32 width;          // +08
    s32 height;         // +0C
    u8 flag;            // +10
    u8 _11[3];
    u32 bits_id;        // +14
    u32 pixels;         // +18
    u32 iface;          // +1C
};

// 0042a850: (re)creates the pixel buffer of the surface for the given mode (stored at +4): frees
// the old one (+18h), then 0042a980 allocates it (w x h). Mode 0: fills the buffer with `fill`
// and, when `limit` is within 00485250, takes 0048524C at +14h. Mode 1: clears the buffer (mode
// still 0 afterward) or else asks the interface at +1Ch (slot 14h) with the flags 01000400h and a
// 64h-byte description. Returns the allocation's result, kept in the frame (volatile) as the
// original keeps it.
// DECOMP_SYMBOLS 4: STAND-IN, names the original declared before this function that this file lacks
static u8 Surface_Create(P<Surface> self, s32 w, s32 h, s32 mode, u32 limit, u8 fill) {
    volatile u8 ok = 1;
    StackBuf info(0x64);
    self->mode = mode;
    self->flag = 0;
    if (self->pixels != 0) {
        rt_call(0x00465cd0, self->pixels);
        self->pixels = 0;
    }
    if (mode == 0) {
        ok = call_this<u8>(0x0042a980, self, w, h);
        if ((limit & 0xffff) <= G<u32>(0x00485250)) self->bits_id = G<u32>(0x0048524c);
        mem_set(self->pixels, fill, h * w);
    }
    if (mode == 1) {
        ok = call_this<u8>(0x0042a980, self, w, h);
        if (self->mode == 0 && self->pixels != 0) {
            mem_set(self->pixels, 0, self->width * self->height);
            return ok;
        }
        if (self->iface != 0) {
            *P<u32>(info.a) = 100;
            *P<u32>(info.a + 0x50) = 0;
            call_iface(self->iface, 0x14, 0u, 0u, 0u, 0x1000400u, info.a);
        }
    }
    return ok;
}
DECOMP_THISCALL(0x0042a850, Surface_Create);

struct SurfObjG {  // a surface: kind (0 plain, 1 hardware), size, its bits or interface
    u32 vt;
    u32 kind;    // +4
    u32 width;   // +8
    u32 height;  // +0Ch
    u32 p10;
    u32 p14;
    u32 bits;    // +18h
    u32 iface;   // +1Ch
};
struct SurfDescG {  // DDSURFACEDESC (7Ch bytes)
    u32 size;     // +0
    u32 flags;    // +4
    u32 height;   // +8
    u32 width;    // +0Ch
    u8 pad10[0x68 - 0x10];
    u32 caps;     // +68h
    u8 pad6c[0x7c - 0x6c];
};

// 0042a980: (re)creates the surface with the size (w, h): a plain one gets a new bitmap of
// w*h bytes (the old freed; false when out of memory); a hardware one releases its interface and
// asks the display object 00485440 (slot 18h) for a new one from a description (flags 7,
// caps 840h), false after 0045BBC0(1) when that fails; else 0045BA50 sets it up.
static bool Surface_Create_g3(P<SurfObjG> self, u32 w, u32 h) {
    bool ok = true;
    u32 kind = self->kind;
    self->width = w;
    self->height = h;
    if (kind == 0) {
        if (self->bits != 0) {
            rt_call(0x00465cd0, self->bits);
            self->bits = 0;
        }
        self->bits = rt_call(0x00465ce0, h * w);
        if (self->bits == 0) ok = false;
    } else if (kind == 1) {
        u32 iface = self->iface;
        P<u32> slot(self.a + 0x1c);
        if (iface != 0) {
            call_iface(iface, 8);
            *slot = 0;
        }
        StackBuf desc(0x7c);
        mem_set(desc.a, 0, 0x7c);
        P<SurfDescG> d(desc.a);
        d->size = 0x7c;
        d->caps = 0x840;
        d->width = w;
        d->height = h;
        d->flags = 7;
        if (call_iface(G<u32>(0x00485440), 0x18, desc.a, slot.a, 0u) != 0) {
            rt_call(0x0045bbc0, 1u);
            return false;
        }
        rt_call(0x0045ba50, *slot, desc.a);
    }
    return ok;
}
DECOMP_THISCALL(0x0042a980, Surface_Create_g3);

// DECOMP_SYMBOLS 4: STAND-IN, register choices of 0042aa90 with the library functions named (the names and functions before it set them)
// 0042aa90: fills the surface with a color: the bitmap at +18h (rows 0Ch x width 08h bytes)
// when +4 is 0 and the bitmap exists, otherwise a color-fill blit (flags 01000400h, size 64h,
// color at +50h of the blit record) through slot 14h of the surface object at +1Ch.
// DECOMP_SYMBOLS 4: STAND-IN, names the original declared before this function that this file lacks
static void Surface_Fill(P<u8> self, u8 value, u32 color) {
    StackBuf blt(0x64);
    if (*P<u32>(self + 4) == 0 && *P<u32>(self + 0x18) != 0) {
        mem_set(*P<u32>(self + 0x18), value, *P<u32>(self + 0xc) * *P<u32>(self + 8));
        return;
    }
    u32 surf = *P<u32>(self + 0x1c);
    if (surf != 0) {
        P<u32> fx(blt.a);
        fx[0] = 0x64;
        fx[0x14] = color;
        call_iface(surf, 0x14, 0u, 0u, 0u, 0x01000400u, blt.a);
    }
}
DECOMP_THISCALL(0x0042aa90, Surface_Fill);

// DECOMP_BYVAL BmpInfo: the bitmap's 28h-byte info header, passed by value to 0042af30
// DECOMP_SYMBOLS 1: STAND-IN, register choices of 0042ab10 with the library functions named (the names and functions before it set them)
struct BmpInfo {
    u32 size;
    s32 width;  // 4
    s32 height;  // 8
    u16 planes;  // C
    u16 bits;  // E
    u32 rest[6];
};
#pragma pack(2)
// The bitmap's 0Eh-byte file header: "BM", the file size, the offset of the pixels (+0Ah).
struct BmpFile {
    u16 type;
    u32 size;
    u16 reserved[2];
    u32 offset;  // A
};
#pragma pack()
// A picture: 1 when it is a surface made by 00401000 (+4), its size (+8, +Ch), its 8-bit pixels
// (+18h) or the surface (+1Ch).
struct BmpPicture {
    u32 x0;
    u32 surface_kind;  // 4
    u32 width;  // 8
    u32 height;  // C
    u32 x10, x14;
    u32 bits;  // 18
    u32 surface;  // 1C
};
// Whether the resource pack (00485600) is open.
static inline bool BmpPack_IsOpen() { return G<u32>(0x00485600) != 0; }
// 0042ab10: loads the bitmap `path` (from the resource pack through a memory stream, else from the
// file): an 8-bit one, unless the picture is a surface or a size is given, into its own pixels (rows
// bottom up, each padded to 4 bytes) with its palette (0042af30 with a 428h-byte copy of the header);
// any other as a surface (00401000 at that size, 16-bit), whose size it takes (004014e0). On an
// error thrown (2-7: a short read, not "BM", no memory, no palette) the pixels are freed and the
// result is false.
// DECOMP_SYMBOLS 8: STAND-IN, register choices of 0042ab10 in this file (8-15 match)
static bool Picture_Load(P<BmpPicture> self, u32 path, u32 keep, s32 width, s32 height) {
    u32 header = 0;
    u32 mem = 0;
    LocalObjectV file(0x5c, 0xc, 0x00463890, 0x00463a80, 0x00464620);
    u32 stream = 0;
    u32 entry = 0;
    bool ok = true;
    if (self->bits != 0) {
        rt_call(0x00465cd0, self->bits);
        self->bits = 0u;
    }
    StackVar<u32> size;
    StackVar<u32> w;
    StackVar<u32> h;
    if (BmpPack_IsOpen()) {
        entry = call_this(0x0045cd00, 0x00485600u, path + str_len(0x004a99c8u), size.a);
        if (entry != 0) {
            mem = new_object(0x5c, 0x00464490, entry, *P<u32>(size.a), 1u);
            if (mem != 0) stream = mem;
        }
    }
    if (stream == 0) {
        call_this(0x00463aa0, file.a, path, 0xa0u, G<u32>(0x00479190));
        if (*P<s32>(*P<u32>(*P<u32>(*P<u32>(file.a) + 4) + file.a + 4) + 0x4c) != -1) stream = file.a;
        if (stream == 0) goto done;
    }
    {
        StackVar<BmpFile> head;
        StackVar<BmpInfo> info;
        P<BmpInfo> in(info.a);
        try {
            call_this(0x00463810, stream, head.a, 0xeu);
            *P<u32>(size.a) = *P<u32>(stream + 8);
            if (*P<u32>(size.a) != 0xe) throw 2;
            if (P<BmpFile>(head.a)->type != 0x4d42) throw 3;
            call_this(0x00463810, stream, info.a, 0x28u);
            *P<u32>(size.a) = *P<u32>(stream + 8);
            if (*P<u32>(size.a) != 0x28) throw 4;
            if (in->bits == 8 && self->surface_kind != 1 && width == 0 && height == 0) {
                self->surface_kind = 0;
                header = rt_call(0x00465ce0, 0x428u);
                if (header == 0) throw 5;
                mem_set(header, 0, 0x428);
                *P<BmpInfo>(header) = *P<BmpInfo>(info.a);
                if (!call_this<u8>(0x0042af30, self, stream, *P<BmpInfo>(info.a), header, keep)) throw 6;
                u32 bytes = in->height * in->width;
                self->width = in->width;
                self->height = in->height;
                self->bits = rt_call(0x00465ce0, bytes);
                if (self->bits == 0) throw 7;
                mem_set(self->bits, 0, bytes);
                u32 w0 = self->width;
                u32 stride = w0;
                if ((w0 & 3) != 0) {
                    stride -= w0 & 3;
                    stride += 4;
                }
                // STAND-IN: the empty loop keeps `row = bits` as its own value so VC5 keeps bits as the accumulator
                // (mov edi,[ebx+18h]; ...; add edi,ecx); written as one sum it puts the product first. (An empty `if`
                // or `goto` did the same only where no function was compiled before this one.)
                u32 row = self->bits;
                do { } while (row == 0 && 0);
                row += (self->height - 1) * w0;
                call_this(0x00464db0, stream, P<BmpFile>(head.a)->offset, 0u);
                for (u32 y = 0; y < self->height; y++) {
                    call_this(0x00463810, stream, row, self->width);
                    row -= self->width;
                    if (stride - self->width != 0) call_this(0x00464db0, stream, stride - self->width, 1u);
                }
            } else {
                if (*P<s32>(*P<u32>(*P<u32>(*P<u32>(file.a) + 4) + file.a + 4) + 0x4c) != -1) call_this(0x00463b10, file.a);
                self->surface = rt_call(0x00401000, path, 0x10u, width, height, (u8)0);
                self->surface_kind = 1;
                rt_call(0x004014e0, self->surface, w.a, h.a);
                self->width = *P<u32>(w.a) & 0xffff;
                self->height = *P<u32>(h.a) & 0xffff;
            }
        } catch (int error) {
            ok = false;
            if (self->bits != 0) {
                rt_call(0x00465cd0, self->bits);
                self->bits = 0u;
            }
        }
    }
done:
    if (mem != 0) call_virtual(mem + *P<u32>(*P<u32>(mem) + 4), 0, 1u);
    if (*P<s32>(*P<u32>(*P<u32>(*P<u32>(file.a) + 4) + file.a + 4) + 0x4c) != -1) call_this(0x00463b10, file.a);
    if (entry != 0) rt_call(0x00466c70, entry);
    if (header != 0) rt_call(0x00465cd0, header);
    return ok;
}
DECOMP_THISCALL(0x0042ab10, Picture_Load);


// DECOMP_SYMBOLS 43: Palette_Load depends on how many names come before it; the original's headers declared them
// The original passes the 28h-byte bitmap header by value. The Mac port's adapter can not take a
// structure of that size, so there it is ten words, the bit count in the high half of the fourth.
#ifdef __clang__
struct HeadWord {
    s16 lo, hi;
    HeadWord(u32 v) : lo((s16)v), hi((s16)(v >> 16)) {}
};
#define BMP_HEAD u32 h0, u32 h1, u32 h2, HeadWord h3, u32 h4, u32 h5, u32 h6, u32 h7, u32 h8, u32 h9
#define BMP_HEAD_BITS h3.hi
#else
struct BmpInfo_c6 {  // the name an earlier source file gave it: one by-value type for the call by name
    u8 pad0[0xe];
    s16 bits;  // +0Eh
    u8 pad10[0x28 - 0x10];
};
#define BMP_HEAD BmpInfo_c6 head
#define BMP_HEAD_BITS head.bits
#endif
struct BmpStream {
    u8 pad0[8];
    s32 got;  // +8
};
struct BmpPalette {
    u8 pad0[0x10];
    u8 shared;    // +10h
    u8 pad11[3];
    P<u16> table;  // +14h
};

// 0042af30: reads the 256-color palette of an 8-bit bitmap (400h bytes after its header, 0042af30's
// stream via 00463810) and converts each entry to the screen's pixel format with the channel shifts
// and masks at 0048527C / 00485278 / 0048528C / 00485288 / 00485290; the 200h-byte table is kept
// at 0048524C (counted in 00485250) when the flag is set and none exists yet. Returns 1 on success.
// DECOMP_SYMBOLS 5: STAND-IN, register choices of 0042af30 in this file
static u8 Palette_Load(P<BmpPalette> self, P<BmpStream> stream, BMP_HEAD, P<u8> data, u32 keep) {
    if (BMP_HEAD_BITS == 8) {
    call_this(0x00463810, stream, P<u8>(&data[0x28]), 0x400u);
    if (stream->got == 0x400) {
    u32 gs = G<u32>(0x00485278) - 3;
    u32 rs = G<u32>(0x0048527c) - 3;
    u16 pix = 0;
    P<u16> out;
    if (keep != 0 && G<u32>(0x00485250) == 0) {
        self->shared = 0;
        G<P<u16>>(0x0048524c) = rt_call(0x00465ce0, 0x200u);
        if (G<P<u16>>(0x0048524c) == 0u) return 0;
        out = G<P<u16>>(0x0048524c);
        self->table = out;
        G<u32>(0x00485250)++;
    } else {
        self->shared = 1;
        self->table = rt_call(0x00465ce0, 0x200u);
        if (self->table == 0u) {
            rt_call(0x00465cd0, G<u32>(0x0048524c));
            G<u32>(0x0048524c) = 0;
            return 0;
        }
        out = self->table;
    }
    P<u8> p = &data[0x29];
    for (s32 i = 0x100; i != 0; i--) {
        pix = (u16)(((u16)p[0] << rs) & G<u32>(0x0048528c)) | (u16)(((u16)p[1] << gs) & G<u32>(0x00485288)) |
              ((u16)(p[-1] >> 3) & G<u32>(0x00485290));
        *out = pix;
        out++;
        p += 4;
    }
    return 1;
    }
    }
    return 0;
}
DECOMP_THISCALL(0x0042af30, Palette_Load);
// 0042b050 Image_Draw.
struct DrawImage {  // an image: +4 kind (0 pixels in memory, 1 a DirectDraw surface), +1Ch its surface
    u32 field_0;
    u32 kind;
    u8 pad8[0x1c - 8];
    u32 surf;
};

// 0042b050: draws the image's rectangle src at the rectangle dst of a DirectDraw surface with
// drawing flags (40h first clips both rectangles: 0042c590 for a surface image, 0042c700 for one in
// memory; stretch 80h is added when both sizes differ and the flags are not just 0, 4 or 10h).
// Images in memory are copied by software into the locked surface (the back buffer 004FD3C4 stays
// locked, description 004FD19C, 004FD218 = locked) by the copy the flags pick; images on a surface
// by Blt (slot 14h) with the back buffer unlocked around it. True when the copy succeeded.
static bool Image_Draw(P<DrawImage> self, Rect dst, u32 surface, Rect src, u32 flags) {
    bool ok = false;
    StackBuf desc(0x7c);
    u32 pitch;
    if ((flags & ~4u) && (flags & ~0x10u) && src.right - src.left != dst.right - dst.left &&
        src.bottom - src.top != dst.bottom - dst.top)
        flags |= 0x80;
    if (flags & 0x40) {
        if (self->kind == 1) call_this(0x0042c590, self, PARAM_ADDR(dst, 0), surface, PARAM_ADDR(src, 0x14), flags);
        else if (self->kind == 0) call_this(0x0042c700, self, PARAM_ADDR(dst, 0), surface, PARAM_ADDR(src, 0x14), flags);
        flags &= ~0x40u;
    }
    u8 was_locked = G<u8>(0x004fd218);
    switch (self->kind) {
    case 1:
        if (was_locked && G<u8>(0x004fd218) && call_iface(G<u32>(0x004fd3c4), 0x80, 0u) == 0) G<u8>(0x004fd218) = 0;
        switch (flags) {
        case 0:
        {   Rect b = src;
            Rect a = dst;
            { u32 hr = call_iface(surface, 0x14, &a, self->surf, &b, 0x1008000u, 0u); ok = (u8)hr == 0; }
            break; }
        case 1:
        {   Rect b = src;
            Rect a = dst;
            { u32 hr = call_iface(surface, 0x14, &a, self->surf, &b, 0x1000000u, 0u); ok = (u8)hr == 0; }
            break; }
        case 0x80:
        {   Rect b = src;
            Rect a = dst;
            ok = call_iface(surface, 0x14, &a, self->surf, &b, 0x1000000u, 0u) == 0 ? true : false;
            break; }
        default:
        {   Rect a = src;
            Rect b = dst;
            if (flags & 1) { u32 hr = call_iface(surface, 0x14, &b, self->surf, &a, 0x1000000u, 0u); ok = (u8)hr == 0; }
            else { u32 hr = call_iface(surface, 0x14, &b, self->surf, &a, 0x1008000u, 0u); ok = (u8)hr == 0; }
            break; }
        }
        if (was_locked && !G<u8>(0x004fd218)) {
            memset(&G<u32>(0x004fd19c), 0, 0x7c);
            G<u32>(0x004fd19c) = 0x7c;
            if (call_iface(G<u32>(0x004fd3c4), 0x64, 0u, 0x004fd19cu, 0u, 0u) == 0) G<u8>(0x004fd218) = 1;
        }
        break;
    case 0: {
        u32 pixels;
        if (surface == G<u32>(0x004fd3c4)) {
            if (!was_locked && !G<u8>(0x004fd218)) {
                memset(&G<u32>(0x004fd19c), 0, 0x7c);
                G<u32>(0x004fd19c) = 0x7c;
                if (call_iface(G<u32>(0x004fd3c4), 0x64, 0u, 0x004fd19cu, 0u, 0u) == 0) G<u8>(0x004fd218) = 1;
                else return false;
            }
            pixels = G<u32>(0x004fd1c0);
            pitch = G<u32>(0x004fd1ac);
        } else {
            mem_set(desc.a, 0, 0x7c);
            *P<u32>(desc.a) = 0x7c;
            if (call_iface(surface, 0x64, 0u, desc.a, 1u, 0u) != 0) return false;
            pixels = *P<u32>(desc.a + 0x24);
            pitch = *P<u32>(desc.a + 0x10);
        }
        switch (flags) {
        case 0: ok = call_this<bool>(0x0042ba90, self, dst, pixels, pitch, src); break;
        case 2: ok = call_this<bool>(0x0042c050, self, dst, pixels, pitch, src); break;
        case 1: case 3: ok = call_this<bool>(0x0042b9c0, self, dst, pixels, pitch, src); break;
        case 0x10: case 0x11: ok = call_this<bool>(0x0042bd70, self, dst, pixels, pitch, src); break;
        case 0x22: ok = call_this<bool>(0x0042c130, self, dst, pixels, pitch, src); break;
        case 0x20: ok = call_this<bool>(0x0042c890, self, dst, pixels, pitch, src); break;
        case 4: case 0x84: ok = call_this<bool>(0x0042bb90, self, dst, pixels, pitch, src); break;
        case 5: case 0x85: ok = call_this<bool>(0x0042bc80, self, dst, pixels, pitch, src); break;
        case 0x102: ok = call_this<bool>(0x0042c220, self, dst, pixels, pitch, src); break;
        default: ok = call_this<bool>(0x0042ba90, self, dst, pixels, pitch, src); break;
        case 0x400: case 0x402: ok = call_this<bool>(0x0042bec0, self, dst, pixels, pitch, src); break;
        case 0x202: ok = call_this<bool>(0x0042c470, self, dst, pixels, pitch, src); break;
        }
        if (surface == G<u32>(0x004fd3c4)) {
            if (!was_locked && G<u8>(0x004fd218) && call_iface(G<u32>(0x004fd3c4), 0x80, 0u) == 0) G<u8>(0x004fd218) = 0;
        } else {
            u32 res = call_iface(surface, 0x80, 0u);
            if (res != 0) return false;
        }
        break;
    }
    }
    return ok;
}
DECOMP_THISCALL(0x0042b050, Image_Draw);
#pragma intrinsic(abs)

// 0042b960: forwards to 0042B050 with the same two rectangles and last argument, but
// passes the field at +1Ch of the given object in place of the object itself.
static void Surface_BlitForward(P<u8> self, Rect src, P<u8> other, Rect dst, u32 flags) {
    call_this(0x0042b050, self, src, *P<u32>(other + 0x1c), dst, flags);
}
DECOMP_THISCALL(0x0042b960, Surface_BlitForward);
#pragma function(abs)

// 0042b9c0: copies the image rectangle s to (d.left, d.top) on a 16-bit
// surface (dst, pitch in bytes), translating each pixel through the palette.
// False when the image has no pixels or no palette. Width and height are taken
// as 16-bit. (d.right and d.bottom are unused.)
// 0042b9c0 Image_Blit: no stand-in. The form it needs:
// `u16 w = s.right - s.left;` as one statement, not `s.right -= s.left` (w a u16, its zero
// extension a CSE temporary in EBP); with no new definition of s.right, s.left keeps the higher tie-break,
// takes EBP first and s.right ESI, so the copy comes before the mask (`mov ebp,esi; and ebp,0FFFFh`).
static bool Image_Blit(u32 self, Rect d, u32 dst, u32 dst_pitch, Rect s) {
    u32 pixels = *P<u32>(self + 0x18);
    if (pixels != 0) {
        u32 palette = *P<u32>(self + 0x14);
        if (palette != 0) {
            u32 src = s.top * *P<u32>(self + 8) + s.left;
            u16 dst_px = dst_pitch >> 1;
            u16 w = s.right - s.left;
            src += *P<u32>(self + 0x18);
            u32 out = dst + (d.top * dst_px + d.left) * 2;
            dst = dst_px - w;
            u32 h = (u16)(s.bottom - s.top);
            s.bottom = *P<u32>(self + 8) - w;
            dst_pitch = (h - 1) * *P<u32>(self + 8) + src;
            dst_pitch += w - 1;
            for (; src < dst_pitch; src += s.bottom) {
                u32 row_end = src + w;
                for (; src < row_end; src++) {
                    *P<u16>(out) = *P<u16>(palette + (u32)*P<u8>(src) * 2);
                    out += 2;
                }
                out += dst * 2;
            }
            return true;
        }
    }
    return false;
}
DECOMP_THISCALL(0x0042b9c0, Image_Blit);

// 0042ba90: the copy with palette entry 0 see-through: before each pixel,
// entry 0 is set to the pixel already on the surface. Width and height are
// taken as 16-bit; an empty rectangle draws nothing (true). The setup is C, the
// pixel loop the original's own hand-written assembly (as 0045c830); h, the
// source step and the surface step live in dst_pitch, s.bottom and dst.
static bool Image_BlitTransparent(u32 self, Rect d, u32 dst, u32 dst_pitch, Rect s) {
    u32 pixels = *P<u32>(self + 0x18);
    if (pixels != 0) {
        u32 palette = *P<u32>(self + 0x14);
        if (palette != 0) {
            u32 w = (u16)(s.right - s.left);
            u32 dst_px = (dst_pitch & 0x1fffe) >> 1;
            dst_pitch = (u16)(s.bottom - s.top);
            if (!w || !dst_pitch) return true;
            d.bottom = dst + (d.top * dst_px + d.left) * 2;
            s.bottom = *P<u32>(self + 8) - w;
            dst_px -= w;
            u32 src = s.top * *P<u32>(self + 8) + s.left;
            src += *P<u32>(self + 0x18);
            u32 pal = palette;
            dst = dst_px << 1;
#ifndef __clang__
    __asm {
        xor eax, eax
        mov edx, pal
        mov esi, src
        mov edi, d.bottom
    row:
        mov ecx, w
        xor eax, eax
    px:
        mov bx, [edi]
        mov al, [esi]
        mov [edx], bx
        add esi, 1
        mov bx, [edx+eax*2]
        dec ecx
        mov [edi], bx
        add edi, 2
        test ecx, ecx
        jnz px
        add esi, s.bottom
        add edi, dst
        mov ebx, dst_pitch
        dec ebx
        mov dst_pitch, ebx
        jnz row
    }
#else
            do {
                for (u32 n = w; n != 0; n--, src++, d.bottom += 2) {
                    *P<u16>(pal) = *P<u16>(d.bottom);
                    *P<u16>(d.bottom) = *P<u16>(pal + (u32)*P<u8>(src) * 2);
                }
                src += s.bottom;
                d.bottom += dst;
            } while (--dst_pitch != 0);
#endif
            return true;
        }
    }
    return false;
}
DECOMP_THISCALL(0x0042ba90, Image_BlitTransparent);
// 0042bb90 Image_DrawDoubled16.
// The forms it needs: the row counter as a plain `u16 y` local (C2 homes it in pitch's dead slot), `stride` declared
// before width and cols, enough empty blocks in front (operand-order keys) and the file position below.
struct Sprite8 {
    u8 pad[0x14];
    u32 palette;
    u32 pixels;
};
// DECOMP_FUNCS 64: functions the original compiled before this one (STAND-IN; 30-123 all match)
// 0042bb90: draws the 8-bit sprite doubled in width and height into 16-bit surface memory `dest` (row pitch
// `pitch` bytes) at (d.left, d.top) through its palette; zero pixels are skipped. Always true.
static bool Image_DrawDoubled16(P<Sprite8> self, Rect d, u32 dest, u32 pitch, Rect s) {
    // STAND-IN: 72 empty blocks (the compiler's operand-order keys need this many expression nodes in front;
    // 48-64 and 100 or more give another order, 68-96 the original's).
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    u16 stride = pitch >> 1;
    u32 width = (u16)(s.right - s.left);
    u32 cols = s.left + width;
    P<u16> out(dest + (d.top * (u32)stride + d.left) * 2);
    for (u16 y = 0; y < (u32)s.bottom; y++) {
        for (u16 col = 0; col < cols; col++) {
            u8 pixel = *P<u8>(self->pixels + y * width + col);
            if (pixel != 0) {
                u16 color = *P<u16>(self->palette + (u32)pixel * 2);
                out[0] = color;
                out[1] = color;
                P<u16>* below = (P<u16>*)&d.right;  // STAND-IN
                *below = out + (u32)stride;
                **below = *out;
                ++*below;
                **below = *out;
            }
            out += 2;
        }
        out += ((u32)stride - width) * 2;
    }
    return true;
}
DECOMP_THISCALL(0x0042bb90, Image_DrawDoubled16);
// DECOMP_FUNCS 64: functions the original compiled before this one (STAND-IN; 36-100 match)
// 0042bc80: draws the 8-bit sprite doubled in width and height into 16-bit surface memory `dest` (row pitch
// `pitch` bytes) at (d.left, d.top) through its palette; every pixel is drawn (opaque). Always true.
static bool Image_DrawDoubled16Opaque(P<Sprite8> self, Rect d, u32 dest, u32 pitch, Rect s) {
    // STAND-IN: 64 empty blocks (the compiler's operand-order keys: d.top * stride loads d.top; 48 to 80 match,
    // 40 and 96 do not).
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    u32 width = (u16)(s.right - s.left);
    u16 stride = pitch >> 1;
    u32 cols = s.left + width;
    P<u16> out(dest + (d.top * (u32)stride + d.left) * 2);
    for (u16 y = 0; y < (u32)s.bottom; y++) {
        for (u16 col = 0; col < cols; col++) {
            u8 pixel = *P<u8>(self->pixels + y * width + col);
            u16 color = *P<u16>(self->palette + (u32)pixel * 2);
            out[0] = color;
            out[1] = color;
            P<u16>* below = (P<u16>*)&d.right;  // STAND-IN: a plain local pointer gives other code
            *below = out + (u32)stride;
            **below = *out;
            ++*below;
            **below = *out;
            out += 2;
        }
        out += ((u32)stride - width) * 2;
    }
    return true;
}
DECOMP_THISCALL(0x0042bc80, Image_DrawDoubled16Opaque);
// 0042bd70: draws the sprite's pixels enlarged three times (each non-zero pixel's palette color
// becomes a 3x3 block) into the 16-bit surface memory `base` (row pitch `pitch` bytes) at
// (x, y); the pixel rows are width = (right - left) wide. Always true.
// DECOMP_SYMBOLS 228: STAND-IN, names the original declared before this function that this file lacks
static bool Sprite8_DrawTriple(P<Sprite8> self, Rect d, u32 base, u32 pitch, Rect s) {
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    { u32 dz = self->pixels; if (dz == 0) { } }  // STAND-IN
    u32 width = (u16)(s.right - s.left);
    u32 cols = s.left + width;
    u16 stride = pitch >> 1;
    u32 rows = (u16)s.top - s.top + s.bottom;
    P<u16> dst(base + (d.top * stride + d.left) * 2);
    for (u16 y = 0; y < rows; y++) {
        for (u16 col = 0; col < cols; col++) {
            P<u16> next = dst + 2;
            u8 pixel = *P<u8>(self->pixels + y * width + col);
            if (pixel != 0) {
                u16 color = *P<u16>(self->palette + (u32)pixel * 2);
                *dst = color;
                next[-1] = color;
                *next = *dst;
                // STAND-IN: the block pointer lives in the unused parameter d.right (a parameter stays
                // live to the end, so its last `p++` is kept as `add eax,2` as in the original).
                P<u16>* p = (P<u16>*)&d.right;
                *p = next + (stride - 2);
                **p = *dst;
                ++*p;
                **p = *dst;
                ++*p;
                **p = *dst;
                *p += stride - 2;
                **p = *dst;
                ++*p;
                **p = *dst;
                ++*p;
                **p = *dst;
            }
            dst += 3;
        }
        dst += (stride - width) * 3;
    }
    return true;
}
DECOMP_THISCALL(0x0042bd70, Sprite8_DrawTriple);

struct ImageHT {  // same layout as Image in an earlier source file
    u32 field_0, field_4;
    u32 pitch;          // +08 row pitch in bytes
    u32 field_c, field_10;
    u32 palette;        // +14 256 16-bit colors
    u32 pixels;         // +18
};
// 0042bec0: the copy drawn half see-through: color 0 is skipped, every other
// color is averaged with the pixel under it (each channel halved; the mask
// clears each channel's lowest bit first, using the color layout's channel
// shifts 0048527C / 00485278, one less for layout 235h in 00485274). Palette
// entries 0 and 1 are set as in 0042c050 on the way. The image's pixels are
// re-read through +18h for every pixel. The row end lives in the dead `d` parameter (STAND-IN: the
// original surely had a row_end local; this only puts it in d's frame slot as the original does),
// the original), src steps in the outer for(), and 00485278 is mentioned first in both mask arms (load order).
// DECOMP_PLAIN
static bool Image_BlitHalfTransparent(P<ImageHT> self, Rect d, u32 dst, u32 dst_pitch, Rect s) {
    u32 w = (u16)(s.right - s.left);
    u32 h = (u16)(s.bottom - s.top);
    P<u16> palette(self->palette);
    u32 dst_px = dst_pitch >> 1;
    P<u16> out(dst + (dst_px * d.top + d.left) * 2);
    u32 src = s.top * self->pitch + s.left;  // offset into the pixels
    u16 mask;
    if (G<u32>(0x00485274) == 0x235) {
        mask = ~((u16)(1 << G<u32>(0x00485278)) | (u16)(1 << (G<u32>(0x0048527c) - 1)) | 1);
    } else {
        mask = ~((u16)(1 << G<u32>(0x00485278)) | (u16)(1 << G<u32>(0x0048527c)) | 1);
    }
    P<u16> end = out + ((h - 1) * dst_px + w);
    u16 dst_skip = (u16)(dst_px - w);
    u16 src_skip = (u16)self->pitch - (u16)w;
    for (; out < end; out += (u32)dst_skip, src += src_skip) {
        d.left = out + (u32)w;  // d is dead: it holds the row end
        for (; out < P<u16>((u32)d.left); out++) {
            palette[0] = *out;
            u16 index = *P<u8>(src + self->pixels);
            if (index != 0) {
                palette[1] = (u16)(*out >> 1) & G<u16>(0x00485280);
                *out = ((*P<u16>(self->palette + (u32)index * 2) & mask) >> 1) + ((*out & mask) >> 1);
            }
            src++;
        }
    }
    return true;
}
DECOMP_THISCALL(0x0042bec0, Image_BlitHalfTransparent);

// 0042c050 Image_BlitBlended: no stand-in. The forms it needs:
// the row loop as `h--; for (y = 0; y <= h; y++)` (C2's trip count h + 1 gives dec edx / inc edx after the w
// test); h computed before the out row, so EAX (s.top), ECX (this) and EDX (h) are all busy and the out-row
// chain takes EDI; `s.top * self->pitch` read inline (the pitch local after it) so s.top is the imul target;
// w a plain local (asm-referenced, so in memory anyway): its temporary is no rotation step, and the palette
// store before the mask then gives palette EAX, mask ECX. Rect parameters: fields hold the out row (dst_pitch),
// source row (dst), palette (d.bottom) and row count (s.bottom) where the original packed its locals.
// 0042c050: the same copy, with see-through colors: before each pixel,
// palette entry 0 is set to the pixel already on the surface (transparent) and
// entry 1 to it at half brightness (shadow; the mask 00485280 * 2, kept in
// 00485248, drops the bit each color channel shifts into its neighbor).
// The original's inner loop is hand-written inline assembly, so this build uses __asm;
// other compilers get the plain C form.
static bool Image_BlitBlended(u32 self, Rect d, u32 dst, u32 dst_pitch, Rect s) {
    u32 dst_px = dst_pitch >> 1;
    u32 w = s.right - s.left;
    u32 h = s.bottom - s.top;
    dst_pitch = dst + (dst_px * d.top + d.left) * 2;
    dst = s.top * *P<u32>(self + 8) + *P<u32>(self + 0x18) + s.left;
    u32 pitch = *P<u32>(self + 8);
    d.bottom = *P<u32>(self + 0x14);
    G<u32>(0x00485248) = (u32)G<u16>(0x00485280) << 1;
    if (h == 0 || w == 0) return true;
    h--;
    u32 step = dst_px * 2;
    for (u32 y = 0; y <= h; y++) {
#ifndef __clang__
        __asm {
            mov edi, dst_pitch
            mov esi, dst
            mov edx, d.bottom
            mov eax, w
            xor ebx, ebx
            push ebp
            mov ebp, eax
            xor eax, eax
            mov ecx, g_00485248_u32
        px:
            mov ax, [edi]
            mov bl, [esi]
            mov [edx], ax
            and eax, ecx
            shr eax, 1
            add edi, 2
            mov [edx+2], ax
            inc esi
            mov ax, [edx+ebx*2]
            dec ebp
            mov [edi-2], ax
            jnz px
            pop ebp
        }
#else
        u32 out = dst_pitch, src = dst;
        P<u16> palette(d.bottom);
        for (u32 n = w; n != 0; n--) {
            u16 under = *P<u16>(out);
            palette[0] = under;
            palette[1] = (u16)(((u32)under & G<u32>(0x00485248)) >> 1);
            out += 2;
            *P<u16>(out - 2) = palette[*P<u8>(src++)];
        }
#endif
        dst_pitch += step;
        dst += pitch;
    }
    return true;
}
DECOMP_THISCALL(0x0042c050, Image_BlitBlended);

struct Shade565b {  // the pixel-shading object of 0042c220: width at +8, scratch pair at +14h, source bytes at +18h
    u8 pad0[8];
    s32 width;  // +8
    u8 pad1[0x14 - 0xc];
    P<u16> pair;  // +14h
    P<u8> data;  // +18h
};

// 0042c130: shades a block of 16-bit pixels at (x, y) of the surface bits `bits` (pitch in bytes):
// each pixel is kept with its halved and masked (00485280) value in the pair at +14h, then replaced
// by the pair entry chosen by the object's byte data read backwards from (right, top). Always true.
// The dead parameters carry the loop state: pitch the row count, bits the destination skip, left
// the source skip (the original's spill slots).
// DECOMP_PLAIN
static bool Shade_BlockMirrored(P<Shade565b> self, Rect d, u32 bits, u32 pitch, Rect s) {
    u32 half = pitch >> 1;
    u32 cols = s.right - s.left;
    pitch = s.bottom - s.top;
    P<u16> out = self->pair;
    P<u16> dst = (half * d.top + d.left) * 2 + bits;
    P<u8> src = s.top * self->width + self->data + s.right;
    bits = half - cols;
    s.left = self->width + cols;
    G<u32>(0x00485248) = (u32)G<u16>(0x00485280) << 1;
    if (pitch != 0 && cols != 0) {
        for (; pitch > 0; pitch--) {
            for (u32 n = cols; n > 0; n--) {
                *out = *dst;
                *dst = *dst >> 1;
                *dst = G<u16>(0x00485280) & *dst;
                out[1] = *dst;
                u32 c = *src;
                src--;
                *dst = self->pair[c];
                dst++;
            }
            src = src + s.left;
            dst = dst + bits;
        }
    }
    return true;
}
DECOMP_THISCALL(0x0042c130, Shade_BlockMirrored);

struct Shade565c {  // the pixel-shading object of 0042c220: width at +8, scratch pair at +14h, source bytes at +18h
    u8 pad0[8];
    s32 width;  // +8
    u8 pad1[0x14 - 0xc];
    P<u16> pair;  // +14h
    P<u8> data;  // +18h
};

// 0042c220: darkens every other row of a block of 16-bit pixels at pos of the surface bits `bits`
// (pitch in bytes) by the indices in the object's byte data at (r.left, r.top), starting on an even
// row; each pixel goes through the two-entry table at +14h (the pixel, and the pixel halved and
// masked by 00485280). The pitch parameter becomes the row counter. Always true.
static bool Shade_Block(P<Shade565c> self, Rect pos, u32 bits, u32 pitch,
                        Rect r) {
    u32 half = pitch >> 1;
    if (r.top % 2 != 0) {
        r.top = r.top + 1;
        pos.top = pos.top + 1;
    }
    u32 cols = (u16)(r.right - r.left);
    u32 rows = (u16)(r.bottom - r.top);
    P<u16> dst = bits + (half * pos.top + pos.left) * 2;
    s32 src = r.top * self->width + r.left;
    for (pitch = 0; (pitch & 0xffff) < rows; pitch += 2) {
        for (u16 col = 0; col < cols; col++) {
            u8 idx = self->data[src];
            *self->pair = *dst;
            self->pair[1] = (*dst >> 1) & G<u16>(0x00485280);
            *dst = self->pair[idx];
            src++;
            dst++;
        }
        dst += half * 2 - cols;
        src += self->width;
        src += self->width - cols;
    }
    return true;
}
DECOMP_THISCALL(0x0042c220, Shade_Block);

// An 8-bit bitmap: width/pitch at +8, pixels at +18h.
struct Bitmap8 {
    u8 pad00[8];
    s32 pitch;        // 08
    u8 pad0c[0xc];
    P<u8> pixels;     // 18
};
#pragma intrinsic(abs)

// 0042c330: copies the source rectangle (x0, y0, x1, y1) of this bitmap to the buffer at
// base + y * stride + x, skipping pixels that are 0 (transparent).
static void Bitmap8_BlitTransparent(P<Bitmap8> self, Rect at, u32 base, s32 stride, Rect part) {
    u32 w = (part.right - part.left) & 0xffff;
    u32 h = (part.bottom - part.top) & 0xffff;
    P<u8> dst = base + at.top * stride + at.left;
    s32 src = part.top * self->pitch + part.left;
    base = 0;  // the original reuses the parameter slot as the row counter
    if (h > 0) {
        do {
            u32 col = 0;
            if (w > 0) {
                do {
                    u8 c = self->pixels[src];
                    if (c != 0) *dst = c;
                    dst++;
                    src++;
                    col++;
                } while ((col & 0xffff) < w);
            }
            dst += stride - w;
            src += self->pitch - w;
            base++;
        } while ((base & 0xffff) < h);
    }
}
DECOMP_THISCALL(0x0042c330, Bitmap8_BlitTransparent);

// 0042c3d0: the same without the transparency test.
static void Bitmap8_Blit(P<Bitmap8> self, Rect at, u32 base, s32 stride, Rect part) {
    u32 w = (part.right - part.left) & 0xffff;
    u32 h = (part.bottom - part.top) & 0xffff;
    P<u8> dst = base + at.top * stride + at.left;
    s32 src = part.top * self->pitch + part.left;
    base = 0;  // the original reuses the parameter slot as the row counter
    if (h > 0) {
        do {
            u32 col = 0;
            if (w > 0) {
                do {
                    *dst = self->pixels[src];
                    dst++;
                    src++;
                    col++;
                } while ((col & 0xffff) < w);
            }
            dst += stride - w;
            src += self->pitch - w;
            base++;
        } while ((base & 0xffff) < h);
    }
}
DECOMP_THISCALL(0x0042c3d0, Bitmap8_Blit);
