// obj17_00412670: object 17 of the game code, functions 00412670..00412a80; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

struct SpanPos {  // a position on the wrap-around track: offset at +0Ch, section (0..11) at +10h
    u8 pad0[0xc];
    s32 offset;  // +0Ch
    s32 section;  // +10h
};

// 00412670: is position a inside the span from b to c (each a section start from the table at
// 0047E410 plus an offset), going round the wrap-around when c comes before b? False for a
// section of b or c outside 0..11 or an offset of -1.
static bool Span2_Contains(P<SpanPos> a, P<SpanPos> b, P<SpanPos> c) {
    if (b->section < 0 || b->section > 11) return false;
    if (c->section < 0 || c->section > 11) return false;
    if (b->offset == -1 || c->offset == -1) return false;
    s32 start = (&G<u16>(0x0047e410))[b->section] + b->offset;
    s32 pos = (&G<u16>(0x0047e410))[a->section] + a->offset;
    s32 end = (&G<u16>(0x0047e410))[c->section] + c->offset;
    if (start <= end) return start <= pos && pos <= end;
    return start >= pos || pos >= end;
}
DECOMP_CDECL(0x00412670, Span2_Contains);

// A time of day: hours at +4, minutes at +8 (-1 when unset).
struct DayTime {
    u32 vtable;
    s32 minutes;  // +4
    s32 hours;  // +8
};

// 00412710: is the time `a` within the span from `b` to `c` (minutes of the day, the span may wrap
// past midnight)? False when b or c is unset (-1).
static bool DayTime_InSpan(P<DayTime> a, P<DayTime> b, P<DayTime> c) {
    if (b->minutes != -1 && c->minutes != -1 && b->hours != -1 && c->hours != -1) {
        s32 start = b->minutes + b->hours * 60;
        s32 pos = a->minutes + a->hours * 60;
        s32 end = c->minutes + c->hours * 60;
        if (start <= end) return start <= pos && pos <= end;
        return start <= pos || pos <= end;
    }
    return false;
}
DECOMP_CDECL(0x00412710, DayTime_InSpan);

// 004642f0: C runtime stream buffer: the next character without taking it, or
// -1 at the end. When the get area is used up but the put area holds more
// (+2Ch below +1Ch), the get area is extended over it first.
// DECOMP_FUNCS 41: STAND-IN for functions the original compiled before 0040cb10 (the count of functions before it sets its registers); 41 or more give its registers. The place of two C runtime functions that are linked from LIBCMT

// 0046c7c0: C runtime small-block heap: finds the region holding a block (a
// circular list of regions starting at 00482190, each with its address range at
// +10h..+14h). Returns the block's paragraph entry, and writes the region and
// the 4 KB page; 0 when the address isn't a small block.

// 00412790: is a between b and c, first by height and then by position? Each
// is a placed piece: position (+4, +8; -1 when unplaced; a 60-column grid),
// height (+0Ch) plus, when b's and c's kinds (+10h) are known, a per-kind
// height from the table at 0047E410. "Between" is the original's own test:
// with b <= c it means b <= a <= c; with b > c, a >= b or a <= c.
static bool Between(s32 a, s32 b, s32 c) {
    if (b <= c) {
        if (b <= a && a <= c) return true;
        return false;
    }
    if (b <= a || a <= c) return true;
    return false;
}
static bool Piece_IsBetween(P<s32> a, P<s32> b, P<s32> c) {
    s32 hb = 0, ha = 0, hc = 0;
    if (b[4] >= 0 && c[4] >= 0) {
        hb = (&G<u16>(0x0047e410))[b[4]];
        ha = (&G<u16>(0x0047e410))[a[4]];
        hc = (&G<u16>(0x0047e410))[c[4]];
    }
    hb += b[3];
    ha += a[3];
    hc += c[3];
    if (!Between(ha, hb, hc)) return false;
    if (b[1] == -1 || c[1] == -1 || b[2] == -1 || c[2] == -1) return false;
    s32 pb = b[1] + b[2] * 60;
    s32 pa = a[1] + a[2] * 60;
    s32 pc = c[1] + c[2] * 60;
    if (pb <= pc) {
        if (pb <= pa && pa <= pc) return true;
        return false;
    }
    if (pb <= pa || pa <= pc) return true;
    return false;
}
DECOMP_CDECL(0x00412790, Piece_IsBetween);

// 00412870: constructor: base 0044ae80, vtable 00477848, clears +11C..+128, sets +10C to 4.
static P<u8> Obj477848_Init(P<u8> self, u32 arg) {
    base_ctor(0x0044ae80, self, arg);
    *P<u32>(self) = 0x00477848;
    *P<u32>(self + 0x11c) = 0;
    *P<u32>(self + 0x120) = 0;
    *P<u32>(self + 0x124) = 0;
    self[0x128] = 0;
    *P<u32>(self + 0x10c) = 4;
    return self;
}
DECOMP_CONSTRUCTOR(0x00412870, Obj477848_Init);

// 004128b0: scalar deleting destructor around 004128d0.
// DECOMP_COMPILER_MADE M_00412870 M_004128d0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static u32 Obj477848_Delete(P<u8> self, u32 flags) {
    call_this(0x004128d0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004128b0, Obj477848_Delete);

