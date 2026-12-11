// obj33_0042c470: object 33 of the game code, functions 0042c470..0042cc60; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
#include <stdlib.h>

struct Shade565c {  // the pixel-shading object of 0042c220: width at +8, scratch pair at +14h, source bytes at +18h
    u8 pad0[8];
    s32 width;  // +8
    u8 pad1[0x14 - 0xc];
    P<u16> pair;  // +14h
    P<u8> data;  // +18h
};

// 0042c470: like 0042c220 for every other pixel (a checkerboard starting from the parity of row
// r.top, kept running across rows): each chosen pixel goes with its halved and masked (00485280)
// value into the pair at +14h and becomes the pair entry chosen by the object's byte data. Always true.
static bool Shade_Checkered(P<Shade565c> self, Rect pos, u32 bits, u32 pitch,
                            Rect r) {
    u32 half = pitch >> 1;
    bool on = r.top % 2 != 0 ? true : false;
    u32 cols = (r.right - r.left) & 0xffff;
    P<u16> px;
    u32 rows = (r.bottom - r.top) & 0xffff;
    P<u16> dst = bits + (half * pos.top + pos.left) * 2;
    s32 src = r.top * self->width + r.left;
    bits = 0;
    if (rows > 0u) {
        do {
            u32 i = 0;
            if (cols > 0u) {
                do {
                    if (on) {
                        px = dst;
                        P<u16> cur = px;
                        u8 idx;
                        idx = self->data[src];
                        *self->pair = *cur;
                        self->pair[1] = (*cur >> 1) & G<u16>(0x00485280);
                        *cur = self->pair[idx];
                    }
                    on = !on;
                    dst++;
                    src++;
                    i++;
                } while ((i & 0xffff) < cols);
            }
            dst += half - cols;
            src = src + (self->width - cols);
            bits = bits + 1;
        } while ((bits & 0xffff) < rows);
    }
    return true;
}
DECOMP_THISCALL(0x0042c470, Shade_Checkered);

static const u32 SetRect = 0x00477384;
static const u32 IntersectRect = 0x0047726c;
static const u32 IsRectEmpty = 0x00477268;

// SetRect from a corner and a size (inline, as the original's helper was).
static inline void Rect_SetSize(u32 r, u32 x, u32 y, u32 w, u32 h) { call_import(SetRect, r, x, y, x + w, y + h); }

// 0042c590: a near copy of 0042c700 (an earlier source file), written the way that one matched, with two
// differences kept from the original: the source rectangle src is intersected with itself instead of with
// the image's rectangle (which is still set up, unused), and the answer is always false. Clips src (out:
// the clipped source) to the point dst (out: the clipped destination rectangle) on a DirectDraw surface
// (its size from GetSurfaceDesc, vtable 58h). (The fourth argument is unused.)
static bool Image_ClipCopyRects2(P<u32> self, u32 dst, u32 surface, u32 src, u32) {
    StackBuf bS(16);
    StackBuf bT(16);
    StackBuf bD(16);
    StackBuf bRS(16);
    StackBuf bRI(16);
    StackBuf bDE(0x7c);
    P<s32> S(bS.a), T(bT.a), D(bD.a);
    u32 r_surface = bRS.a, r_image = bRI.a;
    P<u32> desc(bDE.a);
    s32 x, y;
    u32 w, h;
    u32 sl, st;
    for (u32 i = 0; i < 31; i++) desc[i] = 0;
    desc[0] = 0x7c;
    rt_call(*P<u32>(*P<u32>(surface) + 0x58), surface, desc.a);  // GetSurfaceDesc
    call_import(SetRect, r_surface, 0u, 0u, desc[3], desc[2]);
    call_import(SetRect, r_image, 0u, 0u, self[2], self[3]);
    x = *P<s32>(dst); y = *P<s32>(dst + 4);
    x -= *P<s32>(src) < 0 ? *P<s32>(src) : 0;
    y -= *P<s32>(src + 4) < 0 ? *P<s32>(src + 4) : 0;
    call_import(IntersectRect, S.a, src, src);
    if (call_import(IsRectEmpty, S.a)) return false;
    D[0] = (s32)x;
    D[1] = (s32)y;
    D[2] = (s32)(x + (u32)S[2] - (u32)S[0]);
    D[3] = (s32)(y + (u32)S[3] - (u32)S[1]);
    call_import(IntersectRect, T.a, D.a, r_surface);
    if (call_import(IsRectEmpty, T.a)) return false;
    if ((s32)x > 0) x = 0;
    if ((s32)y > 0) y = 0;
    sl = (u32)S[0] - x; st = (u32)S[1] - y;
    w = (u32)T[2] - (u32)T[0]; h = (u32)T[3] - (u32)T[1];
    Rect_SetSize(dst, (u32)T[0], (u32)T[1], w, h);
    Rect_SetSize(src, sl, st, w, h);
    return false;
}
DECOMP_THISCALL(0x0042c590, Image_ClipCopyRects2);

