// obj53_00443550: object 53 of the game code, functions 00443550..00445f20; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// (00443550 sits first in this file: its place changes the code of 00435a10/004360b0 otherwise.)
// 00443550: deletes every file the find pattern matches: the pattern text is copied, then
// a 0 byte is stored at the copy's length minus 3 (the original indexes a buffer that
// starts 4 bytes below the copy at length + 1), and for each find result whose name does not start
// with '.', "<copy>\<name>" has its attributes reset to normal and is deleted.
static void Folder_DeleteFiles(u32 pattern) {
    StackBuf find(0x118);
    StackBuf dir(0x504);
    StackBuf file(0x504);
    *P<u8>(dir.a) = G<u8>(0x004851d0);
    mem_set(dir.a + 1, 0, 0x503);
    *P<u8>(file.a) = G<u8>(0x004851d0);
    mem_set(file.a + 1, 0, 0x503);
    str_copy(dir.a, pattern);
    *P<u8>(dir.a - 4 + str_len(dir.a) + 1) = 0;
    u32 h = rt_call(0x00467a20, pattern, find.a);
    if (h != 0xffffffff) {
        do {
            if (*P<u8>(find.a + 0x14) != '.') {
                call_import(0x00477370, file.a, 0x0047e8a0u, dir.a, find.a + 0x14);
                call_import(0x004770f0, file.a, 0x80u);
                call_import(0x004770b8, file.a);
            }
        } while (rt_call(0x00467b50, h, find.a) == 0);
        rt_call(0x00467c70, h);
    }
}
DECOMP_STDCALL(0x00443550, Folder_DeleteFiles);

// 00443670: the cached count at +0B10h; when negative, recounts (and frees) the kind 2 list and caches it.
static inline s16 CountFreeKind2(P<u8> self) {
    s16 n = 0;
    P<u8> p = call_this(0x004446f0, self, 2u, 0u);
    while (p.a != 0) {
        P<u8> cur = p;
        p = *P<u32>(cur + 0x504);
        n++;
        rt_call(0x00465cd0, cur);
    }
    return n;
}
static s16 Obj_Kind2Count(P<u8> self) {
    s16 n = *P<s16>(self + 0xb10);
    if (n < 0) {
        s16 c = CountFreeKind2(self);
        *P<s16>(self + 0xb10) = c;
        return c;
    }
    return n;
}
DECOMP_THISCALL(0x00443670, Obj_Kind2Count);

struct Entry6 { u8 kind; u8 used; u8 rest[4]; };
struct EntryTable { u8 pad[0x96]; Entry6 e[128]; };  // 6 bytes each from +96h
struct Panel4436 {
    u8 pad0[0x404];
    u32 stamp;        // +404h
    u32 marks[0x100]; // +408h
    u8 pad808[0xb08 - 0x808];
    P<u32> icon;      // +B08h
    u32 iconId;       // +B0Ch
};

// 004436c0: draws the panel on a surface (iface): makes its picture once (004855E8 id 3CBD,
// virtual 4), bumps the stamp (resetting the marks when it runs out), draws the last used
// entry of the table (004440a0), then frames the rectangle with the stock brush 4.
static void Panel4436_Draw(P<Panel4436> self, P<EntryTable> table, P<u32> iface, Rect r, u32 extra) {
    StackBuf dc(4);
    *P<u32>(dc.a) = 0;
    if (self->iconId == 0) {
        P<u32> pic = call_this(0x00446ea0, 0x004855e8u, 0x3cbdu);
        self->icon = pic;
        self->iconId = call_virtual(pic, 4, 0u, 0u);
    }
    self->stamp++;
    if (self->stamp > 0xefffffffu) {
        self->stamp = 1;
        for (u32 i = 0; i < 0x100; i++) self->marks[i] = 1;
    }
    s32 i = 0x7f;
    P<u8> flag = (P<u8>)((u32)table + 0x391);
    for (; i >= 0; i--, flag = flag - 6) {
        if (*flag != 0) {
            call_this(0x004440a0, self, iface, r, (u32)table + (i + 0x19) * 6, extra);
            break;
        }
    }
    call_iface(iface, 0x44, dc.a);
    call_import(0x00477270, *P<u32>(dc.a), PARAM_ADDR(r, 8), call_import(0x00477074, 4u));
    call_iface(iface, 0x68, *P<u32>(dc.a));
}
DECOMP_THISCALL(0x004436c0, Panel4436_Draw);

