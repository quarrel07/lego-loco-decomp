// obj55_004463c0: object 55 of the game code, functions 004463c0..00447fb0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

struct LangGame {
    u8 pad0[0x241b8];
    u32 language;   // 1 Danish, 2 Dutch, 3 English, 4 French, 5 German, 6 Italian, 7 Norwegian, 8 Spanish, 9 Swedish
};

// 004463c0: picks the game language: the [Locale] Language entry of the ini file when it
// names one, otherwise the system's default language (English when it isn't one of the nine).
static void Game_PickLanguage(P<LangGame> self) {
    StackBuf name(0x400);
    if (G<u32>(0x004a9eec) != 0) {
        call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047edf0u, 0x0047edf8u, 0x0047ee04u, name.a, 0x400u);
        rt_call(0x00474c70, name.a);
        if (str_cmp(name.a, 0x0047ede8u) == 0) { self->language = 1; return; }
        if (str_cmp(name.a, 0x0047ede0u) == 0) { self->language = 2; return; }
        if (str_cmp(name.a, 0x0047edd8u) == 0) { self->language = 3; return; }
        if (str_cmp(name.a, 0x0047edd0u) == 0) { self->language = 4; return; }
        if (str_cmp(name.a, 0x0047edc8u) == 0) { self->language = 5; return; }
        if (str_cmp(name.a, 0x0047edc0u) == 0) { self->language = 6; return; }
        if (str_cmp(name.a, 0x0047edb4u) == 0) { self->language = 7; return; }
        if (str_cmp(name.a, 0x0047edacu) == 0) { self->language = 8; return; }
        if (str_cmp(name.a, 0x0047eda4u) == 0) { self->language = 9; return; }
    }
    switch (call_import(0x004770f4) & 0x3ff) {
    case 6: self->language = 1; return;
    case 19: self->language = 2; return;
    case 12: self->language = 4; return;
    case 7: self->language = 5; return;
    case 16: self->language = 6; return;
    case 20: self->language = 7; return;
    case 3:
    case 10: self->language = 8; return;
    case 29: self->language = 9; return;
    case 9: self->language = 3; return;
    default: self->language = 3; return;
    }
}
DECOMP_THISCALL(0x004463c0, Game_PickLanguage);

// 004467e0: deletes every object in the two tables (4001h entries at +10030h, 1061h at +20034h;
// -1 counts as empty) and clears the first table's mirror entries at +2Ch.
static void Tables_DeleteAll(P<u32> self) {
    s32 n = 0x4001;
    P<u32> e = self + 0x10030 / 4;
    do {
        if (*e == 0xffffffff) *e = 0;
        P<u32> obj = *e;
        if (obj.a != 0) {
            call_virtual(obj, 0, 1u);
            *e = 0;
        }
        e[-0x4001] = 0;
        e = e + 1;
        n--;
    } while (n != 0);
    e = self + 0x20034 / 4;
    n = 0x1061;
    do {
        if (*e == 0xffffffff) *e = 0;
        P<u32> obj = *e;
        if (obj.a != 0) {
            call_virtual(obj, 0, 1u);
            *e = 0;
        }
        e = e + 1;
        n--;
    } while (n != 0);
}
DECOMP_THISCALL(0x004467e0, Tables_DeleteAll);

struct PieceTable {
    u8 _0[0x10030];
    u32 pieces[1];          // +10030: one per id, 0 = not made yet, -1 = refused
};

struct Piece {
    u8 _0[0x18];
    u8 shown;               // +18
    u8 _19[0x162 - 0x19];
    u8 fixed;               // +162
};

static inline u8 Piece_Kind(u8 kind) {
    kind = kind < 0x10 ? kind : 0;
    return kind;
}