// 0042c700: clips a copy of the image's rectangle src (in: source rectangle;
// out: the clipped source) to the point dst (in: top-left destination point;
// out: the clipped destination rectangle) on a DirectDraw surface (its size
// from GetSurfaceDesc, vtable 58h). Negative source edges move the destination
// the other way. False when nothing is left. (The fourth argument is unused.)
// Matches with x/y, w/h, sl/st declared without values right after `desc`, w/h before sl/st.
static bool Image_ClipCopyRects(P<u32> self, u32 dst, u32 surface, u32 src, u32) {
    StackBuf bS(16);
    StackBuf bT(16);
    StackBuf bD(16);
    StackBuf bRS(16);
    StackBuf bRI(16);
    StackBuf bDE(0x7c);
    P<s32> S(bS.a), T(bT.a), D(bD.a);
    u32 r_surface = bRS.a, r_image = bRI.a;
    P<u32> desc(bDE.a);
    s32 x, y;
    u32 w, h;
    u32 sl, st;
    for (u32 i = 0; i < 31; i++) desc[i] = 0;
    desc[0] = 0x7c;
    rt_call(*P<u32>(*P<u32>(surface) + 0x58), surface, desc.a);  // GetSurfaceDesc
    call_import(SetRect, r_surface, 0u, 0u, desc[3], desc[2]);
    call_import(SetRect, r_image, 0u, 0u, self[2], self[3]);
    x = *P<s32>(dst); y = *P<s32>(dst + 4);
    x -= *P<s32>(src) < 0 ? *P<s32>(src) : 0;
    y -= *P<s32>(src + 4) < 0 ? *P<s32>(src + 4) : 0;
    call_import(IntersectRect, S.a, r_image, src);
    if (call_import(IsRectEmpty, S.a)) return false;
    D[0] = (s32)x;
    D[1] = (s32)y;
    D[2] = (s32)(x + (u32)S[2] - (u32)S[0]);
    D[3] = (s32)(y + (u32)S[3] - (u32)S[1]);
    call_import(IntersectRect, T.a, D.a, r_surface);
    if (call_import(IsRectEmpty, T.a)) return false;
    if ((s32)x > 0) x = 0;
    if ((s32)y > 0) y = 0;
    sl = (u32)S[0] - x; st = (u32)S[1] - y;
    w = (u32)T[2] - (u32)T[0]; h = (u32)T[3] - (u32)T[1];
    Rect_SetSize(dst, (u32)T[0], (u32)T[1], w, h);
    Rect_SetSize(src, sl, st, w, h);
    return true;
}
DECOMP_THISCALL(0x0042c700, Image_ClipCopyRects);

struct Bitmap8P {
    u8 pad00[8];
    s32 pitch;        // 08
    u8 pad0c[8];
    P<u16> palette;   // 14
    P<u8> pixels;     // 18
};

// 0042c890: copies the source rectangle of this 8-bit bitmap into a 16-bit buffer at (d.x, d.y), mirrored left to
// right, through the palette; color 0 is transparent (left as it was).
// DECOMP_PLAIN
static bool Bitmap8P_BlitMirrored16(P<Bitmap8P> self, Rect d, u32 base, u32 stride, Rect s) {
    u16 half = stride >> 1;
    u16 w = s.right - s.left;
    s32 rows = s.bottom - s.top;  // the height as an int first (the original's form)
    u16 h = rows;
    P<u16> dst = base + (d.top * half + d.left) * 2;
    s32 src = s.top * self->pitch + s.right - 1;
    for (u16 row = h; row > 0; row--) {
        for (u16 n = w; n > 0; n--) {
            u8 c = self->pixels[src];
            if (c != 0) {
                *dst = self->palette[c];
            }
            dst++;
            src--;
        }
        dst += half - w;
        src += self->pitch + w;
    }
    return true;
}
DECOMP_THISCALL(0x0042c890, Bitmap8P_BlitMirrored16);

// An 8-bit bitmap: kind at +4 (0 = plain pixels), pitch +8, pixels +18h.
struct Bitmap8K {
    u8 pad00[4];
    s32 kind;  // +4
    s32 pitch;  // +8
    u8 pad0c[0xc];
    u32 pixels;  // +18h
};

// The pixel scan of 0042c950, inline: as a helper it gives the original's late register saves.
static inline bool Bitmap8K_AnyPixelHere(P<Bitmap8K> self, Rect r) {
    s32 h = r.bottom - r.top;
    s32 w = r.right - r.left;
    u32 p = r.top * self->pitch + self->pixels + r.left;
    for (s32 row = 0; row < h; row++) {
        for (s32 col = 0; col < w; col++) {
            if (*P<u8>(p) != 0) return true;
            p++;
        }
        p += self->pitch - w;
    }
    return false;
}
// 0042c950: does the rectangle hold any nonzero pixel? Bitmaps of another kind (+4h) go through
// 0042C9F0 with the same rectangle.
static bool Bitmap8K_AnyPixel(P<Bitmap8K> self, Rect r) {
    if (self->kind == 0) return Bitmap8K_AnyPixelHere(self, r);
    return call_this<bool>(0x0042c9f0, self, r);
}
DECOMP_THISCALL(0x0042c950, Bitmap8K_AnyPixel);

