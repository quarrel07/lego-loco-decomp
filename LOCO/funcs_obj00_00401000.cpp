// obj00_00401000: object 0 of the game code, functions 00401000..00401df0; where it starts: proven (config/files.tsv)
#include "decomp/decomp.h"

// DROPPED (STAND-IN): a function the original's linker dropped stood before 00401000.
// Evidence: the import names lie in the exe in the order LINK met them, and USER32's begin IsRectEmpty,
// IntersectRect, SetRect, before LoadImageA (00401000's); no code before 00401000 is left. INFERRED: what it did.
#ifndef __clang__  // context only (VC5): dropped by the linker, only the names it lists count
bool Dropped_00401000(u32 out, u32 a, u32 b, s32 w, s32 h) {
    call_import(0x00477384, b, 0u, 0u, w, h);
    call_import(0x0047726c, out, a, b);
    return call_import(0x00477268, out) != 0;
}
#endif

// 00401000: loads a bitmap file into a new offscreen surface (system memory when the mode is not 1,
// else video memory first, falling back to system memory), then blits the picture in.
static u32 Surface_FromFile(u32 path, u32 unused, s32 w, s32 h, u8 mode) {
    u32 surf = 0;
    StackBuf bmp(0x18);
    StackBuf desc(0x7c);
    u32 img;
    if (call_import(0x0047709c, path) != 0xffffffff) img = call_import(0x00477380, *P<u32>(G<u32>(0x004aa4a0) + 0xc), path, 0u, w, h, 0x10u);
    else img = 0;
    if (img == 0) return 0;
    call_import(0x0047704c, img, 0x18u, bmp.a);
    mem_set(desc.a, 0, 0x7c);
    *P<u32>(desc.a) = 0x7c;
    if (w == 0) {
        *P<u32>(desc.a + 12) = *P<u32>(bmp.a + 4);
        *P<u32>(desc.a + 8) = *P<u32>(bmp.a + 8);
    } else {
        *P<u32>(desc.a + 12) = w;
        *P<u32>(desc.a + 8) = h;
    }
    *P<u32>(desc.a + 4) = 7;
    *P<u32>(desc.a + 0x68) = ((mode != 1) ? 0xffffc800u : 0u) + 0x4040;
    u32 r = call_iface(G<u32>(0x00485440), 0x18, desc.a, PARAM_ADDR(surf, 0), 0u);
    if (r != 0 && mode == 1) {
        rt_call(0x0045bbc0, (s32)r);
        *P<u32>(desc.a + 0x68) = 0x4040;
        r = call_iface(G<u32>(0x00485440), 0x18, desc.a, PARAM_ADDR(surf, 0), 0u);
        if (r != 0) {
            call_import(0x00477090, 0x0047e070u);
            return 0;
        }
    }
    rt_call(0x0045ba50, surf, desc.a);
    rt_call(0x00401170, surf, img, 0u, 0u, 0u, 0u);
    call_import(0x00477048, img);
    return surf;
}
DECOMP_CDECL(0x00401000, Surface_FromFile);

// 00401170: draws part of the bitmap `bmp` onto the surface object `surf` (COM-style: slot 6Ch
// first, 58h with a 7Ch-byte description whose flags are 6, 44h to get a device context, 68h to
// release it): stretches the (sx, sy, w, h) part of the bitmap into the surface's whole
// size (a zero w or h means the bitmap's own). Returns the result of 44h, or 80004005h
// (E_FAIL) when either argument is missing.
static s32 Bitmap_DrawToSurface(u32 surf, u32 bmp, s32 sx, s32 sy, s32 w, s32 h) {
    if (bmp != 0 && surf != 0) {
        StackBuf dc(4);
        StackBuf info(0x18);
        StackBuf desc(0x7c);
        call_iface(surf, 0x6c);
        u32 mem = call_import(0x0047705c, 0u);
        if (mem == 0) call_import(0x00477090, 0x0047e094u);
        call_import(0x0047703c, mem, bmp);
        call_import(0x0047704c, bmp, 0x18u, info.a);
        if (w == 0) w = *P<s32>(info.a + 4);
        if (h == 0) h = *P<s32>(info.a + 8);
        *P<u32>(desc.a) = 0x7c;
        *P<u32>(desc.a + 4) = 6;
        call_iface(surf, 0x58, desc.a);
        s32 result = call_iface(surf, 0x44, dc.a);
        if (result == 0) {
            call_import(0x00477054, *P<u32>(dc.a), 0u, 0u, *P<s32>(desc.a + 0xc), *P<s32>(desc.a + 8), mem, (s32)(s16)sx, (s32)(s16)sy, w, h, 0xcc0020u);
            call_iface(surf, 0x68, *P<u32>(dc.a));
        }
        call_import(0x00477050, mem);
        return result;
    }
    return 0x80004005;
}
DECOMP_CDECL(0x00401170, Bitmap_DrawToSurface);
static const u32 IntersectRect = 0x0047726c;