// 00446840: makes the object for an id (thiscall, id and owner) when its slot at +10030h is
// still empty: the kind (id >> 10, 0 from 16 up) picks the class and size (operator new and the
// constructor 00424af0, 0041e570, 00436400, 0040e600 or 0044b190, by kind and whether the id is
// odd). An object that came out not fixed (+162h) of a kind other than 1 and 15 is deleted again
// and the slot set to -1 (returns false).
static bool PieceTable_Make(P<PieceTable> self, s32 id, u32 owner) {
    bool ok = true;
    if (self->pieces[id] != 0 && self->pieces[id] != 0xffffffffu) return ok;
    switch (Piece_Kind((u8)(id >> 10))) {
    case 0:
        break;
    case 2:
    case 4:
        if (id % 2 != 0) self->pieces[id] = new_object(0x168, 0x00424af0, id, owner, 1u);
        else self->pieces[id] = new_object(0x630, 0x0041e570, id, owner);
        break;
    case 12:
    case 13:
        self->pieces[id] = new_object(0x630, 0x0041e570, id, owner);
        break;
    case 7:
    case 8:
        if (id % 2 != 0) self->pieces[id] = new_object(0x168, 0x00424af0, id, owner, 1u);
        else self->pieces[id] = new_object(0x178, 0x00436400, id, owner);
        break;
    case 6:
        if (id == 0x1802) break;
        if (id < 0x1866 && id % 2 != 0) self->pieces[id] = new_object(0x168, 0x00424af0, id, owner, 1u);
        else self->pieces[id] = new_object(0x7ac, 0x0040e600, id, owner);
        break;
    case 3:
        if (id % 2 != 0) self->pieces[id] = new_object(0x168, 0x00424af0, id, owner, 1u);
        else self->pieces[id] = new_object(0x63c, 0x0044b190, id, owner);
        break;
    case 1:
        self->pieces[id] = new_object(0x168, 0x00424af0, id, owner, 0u);
        break;
    case 5:
        self->pieces[id] = new_object(0x168, 0x00424af0, id, owner, 0u);
        if (self->pieces[id] != 0) P<Piece>(self->pieces[id])->shown = 1;
        break;
    case 9:
    case 10:
    case 11:
        self->pieces[id] = new_object(0x168, 0x00424af0, id, owner, 0u);
        break;
    case 14:
        self->pieces[id] = new_object(0x168, 0x00424af0, id, owner, 0u);
        if (id > 0x3801 && self->pieces[id] != 0) P<Piece>(self->pieces[id])->shown = 1;
        break;
    default:
        self->pieces[id] = new_object(0x168, 0x00424af0, id, owner, 0u);
        break;
    }
    if (self->pieces[id] != 0 && self->pieces[id] != 0xffffffffu && P<Piece>(self->pieces[id])->fixed != 1
        && Piece_Kind((u8)(id >> 10)) != 1 && Piece_Kind((u8)(id >> 10)) != 15) {
        P<Piece> piece = self->pieces[id];
        if (piece != 0) call_virtual(piece, 0, 1u);
        self->pieces[id] = 0xffffffffu;
        ok = false;
    }
    return ok;
}
DECOMP_THISCALL(0x00446840, PieceTable_Make);

static inline bool ModeIs10() { return G<u32>(0x004851f4) == 10; }
struct PicView446 {  // a view record (12Ch bytes); +9 is set when it stays loaded
    u32 vt;
    u8 pad4[5];
    u8 keep;  // +9
};
struct PicTable446 {  // the resource manager's picture table
    u8 pad0[0xc034];
    P<PicView446> views[0x6061];  // +0C034h: one per picture id, -1 when missing
    u32 language;                   // +241B8h
};
// 00446cc0: loads the pictures first..last (last capped at 6060h): for each id the string is looked up in the
// module's resources, ids 64h..1F4h in the language's block (+241B8h) first; found ones become a 12Ch view
// (00448990), dropped again at once when +9 is clear; missing ones are marked -1. Stops when the mode at
// 004851F4 is 10. Returns whether it got to the end. The first parameter is reused as the byte offset 4*first
// (a parameter's order key sorts below self's, giving the original's [self+off] operand order).
static bool Pictures_Load(P<PicTable446> self, s32 off, s32 last) {  // off: first on entry
    StackBuf text(0x108);
    if (last >= 0x6060) last = 0x6060;
    s32 first = off;
    if (first <= last) {
        off = first * 4;
        for (; first <= last; first++, off += 4) {
            if (ModeIs10()) break;
            s32 sid;
            if (off < 400 || off > 2000) {
                sid = first;
            } else {
                switch (self->language) {
                case 0: sid = first; break;
                case 1: sid = first + 0x6cfc; break;
                case 2: sid = first + 0x652c; break;
                case 4: sid = first + 0x6338; break;
                case 5: sid = first + 0x6144; break;
                case 6: sid = first + 0x6914; break;
                case 7: sid = first + 0x6720; break;
                case 8: sid = first + 0x6ef0; break;
                case 9: sid = first + 0x6b08; break;
                default: sid = first; break;
                }
            }
            s32 n = call_import(0x0047738c, call_import(0x004770cc, 0u), sid, text.a, 0x104u);
            if (sid != first && n == 0) n = call_import(0x0047738c, call_import(0x004770cc, 0u), first, text.a, 0x104u);
            if (n != 0) {
                *P<u32>(off + (u32)self + 0xc034) = new_object(0x12c, 0x00448990, first, text.a);
                P<PicView446> v = *P<P<PicView446>>(off + (u32)self + 0xc034);
                if (v != 0u && v->keep == 0) {
                    call_virtual(v, 0, 1u);
                    *P<u32>(off + (u32)self + 0xc034) = 0xffffffffu;
                }
            } else {
                *P<u32>(off + (u32)self + 0xc034) = 0xffffffffu;
            }
        }
    }
    return first == last + 1;
}
DECOMP_THISCALL(0x00446cc0, Pictures_Load);

