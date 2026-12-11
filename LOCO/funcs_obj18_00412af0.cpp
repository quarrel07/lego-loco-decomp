// obj18_00412af0: object 18 of the game code, functions 00412af0..00412ee0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"


// 00412af0: appends an item at the end of the singly linked list (node: item at +0, next at +4) whose head is
// at +124h.
static void ItemList_Append(P<u8> self, u32 item) {
    u32 last = 0;
    u32 n = *P<u32>(self + 0x124);
    while (n) {
        last = n;
        n = *P<u32>(n + 4);
    }
    u32 node = rt_call(0x00465ce0, 8);
    if (last)
        *P<u32>(last + 4) = node;
    else
        *P<u32>(self + 0x124) = node;
    *P<u32>(node) = item;
    *P<u32>(node + 4) = 0;
}
DECOMP_THISCALL(0x00412af0, ItemList_Append);

struct ListedItem {  // an item kept in the list: kind at +78h, id at +7Ah
    u8 pad0[0x78];
    u8 kind;  // +78h
    u8 pad79;
    u16 id;  // +7Ah
};
struct ItemNode {  // a list node: the item and the next node
    P<ListedItem> item;
    P<ItemNode> next;  // +4
};
struct ItemListOwner {
    u8 pad0[0x124];
    P<ItemNode> head;  // +124h
};

// 00412b50: removes the first list item (list head at +124h) whose word at +7A equals id and whose byte at +78
// equals kind; frees the node. True when one was removed.
static bool ItemList_Remove(P<ItemListOwner> self, u32 id, u8 kind) {
    P<ItemNode> prev = 0u;
    bool ok = false;
    for (P<ItemNode> n = self->head; n != 0; n = n->next) {
        P<ListedItem> item = n->item;
        if (item->id == id && item->kind == kind) {
            P<ItemNode> next = n->next;
            if (prev != 0) {
                prev->next = next;
                rt_call(0x00465cd0, n);
            } else {
                self->head = next;
                rt_call(0x00465cd0, n);
            }
            ok = true;
            break;
        }
        prev = n;
    }
    return ok;
}
DECOMP_THISCALL(0x00412b50, ItemList_Remove);

struct Obj477894 {
    u32 vtable;
    u8 pad04[0x20];
    u32 words[24];   // 24
    u32 rect[4];     // 84
    u32 f94;         // 94
    u32 f98;         // 98
    u32 f9c;         // 9C
    u8 padA0[8];
    u32 fa8;         // A8
    u32 fac;         // AC
    u8 padB0[4];
    u8 fb4;          // B4
};

// 00412bd0: clears the fields of the object with vtable 00477894 (+94, +B4, +98, +9C, +A8, +AC, +84..+90) and
// the 24 words at +24.
static P<Obj477894> Obj477894_Init(P<Obj477894> self) {
    *P<u32>(self) = 0x00477894;
    self->f94 = 0;
    self->fb4 = 0;
    self->f98 = 0;
    self->f9c = 0;
    self->fa8 = 0;
    self->fac = 0;
    mem_set(P<u32>(&self->rect[0]), 0, 16);
    mem_set(P<u32>(&self->words[0]), 0, 0x60);
    return self;
}
DECOMP_THISCALL(0x00412bd0, Obj477894_Init);

// 00412c20: sets vtable 00477894, runs 00412ee0(0); frees when bit 0 of flags is set.
static u32 Obj477894_Delete(P<u8> self, u32 flags) {
    *P<u32>(self) = 0x00477894;
    call_this(0x00412ee0, self, 0);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00412c20, Obj477894_Delete);

// 00412c50 Mixer_Open: no stand-in.
// The 100 stores written around the 0x14/0x28 stores (range8, range4, range18 first, range14 last), so the 100
// constant (EAX) is live across them and they take ECX/EDX; the count is read once by the guard (a scratch in
// EAX), `u32 i = 0;` before the guard and `off = 0` inside it, as the original.
// DECOMP_FUNCS 1: as a file's first function each return gets its own epilogue (as it does right after a try/catch); the original's
// neighbors were plain functions.

// ---- 00412c50: `new[]` of objects with a constructor and destructor ----

