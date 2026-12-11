// obj68_0044f3a0: object 68 of the game code, functions 0044f3a0..00450d60; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 0044f3a0: marks the object (mode 2, copy of +88h at +2Eh), runs 0044D740(0) and appends it to the queue at +124h.
static bool Queue_Append(P<u8> self, P<u8> obj) {
    u32 v = *P<u32>(self + 0x88);
    *P<u32>(obj + 0x60) = 2;
    *P<u32>(obj + 0x2e) = v;
    call_this(0x0044d740, obj, 0u);
    P<u32> node = rt_call(0x00465ce0, 8u);
    node[0] = obj;
    node[1] = 0;
    P<u32> head = *P<u32>(self + 0x124);
    if (head.a != 0) {
        while (head[1] != 0) head = head[1];
        head[1] = node;
        return false;
    }
    *P<u32>(self + 0x124) = node;
    return false;
}
DECOMP_THISCALL(0x0044f3a0, Queue_Append);

struct QNode {
    u32 obj;  // 0
    u32 next;  // 4
};
struct QItem {
    u8 pad00[0x78];
    u8 kind;  // 78
    u8 pad79;
    u16 id;  // 7A
};
struct QHead {
    u8 pad000[0x124];
    u32 first;  // 124
};
// 0044f410: removes (and frees) the queue entry whose object has the given id (+7Ah) and kind (+78h). True when found.
static bool Queue_Remove(P<QHead> self, u32 id, u8 kind) {
    P<QNode> prev = 0u;
    for (P<QNode> node = self->first; node != 0; node = node->next) {
        if (P<QItem>(node->obj)->id == id && P<QItem>(node->obj)->kind == kind) {
            if (prev != 0) {
                prev->next = node->next;
                rt_call(0x00465cd0, node);
                return true;
            }
            self->first = node->next;
            rt_call(0x00465cd0, node);
            return true;
        }
        prev = node;
    }
    return false;
}
DECOMP_THISCALL(0x0044f410, Queue_Remove);

// 0044f490: constructor of the class with vtable 00478428: its base (00413ab0 with the two
// arguments), then its setup (00451180).
static P<u8> Obj478428_Construct(P<u8> self, u32 a, u32 b) {
    base_ctor(0x00413ab0, self, a, b);
    *P<u32>(self) = 0x00478428;
    call_this(0x00451180, self);
    return self;
}
DECOMP_CONSTRUCTOR(0x0044f490, Obj478428_Construct);

// 0044f4f0: scalar-deleting destructor: runs 0044f510, then frees the object when bit 0 of the flags is set.
// DECOMP_COMPILER_MADE M_0044f490: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Obj_0044f4f0_Destroy(P<u32> self, u8 flags) {
    call_this(0x0044f510, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0044f4f0, Obj_0044f4f0_Destroy);

// 0044f510: destructor of the class with vtable 00478428: 00451440, then its base
// class (00413b70).
static void Obj478428_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00478428;
    call_this(0x00451440, self);
    base_dtor(0x00413b70, self);
}
DECOMP_DESTRUCTOR(0x0044f510, Obj478428_Destroy);



struct TutorialHost {  // the tutorial controller: flags at +14Dh, step at +3040h, numbers at +306Ch/+3070h, mark at +3074h
    u8 pad0[0x14d];
    u8 mark_byte;  // +14Dh
    u8 pad1[0x3040 - 0x14e];
    s32 step;  // +3040h
    u8 pad2[0x306c - 0x3044];
    u32 second;  // +306Ch
    u32 first;  // +3070h
    u32 mark;  // +3074h
};
struct BoardMode {  // the object at 004FD3ACh: mode at +7C4h
    u8 pad0[0x7c4];
    s32 mode;  // +7C4h
};

// 0044f560: stores its two numbers at +3070h and +306Ch and starts a tutorial step, unless the
// board mode is 2 or 004A9918 is 1 (false). The step (0044f9a0, kept at +3040h) is looked up in the
// TUTORIAL ini section (00452d80) by the formatted numbers (0044f750). With `record` set and the
// entry missing (and a real step) it appends the formatted numbers to the section (00452df0); with
// `record` set and the entry found, or the step -1, it returns false. Then 0044f560 copies
// 004851F4 to +3074h, runs 00408130(8), 00450240 and 00450520 for the step and returns true.
static u8 Tutorial_Start(P<TutorialHost> self, u32 record, u32 second) {
    StackBuf small(0x14);
    StackBuf buf(0x400);
    self->first = record;
    self->second = second;
    if (P<BoardMode>(G<u32>(0x004fd3ac))->mode == 2 || G<s32>(0x004a9918) == 1) return false;
    self->step = call_this(0x0044f9a0, self);
    self->mark_byte = G<u8>(0x00485210);
    call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047f038u, G<u32>(0x004aa4a8) + 6, 0x004851d0u, buf.a, 0x400u);
    *P<u8>(small.a) = G<u8>(0x004851d0);
    mem_set(small.a + 1, 0, 0x13);
    call_this(0x0044f750, self, small.a);
    bool skip = rt_call(0x00468060, buf.a, small.a) != 0 ? true : false;
    if (skip) goto exists;
    if (self->step == -1) {
    exists:
        if (record != 0) return false;
    } else if (record != 0) {
        call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047f038u, G<u32>(0x004aa4a8) + 6, 0x004851d0u, buf.a, 0x400u);
        *P<u8>(small.a) = G<u8>(0x004851d0);
        mem_set(small.a + 1, 0, 0x13);
        call_this(0x0044f750, self, small.a);
        str_cat(buf.a, small.a);
        call_this(0x00452df0, G<u32>(0x004a9eec), 0x0047f038u, G<u32>(0x004aa4a8) + 6, buf.a);
    }
    self->mark = G<u32>(0x004851f4);
    call_fn<u32>(0x00408130, 8u);
    call_this(0x00450240, self, self->step);
    call_this(0x00450520, self, self->step);
    return true;
}
DECOMP_THISCALL(0x0044f560, Tutorial_Start);