// 004437c0: draws an item card (info) on a surface into box: a big card is filled with the item's
// color (004441c0 of +40h..42h) and shows its entries (004440a0, 6 bytes each from +96h); a small
// one is cleared (stock brush 0), framed with clip when given, and gets its name (+43h), a divider,
// three lines with the title (+10h, or 0047EC70), strings 64h and 65h and the text at +25h, and its
// corner images (00443ff0, 00443f00). Then the picture (+B0Ch) when +3Ah is set, and a black frame.
static void Panel4436_DrawCard(P<Panel4436> self, u8 big, P<u8> info, P<u32> surface, Rect box, u32 hwnd, u32 clip) {
    StackVar<u32> dc;
    *P<u32>(dc.a) = 0;
    StackBuf caption(16);
    StackBuf label(16);
    StackBuf frame(16);
    StackBuf r(16);
    *P<u32>(caption.a) = G<u32>(0x0047e4c4);
    mem_set(caption.a + 4, 0, 12);
    *P<u32>(label.a) = G<u32>(0x0047ec74);
    *P<u16>(label.a + 4) = G<u16>(0x0047ec78);
    mem_set(label.a + 6, 0, 10);
    u32 oldFont;
    u32 brush = call_import(0x00477070, 0xe6e6e6u);
    if (self->iconId == 0) {
        P<u32> pic = call_this(0x00446ea0, 0x004855e8u, 0x3cbdu);
        self->icon = pic;
        self->iconId = call_virtual(pic, 4, 0u, 0u);
    }
    call_this(0x00447330, 0x004855e8u, 100u, caption.a, 0x10u);
    call_this(0x00447330, 0x004855e8u, 0x65u, label.a, 0x10u);
    if (++self->stamp > 0xefffffffu) {
        self->stamp = 1;
        for (u32 i = 0; i < 0x100; i++) self->marks[i] = 1;
    }
    call_iface(surface, 0x44, dc.a);
    if (big != 0) {
        u32 fill = call_import(0x00477070, call_this(0x004441c0, self, (u8)info[0x40], (u8)info[0x41], (u8)info[0x42]));
        call_import(0x004772e8, *P<u32>(dc.a), PARAM_ADDR(box, 12), fill);
        call_import(0x00477048, fill);
    } else {
        call_import(0x004772e8, *P<u32>(dc.a), PARAM_ADDR(box, 12), call_import(0x00477074, 0u));
        if (clip != 0) {
            call_import(0x004772e8, *P<u32>(dc.a), clip, brush);
            call_import(0x00477254, *P<u32>(dc.a), clip, 5u, 0xfu);
        }
        P<Rect>(r.a)->left = box.left + 10;
        P<Rect>(r.a)->right = (box.right - box.left) / 2 + P<Rect>(r.a)->left - 0x14;
        P<Rect>(r.a)->top = box.top + 10;
        P<Rect>(r.a)->bottom = box.bottom - 10;
        if (clip != 0) {
            *P<Rect>(frame.a) = *P<Rect>(r.a);
            call_import(0x00477290, frame.a, 2u, 2u);
            call_import(0x004772e8, *P<u32>(dc.a), frame.a, brush);
            call_import(0x00477254, *P<u32>(dc.a), frame.a, 0xau, 0xfu);
        }
        P<u8> name = info + 0x43;
        if ((s32)str_len(name) > 0) {
            u32 oldColor = call_import(0x00477060, *P<u32>(dc.a), 0xff5c00u);
            u32 oldMode = call_import(0x00477064, *P<u32>(dc.a), 1u);
            oldFont = call_import(0x0047703c, *P<u32>(dc.a), G<u32>(0x004855f4));
            call_import(0x00477348, *P<u32>(dc.a), name, -1, r.a, 0x2810u);
            call_import(0x0047703c, *P<u32>(dc.a), oldFont);
            call_import(0x00477060, *P<u32>(dc.a), oldColor);
            call_import(0x00477064, *P<u32>(dc.a), oldMode);
        }
        u32 pen = call_import(0x00477058, 0u, 2u, 0x808080u);
        u32 oldPen = call_import(0x0047703c, *P<u32>(dc.a), pen);
        s32 x = (box.right - box.left) / 2 + box.left;
        call_import(0x0047707c, *P<u32>(dc.a), x, box.top + 10, 0u);
        call_import(0x00477080, *P<u32>(dc.a), x, box.bottom - 10);
        x += 10;
        s32 y = (box.bottom - box.top) / 2 + box.top;
        if (clip == 0) {
            call_import(0x0047707c, *P<u32>(dc.a), x, y, 0u);
            call_import(0x00477080, *P<u32>(dc.a), box.right - 0x14, y);
        }
        if (clip != 0) P<Rect>(r.a)->left = x + 4;
        else P<Rect>(r.a)->left = x;
        P<Rect>(r.a)->top = y - 0x14;
        P<Rect>(r.a)->bottom = y;
        P<Rect>(r.a)->right = box.right - 0x14;
        oldFont = call_import(0x0047703c, *P<u32>(dc.a), G<u32>(0x004855f0));
        u32 oldColor = call_import(0x00477060, *P<u32>(dc.a), 0xff5c00u);
        u32 oldMode = call_import(0x00477064, *P<u32>(dc.a), 1u);
        P<u8> title = info + 0x10;
        if (str_len(title) != 0) call_import(0x00477348, *P<u32>(dc.a), title, -1, r.a, 0u);
        else call_import(0x00477348, *P<u32>(dc.a), 0x0047ec70u, -1, r.a, 0u);
        y -= 0x1e;
        if (clip == 0) {
            call_import(0x0047707c, *P<u32>(dc.a), x, y, 0u);
            call_import(0x00477080, *P<u32>(dc.a), box.right - 0x14, y);
        }
        P<Rect>(r.a)->top = y - 0x14;
        P<Rect>(r.a)->left = x;
        P<Rect>(r.a)->bottom = y;
        P<Rect>(r.a)->right = box.right - 0x14;
        call_import(0x0047703c, *P<u32>(dc.a), G<u32>(0x004855f0));
        call_import(0x00477348, *P<u32>(dc.a), caption.a, -1, r.a, 0u);
        y += 0x3c;
        call_import(0x0047707c, *P<u32>(dc.a), x, y, 0u);
        call_import(0x00477080, *P<u32>(dc.a), box.right - 0x14, y);
        P<Rect>(r.a)->top = y - 0x14;
        P<Rect>(r.a)->right = box.right - 0x14;
        P<Rect>(r.a)->left = x;
        P<Rect>(r.a)->bottom = y;
        call_import(0x00477348, *P<u32>(dc.a), label.a, -1, r.a, 0u);
        call_import(0x0047703c, *P<u32>(dc.a), oldFont);
        y += 0x1e;
        call_import(0x0047707c, *P<u32>(dc.a), x, y, 0u);
        call_import(0x00477080, *P<u32>(dc.a), box.right - 0x14, y);
        call_import(0x0047703c, *P<u32>(dc.a), G<u32>(0x004855f0));
        P<Rect>(r.a)->left = x;
        P<Rect>(r.a)->top = y - 0x14;
        P<Rect>(r.a)->bottom = y;
        P<Rect>(r.a)->right = box.right - 0x14;
        call_import(0x00477348, *P<u32>(dc.a), info + 0x25, -1, r.a, 0u);
        call_import(0x0047703c, *P<u32>(dc.a), oldFont);
        call_import(0x0047703c, *P<u32>(dc.a), oldPen);
        call_import(0x00477060, *P<u32>(dc.a), oldColor);
        call_import(0x00477064, *P<u32>(dc.a), oldMode);
        call_import(0x00477048, pen);
    }
    call_iface(surface, 0x68, *P<u32>(dc.a));
    if (big != 0) {
        s32 i = 0;
        P<u8> e = info + 0x96;
        for (; i < 0x80; i++, e = e + 6) {
            if (e[1] == 0) break;
            call_this(0x004440a0, self, surface, box, e, hwnd);
        }
    } else {
        call_this(0x00443ff0, self, surface, box, (u8)info[0x93], hwnd);
        call_this(0x00443f00, self, surface, box, (u8)info[0x94], (u8)info[0x95], hwnd);
    }
    if (*P<s16>(info + 0x3a) != 0) {
        P<Rect>(r.a)->top = box.top - 0xb;
        P<u32> pic = self->iconId;
        P<Rect>(r.a)->left = box.left + 0x14;
        P<Rect>(r.a)->right = P<Rect>(r.a)->left + pic[2];
        P<Rect>(r.a)->bottom = P<Rect>(r.a)->top + pic[3];
        call_this(0x0042b050, pic, *P<Rect>(r.a), surface, Rect(0, 0, pic[2], pic[3]), 0u);
    }
    call_iface(surface, 0x44, dc.a);
    call_import(0x00477270, *P<u32>(dc.a), PARAM_ADDR(box, 12), call_import(0x00477074, 4u));
    call_iface(surface, 0x68, *P<u32>(dc.a));
    call_import(0x00477048, brush);
}
DECOMP_THISCALL(0x004437c0, Panel4436_DrawCard);