// The sound mixer: volume and pan ranges (+4h..+20h), the device capabilities (+24h, 60h
// bytes), the chosen device's GUID (+84h), the voice count (+94h), the voices (+98h, 3Ch
// bytes each), a slot per voice (+9Ch), DirectSound (+A8h) and its primary buffer (+ACh).
// A voice: 3Ch bytes (built by 0040ec30, destroyed by 0040eca0).
struct Voice {
    u8 data[0x3c];
};
struct SoundMixer {
    u32 vtbl;
    s32 range4, range8, rangeC, range10;
    s32 range14, range18, range1c, range20;
    u32 caps[0x18];
    u8 guid[0x10];
    u32 count;  // 94
    P<Voice> voices;  // 98
    u32 slots;  // 9C
    u32 xa0, xa4;
    u32 dsound;  // A8
    u32 primary;  // AC
    u32 xb0;
};
// DirectSound's buffer description and wave format.
struct BufferDesc {
    u32 size, flags, bytes, reserved, format;
};
#pragma pack(1)
struct WaveFormat {
    u16 tag, channels;
    u32 rate, bytes_per_sec;
    u16 align, bits, extra;
};
#pragma pack()
// 00412c50: opens DirectSound for `count` voices on window `hwnd`: releases what it held
// (00412ee0), takes the device that the setting "Sound/SelectBestDevice" picks by enumeration
// (00412fb0) or the default one (then reads its capabilities), sets the cooperative level
// (priority), makes the primary buffer and sets its format (22050 Hz, 16-bit stereo). Then
// builds the voices: at least `count`, or the device's free hardware buffers - 1 when the
// capabilities report some and the device isn't emulated; each voice reset (0040ec70) and given
// the ranges (0040f040). False when DirectSound fails.
// DECOMP_PLAIN
static bool Mixer_Open(P<SoundMixer> self, u32 count, u32 hwnd) {
    u8 best = 1;
    call_this(0x00412ee0, self, *P<u32>(G<u32>(0x004aa4a0) + 8));
    if (G<u32>(0x004a9eec) != 0) best = call_this<u8>(0x00452d60, G<u32>(0x004a9eec), 0x0047e2c0u, 0x0047e428u, 1u);
    if (best != 0) {
        rt_call(0x004637e4, 0x00412fb0u, self);
        if (rt_call(0x004637de, P<u8>(&self->guid[0]), P<u32>(&self->dsound), 0u) != 0) return false;
    } else {
        if (rt_call(0x004637de, 0u, P<u32>(&self->dsound), 0u) != 0) return false;
        mem_set(P<u32>(&self->caps[0]), 0, 0x60);
        self->caps[0] = 0x60;
        call_iface(self->dsound, 0x10, P<u32>(&self->caps[0]));
    }
    if (call_iface(self->dsound, 0x18, hwnd, 2u) != 0) return false;
    StackVar<BufferDesc> desc;
    P<BufferDesc> d(desc.a);
    mem_set(d, 0, 0x14);
    u32 ds = self->dsound;
    d->size = 0x14;
    d->flags = 1;
    s32 hr = call_iface(ds, 0xc, desc.a, P<u32>(&self->primary), 0u);
    if (hr == 0) {
        u32 primary = self->primary;
        StackVar<WaveFormat> format;
        P<WaveFormat> f(format.a);
        f->tag = 1;
        f->channels = 2;
        f->rate = 0x5622;
        f->bytes_per_sec = 0x15888;
        f->align = 4;
        f->bits = 0x10;
        f->extra = 0;
        call_iface(primary, 0x38, format.a);
    }
    if ((self->caps[1] & 0x20) == 0 && self->caps[9] > 0u) {
        u32 n = self->caps[9] - 1;
        if (count > n) n = count;
        self->count = n;
    } else {
        self->count = count;
    }
    self->voices = new_array(0x3c, self->count, 0x0040ec30u, 0x0040eca0u);
    self->slots = rt_call(0x00465ce0, self->count << 2);
    self->range8 = 100;
    self->range4 = 100;
    self->range18 = 100;
    self->range10 = 0x14;
    self->rangeC = 0x28;
    self->range20 = 0x14;
    self->range1c = 0x28;
    self->range14 = 100;
    u32 i = 0;
    if (self->count > 0) {
        u32 off = 0;
        do {
            P<u32>(self->slots)[i] = 0;
            call_this(0x0040ec70, off + self->voices.a);
            call_this(0x0040f040, off + self->voices.a, self->range10, self->rangeC, self->range8, self->range4);
            i++;
            off += 0x3c;
        } while (i < self->count);
    }
    self->xb0 = 0;
    self->xa0 = 0;
    self->xa4 = 0;
    return true;
}
DECOMP_THISCALL(0x00412c50, Mixer_Open);

struct Elem3c {
    u8 data[0x3c];
};
#ifdef __clang__
typedef P<Elem3c> Elem3cRef;
#else
typedef Elem3c* Elem3cRef;
#endif
struct Holder {
    u8 pad0[0x94];
    u32 count;        // 94
    Elem3cRef items;  // 98
    u32 block;        // 9C
    u8 pad1[0xa8 - 0xa0];
    u32 objA8;        // A8
    u32 objAC;        // AC
};

// 00412ee0: frees what the object holds: the 3Ch-byte entries at +98h (count +94h; each
// cleaned up with 0040eca0, then the array deleted), the block at +9Ch, and the interfaces
// at +ACh (Release) and +A8h (method 18h with `arg` and 1, then Release).
static void Holder_Free(P<Holder> self, u32 arg) {
    if (self->items != 0) {
        for (u32 i = 0; i < self->count; i++)
            call_this(0x0040eca0, self->items + i);
        delete_array(self->items, 0x3c, 0x0040eca0);
        self->items = 0;
    }
    if (self->block != 0) {
        rt_call(0x00465cd0, self->block);
        self->block = 0;
    }
    if (self->objAC != 0) {
        call_iface(self->objAC, 8);
        self->objAC = 0;
    }
    if (self->objA8 != 0) {
        call_iface(self->objA8, 0x18, arg, 1u);
        call_iface(self->objA8, 8);
        self->objA8 = 0;
    }
}
DECOMP_THISCALL(0x00412ee0, Holder_Free);