struct NumberPair {  // the object whose two numbers 0044f750 writes out
    u8 pad_0[0x306c];
    u32 second;  // +306Ch: 0 when there is none
    u32 first;  // +3070h
};

// 0044f750: writes the object's numbers into `out` as "(first)" or, when the second (+306Ch) is not 0,
// "(first,second)" (decimal, _itoa 00467ea0).
static void NumberPair_Format(P<NumberPair> self, u32 out) {
    if (self->second == 0) {
        StackBuf text(0x14);
        StackBuf num(0x14);
        *P<u8>(num.a) = G<u8>(0x004851d0);
        mem_set(num.a + 1, 0, 0x13);
        rt_call(0x00467ea0, self->first, num.a, 10u);
        *P<u16>(text.a) = G<u16>(0x0047f04c);
        mem_set(text.a + 2, 0, 0x12);
        str_cat(text.a, num.a);
        str_cat(text.a, 0x0047f048u);
        str_copy(out, text.a);
    } else {
        StackBuf num(0x14);
        StackBuf text(0x14);
        *P<u8>(num.a) = G<u8>(0x004851d0);
        mem_set(num.a + 1, 0, 0x13);
        rt_call(0x00467ea0, self->first, num.a, 10u);
        *P<u16>(text.a) = G<u16>(0x0047f04c);
        mem_set(text.a + 2, 0, 0x12);
        str_cat(text.a, num.a);
        str_cat(text.a, 0x0047f044u);
        rt_call(0x00467ea0, self->second, num.a, 10u);
        str_cat(text.a, num.a);
        str_cat(text.a, 0x0047f048u);
        str_copy(out, text.a);
    }
}
DECOMP_THISCALL(0x0044f750, NumberPair_Format);

// 0044f9a0: maps the kind at +3070h (and the id at +306Ch) to a small code; -1 when none.
static s32 Obj_KindCode(P<u8> self) {
    switch (*P<u32>(self + 0x3070)) {
    case 6:
        return 4;
    case 7:
        switch (*P<u32>(self + 0x306c)) {
        case 0x2406: return 8;
        case 0x2409: return 0x10;
        case 0x240a: return 0xc;
        case 0x240b: return 0xb;
        case 0x2408: return 10;
        case 0x240d: return 0xd;
        case 0x2407: return 9;
        case 0x240f: return -1;
        }
        break;
    case 8:
        return 5;
    case 1:
        return 0x14;
    case 2:
        return 0x1b;
    case 3:
        return 0x1c;
    case 4: {
        u32 id = *P<u32>(self + 0x306c);
        switch (id) {
        case 0x818: return 0x23;
        case 0x848: return 0x22;
        case 0xc5c: return 0x20;
        case 0xc54:
        case 0xc56:
        case 0xc58:
        case 0xc5a:
            return 0x24;
        }
        break;
    }
    case 0xb:
        return 0x1d;
    case 0xc:
        return 0x1e;
    case 0:
    case 5:
        return 1;
    case 9:
        return 0xf;
    case 0xf:
        return -1;
    }
    return -1;
}
DECOMP_THISCALL(0x0044f9a0, Obj_KindCode);

// DECOMP_SYMBOLS 5: STAND-IN, register choices of 00447ba0 and 00447e30 with the classes named (only 5 of 0-12 matches both since the picture class 00477D28 is declared with both constructors)
// The archive object at 00485600 is open (its first field is set).
static inline bool Archive_IsOpen() { return G<u32>(0x00485600) != 0; }

// 0044fb10: loads the track list "<dir 004A99C8>..." (sprintf 00466d60, format 0047E3D0 with
// 0047F050 and 0047F05C) with 0044fc80: from the open archive (0045cd00, reader 00464490, deleted after)
// or else from disk through an ifstream (00463890; open 00463aa0, close 00463b10). True if
// it was read.
static bool TrackList_Load(P<u8> self) {
    StackBuf size(4);
    StackBuf path(0x105);
    *P<u8>(path.a) = G<u8>(0x004851d0);
    mem_set(path.a + 1, 0, 0x104);
    bool ok = false;
    LocalObjectV file(0x5c, 0xc, 0x00463890, 0x00463a80, 0x00464620);
    rt_call(0x00466d60, path.a, 0x0047e3d0u, 0x004a99c8u, 0x0047f050u, 0x0047f05cu);
    if (Archive_IsOpen()) {
        u32 entry = call_this(0x0045cd00, 0x00485600u, path.a + str_len(0x004a99c8u), size.a);
        if (entry != 0) {
            u32 r = new_object(0x5c, 0x00464490, entry, *P<u32>(size.a), 1u);
            if (r != 0) {
                ok = call_this<bool>(0x0044fc80, self, r);
                call_virtual(r + *P<u32>(*P<u32>(r) + 4), 0, 1u);
            }
            rt_call(0x00466c70, entry);
        }
    }
    if (!ok) {
        call_this(0x00463aa0, file.a, path.a, 0x20u, G<u32>(0x00479190));
        ok = call_this<bool>(0x0044fc80, self, file.a);
        call_this(0x00463b10, file.a);
    }
    return ok;
}
DECOMP_THISCALL(0x0044fb10, TrackList_Load);
#pragma pack(1)
struct TrackEntry {
    s32 a;                  // +0
    s32 b;                  // +4
    s32 c;                  // +8
    u8 valid;               // +C
    u8 _d[3];
    s32 sound;              // +10 (default AFh)
    u8 marked;              // +14 ('#')
    u8 _15[3];
    s32 text;               // +18 (default 50F8h)
    Rect area;              // +1C
    Rect hot;               // +2C
};
struct TrackTable {
    u8 _0[0x15c];
    TrackEntry entries[1];  // +15C, 3Ch each
};
#pragma pack()