// An image object (004442b0): width at +8, height at +0Ch.
struct ImageObj {
    u32 vtbl, unknown;
    s32 width, height;
};

// 00443f00: like 00443ff0 for the image variant 1Eh: counts up the generation (+404h; when it
// passes 0EFFFFFFFh restarts at 1 and sets the 256 entries from +408h to 1), fetches the image
// (004442b0), puts a copy of the rectangle as wide and as tall as the image (its right edge
// kept), moved 10 left and 10 down, and draws the image there (0042b050) from its own full
// size. The image is then deleted (virtual slot 0).
static void Obj_DrawCornerImage1e(P<u8> self, u32 target, Rect area, u8 flag, u8 variant, u32 unused) {
    if (++*P<u32>(self + 0x404) > 0xefffffff) {
        *P<u32>(self + 0x404) = 1;
        P<u32> p = self + 0x408;
        for (s32 n = 0x100; n != 0; n--) {
            *p = 1;
            p = p + 1;
        }
    }
    Rect box;  // declared outside the if: inside it the box.left store moves after the OffsetRect pushes
    P<ImageObj> img = call_this(0x004442b0, self, 0x1eu, variant, flag, 0u);
    if (img.a != 0) {
        call_import(0x00477354, PARAM_ADDR(box, 0), PARAM_ADDR(area, 4));
        box.left = box.right - img->width;
        box.bottom = box.top + img->height;
        call_import(0x00477374, PARAM_ADDR(box, 0), 0xfffffff6u, 10u);
        call_this(0x0042b050, img, box, target, Rect(0, 0, img->width, img->height), 0u);
        call_virtual(img, 0, 1u);
    }
}
DECOMP_THISCALL(0x00443f00, Obj_DrawCornerImage1e);

// 00443ff0: bumps the counter at +404h (when it passes EFFFFFFFh it restarts at 1 and the 256
// values at +408h are set to 1), fetches image 1Fh (004442b0), draws it with its top right
// corner at (area.right - 1, area.top + 1) through 0042b050 and deletes it.
static void Obj_DrawCornerImage(P<u8> self, u32 target, Rect area, u8 variant, u32 /*unused*/) {
    if (++*P<u32>(self + 0x404) > 0xefffffff) {
        *P<u32>(self + 0x404) = 1;
        P<u32> p = self + 0x408;
        for (s32 n = 0x100; n != 0; n--) {
            *p = 1;
            p = p + 1;
        }
    }
    P<u32> img = call_this(0x004442b0, self, 0x1fu, 1u, variant, 0u);
    if (img.a != 0) {
        area.right -= 1;
        area.left = area.right - img[2];
        area.top += 1;
        area.bottom = area.top + img[3];
        call_this(0x0042b050, img, area, target, Rect(0, 0, img[2], img[3]), 0u);
        call_virtual(img, 0, 1u);
    }
}
DECOMP_THISCALL(0x00443ff0, Obj_DrawCornerImage);

struct IconImage {  // a picture from 004442b0
    u32 vtbl;
    u32 pad4;
    u32 width;   // +8
    u32 height;  // +0Ch
};

// 004440a0: draws one icon from a 5-byte record (kind in bits 3 up, variant in bits 0-2, key
// byte 1, half-unit offsets at 2 and 4) centered on the offsets, clipped to the rectangle
// (left, top, right, bottom), into the surface (0042b050), then deletes it.
static void Icon_DrawClipped(P<u8> self, u32 surf, Rect clip, P<u8> rec, u32 unused) {
    P<IconImage> icon = call_this(0x004442b0, self, (u8)(rec[0] >> 3), (u8)((rec[0] & 7) + 1), (u8)rec[1], (u8)0);
    if (icon != 0) {
        Rect src;
        Rect dst;
        dst.left = (u32)rec[2] * 2 - (icon->width >> 1) + clip.left;
        dst.right = dst.left + icon->width;
        dst.top = (u32)rec[4] * 2 - (icon->height >> 1) + clip.top;
        dst.bottom = dst.top + icon->height;
        src.left = 0;
        src.right = icon->width;
        src.bottom = icon->height;
        src.top = 0;
        if (dst.left < clip.left) {
            src.left = clip.left - dst.left;
            dst.left = clip.left;
        }
        if (dst.top < clip.top) {
            src.top = clip.top - dst.top;
            dst.top = clip.top;
        }
        if (dst.right > clip.right) {
            src.right += clip.right - dst.right;
            dst.right = clip.right;
        }
        if (dst.bottom > clip.bottom) {
            src.bottom += clip.bottom - dst.bottom;
            dst.bottom = clip.bottom;
        }
        call_this(0x0042b050, icon, dst, surf, src, 0u);
        call_virtual(icon, 0, 1u);
    }
}
DECOMP_THISCALL(0x004440a0, Icon_DrawClipped);

// 004441c0: mixes three 8-bit amounts (a, b, c) into a color: starting from 255 on every
// channel, each amount lowers two channels and raises the third (b: -b, +b/4, +b/2;
// c: -c, -c/2, +c/3; a: -a, -a, +a/3), each channel is clamped to 0..255 and packed as
// 0x0000GGRR-style bytes (r in bits 0-7, then the two others at 8 and 16).
static u32 Color_Mix(u8 a, u8 b, u8 c) {
    s32 chan2 = 0xff;
    s32 chan1 = 0xff;
    s32 chan0 = 0xff;
    if (b != 0) {
        chan2 = 0xff - (u32)b;
        chan0 = (b >> 2) + 0xff;
        chan1 = (b >> 1) + 0xff;
    }
    if (c != 0) {
        chan0 = chan0 - c;
        chan1 = chan1 - (u32)(c >> 1);
        chan2 = chan2 + c / 3;
    }
    if (a != 0) {
        chan2 = chan2 - a;
        chan1 = chan1 - a;
        chan0 = chan0 + a / 3;
    }
    if (chan0 < 0) chan0 = 0;
    if (chan1 < 0) chan1 = 0;
    if (chan2 < 0) chan2 = 0;
    if (chan0 > 0xff) chan0 = 0xff;
    if (chan1 > 0xff) chan1 = 0xff;
    if (chan2 > 0xff) chan2 = 0xff;
    return (((u32)(((u8)chan2 << 8) | (u8)chan1)) << 8) | (chan0 & 0xff);
}
DECOMP_STDCALL(0x004441c0, Color_Mix);

