// obj23_0041e570: object 23 of the game code, functions 0041e570..0041f2b0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 0041e570: constructor of the class with vtable 004779E0: its base (00424af0 with a, 0, 1),
// the members at +534h and +548h (00412620), the vtable, clears +564h, +598h and +5CCh, then
// its setup (0041e6e0 with a, b). The stores in the raw-address form (`self.a + off`) keep the
// vtable store after the setup call's pushes, as the original.
static P<u8> Obj4779e0_Construct(P<u8> self, u32 a, u32 b) {
    base_ctor(0x00424af0, self, a, 0u, 1u);
    member_ctor(0x00412620, self + 0x534);
    member_ctor(0x00412620, self + 0x548);
    *P<u32>(self.a) = 0x004779e0;
    *P<u32>(self.a + 0x564) = 0;
    *P<u32>(self.a + 0x598) = 0;
    *P<u32>(self.a + 0x5cc) = 0;
    call_this(0x0041e6e0, self, a, b);
    return self;
}
DECOMP_CONSTRUCTOR(0x0041e570, Obj4779e0_Construct);

// 0041e600: scalar deleting destructor around 0041e620.
// DECOMP_COMPILER_MADE M_0041e570: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static u32 Obj41e620_Delete(P<u8> self, u32 flags) {
    call_this(0x0041e620, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0041e600, Obj41e620_Delete);

// 0041e620: destructor of the class with vtable 004779E0: frees the three blocks at +564h,
// +598h and +5CCh (clearing each), destroys the members at +548h and +534h (00412660), then
// its base (00424ba0).
static void Obj4779e0_Destroy(P<u8> self) {
    *P<u32>(self) = 0x004779e0;
    if (*P<u32>(self + 0x564) != 0) {
        rt_call(0x00465cd0, *P<u32>(self + 0x564));
        *P<u32>(self + 0x564) = 0;
    }
    if (*P<u32>(self + 0x598) != 0) {
        rt_call(0x00465cd0, *P<u32>(self + 0x598));
        *P<u32>(self + 0x598) = 0;
    }
    if (*P<u32>(self + 0x5cc) != 0) {
        rt_call(0x00465cd0, *P<u32>(self + 0x5cc));
        *P<u32>(self + 0x5cc) = 0;
    }
    member_dtor(0x00412660, self + 0x548);
    member_dtor(0x00412660, self + 0x534);
    base_dtor(0x00424ba0, self);
}
DECOMP_DESTRUCTOR(0x0041e620, Obj4779e0_Destroy);

// ---- 0041e6e0: an object's setup that reads its data file (ifstream, istrstream) ----