// 0044fc80: reads the entry list from a text stream (operator>> 004649f0) until the end word
// 0047E3CC: "<index> <\sound> <@text> <#> a\ b\ c\ <\l t r b\ \l t r b\>"; a word that should
// end in '\' and doesn't fails (false). Rectangles are read with strtok (00466390 = atoi).
static bool TrackTable_Read(P<TrackTable> self, P<u8> stream) {
    StackBuf word(0x108);
    StackBuf first(0x108);
    StackBuf second(0x108);
    call_this(0x004649f0, stream, word.a);
    while (rt_call(0x00471480, word.a, 0x0047e3ccu) != 0) {
        if ((*P<u8>(*P<u32>(*P<u32>(stream) + 4) + stream.a + 8) & 1) != 0) return true;
        s32 index = rt_call(0x00466390, word.a);
        call_this(0x004649f0, stream, word.a);
        if (*P<u8>(word.a + str_len(word.a) - 1) != 0x5c) return false;
        call_this(0x004649f0, stream, word.a);
        if (*P<u8>(word.a) == 0x5c) {
            self->entries[index].sound = rt_call(0x00466390, word.a + 1);
            call_this(0x004649f0, stream, word.a);
        } else {
            self->entries[index].sound = 0xaf;
        }
        if (*P<u8>(word.a) == 0x40) {
            self->entries[index].text = rt_call(0x00466390, word.a + 1);
            call_this(0x004649f0, stream, word.a);
        } else {
            self->entries[index].text = 0x50f8;
        }
        if (*P<u8>(word.a) == 0x23) {
            self->entries[index].marked = 1;
            call_this(0x004649f0, stream, word.a);
        } else {
            self->entries[index].marked = 0;
        }
        self->entries[index].a = rt_call(0x00466390, word.a);
        call_this(0x004649f0, stream, word.a);
        if (*P<u8>(word.a + str_len(word.a) - 1) != 0x5c) return false;
        call_this(0x004649f0, stream, word.a);
        self->entries[index].b = rt_call(0x00466390, word.a);
        call_this(0x004649f0, stream, word.a);
        if (*P<u8>(word.a + str_len(word.a) - 1) != 0x5c) return false;
        call_this(0x004649f0, stream, word.a);
        self->entries[index].c = rt_call(0x00466390, word.a);
        call_this(0x004649f0, stream, word.a);
        if (*P<u8>(word.a + str_len(word.a) - 1) != 0x5c) return false;
        self->entries[index].valid = 1;
        call_this(0x004649f0, stream, word.a);
        if (*P<u8>(word.a) != 0x5c) {
            call_import(0x00477350, P<Rect>(&self->entries[index].area));
            call_import(0x00477350, P<Rect>(&self->entries[index].hot));
        } else {
            str_copy(first.a, word.a);
            *P<u8>(first.a) = 0x20;
            *P<u8>(first.a + str_len(first.a) - 1) = 0x20;
            self->entries[index].area.left = rt_call(0x00466390, rt_call(0x004663a0, first.a, 0x0047f044u));
            self->entries[index].area.top = rt_call(0x00466390, rt_call(0x004663a0, 0u, 0x0047f044u));
            self->entries[index].area.right = rt_call(0x00466390, rt_call(0x004663a0, 0u, 0x0047f044u));
            self->entries[index].area.bottom = rt_call(0x00466390, rt_call(0x004663a0, 0u, 0x0047f044u));
            call_this(0x004649f0, stream, word.a);
            str_copy(second.a, word.a);
            *P<u8>(second.a) = 0x20;
            *P<u8>(second.a + str_len(second.a) - 1) = 0x20;
            self->entries[index].hot.left = rt_call(0x00466390, rt_call(0x004663a0, second.a, 0x0047f044u));
            self->entries[index].hot.top = rt_call(0x00466390, rt_call(0x004663a0, 0u, 0x0047f044u));
            self->entries[index].hot.right = rt_call(0x00466390, rt_call(0x004663a0, 0u, 0x0047f044u));
            self->entries[index].hot.bottom = rt_call(0x00466390, rt_call(0x004663a0, 0u, 0x0047f044u));
            call_this(0x004649f0, stream, word.a);
        }
    }
    return true;
}
DECOMP_THISCALL(0x0044fc80, TrackTable_Read);

struct ListRow {  // 3Ch bytes
    u8 present;  // +0
    u8 pad1[7];
    u8 kind;  // +8
    u8 pad9[0x3c - 9];
};
struct RowList {
    u8 pad0[8];
    u32 view;  // +8
    u8 pad0c[0x168 - 0xc];
    ListRow rows[199];  // +168h
    u8 pad_end[0x303c - 0x168 - 199 * 0x3c];
    u8 flag;  // +303Ch
    u8 pad303d[3];
    s32 cur;  // +3040h
    s32 shown;  // +3044h
    s32 prev;  // +3048h
    s32 next;  // +304Ch
    s32 prev_slot;  // +3050h
    s32 next_slot;  // +3054h
    u8 pad3058[0x3070 - 0x3058];
    u32 sorted;  // +3070h
};

