// obj19_00412fb0: object 19 of the game code, functions 00412fb0..00415900; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

struct Guid16 { u32 d[4]; };
struct SoundCaps {
    u32 size;   // +0: 60h
    u32 flags;  // +4
    u8 rest[0x58];
};
struct SoundPick {
    u8 pad0[0x24];
    SoundCaps caps;  // +24h: the best device's capabilities
    Guid16 id;       // +84h: its id
};
// 00412fb0: DirectSound enumeration callback: for the device with id `guid` (when both it and the
// context exist) creates the device (004637de), reads its capabilities (virtual 10h, 60h bytes)
// and, when its flags beat the best seen (the 40h flag, else a larger value), keeps the
// capabilities and the id in the context. Releases the device (virtual 8) and returns 1.
static u32 Sound_EnumCallback(u32 guid, u32 desc, u32 module, P<SoundPick> pick) {
    P<Guid16> id = guid;
    if (guid != 0 && pick != 0u) {
        guid = 0;
        rt_call(0x004637de, id, PARAM_ADDR(guid, 0), 0u);
        if (guid != 0) {
            StackBuf caps(0x60);
            mem_set(caps.a, 0, 0x60);
            *P<u32>(caps.a) = 0x60;
            if (call_iface(guid, 0x10, caps.a) == 0) {
                u32 flags = P<SoundCaps>(caps.a)->flags;
                if (((flags & 0x40) != 0 && (pick->caps.flags & 0x40) == 0) || flags > pick->caps.flags) {
                    pick->caps = *P<SoundCaps>(caps.a);
                    pick->id = *id;
                }
            }
            call_iface(guid, 8);
        }
    }
    return 1;
}
DECOMP_STDCALL(0x00412fb0, Sound_EnumCallback);



// 00413070: forwards its three arguments to the object at +0A8 through its virtual slot 0Ch (an interface call:
// the object is the first stack argument); -1 when there is none.
static s32 Obj_ForwardSlot0C(P<u8> self, u32 a, u32 b, u32 c) {
    u32 target = *P<u32>(self + 0xa8);
    if (target) return call_import((*P<u32>(target) + 0xc), target, a, b, c);
    return -1;
}
DECOMP_THISCALL(0x00413070, Obj_ForwardSlot0C);

struct ElemArray {
    u8 pad000[0x4];
    Rect full_rect;  // 4
    Rect work_rect;  // 14
    u8 pad024[0x70];
    u32 count;  // 94
    u32 elems;  // 98
    u8 pad09c[0x4];
    u32 pair_a;  // A0
    u32 pair_b;  // A4
    u8 pad0a8[0xc];
    u8 cleared;  // B4
};
// 004130a0: stores the pair (a, b) at +A0 / +A4 and runs 0040ef00(a, b) on every element (0x3C bytes each).
static void ElemArray_SetPair(P<ElemArray> self, u32 a, u32 b) {
    self->pair_a = a;
    self->pair_b = b;
    for (u32 i = 0; i < self->count; i++) call_this(0x0040ef00, self->elems + i * 0x3c, a, b);
}
DECOMP_THISCALL(0x004130a0, ElemArray_SetPair);

// 004130f0: runs 0040eca0 on each element for which 0040eeb0 is true.
static void ElemArray_ResetActive(P<u8> self) {
    for (u32 i = 0; i < *P<u32>(self + 0x94); i++) {
        if (call_this<bool>(0x0040eeb0, *P<u32>(self + 0x98) + i * 0x3c)) call_this(0x0040eca0, *P<u32>(self + 0x98) + i * 0x3c);
    }
}
DECOMP_THISCALL(0x004130f0, ElemArray_ResetActive);

// 00413140: runs 0040eca0 on each of the +94h elements (0x3C bytes each, array at +98h).
static void ElemArray_ResetAll(P<u8> self) {
    for (u32 i = 0; i < *P<u32>(self + 0x94); i++) call_this(0x0040eca0, *P<u32>(self + 0x98) + i * 0x3c);
}
DECOMP_THISCALL(0x00413140, ElemArray_ResetAll);

// 00413180: looks up arg in table 004855E8 (004472b0) and calls 00413210 with the screen size 004AAD2C/30.
static void Obj_Open(P<u8> self, u32 arg) {
    u32 r = call_this(0x004472b0, 0x004855e8, arg);
    call_this(0x00413210, self, r, 0, G<u32>(0x004aad2c), G<u32>(0x004aad30), 4, 0);
}
DECOMP_THISCALL(0x00413180, Obj_Open);


// 004131c0: like 00413180 with a previous object: when arg2 and the object it points to exist, runs 0040eca0
// on that object first; then looks arg1 up in table 004855E8 (004472b0) and calls 00413210 with the screen
// size 004AAD2C/30.
static void Obj_Reopen(P<u8> self, u32 arg, u32 prev) {
    if (prev && *P<u32>(prev)) call_this(0x0040eca0, *P<u32>(prev));
    u32 r = call_this(0x004472b0, 0x004855e8, arg);
    call_this(0x00413210, self, r, prev, G<u32>(0x004aad2c), G<u32>(0x004aad30), 4, 0);
}
DECOMP_THISCALL(0x004131c0, Obj_Reopen);
// The functions from 00413210 on.
// 00413210 Mixer_Play (797 B): the oldest-slot search is three nested tests, each with its own
// `slot = m` (one `||` condition makes VC5 strength-reduce slot * 3Ch into its own induction variable), the
// records read as self->slots[..] (the base load lands after the loop's entry test), and the next time
// summed from a named `now`.
struct SoundSlot {  // 3Ch bytes
    u32 f0;
    u8 looped;  // +4
    u8 pad0[3];
    u32 length;  // +8
    u32 fc;
    s32 state;  // +10h
    u8 pad1[0x38 - 0x14];
    s32 owner;  // +38h
};
struct SoundOwner {
    u32 f0;
    s32 id;  // +4
    u8 pad0[0x10 - 8];
    s32 interval;  // +10h
    s32 next_time;  // +14h
    u8 pad1[0x124 - 0x18];
    u32 limit;  // +124h
};
struct SoundMixer {
    u8 pad0[0x94];
    u32 count;  // +94h
    P<SoundSlot> slots;  // +98h
    P<u32> ages;  // +9Ch
    u8 pad1[0xa8 - 0xa0];
    u32 device;  // +A8h
};

static inline P<SoundSlot> SlotAt(P<SoundMixer> self, u32 i) { return P<SoundSlot>(i * sizeof(SoundSlot) + (u32)self->slots); }

// 00413210: plays a sound for `owner` on a free slot: counts the owner's slots still playing
// (0040EEB0 false; finished ones are marked 4) and gives up at the owner's limit or before its next
// time. An owner with an id reuses its own finished slot (restart with the new settings); else takes
// an unused slot (0040EEA0), a finished one, or the oldest shorter than `length`, starts it there
// (0040ED20) and, when it plays (state 2), stores its handle in `out` and sets the owner's next time.
static void Mixer_Play(P<SoundMixer> self, P<SoundOwner> owner, P<u32> out, u32 a, u32 b, u32 length, u8 looped) {
    s32 slot = -1;
    if (self->slots == 0 || owner == 0) return;
    s32 id = owner->id;
    u8 busy = 0;
    for (u32 i = 0; i < self->count; i++) {
        if (SlotAt(self, i)->owner == id) {
            if (call_this<bool>(0x0040eeb0, SlotAt(self, i))) SlotAt(self, i)->state = 4;
            else busy++;
        }
    }
    if (busy >= owner->limit) return;
    if (G<s32>(0x004a99b4) < owner->next_time) return;
    if (owner->id >= 0) {
        for (u32 j = 0; j < self->count; j++) {
            if (slot != -1) break;
            if (SlotAt(self, j)->owner == owner->id && call_this<bool>(0x0040eeb0, SlotAt(self, j))) {
                slot = j;
                SlotAt(self, j)->state = 4;
            }
        }
        if (slot != -1) {
            call_this(0x0040ecf0, SlotAt(self, slot));
            call_this(0x0040ef20, SlotAt(self, slot), a, b);
            call_this(0x0040f070, SlotAt(self, slot), length);
            SlotAt(self, slot)->looped = looped;
            call_this(0x0040ee20, SlotAt(self, slot));
            call_this(0x0040ed10, SlotAt(self, slot), out);
            return;
        }
    }
    for (u32 k = 0; k < self->count; k++) {
        if (slot != -1) break;
        if (call_this<bool>(0x0040eea0, SlotAt(self, k))) {
            slot = k;
            break;
        }
    }
    for (u32 n = 0; n < self->count; n++) {
        if (slot != -1) break;
        if (call_this<bool>(0x0040eeb0, SlotAt(self, n))) {
            SlotAt(self, n)->state = 4;
            slot = n;
            break;
        }
    }
    if (slot == -1) {
        for (u32 m = 0; m < self->count; m++) {
            if (self->slots[m].length <= length) {
                if (slot == -1) slot = m;
                else if (self->slots[m].length < self->slots[slot].length) slot = m;
                else if (self->ages[m] < self->ages[slot]) slot = m;
            }
        }
    }
    if (slot != -1) {
        call_this(0x0040eca0, SlotAt(self, slot));
        call_this(0x0040ed20, SlotAt(self, slot), self->device, owner, a, b, length, (s8)looped);
        if (SlotAt(self, slot)->state == 2) {
            call_this(0x0040ed10, SlotAt(self, slot), out);
            s32 interval = owner->interval;
            if (interval > 0) { s32 now = G<s32>(0x004a99b4); owner->next_time = now + interval; }
        } else {
            call_this(0x0040eca0, SlotAt(self, slot));
        }
    } else {
        if (out != 0) *out = 0;
    }
}
DECOMP_THISCALL(0x00413210, Mixer_Play);