// The three bytes that name a picture: set, kind, number.
struct PicKey {
    u8 set, kind, number;
};

// A cache of 256 loaded clip-art pictures, each with its key and the clock of its last use.
struct PicCache {
    u32 vtable;
    u32 pics[256];      // +4
    s32 clock;          // +404h
    s32 used[256];      // +408h
    PicKey keys[256];   // +808h
};

// 004442b0: returns a new copy (0042a1c0) of the picture with key set/kind/number, from the cache
// when it holds it (marking it used), else loads it from "<data>Clipart\<name>" (0042a110,
// 0042ab10; 0 when it has no size) and keeps a copy in a free slot or, unless `keep` is set, in
// place of the least recently used one.
static u32 PicCache_Get(P<PicCache> self, u8 set, u8 kind, u8 number, u8 keep) {
    StackBuf path(0x504);
    *P<u8>(path.a) = G<u8>(0x004851d0);
    mem_set(path.a + 1, 0, 0x503);
    StackBuf name(0x40);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(name.a + 1, 0, 0x3f);
    s32 i;
    for (i = 0; i < 0x100; i++) {
        if (self->pics[i] != 0 && self->keys[i].set == set && self->keys[i].kind == kind && self->keys[i].number == number) {
            self->used[i] = self->clock;
            return new_object(0x20, 0x0042a1c0, self->pics[i]);
        }
    }
    switch (set) {
    case 0x1f:
        call_import(0x00477370, name.a, 0x0047ecd0u, (u32)number);
        break;
    case 0x1e:
        call_import(0x00477370, name.a, 0x0047ecc0u, kind - 1, (u32)number);
        break;
    case 0x10: case 0x11: case 0x12: case 0x13: case 0x14:
    case 0x15: case 0x16: case 0x17: case 0x18: case 0x19:
        call_import(0x00477370, name.a, 0x0047ecb0u, (u32)(u8)(set + 0x58), kind - 1, (u32)number);
        break;
    case 0x1a: case 0x1b: case 0x1c: case 0x1d:
        call_import(0x00477370, name.a, 0x0047ecb0u, (u32)(u8)(set + 0x5a), kind - 1, (u32)number);
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        call_import(0x00477370, name.a, 0x0047ec9cu, (u32)set, kind - 1, (u32)number);
        break;
    default:
        call_import(0x00477370, name.a, 0x0047ec8cu, kind - 1, (u32)number);
        break;
    }
    call_import(0x00477370, path.a, 0x0047ec7cu, 0x004a99c8u, name.a);
    u32 pic = new_object(0x20, 0x0042a110);
    call_this(0x0042ab10, pic, path.a, 0u, 0u, 0u);
    if (*P<u32>(pic + 0x18) == 0 && *P<u32>(pic + 0x1c) == 0) {
        if (pic != 0) call_virtual(pic, 0, 1u);
        return 0;
    }
    for (i = 0; i < 0x100; i++) {
        if (self->pics[i] == 0) {
            self->keys[i].set = set;
            self->keys[i].kind = kind;
            self->keys[i].number = number;
            self->used[i] = self->clock;
            self->pics[i] = new_object(0x20, 0x0042a1c0, pic);
            return pic;
        }
    }
    if (keep != 0) return pic;
    s32 oldest = self->used[0];
    s32 slot = 0;
    for (i = 1; i < 0x100; i++) {
        if (self->used[i] < oldest) {
            slot = i;
            oldest = self->used[i];
        }
    }
    if (self->pics[slot] != 0) call_virtual(self->pics[slot], 0, 1u);
    self->pics[slot] = 0;
    self->keys[slot].set = set;
    self->keys[slot].kind = kind;
    self->keys[slot].number = number;
    self->used[slot] = self->clock;
    self->pics[slot] = new_object(0x20, 0x0042a1c0, pic);
    return pic;
}
DECOMP_THISCALL(0x004442b0, PicCache_Get);

// DECOMP_VARARGS 0x00477370: wsprintfA, declared once as varargs (the original keeps it in a register)
static const u32 wsprintfA = 0x00477370;
static const u32 CreateFileA = 0x004770b4;
static const u32 ReadFile = 0x004770bc;
static const u32 CloseHandle = 0x004770a0;

// The PostBag folder name of a card kind (0..7; kind 6 by the language at 4A97A0h), 0 for others.
static inline u32 PostBag_Folder(u32 kind) {
    u32 name = 0;
    switch (kind) {
    case 0: name = 0x0047eba4u; break;
    case 1: name = 0x0047ebc4u; break;
    case 2: name = 0x0047ebb8u; break;
    case 3: name = 0x0047ebacu; break;
    case 6:
        switch (G<u32>(0x004a97a0)) {
        case 1: name = 0x0047ec58u; break;
        case 2: name = 0x0047ec4cu; break;
        case 4: name = 0x0047ec40u; break;
        case 5: name = 0x0047ec34u; break;
        case 6: name = 0x0047ec28u; break;
        case 7: name = 0x0047ec1cu; break;
        case 8: name = 0x0047ec10u; break;
        case 9: name = 0x0047ec04u; break;
        case 0: name = 0x0047ebf8u; break;
        default: name = 0x0047ebf8u;
        }
        break;
    case 4: name = 0x0047eb90u; break;
    case 5: name = 0x0047eb9cu; break;
    case 7: name = 0x0047ed18u;
    }
    return name;
}

struct CardRec {
    char path[0x504];
    u32 next;
};