static const u32 GetModuleHandleA = 0x004770cc;
static const u32 LoadStringA = 0x0047738c;

// Text table: +2Ch pointers to slots (16,384, by id), +10030h the slots (the
// loaded text, 0 not loaded yet, -1 missing), +241B8h the language (1-9).
// 00467fd0 is the C runtime's errno: 1 for an id out of range, 2 when missing.

// Loads the string for `id` into its slot: ids 100-500 come from the
// language's own range first (id + an offset by language), else the plain id
// (00446840 stores it). Stops early once 004851F4 is 10.
static bool Text_Stopping() { return G<u32>(0x004851f4) == 10; }

// The same for the range starting at slot pointer p (its id = its index from
// +10030h, at most 4000h). A copy rather than a call of Text_LoadRange: the
// original sets its count before working out the range from p.
static inline s32 Text_LoadSlotRange(P<u8> self, u32 p) {
    s32 loaded = 0;
    s32 first = (s32)(p - self - 0x10030) >> 2;
    s32 last = (s32)(p - self - 0x10030) >> 2;
    if (last >= 0x4000) last = 0x4000;
    s32 id = first;
    if (id > last) return loaded;
    P<u32> slot(self.a + 0x10030 + first * 4);
    for (; id <= last; id++, slot++) {
        if (Text_Stopping()) break;
        u32 res;
        if (id >= 100 && id <= 500) {
            switch (*P<u32>(self.a + 0x241b8)) {
            case 1: res = id + 0x6cfc; break;
            case 2: res = id + 0x652c; break;
            case 4: res = id + 0x6338; break;
            case 5: res = id + 0x6144; break;
            case 6: res = id + 0x6914; break;
            case 7: res = id + 0x6720; break;
            case 8: res = id + 0x6ef0; break;
            case 9: res = id + 0x6b08; break;
            case 0: res = id; break;
            default: res = id; break;
            }
        } else
            res = id;
        StackBuf buf(0x108);
        u32 n = call_import(LoadStringA, call_import(GetModuleHandleA, 0u), res, buf.a, 0x104u);
        if (res != (u32)id && n == 0)
            n = call_import(LoadStringA, call_import(GetModuleHandleA, 0u), (u32)id, buf.a, 0x104u);
        if (n != 0) loaded += call_this<bool>(0x00446840, self, (u32)id, buf.a);
        else *slot = 0xffffffff;
    }
    return loaded;
}

// 00446ea0: the same through the slot pointer at +2Ch (0 when there is none).
static u32 Text_GetByPointer(P<u8> self, s32 id) {
    if (id < 0 || id >= 0x4000) {
        *P<u32>(rt_call(0x00467fd0)) = 1;
        return 0;
    }
    u32 p = *P<u32>(self + 0x2c + id * 4);
    if (p == 0) return 0;
    u32 text = *P<u32>(p);
    if (text == 0) {
        Text_LoadSlotRange(self, p);
        P<u32> slot(*P<u32>(self + 0x2c + id * 4));
        text = *slot;
        if (text == 0) {
            *slot = 0xffffffff;
            *P<u32>(rt_call(0x00467fd0)) = 2;
        }
    }
    if (text == 0xffffffff) {
        *P<u32>(rt_call(0x00467fd0)) = 2;
        return 0;
    }
    return text;
}
DECOMP_THISCALL(0x00446ea0, Text_GetByPointer);
static s32 Text_LoadRange(P<u8> self, s32 first, s32 last) {
    s32 loaded = 0;
    s32 id = first;
    if (id > last) return loaded;
    P<u32> slot(self.a + 0x10030 + first * 4);
    for (; id <= last; id++, slot++) {
        if (Text_Stopping()) break;
        u32 res;
        if (id >= 100 && id <= 500) {
            switch (*P<u32>(self.a + 0x241b8)) {
            case 1: res = id + 0x6cfc; break;
            case 2: res = id + 0x652c; break;
            case 4: res = id + 0x6338; break;
            case 5: res = id + 0x6144; break;
            case 6: res = id + 0x6914; break;
            case 7: res = id + 0x6720; break;
            case 8: res = id + 0x6ef0; break;
            case 9: res = id + 0x6b08; break;
            case 0: res = id; break;
            default: res = id; break;
            }
        } else
            res = id;
        StackBuf buf(0x108);
        u32 n = call_import(LoadStringA, call_import(GetModuleHandleA, 0u), res, buf.a, 0x104u);
        if (res != (u32)id && n == 0)
            n = call_import(LoadStringA, call_import(GetModuleHandleA, 0u), (u32)id, buf.a, 0x104u);
        if (n != 0) loaded += call_this<bool>(0x00446840, self, (u32)id, buf.a);
        else *slot = 0xffffffff;
    }
    return loaded;
}