// 004500a0: after the current row (+3040h) changed, finds its neighbors in a list of up to 200
// rows (3Ch bytes from +168h; a row is used when its first byte is set): the previous one (+3048h)
// and the next one (+304Ch) with their slots (+3050h, +3054h), refreshes the view (00414c20) from
// the row count (00450850 counts them) and drops a neighbor that is a different row of kind 1
// when the list is sorted (+3070h).
static void RowList_FindNeighbors(P<RowList> self) {
    if (self->shown > 0) {
        self->prev = self->cur;
        self->prev_slot = self->shown - 1;
    } else {
        self->prev_slot = -1;
        self->prev = self->cur - 1;
        u8 present = self->rows[self->prev].present;
        while (present == 0) {
            s32 step = (self->prev = self->prev - 1);
            if (step <= 0) {
                self->prev = -1;
                break;
            }
            present = self->rows[step].present;
        }
    }
    u32 local4;
    local4 = call_this(0x00414bb0, self, self->view);
    s32 count = 0;
    if (self->flag == 0) {
        count = 1;
    } else {
        s32 r = call_this(0x00450850, self, 0u, P<u32>(&local4));
        if (r > -1) {
            while (r > -1 && count < 200) {
                count++;
                r = call_this(0x00450850, self, count, P<u32>(&local4));
            }
        }
    }
    call_this(0x00414c20, self, self->view, local4, 1u);
    s32 cur = self->cur;
    if (self->shown < count - 1) {
        self->next = cur;
        self->next_slot = self->shown + 1;
    } else {
        self->next_slot = -1;
        s32 first = (self->next = cur + 1);
        u8 present = self->rows[first].present;
        while (present == 0) {
            s32 step = (self->next = self->next + 1);
            if (step >= 200) {
                self->next = -1;
                break;
            }
            present = self->rows[step].present;
        }
    }
    s32 prev = self->prev;
    if (prev != -1 && self->sorted != 0 && prev != cur && self->rows[prev].kind == 1) {
        self->prev = -1;
    }
    if (self->next != -1 && self->sorted != 0 && self->next != cur && self->rows[cur].kind == 1) {
        self->next = -1;
    }
}
DECOMP_THISCALL(0x004500a0, RowList_FindNeighbors);
#pragma pack(1)
struct MenuScreen {
    u32 vtbl;
    u32 _4;
    u32 hwnd;                 // +8
    u8 _c[0x118 - 0xc];
    u32 button118;            // +118
    u8 has_prev;              // +11C
    u8 _11d[3];
    u32 button120;            // +120
    u8 has_next;              // +124
    u8 _125[3];
    u32 button128;            // +128
    u32 _12c;
    u32 button130;            // +130
    u8 _134[0x144 - 0x134];
    u8 next_shown;            // +144
    u8 _145[3];
    u32 button148;            // +148
    u8 flag14c;               // +14C
    u8 _14d;
    u8 buttons_ready;         // +14E
    u8 _14f;
    u32 frame_id;             // +150
    u8 _154[0x303c - 0x154];
    u8 set_up;                // +303C
    u8 _303d[7];
    u32 step;                 // +3044
    s32 prev_entry;           // +3048
    s32 next_entry;           // +304C
    u8 _3050[8];
    u32 timer;                // +3058
    u8 _305c[8];
    u32 field3064;            // +3064
    u32 entry_count;          // +3068
    u32 _306c;
    s32 kind;                 // +3070
    u32 music;                // +3074
};
#pragma pack()

// Rect g_004aad14_Rect;
// 00450240: opens the menu screen on `entry`: music from +3074h, the screen setup (00411dc0,
// 00455840 with the rectangle at 004AAD14), the one-time setup (0044fb10) and button setup
// (00454bf0), the 10 ms timer 54h, the position, which arrows show, then the kind's sound
// (00425f20). Takes one stack argument.
static void MenuScreen_Open(P<MenuScreen> self, u32 entry) {
    G<u32>(0x004851f4) = self->music;
    if (G<u8>(0x00485210) == 1) rt_call(0x00407d20, (u8)1);
    call_this(0x00411dc0, 0x004854c8u, (u8)0, (u8)0, (u8)0);
    call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
    call_this(0x00456150, 0x004aad08u, (u8)0);
    G<u32>(0x004851f4) = 8;
    if (self->set_up == 0) {
        call_this(0x0044fb10, self);
        self->set_up = 1;
    }
    self->entry_count = call_this(0x00452170, self);
    call_this(0x00450520, self, entry);
    if (G<u32>(0x004fd3bc) != 0) call_this(0x004135b0, G<u32>(0x004fd3bc), (u8)1);
    if (self->buttons_ready != 1) {
        call_this(0x00454bf0, self->button118);
        call_this(0x00454bf0, self->button120);
        call_this(0x00454bf0, self->button128);
        call_this(0x00454bf0, self->button130);
        call_this(0x00454bf0, self->button148);
        self->buttons_ready = 1;
    }
    call_virtual(self, 0x18);
    self->step = 0;
    self->timer = call_import(0x00477300, self->hwnd, 0x54u, 10u, 0u);
    self->flag14c = 0;
    self->field3064 = 0;
    call_this(0x00413d90, self, G<s32>(0x004851f8) - 0x120, G<s32>(0x004851fc) - 0xb8);
    if (self->prev_entry == -1) self->has_prev = 0;
    else self->has_prev = 1;
    if (self->next_entry == -1) self->has_next = 0;
    else self->has_next = 1;
    if (self->has_next != 0) self->next_shown = 1;
    else self->next_shown = 0;
    u32 pic = *P<u32>(self->button130 + 0x14);
    self->frame_id = *P<u16>(*P<u32>(pic + 0x20) + *P<s16>(pic + 0x1e) * 0x18);
    call_this(0x00413d10, self);
    switch (self->kind) {
    case 1: call_this(0x00425f20, G<u32>(0x004fd37c), (u8)1); break;
    case 2: call_this(0x00425f20, G<u32>(0x004fd384), (u8)1); return;
    case 3: call_this(0x00425f20, G<u32>(0x004fd380), (u8)1); return;
    }
}
DECOMP_THISCALL(0x00450240, MenuScreen_Open);