// A plain pointer on the VC side (Mac: P) lets the compiler keep the pixel pointer in a register.
#ifdef __clang__
typedef P<u16> PixRef;
#else
typedef u16* PixRef;
#endif
// 0042c9f0: true when any pixel of the rectangle `r` of the locked screen surface (pitch 004FD1AC,
// pixels 004FD1C0, 16 bits each) is neither of the two key colors (its field in mask 00485288 shifted
// by 00485278 is 1Fh, or its bits in 00485290 are 1Fh). Locks the surface first when it is not
// (slot 64h, description 004FD19C, flag 004FD218) and unlocks it (slot 80h) after.
static bool Screen_HasInk(Rect r) {
    bool found = false;
    if (G<u8>(0x004fd218) == 0) {
        mem_set(0x004fd19cu, 0, 0x7c);
        G<u32>(0x004fd19c) = 0x7c;
        if (call_iface(G<u32>(0x004fd3c4), 0x64, 0u, 0x004fd19cu, 0u, 0u) == 0) G<u8>(0x004fd218) = 1;
    }
    u32 pitch = (G<s32>(0x004fd1ac) >> 1) & 0xffff;
    u32 cols = (r.right - r.left) & 0xffff;
    u32 rows = (r.bottom - r.top) & 0xffff;
    PixRef px = (PixRef)G<u32>(0x004fd1c0);
    px += pitch * r.top + r.left;
    while (rows > 0u) {
        u32 shift = G<u32>(0x00485278);
        u32 i = 0;
        while (i < cols) {
            u16 pixel = *px;
            u32 a = (G<u32>(0x00485288) & pixel) >> shift;
            u16 b = (u16)G<u32>(0x00485290) & *px;
            if ((u16)a != 0x1f && b != 0x1f) {
                found = true;
                break;
            }
            px++;
            i++;
        }
        px += pitch - cols;
        rows--;
    }
    if (G<u8>(0x004fd218) != 0 && call_iface(G<u32>(0x004fd3c4), 0x80, 0u) == 0) G<u8>(0x004fd218) = 0;
    return found;
}
DECOMP_STDCALL(0x0042c9f0, Screen_HasInk);


struct HitMask {  // an image mask: kind at +4 (1 = 16-bit surface), width at +8, bytes at +18h, surface at +1Ch
    u8 pad0[4];
    s32 kind;  // +4
    s32 width;  // +8
    u8 pad1[0x18 - 0xc];
    P<u8> data;  // +18h
    u32 surface;  // +1Ch
};

// 0042cb10 (miss is volatile: the original keeps it in its frame): true unless (x, y) lies inside the rectangle (left, top, right, bottom) on a set
// pixel: false for a nonzero mask byte, or (kind 1) for a surface pixel whose masked
// channels (00485288 shifted by 00485278, and 00485290) both equal 1Fh.
static u8 Mask_Misses(P<HitMask> self, Rect box, PointC pt) {
    StackBuf desc(0x7c);
    volatile u8 miss = 1;
    if (pt.x < box.left || pt.x > box.right || pt.y < box.top || pt.y > box.bottom) return true;
    if (self->kind == 1) {
        mem_set(desc.a, 0, 0x7c);
        *P<u32>(desc.a) = 0x7c;
        if (call_iface(self->surface, 0x64, 0u, desc.a, 1u, 0u) != 0) {
            rt_call(0x0045bbc0, 1u);
            return false;
        }
        P<u16> at = *P<u32>(desc.a + 0x24) + ((*P<u32>(desc.a + 0x10) >> 1) * pt.y + pt.x) * 2;
        u16 hi = (G<u32>(0x00485288) & *at) >> G<u32>(0x00485278);
        u16 lo = G<u32>(0x00485290) & *at;
        if (hi != 0x1f || lo != 0x1f) miss = 0;
        call_iface(self->surface, 0x80, 0u);
        return miss;
    }
    if (self->data[self->width * pt.y + pt.x] != 0) miss = 0;
    return miss;
}
DECOMP_THISCALL(0x0042cb10, Mask_Misses);
static const u32 Sleep = 0x004770c4;

// Is the game state (004851F4) this value?
static inline bool GameStateIs(s32 state) { return G<s32>(0x004851f4) == state; }
#pragma intrinsic(abs)

// 0042cc60: runs 004616C0(-2) on the object at 004A9AD0; unless 004FD198 is set, runs
// 00457380 on 004AAD08 and 00434690 / 00434970 on 00485448; then, while the game state
// (004851F4) is 3, runs 0041FD00 on 004A99B0 and sleeps 999 ms.
static void WaitWhilePaused() {
    call_this(0x004616c0, 0x004a9ad0, 0xfffffffeu);
    if (G<u8>(0x004fd198) == 0) {
        call_this(0x00457380, 0x004aad08);
        call_this(0x00434690, 0x00485448);
        call_this(0x00434970, 0x00485448);
    }
    while (GameStateIs(3)) {
        call_this(0x0041fd00, 0x004a99b0);
        call_import(Sleep, 999u);
    }
}
DECOMP_CDECL(0x0042cc60, WaitWhilePaused);