// 004470b0: the text for `id` (loaded now if needed), or 0.
static u32 Text_Get(P<u8> self, s32 id) {
    if (id < 0 || id >= 0x4000) {
        *P<u32>(rt_call(0x00467fd0)) = 1;
        return 0;
    }
    P<u32> slot(self.a + 0x10030 + id * 4);
    u32 text = *slot;
    if (text == 0) {
        Text_LoadRange(self, id, id);
        text = *slot;
        if (text == 0) {
            *slot = 0xffffffff;
            *P<u32>(rt_call(0x00467fd0)) = 2;
        }
    }
    if (text == 0xffffffff) {
        *P<u32>(rt_call(0x00467fd0)) = 2;
        return 0;
    }
    return text;
}
DECOMP_THISCALL(0x004470b0, Text_Get);

// 00447290: stores in slot i (+2Ch) the address of slot j of the second table (+10030h).
static void Obj_LinkSlot(P<u8> self, s32 i, s32 j) {
    *P<u32>(self + i * 4 + 0x2c) = (u32)(self + j * 4 + 0x10030);
}
DECOMP_THISCALL(0x00447290, Obj_LinkSlot);

// 004472b0: the handle in slot i (+0C034h, i in 5000h..605Fh); loads it through 00446cc0 when
// empty. Sets the C runtime error (00467fd0) to 1 for a bad index, 2 when there is none.
static u32 Obj_GetSlot(P<u8> self, s32 i) {
    if (i < 0x5000 || i >= 0x6060) {
        *P<u32>(rt_call(0x00467fd0)) = 1;
        return 0;
    }
    u32 v = *P<u32>(self + i * 4 + 0xc034);
    if (v == 0) {
        call_this(0x00446cc0, self, (u32)i, (u32)i);
        v = *P<u32>(self + i * 4 + 0xc034);
        if (v == 0) {
            *P<u32>(self + i * 4 + 0xc034) = 0xffffffff;
            *P<u32>(rt_call(0x00467fd0)) = 2;
        }
    }
    if (v == 0xffffffff) {
        *P<u32>(rt_call(0x00467fd0)) = 2;
        return 0;
    }
    return v;
}
DECOMP_THISCALL(0x004472b0, Obj_GetSlot);

// 00447330: loads string resource id into the buffer; for ids 100..500 it first tries the id
// shifted for the language at +241B8h, falling back to the plain id when that finds nothing.
static void Obj_LoadString(P<u8> self, s32 id, u32 buffer, s32 size) {
    u32 res;
    if (id < 100 || id > 500) {
        res = id;
    } else {
        switch (*P<u32>(self + 0x241b8)) {
        default: res = id; break;
        case 0: res = id; break;
        case 3: res = id; break;
        case 1: res = id + 0x6cfc; break;
        case 2: res = id + 0x652c; break;
        case 4: res = id + 0x6338; break;
        case 5: res = id + 0x6144; break;
        case 6: res = id + 0x6914; break;
        case 7: res = id + 0x6720; break;
        case 8: res = id + 0x6ef0; break;
        case 9: res = id + 0x6b08;
        }
    }
    s32 got = call_import(0x0047738c, call_import(0x004770cc, 0u), res, buffer, size);
    if (res != id && got == 0) call_import(0x0047738c, call_import(0x004770cc, 0u), id, buffer, size);
}
DECOMP_THISCALL(0x00447330, Obj_LoadString);