// Whether the resource pack (00485600) is open.
static inline bool Pack_IsOpen() { return G<u32>(0x00485600) != 0; }
// 0041e6e0: resets the object's fields (marks +518h and +524h, three slots from +55Ch, the
// block +5FCh, the rectangle +61Ch) and, for a name, names its picture "<dir><name>.bmp" (+48h)
// and loads "<dir><name>.dat": from the resource pack (00485600) through a memory stream
// (00464490) when it holds it, else from the file; each through virtual slot 0Ch and 00424e00,
// the result in +162h. Without a size (+32h, +34h) it takes it from the cells at +16Bh / +16Ch.
static void DataObject_Setup(P<u8> self, u32, u32 name) {
    LocalObjectV file(0x5c, 0xc, 0x00463890, 0x00463a80, 0x00464620);
    self[0x516] = 0;
    self[0x522] = 0;
    mem_set(self + 0x524, 0xff, 10);
    mem_set(self + 0x518, 0xff, 10);
    *P<u8>(self.a + 0x168) = 0;
    *P<u8>(self.a + 0x169) = 0;
    *P<u8>(self.a + 0x16a) = 0;
    *P<s16>(self.a + 0x52e) = 0;
    *P<s16>(self.a + 0x532) = 0;
    *P<s16>(self.a + 0x530) = -1;
    *P<u32>(self.a + 0x5f8) = 0;
    mem_set(self.a + 0x55c, 0, 0x34);
    *P<s32>(self.a + 0x568) = -1;
    *P<s32>(self.a + 0x570) = -1;
    *P<s32>(self.a + 0x57c) = -1;
    mem_set(self.a + 0x590, 0, 0x34);
    *P<s32>(self.a + 0x59c) = -1;
    *P<s32>(self.a + 0x5a4) = -1;
    *P<s32>(self.a + 0x5b0) = -1;
    mem_set(self.a + 0x5c4, 0, 0x34);
    *P<s32>(self.a + 0x5d0) = -1;
    *P<s32>(self.a + 0x5d8) = -1;
    *P<s32>(self.a + 0x5e4) = -1;
    mem_set(self.a + 0x5fc, 0, 0x20);
    call_import(0x00477350, self + 0x61c);
    self[0x62c] = 0;
    self[0x162] = 0;
    if (name != 0) {
        StackBuf path(0x108);
        StackBuf entry_name(0x108);
        StackBuf size(4);
        rt_call(0x00466d60, path.a, 0x0047e368u, 0x004a99c8u, name);
        rt_call(0x00466d60, self + 0x48, 0x0047e35cu, 0x004a99c8u, name);
        if (Pack_IsOpen()) {
            rt_call(0x00466d60, entry_name.a, 0x0047e354u, name);
            u32 entry = call_this(0x0045cd00, 0x00485600u, entry_name.a, size.a);
            if (entry != 0) {
                u32 r = new_object(0x5c, 0x00464490, entry, *P<u32>(size.a), 1u);
                if (r != 0) {
                    self[0x162] = call_virtual<u8>(self, 0xc, r);
                    self[0x162] = self[0x162] && call_this<bool>(0x00424e00, self, r);
                    call_virtual(r + *P<u32>(*P<u32>(r) + 4), 0, 1u);
                }
                rt_call(0x00466c70, entry);
            }
        }
        if (self[0x162] == 0) {
            call_this(0x00463aa0, file.a, path.a, 0x20u, G<u32>(0x00479190));
            if (*P<s32>(*P<u32>(*P<u32>(*P<u32>(file.a) + 4) + file.a + 4) + 0x4c) != -1) {
                self[0x162] = call_virtual<u8>(self, 0xc, file.a);
                self[0x162] = self[0x162] && call_this<bool>(0x00424e00, self, file.a);
                call_this(0x00463b10, file.a);
            }
        }
        s32 unsized = *P<s16>(self + 0x32) == 0 && *P<s16>(self + 0x34) == 0;
        if ((u8)unsized) {
            *P<u16>(self.a + 0x32) = (u16)(self[0x16b] >> 1) << 4;
            *P<s16>(self + 0x34) = (s16)self[0x16c] * 0x10 - 0x10;
        }
    }
}
DECOMP_THISCALL(0x0041e6e0, DataObject_Setup);
#pragma pack(1)
struct Site {
    u8 _0[0x163];
    u8 button_visible;      // +163
    u8 _164[0x169 - 0x164];
    u8 x169;                // +169
    u8 _16a;
    u8 width;               // +16B
    u8 height;              // +16C
    u8 x16d;                // +16D
    u8 _16e[0x4a1 - 0x16e];
    u8 occupancy[1][9];     // +4A1: [column][row]
    u8 _4aa[0x516 - 0x4aa];
    u8 max_employees;       // +516
    u8 _517;
    s16 employees[5];       // +518
    u8 _522_pad[0];
};
struct SiteB {
    u8 _0[0x522];
    u8 x522;                // +522
    u8 _523;
    s16 minifigs[5];        // +524
    s16 rmb_seq;            // +52E
    s16 closed_fs;          // +530
    u8 _532[0x538 - 0x532];
    s32 shift_b;            // +538
    s32 shift_a;            // +53C
    u8 _540[0x54c - 0x540];
    s32 shift_d;            // +54C
    s32 shift_c;            // +550
    u8 _554[0x55c - 0x554];
    u32 insert_seq;         // +55C
    u8 _560[4];
    u32 insert_data;        // +564
    u8 _568[0x590 - 0x568];
    u32 mobile_seq;         // +590
    u8 _594[4];
    u32 mobile_data;        // +598
    u8 _59c[0x5c4 - 0x59c];
    u32 visits;             // +5C4
    u8 _5c8[4];
    u32 visits_data;        // +5CC
    u8 _5d0[0x5f8 - 0x5d0];
    u32 replay_delay;       // +5F8
    u8 _5fc[0x61c - 0x5fc];
    u32 roam[4];            // +61C
    u8 leisure;             // +62C
};
#pragma pack()