static const u32 OffsetRect = 0x00477374;

static const u32 IsRectEmpty = 0x00477268;

// 0042c590 Image_ClipCopyRects2: compiled in another source file.

static const u32 ClientToScreen = 0x00477378;
static const u32 GetWindowRect = 0x0047737c;

// The primary surface's Blt (method 14h) from the back buffer, and Restore
// (method 6Ch), written out where they are used as the original's are.
#define SCREEN_BLT(flags) \
    rt_call(*P<u32>(*P<u32>(G<u32>(0x004fd3c0)) + 0x14), G<u32>(0x004fd3c0), rs, G<u32>(0x004fd3c4), r0, (u32)(flags), 0u)
#define SCREEN_RESTORE() rt_call(*P<u32>(*P<u32>(G<u32>(0x004fd3c0)) + 0x6c), G<u32>(0x004fd3c0))

// Rect g_004aad14_Rect;
// 00401280: shows a rectangle of the back buffer (004FD3C4) on the screen
// (the primary surface 004FD3C0): the rectangle (optionally moved back by
// *offset) is placed at the window's client origin, clipped to the window,
// and copied with Blt (flags 1000000h, or first 200h when `quick` is set,
// retrying with 1000000h if that fails). A lost surface is restored (method
// 6Ch) and the copy repeated, after which the whole screen (004AAD14) is marked
// for redraw. Errors go to 0045bbc0. EAX is left as the original leaves it.
static void Screen_ShowRect(u32 rect, u32 hwnd, u32 offset, u8 quick) {
    const u32 DDERR_SURFACELOST = 0x887601c2;
    StackBuf buf(0x48);
    u32 pt = buf.a, rs = buf.a + 8, r0 = buf.a + 0x18, wr = buf.a + 0x28, isect = buf.a + 0x38;
    *P<Rect>(r0) = *P<Rect>(rect);
    if (call_import(IsRectEmpty, rect)) return;
    *P<Rect>(rs) = *P<Rect>(rect);
    if (offset) call_import(OffsetRect, rs, 0u - *P<u32>(offset), 0u - *P<u32>(offset + 4));
    *P<u32>(pt) = 0;
    *P<u32>(pt + 4) = 0;
    call_import(ClientToScreen, hwnd, pt);
    call_import(OffsetRect, rs, *P<u32>(pt), *P<u32>(pt + 4));
    call_import(GetWindowRect, hwnd, wr);
    if (!call_import(IntersectRect, isect, rs, wr)) return;
    u32 hr;
    if (!quick) {
        hr = SCREEN_BLT(0x1000000);
        if (hr == DDERR_SURFACELOST) {
            hr = SCREEN_RESTORE();
            if (!hr) {
                hr = SCREEN_BLT(0x1000000);
                call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
            }
        }
    } else {
        hr = SCREEN_BLT(0x200);
        if (hr == DDERR_SURFACELOST) {
            hr = SCREEN_RESTORE();
            if (!hr) {
                hr = SCREEN_BLT(0x1000000);
                call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
            }
        } else if (hr) {
            hr = SCREEN_BLT(0x1000000);
            if (hr == DDERR_SURFACELOST) {
                hr = SCREEN_RESTORE();
                if (!hr) {
                    hr = SCREEN_BLT(0x1000000);
                    call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
                }
            }
        }
    }
    if (hr) rt_call(0x0045bbc0, hr);
}
DECOMP_CDECL(0x00401280, Screen_ShowRect);

// 004014e0: asks the object (virtual slot 58h) to fill in a 7Ch-byte record, and copies two 16-bit values out of it (at +0Ch and +08h) into the two outputs.
static void Obj_QueryTwoShorts(P<u32> obj, P<u16> out_a, P<u16> out_b) {
    StackBuf rec(0x7c);
    P<u32> d(rec.a);
    for (int i = 0; i < 31; i++) d[i] = 0;
    d[0] = 0x7c;
    if (obj != 0) {
        rt_call(*P<u32>(*obj + 0x58), obj, rec.a);
        *out_a = *P<u16>(rec.a + 0x0c);
        *out_b = *P<u16>(rec.a + 0x08);
    }
}
DECOMP_CDECL(0x004014e0, Obj_QueryTwoShorts);