// 00450450: one animation tick of an object with a frame animation (+158h its
// clock object, +130h its image (+14h: +1Eh current sequence, 16-bit; +20h
// frame records of 18h bytes: +0 first, +2 last), +150h the frame): a counter
// +3064h runs 0-99; on even counts, while the clock (0040eeb0) says no, the
// frame advances to the sequence's last and wraps to its first; once it says
// yes the frame is set to record 0's +18h. A changed frame is shown (00451fb0(6))
// and the object redrawn (00414c20 at +8). EAX is left as the original leaves it.
static void FrameAnim_Tick(P<u8> self) {
    u32 clock = *P<u32>(self + 0x158);
    if (clock == 0) {
        leave_eax(incoming_eax());
        return;
    }
    bool changed = false;
    *P<s32>(self + 0x3064) += 1;
    if (*P<s32>(self + 0x3064) == 100) *P<s32>(self + 0x3064) = 0;
    s32 odd = *P<s32>(self + 0x3064) % 2;
    leave_eax((u32)odd);
    if (odd == 0) {
        if (!call_this<bool>(0x0040eeb0, clock)) {
            u32 img = *P<u32>(*P<u32>(self + 0x130) + 0x14);
            u32 rec = *P<u32>(img + 0x20) + *P<s16>(img + 0x1e) * 0x18;
            if (*P<s32>(self + 0x150) < (s32)*P<u16>(rec + 2)) *P<s32>(self + 0x150) += 1;
            else *P<u32>(self + 0x150) = *P<u16>(rec);
            call_this(0x00451fb0, self, 6u);
            changed = true;
        } else {
            u32 first = *P<u16>(*P<u32>(*P<u32>(*P<u32>(self + 0x130) + 0x14) + 0x20) + 0x18);
            leave_eax(first);
            if (*P<u32>(self + 0x150) != first) {
                *P<u32>(self + 0x150) = first;
                call_this(0x00451fb0, self, 6u);
                changed = true;
            }
        }
    }
    if (changed == true) call_this(0x00414c20, self, *P<u32>(self + 8), 0u, 0u);
}
DECOMP_THISCALL(0x00450450, FrameAnim_Tick);

// 0044a250 Toolbox_Click: compiled in another source file (one copy kept).

static const u32 OffsetRect = 0x00477374;  // import table slots

// 00450520 ListPanel_ShowPage: the forms that make it match:
// the image tested through `pic` and its size read through a P<Picture> local loaded again from
// self->part_picture inside the arm (the original reloads +14h after the image2 test); the last block's
// bottom trimmed in place, `rc.bottom -= (rc.bottom - rc.top) % line_height; rc.bottom--;` (sub, dec; one
// expression folds the -1 into `or eax,-1`); the prev/next flags as plain if/else stores (with the one-expression
// last block a ?: was needed to keep a const 0 out of EBX; with the in-place trim the if/else form matches).
static const u32 SetRect = 0x00477384;  // import table slots (OffsetRect: above)
static const u32 CopyRect = 0x00477354;
struct PanelPart {  // a part object (picture button) of a panel
    u32 vtable;
    Rect rect;  // +4
    u32 image;  // +14h
    u32 image2;  // +18h
    u32 frames;  // +1Ch
};
struct Picture {  // the picture of a part
    u8 pad0[0x14];
    u16 width;  // +14h
    u16 height;  // +16h
    u8 pad1[0x1e - 0x18];
    s16 frame;  // +1Eh
    u32 frame_table;  // +20h: 18h bytes per frame, its first word the id
};
struct PageEntry {  // 3Ch bytes per page of the list panel, from +15Ch
    u32 frames;  // +0
    u8 pad0[0x1c - 4];
    Rect text_area;  // +1Ch
    Rect picture_area;  // +2Ch
};
struct ListPanel {  // the list panel's fields used to switch pages
    u8 pad0[0x11c];
    u8 has_prev;  // +11Ch
    u8 pad1[0x124 - 0x11d];
    u8 has_next;  // +124h
    u8 pad2[0x130 - 0x125];
    u32 part_title;  // +130h
    u32 part_picture;  // +134h
    u32 part_text;  // +138h
    u8 pad3[0x144 - 0x13c];
    u8 next_enabled;  // +144h
    u8 pad4[0x14e - 0x145];
    u8 show_title;  // +14Eh
    u8 pad5;
    u32 title_id;  // +150h
    u8 pad6[0x15c - 0x154];
    PageEntry pages[(0x3040 - 0x15c) / 0x3c];  // +15Ch
    u8 pad7[(0x3040 - 0x15c) % 0x3c];
    s32 page;  // +3040h
    u8 pad8[0x3048 - 0x3044];
    s32 prev_page;  // +3048h
    s32 next_page;  // +304Ch
    u8 pad9[0x3068 - 0x3050];
    s32 line_height;  // +3068h
};