// DECOMP_SYMBOLS 340: names the original declared before this function; in this file it matches with
// about 216 to 470 here; with fewer Visual C++ 5.0 adds the shift count to x16d in dl, not al
// 0041e9f0: reads a site's settings from a text stream (operator>> 004649f0) until the end word
// 0047E3CC: occupancy tables, the employee and minifig lists (odd ids of kind 7 are dropped),
// shift times (one line, sscanf "%ld %ld %ld %ld"), sequences and limits. False on an unknown
// key or when the end word is missing.
static bool Site_Read(P<Site> self, P<u8> stream) {
    s32 minifigs = 0;
    StackBuf value(2);
    bool ok = true;
    if (P<SiteB>(self)->insert_data != 0) {
        rt_call(0x00465cd0, P<SiteB>(self)->insert_data);
        P<SiteB>(self)->insert_data = 0;
    }
    if (P<SiteB>(self)->mobile_data != 0) {
        rt_call(0x00465cd0, P<SiteB>(self)->mobile_data);
        P<SiteB>(self)->mobile_data = 0;
    }
    if (P<SiteB>(self)->visits_data != 0) {
        rt_call(0x00465cd0, P<SiteB>(self)->visits_data);
        P<SiteB>(self)->visits_data = 0;
    }
    StackBuf width(2);
    StackBuf height(2);
    StackBuf word(0x108);
    call_this(0x004649f0, stream, word.a);
    while (rt_call(0x00471480, word.a, 0x0047e3ccu) != 0 && (*P<u8>(*P<s32>(*P<u32>(stream) + 4) + stream.a + 8) & 7) == 0) {
        if (rt_call(0x00471480, word.a, 0x0047e5f4u) == 0) {
            call_this(0x0041efa0, self, stream);
        } else if (rt_call(0x00471480, word.a, 0x0047e5e0u) == 0) {
            call_this(0x00464750, call_this<u32>(0x00464750, stream, width.a), height.a);
            self->width = *P<u8>(width.a);
            self->height = *P<u8>(height.a);
            for (s32 row = 0; row < self->height; row++) {
                for (s32 col = 0; col < self->width; col++) {
                    call_this(0x00464750, stream, width.a);
                    self->occupancy[col][row] = *P<u8>(width.a);
                }
            }
        } else if (rt_call(0x00471480, word.a, 0x0047e5d4u) == 0) {
            call_this(0x0041f0c0, self, stream);
        } else if (rt_call(0x00471480, word.a, 0x0047e5ccu) == 0) {
            call_this(0x00464bc0, stream, &P<SiteB>(self)->rmb_seq);
        } else if (rt_call(0x00471480, word.a, 0x0047e5c0u) == 0) {
            call_this(0x00464bc0, stream, &P<SiteB>(self)->closed_fs);
        } else if (rt_call(0x00471480, word.a, 0x0047e5b0u) == 0) {
            call_this(0x004646c0, stream, &P<SiteB>(self)->replay_delay);
        } else if (rt_call(0x00473e70, word.a, 0x0047e5a8u, 4u) == 0) {
            call_this(0x00464750, stream, value.a);
            P<SiteB>(self)->x522 = *P<u8>(value.a);
            if (*P<u8>(value.a) > 5) P<SiteB>(self)->x522 = 5;
        } else if (rt_call(0x00471480, word.a, 0x0047e594u) == 0) {
            call_this(0x00464750, stream, value.a);
            P<SiteB>(self)->leisure = *P<u8>(value.a);
        } else if (rt_call(0x00471480, word.a, 0x0047e584u) == 0) {
            call_this(0x00464750, stream, value.a);
            self->max_employees = *P<u8>(value.a);
            if (*P<u8>(value.a) > 5) self->max_employees = 5;
        } else if (rt_call(0x00471480, word.a, 0x0047e570u) == 0) {
            for (s32 i = 0; i < 5; i++) {
                call_this(0x00464bc0, stream, &self->employees[i]);
                if (rt_call<u8>(0x00446030, (s32)self->employees[i]) == 7 && self->employees[i] != -1 && self->employees[i] % 2 != 0)
                    self->employees[i] = -1;
            }
        } else if (rt_call(0x00471480, word.a, 0x0047e55cu) == 0) {
            for (s32 i = 0; i < 5; i++) {
                call_this(0x00464bc0, stream, &P<SiteB>(self)->minifigs[i]);
                if (rt_call<u8>(0x00446030, (s32)P<SiteB>(self)->minifigs[i]) == 7 && P<SiteB>(self)->minifigs[i] != -1 && P<SiteB>(self)->minifigs[i] % 2 != 0)
                    P<SiteB>(self)->minifigs[i] = -1;
                if (P<SiteB>(self)->minifigs[i] != -1) minifigs++;
            }
        } else if (rt_call(0x00471480, word.a, 0x0047e554u) == 0) {
            P<u8> ios = stream + *P<s32>(*P<u32>(stream) + 4);
            if (*P<s32>(ios + 0x34) < 0) rt_call(0x00464d90, ios + 0x38);
            *P<u32>(stream + 4) += 1;
            call_this(0x00464c70, stream, word.a, 0x104u, 0xau);
            ios = stream + *P<s32>(*P<u32>(stream) + 4);
            if (*P<s32>(ios + 0x34) < 0) rt_call(0x00464da0, ios + 0x38);
            rt_call(0x00467490, word.a, 0x0047e544u, &P<SiteB>(self)->shift_a, &P<SiteB>(self)->shift_b, &P<SiteB>(self)->shift_c, &P<SiteB>(self)->shift_d);
        } else if (rt_call(0x00471480, word.a, 0x0047e538u) == 0) {
            call_this(0x004646c0, call_this<u32>(0x004646c0, stream, &P<SiteB>(self)->roam[0]), &P<SiteB>(self)->roam[1]);
            call_this(0x004646c0, call_this<u32>(0x004646c0, stream, &P<SiteB>(self)->roam[2]), &P<SiteB>(self)->roam[3]);
        } else if (rt_call(0x00471480, word.a, 0x0047e528u) == 0) {
            call_this(0x00464750, stream, value.a);
            self->button_visible = *P<u8>(value.a);
        } else if (rt_call(0x00471480, word.a, 0x0047e51cu) == 0) {
            call_this(0x0041f2b0, self, stream, &P<SiteB>(self)->insert_seq);
        } else if (rt_call(0x00471480, word.a, 0x0047e510u) == 0) {
            call_this(0x0041f2b0, self, stream, &P<SiteB>(self)->mobile_seq);
        } else if (rt_call(0x00471480, word.a, 0x0047e504u) == 0) {
            call_this(0x0041f2b0, self, stream, &P<SiteB>(self)->visits);
        } else {
            ok = false;
        }
        call_this(0x004649f0, stream, word.a);
    }
    if (rt_call(0x00471480, word.a, 0x0047e3ccu) != 0) ok = false;
    self->x16d = (u8)((self->x169 * 15 + self->height) << 4);
    if (minifigs == 0) P<SiteB>(self)->x522 = 0;
    return ok;
}
DECOMP_THISCALL(0x0041e9f0, Site_Read);