// 004446f0: lists the saved cards of a kind (and of player `number` when not 0) in the PostBag folder:
// every file of the folder's "*.crd" pattern for the current user (4AA4A8h +18h) whose first word is 66h
// gets a 508h-byte record (its path, the next record at +504h); returns the chain, newest first.
static u32 PostBag_ListCards(u32 kind, u32 number) {
    StackBuf read(4);
    StackBuf handle(4);
    StackBuf list(4);
    StackBuf header(4);
    StackBuf found(0x118);
    StackBuf pattern(0x504);
    StackBuf dir(0x504);
    *P<u8>(pattern.a) = G<u8>(0x004851d0);
    mem_set(pattern.a + 1, 0, 0x503);
    *P<u8>(dir.a) = G<u8>(0x004851d0);
    mem_set(dir.a + 1, 0, 0x503);
    *P<u32>(read.a) = 0;
    u32 user;  // read in each arm: VC5 hoists the read, the else arm's copy still counts as a use
    *P<u32>(list.a) = 0;
    if (number != 0) {
        user = *P<u32>(G<u32>(0x004aa4a8) + 0x18);
        call_import(wsprintfA, pattern.a, 0x0047ed04u, 0x004a99c8u, 0x0047e0c4u, PostBag_Folder(kind), number, user);
        call_import(wsprintfA, dir.a, 0x0047ecf8u, 0x004a99c8u, 0x0047e0c4u, PostBag_Folder(kind), number);
    } else {
        user = *P<u32>(G<u32>(0x004aa4a8) + 0x18);
        call_import(wsprintfA, pattern.a, 0x0047ece4u, 0x004a99c8u, 0x0047e0c4u, PostBag_Folder(kind), user);
        call_import(wsprintfA, dir.a, 0x0047ecdcu, 0x004a99c8u, 0x0047e0c4u, PostBag_Folder(kind));
    }
    *P<u32>(handle.a) = rt_call(0x00467a20, pattern.a, found.a);
    if (*P<u32>(handle.a) != 0xffffffff) {
        do {
            if (*P<u8>(found.a + 0x14) != '.') {
                P<CardRec> rec = rt_call(0x00465ce0, 0x508u);
                rec->path[0] = 0;
                rec->next = 0;
                call_import(wsprintfA, P<char>(rec->path), 0x0047e8a0u, dir.a, found.a + 0x14);
                u32 h = call_import(CreateFileA, P<char>(rec->path), 0x80000000u, 1u, 0u, 3u, 0x8000000u, 0u);
                if (h == 0xffffffff || call_import(ReadFile, h, header.a, 2u, read.a, 0u) == 0) *P<u32>(header.a) = 0;
                if (*P<u32>(read.a) != 2) *P<u32>(header.a) = 0;
                call_import(CloseHandle, h);
                if (*P<s16>(header.a) == 0x66) {
                    rec->next = *P<u32>(list.a);
                    *P<u32>(list.a) = rec;
                } else {
                    rt_call(0x00465cd0, rec);
                }
            }
        } while (rt_call(0x00467b50, *P<u32>(handle.a), found.a) == 0);
        rt_call(0x00467c70, *P<u32>(handle.a));
    }
    return *P<u32>(list.a);
}
DECOMP_STDCALL(0x004446f0, PostBag_ListCards);

// 00444c70: makes a 39Ch-byte object (constructor 00442850) and has it open `name` (00442b50);
// the object when that works, otherwise it is deleted (virtual destructor, slot 0) and 0 returned.
static u32 Record39c_Open(u32 name) {
    u32 obj = new_object(0x39c, 0x00442850);
    if (call_this<bool>(0x00442b50, obj, name)) return obj;
    if (obj != 0) call_virtual(obj, 0, 1u);
    return 0;
}
DECOMP_STDCALL(0x00444c70, Record39c_Open);

// 00444d00: builds the post bag file name for a kind 0..7 (and the number, when given),
// asks 00442a70 to read it, then counts and frees the entries 004446f0 lists for kind 2,
// stores the count at +0B10h and, for kind 0, hands the reader to 00401850. Returns whether
// the file could be read.
static bool PostBag_Load(P<u8> self, P<u8> reader, u32 kind, u32 number) {
    StackBuf name(1284);
    u32 folder;
    if (number != 0) {
        folder = 0;
        switch (kind) {
        case 0: folder = 0x0047eba4; break;
        case 1: folder = 0x0047ebc4; break;
        case 2: folder = 0x0047ebb8; break;
        case 3: folder = 0x0047ebac; break;
        case 6:
            switch (G<u32>(0x004a97a0)) {
            case 0: folder = 0x0047ebf8; break;
            case 1: folder = 0x0047ec58; break;
            case 2: folder = 0x0047ec4c; break;
            case 4: folder = 0x0047ec40; break;
            case 5: folder = 0x0047ec34; break;
            case 6: folder = 0x0047ec28; break;
            case 7: folder = 0x0047ec1c; break;
            case 8: folder = 0x0047ec10; break;
            case 9: folder = 0x0047ec04; break;
            default: folder = 0x0047ebf8;
            }
            break;
        case 4: folder = 0x0047eb90; break;
        case 5: folder = 0x0047eb9c; break;
        case 7: folder = 0x0047ed18;
        }
        call_import(0x00477370, name.a, 0x0047ed20u, 0x004a99c8u, 0x0047e0c4u, folder, number);
    } else {
        folder = 0;
        switch (kind) {
        case 0: folder = 0x0047eba4; break;
        case 1: folder = 0x0047ebc4; break;
        case 2: folder = 0x0047ebb8; break;
        case 3: folder = 0x0047ebac; break;
        case 6:
            switch (G<u32>(0x004a97a0)) {
            case 0: folder = 0x0047ebf8; break;
            case 1: folder = 0x0047ec58; break;
            case 2: folder = 0x0047ec4c; break;
            case 4: folder = 0x0047ec40; break;
            case 5: folder = 0x0047ec34; break;
            case 6: folder = 0x0047ec28; break;
            case 7: folder = 0x0047ec1c; break;
            case 8: folder = 0x0047ec10; break;
            case 9: folder = 0x0047ec04; break;
            default: folder = 0x0047ebf8;
            }
            break;
        case 4: folder = 0x0047eb90; break;
        case 5: folder = 0x0047eb9c; break;
        case 7: folder = 0x0047ed18;
        }
        call_import(0x00477370, name.a, 0x0047e3d0u, 0x004a99c8u, 0x0047e0c4u, folder);
    }
    if (call_this<bool>(0x00442a70, reader, name.a)) {
        s16 count = 0;
        P<u8> node = call_this(0x004446f0, self, 2u, 0u);
        while (node.a != 0) {
            P<u8> cur = node;
            node = *P<u32>(cur + 0x504);
            count++;
            rt_call(0x00465cd0, cur);
        }
        *P<s16>(self + 0xb10) = count;
        if (kind == 0) call_this(0x00401850, G<u32>(0x004fd3b4), reader);
        return true;
    }
    return false;
}
DECOMP_THISCALL(0x00444d00, PostBag_Load);