// 00450520: shows page `page` of the list panel: the title id from the title picture's frame (when shown),
// the page's frames on the picture part (+134h), placed at 232+150, 178 minus half its size, with the text
// part (+138h) ending 10 above it (else 150 high), in whole lines (+3068h); a page with its own text and
// picture areas (both over 60 x 20) uses those. Then 004500a0 and the prev/next flags.
static void ListPanel_ShowPage(P<ListPanel> self, s32 page) {
    StackBuf rc(16);
    StackBuf text(16);
    if (self->show_title != 0) {
        P<Picture> title = *P<u32>(self->part_title + 0x14);
        self->title_id = *P<u16>(title->frame_table + title->frame * 0x18);
    }
    self->page = page;
    if (P<PanelPart>(self->part_picture)->frames != 0) call_this(0x00454bc0, self->part_picture);
    P<PanelPart>(self->part_picture)->frames = self->pages[self->page].frames;
    call_this(0x00454bf0, self->part_picture);
    P<PanelPart> pic = self->part_picture;
    if (pic->image != 0 && pic->image2 != 0) {
        P<Picture> im = P<PanelPart>(self->part_picture)->image;
        call_import(SetRect, rc.a, 0u, 0u, (u32)im->width, (u32)im->height);
        call_import(OffsetRect, rc.a, 0xe8u, 0u);
        call_import(OffsetRect, rc.a, 0x96u, 0xb2u);
        P<Picture> img = P<PanelPart>(self->part_picture)->image;
        call_import(OffsetRect, rc.a, -(s32)((u32)img->width >> 1), -(s32)((u32)img->height >> 1));
        P<PanelPart>(self->part_picture)->rect = *P<Rect>(rc.a);
        call_import(CopyRect, text.a, P<Rect>(&P<PanelPart>(self->part_text)->rect));
        s32 bottom = P<Rect>(rc.a)->top - 10;
        P<Rect>(text.a)->bottom = bottom - (bottom - P<Rect>(text.a)->top) % self->line_height - 1;
        P<PanelPart>(self->part_text)->rect = *P<Rect>(text.a);
    } else {
        call_import(CopyRect, text.a, P<Rect>(&P<PanelPart>(self->part_text)->rect));
        s32 bottom = P<Rect>(text.a)->top + 0x96;
        P<Rect>(text.a)->bottom = bottom - (bottom - P<Rect>(text.a)->top) % self->line_height - 1;
        P<PanelPart>(self->part_text)->rect = *P<Rect>(text.a);
    }
    if (self->pages[self->page].text_area.right - self->pages[self->page].text_area.left > 0x3c &&
        self->pages[self->page].text_area.bottom - self->pages[self->page].text_area.top > 0x14 &&
        self->pages[self->page].picture_area.right - self->pages[self->page].picture_area.left > 0x3c &&
        self->pages[self->page].picture_area.bottom - self->pages[self->page].picture_area.top > 0x14) {
        call_import(CopyRect, rc.a, P<Rect>(&self->pages[self->page].text_area));
        P<Rect>(rc.a)->bottom -= (P<Rect>(rc.a)->bottom - P<Rect>(rc.a)->top) % self->line_height;
        P<Rect>(rc.a)->bottom--;
        P<PanelPart>(self->part_text)->rect = *P<Rect>(rc.a);
        call_import(CopyRect, rc.a, P<Rect>(&self->pages[self->page].picture_area));
        P<PanelPart>(self->part_picture)->rect = *P<Rect>(rc.a);
    }
    call_this(0x004500a0, self);
    if (self->prev_page == -1) self->has_prev = 0; else self->has_prev = 1;
    if (self->next_page == -1) self->has_next = 0; else self->has_next = 1;
    if (self->has_next != 0) {
        self->next_enabled = 1;
        return;
    }
    self->next_enabled = 0;
}
DECOMP_THISCALL(0x00450520, ListPanel_ShowPage);

struct HelpEntry {  // 3Ch bytes per entry from +164h
    u32 text_id;
    u8 pad[0x38];
};
struct HelpPanel {  // the help panel's fields used to break its text into lines
    u8 pad0[0x138];
    u32 text_box;  // +138h: its rectangle at +4
    u8 pad1[0x164 - 0x13c];
    HelpEntry entries[199];  // +164h
    u8 pad2[0x303c - 0x3008];
    u8 has_text;  // +303Ch
    u8 pad3[3];
    s32 current;  // +3040h
};

struct PaintCtx {  // what a paint call is given: the dc first
    u32 hdc;
};

// 00450850: how many characters of the current entry's text (string 004855E8 table, 00447330)
// fit in `lines` lines of the text box: each line is measured with DrawText (word break, ending
// ellipsis, modify string) and ends at the last space before the cut. -1 when there is no text
// or the rest fits.
static s32 HelpPanel_FitText(P<HelpPanel> self, s32 lines, P<PaintCtx> ctx) {
    if (self->has_text == 0) return -1;
    u32 oldColor = call_import(0x00477060, ctx->hdc, 0xa0c0d1u);
    u32 oldMode = call_import(0x00477064, ctx->hdc, 1);
    u32 oldFont = call_import(0x0047703c, ctx->hdc, G<u32>(0x004855f4));
    StackBuf rc(16);
    StackBuf line(0x200);
    StackBuf full(0x200);
    StackBuf text(0x200);
    *P<u8>(line.a) = G<u8>(0x004851d0);
    mem_set(line.a + 1, 0, 0x1ff);
    *P<u8>(full.a) = G<u8>(0x004851d0);
    mem_set(full.a + 1, 0, 0x1ff);
    *P<u8>(text.a) = G<u8>(0x004851d0);
    mem_set(text.a + 1, 0, 0x1ff);
    call_this(0x00447330, 0x004855e8u, self->entries[self->current].text_id, text.a, 0x200u);
    s32 pos = 0;
    for (s32 i = 0; i < lines; i++) {
        if (i >= 200) break;
        call_import(0x00477354, rc.a, self->text_box + 4);
        str_copy(line.a, text.a + pos);
        str_copy(full.a, text.a + pos);
        u32 len = str_len(line.a);
        call_import(0x00477348, ctx->hdc, line.a, len, rc.a, 0x18810u);
        u32 k = 0;
        if (*P<u8>(line.a) == *P<u8>(full.a)) {
            do {
                k++;
                if ((s32)k > (s32)str_len(line.a)) {
                    call_import(0x0047703c, ctx->hdc, oldFont);
                    call_import(0x00477064, ctx->hdc, oldMode);
                    call_import(0x00477060, ctx->hdc, oldColor);
                    return -1;
                }
            } while (*P<u8>(line.a + k) == *P<u8>(full.a + k));
        }
        while (*P<u8>(line.a + k) != ' ' && k < 0x200) k--;
        pos += k + 1;
    }
    call_import(0x0047703c, ctx->hdc, oldFont);
    call_import(0x00477064, ctx->hdc, oldMode);
    call_import(0x00477060, ctx->hdc, oldColor);
    return pos;
}
DECOMP_THISCALL(0x00450850, HelpPanel_FitText);