struct GridData {
    u8 pad0[0x168];
    u8 w, h, d;
    u8 pad1[3];
    u8 cells[13][9][7];  // +16Eh: [x][y][z]
};
// 0041efa0: reads a grid from the stream: width, height and depth bytes, then width*height*depth cells
// (x stride 3Fh, y stride 7, z stride 1 from +16Eh, cleared first). The read target `ww` lands in the
// dead stream-argument slot, as the original's does.
static bool Grid_Read(P<GridData> self, u32 s) {
    u16 hh, dd, ww;
    call_this(0x00464750, call_this(0x00464750, call_this(0x00464750, s, &ww), &hh), &dd);
    self->w = (u8)ww;
    self->h = (u8)hh;
    self->d = (u8)dd;
    mem_set((u32)self + 0x16e, 0, 0x333);  // the cells
    for (s32 z = 0; z < self->d; z++) {
        for (s32 y = 0; y < self->h; y++) {
            for (s32 x = 0; x < self->w; x++) {
                call_this(0x00464750, s, &ww);
                self->cells[x][y][z] = (u8)ww;
            }
        }
    }
    return true;
}
DECOMP_THISCALL(0x0041efa0, Grid_Read);

struct RangeObj {
    u8 pad0[0x169];
    u8 b169;
    u8 pad1[1];
    u8 b16b, b16c;
    u8 pad2[0x5fc - 0x16d];
    s32 r[8];
};