// An array of 3Ch-byte elements with the rectangle they are applied with.
struct ElemArray_ra {
    u8 pad000[0x4];
    Rect full_rect;  // +4
    Rect work_rect;  // +14h, right after full_rect
    u8 pad024[0x70];
    u32 count;  // +94h
    u32 elems;  // +98h
    u8 pad09c[0x18];
    u8 cleared;  // +B4h
};

// 00413530: sets the flag at +B4h and the working rectangle (zeros when the flag is set, else a copy of the
// full rectangle), then runs 0040f040 with it on each element (3Ch bytes each, array at +98h).
// Both rectangles are reached through the one pointer `w` (w[-1] is full_rect): the original loads three
// fields before the first store, which it only does when loads and stores go through the same pointer.
static void ElemArray_SetFlagAndApply(P<ElemArray_ra> self, u8 flag) {
    ElemArray_ra* e = self.n();
    e->cleared = flag;
    Rect* w = &e->work_rect;
    if (flag != 0) {
        w->top = 0;
        w->right = 0;
        w->bottom = 0;
        w->left = 0;
    } else {
        w->top = w[-1].top;
        w->right = w[-1].right;
        w->bottom = w[-1].bottom;
        w->left = w[-1].left;
    }
    for (u32 i = 0; i < e->count; i++)
        call_this(0x0040f040, e->elems + i * 0x3c, w->bottom, w->right, w->top, w->left);
}
DECOMP_THISCALL(0x00413530, ElemArray_SetFlagAndApply);


struct ElemArray2 {  // the element array of an earlier source file (0x3C-byte elements)
    u8 pad000[0x4];
    Rect full_rect;  // 4
    Rect work_rect;  // 14
    u8 pad024[0x70];
    u32 count;  // 94
    u32 elems;  // 98
    u8 pad09c[0x18];
    u8 cleared;  // B4
};

// 004135b0: clears +18..+20 when flag is set, else (when +B4 is clear) copies +08..+10 there;
// then applies 0040f040 with the working rectangle to each element.
// DECOMP_PLAIN self
static void ElemArray_UpdateAndApply(P<ElemArray2> self, u8 flag) {
    if (flag != 0) {
        self->work_rect.top = 0;
        self->work_rect.right = 0;
        self->work_rect.bottom = 0;
    } else if (self->cleared == 0) {
        self->work_rect.top = self->full_rect.top;
        self->work_rect.right = self->full_rect.right;
        self->work_rect.bottom = self->full_rect.bottom;
    }
    for (u32 i = 0; i < self->count; i++) {
        u32 elems = self->elems;
        call_this(0x0040f040, elems + i * 0x3c, self->work_rect.bottom, self->work_rect.right, self->work_rect.top, self->work_rect.left);
    }
}
DECOMP_THISCALL(0x004135b0, ElemArray_UpdateAndApply);

// The object of 00413630: four values at +4h to +10h, a mode byte at +B4h.
struct BoundsObj {
    u32 vtable;
    u32 f4, f8, fc, f10;  // +4
    u8 pad14[0xb4 - 0x14];
    u8 mode;  // +B4h
};

// 00413630: stores its four arguments at +10h, +0Ch, +8 and +4 (the last first) and runs 00413530
// with the mode byte at +B4h.
static void BoundsObj_Set(P<BoundsObj> self, u32 a, u32 b, u32 c, u32 d) {
    self->f4 = d;
    self->f8 = c;
    self->fc = b;
    self->f10 = a;
    call_this(0x00413530, self, (s8)self->mode);
}
DECOMP_THISCALL(0x00413630, BoundsObj_Set);

// ---- 00413660: a try/catch around reads from a stream made by `new` ----

// What 00413660 fills: the wave format (+4h, at most 12h bytes), the data size (+18h) and the
// data (+1Ch, malloc'd).
struct WaveData {
    u32 x0;
    u8 format[0x14];  // 4
    s32 size;  // 18
    u32 data;  // 1C
};
// A RIFF chunk header as 00413980 finds it: id, size, and the form type of a RIFF chunk.
struct RiffChunk {
    u32 id;
    s32 size;
    u32 type;
    u32 rest[2];
};
// Whether the resource pack (00485600) is open.
static inline bool WavePack_IsOpen() { return G<u32>(0x00485600) != 0; }
// Reads n bytes from the stream into buf (00463810) unless buf is 0, the stream has failed or n
// isn't positive; the count read (+8), else 0.
static inline s32 Stream_ReadAll(u32 stream, u32 buf, s32 n) {
    if (buf != 0 && (*P<u8>(*P<u32>(*P<u32>(stream) + 4) + stream + 8) & 4) == 0 && n > 0) {
        call_this(0x00463810, stream, buf, n);
        return *P<s32>(stream + 8);
    }
    return 0;
}
// 00413660: loads the wave file `name` into `wave`: from the resource pack through a memory
// stream (00464490) when it holds it, else from the file (ifstream 00463890, mode A1h). Checks the
// RIFF/WAVE header and finds the "fmt " and "data" chunks (00413980); 0, or the error thrown:
// E101h (not a wave), E102h (a short read), E000h (no memory). -1 without `wave`.
static s32 Wave_Load(P<u8> name, P<WaveData> wave) {
    u32 file = 0;
    u32 mem = 0;
    u32 entry = 0;
    if (wave == 0) return -1;
    s32 result = 0;
    u32 stream = 0;
    StackVar<u32> size;
    if (WavePack_IsOpen()) {
        entry = call_this(0x0045cd00, 0x00485600u, name.a + str_len(0x004a99c8u), size.a);
        if (entry != 0) {
            mem = new_object(0x5c, 0x00464490, entry, *P<u32>(size.a), 1u);
            if (mem != 0) stream = mem;
        }
    }
    if (stream == 0) {
        file = new_object(0x5c, 0x00463890, 1u);
        if (file != 0) {
            call_this(0x00463aa0, file, name, 0xa1u, G<u32>(0x00479190));
            if (*P<s32>(*P<u32>(*P<u32>(*P<u32>(file) + 4) + file + 4) + 0x4c) != -1) stream = file;
        }
    }
    if (stream != 0) {
        StackVar<RiffChunk> chunk;
        P<RiffChunk> c(chunk.a);
        try {
            if (rt_call(0x00413980, stream, chunk.a, 0u, 0u) != 0) throw 0xe102;
            if (c->id != 0x46464952 || c->type != 0x45564157) throw 0xe101;
            c->id = 0x20746d66;
            if (rt_call(0x00413980, stream, chunk.a, 0u, 0x10u) != 0) throw 0xe101;
            if ((u32)c->size > 0x12) throw 0xe101;
            if (Stream_ReadAll(stream, P<u8>(&wave->format[0]), c->size) != c->size) throw 0xe102;
            c->id = 0x61746164;
            if (rt_call(0x00413980, stream, chunk.a, 0u, 0x10u) != 0) throw 0xe101;
            wave->size = c->size;
            wave->data = rt_call(0x004673c0, c->size + 1);
            if (wave->data == 0) throw 0xe000;
            if (Stream_ReadAll(stream, wave->data, wave->size) != wave->size) throw 0xe102;
        } catch (int error) {
            result = error;
        }
    }
    if (mem != 0) call_virtual(mem + *P<u32>(*P<u32>(mem) + 4), 0, 1u);
    if (entry != 0) rt_call(0x00466c70, entry);
    if (file != 0) {
        call_this(0x00463b10, file);
        call_virtual(file + *P<u32>(*P<u32>(file) + 4), 0, 1u);
    }
    return result;
}
DECOMP_CDECL(0x00413660, Wave_Load);
// The C runtime's ios (a virtual base of istream): only the fields this code reads.
struct RtIos {
    u32 vt;
    u32 bp;
    s32 state;
    u8 pad[0x34 - 0xc];
    s32 lockc;
    u8 xlock[0x18];
    s32 eof() { return state & 1; }
    void lock() { if (lockc < 0) rt_call(0x00464d90, &xlock[0]); }
    void unlock() { if (lockc < 0) rt_call(0x00464da0, &xlock[0]); }
};
#ifndef __clang__
struct RtIstream : virtual RtIos {
    s32 fGline;
    s32 gcount;
};
typedef RtIstream* Istream;
#else
// Mac: the same object in the game's memory (vbtable pointer, fGline, gcount; the ios at the vbtable's offset).
struct RtIstream {
    u32 vbtable;
    s32 fGline;
    s32 gcount;
    P<RtIos> ios() { P<u8> me = this; return P<RtIos>(me.a + *P<s32>(vbtable + 4)); }
    s32 eof() { return ios()->eof(); }
    void lock() { ios()->lock(); }
    void unlock() { ios()->unlock(); }
};
typedef P<RtIstream> Istream;
#endif
// 00413980: reads a 14h-byte chunk header from stream s into h (kind 10h skips chunks until the tag matches).
static s32 Chunk_Read(Istream s, P<u32> h, u32, s32 kind) {
    s32 rc = 0;
    u32 head[5];
    if (s == 0) return -1;
    if (kind != 0x10) {
        if (kind != 0x20 && kind != 0x40) {
            call_this(0x00464db0, s, 0u, 0u);
            call_this(0x00463810, s, h, 12u);
            if (s->gcount != 12) rc = 0x109;
        }
    } else {
        call_this(0x00464e50, s);
        call_this(0x00463810, s, P<u32>(&head[0]), 8u);
        while (head[0] != h[0]) {
            if (s->eof()) break;
            s32 skip = head[1];
            s->lock();
            s->fGline++;
            call_this(0x00464c70, s, 0u, skip + 1, -1);
            s->unlock();
            call_this(0x00463810, s, P<u32>(&head[0]), 8u);
        }
        if (head[0] == h[0]) mem_copy(h, P<u32>(&head[0]), 20);
        else rc = 0x109;
    }
    return rc;
}
DECOMP_CDECL(0x00413980, Chunk_Read);