// DECOMP_SYMBOLS 260: names the original declared before this function (matches from about 232 names up; 0-200 do not)
// 00447400: draws the clock faces for a time in seconds: when the clock object (item 842h)
// has a surface, picks the 5-minute step (0..11) and the hour (1..12), plays the chime
// sound at the quarter hours (0, 3, 6, 9; 53ABh at the full hour, 5399h otherwise, loading
// it on first use) and blits the minute and hour strips (3DADh, 3DAEh) from their
// frames; when the second clock object (843h) is there, draws its pair (3DB0h, 3DB1h) too
// and redraws the screen area at 004AAD08.
static void Clock_Draw(P<u8> self, s32 seconds, u32 unused) {
    P<u8> surf;  // a pointer: as u32 its spill slot and the clock item's swap
    u32 clock;
    clock = call_this(0x00446ea0, self, 0x842u);
    if (*P<u32>(clock + 0x10) == 0) return;
    s32 step = (((seconds / 0x3c) % 0x3c) / 5 + 1) % 0xc;
    s32 hour;
    if (seconds % 0xe10 >= 0x708) hour = seconds / 0xe10 + 2;
    else hour = seconds / 0xe10 + 1;
    seconds = hour % 0xc;
    if (step != *P<s32>(self + 0x28)) {
        s32 sound;
        if (step == 0) {
            *P<u32>(self + 0x28) = 0;
            sound = G<s32>(0x004a64c8);
            if (sound == 0) {
                call_this(0x00446cc0, 0x004855e8u, 0x53abu, 0x53abu);
                sound = G<s32>(0x004a64c8);
                if (sound == 0) {
                    G<s32>(0x004a64c8) = -1;
                    *P<u32>(rt_call(0x00467fd0)) = 2;
                }
            }
            if (sound == -1) {
                *P<u32>(rt_call(0x00467fd0)) = 2;
                sound = 0;
            }
            if (G<u32>(0x004fd3bc) != 0 && sound != 0)
            call_this(0x00413210, G<u32>(0x004fd3bc), sound, 0u, G<u32>(0x004aad2c), G<u32>(0x004aad30), 4u, 0u);
        } else {
            if (step != 3 && step != 6 && step != 9) goto draw;
            *P<s32>(self + 0x28) = step;
            sound = G<s32>(0x004a6480);
            if (sound == 0) {
                call_this(0x00446cc0, 0x004855e8u, 0x5399u, 0x5399u);
                sound = G<s32>(0x004a6480);
                if (sound == 0) {
                    G<s32>(0x004a6480) = -1;
                    *P<u32>(rt_call(0x00467fd0)) = 2;
                }
            }
            if (sound == -1) {
                *P<u32>(rt_call(0x00467fd0)) = 2;
                sound = 0;
            }
            if (G<u32>(0x004fd3bc) != 0 && sound != 0)
            call_this(0x00413210, G<u32>(0x004fd3bc), sound, 0u, G<u32>(0x004aad2c), G<u32>(0x004aad30), 4u, 0u);
        }
    }
draw:
    StackBuf src(16), dst(16);
    P<u32> strip = call_this(0x00446ea0, self, 0x3dadu);
    surf = call_virtual(strip, 4, 0u, 0u);
    call_import(0x00477384, src.a, 0u, 0u, (u32)*P<u16>(strip.a + 0x14) - 1, (u32)*P<u16>(strip.a + 0x16) - 1);
    call_import(0x00477354, dst.a, src.a);
    call_import(0x00477374, src.a, step * (u32)*P<u16>(strip.a + 0x14), 0u);
    call_import(0x00477374, dst.a, 0xfu, 0x18u);
    call_this(0x0042c330, surf, *P<Rect>(dst.a), *P<u32>(*P<u32>(clock + 0x10) + 0x18), *P<u32>(*P<u32>(clock + 0x10) + 8), *P<Rect>(src.a));
    call_virtual(strip, 8);
    strip = call_this(0x00446ea0, self, 0x3daeu);
    surf = call_virtual(strip, 4, 0u, 0u);
    call_import(0x00477384, src.a, 0u, 0u, (u32)*P<u16>(strip.a + 0x14) - 1, (u32)*P<u16>(strip.a + 0x16) - 1);
    call_import(0x00477354, dst.a, src.a);
    call_import(0x00477374, src.a, seconds * (u32)*P<u16>(strip.a + 0x14), 0u);
    call_import(0x00477374, dst.a, 0xfu, 0x18u);
    call_this(0x0042c330, surf, *P<Rect>(dst.a), *P<u32>(*P<u32>(clock + 0x10) + 0x18), *P<u32>(*P<u32>(clock + 0x10) + 8), *P<Rect>(src.a));
    call_virtual(strip, 8);
    clock = call_this(0x00446ea0, self, 0x843u);
    if (*P<u32>(clock + 0x10) != 0) {
        strip = call_this(0x00446ea0, self, 0x3db0u);
        surf = call_virtual(strip, 4, 0u, 0u);
        call_import(0x00477384, src.a, 0u, 0u, (u32)*P<u16>(strip.a + 0x14) - 1, (u32)*P<u16>(strip.a + 0x16) - 1);
        call_import(0x00477354, dst.a, src.a);
        call_import(0x00477374, src.a, step * (u32)*P<u16>(strip.a + 0x14), 0u);
        call_import(0x00477374, dst.a, 0x1fu, 0x2au);
        call_this(0x0042c330, surf, *P<Rect>(dst.a), *P<u32>(*P<u32>(clock + 0x10) + 0x18), *P<u32>(*P<u32>(clock + 0x10) + 8), *P<Rect>(src.a));
        call_virtual(strip, 8);
        strip = call_this(0x00446ea0, self, 0x3db1u);
        surf = call_virtual(strip, 4, 0u, 0u);
        call_import(0x00477384, src.a, 0u, 0u, (u32)*P<u16>(strip.a + 0x14) - 1, (u32)*P<u16>(strip.a + 0x16) - 1);
        call_import(0x00477354, dst.a, src.a);
        call_import(0x00477374, src.a, seconds * (u32)*P<u16>(strip.a + 0x14), 0u);
        call_import(0x00477374, dst.a, 0x1fu, 0x2au);
        call_this(0x0042c330, surf, *P<Rect>(dst.a), *P<u32>(*P<u32>(clock + 0x10) + 0x18), *P<u32>(*P<u32>(clock + 0x10) + 8), *P<Rect>(src.a));
        call_virtual(strip, 8);
        call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
    }
}
DECOMP_THISCALL(0x00447400, Clock_Draw);