// DECOMP_SYMBOLS 2: names the original declared before 0041f0c0
// 0041f0c0: reads four 16-bit codes from the stream and turns each into a start/end pair (+5FCh..):
// 0 = none (-1), 1..3 = a number of tiles (code 2 on the first and second is a half size) scaled by the
// block sizes at +16Bh and +16Ch, other values are used as they are.
static u8 Range_Read(P<RangeObj> self, u32 stream) {
    u32 lc, l8, l4;
    call_this(0x00464750, call_this(0x00464750, call_this(0x00464750, call_this(0x00464750, stream, PARAM_ADDR(stream, 0)), PARAM_ADDR(lc, 0)), PARAM_ADDR(l8, 0)), PARAM_ADDR(l4, 0));
    self->r[0] = -1;
    self->r[1] = -1;
    self->r[2] = -1;
    self->r[3] = -1;
    self->r[4] = -1;
    self->r[5] = -1;
    self->r[6] = -1;
    self->r[7] = -1;
    if ((u16)stream > 0) {
        self->r[0] = 0;
        u32 v;
        if ((s16)stream == 2) v = (s32)(self->b16c * 0x20) / 4;
        else v = stream & 0xffff;
        self->r[1] = v;
    }
    if ((u16)lc > 0) {
        if ((s16)lc == 2) {
            lc = (s32)(self->b16b * 0x20) / 4;
            self->r[2] = lc;
            self->r[3] = self->b16c * 0x10 - 1;
        } else {
            lc = lc & 0xffff;
            self->r[2] = lc;
            self->r[3] = self->b16c * 0x10 - 1;
        }
    }
    if ((u16)l8 > 0) {
        if ((u16)l8 < 4) {
            self->r[4] = self->b16b * 0x10 - 1;
            self->r[5] = (s32)(self->b16c * (u32)(u16)l8 * 0x10) / 4;
        } else {
            self->r[4] = self->b16b * 0x10 - 1;
            self->r[5] = (u16)l8;
        }
    }
    if ((u16)l4 > 0) {
        if ((u16)l4 < 4) {
            self->r[6] = (s32)(self->b16b * (u32)(u16)l4 * 0x10) / 4;
            self->r[7] = (self->b16c - self->b169) * 0x10;
            return 1;
        }
        lc = (self->b16c - self->b169) * 0x10;
        self->r[6] = (u16)l4;
        self->r[7] = lc;
    }
    return 1;
}
DECOMP_THISCALL(0x0041f0c0, Range_Read);

struct DescObj {
    u8 pad0[4];
    u32 count;
    u32 items;
    s32 kind;
    u16 f10;
    u8 pad1[2];
    s32 link;
    u16 f18;
    u8 pad2[2];
    u32 f1c;
    u32 f20;
    u16 f24;
    u8 pad3[2];
    s32 f28;
    u32 f2c;
    u32 f30;
};

// 0041f2b0: reads one descriptor record from the stream; link and kind must name known resource types.
static u8 Desc_Read(u32 stream, P<DescObj> obj) {
    s8 flag;
    StackBuf name(0x108);
    if (obj == 0) return 0;
    call_this(0x00464f70, call_this(0x00464f70, stream, obj), &obj->count);
    if (0 < obj->count && obj->count < 0x2d) {
        obj->items = rt_call(0x00465ce0, obj->count << 2);
        if (obj->items != 0) {
            for (u32 i = 0; i < obj->count; i++) call_this(0x004646c0, stream, obj->items + i * 4);
            goto next;
        }
    }
    obj->count = 0;
next:
    call_this(0x004649f0, stream, name.a);
    call_this(0x004646c0, stream, &obj->kind);
    call_this(0x00464bc0, stream, &obj->f10);
    call_this(0x004646c0, stream, &obj->link);
    call_this(0x00464bc0, stream, &obj->f18);
    call_this(0x004646c0, stream, &obj->f1c);
    call_this(0x004646c0, stream, &obj->f20);
    call_this(0x00464bc0, stream, &obj->f24);
    call_this(0x00464ef0, stream, PARAM_ADDR(flag, 0));
    call_this(0x004646c0, stream, &obj->f2c);
    call_this(0x004646c0, stream, &obj->f30);
    obj->f28 = flag;
    if (obj->kind > 0 && (u8)rt_call(0x00446030, obj->kind) != 2 && (u8)rt_call(0x00446030, obj->kind) != 4 &&
        (u8)rt_call(0x00446030, obj->kind) != 0xd && (u8)rt_call(0x00446030, obj->kind) != 0xc) {
        obj->link = -1;
    }
    if (obj->link > 0 && (u8)rt_call(0x00446030, obj->link) != 7) obj->link = -1;
    return 1;
}
DECOMP_STDCALL(0x0041f2b0, Desc_Read);