// Rect g_004aad14_Rect;
struct Screen4 {
    u8 pad0[8];
    u32 hwnd;           // 08
    u8 pad0c[0x118 - 0xc];
    u32 btn_a;          // 118
    u32 pad11c;
    u32 btn_b;          // 120
    u32 pad124;
    u32 btn_c;          // 128
    u32 pad12c;
    u32 btn_d;          // 130
    u32 btn_e;          // 134
    u8 pad138[0x148 - 0x138];
    u32 btn_f;          // 148
    u8 pad14c;          // 14c
    u8 flag_d;          // 14d
    u8 flag_e;          // 14e
    u8 pad14f[0x158 - 0x14f];
    u32 tool;           // 158
    u8 pad15c[0x3058 - 0x15c];
    u32 timer;          // 3058
    u8 pad305c[0x306c - 0x305c];
    u32 code;           // 306c
    u32 mode;           // 3070
};

// 00450ae0: leaves the screen at ECX: base teardown (00413c10, 00414290(1)), releases the six buttons when
// they were set up, kills the timer, closes the tool at +158h (and its sound), then by mode (+3070h):
// 1, 2, 3 reset one of the three screen objects; any other mode sets the game state to 4, refreshes the
// screen, runs 00456150(0) and, for mode 7 with code 2407h, 0041E120 on 004A9990, then sets the state to 8.
static void Screen4_Leave(P<Screen4> self) {
    call_this(0x00413c10, self);
    self->pad14c = 0;
    call_this(0x00414290, self, 1u);
    if (self->flag_e != 0) {
        call_this(0x00454bc0, self->btn_a);
        call_this(0x00454bc0, self->btn_b);
        call_this(0x00454bc0, self->btn_c);
        call_this(0x00454bc0, self->btn_d);
        if (*P<u32>(self->btn_e + 0x1c) != 0) call_this(0x00454bc0, self->btn_e);
        call_this(0x00454bc0, self->btn_f);
        self->flag_e = 0;
    }
    call_import(0x004772f0, self->hwnd, self->timer);
    if (self->tool != 0) call_this(0x0040eca0, self->tool);
    if (G<u32>(0x004fd3bc) != 0 && self->tool != 0) {
        u32 snd = *P<u32>(self->tool + 0x38);
        if (snd != 0) {
            u32 o = call_this(0x004472b0, 0x004855e8u, snd);
            call_this(0x00448ee0, o);
        }
        call_this(0x0040eca0, self->tool);
    }
    if (self->flag_d == 1) rt_call(0x00407d20, 0u);
    switch (self->mode) {
    default:
        G<u32>(0x004851f4) = 4;
        call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
        call_this(0x00456150, 0x004aad08u, 0u);
        if (self->mode == 7 && self->code == 0x2407) call_this(0x0041e120, 0x004a9990u);
        G<u32>(0x004851f4) = 8;
        return;
    case 3: {
        call_this(0x00425f20, G<u32>(0x004fd380), 0u);
        u32 screen = G<u32>(0x004fd380);
        *P<u32>(screen + 0xec) = 1;
        return;
    }
    case 2: {
        call_this(0x00425f20, G<u32>(0x004fd384), 0u);
        u32 screen = G<u32>(0x004fd384);
        *P<u8>(screen + 0x110) = 0;
        return;
    }
    case 1: {
        call_this(0x00425f20, G<u32>(0x004fd37c), 0u);
        u32 screen = G<u32>(0x004fd37c);
        *P<u8>(screen + 0x5ed) = 0;
        return;
    }
    }
}
DECOMP_THISCALL(0x00450ae0, Screen4_Leave);

// 00450ca0: creates the main window (00413de0, style 86000000) with the icon 65h loaded into
// +154h: a 240h x 170h box whose position comes from 00425a50 of the desktop's client area
// moved by (-30h, -30h). Takes the parent window. True if it was created.
static bool Window_CreateMain(P<u8> self, u32 parent) {
    StackBuf box(0x10);
    StackBuf desk(0x10);
    *P<u32>(self + 0x154) = call_import(0x0047736c, *P<u32>(self + 4), 0x65u);
    call_import(0x00477368, call_import(0x00477364), desk.a);
    *P<s32>(box.a) = 0;
    *P<s32>(box.a + 8) = 0x240;
    *P<s32>(box.a + 4) = 0;
    *P<s32>(box.a + 0xc) = 0x170;
    rt_call(0x00425a50, desk.a, box.a);
    call_import(0x00477374, desk.a, 0xffffffd0u, 0xffffffd0u);
    return call_this<s8>(0x00413de0, self, 0u, parent, *P<s32>(box.a), *P<s32>(box.a + 4),
                         *P<s32>(box.a + 8) - *P<s32>(box.a), *P<s32>(box.a + 0xc) - *P<s32>(box.a + 4), 0u,
                         *P<u32>(self + 0x154), 0u, 0x86000000u, 0u, 1u) ? true : false;
}
DECOMP_THISCALL(0x00450ca0, Window_CreateMain);