struct InitWin {
    u32 vtable;  // 0
    u32 owner;  // 4
    u32 hwnd;  // 8
    u32 x0c;  // C
    u32 res;  // 10
    u32 current;  // 14
    u8 pad018[0x20];
    u32 surface;  // 38
    u32 w;  // 3C
    u32 h;  // 40
    u32 value;  // 44
    u32 value_hi;  // 48
    u8 pad04c[0xc];
    u8 busy;  // 58
    u8 pad059[0x3];
    u32 x5c;  // 5C
    u8 pad060[0x8];
    u32 mark68;  // 68
    u32 mark6c;  // 6C
    u32 mark70;  // 70
    u32 mark74;  // 74
    u32 mark78;  // 78
    u32 mark7c;  // 7C
    u32 mark80;  // 80
    u32 mark84;  // 84
    u8 extra;  // 88
    u8 pad089[0x7];
    u32 x90;  // 90
    u32 x94;  // 94
    u8 pad098[0x4];
    u32 x9c;  // 9C
    u32 xa0;  // A0
    u8 pad0a4[0x4];
    u32 slot;  // A8
    u8 pad0ac[0x2f];
    u8 flagdb;  // DB
    u8 pad0dc[0x38];
    u8 shown;  // 114
};
// 00413ab0: constructor of the object with vtable 00477898: stores the first argument at +04 and the second at
// +10, clears the state fields, sets +3C/+40 to 32, and loads resource arg2 from table 004855E8 (00447330, with
// a slot at +A8 and the number 50).
static P<InitWin> Obj477898_Init(P<InitWin> self, u32 a, u32 b) {
    *P<u32>(self) = 0x00477898;
    self->owner = a;
    self->w = 0x20;
    self->h = 0x20;
    self->hwnd = 0;
    self->x0c = 0;
    self->surface = 0;
    self->x5c = 0;
    self->x9c = 0;
    self->x90 = 0;
    self->xa0 = 0;
    self->x94 = 0;
    self->busy = 0;
    self->current = 0;
    self->value = 0;
    self->value_hi = 0;
    self->flagdb = 0;
    self->res = b;
    self->mark68 = 0;
    self->mark70 = 0;
    self->mark6c = 0;
    self->mark74 = 0;
    self->mark78 = 0;
    self->mark80 = 0;
    self->mark7c = 0;
    self->mark84 = 0;
    call_this(0x00447330, 0x004855e8, b, (u32)self + 0xa8, 0x32);
    self->extra = 0;
    self->shown = 0;
    return self;
}
DECOMP_CONSTRUCTOR(0x00413ab0, Obj477898_Init);




// 00413b50: scalar deleting destructor around 00413b70.
// DECOMP_COMPILER_MADE M_00413ab0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static u32 Obj477898_Delete(P<u8> self, u32 flags) {
    call_this(0x00413b70, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00413b50, Obj477898_Delete);

// 00413b70: destructor of the object with vtable 00477898: sets the vtable, releases (virtual slot 8) the
// objects at +98 and +A4 with their companions (+94, +90 and +A0, +9C cleared), drops the shared object
// 004FD3CC when its use counter 004FD3D0 reaches zero (Release is slot 8 of the interface), and releases the
// interface pointer at +38.
static void Obj477898_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477898;
    if (*(u32*)(self.n() + 0x90)) {
        call_virtual(*P<u32>(self + 0x98), 8);
        *P<u32>(self + 0x94) = 0;
        *P<u32>(self + 0x98) = 0;
        *P<u32>(self + 0x90) = 0;
    }
    if (*P<u32>(self + 0x9c)) {
        call_virtual(*P<u32>(self + 0xa4), 8);
        *P<u32>(self + 0xa0) = 0;
        *P<u32>(self + 0xa4) = 0;
        *P<u32>(self + 0x9c) = 0;
    }
    if (*P<u32>(self + 0x5c)) {
        G<u32>(0x004fd3d0) -= 1;
        if (G<u32>(0x004fd3d0) == 0) {
            u32 shared = G<u32>(0x004fd3cc);
            if (shared) {
                call_import((*P<u32>(shared) + 8), shared);
                G<u32>(0x004fd3cc) = 0;
                G<u32>(0x004fd3d0) = 0;
            }
        }
        *P<u32>(self + 0x5c) = 0;
    }
    u32 iface = *P<u32>(self + 0x38);
    if (iface) {
        call_import((*P<u32>(iface) + 8), iface);
        *P<u32>(self + 0x38) = 0;
    }
}
DECOMP_DESTRUCTOR(0x00413b70, Obj477898_Destroy);

// 00413c10: hides the floating window: 00414290 with 1, stops its timer (+4Ch), releases the
// mouse capture when it holds it (flag +88h), tells 0045b940 about the window, makes two copies
// of its rectangle at +18h (shifted by the scroll offsets when 00485210 is set), asks the
// object 004FD3C4 (virtual 80h) whether the screen is still valid (clears 004FD218 if not),
// blits through the object 004FD3C0 (virtual 14h), refreshes (00414ef0), hides the window and
// clears the shown flag at +114h.
static void Window_HideFloating(P<u8> self) {
    StackBuf dst(16);
    StackBuf src(16);
    call_this(0x00414290, self, 1u);
    call_import(0x004772f0, *P<u32>(self + 8), *P<u32>(self + 0x4c));
    if (*P<u8>(self + 0x88) != 0) {
        u32 wnd = *P<u32>(self + 8);
        if (call_import(0x004772c4) == wnd) call_import(0x004772dc);
    }
    rt_call(0x0045b940, *P<u32>(self + 8));
    call_import(0x00477354, src.a, self + 0x18);
    call_import(0x00477354, dst.a, self + 0x18);
    if (G<u8>(0x00485210) != 0) {
        call_import(0x00477374, dst.a, -G<s32>(0x00485220), -G<s32>(0x00485224));
        call_import(0x00477374, src.a, G<s32>(0x00485200), G<s32>(0x00485204));
    }
    if (G<u8>(0x004fd218) != 0) {
        if (call_iface(G<u32>(0x004fd3c4), 0x80, 0u) == 0) G<u8>(0x004fd218) = 0;
    }
    call_iface(G<u32>(0x004fd3c0), 0x14, src.a, G<u32>(0x004fd3c4), dst.a, 0x1000000u, 0u);
    call_this(0x00414ef0, self);
    call_import(0x0047735c, *P<u32>(self + 8), 0u);
    *P<u8>(self + 0x114) = 0;
}
DECOMP_THISCALL(0x00413c10, Window_HideFloating);

struct OpenWin {
    u32 vtable;  // 0
    u8 pad004[0x4];
    u32 hwnd;  // 8
    u8 pad00c[0xc];
    Rect target_rect;  // 18
    u8 pad028[0x10];
    u32 surface;  // 38
    u8 pad03c[0x10];
    u32 child;  // 4C
    u8 pad050[0x8];
    u8 open;  // 58
    u8 pad059[0xbb];
    u8 shown;  // 114
};
// 00413d10: (re)opens the window: runs 00414290(0), creates the child window at +4C (import 00477300 on the
// window at +08 with 0x43, 0xBE), shows it (import 0047735C, 5), sets the flags +58 and +114, calls virtual slot
// 1Ch (0), runs 0045b940, then blits the surface at +38 to the rectangle at +18 through slot 14h of the interface
// at 004FD3C0 (an interface call), and finishes with 00414ef0.
static void Window_Open(P<OpenWin> self) {
    call_this(0x00414290, self, 0);
    self->child = call_import(0x00477300, self->hwnd, 0x43, 0xbe, 0);
    call_import(0x0047735c, self->hwnd, 5);
    self->open = 1;
    self->shown = 1;
    call_virtual(self, 0x1c, 0);
    rt_call(0x0045b940, self->hwnd);
    call_import((*P<u32>(G<u32>(0x004fd3c0)) + 0x14), G<u32>(0x004fd3c0), (u32)self + 0x18, self->surface, (u32)self + 0x18, 0x1000000, 0);
    call_this(0x00414ef0, self);
}
DECOMP_THISCALL(0x00413d10, Window_Open);

struct PlacedWin {  // a window object: handle at +8, position at +18h, far corner at +20h, size at +10Ch
    u8 pad0[8];
    u32 hwnd;  // +8
    u8 padc[0x18 - 0xc];
    s32 x;  // +18h
    s32 y;  // +1Ch
    s32 right;  // +20h
    s32 bottom;  // +24h
    u8 pad28[0x10c - 0x28];
    s32 width;  // +10Ch
    s32 height;  // +110h
};

// 00413d90: places the window at (x, y): stores the position at +18h, the far corner at +20h (the size at
// +10Ch added) and moves the window (SetWindowPos, 00477344) with that size.
static void PlacedWin_Place(P<PlacedWin> self, s32 x, s32 y) {
    PlacedWin* s = self.n();
    s->x = x;
    s->right = s->width + x;
    s->bottom = s->height + y;
    s->y = y;
    call_import(0x00477344, s->hwnd, 0u, x, y, s->right - x, s->bottom - y, 0x140u);
}
DECOMP_THISCALL(0x00413d90, PlacedWin_Place);