// 00401540: halves the brightness of a rectangle of the back surface
// (004FD3C4): each 16-bit pixel becomes (pixel >> 1) & 00485280 (the mask that
// keeps the color channels apart). The surface is locked on the first call
// (its description at 004FD19C, 7Ch bytes; locked flag 004FD218) and unlocked
// at the end. Returns true (AL = 1). The original leaves the rest of EAX from
// its last value, which is 0 unless Lock or Unlock failed; here it is 0.
static bool Screen_DarkenRect(Rect r) {
    if (G<u8>(0x004fd218) == 0) {
        memset(P<u8>(0x004fd19cu).n(), 0, 0x7c);
        G<u32>(0x004fd19c) = 0x7c;
        u32 surf = G<u32>(0x004fd3c4);
        if (rt_call(*P<u32>(*P<u32>(surf) + 0x64), surf, 0u, 0x004fd19cu, 0u, 0u) == 0) G<u8>(0x004fd218) = 1;
    }
    u16 pitch = (u16)(G<s32>(0x004fd1ac) >> 1);
    P<u16> p(G<u32>(0x004fd1c0) + (r.top * pitch + r.left) * 2);
    u16 width = (u16)(r.right - r.left);
    u16 rows = (u16)(r.bottom - r.top);
    for (s32 i = 0; i < rows; i++) {
        for (s32 n = 0; n < width; n++, p++) *p = (u16)((*p >> 1) & G<u16>(0x00485280));
        p += pitch - width;
    }
    if (G<u8>(0x004fd218)) {
        u32 surf = G<u32>(0x004fd3c4);
        if (rt_call(*P<u32>(*P<u32>(surf) + 0x80), surf, 0u) == 0) G<u8>(0x004fd218) = 0;
    }
    return true;
}
DECOMP_CDECL(0x00401540, Screen_DarkenRect);

// 00401620: constructor of the class with vtable 004773e8: fields set to -1 / 0, then resized to 1.
static P<u32> ListA_Ctor(P<u32> self) {
    self[0] = 0x004773e8;
    self[1] = 0xffffffffu;
    self[2] = 0;
    self[4] = 0xffffffffu;
    self[5] = 0xffffffffu;
    call_this(0x00401df0, self, 1u);
    return self;
}
DECOMP_THISCALL(0x00401620, ListA_Ctor);