// the handle of resource slot i (table 0049161C, i in 5000h..605Fh), loaded through 00446cc0 of
// 004855E8 when empty; 0 with error 1 (out of range) or 2 (not loadable, marked -1).
static inline s32 ResTable_Get(u32 i) {
    if ((s32)i < 0x5000 || (s32)i >= 0x6060) {
        *P<u32>(rt_call(0x00467fd0)) = 1;
        return 0;
    }
    s32 h = G<s32>(0x0049161c + i * 4);
    if (h == 0) {
        call_this(0x00446cc0, 0x004855e8u, i, i);
        h = G<s32>(0x0049161c + i * 4);
        if (h == 0) {
            G<s32>(0x0049161c + i * 4) = -1;
            *P<u32>(rt_call(0x00467fd0)) = 2;
        }
    }
    if (h == -1) {
        *P<u32>(rt_call(0x00467fd0)) = 2;
        return 0;
    }
    return h;
}

// 00447930: passes the handle of resource slot i (ResTable_Get) to 00413210 of 004FD3BC, when both exist.
static void Handle_Notify(u32 i) {
    s32 h = ResTable_Get(i);
    if (G<u32>(0x004fd3bc) != 0 && h != 0)
        call_this(0x00413210, G<u32>(0x004fd3bc), (u32)h, 0u, G<u32>(0x004aad2c), G<u32>(0x004aad30), 4u, 0u);
}
DECOMP_STDCALL(0x00447930, Handle_Notify);

struct SoundHandles {  // at 0049161C, indexed by sound id (5000h..605Fh)
    s32 h[0x6060];
};
// The handle of sound `id`, loaded on first use; 0 (with the error code set) when it can't be had.
static inline s32 Sounds_Handle(s32 id) {
    s32 h;
    if (id < 0x5000 || id >= 0x6060) {
        *P<u32>(rt_call(0x00467fd0)) = 1;
        return 0;
    }
    h = G<struct SoundHandles>(0x0049161c).h[id];
    if (h == 0) {
        call_this(0x00446cc0, 0x004855e8u, id, id);
        h = G<struct SoundHandles>(0x0049161c).h[id];
        if (h == 0) {
            G<struct SoundHandles>(0x0049161c).h[id] = -1;
            *P<u32>(rt_call(0x00467fd0)) = 2;
        }
    }
    if (h == -1) {
        *P<u32>(rt_call(0x00467fd0)) = 2;
        return 0;
    }
    return h;
}
// 004479d0: plays sound `id` (5000h..605Fh) through the sound object at 4FD3BC (00413210 with the
// caller's three values): looks up its handle, loading it through 00446CC0 on the resource table
// 004855E8 when missing (-1 when that fails); a bad id sets the error code (00467FD0) to 1, a missing
// sound to 2, and plays handle 0.
static void Sounds_Play(P<u8> self, u32 id, u32 a, u32 b, u32 c) {
    s32 h = Sounds_Handle((s32)id);
    if (G<u32>(0x004fd3bc) != 0) call_this(0x00413210, G<u32>(0x004fd3bc), (u32)h, 0u, a, b, c, 0u);
}
DECOMP_THISCALL(0x004479d0, Sounds_Play);

// 00447a70: builds the 12Ch-byte view of the file `name` (00448a20); when the manager 004FD3BC
// exists and the view is valid (00448D60), shows it at (a, b, c) through 00413210 and finishes it
// (00448EE0); then deletes the view (slot 0 with 1).
static void View_Show(u32 name, u32 a, u32 b, u32 c) {
    u32 view = new_object(0x12c, 0x00448a20, name);
    if (G<u32>(0x004fd3bc) != 0) {
        if (call_this<bool>(0x00448d60, view)) {
            call_this(0x00413210, G<u32>(0x004fd3bc), view, 0u, a, b, c, 0u);
            call_this(0x00448ee0, view);
        }
    }
    if (view != 0) call_virtual(view, 0, 1u);
}
DECOMP_STDCALL(0x00447a70, View_Show);