// 004128d0: destructor of the class with vtable 00477848: frees the chain of nodes at
// +124h (next at +4), then its base (0044b050).
static void Obj477848_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477848;
    u32 node = *P<u32>(self + 0x124);
    while (node != 0) {
        u32 next = *P<u32>(node + 4);
        rt_call(0x00465cd0, node);
        node = next;
    }
    base_dtor(0x0044b050, self);
}
DECOMP_DESTRUCTOR(0x004128d0, Obj477848_Destroy);




// STAND-IN FUNCTION StandIn_00412940_fold: INFERRED, made up (INFERRED.md, "Functions that the linker merged"). LINK keeps one of
// several identical functions, and which one depends on the size, the number of references and the place of every
// function in the link, dropped ones included. One of a set of 12 dropped functions.
// Known: nothing but the set's result. This one: 48 bytes with 1 reference to a variable, in front of 00412940.
#ifndef __clang__  // context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_00412940_fold(u32 *p) { G<u32>(0x004fd378) = 1; p[1] = 1; p[2] = 2; p[3] = 3; }
#endif

// 00412940: acts on the object at +120h by its state (+64h): states 1, 4 and 5 run 0044caf0, state 2 runs
// 0044c170; none of those report success. With no object at +120h and the byte at +128h clear, asks
// 0044dc10 (on 004A98B0) and reports its answer.
static bool Obj_StepCurrent(P<u8> self) {
    bool ok = false;
    u32 cur = *P<u32>(self + 0x120);
    if (cur) {
        switch (*P<u32>(cur + 0x64)) {
        case 2:
            call_this(0x0044c170, cur, self, 0);
            break;
        case 1:
        case 4:
        case 5:
            call_this(0x0044caf0, cur);
            break;
        }
    } else if (self[0x128] == 0) {
        if (call_this(0x0044dc10, 0x004a98b0, self, 0)) ok = true;
    }
    return ok;
}
DECOMP_THISCALL(0x00412940, Obj_StepCurrent);

// 004129b0: true when the byte at +128h is zero.
static bool Obj_Byte128IsZero(P<u8> self) { return self[0x128] == 0 ? true : false; }
DECOMP_THISCALL(0x004129b0, Obj_Byte128IsZero);

// Fields through structs, so the compiler knows which accesses
// can't overlap and schedules them as the original does.

struct AcceptHost {
    u8 pad000[0x88];
    u32 answer;  // 88
    u8 pad08c[0x90];
    u32 pending;  // 11C
    u32 current;  // 120
    u8 pad124[0x4];
    u8 busy;  // 128
};
#pragma pack(1)
struct AcceptItem {
    u8 pad000[0x4];
    u32 owner;  // 4
    u32 reply;  // 8
    u8 pad00c[0x26];
    u32 answer;  // 32
    u16 state;  // 36
    u8 pad038[0x58];
    u8 abandoned;  // 90
};
#pragma pack()
// 004129c0: handles an incoming item. When the game isn't in mode 1 (004A9918), the item has no +04 owner and
// nothing is current (byte +128h clear): starts it (clearing a pending state at +11Ch through virtual slot 1Ch),
// makes it current and returns true. Otherwise sets state 2 if none, then 0044d630 decides: true queues the
// item's answer through 0044d5e0, false abandons it (0044d740, flags +90 and +36). Returns false then.
static bool Obj_Accept(P<AcceptHost> self, P<AcceptItem> item) {
    if (G<u32>(0x004a9918) != 1 && item->owner == 0 && self->busy == 0) {
        if (self->pending) call_virtual(self, 0x1c, 0u);
        self->busy = 1;
        self->current = item;
        call_this(0x0044c150, item, 1);
        item->answer = self->answer;
        return true;
    }
    if (self->pending == 0) {
        call_virtual(self, 0x1c, 2u);
        self->pending = 2;
    }
    if (call_this<bool>(0x0044d630, item)) {
        call_this(0x0044d5e0, item, item->reply == 0 ? 1u : 0u, 1);
        return false;
    }
    call_this(0x0044d740, item, 1);
    item->abandoned = 1;
    item->state = 2;
    return false;
}
DECOMP_THISCALL(0x004129c0, Obj_Accept);

// 00412a80: after 00405c40, drops the finished object at +120h (state at +64h is 0) and clears the flag at +128h;
// with no object, and the flag clear, hands the first queued item (+124h) to 0044c170 and unlinks and frees it.
static void Obj_ReleaseFinished(P<u8> self) {
    call_this(0x00405c40, self);
    u32 cur = *P<u32>(self + 0x120);
    if (cur) {
        if (*P<u32>(cur + 0x64) == 0) {
            *P<u32>(self + 0x120) = 0;
            self[0x128] = 0;
        }
        return;
    }
    u32 node = *P<u32>(self + 0x124);
    if (node && self[0x128] == 0) {
        call_this(0x0044c170, *P<u32>(node), self, 1);
        node = *P<u32>(self + 0x124);
        if (node) {
            *P<u32>(self + 0x124) = *P<u32>(node + 4);
            rt_call(0x00465cd0, node);
        }
    }
}
DECOMP_THISCALL(0x00412a80, Obj_ReleaseFinished);