// 00401650: deleting destructor of that class (bit 0 of flags: free the memory).
static P<u32> ListA_Delete(P<u32> self, u32 flags) {
    self[0] = 0x004773e8;
    call_this(0x00401c90, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00401650, ListA_Delete);

// 00401680: plain destructor, same as the step above.
static void ListA_Dtor(P<u32> self) { call_this(0x00401c90, self); }
DECOMP_THISCALL(0x00401680, ListA_Dtor);

// One 24-byte entry of the list.
struct Entry24 { u32 w[6]; };
// The entry list of 00401690 (the same object as 00401760's): entries at +8, their size in bytes at +0Ch.
struct EntryList24Ins {
    u8 _0[4];
    u32 f4;
    u32 data;
    s32 bytes;
    s32 index;
    u32 f14;
};
#ifdef __clang__
typedef P<Entry24> Entry24Ptr;
#else
typedef Entry24* Entry24Ptr;
#endif
// 00401690: inserts the 24-byte entry e at index i of the entry list (a new block 24 bytes larger).
// The entry size in a local keeps the copy a memcpy call for the front end, so its count is built
// before its destination address (a literal 0x18 or a struct assignment builds the address first).
static void EntryList24_Insert(P<EntryList24Ins> self, u32 i, u32 e) {
    self->f14 = self->f4;
    self->index = i;
    if (self->data == 0) {
        u32 fresh = rt_call(0x00465ce0, 0x18);
        self->data = fresh;
        self->bytes = 0x18;
        mem_copy(fresh, e, 0x18);
        return;
    }
    Entry24Ptr fresh = Entry24Ptr(rt_call(0x00465ce0, self->bytes + 0x18));
    u32 before = i * 0x18;
    if (before > 0u) mem_copy((u32)fresh, self->data, before);
    u32 entry_bytes = 0x18;
    mem_copy((u32)(fresh + i), e, entry_bytes);
    u32 after = (i + 1) * 0x18;
    u32 rest = self->bytes - before;
    if (rest != 0) mem_copy((u32)fresh + after, self->data + before, rest);
    rt_call(0x00465cd0, self->data);
    self->data = (u32)fresh;
    self->bytes = self->bytes + 0x18;
}
DECOMP_THISCALL(0x00401690, EntryList24_Insert);

// The 24-byte entry list of 00401760: the entries at +8, their size in bytes at +0Ch.
struct EntryList24 {
    u8 unknown[8];
    u32 data;
    s32 bytes;
};

// 00401760: removes entry i: frees the list when it is the only one, else copies the
// entries before and after it into a new block 24 bytes smaller (when i is in range;
// otherwise the new block is left unused, as in the original).
static void EntryList24_Remove(P<EntryList24> self, s32 i) {
    if (self->bytes == 0x18) {
        rt_call(0x00465cd0, self->data);
        self->bytes = 0;
        self->data = 0;
        return;
    }
    u32 fresh = rt_call(0x00465ce0, self->bytes - 0x18);
    s32 before = i * 0x18;
    if (before < self->bytes) {
        if (before > 0) mem_copy(fresh, self->data, before);
        s32 after = self->bytes - (i + 1) * 0x18;
        if (after > 0) mem_copy(fresh + before, self->data + (i + 1) * 0x18, after);
        rt_call(0x00465cd0, self->data);
        s32 left = self->bytes - 0x18;
        self->data = fresh;
        self->bytes = left;
    }
}
DECOMP_THISCALL(0x00401760, EntryList24_Remove);

// 00401810: number of 24-byte entries (byte size at +0Ch / 24).
static u32 ListA_Count(P<u32> self) { return self[3] / 0x18; }
DECOMP_THISCALL(0x00401810, ListA_Count);

// STAND-IN FUNCTION StandIn_00401820_fold: INFERRED, made up (INFERRED.md, "Functions that the linker merged"). LINK keeps one of
// several identical functions, and which one depends on the size, the number of references and the place of every
// function in the link, dropped ones included. One of a set of 12 dropped functions.
// Known: nothing but the set's result. This one: 16 bytes with 2 references to a variable, in front of 00401820.
#ifndef __clang__  // context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_00401820_fold(u32 *p) { G<u32>(0x004fd378) = G<u32>(0x004fd37c); }
#endif

// 00401820: the same, after resizing to the wanted capacity when it differs.
static u32 ListA_CountFor(P<u32> self, s32 want) {
    if ((s32)self[1] != want) call_this(0x00401df0, self, want);
    return self[3] / 0x18;
}
DECOMP_THISCALL(0x00401820, ListA_CountFor);

// A sorted list of 18h-byte name records (name[20], value): +8 the records, +0Ch their size in bytes.
struct NameRecList {
    u32 _0;
    u32 _4;
    u32 data;
    u32 bytes;
};

// Where a record named `rec` goes in the sorted list: after every smaller name and every equal one.
static inline s32 NameRecList_Find(P<NameRecList> list, u32 rec) {
    s32 i = 0;
    s32 count = list->bytes / 0x18;
    if (list->bytes == 0) return 0;
    u32 e = list->data;
    while (str_cmp(rec, e) > 0) {
        i++;
        e = list->data + i * 0x18;
        if (i >= count) return i;
    }
    if (str_cmp(rec, e) == 0) {
        e = list->data + i * 0x18;
        while (1) {
            if (i >= count) break;
            u32 cur = e;
            i++;
            e += 0x18;
            if (str_cmp(rec, cur) != 0) break;
        }
    }
    return i;
}
// 00401850: adds the name at +25h of `src` (with its value at +0Ch) to the list, after 00401df0
// for its first letter's group. Matched with the search as an inline helper taking the list (its
// own copy of self in ESI; self itself is reloaded straight into ECX for the 00401690 call).
static void NameRecList_Add(P<NameRecList> self, P<u8> src) {
    StackBuf rec(0x18);
    StackBuf upper(0x14);
    str_copy(rec.a, src + 0x25);
    *P<u32>(rec.a + 0x14) = *P<u32>(src + 0xc);
    str_copy(upper.a, src + 0x25);
    rt_call(0x00474c70, upper.a);
    s32 group;
    switch (*P<s8>(upper.a)) {
    case 'A': case 'B': case 'C': group = 0; break;
    case 'D': case 'E': case 'F': group = 1; break;
    case 'G': case 'H': case 'I': case 'J': group = 2; break;
    case 'K': case 'L': case 'M': group = 3; break;
    case 'N': case 'O': case 'P': case 'Q': group = 4; break;
    case 'R': case 'S': case 'T': group = 5; break;
    case 'U': case 'V': case 'W': group = 6; break;
    case 'X': case 'Y': case 'Z': group = 7; break;
    default: group = 8; break;
    }
    call_this(0x00401df0, self, group);
    call_this(0x00401690, self, NameRecList_Find(self, rec.a), rec.a);
}
DECOMP_THISCALL(0x00401850, NameRecList_Add);

// The list of 00401aa0 (entries of 18h bytes: a key at +14h): data at +8, size in bytes at +0Ch.
struct KeyEntry {
    u8 pad0[0x14];
    s32 key;
};
struct KeyList {
    u32 vtbl;
    u32 unknown;
    P<u8> data;
    u32 size;
};
// The item of 00401aa0: a name at +25h, a key at +0Ch.
struct NamedItem {
    u8 pad0[0xc];
    s32 key;
    u8 pad1[0x25 - 0x10];
    u8 name[1];
};

// 00401aa0: takes the item's name (upper-cased, 00474C70), sends its first letter's group (A-C 0,
// D-F 1, G-J 2, K-M 3, N-Q 4, R-T 5, U-W 6, X-Z 7, else 8) to 00401DF0, then, when the list has
// entries, looks for the entry whose key (+14h of each 18h bytes) equals the item's key and removes
// it (00401760). True if one was removed.
static bool KeyList_Remove(P<KeyList> self, P<NamedItem> item) {
    u32 group;
    s32 key;
    StackBuf name(0x18);
    str_copy(name.a, P<u8>(&item->name[0]));
    rt_call(0x00474c70, name.a);
    switch (*P<s8>(name.a)) {
    case 'A':
    case 'B':
    case 'C':
        group = 0;
        break;
    case 'D':
    case 'E':
    case 'F':
        group = 1;
        break;
    case 'G':
    case 'H':
    case 'I':
    case 'J':
        group = 2;
        break;
    case 'K':
    case 'L':
    case 'M':
        group = 3;
        break;
    case 'N':
    case 'O':
    case 'P':
    case 'Q':
        group = 4;
        break;
    case 'R':
    case 'S':
    case 'T':
        group = 5;
        break;
    case 'U':
    case 'V':
    case 'W':
        group = 6;
        break;
    case 'X':
    case 'Y':
    case 'Z':
        group = 7;
        break;
    default:
        group = 8;
    }
    call_this(0x00401df0, self, group);
    u32 size = self->size;
    if (size != 0 && self->data != 0) {
        str_copy(name.a, P<u8>(&item->name[0]));
        P<KeyEntry> entries = P<KeyEntry>(self->data);
        key = item->key;
        s32 index = 0;
        s32 count = (s32)(size / 0x18);
        while (entries[index].key != key) {
            index++;
            if (index > count) {
                index = -1;
                break;
            }
        }
        if (index != -1) {
            call_this(0x00401760, self, index);
            return true;
        }
    }
    return false;
}
DECOMP_THISCALL(0x00401aa0, KeyList_Remove);

struct EntryListA {
    u8 pad0[8];
    u32 data;  // +8: 24-byte entries, the id at +14h of each
    s32 bytes;  // +0Ch
};
// 00401c10: after resizing to `want` (00401df0), scans the 24-byte entries from index `start` on:
// looks up each entry's name (by the id at +14h) and asks the table at 4FD3B0 whether it knows
// it; returns the first hit, or 0. The step is taken before the hit test (the original's loop tail).
static u32 EntryListA_FindKnown(P<EntryListA> self, s32 start, s32 want) {
    StackBuf name(0x504);
    call_this(0x00401df0, self, want);
    if (self->data != 0) {
        s32 off = start * 0x18;  // a while loop, not a for: matches after other functions too
        while (off < self->bytes) {
            P<u32> idp = self->data + off + 0x14;
            if (idp == 0) { }  // STAND-IN: a second use of the address keeps `lea eax,[esi+ecx+14h]; mov eax,[eax]` unfolded
            call_this(0x00445930, G<u32>(0x004fd3b0), *idp, 0u, name.a);
            u32 found = call_this(0x00444c70, G<u32>(0x004fd3b0), name.a);
            off += 0x18;
            if (found != 0) return found;
        }
    }
    return 0;
}
DECOMP_THISCALL(0x00401c10, EntryListA_FindKnown);

// 00401c90: writes the pending album index record to its file "<dir>\PostBag\AlbIndex...": builds the
// name from the record number at +4 and the one of 004AA4A8 (+18h), deletes the old file, and, when
// it holds data (block +8, size +0Ch), creates the file and writes it (a failure only
// formats the system's message and frees it); on success frees the block and resets the record.
struct IndexRecord {
    u32 vtbl;
    s32 number;
    u32 data;
    u32 size;
};
static void Index_Flush(P<IndexRecord> self) {
    if (self->number != -1) {
        StackBuf msg(4);
        StackBuf written(4);
        StackBuf name(0x504);
        call_import(0x00477370, name.a, 0x0047e0b0u, 0x004a99c8u, 0x0047e0c4u, 0x0047e0ccu, *P<u32>(G<u32>(0x004aa4a8) + 0x18), self->number);
        call_import(0x004770b8, name.a);
        if (self->size != 0 && self->data != 0) {
            u32 file = call_import(0x004770b4, name.a, 0xc0000000u, 1u, 0u, 4u, 0x80u, 0u);
            if (file == 0xffffffff) {
                u32 err = call_import(0x004770b0);
                call_import(0x004770ac, 0x1100u, 0u, err, 0x400u, msg.a, 0u, 0u);
                call_import(0x004770a8, *P<u32>(msg.a));
                return;
            }
            if (call_import(0x004770a4, file, self->data, self->size, written.a, 0u) == 0) {
                u32 err = call_import(0x004770b0);
                call_import(0x004770ac, 0x1100u, 0u, err, 0x400u, msg.a, 0u, 0u);
                call_import(0x004770a8, *P<u32>(msg.a));
                return;
            }
            call_import(0x004770a0, file);
            rt_call(0x00465cd0, self->data);
            self->data = 0;
            self->number = -1;
            self->size = 0;
            return;
        }
        self->data = 0;
        self->number = -1;
    }
}
DECOMP_THISCALL(0x00401c90, Index_Flush);

// A file-backed data holder: the id (+4) of what is loaded, its bytes (+8) and their size (+0Ch).
struct FileData {
    u32 pad0;
    s32 id;
    P<u8> data;
    u32 size;
};

// 00401df0: loads the data file of `id` (wsprintf name, 0x80 attributes) into the holder, dropping
// what it had (00401c90) first; a missing or empty file leaves it empty; a failed read shows the
// system's message text and frees it.
static void FileData_Load(P<FileData> self, s32 id) {
    StackBuf msg(4);
    StackBuf got(4);
    StackBuf path(0x504);
    if (id == self->id) return;
    call_this(0x00401c90, self);
    if (id == -1) return;
    call_import(0x00477370, path.a, 0x0047e0b0u, 0x004a99c8u, 0x0047e0c4u, 0x0047e0ccu, *P<u32>(G<u32>(0x004aa4a8) + 0x18), id);
    u32 file = call_import(0x004770b4, path.a, 0xc0000000u, 1u, 0u, 4u, 0x80u, 0u);
    if (file == (u32)-1) {
        self->id = id;
        self->size = 0;
        self->data = (P<u8>)0u;
        return;
    }
    u32 size = call_import(0x004770c0, file, 0u);
    if (size == 0) {
        self->id = id;
        self->size = 0;
        self->data = (P<u8>)0u;
        call_import(0x004770a0, file);
        return;
    }
    if (size == (u32)-1) {
        self->id = id;
        self->size = 0;
        self->data = (P<u8>)0u;
        call_import(0x004770a0, file);
        return;
    }
    if (size > 0) {
        self->data = rt_call(0x00465ce0, size);
        self->size = size;
        if (call_import(0x004770bc, file, self->data, size, got.a, 0u) == 0) {
            u32 code = call_import(0x004770b0);
            call_import(0x004770ac, 0x1100u, 0u, code, 0x400u, msg.a, 0u, 0u);
            call_import(0x004770a8, *P<u32>(msg.a));
            return;
        }
    } else {
        self->data = (P<u8>)0u;
        self->size = 0;
    }
    self->id = id;
    call_import(0x004770a0, file);
}
DECOMP_THISCALL(0x00401df0, FileData_Load);