// The window object of 00413de0: instance, window and parent, its rectangle on the shared surface,
// the surface itself at +38h, the class name at +A8h and the creation values at +DCh.
struct SurfaceWindow {
    u32 vtable;
    u32 instance;  // +4
    u32 hwnd;  // +8
    u32 parent;  // +Ch
    u8 pad0[0x18 - 0x10];
    s32 left, top, right, bottom;  // +18h
    u32 f28, f2c;
    s32 width, height;  // +30h
    u32 surface;  // +38h
    u8 pad1[0x88 - 0x3c];
    u8 flag88;  // +88h
    u8 pad2[0xa8 - 0x89];
    u8 className[0xdb - 0xa8];  // +A8h
    u8 shown;  // +DBh
    s32 x, y, w, h;  // +DCh
};

// 00413de0: creates the window: its title is the parent's text, the class (style `style` or 3, the
// procedure 00415900, `icon`, class name at +A8h) is registered and CreateWindowEx (style 86000000h)
// makes it at (x, y) of size w x h under the parent with `menu` (the system's message is formatted and
// freed when either fails). With a window: flag +DBh, virtual 18h, 00414130, and when there is no
// surface yet the device (00485440, slot 18h) makes one of w x h (type 840h); its real size
// (004014e0) gives the rectangle at +18h. Then ShowWindow(`show`), UpdateWindow and `flag` to +88h.
static bool SurfaceWindow_Create(P<SurfaceWindow> self, s32 show, u32 parent, s32 x, s32 y, s32 w, s32 h, u32 menu, u32 icon, u32 style, u32 unused1, u32 unused2, u8 flag) {
    StackBuf msg(4);
    StackBuf wc(0x28);
    StackBuf desc(0x7c);
    StackBuf title(0x100);
    call_import(0x004772c0, parent, title.a, 0x100u);
    self->w = w;
    self->parent = parent;
    self->h = h;
    self->x = x;
    self->y = y;
    mem_set(wc.a, 0, 0x28);
    *P<u32>(wc.a) = 3;
    if (style != 0) *P<u32>(wc.a) = style;
    *P<u32>(wc.a + 4) = 0x00415900;
    *P<u32>(wc.a + 8) = 0;
    *P<u32>(wc.a + 12) = 0;
    *P<u32>(wc.a + 16) = self->instance;
    *P<u32>(wc.a + 20) = icon;
    *P<u32>(wc.a + 24) = 0;
    *P<u32>(wc.a + 28) = 0;
    *P<u32>(wc.a + 32) = 0;
    *P<u32>(wc.a + 36) = P<u8>(&self->className[0]);
    if ((u16)call_import(0x00477324, wc.a) == 0) {
        u32 err = call_import(0x004770b0);
        if (err != 0) {
            call_import(0x004770ac, 0x1100u, 0u, err, 0x400u, msg.a, 0u, 0u);
            call_import(0x004770a8, *P<u32>(msg.a));
        }
    }
    self->hwnd = call_import(0x00477328, 0u, P<u8>(&self->className[0]), title.a, 0x86000000u, x, y, self->w, self->h, self->parent, menu, self->instance, self);
    if (self->hwnd == 0) {
        call_import(0x004770ac, 0x1100u, 0u, call_import(0x004770b0), 0x400u, msg.a, 0u, 0u);
        call_import(0x004770a8, *P<u32>(msg.a));
    }
    if (self->hwnd == 0) return false;
    self->shown = 1;
    call_virtual(self, 0x18);
    call_this(0x00414130, self);
    if (self->surface == 0) {
        u32 pw = PARAM_ADDR(w, 16);
        u32 ph = PARAM_ADDR(h, 20);
        mem_set(desc.a, 0, 0x7c);
        *P<u32>(desc.a + 12) = w;
        *P<u32>(desc.a + 8) = h;
        *P<u32>(desc.a) = 0x7c;
        *P<u32>(desc.a + 0x68) = 0x840;
        *P<u32>(desc.a + 4) = 7;
        s32 hr = call_iface(G<u32>(0x00485440), 0x18, desc.a, P<u32>(&self->surface), 0u);
        if (hr != 0) return false;
        rt_call(0x004014e0, self->surface, pw, ph);
        w = *P<s32>(pw);
        h = *P<s32>(ph);
        self->left = x;
        self->top = y;
        self->right = x + w;
        self->bottom = y + h;
        self->width = w;
        self->height = h;
        self->f28 = 0;
        self->f2c = 0;
        rt_call(0x0045b9b0, self->surface, desc.a, 0u);
        rt_call(0x0045ba50, self->surface, desc.a);
        self->shown = 1;
    }
    call_import(0x0047735c, self->hwnd, show);
    call_import(0x0047730c, self->hwnd);
    self->flag88 = flag;
    return true;
}
DECOMP_THISCALL(0x00413de0, SurfaceWindow_Create);

struct RectWin {
    u8 pad000[0x8];
    u32 hwnd;  // 8
    u8 pad00c[0xcf];
    u8 shown;  // DB
    u8 pad0dc[0x8];
    s32 win_w;  // E4
    s32 win_h;  // E8
    s32 view_w;  // EC
    s32 view_h;  // F0
    Rect win_rect;  // F4
    Rect view_rect;  // 104
};
// 004140a0: when the flag at +DB is set, reads the window rectangle (import 00477368, window at +08) into the
// rectangle at +F4, stores its size at +E4/+E8, copies it to +104 and stores that one's size at +EC/+F0.
static void Window_ReadRect(P<RectWin> self) {
    if (self->shown) {
        call_import(0x00477368, self->hwnd, P<Rect>(&self->win_rect));
        self->win_w = self->win_rect.right - self->win_rect.left;
        self->win_h = self->win_rect.bottom - self->win_rect.top;
        self->view_rect = self->win_rect;
        self->view_w = self->view_rect.right - self->view_rect.left;
        self->view_h = self->view_rect.bottom - self->view_rect.top;
    }
}
DECOMP_THISCALL(0x004140a0, Window_ReadRect);

struct SurfInfo {
    u8 pad0[0x14];
    u16 w;
    u16 h;
    u8 pad1[0x1c - 0x18];
    u32 f1c;
};
struct SurfOwner {
    u8 pad0[0x3c];
    u32 w, h;
    u8 pad1[0x5c - 0x44];
    u32 shared;
    u8 pad2[0x90 - 0x60];
    u32 f90, pic1;
    P<SurfInfo> src1;
    u32 f9c, pic2;
    P<SurfInfo> src2;
};

// 00414130: loads the two pictures (1400h, 1403h) and creates the shared surface once (reference counted at 004FD3D0).
static void Surf_Init(P<SurfOwner> self) {
    StackBuf desc(0x7c);
    u16 sa, sb;
    u32 obj = call_this(0x00446ea0, 0x004855e8u, 0x1400u);
    self->src1 = obj;
    if (obj != 0) {
        self->pic1 = call_virtual(obj, 4, 0u, 0u);
        call_this(0x0042a3d0, self->pic1);
        self->f90 = *P<u32>(self->pic1 + 0x1c);
        self->w = self->src1->w;
        self->h = self->src1->h;
    }
    obj = call_this(0x00446ea0, 0x004855e8u, 0x1403u);
    self->src2 = obj;
    if (obj != 0) {
        self->pic2 = call_virtual(obj, 4, 0u, 0u);
        call_this(0x0042a3d0, self->pic2);
        self->f9c = *P<u32>(self->pic2 + 0x1c);
    }
    if (G<u32>(0x004fd3cc) == 0) {
        mem_set(desc.a, 0, 0x7c);
        *P<u32>(desc.a + 12) = 0x100;
        *P<u32>(desc.a + 8) = 0x100;
        *P<u32>(desc.a) = 0x7c;
        *P<u32>(desc.a + 0x68) = 0x840;
        *P<u32>(desc.a + 4) = 7;
        call_iface(G<u32>(0x00485440), 0x18, desc.a, 0x004fd3ccu, 0u);
        rt_call(0x004014e0, G<u32>(0x004fd3cc), PARAM_ADDR(sa, 0), PARAM_ADDR(sb, 0));
        rt_call(0x0045b9b0, G<u32>(0x004fd3cc), desc.a, 0u);
        rt_call(0x0045ba50, G<u32>(0x004fd3cc), desc.a);
    }
    *P<u32>((u32)self + 0x5c) = G<u32>(0x004fd3cc);
    G<u32>(0x004fd3d0) += 1;
}
DECOMP_THISCALL(0x00414130, Surf_Init);

static const u32 GetCapture = 0x004772c4;
static const u32 ReleaseCapture = 0x004772dc;
static const u32 SetCapture = 0x004772d0;
static const u32 ShowCursor = 0x004772c8;