// 00444fb0: deletes a file, and when that worked recounts (and frees) the kind 2 list.
static void Obj_DeleteFileRecount(P<u8> self, u32 name) {
    if (call_import(0x004770b8, name)) {
        s16 n = 0;
        P<u8> p = call_this(0x004446f0, self, 2u, 0u);
        while (p.a != 0) {
            P<u8> cur = p;
            p = *P<u32>(cur + 0x504);
            n++;
            rt_call(0x00465cd0, cur);
        }
        *P<s16>(self + 0xb10) = n;
    }
}
DECOMP_THISCALL(0x00444fb0, Obj_DeleteFileRecount);

// 00445000: deletes the post bag file "<dir>PostBag<folder>%07d.crd" of the record for the
// kind 0..7 (the folder names as in 00444D00; kind 6 by the language 004A97A0); when it was
// deleted, counts and frees the entries 004446F0 lists for kind 2 and stores the count at +0B10h.
static void PostBag_Delete(P<u8> self, P<u8> record, u32 kind) {
    StackBuf name(1284);
    u32 folder = 0;
    switch (kind) {
    case 0: folder = 0x0047eba4; break;
    case 1: folder = 0x0047ebc4; break;
    case 2: folder = 0x0047ebb8; break;
    case 3: folder = 0x0047ebac; break;
    case 6:
        switch (G<u32>(0x004a97a0)) {
        case 0: folder = 0x0047ebf8; break;
        case 1: folder = 0x0047ec58; break;
        case 2: folder = 0x0047ec4c; break;
        case 4: folder = 0x0047ec40; break;
        case 5: folder = 0x0047ec34; break;
        case 6: folder = 0x0047ec28; break;
        case 7: folder = 0x0047ec1c; break;
        case 8: folder = 0x0047ec10; break;
        case 9: folder = 0x0047ec04; break;
        default: folder = 0x0047ebf8;
        }
        break;
    case 4: folder = 0x0047eb90; break;
    case 5: folder = 0x0047eb9c; break;
    case 7: folder = 0x0047ed18;
    }
    call_import(0x00477370, name.a, 0x0047ed2cu, 0x004a99c8u, 0x0047e0c4u, folder, *P<u32>(record + 0xc));
    if (call_import(0x004770b8, name.a)) {
        s16 n = 0;
        u32 e = call_this(0x004446f0, self, 2u, 0u);
        while (e != 0) {
            u32 old = e;
            e = *P<u32>(e + 0x504);
            n++;
            rt_call(0x00465cd0, old);
        }
        *P<s16>(self + 0xb10) = n;
    }
}
DECOMP_THISCALL(0x00445000, PostBag_Delete);

// 00445170: frees every entry of the list 004446f0 builds for kind 2 (each entry
// links to the next at +504h) and returns how many there were.
static s16 FreeKind2List(P<u8> self) {
    s16 n = 0;
    P<u8> p = call_this(0x004446f0, self, 2u, 0u);
    while (p.a != 0) {
        P<u8> cur = p;
        p = *P<u32>(cur + 0x504);
        n++;
        rt_call(0x00465cd0, cur);
    }
    return n;
}
DECOMP_THISCALL(0x00445170, FreeKind2List);

// 004451a0: deletes both files of a post bag card: "<dir>PostBag<folder>\<number>.att" and
// ".dat", the folder named by the kind 0..7 (kind 6: by the language 004A97A0).
static inline u32 PostBag_FolderName(u32 kind) {
    u32 folder = 0;
    switch (kind) {
    case 0: folder = 0x0047eba4; break;
    case 1: folder = 0x0047ebc4; break;
    case 2: folder = 0x0047ebb8; break;
    case 3: folder = 0x0047ebac; break;
    case 6:
        switch (G<u32>(0x004a97a0)) {
        case 0: folder = 0x0047ebf8; break;
        case 1: folder = 0x0047ec58; break;
        case 2: folder = 0x0047ec4c; break;
        case 4: folder = 0x0047ec40; break;
        case 5: folder = 0x0047ec34; break;
        case 6: folder = 0x0047ec28; break;
        case 7: folder = 0x0047ec1c; break;
        case 8: folder = 0x0047ec10; break;
        case 9: folder = 0x0047ec04; break;
        default: folder = 0x0047ebf8;
        }
        break;
    case 4: folder = 0x0047eb90; break;
    case 5: folder = 0x0047eb9c; break;
    case 7: folder = 0x0047ed18;
    }
    return folder;
}
static void PostBag_DeleteCard(u32 kind, u16 number) {
    StackBuf name(0x504);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(name.a + 1, 0, 0x503);
    call_import(0x00477370, name.a, 0x0047ed4cu, 0x004a99c8u, 0x0047e0c4u, PostBag_FolderName(kind), number & 0xffff);
    call_import(0x004770b8, name.a);
    call_import(0x00477370, name.a, 0x0047ed3cu, 0x004a99c8u, 0x0047e0c4u, PostBag_FolderName(kind), number & 0xffff);
    call_import(0x004770b8, name.a);
}
DECOMP_STDCALL(0x004451a0, PostBag_DeleteCard);

// 00445400: builds the file name "<dir><PostBag><folder>%08d.att" into the buffer; the folder
// name depends on the kind 0..7 (kind 6 depends on the language at 004A97A0).
static void PostBag_AttName(u16 number, u32 kind, u32 buffer) {
    u32 folder = 0;
    switch (kind) {
    case 0: folder = 0x0047eba4; break;
    case 1: folder = 0x0047ebc4; break;
    case 2: folder = 0x0047ebb8; break;
    case 3: folder = 0x0047ebac; break;
    case 6:
        switch (G<u32>(0x004a97a0)) {
        case 0: folder = 0x0047ebf8; break;
        case 1: folder = 0x0047ec58; break;
        case 2: folder = 0x0047ec4c; break;
        case 4: folder = 0x0047ec40; break;
        case 5: folder = 0x0047ec34; break;
        case 6: folder = 0x0047ec28; break;
        case 7: folder = 0x0047ec1c; break;
        case 8: folder = 0x0047ec10; break;
        case 9: folder = 0x0047ec04; break;
        default: folder = 0x0047ebf8;
        }
        break;
    case 4: folder = 0x0047eb90; break;
    case 5: folder = 0x0047eb9c; break;
    case 7: folder = 0x0047ed18;
    }
    call_import(0x00477370, buffer, 0x0047ed4cu, 0x004a99c8u, 0x0047e0c4u, folder, number & 0xffff);
}
DECOMP_STDCALL(0x00445400, PostBag_AttName);