// 00447b20: constructor (vtable 00478274), fields cleared. Returns `this`.
static P<u8> Ctor_478274(P<u8> self) {
    *P<u32>(self.a) = 0x00478274;
    *P<u32>(self + 0x1c4) = 0;
    *P<u32>(self + 0x1d0) = 0;
    *P<u32>(self + 0x1d4) = 0;
    *P<u16>(self + 0xb0) = 0;
    *P<u16>(self + 0xb2) = 0;
    *P<u16>(self + 0xb4) = 0;
    *P<u32>(self + 0x1c8) = 0;
    *P<u32>(self + 0x1cc) = 0;
    return self;
}
DECOMP_THISCALL(0x00447b20, Ctor_478274);

// 00447b60: scalar-deleting destructor (vtable 00478274, then 00447fb0).
static P<u32> ObjC_Destroy(P<u32> self, u8 flags) {
    self[0] = 0x478274;
    call_this(0x00447fb0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00447b60, ObjC_Destroy);

// 00447b90: destructor of the same class: restores its vtable and continues
// with the base class's destructor (00447fb0).
static void Dtor_478274(P<u32> self) {
    self[0] = 0x00478274;
    call_this(0x00447fb0, self);
}
DECOMP_THISCALL(0x00447b90, Dtor_478274);

// DECOMP_SYMBOLS 5: STAND-IN, register choices of 00447ba0 and 00447e30 with the classes named (only 5 of 0-12 matches both since the picture class 00477D28 is declared with both constructors)
// The archive object at 00485600 is open (its first field is set).
static inline bool Archive_IsOpen() { return G<u32>(0x00485600) != 0; }

// The state of a stream (its ios, the virtual base: offset at [vbtable + 4], state at +8).
static inline u32 Stream_State(u32 f) { return *P<u32>(*P<u32>(*P<u32>(f) + 4) + f + 8); }

// 00447ba0: opens the picture file `name` (from the open archive, 0045cd00 and a reader
// 00464490, else from disk, an ifstream 00463970) into +1C8h and reads its 114h-byte
// header to +B0h and its width x height pixels (+B2h, +B4h) to new memory at +1C4h. A short
// read or no memory throws; the catch closes it again (00447fb0). True if it was read.
// DECOMP_SYMBOLS 3: STAND-IN, register choices of 00447ba0 in this file
static bool Picture_Open(P<u8> self, u32 name) {
    bool ok = false;
    call_this(0x00447fb0, self);
    if (Archive_IsOpen()) {
        *P<u32>(self + 0x1d0) = call_this(0x0045cd00, 0x00485600u, name + str_len(0x004a99c8u), self + 0x1d4);
        if (*P<u32>(self + 0x1d0) != 0)
            *P<u32>(self + 0x1c8) = new_object(0x5c, 0x00464490, *P<u32>(self + 0x1d0), *P<u32>(self + 0x1d4), 1u);
    }
    if (*P<u32>(self + 0x1c8) == 0)
        *P<u32>(self + 0x1c8) = new_object(0x5c, 0x00463970, name, 0xa0u, G<u32>(0x00479190), 1u);
    if (*P<u32>(self + 0x1c8) != 0 && Stream_State(*P<u32>(self + 0x1c8)) == 0) {
        ok = true;
        try {
            call_this(0x00463810, *P<u32>(self + 0x1c8), self + 0xb0, 0x114u);
            if (*P<u32>(*P<u32>(self + 0x1c8) + 8) != 0x114) throw 1;
            u32 n = (u32)*P<u16>(self + 0xb2) * *P<u16>(self + 0xb4);
            *P<u32>(self + 0x1c4) = rt_call(0x00465ce0, n);
            if (*P<u32>(self + 0x1c4) == 0) throw str_ptr(0x0047ee0c);
            call_this(0x00463810, *P<u32>(self + 0x1c8), *P<u32>(self + 0x1c4), n);
            if (*P<u32>(*P<u32>(self + 0x1c8) + 8) != n) throw 3;
        } catch (int error) {
            ok = false;
            call_this(0x00447fb0, self);
        } catch (char* message) {
            ok = false;
            call_this(0x00447fb0, self);
        }
    }
    return ok;
}
DECOMP_THISCALL(0x00447ba0, Picture_Open);

// 00447db0: reads 128 bytes into the buffer at +4 from the stream at +1C8h (when there
// is one); returns the buffer, or 0 when the stream gave fewer.
static u32 Obj_ReadBlock(P<u8> self) {
    if (*P<u32>(self + 0x1c8) != 0) {
        call_this(0x00463810, *P<u32>(self + 0x1c8), self + 4, 0x80u);
        if (*P<s32>(*P<u32>(self + 0x1c8) + 8) != 0x80) return 0;
    }
    return (u32)(self + 4);
}
DECOMP_THISCALL(0x00447db0, Obj_ReadBlock);

// 00447df0: the 2Ch-byte record at +84h, refreshed from the object at +1C8h first when there is
// one; 0 if that object doesn't hold a 2Ch-byte record.
static u32 Rec84_Get(P<u8> self) {
    if (*P<u32>(self + 0x1c8) != 0) {
        call_this(0x00463810, *P<u32>(self + 0x1c8), self + 0x84, 0x2cu);
        if (*P<u32>(*P<u32>(self + 0x1c8) + 8) != 0x2c) return 0;
    }
    return self + 0x84;
}
DECOMP_THISCALL(0x00447df0, Rec84_Get);

// 00447e30: saves the picture to the file `name` (an ofstream 00465090, 58h bytes, kept at
// +1CCh): a palette object (0042a110/0042a370) is filled from 004AAD08 (00457080), then the
// 114h-byte header (+B0h) and the width x height pixels from the palette's buffer (+18h)
// are written (00465010). False if the file didn't open.
static bool Picture_Save(P<u8> self, u32 name) {
    LocalObject pal(0x20, 0x0042a110, 0x0042a370);
    call_this(0x00447fb0, self);
    u32 f = new_object(0x58, 0x00465090, name, 0x92u, G<u32>(0x00479190), 1u);
    *P<u32>(self + 0x1cc) = f;
    if (f == 0 || (Stream_State(f) & 4) != 0) return false;
    call_this(0x00457080, 0x004aad08u, pal.a, 0u);
    call_this(0x00465010, *P<u32>(self + 0x1cc), self + 0xb0, 0x114u);
    call_this(0x00465010, *P<u32>(self + 0x1cc), *P<u32>(pal.a + 0x18), (u32)*P<u16>(self + 0xb2) * *P<u16>(self + 0xb4));
    return true;
}
DECOMP_THISCALL(0x00447e30, Picture_Save);

// 00447f50: writes 128 bytes of data to the stream at +1CCh when it has no error flag set.
static bool Obj_WriteBlock80(P<u8> self, u32 data) {
    P<u8> s = *P<u32>(self + 0x1cc);
    if (s.a != 0 && (*P<u8>(*P<u32>(*P<u32>(s)  + 4) + s + 8) & 4) == 0) {
        call_this(0x00465010, s, data, 0x80u);
        return true;
    }
    return false;
}
DECOMP_THISCALL(0x00447f50, Obj_WriteBlock80);

// 00447f80: the same, 2Ch bytes.
static bool Obj_WriteBlock2C(P<u8> self, u32 data) {
    P<u8> s = *P<u32>(self + 0x1cc);
    if (s.a != 0 && (*P<u8>(*P<u32>(*P<u32>(s) + 4) + s + 8) & 4) == 0) {
        call_this(0x00465010, s, data, 0x2cu);
        return true;
    }
    return false;
}
DECOMP_THISCALL(0x00447f80, Obj_WriteBlock2C);

// 00447fb0: frees the two stream objects at +1C8h and +1CCh (deleting destructor of the virtual
// base found through the object's vtable), the block at +1D0h (00466c70) and the one at +1C4h
// (00465cd0), clearing each field. Returns true.
static bool Streams_Release(P<u8> self) {
    P<u32> s = *P<u32>(self + 0x1c8);
    if (s != 0) {
        P<u8> base = P<u8>(s.a + *P<u32>(*s + 4));
        call_virtual(base, 0, 1u);
        *P<u32>(self + 0x1c8) = 0;
    }
    s = *P<u32>(self + 0x1cc);
    if (s != 0) {
        P<u8> base = P<u8>(s.a + *P<u32>(*s + 4));
        call_virtual(base, 0, 1u);
        *P<u32>(self + 0x1cc) = 0;
    }
    if (*P<u32>(self + 0x1d0) != 0) {
        rt_call(0x00466c70, *P<u32>(self + 0x1d0));
        *P<u32>(self + 0x1d0) = 0;
    }
    if (*P<u32>(self + 0x1c4) != 0) {
        rt_call(0x00465cd0, *P<u32>(self + 0x1c4));
        *P<u32>(self + 0x1c4) = 0;
    }
    return true;
}
DECOMP_THISCALL(0x00447fb0, Streams_Release);