// 00414290: gives the pointer back to Windows (`release` set: +58h = 1, the
// capture let go, the game's pointer drawn away: 0045b940, 00414fb0(1),
// 00414ef0, the pointer object 004854C8 told (00411dc0(0, 0, 0)), and over
// the view 00415440(1)) or takes it (capture, hide the system pointer), each
// only when not already so. EAX is left as the original leaves it.
struct FloatWindowPointer {  // the fields of a floating window this function uses
    u8 pad0[8];
    u32 window;  // +8: its window handle
    u8 pad1[0x58 - 12];
    u8 released;  // +58h: the pointer is given back to Windows
    u8 pad2[0x88 - 0x59];
    u8 over_view;  // +88h: also draw over the view (00415440)
};
static void FloatWindow_SetPointerOwner(P<FloatWindowPointer> self, u8 release) {
    if (release && self->released == 0) {
        self->released = 1;
        if (call_import(GetCapture) == self->window) call_import(ReleaseCapture);
        rt_call(0x0045b940, self->window);
        call_this(0x00414fb0, self, 1u);
        call_this(0x00414ef0, self);  // the original passes `self` in ECX, unused
        u32 r = call_this(0x00411dc0, 0x004854c8u, 0u, 0u, 0u);
        if (self->over_view == 0) {
            leave_eax(r & 0xffffff00u);
            return;
        }
        call_this(0x00415440, self, 1u);
    } else if (!release) {
        if (self->released == 0) {
            u32 window = self->window;
            if (call_import(GetCapture) == window) return;
        }
        self->released = 0;
        call_import(SetCapture, self->window);
        s32 n = (s32)call_import(ShowCursor, 0u);
        while (n >= 0) n = (s32)call_import(ShowCursor, 0u);
    } else {
        leave_eax((incoming_eax() & 0xffffff00u) | release);
    }
}
DECOMP_THISCALL(0x00414290, FloatWindow_SetPointerOwner);

struct MarkWin {
    u32 vtable;  // 0
    u8 pad004[0x4];
    u32 hwnd;  // 8
    u8 pad00c[0x8];
    u32 current;  // 14
    u8 pad018[0x2c];
    u32 value;  // 44
    u32 value_hi;  // 48
    u8 pad04c[0xc];
    u8 busy;  // 58
    u8 pad059[0xf];
    u32 mark68;  // 68
    u32 mark6c;  // 6C
    u32 mark70;  // 70
    u32 mark74;  // 74
    u32 mark78;  // 78
    u32 mark7c;  // 7C
    u32 mark80;  // 80
    u32 mark84;  // 84
    u8 extra;  // 88
};
// 00414340: sets the current item (+14) to a and its value (+44, with +48 cleared) when it changes; with
// reset set, clears the eight values at +68..+84; with refresh set and the byte at +58 clear, runs
// 0045b940 on the window, 00414fb0, 00414ef0 and (byte +88 set) 00415440(a3).
static void Obj_SetCurrent(P<MarkWin> self, u32 a, u32 value, u8 reset, u8 refresh) {
    bool keep = true;
    u32 cur = self->current;
    if (cur == a && a == 0) return;
    if (cur != a) {
        self->current = a;
        self->value = value;
        self->value_hi = 0;
    }
    if (reset) {
        keep = false;
        self->mark68 = 0;
        self->mark70 = 0;
        self->mark6c = 0;
        self->mark74 = 0;
        self->mark78 = 0;
        self->mark80 = 0;
        self->mark7c = 0;
        self->mark84 = 0;
    }
    if (refresh && self->busy == 0) {
        rt_call(0x0045b940, self->hwnd);
        call_this(0x00414fb0, self, (bool)keep);
        call_this(0x00414ef0, self);
        if (self->extra) call_this(0x00415440, self, (u8)reset);
    }
}
DECOMP_THISCALL(0x00414340, Obj_SetCurrent);

static const u32 DefWindowProcA = 0x00477358;
static const u32 GetCursorPos = 0x004772d4;
static const u32 WindowFromPoint = 0x004772e4;
static const u32 SetForegroundWindow = 0x004772bc;

// Floating window: +8 its window, +14h active, +18h/+1Ch its position on the
// screen, +44h its content (+160h, 16-bit: a count), +48h a tick counter,
// +50h/+54h the pointer at the last tick, +58h, +88h. 00414290(flag) gives the
// pointer back (1) or takes it (0).

// 004143e0: the floating window's message handler (stdcall: the object, then
// the window procedure's four arguments). Most messages go to a method of the
// object (its virtual table slot, by message; 28h for the rest). Handled here:
// 84h (hit test: the pointer is taken inside the window, given back outside),
// 200h (mouse move over this window or the main one: the same as the pointer
// crosses this window's edge), 113h timer 43h (pointer still: redraw, 0045b940
// for the window, 00414fb0(1), 00414ef0, and 00415440(1) when +88h is set),
// 215h (capture lost), and 201h brings the window to the front.
// self is a plain pointer for Visual C++ 5.0 (DECOMP_PLAIN). STAND-IN: the goto in 200h (see there). Depends on
// the names before it: it matches with 1 to 7 more names in front, not with 8.
// DECOMP_PLAIN self
static u32 FloatWindow_HandleMessage(P<u8> self, u32 hwnd, u32 msg, u32 wp, u32 lp) {
    switch (msg) {
    case 0x01: return call_virtual(self, 0x30, hwnd, msg, wp, lp);
    case 0x07: return call_virtual(self, 0x5c, hwnd, msg, wp, lp);
    case 0x08: return call_virtual(self, 0x60, hwnd, msg, wp, lp);
    case 0x05: return call_virtual(self, 0x64, hwnd, msg, wp, lp);
    case 0x0f: return call_virtual(self, 0x68, hwnd, msg, wp, lp);
    case 0x02: return call_virtual(self, 0x78, hwnd, msg, wp, lp);
    case 0x10: return call_virtual(self, 0x7c, hwnd, msg, wp, lp);
    case 0x14: return call_virtual(self, 0x74, hwnd, 0x14u, wp, lp);
    case 0x18: return call_virtual(self, 0x70, hwnd, msg, wp, lp);
    case 0x1c: return call_virtual(self, 0x8c, hwnd, 0x1cu, wp, lp);
    case 0x21: return call_virtual(self, 0x58, hwnd, 0x21u, wp, lp);
    case 0x20: return call_virtual(self, 0x6c, hwnd, 0x20u, wp, lp);
    case 0x46: return call_virtual(self, 0x90, hwnd, 0x46u, wp, lp);
    case 0x4e: return call_virtual(self, 0x80, hwnd, msg, wp, lp);
    case 0x84: {
        u32 hit = call_import(DefWindowProcA, hwnd, 0x84u, wp, lp);
        if (hit == 1) {
            call_this(0x00414290, self, 0u);
            return hit;
        }
        call_this(0x00414290, self, 1u);
        return hit;
    }
    case 0x101: return call_virtual(self, 0x54, hwnd, 0x101u, wp, lp);
    case 0x100: return call_virtual(self, 0x50, hwnd, 0x100u, wp, lp);
    case 0x111: return call_virtual(self, 0x84, hwnd, 0x111u, wp, lp);
    case 0x113:
        if (wp == 0x43 && *P<u32>(self + 0x44) != 0 && self[0x58] == 0) {
            StackBuf pt(8);
            call_import(GetCursorPos, pt.a);
            if (*P<u16>(*P<u32>(self + 0x44) + 0x160) <= 1) break;
            u8* win = self.n();  // a plain pointer: Visual C++ 5.0 may load +50h before the +48h store
            (*(u32*)(win + 0x48))++;
            if (*P<s32>(pt.a) == *(s32*)(win + 0x50) && *P<s32>(pt.a + 4) == *(s32*)(win + 0x54)) {
                rt_call(0x0045b940, *P<u32>(self + 8));
                call_this(0x00414fb0, self, 1u);
                call_this(0x00414ef0, self);
                if (self[0x88]) call_this(0x00415440, self, 1u);
            }
            *P<s32>(self + 0x50) = *P<s32>(pt.a);
            *P<s32>(self + 0x54) = *P<s32>(pt.a + 4);
            return 0;
        }
        return call_virtual(self, 0x2c, hwnd, 0x113u, wp, lp);
    case 0x200: {
        if (hwnd != *P<u32>(G<u32>(0x004aa4a0) + 8) && hwnd != *P<u32>(self + 8)) return 1;
        // Over this window the point comes from the message. Over the main window
        // the original uses its point variable without setting it: whatever the
        // stack held there (the two words just below the return address).
        Point p;
        if (hwnd == *P<u32>(self + 8)) {
            p.x = *P<s32>(self + 0x18) + (u16)lp;
            p.y = (lp >> 16) + *P<s32>(self + 0x1c);
        }
        u32 under = call_import(WindowFromPoint, p.x, p.y);
        if (self[0x88] != 0) goto in;  // STAND-IN: the arm layout of `self[0x88] || under == hwnd`
        if (under == *P<u32>(self + 8)) {
        in:
            call_this(0x00414290, self, 0u);
            return call_virtual(self, 0x4c, hwnd, 0x200u, wp, lp);
        }
        call_this(0x00414290, self, 1u);
        return 0;
    }
    case 0x201:
        call_import(SetForegroundWindow, *P<u32>(self + 8));
        return call_virtual(self, 0x34, hwnd, msg, wp, lp);
    case 0x202: return call_virtual(self, 0x38, hwnd, msg, wp, lp);
    case 0x204: return call_virtual(self, 0x3c, hwnd, msg, wp, lp);
    case 0x205: return call_virtual(self, 0x40, hwnd, msg, wp, lp);
    case 0x203: return call_virtual(self, 0x44, hwnd, msg, wp, lp);
    case 0x206: return call_virtual(self, 0x48, hwnd, msg, wp, lp);
    case 0x215:
        if (*P<u32>(self + 0x14) == 0) break;
        if (lp != *P<u32>(self + 8)) {
            call_this(0x00414290, self, 1u);
            return 0;
        }
        call_this(0x00414290, self, 0u);
        break;
    case 0x312: return call_virtual(self, 0x88, hwnd, 0x312u, wp, lp);
    default: return call_virtual(self, 0x28, hwnd, msg, wp, lp);
    }
    return 0;
}
DECOMP_STDCALL(0x004143e0, FloatWindow_HandleMessage);