// 00445510: builds the file name "<dir><PostBag><folder>%08d.dat" into the buffer; the folder
// name depends on the kind 0..7 (kind 6 depends on the language at 004A97A0).
static void PostBag_DatName(u16 number, u32 kind, u32 buffer) {
    u32 folder = 0;
    switch (kind) {
    case 0: folder = 0x0047eba4; break;
    case 1: folder = 0x0047ebc4; break;
    case 2: folder = 0x0047ebb8; break;
    case 3: folder = 0x0047ebac; break;
    case 6:
        switch (G<u32>(0x004a97a0)) {
        case 0: folder = 0x0047ebf8; break;
        case 1: folder = 0x0047ec58; break;
        case 2: folder = 0x0047ec4c; break;
        case 4: folder = 0x0047ec40; break;
        case 5: folder = 0x0047ec34; break;
        case 6: folder = 0x0047ec28; break;
        case 7: folder = 0x0047ec1c; break;
        case 8: folder = 0x0047ec10; break;
        case 9: folder = 0x0047ec04; break;
        default: folder = 0x0047ebf8;
        }
        break;
    case 4: folder = 0x0047eb90; break;
    case 5: folder = 0x0047eb9c; break;
    case 7: folder = 0x0047ed18;
    }
    call_import(0x00477370, buffer, 0x0047ed3cu, 0x004a99c8u, 0x0047e0c4u, folder, number & 0xffff);
}
DECOMP_STDCALL(0x00445510, PostBag_DatName);

// 00445620: builds "<dir><PostBag><language folder>..." into `out`: copies a short name
// (0047EB4C, or 0047ED68 when `flag` is 0), picks the language folder by 004A97A0 and
// formats it all with the format 0047ED5C and `number`.
static void PostBag_MailName(u32 number, s8 flag, u32 out) {
    StackBuf name(8);
    if (flag != 0) str_copy(name.a, 0x0047eb4cu);
    else str_copy(name.a, 0x0047ed68u);
    u32 folder;
    switch (G<u32>(0x004a97a0)) {
    case 0: folder = 0x0047ebf8; break;
    case 1: folder = 0x0047ec58; break;
    case 2: folder = 0x0047ec4c; break;
    case 4: folder = 0x0047ec40; break;
    case 5: folder = 0x0047ec34; break;
    case 6: folder = 0x0047ec28; break;
    case 7: folder = 0x0047ec1c; break;
    case 8: folder = 0x0047ec10; break;
    case 9: folder = 0x0047ec04; break;
    default: folder = 0x0047ebf8;
    }
    call_import(0x00477370, out, 0x0047ed5cu, 0x004a99c8u, 0x0047e0c4u, folder, number, name.a);
}
DECOMP_STDCALL(0x00445620, PostBag_MailName);

// 00445700: builds the clip-art file name of picture `id` (bank id >> 3, frame (id & 7) + 1)
// and number `number` into `out` as "<data>Clipart\<name>", creating the Clipart folder if
// it is missing (GetFileAttributesA, CreateDirectoryA).
static void Clipart_FileName(u8 id, u8 number, P<u8> out) {
    StackBuf name(0x40);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(name.a + 1, 0, 0x3f);
    StackBuf dir(0x104);
    u8 bank = id >> 3;
    u8 frame = (id & 7) + 1;
    switch (bank) {
    case 0x1f:
        call_import(0x00477370, name.a, 0x0047ecd0u, (u32)number);
        break;
    case 0x1e:
        call_import(0x00477370, name.a, 0x0047ecc0u, frame - 1, (u32)number);
        break;
    case 0x10: case 0x11: case 0x12: case 0x13: case 0x14:
    case 0x15: case 0x16: case 0x17: case 0x18: case 0x19:
        call_import(0x00477370, name.a, 0x0047ecb0u, (u32)(u8)(bank + 0x58), frame - 1, (u32)number);
        break;
    case 0x1a: case 0x1b: case 0x1c: case 0x1d:
        call_import(0x00477370, name.a, 0x0047ecb0u, (u32)(u8)(bank + 0x5a), frame - 1, (u32)number);
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        call_import(0x00477370, name.a, 0x0047ec9cu, (u32)bank, frame - 1, (u32)number);
        break;
    default:
        call_import(0x00477370, name.a, 0x0047ec8cu, frame - 1, (u32)number);
        break;
    }
    call_import(0x00477370, dir.a, 0x0047ed70u, 0x004a99c8u);
    if (call_import(0x0047709c, dir.a) == 0xffffffff) call_import(0x004770dc, dir.a, 0u);
    call_import(0x00477370, out, 0x0047ec7cu, 0x004a99c8u, name.a);
}
DECOMP_STDCALL(0x00445700, Clipart_FileName);

// 00445910: packs a 5-bit value and a 1-based 3-bit value into one byte.
// DECOMP_SYMBOLS 3: STAND-IN, register choices of 00445910 with the picture class 00477D28 declared once with both constructors (3-7 of 0-10 match)
// DECOMP_SYMBOLS 2: STAND-IN, register choices of 00445910 in this file
static u8 PackHiLo(u8 hi, u8 lo) {
    u8 a = lo - 1;
    u8 b = hi << 3;
    a |= b;
    return a;
}
DECOMP_STDCALL(0x00445910, PackHiLo);


// 00445930: builds the file name "<dir><PostBag><folder>%07d.crd" into the buffer; the folder
// name depends on the kind 0..7 (kind 6 depends on the language at 004A97A0).
static void PostBag_CrdName(u32 number, u32 kind, u32 buffer) {
    u32 folder = 0;
    switch (kind) {
    case 0: folder = 0x0047eba4; break;
    case 1: folder = 0x0047ebc4; break;
    case 2: folder = 0x0047ebb8; break;
    case 3: folder = 0x0047ebac; break;
    case 6:
        switch (G<u32>(0x004a97a0)) {
        case 0: folder = 0x0047ebf8; break;
        case 1: folder = 0x0047ec58; break;
        case 2: folder = 0x0047ec4c; break;
        case 4: folder = 0x0047ec40; break;
        case 5: folder = 0x0047ec34; break;
        case 6: folder = 0x0047ec28; break;
        case 7: folder = 0x0047ec1c; break;
        case 8: folder = 0x0047ec10; break;
        case 9: folder = 0x0047ec04; break;
        default: folder = 0x0047ebf8;
        }
        break;
    case 4: folder = 0x0047eb90; break;
    case 5: folder = 0x0047eb9c; break;
    case 7: folder = 0x0047ed18;
    }
    call_import(0x00477370, buffer, 0x0047ed2cu, 0x004a99c8u, 0x0047e0c4u, folder, number);
}
DECOMP_STDCALL(0x00445930, PostBag_CrdName);