// 00450d60: lays out the menu screen: centers the 240h x 170h window on the desktop, then
// places each button / panel rectangle (objects at +118h..+148h, their rects at +4).
static void Menu_Layout(P<u8> self) {
    if (*P<u8>(self + 0x14e) != 0) {
        StackBuf rcBtn(16);
        StackBuf rcPanel(16);
        StackBuf rcWin(16);
        StackBuf rcClient(16);
        call_this(0x004140a0, self);
        call_import(0x00477368, call_import(0x00477364), rcClient.a);
        call_import(0x00477384, rcWin.a, 0u, 0u, 0x240u, 0x170u);
        rt_call(0x00425a50, rcClient.a, rcWin.a);
        P<Rect> w = rcWin.a;
        call_import(0x00477344, *P<u32>(self + 8), 0u, w->left, w->top, w->right - w->left, w->bottom - w->top, 0x90u);
        P<Rect> b = rcBtn.a;
        {
            P<u8> o = *P<u32>(self + 0x118);
            P<u8> img = *P<u32>(o + 0x14);
            call_import(0x00477384, rcBtn.a, 0u, 0u, (u32)*P<u16>(img + 0x14), (u32)*P<u16>(img + 0x16));
            call_import(0x00477374, rcBtn.a, 0xe8u, 0u);
            call_import(0x00477374, rcBtn.a, 0x2au, 0xf4u);
            *P<Rect>(*P<u32>(self + 0x118) + 4) = *b;
        }
        {
            P<u8> o = *P<u32>(self + 0x120);
            P<u8> img = *P<u32>(o + 0x14);
            call_import(0x00477384, rcBtn.a, 0u, 0u, (u32)*P<u16>(img + 0x14), (u32)*P<u16>(img + 0x16));
            call_import(0x00477374, rcBtn.a, 0xe8u, 0u);
            call_import(0x00477374, rcBtn.a, 0x57u, 0xf4u);
            *P<Rect>(*P<u32>(self + 0x120) + 4) = *b;
        }
        {
            P<u8> o = *P<u32>(self + 0x128);
            P<u8> img = *P<u32>(o + 0x14);
            call_import(0x00477384, rcBtn.a, 0u, 0u, (u32)*P<u16>(img + 0x14), (u32)*P<u16>(img + 0x16));
            call_import(0x00477374, rcBtn.a, 0xe8u, 0u);
            call_import(0x00477374, rcBtn.a, 0xdeu, 0xf4u);
            *P<Rect>(*P<u32>(self + 0x128) + 4) = *b;
        }
        call_import(0x00477384, rcBtn.a, 0u, 0u, 0xe8u, 0x130u);
        call_import(0x00477374, rcBtn.a, 0u, 0u);
        *P<Rect>(*P<u32>(self + 0x130) + 4) = *b;
        {
            P<u8> o = *P<u32>(self + 0x148);
            P<u8> img = *P<u32>(o + 0x14);
            call_import(0x00477384, rcBtn.a, 0u, 0u, (u32)*P<u16>(img + 0x14), (u32)*P<u16>(img + 0x16));
            call_import(0x00477374, rcBtn.a, 0xe8u, 0u);
            *P<Rect>(*P<u32>(self + 0x148) + 4) = *b;
        }
        {
            P<u8> o = *P<u32>(self + 0x134);
            if (*P<u32>(o.a + 0x14) && *P<u32>(o.a + 0x18)) {
                call_import(0x00477384, rcPanel.a, 0u, 0u, (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x134) + 0x14) + 0x14), (u32)*P<u16>(*P<u32>(*P<u32>(self + 0x134) + 0x14) + 0x16));
                call_import(0x00477374, rcPanel.a, 0xe8u, 0u);
                call_import(0x00477374, rcPanel.a, 0x96u, 0xb2u);
                P<u8> img2 = *P<u32>(*P<u32>(self + 0x134) + 0x14);
                call_import(0x00477374, rcPanel.a, -(s32)((u32)*P<u16>(img2 + 0x14) >> 1), -(s32)((u32)*P<u16>(img2 + 0x16) >> 1));
                *P<Rect>(*P<u32>(self + 0x134) + 4) = *P<Rect>(rcPanel.a);
            } else {
                call_import(0x00477350, rcPanel.a);
                *P<Rect>(*P<u32>(self + 0x134) + 4) = *P<Rect>(rcPanel.a);
            }
        }
        call_import(0x00477384, rcBtn.a, 0u, 0u, 0xd9u, 0x96u);
        call_import(0x00477374, rcBtn.a, 0xe8u, 0u);
        call_import(0x00477374, rcBtn.a, 0x2au, 0x23u);
        *P<Rect>(*P<u32>(self + 0x138) + 4) = *b;
        call_import(0x00477384, rcBtn.a, 0u, 0u, 0xd9u, 0x14u);
        call_import(0x00477374, rcBtn.a, 0xe8u, 0u);
        call_import(0x00477374, rcBtn.a, 0x2au, 0xau);
        *P<Rect>(*P<u32>(self + 0x13c) + 4) = *b;
        call_import(0x00477384, rcBtn.a, 0u, 0u, 0xd9u, 0x14u);
        call_import(0x00477374, rcBtn.a, 0xe8u, 0u);
        call_import(0x00477374, rcBtn.a, 0x2au, 0x23u);
        call_import(0x00477374, rcBtn.a, 0u, 0x69u);
        *P<Rect>(*P<u32>(self + 0x140) + 4) = *b;
    }
}
DECOMP_THISCALL(0x00450d60, Menu_Layout);