// 00414a80: window message handler (4 arguments, result 0): when the window (arg1) is this object's (+08),
// runs 0045b940 on it, then 00414fb0(1), 00414ef0, and 00415440(1) when the byte at +88 is set.
static u32 Window_OnMessageA(P<u8> self, u32 hwnd, u32 /*b*/, u32 /*c*/, u32 /*d*/) {
    if (hwnd == *P<u32>(self + 8)) {
        rt_call(0x0045b940, *P<u32>(self + 8));
        call_this(0x00414fb0, self, 1);
        call_this(0x00414ef0, self);
        if (self[0x88]) call_this(0x00415440, self, 1);
    }
    return 0;
}
DECOMP_THISCALL(0x00414a80, Window_OnMessageA);

// 00414ac0: window message handler: when the byte at +DB is set, calls virtual slot 18h. Result 0.
static u32 Window_OnMessageB(P<u8> self, u32 /*a*/, u32 /*b*/, u32 /*c*/, u32 /*d*/) {
    if (self[0xdb]) call_virtual(self, 0x18);
    return 0;
}
DECOMP_THISCALL(0x00414ac0, Window_OnMessageB);

// 00414ae0: paint handling of the floating window: when it is active (+114h), tells 0045b940
// the window at +8, and if there is an update region begins painting; when that fails ends the
// paint and returns 1 after 00414ef0. Otherwise ends the paint, calls virtual 1Ch (with the paint
// struct) and 20h, runs 00414ef0 and returns 0.
static u32 Window_Paint(P<u8> self, u32 hwnd, u32 b, u32 c, u32 d) {
    if (*P<u8>(self + 0x114) != 0) {
        StackBuf rc(16);
        StackBuf ps(0x40);
        rt_call(0x0045b940, *P<u32>(self + 8));
        if (call_import(0x004772b0, hwnd, rc.a, 0u) != 0) {
            if (call_import(0x004772b4, hwnd, ps.a) == 0) {
                call_import(0x004772b8, hwnd, ps.a);
                call_this(0x00414ef0, self);
                return 1;
            }
        }
        call_import(0x004772b8, hwnd, ps.a);
        call_virtual(self, 0x1c, ps.a);
        call_virtual(self, 0x20);
        call_this(0x00414ef0, self);
    }
    return 0;
}
DECOMP_THISCALL(0x00414ae0, Window_Paint);

// 00414b80: window message handler: clears the byte at +DB, calls import 004772A8 with the window (+08), and
// import 004772AC(0) when +0C is zero. Result 0.
static u32 Window_OnMessageC(P<u8> self, u32 /*a*/, u32 /*b*/, u32 /*c*/, u32 /*d*/) {
    u32 wnd = *P<u32>(self + 8);
    self[0xdb] = 0;
    call_import(0x004772a8, wnd);
    if (*P<u32>(self + 0xc) == 0) call_import(0x004772ac, 0);
    return 0;
}
DECOMP_THISCALL(0x00414b80, Window_OnMessageC);

struct Waiter {  // the object of 00414bb0: an interface at +38h, a status word at +64h
    u8 pad0[0x38];
    u32 iface;  // +38h
    u8 pad1[0x64 - 0x3c];
    u32 status;  // +64h
};
// 00414bb0: waits until the interface at +38h stops reporting busy: runs 0045B940(arg), asks slot 44h of the
// interface with the status word at +64h and, while that says busy, sleeps 10 ms (import 004770C4); after
// 1000 rounds it reports error 49h (00463600) and quits (import 004770D4). Returns the status.
static u32 Obj_WaitReady(P<Waiter> self, u32 arg) {
    u32 busy;
    s32 rounds = 0;
    P<u32> status = P<u32>(&self->status);
    rt_call(0x0045b940, arg);
    while ((busy = call_iface(self->iface, 0x44, status)) != 0) {
        rounds++;
        call_import(0x004770c4, 10u);
        if (rounds > 1000) {
            rt_call(0x00463600, 0x49u);
            call_import(0x004770d4, 1u);
        }
    }
    return *status;
}
DECOMP_THISCALL(0x00414bb0, Obj_WaitReady);

struct PointerImage {
    u8 pad0[0x14];
    u16 w, h;  // +14h
    u8 pad1[0x32 - 0x18];
    s16 hot_x, hot_y;  // +32h
    u8 pad2[0x160 - 0x36];
    u16 frames;  // +160h
};
// The floating window of 00414c20 (see an earlier source file).
struct FloatWin {
    u32 vtable;
    u32 f4;
    u32 hwnd;  // +8
    u8 pad0[0x14 - 0xc];
    u32 image;  // +14h: the pointer image surface
    s32 left, top, right, bottom;  // +18h: its area on the screen
    u8 pad1[0x38 - 0x28];
    u32 back;  // +38h: the window's surface
    u8 pad2[0x44 - 0x3c];
    P<PointerImage> pointer;  // +44h
    s32 frame;  // +48h
    u8 pad3[0x50 - 0x4c];
    s32 last_x, last_y;  // +50h
    u8 hidden;  // +58h
    u8 pad4[3];
    u32 work;  // +5Ch
    u8 pad5[0x68 - 0x60];
    Rect drawn;  // +68h
    u8 pad6[0x104 - 0x78];
    Rect area;  // +104h: the window's client area
};
struct CursorOrigin {  // the system pointer position, then the window's client origin
    s32 cx, cy, ox, oy;
};
static const u32 CopyRect = 0x00477354;
static const u32 OffsetRect = 0x00477374;
static const u32 ClientToScreen = 0x00477378;
static const u32 SetRect = 0x00477384;
static const u32 OutputDebugStringA = 0x00477090;
// 00414c20: redraws the floating window: sets the palette `palette` on its surface (method 68h) when
// given; unless `skip`, refreshes `wnd` (0045B940) and, when the window is active and shown, draws the
// pointer image (its current frame) at the system pointer into the surface through the work surface
// (keeping what was under it at +68h), then copies the client area to the screen (004FD3C0) and
// puts the background back; finally 00414EF0.
// DECOMP_FUNCS 164: the original compiled other functions first; with 0-124 in front it differs
// (the SetRect arguments in another order among the differences); it matches with 126-192, 210-224 or 242-252
// DECOMP_PLAIN
static void FloatWin_Redraw(P<FloatWin> self, u32 wnd, u32 palette, u8 skip) {
    StackVar<CursorOrigin> pts;
    StackBuf rb(16);
    StackBuf sb(16);
    StackBuf db(16);
    StackBuf tb(16);
    StackBuf scb(16);
    if (palette != 0) call_iface(self->back, 0x68, palette);
    if (skip == 0) {
        rt_call(0x0045b940, wnd);
        if (self->image != 0 && self->hidden == 0) {
            P<Rect> r(rb.a);
            P<Rect> s(sb.a);
            P<Rect> d(db.a);
            self->last_x = -1;
            self->last_y = -1;
            call_import(GetCursorPos, pts.a);
            P<PointerImage> img = self->pointer;
            u32 w, h;
            P<CursorOrigin>(pts.a)->cx -= img->hot_x;
            P<CursorOrigin>(pts.a)->cy -= img->hot_y;
            if (img != 0) {
                h = img->h;
                w = img->w;
            } else {
                h = 0;
                w = 0;
            }
            r->left = P<CursorOrigin>(pts.a)->cx;
            r->top = P<CursorOrigin>(pts.a)->cy;
            r->right = w + P<CursorOrigin>(pts.a)->cx;
            r->bottom = P<CursorOrigin>(pts.a)->cy + h;
            if (r->right > self->right) {
                r->right = self->right;
                w = r->right - P<CursorOrigin>(pts.a)->cx;
            }
            if (r->bottom > self->bottom) {
                r->bottom = self->bottom;
                h = r->bottom - P<CursorOrigin>(pts.a)->cy;
            }
            self->drawn = *r;
            if (img->frames > 1) {
                if (self->frame >= (s32)img->frames) self->frame = 0;
                s->left = img->w * self->frame;
                s->right = s->left + w;
            } else {
                s->left = 0;
                s->right = w;
            }
            s->bottom = h;
            d->bottom = h;
            d->right = w;
            s->top = 0;
            d->top = 0;
            d->left = 0;
            call_import(CopyRect, tb.a, rb.a);
            call_import(OffsetRect, tb.a, -self->left, -self->top);
            call_iface(self->work, 0x14, db.a, self->back, tb.a, 0x1000000u, 0u);
            call_iface(self->back, 0x14, tb.a, self->image, sb.a, 0x1008000u, 0u);
            {
                u32 src = self->back;
                P<Rect> rc = &self->area;
                P<CursorOrigin>(pts.a)->ox = 0;
                P<CursorOrigin>(pts.a)->oy = 0;
                call_import(ClientToScreen, self->hwnd, (pts.a + 8));
                call_import(SetRect, scb.a, rc->left + P<CursorOrigin>(pts.a)->ox, rc->top + P<CursorOrigin>(pts.a)->oy, rc->right + P<CursorOrigin>(pts.a)->ox, rc->bottom + P<CursorOrigin>(pts.a)->oy);
                s32 hr = call_iface(G<u32>(0x004fd3c0), 0x14, scb.a, src, rc, 0x1000000u, 0u);
                if (hr != 0) call_import(OutputDebugStringA, 0x004851d0u);
            }
            call_iface(self->back, 0x14, tb.a, self->work, db.a, 0x1000000u, 0u);
            call_this(0x00414ef0, self);
            return;
        }
        u32 src = self->back;
        P<Rect> rc = &self->area;
        P<CursorOrigin>(pts.a)->ox = 0;
        P<CursorOrigin>(pts.a)->oy = 0;
        call_import(ClientToScreen, self->hwnd, (pts.a + 8));
        call_import(SetRect, scb.a, rc->left + P<CursorOrigin>(pts.a)->ox, rc->top + P<CursorOrigin>(pts.a)->oy, rc->right + P<CursorOrigin>(pts.a)->ox, rc->bottom + P<CursorOrigin>(pts.a)->oy);
        s32 hr = call_iface(G<u32>(0x004fd3c0), 0x14, scb.a, src, rc, 0x1000000u, 0u);
        if (hr != 0) call_import(OutputDebugStringA, 0x004851d0u);
    }
    call_this(0x00414ef0, self);
}
DECOMP_THISCALL(0x00414c20, FloatWin_Redraw);