// 00445a40: reads 400h bytes of the saved bag file "<dir>\PostBag\<kind name>_<id:08d>.dat" into
// the buffer: the kind (0 to 7) picks the name text, kind 6 by the language at 004A97A0.
static void Bag_Load(u16 id, u32 kind, u32 buf) {
    StackBuf path(0x504);
    StackBuf got(4);
    *P<u8>(path.a) = G<u8>(0x004851d0);
    *P<u32>(got.a) = 0;
    mem_set(path.a + 1, 0, 0x503);
    u32 name = 0;
    switch (kind) {
    case 0:
        name = 0x0047eba4;
        break;
    case 1:
        name = 0x0047ebc4;
        break;
    case 2:
        name = 0x0047ebb8;
        break;
    case 3:
        name = 0x0047ebac;
        break;
    case 6:
        switch (G<u32>(0x004a97a0)) {
        case 1:
            name = 0x0047ec58;
            break;
        case 2:
            name = 0x0047ec4c;
            break;
        case 4:
            name = 0x0047ec40;
            break;
        case 5:
            name = 0x0047ec34;
            break;
        case 6:
            name = 0x0047ec28;
            break;
        case 7:
            name = 0x0047ec1c;
            break;
        case 8:
            name = 0x0047ec10;
            break;
        case 9:
            name = 0x0047ec04;
            break;
        case 0:
            name = 0x0047ebf8;
            break;
        case 3:
            name = 0x0047ebf8;
            break;
        default:
            name = 0x0047ebf8;
        }
        break;
    case 4:
        name = 0x0047eb90;
        break;
    case 5:
        name = 0x0047eb9c;
        break;
    case 7:
        name = 0x0047ed18;
    }
    call_import(0x00477370, path.a, 0x0047ed3cu, 0x004a99c8u, 0x0047e0c4u, name, id & 0xffff);
    u32 h = call_import(0x004770b4, path.a, 0x80000000u, 1u, 0u, 3u, 0x8000000u, 0u);
    if (h != 0xffffffff) {
        if (call_import(0x004770bc, h, buf, 0x400u, got.a, 0u) != 0) call_import(0x004770a0, h);
        else call_import(0x004770a0, h);
    }
}
DECOMP_STDCALL(0x00445a40, Bag_Load);
static const u32 CopyFileA = 0x004770e0;
static const u32 WriteFile = 0x004770a4;

// 00445bd0: adds the file `path` as attachment number NextAttId ([POSTCARD] in the ini 4A9EECh, 1 after 7FFCh)
// to post bag folder `kind` (0..7; 6 by the language at 4A97A0h): writes the path into "<dir><PostBag><folder>
// %08d.dat" and copies the file to the matching .att. Returns the number, or 0 when the .dat can't be written.
static u16 PostBag_AddAttachment(u32 /*self*/, u32 kind, u32 path) {
    StackBuf written(4);
    StackBuf name(0x504);
    StackBuf text(0x400);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(name.a + 1, 0, 0x503);
    *P<u8>(text.a) = G<u8>(0x004851d0);
    mem_set(text.a + 1, 0, 0x3ff);
    str_copy(text.a, path);
    *P<u32>(written.a) = 0;
    u16 number = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047ed7cu, 0x0047ed88u, 1u);
    if (number > 0x7ffc) number = 1;
    u32 id = number;
    call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047ed7cu, 0x0047ed88u, number + 1);
    u16 result = number;
    u32 folder = 0;
    switch (kind) {
    case 0: folder = 0x0047eba4; break;
    case 1: folder = 0x0047ebc4; break;
    case 2: folder = 0x0047ebb8; break;
    case 3: folder = 0x0047ebac; break;
    case 6:
        switch (G<u32>(0x004a97a0)) {
        case 0: folder = 0x0047ebf8; break;
        case 1: folder = 0x0047ec58; break;
        case 2: folder = 0x0047ec4c; break;
        case 4: folder = 0x0047ec40; break;
        case 5: folder = 0x0047ec34; break;
        case 6: folder = 0x0047ec28; break;
        case 7: folder = 0x0047ec1c; break;
        case 8: folder = 0x0047ec10; break;
        case 9: folder = 0x0047ec04; break;
        default: folder = 0x0047ebf8;
        }
        break;
    case 4: folder = 0x0047eb90; break;
    case 5: folder = 0x0047eb9c; break;
    case 7: folder = 0x0047ed18;
    }
    call_import(wsprintfA, name.a, 0x0047ed3cu, 0x004a99c8u, 0x0047e0c4u, folder, id);
    u32 file = call_import(CreateFileA, name.a, 0x40000000u, 1u, 0u, 4u, 0x8000000u, 0u);
    if (file != 0xffffffff) {
        if (!call_import(WriteFile, file, text.a, 0x400u, written.a, 0u)) {
            call_import(CloseHandle, file);
            return 0;
        }
        call_import(CloseHandle, file);
        folder = 0;
        switch (kind) {
        case 0: folder = 0x0047eba4; break;
        case 1: folder = 0x0047ebc4; break;
        case 2: folder = 0x0047ebb8; break;
        case 3: folder = 0x0047ebac; break;
        case 6:
            switch (G<u32>(0x004a97a0)) {
            case 0: folder = 0x0047ebf8; break;
            case 1: folder = 0x0047ec58; break;
            case 2: folder = 0x0047ec4c; break;
            case 4: folder = 0x0047ec40; break;
            case 5: folder = 0x0047ec34; break;
            case 6: folder = 0x0047ec28; break;
            case 7: folder = 0x0047ec1c; break;
            case 8: folder = 0x0047ec10; break;
            case 9: folder = 0x0047ec04; break;
            default: folder = 0x0047ebf8;
            }
            break;
        case 4: folder = 0x0047eb90; break;
        case 5: folder = 0x0047eb9c; break;
        case 7: folder = 0x0047ed18;
        }
        call_import(wsprintfA, name.a, 0x0047ed4cu, 0x004a99c8u, 0x0047e0c4u, folder, id);
        call_import(CopyFileA, path, name.a, 0u);
    } else {
        result = 0;
    }
    return result;
}
DECOMP_THISCALL(0x00445bd0, PostBag_AddAttachment);

// 00445f20: next attachment id from the POSTCARD / NextAttId setting (1..7FFD, wraps to 1); stores id + 1 back.
static u16 NextAttachmentId() {
    u16 id = (u16)call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047ed7cu, 0x0047ed88u, 1u);
    if (id > 0x7ffc) id = 1;
    call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047ed7cu, 0x0047ed88u, (u32)id + 1);
    return id;
}
DECOMP_CDECL(0x00445f20, NextAttachmentId);