// 00414ef0: 0045b940 for the first floating window (004FD37C, 004FD384,
// 004FD380, 004FD388, 004FD378) that has its +0E4h set, else for the main
// window (004AA4A0).
static void FloatWindows_Refresh() {
    u32 w = G<u32>(0x004fd37c);
    if (w != 0 && *P<u8>(w + 0xe4)) { rt_call(0x0045b940, *P<u32>(w + 8)); return; }
    w = G<u32>(0x004fd384);
    if (w != 0 && *P<u8>(w + 0xe4)) { rt_call(0x0045b940, *P<u32>(w + 8)); return; }
    w = G<u32>(0x004fd380);
    if (w != 0 && *P<u8>(w + 0xe4)) { rt_call(0x0045b940, *P<u32>(w + 8)); return; }
    w = G<u32>(0x004fd388);
    if (w != 0 && *P<u8>(w + 0xe4)) { rt_call(0x0045b940, *P<u32>(w + 8)); return; }
    w = G<u32>(0x004fd378);
    if (w != 0 && *P<u8>(w + 0xe4)) { rt_call(0x0045b940, *P<u32>(w + 8)); return; }
    rt_call(0x0045b940, *P<u32>(G<u32>(0x004aa4a0) + 8));
}
DECOMP_CDECL(0x00414ef0, FloatWindows_Refresh);

// 00414fb0: draws the pointer image in the floating window (`show`: put back
// what was under it first). The image (+44h: offset +32h/+34h, size +14h/+16h,
// +160h frames) goes at the system pointer, clipped to the window's screen
// area (+18h..+24h). The area it covered before (+68h) and the new one are
// joined; when that's small (under 256 x 256) and the window is active (+14h,
// not +58h) with a saved background (+70h), one combined update goes through
// the work surface (+5Ch): background (+38h) into it, the image frame (+48h
// counts frames; from the image surface +14h, source color key 1008000h) on
// top, then to the screen (004FD3C0). Otherwise the old area is restored
// directly first. +50h/+54h are reset to -1, +68h becomes the new area.
#ifdef __clang__
// Mac port: its stack variable type has no fields, so the rectangles and the point used field by field in
// 00414fb0 get references into their arena slots (same shim as an earlier source file).
namespace {
template <class T> struct FieldVar;
template <> struct FieldVar<Rect> : StackBuf {
    s32 &left, &top, &right, &bottom;
    FieldVar() : StackBuf(16), left(P<Rect>(a)->left), top(P<Rect>(a)->top), right(P<Rect>(a)->right),
                 bottom(P<Rect>(a)->bottom) {}
};
template <> struct FieldVar<Point> : StackBuf {
    s32 &x, &y;
    FieldVar() : StackBuf(8), x(P<Point>(a)->x), y(P<Point>(a)->y) {}
};
}  // namespace
#define StackVar FieldVar
#endif
static void FloatWindow_DrawPointer(P<u8> self, u8 show) {
    u8 combined = 0;
    StackVar<Point> pt;
    StackVar<Rect> r;
    StackVar<Rect> u;
    StackVar<Rect> in;
    StackVar<Rect> src;
    StackVar<Rect> s;
    StackVar<Rect> back;
    u32 h;
    s32 dy = 0;
    s32 dx = 0;
    call_import(0x004772d4, pt.a);
    u32 frame_x;
    s32 left;
    h = 0;
    u32 w;
    u32 img = *P<u32>(self + 0x44);
    if (img != 0) {
        pt.x -= *P<s16>(img + 0x32);
        pt.y -= *P<s16>(img + 0x34);
        h = *P<u16>(img + 0x16);
        w = *P<u16>(img + 0x14);
    } else {
        w = 0;
    }
    r.left = pt.x;
    r.right = w + pt.x;
    r.bottom = h + pt.y;
    r.top = pt.y;
    if (r.left < *P<s32>(self + 0x18)) {
        dx = *P<s32>(self + 0x18) - r.left;
        r.left = *P<s32>(self + 0x18);
        w = r.right - r.left;
    }
    if (r.top < *P<s32>(self + 0x1c)) {
        dy = *P<s32>(self + 0x1c) - r.top;
        r.top = *P<s32>(self + 0x1c);
        h = r.bottom - r.top;
    }
    if (r.right > *P<s32>(self + 0x20)) {
        r.right = *P<s32>(self + 0x20);
        w = r.right - r.left;
    }
    if (r.bottom > *P<s32>(self + 0x24)) {
        r.bottom = *P<s32>(self + 0x24);
        h = r.bottom - r.top;
    }
    P<Rect> old = self + 0x68;
    call_import(0x004772a4, u.a, old, r.a);
    if (u.right - u.left < 0) return;
    if (u.bottom - u.top < 0) return;
    if (*P<u32>(self + 0x14) != 0 && *P<u32>(self + 0x70) != 0 && show != 0 && self[0x58] == 0 && u.right - u.left < 0x100 && u.bottom - u.top < 0x100)
        combined = 1;
    u.left -= 4;
    u.right += 4;
    u.bottom += 4;
    u.top -= 4;
    if (u.right > *P<s32>(self + 0x20)) u.right = *P<s32>(self + 0x20);
    if (u.bottom > *P<s32>(self + 0x24)) u.bottom = *P<s32>(self + 0x24);
    if (u.top < *P<s32>(self + 0x1c)) u.top = *P<s32>(self + 0x1c);
    if (u.left < *P<s32>(self + 0x18)) u.left = *P<s32>(self + 0x18);
    if (*P<u32>(self + 0x70) != 0 && show != 0 && combined == 0) {
        call_import(0x00477354, back.a, old);
        call_import(0x00477374, back.a, -*P<s32>(self + 0x18), -*P<s32>(self + 0x1c));
        call_iface(G<u32>(0x004fd3c0), 0x14, old, *P<u32>(self + 0x38), back.a, 0x1000000u, 0u);
    }
    call_import(0x0047726c, in.a, r.a, self + 0x18);
    *(s32*)(self.n() + 0x50) = -1;
    *(s32*)(self.n() + 0x54) = -1;
    if (*(u32*)(self.n() + 0x14) == 0 || self[0x58] != 0) return;
    in.left = 0;
    *old = *P<Rect>(r.a);
    if (combined != 0) {
        in.right = u.right - u.left;
        in.top = 0;
        in.bottom = u.bottom - u.top;
        call_import(0x00477354, src.a, u.a);
        call_import(0x00477374, src.a, -*P<s32>(self + 0x18), -*P<s32>(self + 0x1c));
        call_iface(*P<u32>(self + 0x5c), 0x14, in.a, *P<u32>(self + 0x38), src.a, 0x1000000u, 0u);
        u32 right;
        img = *P<u32>(self + 0x44);
        u16 frames = *P<u16>(img + 0x160);
        if (frames > 1) {
            if (*P<s32>(self + 0x48) >= (s32)frames) *P<u32>(self + 0x48) = 0;
            frame_x = *P<u16>(img + 0x14) * *P<u32>(self + 0x48);
            right = w + frame_x;
        } else {
            frame_x = 0;
            right = w;
        }
        r.left = frame_x + dx;
        r.right = right + dx;
        r.top = dy;
        r.bottom = dy + h;
        s.left = old->left - u.left;
        s.right = w + s.left;
        s.top = *P<s32>(self + 0x6c) - u.top;
        s.bottom = h + s.top;
        call_iface(*P<u32>(self + 0x5c), 0x14, s.a, *P<u32>(self + 0x14), r.a, 0x1008000u, 0u);
        call_iface(G<u32>(0x004fd3c0), 0x14, u.a, *P<u32>(self + 0x5c), in.a, 0x1000000u, 0u);
        return;
    }
    in.top = 0;
    in.right = w;
    in.bottom = h;
    call_import(0x00477354, src.a, u.a);
    call_import(0x00477374, src.a, -*P<s32>(self + 0x18), -*P<s32>(self + 0x1c));
    call_iface(*P<u32>(self + 0x5c), 0x14, in.a, *P<u32>(self + 0x38), src.a, 0x1000000u, 0u);
    s32 top, right, bottom;
    img = *P<u32>(self + 0x44);
    u16 frames = *P<u16>(img + 0x160);
    if (frames > 1) {
        if (*P<s32>(self + 0x48) >= (s32)frames) *P<u32>(self + 0x48) = 0;
        left = *P<u16>(img + 0x14) * *P<u32>(self + 0x48);
        top = 0;
        right = w + left;
        bottom = h;
    } else {
        left = in.left;
        top = in.top;
        right = in.right;
        bottom = in.bottom;
    }
    // STAND-IN: an empty test (a debug-only check's remains): right used twice keeps it a lifetime that
    // outweighs top, so right gets ECX and top EDX as in the original.
    if (right == 0) { }
    right += dx;
    // STAND-IN: an empty test (a debug-only check's remains): right used twice keeps it a lifetime that
    // outweighs top, so right gets ECX and top EDX as in the original.
    if (right == 0) { }
    r.left = left + dx;
    r.top = top + dy;
    r.right = right;
    r.bottom = bottom + dy;
    call_iface(*P<u32>(self + 0x5c), 0x14, in.a, *P<u32>(self + 0x14), r.a, 0x1008000u, 0u);
    call_iface(G<u32>(0x004fd3c0), 0x14, old, *P<u32>(self + 0x5c), in.a, 0x1000000u, 0u);
}
DECOMP_THISCALL(0x00414fb0, FloatWindow_DrawPointer);

// DROPPED (STAND-IN): a function the original's linker dropped stood between 00414fb0
// and 00415900. Evidence: the import names lie in the exe in the order LINK met them; GetMessageA stands
// between UnionRect (first used at 00415099) and GetParent (00415951), but its only code left is WinMain's file
// (00463272); SetLastError stands between ExitProcess (00414bf7) and CreateDirectoryA (004297c4) and no game
// code calls it. INFERRED: that one function made both calls, and what it did.
#ifndef __clang__  // context only (VC5): dropped by the linker, only the names it lists count
void Dropped_00415440(u32 msg) {
    call_import(0x004770d8, 0u);
    call_import(0x004772a0, msg, 0u, 0u, 0u);
}
#endif

// STAND-IN FUNCTION StandIn_00415440_imports: INFERRED, made up (INFERRED.md, "Import slots"). LINK sorts the import
// slots of all DLLs together with an unstable sort, over every import it loaded, dropped ones included. The
// original's slot order (236 slots) comes out only if dropped code used three more imports, two of KERNEL32 and
// one of USER32, first met in this part of the link (one of 28 places from 0040f6b0's file to 00417d50's file).
// Not known: which imports (any three unused ones do; these are picked for being plain), which function or
// functions, and the code. No smaller set works; three imports at separate places work in 24,863 other ways.
#ifndef __clang__  // context only (VC5): dropped by the linker, only the names it lists count
extern "C" __declspec(dllimport) u32 __stdcall GetTickCount(void);
extern "C" __declspec(dllimport) u32 __stdcall GetCurrentProcessId(void);
extern "C" __declspec(dllimport) s32 __stdcall IsWindow(u32);
u32 StandIn_00415440_imports(u32 window) {
    if (IsWindow(window)) return GetTickCount();
    return GetCurrentProcessId();
}
#endif

// 00415440: the pointer image over the main view (the twin of 00414fb0): clipped to the view rectangle
// (00485220, moved by 004AAD24/004AAD28 when 00485210 is set), the old area at +78h (+80h when it holds a
// background), the background from the surface at 004FD3C4; no margin around the joined area. Keys for the
// match: frame_x declared before w (lea base order), h and dy declared after the Rects with dy after h
// (`dy + h` adds into dy's register), the combined arm's r stores before the s stores.
static void FloatWindow_DrawPointerInView(P<u8> self, u8 show) {
    u8 combined = 0;
    StackVar<Point> pt;
    StackVar<Rect> r;
    StackVar<Rect> u;
    StackVar<Rect> v;
    StackVar<Rect> in;
    StackVar<Rect> src;
    StackVar<Rect> s;
    StackVar<Rect> back;
    u32 h;
    s32 dy = 0;
    s32 dx = 0;
    call_import(0x004772d4, pt.a);
    u32 frame_x;
    h = 0;
    u32 w;
    u32 img = *P<u32>(self + 0x44);
    if (img != 0) {
        pt.x -= *P<s16>(img + 0x32);
        pt.y -= *P<s16>(img + 0x34);
        h = *P<u16>(img + 0x16);
        w = *P<u16>(img + 0x14);
    } else {
        w = 0;
    }
    r.left = pt.x;
    r.top = pt.y;
    r.right = w + pt.x;
    r.bottom = h + pt.y;
    if (G<u8>(0x00485210) != 0) {
        call_import(0x00477354, v.a, 0x00485220u);
        call_import(0x00477374, v.a, G<u32>(0x004aad24), G<u32>(0x004aad28));
    } else {
        call_import(0x00477354, v.a, 0x00485220u);
    }
    if (r.left < v.left) {
        dx = v.left - r.left;
        r.left = v.left;
        w = r.right - r.left;
    }
    if (r.top < v.top) {
        dy = v.top - r.top;
        r.top = v.top;
        h = r.bottom - r.top;
    }
    if (r.right > v.right) {
        r.right = v.right;
        w = r.right - r.left;
    }
    if (r.bottom > v.bottom) {
        r.bottom = v.bottom;
        h = r.bottom - r.top;
    }
    P<Rect> old = self + 0x78;
    call_import(0x004772a4, u.a, old, r.a);
    if (*P<u32>(self + 0x14) != 0 && *P<u32>(self + 0x80) != 0 && show != 0 && self[0x58] == 0 && u.right - u.left < 0x100 && u.bottom - u.top < 0x100)
        combined = 1;
    if (u.right > v.right) u.right = v.right;
    if (u.bottom > v.bottom) u.bottom = v.bottom;
    if (u.top < v.top) u.top = v.top;
    if (u.left < v.left) u.left = v.left;
    if (*P<u32>(self + 0x80) != 0 && show != 0 && combined == 0) {
        call_import(0x00477354, back.a, old);
        call_import(0x00477374, back.a, -v.left, -v.top);
        call_iface(G<u32>(0x004fd3c0), 0x14, old, G<u32>(0x004fd3c4), back.a, 0x1000000u, 0u);
    }
    *(s32*)(self.n() + 0x50) = -1;
    *(s32*)(self.n() + 0x54) = -1;
    if (*(u32*)(self.n() + 0x14) == 0 || self[0x58] != 0) return;
    *old = *P<Rect>(r.a);
    in.left = 0;
    if (combined != 0) {
        in.top = 0;
        in.right = u.right - u.left;
        in.bottom = u.bottom - u.top;
        call_import(0x00477354, src.a, u.a);
        call_import(0x00477374, src.a, -v.left, -v.top);
        call_iface(*P<u32>(self + 0x5c), 0x14, in.a, G<u32>(0x004fd3c4), src.a, 0x1000000u, 0u);
        u32 right;
        img = *P<u32>(self + 0x44);
        u16 frames = *P<u16>(img + 0x160);
        if (frames > 1) {
            if (*P<s32>(self + 0x48) >= (s32)frames) *P<u32>(self + 0x48) = 0;
            frame_x = *P<u16>(img + 0x14) * *P<u32>(self + 0x48);
            right = w + frame_x;
        } else {
            frame_x = 0;
            right = w;
        }
        r.left = frame_x + dx;
        r.right = right + dx;
        r.top = dy;
        r.bottom = dy + h;
        s.left = old->left - u.left;
        s.right = w + s.left;
        s.top = *P<s32>(self + 0x7c) - u.top;
        s.bottom = h + s.top;
        call_iface(*P<u32>(self + 0x5c), 0x14, s.a, *P<u32>(self + 0x14), r.a, 0x1008000u, 0u);
        call_iface(G<u32>(0x004fd3c0), 0x14, u.a, *P<u32>(self + 0x5c), in.a, 0x1000000u, 0u);
        return;
    }
    in.right = w;
    in.top = 0;
    in.bottom = h;
    call_import(0x00477354, src.a, u.a);
    call_import(0x00477374, src.a, -v.left, -v.top);
    call_iface(*P<u32>(self + 0x5c), 0x14, in.a, G<u32>(0x004fd3c4), src.a, 0x1000000u, 0u);
    s32 left, top, right, bottom;
    img = *P<u32>(self + 0x44);
    u16 frames = *P<u16>(img + 0x160);
    if (frames > 1) {
        if (*P<s32>(self + 0x48) >= (s32)frames) *P<u32>(self + 0x48) = 0;
        left = *P<u16>(img + 0x14) * *P<u32>(self + 0x48);
        right = w + left;
        top = 0;
        bottom = h;
    } else {
        left = in.left;
        top = in.top;
        right = in.right;
        bottom = in.bottom;
    }
    r.left = left + dx;
    r.right = right + dx;
    r.top = top + dy;
    r.bottom = bottom + dy;
    call_iface(*P<u32>(self + 0x5c), 0x14, in.a, *P<u32>(self + 0x14), r.a, 0x1008000u, 0u);
    call_iface(G<u32>(0x004fd3c0), 0x14, old, *P<u32>(self + 0x5c), in.a, 0x1000000u, 0u);
}
DECOMP_THISCALL(0x00415440, FloatWindow_DrawPointerInView);

// 00415900: window procedure shared by the game's windows (as 004272f0, with the message
// passed to interface method 24h); DefWindowProcA when no object is found.
static void Window_Dispatch24(u32 hwnd, u32 msg, u32 wparam, P<u32> lparam) {
    u32 obj = call_import(0x00477310, hwnd, 0xffffffebu);
    if (obj == 0) {
        if (msg == 1 && lparam != 0) {
            obj = *lparam;
            call_import(0x00477314, hwnd, 0xffffffebu, obj);
        } else {
            u32 parent = call_import(0x0047729c, hwnd);
            if (parent) obj = call_import(0x00477310, parent, 0xffffffebu);
            if (obj == 0) {
                call_import(0x00477358, hwnd, msg, wparam, lparam);
                return;
            }
        }
    }
    call_iface(obj, 0x24, hwnd, msg, wparam, lparam);
}
DECOMP_STDCALL(0x00415900, Window_Dispatch24);
