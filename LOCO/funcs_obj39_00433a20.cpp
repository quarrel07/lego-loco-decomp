// obj39_00433a20: object 39 of the game code, functions 00433a20..004363c0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
#include <stdlib.h>
#include <math.h>

#ifndef __clang__
// The pointer containers as the original's source wrote them (Visual C++ 5.0 only): a class template per
// container, instantiated per record class. VC5 emits an instance's members and its ??_G at the end of each object
// that builds one (LINK keeps the first: 00410510's, 00412140 .. 004125c0 for the 10Ch-byte record). The record classes of that list
// (vtables 00477820, 00477488, 004777D0), named as the tool names their constructors' classes (config/classes.tsv),
// so their ??_G are one COMDAT with the other objects'; DECOMP_SIZE: the size the tool lays out a derived class with.
// Every slot is a template member: LINK's identical-function folding (on with /OPT:REF) keeps one copy of the members
// whose code does not depend on the record (00424xxx, 004356xx); those with a static constant (the 1.1 literals, a
// switch table) are never folded, as in the original (one Set, Insert, KeyCompare per instance).
struct TRecName11 { char c[11]; };
struct TRecBlock20 { u32 d[5]; };
struct M_004369d0 { u32 f4; Rect r8; u8 b18; u32 f1c; u32 f20; virtual ~M_004369d0(); };  // DECOMP_SIZE 0x24
struct M_00405790 : M_004369d0 { u8 b24; u32 f28; u32 f2c; Rect r30;  // DECOMP_SIZE 0x88
    u32 f40, f44, f48, f4c, f50, f54, f58, f5c, f60, f64, f68, f6c;
    u8 b70; u32 f74; u32 f78; TRecName11 n7c; M_00405790(s32, s16, u32, u32); virtual ~M_00405790(); };
struct M_004580a0 : M_00405790 { u32 f88; u8 b8c, b8d, b8e; TRecBlock20 k90; TRecBlock20 ka4; u32 fb8; u32 fbc; u8 bc0;
    Rect rc4; Rect rd4; u32 fe4; Rect re8; Rect rf8; u32 f108; virtual ~M_004580a0(); };
struct M_00422ec0 : M_00405790 { u8 b88; u16 w8a; u32 f8c; u32 f90; u8 b94; u32 f98, f9c, fa0;  // DECOMP_SIZE 0xa4
    M_00422ec0(u32, s16, s8, s32, s32); virtual ~M_00422ec0(); };
struct M_00433a20 : M_00405790 { u8 b88, b89, b8a;  // DECOMP_SIZE 0xec
    u32 f8c, f90, f94, f98, f9c, fa0, fa4, fa8, fac, fb0, fb4, fb8, fbc, fc0, fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
    u8 be4; u32 fe8; M_00433a20(u32); virtual ~M_00433a20(); };
struct M_004533f0 : M_00433a20 { u32 fec; virtual ~M_004533f0(); };  // DECOMP_SIZE 0xf0
struct M_004326f0 : M_00433a20 { u32 fec, ff0; M_004326f0(u32); virtual ~M_004326f0(); };  // DECOMP_SIZE 0xf4
struct TDeletable { virtual void Delete(u32 flags); };   // a record: slot 0 is its deleting destructor
template <class T, u32 N = 10> struct PtrArrayT {   // vtable 00477798 for T = M_004580a0
    u32* items; u32 cap;
    virtual void Resize(u32 n);   // 00435d10
    PtrArrayT();
    PtrArrayT(u32 n);
    virtual ~PtrArrayT();
    virtual void Clear();
    virtual u32 Remove(u32 i);
    virtual void DeleteAt(u32 i);
    virtual void ClearAll();
    virtual void DeleteAll();
    virtual u32 At(u32 i);
    virtual u32 Get(u32 i);
    virtual void AddCopy(u32 id, void* rec);
    virtual u32 Set(u32 i, u32 v);
    virtual u32 Size() { return cap; }
    virtual bool Has(u32 i);
    u32 Item(u32 i) { return items[i]; }   // INFERRED: with this accessor in the sorted list's Set, only 00424290 gets [ecx+edi] in its last load
};
template <class T, u32 N = 10> struct PtrListT : PtrArrayT<T, N> {   // vtable 00477758 for T = M_004580a0
    u32 count;
    PtrListT();
    PtrListT(u32 n);
    virtual ~PtrListT();
    virtual u32 Remove(u32 i);
    virtual void ClearAll();
    virtual void DeleteAll();
    virtual u32 Size() { return count; }
    virtual int Append(u32 v);
    virtual u32 Set(u32 i, u32 v);
    virtual int IndexOf(u32 v);
};
template <class T, u32 N = 10> struct SortedListT : PtrListT<T, N> {   // vtables 00477b78 (T = M_00405790), 00477ae8 (M_00422ec0, 100), 00477f88 (M_004533f0), 00478018 (M_004326f0)
    u32 keyOff; u32 keyKind;
    SortedListT();
    SortedListT(u32 n);
    virtual u32 Set(u32 i, u32 v);
    virtual void Sort(s32 lo, s32 hi);
    virtual int Find(u32 key, u32 lo, u32 hi);
    virtual int Insert(u32 i, u32 item);
    virtual s32 KeyCompare(u32 a, u32 b);
    virtual ~SortedListT();
    virtual u32 SetKey(u32 off, u32 kind);
    virtual int IndexOf(u32 key);   // 004244b0: the sorted list's override of slot 14
    virtual u32 SortAll();
    virtual bool IsUnsorted();
    virtual int Append(u32 key);    // 004362b0: the sorted list's override of slot 13
};
template <class T, u32 N> inline PtrArrayT<T, N>::PtrArrayT() {
    cap = 0; items = 0;
    u32* d = (u32*)::operator new(N * 4);
    items = d;
    mem_set(d, 0, N * 4);
    if (items != 0) cap = N;
    else cap = 0;
    if (cap == 0) items = 0;
}
template <class T, u32 N> inline PtrArrayT<T, N>::PtrArrayT(u32 n) { cap = 0; items = 0; PtrArrayT<T, N>::Resize(n); }
template <class T, u32 N> inline PtrArrayT<T, N>::~PtrArrayT() { u32* d = items; cap = 0; if (d) ::operator delete(d); items = 0; }
template <class T, u32 N> inline PtrListT<T, N>::PtrListT() { count = 0; }
template <class T, u32 N> inline PtrListT<T, N>::PtrListT(u32 n) : PtrArrayT<T, N>(n) { count = 0; }
template <class T, u32 N> inline PtrListT<T, N>::~PtrListT() { count = 0; }
template <class T, u32 N> void PtrArrayT<T, N>::AddCopy(u32 id, void* rec) { Set(id, (u32)new T(*(T*)rec)); }
template <class T, u32 N> u32 PtrArrayT<T, N>::Set(u32 i, u32 v) {
    if (i >= cap) Resize(1 - (u32)(s64)((double)(u64)i * -1.1));
    u32 o = items[i];
    if (o) { delete (T*)o; items[i] = 0; }
    items[i] = v;
    return items[i];
}
template <class T, u32 N> int PtrListT<T, N>::Append(u32 v) {
    if (count >= cap) Resize(1 - (u32)(s64)((double)(u64)count * -1.1));
    count++;
    if (Set(count - 1, v)) return count - 1;
    count--;
    return -1;
}
template <class T, u32 N> u32 PtrListT<T, N>::Set(u32 i, u32 v) {
    if (i > count) return 0;
    if (i >= cap) Resize(1 - (u32)(s64)((double)(u64)i * -1.1));
    u32 o = items[i];
    if (o) { delete (T*)o; items[i] = 0; }
    items[i] = v;
    return *(u32*)(i * 4 + (u32)items);
}
template <class T, u32 N> int PtrListT<T, N>::IndexOf(u32 v) {
    int r = -1;
    if (!v) return -1;
    for (u32 i = 0; i < count; i++)
        if (items[i] == v) { r = i; break; }
    return r;
}
template <class T, u32 N> void PtrArrayT<T, N>::Resize(u32 want) {
    u32 size = cap;
    if (size > want) {
        while (size > want) {
            if (items[size - 1] != 0) break;
            size--;
        }
    } else {
        size = want;
    }
    u32* old = items;
    if (size > 0u) {
        u32* block = (u32*)::operator new(size * 4);
        items = block;
        mem_set(block, 0, size * 4);
    }
    if (old != 0) {
        if (size > 0u) {
            u32 n = size < cap ? size : cap;
            mem_copy(items, old, n * 4);
        }
        ::operator delete(old);
    }
    u32 kept;
    if (items != 0) kept = size;
    else kept = 0;
    cap = kept;
    if (kept == 0) items = (u32*)kept;
}
template <class T, u32 N> void PtrArrayT<T, N>::Clear() { Resize(0); }
template <class T, u32 N> u32 PtrArrayT<T, N>::Remove(u32 i) {
    if (i >= cap) return 0;
    u32 r = At(i);
    items[i] = 0;
    return r;
}
template <class T, u32 N> void PtrArrayT<T, N>::DeleteAt(u32 i) {
    u32 item = Remove(i);
    if (item != 0) ((TDeletable*)item)->Delete(1);
}
template <class T, u32 N> void PtrArrayT<T, N>::ClearAll() {
    u32 i = 0;
    if (cap > 0) {
        do {
            items[i] = 0;
            i++;
        } while (i < cap);
    }
}
template <class T, u32 N> void PtrArrayT<T, N>::DeleteAll() {
    u32 i = 0;
    if (cap > 0) {
        do {
            DeleteAt(i);
            i++;
        } while (i < cap);
    }
}
template <class T, u32 N> u32 PtrArrayT<T, N>::At(u32 i) {
    if (i >= cap) return 0;
    return items[i];
}
template <class T, u32 N> u32 PtrArrayT<T, N>::Get(u32 i) { return At(i); }
template <class T, u32 N> bool PtrArrayT<T, N>::Has(u32 i) {
    return i < cap && items[i] != 0;
}
template <class T, u32 N> u32 PtrListT<T, N>::Remove(u32 i) {
    u32 item = At(i);
    if (item) {
        if (i < count - 1) {
            u32 next = i + 1;
            u32* it = items;
            memmove(it + i, it + next, (count - next) * 4);
        }
        u32* it2 = items;
        it2[count - 1] = 0;
        count -= 1;
    }
    return item;
}
template <class T, u32 N> void PtrListT<T, N>::ClearAll() {
    while (count) Remove(count - 1);
}
template <class T, u32 N> void PtrListT<T, N>::DeleteAll() {
    while (count) DeleteAt(count - 1);
}
template <class T, u32 N> inline SortedListT<T, N>::SortedListT() { keyOff = 0; keyKind = 0; }
template <class T, u32 N> inline SortedListT<T, N>::SortedListT(u32 n) : PtrListT<T, N>(n) { keyOff = 0; keyKind = 0; }
template <class T, u32 N> inline SortedListT<T, N>::~SortedListT() { }
template <class T, u32 N> u32 SortedListT<T, N>::Set(u32 i, u32 v) {
    if (i > count) return 0;
    if (i >= cap) Resize(1 - (u32)(s64)((double)(u64)i * -1.1));
    u32 o = items[i];
    if (o) { delete (T*)o; items[i] = 0; }
    items[i] = v;
    return Item(i);
}
template <class T, u32 N> int SortedListT<T, N>::Append(u32 key) {
    u32 i;
    if (keyKind > 0u) {
        i = 0;
        while (i < count && Has(i) && KeyCompare(key, At(i)) > 0) i++;
    } else {
        i = count;
    }
    return Insert(i, key);
}
template <class T, u32 N> int SortedListT<T, N>::IndexOf(u32 key) {
    u32 n = count;
    int r = -1;
    if (n > 0) r = Find(key, 0, n - 1);
    return r;
}
template <class T, u32 N> void SortedListT<T, N>::Sort(s32 lo_, s32 hi_) {
    s32 lo = lo_, hi = hi_;
    u32 pivot = items[(hi + lo) / 2];
    do {
        s32 c = KeyCompare(items[lo], pivot);
        while (c < 0) {
            lo++;
            c = KeyCompare(items[lo], pivot);
        }
        c = KeyCompare(pivot, items[hi]);
        while (c < 0) {
            hi--;
            c = KeyCompare(pivot, items[hi]);
        }
        if (lo > hi) break;
        u32* it = items;
        lo++;
        u32 t = it[lo - 1];
        it[lo - 1] = it[hi];
        *(u32*)((u32)items + hi * 4) = t;
        hi--;
    } while (lo <= hi);
    if (lo_ < hi) Sort(lo_, hi);
    if (lo < hi_) Sort(lo, hi_);
}
template <class T, u32 N> int SortedListT<T, N>::Find(u32 key, u32 lo, u32 hi) {
    if (hi - lo <= 2) {
        while (lo <= hi && KeyCompare(key, items[lo]) > 0) lo++;
        if (lo <= hi && key == items[lo]) return lo;
        return -1;
    }
    u32 mid = ((hi - lo) >> 1) + lo;
    if (KeyCompare(key, items[mid]) < 0) return Find(key, lo, mid);
    return Find(key, mid, hi);
}
template <class T, u32 N> int SortedListT<T, N>::Insert(u32 index, u32 item) {
    u32 n = count;
    if (index > n) return -1;
    if (n + 1 > cap) Resize((s32)(s64)((double)(u64)n * 1.1));
    if (index != count) {
        u32* it = items;
        memmove(it + (index + 1), it + index, (count - index) * 4);
        items[index] = 0;
    }
    Set(index, item);
    count += 1;
    return index;
}
template <class T, u32 N> s32 SortedListT<T, N>::KeyCompare(u32 a, u32 b) {
    s32 r;
    switch ((s32)keyKind) {
    case -4:
    case -3:
        r = *(s32*)(a + keyOff) - *(s32*)(b + keyOff);
        break;
    case -2:
        r = (s32)*(s16*)(a + keyOff) - (s32)*(s16*)(b + keyOff);
        break;
    case -1:
        r = (u32)*(u16*)(a + keyOff) - (u32)*(u16*)(b + keyOff);
        break;
    default:
        r = memcmp((void*)(a + keyOff), (void*)(b + keyOff), keyKind);
    }
    if (r == 0) r = a - b;
    return r;
}
template <class T, u32 N> u32 SortedListT<T, N>::SetKey(u32 off, u32 kind) {
    keyOff = off;
    keyKind = kind;
    SortAll();
    return 0;
}
template <class T, u32 N> u32 SortedListT<T, N>::SortAll() {
    u32 n = count;
    if (n > 1) Sort(0, n - 1);
    return 0;
}
template <class T, u32 N> bool SortedListT<T, N>::IsUnsorted() {
    s32 cmp = -1;
    s32 i = 0;
    s32 last = count - 1;
    for (; i < last; i++) {
        if (cmp >= 0) break;
        cmp = KeyCompare(items[i], items[i + 1]);
    }
    return cmp < 0;
}
#endif

static const u32 LoadStringA = 0x0047738c;   // import table slot
struct Walker433 {
    u32 vtable;
    u8 pad04[0x3c];
    P<u8> owner;                // +40h: the owner object (see below)
    u8 pad44[0x20];
    u32 f64, f68;               // +64h, +68h
    u8 pad6c[0x10];
    u8 text[10];                // +7Ch
    u8 pad86[2];
    u8 f88, f89;                // +88h, +89h
    u8 pad8a[2];
    u32 f8c, f90, f94, f98, f9c, fa0, fa4, fa8, fac, fb0, fb4;
    u8 padb8[0xc4 - 0xb8];
    u32 fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
    u8 fe4;
    u8 pade5[3];
    u32 fe8;
};

// 00433a20: constructor (base 00405790 with -1, 0, 0): sets its marks to "none" (-1) and, when the owner has
// a text (+14Dh), uses it (00405e20; the party text 0047E4FC switches on the party flag), else
// picks a random loaded string for its own text.
static P<Walker433> Walker433_Construct(P<u8> self, u32 param) {
    base_ctor(0x00405790, self, param, 0xffffffffu, 0u, 0u);
    *P<u32>(self) = 0x00477f18;
    P<Walker433> w = self;
    w->f89 = 0;
    w->f88 = 4;
    w->fe4 = 0;
    w->f94 = G<u32>(0x004a99b4);
    P<u8> owner = w->owner;
    w->f64 = param;
    w->f68 = 0;
    w->f8c = 0;
    w->f90 = 0;
    w->fdc = 0;
    w->f98 = 0xffffffff;
    w->f9c = 0xffffffff;
    w->fd4 = 0xffffffff;
    w->fd8 = 0xffffffff;
    w->fcc = 0xffffffff;
    w->fd0 = 0xffffffff;
    w->fa8 = 0xffffffff;
    w->fac = 0xffffffff;
    w->fc4 = 0xffffffff;
    w->fc8 = 0xffffffff;
    w->fb0 = 0xffffffff;
    w->fb4 = 0xffffffff;
    w->fe0 = 0;
    w->fa0 = 0;
    w->fa4 = 0;
    w->fe8 = 0;
    if (owner != 0) {
        if (*P<u8>(owner + 0x14d) != 0) {
            call_this(0x00405e20, self, owner + 0x14d);
            u8 kind;
            if (w->owner == 0)
                kind = 0;
            else
                kind = *P<u8>(w->owner + 8);
            if (kind == 7) call_this(0x00434870, 0x00485448u);
            if (rt_call(0x00471480, owner + 0x14d, 0x0047e4fcu) == 0) {
                G<u8>(0x0048548c) = 1;
                G<u32>(0x00485490) = G<u32>(0x004a99b4);
            }
        } else if (*P<u32>(owner + 0x170) == 0x4d) {
            call_import(LoadStringA, *P<u32>(G<u32>(0x004aa4a0) + 0xc), (s32)rt_call(0x00466150) % 0x31 + 2, (u32)self + 0x7c, 10u);
        } else {
            call_import(LoadStringA, *P<u32>(G<u32>(0x004aa4a0) + 0xc), (s32)rt_call(0x00466150) % 0xb + 0x33, (u32)self + 0x7c, 10u);
        }
    }
    return self;
}
DECOMP_CONSTRUCTOR(0x00433a20, Walker433_Construct);
#pragma intrinsic(abs)

// 00433bc0: deleting form of the destructor that calls 00433be0.
// DECOMP_COMPILER_MADE M_00433a20: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u8> Obj8_DestroyDelete(P<u8> self, u32 flags) {
    call_this(0x00433be0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00433bc0, Obj8_DestroyDelete);

struct SlotOwner {  // holds up to five users (+A4h) and their count (+8Eh)
    u8 pad00[0x8e];
    u8 count;         // +8Eh
    u8 pad8f[0x15];
    u32 slots[5];     // +A4h
};
struct SlotUser {
    u32 vtable;
    u8 pad04[0x8c];
    P<SlotOwner> owner;  // +90h
};
#pragma function(abs)

// 00433be0: destructor (vtable 00477F18): when it has an owner (+90h), clears this object's entry
// among the owner's five slots and decrements the owner's count; then the base part 00405870.
static void SlotUser_Destroy(P<SlotUser> self) {
    *P<u32>(self) = 0x00477f18;
    if (self->owner != 0) {
        for (u32 i = 0; i < 5; i++) {
            if (self->owner->slots[i] == self.a) {
                self->owner->slots[i] = 0;
                self->owner->count = self->owner->count - 1;
                break;
            }
        }
        self->owner = 0u;
    }
    base_dtor(0x00405870, self);
}
DECOMP_DESTRUCTOR(0x00433be0, SlotUser_Destroy);

struct TimedObj {
    u32 vtable;       // 00
    u8 pad04[0x20];
    u8 flag24;        // 24
    u8 pad25[0x63];
    u8 count;         // 88
    u8 pad89[0x17];
    u32 deadline;     // A0
    u32 stamp;        // A4
};
#pragma intrinsic(abs)

// 00433c50: runs 00405C40, then when the stamp at +A4h is set and more than 180 time units
// older than the clock (004A99B4): decrements the count byte (+88h) if nonzero, clears
// +A0h, sets the flag at +24h and runs virtual method 44h (0).
static void Timed_Step(P<TimedObj> self, u32) {
    call_this(0x00405c40, self);
    if (self->stamp != 0 && (s32)self->stamp + 0xb4 < G<s32>(0x004a99b4)) {
        if (self->count > 0) self->count--;
        self->deadline = 0;
        self->flag24 = 1;
        call_virtual(self, 0x44, 0u);
    }
}
DECOMP_THISCALL(0x00433c50, Timed_Step);
#pragma pack(1)
struct JUnitId { u32 vt; s32 id; };
struct JGroupDef { u8 pad0[0x516]; u8 max; u8 pad517; s16 ids[5]; };
struct JGroup;
struct JUnit { u8 pad0[0x40]; P<JUnitId> unit; u8 pad44[0x90 - 0x44]; P<JGroup> group; };
struct JGroup { u8 pad0[0x40]; P<JGroupDef> def; u8 pad44[0x8e - 0x44]; u8 count; u8 pad8f[0xa4 - 0x8f]; P<JUnit> members[5]; };
#pragma pack()
static inline s32 JUnit_Id(P<JUnitId> u) { return u == 0 ? -1 : u->id; }
#pragma function(abs)
// 00433ca0: moves this unit to a group that has room: it leaves its current group (+90h), then
// for each group of the list object 004A9994 (count 004A99A0, slot 20h) whose kind (+40h) lists the
// unit's id among its five ids and has fewer members than its maximum, takes the first free member
// slot. The list object is a global object: `&G<u32>(0x004a9994)` gives the original's vtable register.
static void Unit_JoinGroup(P<JUnit> self) {
    if (self->group) {
        for (u32 i = 0; i < 5; i++) {
            if (self->group->members[i] == self) {
                self->group->members[i] = P<JUnit>(0u);
                self->group->count--;
                break;
            }
        }
        self->group = P<JGroup>(0u);
    }
    for (u32 n = 0; n < G<u32>(0x004a99a0); n++) {
        if (self->group) return;
        P<JGroup> g = call_virtual(&G<u32>(0x004a9994), 0x20, n);
        if (g == 0) continue;
        P<JGroupDef> def = g->def;
        if (g->count < def->max) {
            bool found = false;
            u32 j = 0;
            P<s16> ids = P<s16>(&def->ids[0]);
            while (j < 5) {
                if (*ids == JUnit_Id(self->unit)) { found = true; break; }
                j++;
                ids++;
            }
            if (found) {
                for (u32 k = 0; k < 5; k++) {
                    if (g->members[k] == 0) {
                        g->members[k] = self;
                        g->count++;
                        self->group = g;
                        break;
                    }
                }
            }
        }
    }
}
DECOMP_THISCALL(0x00433ca0, Unit_JoinGroup);

// An object that follows the pointer: its center at +8/+0Ch, the place it was grabbed at +4Ch/+50h,
// the last pull (dx, dy and its length) at +0D4h..+0DCh.
struct Puller {
    u8 pad0[8];
    s32 cx;         // +8
    s32 cy;         // +C
    u8 pad10[0x4c - 0x10];
    Point grab;     // +4C
    u8 pad54[0xd4 - 0x54];
    s32 dx;         // +D4
    s32 dy;         // +D8
    s32 length;     // +DC
};

// Is (x, y) the "no point" value (-1, -1)?
static inline bool NoPoint(s32 x, s32 y) {
    return x == -1 && y == -1;
}
#pragma intrinsic(abs)

// 00433dc0: the point the object is pulled toward by (x, y) ((-1, -1): none; the grab point, the
// pull cleared): the pull from the grab point and its length (sqrt), then the center moved by the
// pull, at most `limit` on each axis. The pull is read back from its fields (+0D4h/+0D8h): written
// with locals, the compiler gave x and self each other's registers.
static Point Puller_Target(P<Puller> self, Point at, s32 limit) {
    Point p;
    if (NoPoint(at.x, at.y)) {
        self->dx = 0;
        self->dy = 0;
        self->length = 0;
        return self->grab;
    }
    self->dx = at.x - self->grab.x;
    self->dy = at.y - self->grab.y;
    self->length = (s32)sqrt((double)(self->dx * self->dx + self->dy * self->dy));
    s32 a;
    if (self->dx < 0) { a = abs(self->dx); if (limit < a) a = limit; p.x = self->cx - a; }
    else { a = abs(self->dx); if (limit < a) a = limit; p.x = self->cx + a; }
    if (self->dy < 0) { a = abs(self->dy); if (limit < a) a = limit; p.y = self->cy - a; }
    else { a = abs(self->dy); if (limit < a) a = limit; p.y = self->cy + a; }
    return p;
}
DECOMP_THISCALL(0x00433dc0, Puller_Target);

struct TileRecord { u8 pad0[8]; u8 kind; u8 pad9[0x14 - 9]; u16 width; u16 height; };  // +8, +14h, +16h
struct TileObj { u8 pad0[0x40]; P<TileRecord> record; };  // +40h

// The kind of an object: the byte at +8 of its record (+40h), 0 without one.
static inline u8 Tile_ObjKind(P<TileObj> o) { return o->record == 0 ? (u8)0 : o->record->kind; }
// The kind of a tile object found on the grid, 0 for none.
static inline u16 Tile_KindOf(P<TileObj> t) { if (t != 0) return Tile_ObjKind(t); return 0; }
// A world coordinate's grid cell (16 units each), -1 left of or above the grid.
#define TILE_CELL(v) ((v) < 0 ? -1 : (v) >> 4)
#pragma function(abs)

// 00433ec0: looks for a tile object of the kind `want` under a unit at `pos`: the tile (x + 4 in
// sixteenths; 00455620 of the grid 004AAD08) is tried at the feet (y, kind 8 units only), then half
// the height (+16h) lower, then the full height lower at the right edge (width +14h minus 4 added to
// x); returns the tile found when its kind is `want`, else 0.
// DECOMP_PLAIN
static u32 Unit_FindTile(P<TileObj> self, u16 want, Point pos) {
    P<TileObj> t;
    if (Tile_ObjKind(self) == 8) {
        t = call_this(0x00455620, 0x004aad08u, TILE_CELL(pos.x + 4), TILE_CELL(pos.y), 0u);
        if (Tile_KindOf(t) == want) return t;
    }
    t = call_this(0x00455620, 0x004aad08u, TILE_CELL(pos.x + 4), TILE_CELL((self->record->height >> 1) + pos.y), 0u);
    if (Tile_KindOf(t) == want) return t;
    t = call_this(0x00455620, 0x004aad08u, TILE_CELL(self->record->width - 4 + pos.x), TILE_CELL(self->record->height + pos.y), 0u);
    return Tile_KindOf(t) == want ? (u32)t : 0;
}
DECOMP_THISCALL(0x00433ec0, Unit_FindTile);
#pragma intrinsic(abs)

// 00434030: a two-argument method that returns false.
static bool Handler2_ReturnFalse(P<u8> self, u32 a, u32 b) { return false; }
DECOMP_THISCALL(0x00434030, Handler2_ReturnFalse);
#pragma function(abs)

// 00434040: decides what to do at time `t`: 0 when it is before the start time at +0A0h or
// this is the object 004855B0 while 004855B4 is set; otherwise sets the flag at +24h and
// asks 00412710 whether the time falls in the span of the object at +90h (2) or, when it
// does not fall in that of the object at +8Ch, returns 1; else 3.
static u32 Timer_Decide(P<u8> self, s32 t) {
    if (*P<s32>(self + 0xa0) > t) return 0;
    if (G<u32>(0x004855b0) == self && G<u8>(0x004855b4) != 0) return 0;
    if (*P<u8>(self + 0x24) == 0) *P<u8>(self + 0x24) = 1;
    u32 tm = rt_call(0x004674e0, PARAM_ADDR(t, 0));
    if (*P<u32>(self + 0x90) != 0) {
        u32 o = *P<u32>(*P<u32>(self + 0x90) + 0x40);
        if (call_fn<bool>(0x00412710, tm, o + 0x534, o + 0x548)) return 2;
    }
    P<u32> other = *P<u32>(self + 0x8c);
    if (other != 0) {
        u32 o = other[0x40 / 4];
        if (!call_fn<bool>(0x00412710, tm, o + 0x534, o + 0x548)) return 1;
    }
    return 3;
}
DECOMP_THISCALL(0x00434040, Timer_Decide);

struct Walker {
    u32 vt;
    u8 pad4[0x20];
    u8 active;  // +24h
    u8 pad25[0x4c - 0x25];
    Point cell;  // +4Ch
    u8 pad54[0x88 - 0x54];
    u8 health;  // +88h
    u8 pad89[3];
    P<Walker> follow;  // +8Ch
    P<Walker> leader;  // +90h
    u8 pad94[0xa0 - 0x94];
    s32 wake_time;  // +A0h
    s32 a4;  // +A4h
    Point pending;  // +A8h
    u8 padb0[0xc4 - 0xb0];
    Point last;  // +C4h
};

static inline bool Points_Same(Point a, Point b) {
    return a.x == b.x && a.y == b.y;
}
// 00434100: reacts to event `kind` (1..3) for an active walker (unless the one at 4855B0 is flagged
// by 4855B4): kind 1 and 2 compare its cell with its follow target (+8Ch) / leader (+90h; none:
// virtual slot 50h) and when they are the same bump the byte at +88h (cap 7) and deactivate; kind 3
// bumps it by 2. Kind 2 with a match wakes an hour on; otherwise kinds 1-3 pick the next wake time
// (now + 10 + random % 21; kind 3 only when 48548C is clear). Finally the pending cell (+A8h) moves
// to +C4h and is cleared. False when nothing was done.
static bool Walker_OnEvent(P<Walker> self, u32 kind) {
    if (self->active == 0 || (G<u32>(0x004855b0) == self && G<u8>(0x004855b4) != 0)) return false;
    self->a4 = 0;
    P<Walker> leader;
    switch (kind) {
    default:
        goto tail;
    case 0:
        goto tail;
    case 1:
        if (Points_Same(self->cell, self->follow->cell)) {
            if (self->health <= 6) self->health = self->health + 1;
            self->active = 0;
        }
        self->wake_time = (s32)rt_call(0x00466150) % 0x15 + 10 + G<s32>(0x004a99b4);
        goto tail;
    case 2:
        leader = self->leader;
        if (leader != 0) {
            if (Points_Same(self->cell, leader->cell)) {
                if (self->health <= 6) self->health = self->health + 1;
                self->active = 0;
                self->wake_time = G<s32>(0x004a99b4) + 0xe10;
                goto tail;
            }
            self->wake_time = (s32)rt_call(0x00466150) % 0x15 + 10 + G<s32>(0x004a99b4);
            goto tail;
        } else {
            call_virtual(self, 0x50);
            goto tail;
        }
    case 3:
        if (self->health <= 6) self->health = self->health + 2;
        if (G<u8>(0x0048548c) != 0) goto tail;
        self->wake_time = (s32)rt_call(0x00466150) % 0x15 + 10 + G<s32>(0x004a99b4);
    }
tail:
    self->last = self->pending;
    self->pending.x = -1;
    self->pending.y = -1;
    return true;
}
DECOMP_THISCALL(0x00434100, Walker_OnEvent);

// rand() (00466150) between lo and hi, either way round (a macro in the original: its arguments
// are read again where they're used).
#define C6_RANDOM_BETWEEN(lo, hi) \
    ((lo) <= (hi) ? ((hi) - (lo) + 1 == 0 ? (lo) : (s32)rt_call(0x00466150) % ((hi) - (lo) + 1) + (lo)) \
                  : ((lo) - (hi) + 1 == 0 ? (hi) : (s32)rt_call(0x00466150) % ((lo) - (hi) + 1) + (hi)))

struct Mover {
    u32 vt;
    u8 pad4[0x20];
    u8 active;  // +24h
    u8 pad25[0xcc - 0x25];
    Point cell;  // +CCh
};
struct Sprite {
    u8 pad0[0x18];
    u8 state;  // +18h
    u8 pad19[0x40 - 0x19];
    u32 owner;  // +40h
    u8 pad44[0x4c - 0x44];
    s32 x;  // +4Ch
    s32 y;  // +50h
};
struct SpriteOwner {
    u8 pad0[0x62c];
    u8 wanders;  // +62Ch
};

// 00434260: moves toward the sprite: without a ready sprite (state 1) or with 004FD198 clear it
// forgets its cell (-1, -1) and, when active, resolves it (00433dc0). With one it asks the sprite
// for its bounds (004583c0); when the sprite's owner wanders (+62Ch) it goes to a random point of
// the bounds (virtual slot 40h), otherwise to the sprite's position.
static void Mover_Follow(P<Mover> self, P<Sprite> sprite) {
    Rect bounds;
    if (sprite == 0 || sprite->state != 1 || G<u8>(0x004fd198) == 0) {
        self->cell.x = -1;
        self->cell.y = -1;
        if (self->active != 0) {
            call_this<Point>(0x00433dc0, self, *P<Point>(&self->cell), 0u);
        }
        return;
    }
    if (!call_this<bool>(0x004583c0, sprite, P<Rect>(&bounds)) || P<SpriteOwner>(sprite->owner)->wanders == 0) {
        call_virtual(self, 0x40, sprite->x, sprite->y);
        return;
    }
    s32 x = C6_RANDOM_BETWEEN(bounds.left, bounds.right);
    s32 y = C6_RANDOM_BETWEEN(bounds.top, bounds.bottom);
    call_virtual(self, 0x40, x, y);
}
DECOMP_THISCALL(0x00434260, Mover_Follow);

// 004343b0: redraws the area (a rectangle passed by value) through 00405e60.
static void Sprite_RedrawInForwarder(P<u8> self, Rect area, u32 a, u32 b) {
    call_this(0x00405e60, self, area, a, b);
}
DECOMP_THISCALL(0x004343b0, Sprite_RedrawInForwarder);

struct NearObj {
    u8 pad0[0x4c];
    Point pos;  // +4Ch
    u8 pad54[0xa8 - 0x54];
    Point target;  // +0A8h
};
struct NearRec {
    u32 f0;
    P<NearObj> obj;  // +4
};
struct NearTable {
    u32 count;
    u32 f4;
    P<P<NearRec> > entries;  // +8
};
// 004343f0: the index of the entry of `table` whose object is nearest (0045C7A0) to this object's
// target (+0A8h/+0ACh), skipping entries in state 80h or FFh (0045DD80); `fallback` when none is
// nearer than this object itself.
static u32 NearObj_Nearest(P<NearObj> self, P<NearTable> table, u32 fallback) {
    u32 best = call_fn<u32>(0x0045c7a0, *P<Point>(&self->pos), *P<Point>(&self->target));
    u32 result = fallback;
    for (u32 i = 0; i < table->count; i++) {
        u8 state = call_this<u8>(0x0045dd80, table, fallback, i);
        switch (state) {
        case 0x80:
        case 0xff:
            break;
        default: {
            u32 d = call_fn<u32>(0x0045c7a0, *P<Point>(&table->entries[i]->obj->pos), *P<Point>(&self->target));
            if (d < best) {
                best = d;
                result = i;
            }
        }
        }
    }
    return result;
}
DECOMP_THISCALL(0x004343f0, NearObj_Nearest);

// 004344a0: base step (00405e20), then when the object at +40h is of kind 7 (byte
// at +8) restarts 00434870 on the member at 00485448; a name equal to "PARTY"
// sets the flag at 0048548c and copies 004a99b4 to 00485490.
static void Obj_NameStep(P<u8> self, u32 name) {
    call_this(0x00405e20, self, name);
    u8 kind;
    if (*P<u32>(self + 0x40) == 0) kind = 0;
    else kind = *P<u8>(*P<u32>(self + 0x40) + 8);
    if (kind == 7) call_this(0x00434870, 0x00485448u);
    if (rt_call(0x00471480, name, 0x0047e4fcu) == 0) {
        G<u8>(0x0048548c) = 1;
        G<u32>(0x00485490) = G<u32>(0x004a99b4);
    }
}
DECOMP_THISCALL(0x004344a0, Obj_NameStep);

// The buffer under the two lists of 00434500: vtable, data at +4 and capacity at +8 cleared,
// then sized by 00435d10 to `n` entries.
static P<u8> Buffer478070_Construct(P<u8> self, u32 n) {
    *P<u32>(self) = 0x00478070;
    *P<u32>(self + 8) = 0;
    *P<u32>(self + 4) = 0;
    call_this(0x00435d10, self, n);
    return self;
}
// The buffer's destructor: the original only ever inlined it (its body shows in the scalar deleting destructor
// 00436320 and in 00435ca0): vtable 00478070, count cleared, the data freed and cleared.
// DECOMP_DTOR_OF Buffer478070_Construct
static void Buffer478070_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00478070;
    *P<u32>(self + 8) = 0;
    if (*P<u32>(self + 4) != 0) rt_call(0x00465cd0, *P<u32>(self + 4));
    *P<u32>(self + 4) = 0;
}
// DECOMP_SYMBOLS 4: STAND-IN, register choices of the list members 00435a10, 00435c00, 004360b0 and 004361e0 this file compiles (names in front of the first use of the list templates; 4 of every 8 match, measured 0-72)
// DECOMP_TEMPLATE_CLASS SortedListT<M_004326f0> 0x18: for VC5 the list is the class template instance (block above)
static P<u8> List478018_Construct(P<u8> self, u32 n) {
    base_ctor(Buffer478070_Construct, self, n);
    *P<u32>(self + 0xc) = 0;
    *P<u32>(self) = 0x00478018;
    *P<u32>(self + 0x10) = 0;
    *P<u32>(self + 0x14) = 0;
    return self;
}
// DECOMP_TEMPLATE_CLASS SortedListT<M_004533f0> 0x18: for VC5 the list is the class template instance (block above)
static P<u8> List477f88_Construct(P<u8> self, u32 n) {
    *P<u32>(self) = 0x00477fe0;
    *P<u32>(self + 8) = 0;
    *P<u32>(self + 4) = 0;
    call_this(0x00435d10, self, n);
    *P<u32>(self + 0xc) = 0;
    *P<u32>(self) = 0x00477f88;
    *P<u32>(self + 0x10) = 0;
    *P<u32>(self + 0x14) = 0;
    return self;
}

// The class's vtable store and the field stores are written on the object's plain address (`.a`): with the
// destructor (004345f0, an earlier source file) this is one class for VC5, the compiler makes the vtable store and the
// class's deleting destructor right after this constructor, as in the original (004345d0 before 004345f0).
// 00434500: constructor of the class with vtable 00477f70 (destructor 004345f0): two members
// built by 004493a0 (+4, +20h), two lists of 100 entries built inline (+4Ch, +64h), the
// fields +3Ch, +40h, +44h cleared, then the lists' virtual slot 4Ch called (0x7C, 10) and
// (0xC, -4).
static P<u8> Obj477f70_Construct(P<u8> self) {
    member_ctor(0x004493a0, self + 4);
    member_ctor(0x004493a0, self + 0x20);
    member_ctor(List478018_Construct, self + 0x4c, 0x64u);
    member_ctor(List477f88_Construct, self + 0x64, 0x64u);
    *P<u32>(self.a) = 0x00477f70;
    *P<u32>(self.a + 0x3c) = 0;
    *P<u32>(self.a + 0x40) = 0;
    *P<u8>(self.a + 0x44) = 0;
    call_virtual(self.a + 0x4c, 0x4c, 0x7cu, 10u);
    call_virtual(self.a + 0x64, 0x4c, 0xcu, (u32)-4);
    return self;
}
DECOMP_CONSTRUCTOR(0x00434500, Obj477f70_Construct);

// 004345d0: scalar deleting destructor.
// DECOMP_COMPILER_MADE M_00434500: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Delete_Via004345f0(P<u32> self, u8 flags) {
    call_this(0x004345f0, self);
    if ((flags & 1) != 0) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004345d0, Delete_Via004345f0);
static void Buffer477fe0_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477fe0;
    u32 data = *P<u32>(self + 4);
    *P<u32>(self + 8) = 0;
    if (data != 0) rt_call(0x00465cd0, data);
    *P<u32>(self + 4) = 0;
}
static void Buffer478070_Destroy_x3(P<u8> self) {
    *P<u32>(self) = 0x00478070;
    u32 data = *P<u32>(self + 4);
    *P<u32>(self + 8) = 0;
    if (data != 0) rt_call(0x00465cd0, data);
    *P<u32>(self + 4) = 0;
}
// DECOMP_TEMPLATE_CLASS SortedListT<M_004533f0> 0x18: for VC5 the list is the class template instance (block above)
static void List477f88_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477f88;
    *P<u32>(self + 0xc) = 0;
    base_dtor(Buffer477fe0_Destroy, self);
}
// DECOMP_TEMPLATE_CLASS SortedListT<M_004326f0> 0x18: for VC5 the list is the class template instance (block above)
static void List478018_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00478018;
    *P<u32>(self + 0xc) = 0;
    base_dtor(Buffer478070_Destroy_x3, self);
}

// 004345f0: destructor of the class with vtable 00477f70: two list members (+64h, +4Ch)
// destroyed inline, then two members destroyed by 004493f0 (+20h, +4).
static void Obj477f70_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477f70;
    member_dtor(List477f88_Destroy, self + 0x64);
    member_dtor(List478018_Destroy, self + 0x4c);
    member_dtor(0x004493f0, self + 0x20);
    member_dtor(0x004493f0, self + 4);
}
DECOMP_DESTRUCTOR(0x004345f0, Obj477f70_Destroy);

// the display mode (004851F4) is m
inline bool Mode_Is(u32 m) { return G<u32>(0x004851f4) == m; }

// 00434690: in display mode 3, tells every item of the lists at +4Ch and +64h
// (virtual slot 40h) its own position (+0A8h, +0ACh).
static void Obj_RepositionBothLists(P<u8> self) {
    if (Mode_Is(3)) {
        u32 list = self + 0x4c;
        u32 i = 0;
        if (call_virtual(list, 0x2c) > 0u) {
            do {
                P<u32> item = call_virtual(list, 0x20, i);
                call_virtual(item, 0x40, item[0x2a], item[0x2b]);
                i++;
            } while (i < call_virtual(list, 0x2c));
        }
        list = self + 0x64;
        i = 0;
        if (call_virtual(list, 0x2c) > 0u) {
            do {
                P<u32> item = call_virtual(list, 0x20, i);
                call_virtual(item, 0x40, item[0x2a], item[0x2b]);
                i++;
            } while (i < call_virtual(list, 0x2c));
        }
    }
}
DECOMP_THISCALL(0x00434690, Obj_RepositionBothLists);

// 00434720: one step of an object with two part lists (+4Ch and +64h; list
// methods: 20h item, 2Ch count, 50h): a flag +44h clears 300 time units after
// +48h (004A99B4); each part of the first list is linked to the next (its
// method 3Ch), and of the second list only the active ones (+18h = 1); with
// more than one entry at +40h, the second list's method 50h runs inside the
// lock +20h (00449410/00449420). EAX is left as the original leaves it.
// The first loop asks for item i + 1 and steps i last: that gives `next` the weight to take EDI
// before i (the second loop's `i++` first form is the original's there).
static void PartLists_Step(P<u8> self) {
    if (self[0x44] && *P<s32>(self + 0x48) + 300 < G<s32>(0x004a99b4)) self[0x44] = 0;
    u32 list = self + 0x4c;
    u32 next = call_virtual(list, 0x20, 0u);
    u32 i;
    for (i = 0; i < call_virtual(list, 0x2c); ) {
        u32 cur = next;
        next = call_virtual(list, 0x20, i + 1);
        call_virtual(cur, 0x3c, next);
        i++;
    }
    list = self + 0x64;
    next = call_virtual(list, 0x20, 0u);
    for (i = 0; i < call_virtual(list, 0x2c); ) {
        i++;
        u32 cur = next;
        next = call_virtual(list, 0x20, i);
        if (*P<u8>(cur + 0x18) == 1) call_virtual(cur, 0x3c, next);
    }
    if (*P<u32>(self + 0x40) < 2) {
        leave_eax(self);
        return;
    }
    call_this(0x00449410, self + 0x20);
    call_virtual(list, 0x50);
    call_this(0x00449420, self + 0x20);
}
DECOMP_THISCALL(0x00434720, PartLists_Step);

// 00434800: tells every item (virtual slot 4) of the two lists at +4Ch and +64h.
static void Obj_NotifyBothLists(P<u8> self, u32 /*unused*/) {
    u32 list = self + 0x4c;
    u32 i = 0;
    if (call_virtual(list, 0x2c) > 0u) {
        do {
            u32 item = call_virtual(list, 0x20, i);
            call_virtual(item, 0x04);
            i++;
        } while (i < call_virtual(list, 0x2c));
    }
    list = self + 0x64;
    i = 0;
    if (call_virtual(list, 0x2c) > 0u) {
        do {
            u32 item = call_virtual(list, 0x20, i);
            call_virtual(item, 0x04);
            i++;
        } while (i < call_virtual(list, 0x2c));
    }
}
DECOMP_THISCALL(0x00434800, Obj_NotifyBothLists);

// 00434870: when the count at +3Ch is above 1, runs the member at +4 under its
// lock (00449410 / 00449420) with virtual slot 50h of the object at +4Ch.
static void Obj_LockedUpdate(P<u32> self) {
    if (self[0x3c / 4] >= 2) {
        call_this(0x00449410, self + 1);
        call_virtual(self + 0x13, 0x50);
        call_this(0x00449420, self + 1);
    }
}
DECOMP_THISCALL(0x00434870, Obj_LockedUpdate);

// 004348a0: draws a panel's two item lists (at +64h, then +4Ch) inside the
// rectangle through each item's method 2Ch (with `extra` and 0), but only on
// pass 0 or below (16-bit). The first list is ordered by top edge (+0Ch): it
// stops at the first item starting below the rectangle. Declared void: callers
// see the second list's last count, or their own EAX when the pass is skipped.
static void Panel_DrawItems(P<u8> self, s16 pass, Rect r, u32 extra) {
    if (pass > 0) return;
    u32 list = self + 0x64;
    for (u32 i = 0; i < call_virtual(list, 0x2c); i++) {
        u32 item = call_virtual(list, 0x20, i);
        call_virtual(item, 0x2c, r, extra, 0u);
        if (*P<s32>(item + 0xc) > r.bottom) break;
    }
    list = self + 0x4c;
    for (u32 k = 0; k < call_virtual(list, 0x2c); k++) {
        u32 item = call_virtual(list, 0x20, k);
        call_virtual(item, 0x2c, r, extra, 0u);
    }
}
DECOMP_THISCALL(0x004348a0, Panel_DrawItems);

// 00434970: in display mode 3, tells every item of the list at +4Ch that has no value
// at +90h and whose owner (+40h) has the flag at +16Ch set (virtual slot 50h).
static void Obj_ActivateItems(P<u8> self) {
    if (Mode_Is(3)) {
        u32 list = self + 0x4c;
        u32 i = 0;
        if (call_virtual(list, 0x2c) > 0u) {
            do {
                P<u32> item = call_virtual(list, 0x20, i);
                if (item[0x24] == 0 && *P<u8>(item[0x10] + 0x16c) != 0) call_virtual(item, 0x50);
                i++;
            } while (i < call_virtual(list, 0x2c));
        }
    }
}
DECOMP_THISCALL(0x00434970, Obj_ActivateItems);

struct MakerInfo {
    u8 pad0[0x40];
    s32 related;
    s32 other;
};
struct MakerTarget {
    u8 pad0[0x158];
    u16 count;
};
struct MadeObject {
    u32 vtbl;
    u8 pad[0x14];
    u8 ok;
    u8 pad2[0x8c - 0x19];
    u32 first;
};
struct Maker {
    u8 pad0[0x3c];
    u32 countB;
    u32 countA;
    u8 pad1[0x4c - 0x44];
    u32 listB;
    u8 pad2[0x64 - 0x50];
    u32 listA;
};

// DECOMP_FUNCS 1: not the first function the original compiled in its file (as the
// first, each return gets its own epilogue)

// 004349d0: makes the object of the given kind: refused (0) when its related entries (+40h,
// +44h of the entry for `kind`) are in the wrong state; by the kind's type (00446030) it makes a
// 0F4h-byte one (7, constructor 004326F0, list +4Ch, count +3Ch) or a 0F0h-byte one (8, 004533D0,
// list +64h, count +40h); one that is not ready (+18h) is deleted again and gives 0; else it
// gets `a` at +8Ch, is set up by virtual slot 0Ch (b, c), added to the list (slot 34h) and counted.
// `res` is set to 0 only in the default case: the zero then stays in ESI
// with `res`, as the original's `cmp eax, esi` tests and the new's empty null arm show.
static P<MadeObject> Maker_Make(P<Maker> self, u32 kind, u32 a, u32 b, u32 c) {
    P<MakerInfo> info = call_this(0x00446ea0, 0x004855e8u, kind);
    P<MakerTarget> rel = call_this(0x00446ea0, 0x004855e8u, info->related);
    P<MakerTarget> other = call_this(0x00446ea0, 0x004855e8u, info->other);
    if (info->related != -1) {
        if (rel == 0 || rel->count == 0) return (P<MadeObject>)0u;
    }
    u32 res;
    if (other != 0 && other->count > 0) return (P<MadeObject>)0u;
    switch ((u8)rt_call(0x00446030, kind)) {
    case 7:
        res = new_object(0xf4, 0x004326f0, kind);
        if (res == 0) break;
        if (P<MadeObject>(res)->ok != 1) {
            call_virtual(res, 0, 1u);
            res = 0;
            break;
        }
        P<MadeObject>(res)->first = a;
        call_virtual(res, 0xc, b, c);
        call_virtual(self.a + 0x4c, 0x34, res);
        self->countB++;
        break;
    case 8:
        res = new_object(0xf0, 0x004533d0, kind);
        if (res == 0) break;
        if (P<MadeObject>(res)->ok != 1) {
            call_virtual(res, 0, 1u);
            res = 0;
            break;
        }
        P<MadeObject>(res)->first = a;
        call_virtual(res, 0xc, b, c);
        call_virtual(self.a + 0x64, 0x34, res);
        self->countA++;
        break;
    default:
        res = 0;
        break;
    }
    return P<MadeObject>(res);
}
DECOMP_THISCALL(0x004349d0, Maker_Make);

struct KindRecord { u8 pad0[8]; u8 kind; };  // +8: the kind byte
struct KindObj {
    u32 vt;
    u8 pad4[0x40 - 4];
    P<KindRecord> record;  // +40h
    u8 pad44[0x4c - 0x44];
    u32 a, b;              // +4Ch, +50h
};
struct TwoLists {
    u32 vt;
    u8 lock1[0x1c];   // +4
    u8 lock2[0x1c];   // +20h
    u32 count1;       // +3Ch
    u32 count2;       // +40h
    u8 f44;
    u8 pad45[0x4c - 0x45];
    u32 list1[6];     // +4Ch
    u32 list2[6];     // +64h
};

// The kind of an object: the byte at +8 of its record (+40h), 0 without one.
static inline u8 Obj_Kind(P<KindObj> obj) {
    return obj->record == 0 ? (u8)0 : obj->record->kind;
}
// The game mode in 004851F4 is 3.
static inline bool Mode_Is3() { return G<u32>(0x004851f4) == 3; }

// 00434b60: removes `obj` (kind 7 or 8) from its list (+4Ch or +64h, methods 38h and 0Ch under
// the lock at +4 or +20h, 00449410/00449420). If it was there: the list's count (+3Ch or +40h)
// drops, in mode 3 with `notify` an event goes to 004FD220 (00423ab0), and the object deletes
// itself (virtual slot 0 with 1). The lock call is written in each kind's arm (VC5 merges them into one).
static void Lists_Remove(P<TwoLists> self, P<KindObj> objp, u8 notify) {
    KindObj* obj = objp.n();
    if (obj == 0) return;
    TwoLists* s = self.n();
    s32 kind = Obj_Kind(objp);
    u32* count;
    u32 found;
    if (kind == 7) {
        found = call_method(self.a + 0x4c, 0xc, call_method(self.a + 0x4c, 0x38, objp));
        count = &s->count1;
        call_this(0x00449410, self.a + 4);
    } else if (kind == 8) {
        found = call_method(self.a + 0x64, 0xc, call_method(self.a + 0x64, 0x38, objp));
        count = &s->count2;
        call_this(0x00449410, self.a + 0x20);
    } else {
        return;
    }
    if (found == objp) {
        *count = *count - 1;
        if (Mode_Is3() && notify == 1)
            call_this(0x00423ab0, 0x004fd220u, 0x3860u, 0u, 0x57u, obj->a, obj->b, 1u);
        call_virtual(obj, 0, 1u);
    }
    if (kind == 7) {
        call_this(0x00449420, self.a + 4);
        return;
    }
    if (kind == 8) call_this(0x00449420, self.a + 0x20);
}
DECOMP_THISCALL(0x00434b60, Lists_Remove);

static inline bool ModeIs3() { return G<u32>(0x004851f4) == 3; }

// 00434c50: while the game mode (004851F4) is 3, offers the event (a, b) to the objects of the
// two lists at +4Ch and +64h (count slot 2Ch, item slot 20h; the first list only for active
// items, byte +24h = 1) through slot 8, stopping at the first that takes it; the takers are
// reported to 004854C8 (if 0048556C is 1; for the second list only while 004855AC is clear) and
// 004852A0 (if 0048557C is 1). True if one took it.
static bool Lists_Offer(P<u8> self, u32 a, u32 b) {
    bool taken = false;
    if (ModeIs3()) {
        P<u8> list = self + 0x4c;
        for (u32 i = 0; i < call_virtual(list, 0x2c) && !taken; i++) {
            P<u8> item = call_virtual(list, 0x20, i);
            if (item != 0 && item[0x24] == 1 && call_virtual<bool>(item, 8, a, b)) {
                if (G<u8>(0x0048556c) == 1) call_this(0x004113a0, 0x004854c8u, item);
                if (G<u8>(0x0048557c) == 1) call_this(0x0042d040, 0x004852a0u, item);
                taken = true;
            }
        }
        list = self + 0x64;
        for (u32 j = 0; j < call_virtual(list, 0x2c) && !taken; j++) {
            P<u8> item = call_virtual(list, 0x20, j);
            if (call_virtual<bool>(item, 8, a, b)) {
                if (G<u8>(0x0048556c) == 1 && G<u8>(0x004855ac) == 0) call_this(0x004113a0, 0x004854c8u, item);
                if (G<u8>(0x0048557c) == 1) call_this(0x0042d040, 0x004852a0u, item);
                taken = true;
            }
        }
    }
    return taken;
}
DECOMP_THISCALL(0x00434c50, Lists_Offer);

struct Piece {  // a piece placed on the grid
    u32 vtable;
    u32 id;  // +4
    u8 kind;  // +8
    u8 pad_9[0x168 - 9];
    u8 w;  // +168h
    u8 h;  // +169h
    u8 d;  // +16Ah
    u8 top_w;  // +16Bh: the size of its upper part
    u8 top_h;  // +16Ch
    u8 pad_16d;
    u8 cells[16][9][7];  // +16Eh
    u8 pad_55e[0x590 - 0x55e];
    u32 need_count;  // +590h: how many matching items in its area trigger it
    u32 pad_594;
    P<u32> need_kind;  // +598h: the kind they must be (-1: any), or 0
    u8 pad_59c[0x5c4 - 0x59c];
    u32 full_count;  // +5C4h: how many counted items fill it
    u32 pad_5c8;
    P<u32> full_kind;  // +5CCh: the kind counted (-1: any), or 0
    u8 pad_5d0[0x5f8 - 0x5d0];
    s32 delay;  // +5F8h: frames before it can trigger again (< 0: once)
};
struct PlacedPiece {  // an object placed on the grid
    u8 pad_0[0x18];
    u8 placed;  // +18h
    u8 pad_19[0x40 - 0x19];
    P<Piece> piece;  // +40h
    u8 pad_44[0x88 - 0x44];
    s16 x;  // +88h
    s16 y;  // +8Ah
    u8 pad_8c[0xb8 - 0x8c];
    s32 ready_at;  // +B8h: the frame it can trigger again at (0: not yet triggered)
    u32 counted;  // +BCh: the counted items so far
    u8 fixed;  // +C0h
};
struct SceneItem {  // an item of the scene's list
    u8 pad_0[0x40];
    P<u32> kind;  // +40h: its kind object (the kind number at +4)
    u8 pad_44[8];
    s32 x;  // +4Ch
    s32 y;  // +50h
};
struct Scene {  // the scene's fields used to check a piece's area
    u8 pad_0[0x4c];
    u32 items;  // +4Ch: the list of items (virtual Count at 2Ch, Get at 20h)
};

static const u32 PtInRect = 0x0047734c;
static const u32 SetRect = 0x00477384;
static inline bool PlayModeIs(u32 mode) { return G<u32>(0x004851f4) == mode; }

// 00434d70: checks the area around placed piece `obj` (its upper part grown by one cell each way, 16 pixels
// a cell): when its kind has trigger lists and the mode (4851F4h) is 3, counts the scene's items inside the
// area of the trigger kind (+598h) and of the counted kind (+5CCh, into obj +BCh); enough of the first, or
// more counted than +5C4h, restart the piece's timer (frame 4A99B4h + 60) and act (00458820, 004588b0,
// 00435580 with the area). Returns 1 when the first fired.
static u8 Scene_CheckPieceArea(P<Scene> self, P<PlacedPiece> obj) {
    StackBuf area(0x10);
    u8 hit = 0;
    u8 full = 0;
    if (obj->placed != 1) return 0;
    P<Piece> kind = obj->piece;
    P<u32> need(&kind->need_count);
    if (*need <= 0 && kind->full_count <= 0) return 0;
    if ((obj->ready_at != 0 && kind->delay < 0) || obj->ready_at > kind->delay + G<s32>(0x004a99b4)) return 0;
    s32 x = obj->x;
    s32 y = obj->y;
    call_import(SetRect, area.a, (int)(x * 16 - 16), (int)((y - kind->h + kind->top_h - 2) * 16), (int)((kind->top_w + x + 1) * 16),
                (int)((y + kind->top_h + 1) * 16));
    if (PlayModeIs(3)) {
        if ((*need > 0 && kind->need_kind != 0) || (kind->full_count > 0 && kind->full_kind != 0)) {
            u16 count = 0;
            u16 i = 0;
            u32 list = P<u32>(&self->items);
            if (call_virtual(list, 0x2c) > 0) {
                do {
                    P<SceneItem> item = call_virtual(list, 0x20, (u32)i);
                    u8 inside = call_import(PtInRect, area.a, item->x, item->y);
                    if (kind->need_kind != 0 && inside) {
                        u32 want = *kind->need_kind;
                        if (item->kind[1] == want || want == 0xffffffff) {
                            if (++count >= *need) hit = 1;
                        }
                    }
                    if (kind->full_kind != 0 && inside) {
                        u32 want = *kind->full_kind;
                        if (item->kind[1] == want || want == 0xffffffff) obj->counted++;
                    }
                    i++;
                } while (i < call_virtual(list, 0x2c));
            }
            if (obj->counted > kind->full_count) {
                full = 1;
                obj->counted = 0;
            }
            if (hit == 1) {
                obj->ready_at = G<s32>(0x004a99b4) + 0x3c;
                call_this(0x00458820, obj, need);
                call_this(0x004588b0, obj, need);
                call_this(0x00435580, self, *P<Rect>(area.a), need);
            }
            if (full == 1) {
                obj->ready_at = G<s32>(0x004a99b4) + 0x3c;
                call_this(0x00458820, obj, P<u32>(&kind->full_count));
                call_this(0x004588b0, obj, P<u32>(&kind->full_count));
                call_this(0x00435580, self, *P<Rect>(area.a), P<u32>(&kind->full_count));
            }
        }
    }
    return hit;
}
DECOMP_THISCALL(0x00434d70, Scene_CheckPieceArea);


struct MaskTarget {  // the object whose mask (at +10h of its +40h member) is tested by 0042c950
    u8 pad0[0x10];
    u32 mask;  // +10h
};
struct HitPiece {  // a piece: rectangle at +8, flag at +24h, x shift at +30h, image at +40h
    u8 pad0[8];
    Rect rect;  // +8
    u8 padr[0x24 - 0x18];
    u8 flag;  // +24h
    u8 pad1[0x30 - 0x25];
    s32 shift;  // +30h
    u8 pad2[0x40 - 0x34];
    P<MaskTarget> image;  // +40h
};
struct PieceList {  // a list class: count at slot 2Ch, item at slot 20h
    u32 vtable;
};
struct HitHolder {  // two lists at +4Ch and +64h
    u8 pad0[0x4c];
    PieceList front;  // +4Ch
    u8 pad1[0x64 - 0x50];
    PieceList back;  // +64h
};

// 00435020: tests the rectangle `area` against the pieces of the list at +4Ch (result 7) and, if none
// answered, the list at +64h (result 8): for each visible piece (flag at +24h) whose rectangle
// meets `area`, the overlap is moved into the piece's own coordinates (minus its corner, plus +30h
// in x) and 0042c950 asks its image whether that part is set. Returns 0, 7 or 8.
static u32 Holder_Hit(P<HitHolder> self, Rect area) {
    u32 result = 0;
    u32 i = 0;
    P<PieceList> list = &self->front;
    StackBuf found(16);
    StackBuf local(16);
    while (i < call_virtual(list, 0x2c) && result == 0) {
        P<HitPiece> piece = call_virtual(list, 0x20, i);
        if (piece->flag != 0) {
            if (call_import(0x0047726c, found.a, PARAM_ADDR(area, 0), P<Rect>(&piece->rect)) != 0) {
                *P<Rect>(local.a) = *P<Rect>(found.a);
                call_import(0x00477374, local.a, -piece->rect.left, -piece->rect.top);
                call_import(0x00477374, local.a, piece->shift, 0u);
                if (call_this<bool>(0x0042c950, piece->image->mask, *P<Rect>(local.a))) result = 7;
            }
        }
        i++;
    }
    i = 0;
    list = &self->back;
    while (i < call_virtual(list, 0x2c) && result == 0) {
        P<HitPiece> piece = call_virtual(list, 0x20, i);
        if (piece->flag != 0) {
            if (call_import(0x0047726c, found.a, PARAM_ADDR(area, 0), P<Rect>(&piece->rect)) != 0) {
                *P<Rect>(local.a) = *P<Rect>(found.a);
                call_import(0x00477374, local.a, -piece->rect.left, -piece->rect.top);
                call_import(0x00477374, local.a, piece->shift, 0u);
                if (call_this<bool>(0x0042c950, piece->image->mask, *P<Rect>(local.a))) result = 8;
            }
        }
        i++;
    }
    return result;
}
DECOMP_THISCALL(0x00435020, Holder_Hit);

struct HitMask {  // a piece's image: its mask at +10h, the reach of its layer test at +16Ah
    u8 pad0[0x10];
    u32 mask;  // +10h
    u8 pad14[0x16a - 0x14];
    u8 reach;  // +16Ah
};
struct HitThing {  // a piece: rectangle at +8, flag at +24h, x shift at +30h, image at +40h, layer at +50h
    u8 pad0[8];
    Rect rect;  // +8
    u8 padr[0x24 - 0x18];
    u8 flag;  // +24h
    u8 pad1[0x30 - 0x25];
    s32 shift;  // +30h
    u8 pad2[0x40 - 0x34];
    P<HitMask> image;  // +40h
    u8 pad3[0x50 - 0x44];
    s32 layer;  // +50h
};
struct HitList {  // a list class: count at slot 2Ch, item at slot 20h
    u32 vtable;
};
struct HitOwner {  // two lists at +4Ch and +64h
    u8 pad0[0x4c];
    HitList front;  // +4Ch
    u8 pad1[0x64 - 0x50];
    HitList back;  // +64h
};
#pragma intrinsic(abs)

// 00435200: 00435020 for the piece `obj` (without one it is 00435020 itself): tests `area` against
// the other visible pieces of the list at +4Ch (result 7), then the list at +64h (result 8), that
// are within obj's reach (image +16Ah) in layer (+50h). For the first list both images must be set
// in the overlap (0042c950 each, in their own coordinates); for the second their bitmaps must
// overlap (0042a540). Returns 0, 7 or 8.
static u32 Holder_HitPiece(P<HitOwner> self, Rect area, P<HitThing> obj) {
    u32 result = 0;
    if (obj == 0) return call_this(0x00435020, self, area);
    u8 reach = obj->image->reach;
    u32 i = 0;
    P<HitList> front = &self->front;
    StackBuf mine(16);
    StackBuf theirs(16);
    StackBuf found(16);
    while (i < call_virtual(front, 0x2c) && result == 0) {
        P<HitThing> piece = call_virtual(front, 0x20, i);
        if (piece->flag != 0 && piece != obj && abs(piece->layer - obj->layer) < (s32)reach) {
            if (call_import(0x0047726c, found.a, PARAM_ADDR(area, 0), P<Rect>(&piece->rect)) != 0) {
                *P<Rect>(mine.a) = *P<Rect>(found.a);
                call_import(0x00477374, mine.a, -piece->rect.left, -piece->rect.top);
                call_import(0x00477374, mine.a, piece->shift, 0u);
                if (call_this<bool>(0x0042c950, piece->image->mask, *P<Rect>(mine.a))) {
                    *P<Rect>(theirs.a) = *P<Rect>(found.a);
                    call_import(0x00477374, theirs.a, -obj->rect.left, -obj->rect.top);
                    call_import(0x00477374, theirs.a, obj->shift, 0u);
                    if (call_this<bool>(0x0042c950, obj->image->mask, *P<Rect>(theirs.a))) result = 7;
                }
            }
        }
        i++;
    }
    i = 0;
    P<HitList> back = &self->back;
    while (i < call_virtual(back, 0x2c) && result == 0) {
        P<HitThing> piece = call_virtual(back, 0x20, i);
        if (piece->flag != 0 && piece != obj && abs(piece->layer - obj->layer) < (s32)reach) {
            if (call_import(0x0047726c, found.a, PARAM_ADDR(area, 0), P<Rect>(&piece->rect)) != 0) {
                *P<Rect>(mine.a) = *P<Rect>(found.a);
                call_import(0x00477374, mine.a, -piece->rect.left, -piece->rect.top);
                call_import(0x00477374, mine.a, piece->shift, 0u);
                *P<Rect>(theirs.a) = *P<Rect>(found.a);
                call_import(0x00477374, theirs.a, -obj->rect.left, -obj->rect.top);
                call_import(0x00477374, theirs.a, obj->shift, 0u);
                if (call_this<bool>(0x0042a540, obj->image->mask, *P<Rect>(theirs.a), piece->image->mask, *P<Rect>(mine.a))) result = 8;
            }
        }
        i++;
    }
    return result;
}
DECOMP_THISCALL(0x00435200, Holder_HitPiece);

struct ItemKindC6 {
    u32 pad0;
    u32 id;  // +4
};
struct Widget {
    u32 vt;
    u8 pad4[4];
    Point pos;  // +8
    u8 pad10[8];
    u8 mode;  // +18h
    u8 pad19[0x40 - 0x19];
    P<ItemKindC6> kind;  // +40h
    u8 pad44[0x64 - 0x44];
    u32 idle_frame;  // +64h
    u32 timer;  // +68h
};
struct HitEvent {
    u32 pad0;
    u32 pad4;
    P<u32> kind;  // +8: points at the kind id (-1 = any)
    u8 padc[8];
    s32 frame;  // +14h
    s16 variant;  // +18h
    u8 pad1a[2];
    u32 delay;  // +1Ch
};
#pragma function(abs)

// 00435580: for each widget of the list at +4Ch whose kind matches the event's (or any) and
// whose position lies inside the area, and which has no timer running: starts the event's
// animation (frame -1 = none: only the idle frame), sets the timer to the event's delay and
// plays sound 571Eh and shows the info panel for the widget unless the sound is muted. The position is
// copied into a Point before PtInRect (as a by-value POINT argument is): that gives the original's
// x-then-y loads and registers.
static void WidgetPanel_Hit(P<u8> self, Rect area, P<HitEvent> ev) {
    u32 list = self + 0x4c;
    u32 i = 0;
    if (call_virtual(list, 0x2c) > 0u) {
        do {
            P<Widget> w = call_virtual(list, 0x20, i);
            Point p;
            if ((w->kind->id == *ev->kind || *ev->kind == 0xffffffff) &&
                (p = w->pos, (u8)call_import(0x0047734c, P<Rect>(&area), p.x, p.y) != 0) && w->timer == 0 &&
                ev->frame != -1) {
                if (ev->frame != 0) {
                    call_virtual(w, 0x18, ev->frame, (s32)ev->variant, 0u);
                    if (w->mode == 1) {
                        w->timer = ev->delay + G<u32>(0x004a99b4);
                    } else {
                        call_virtual(w, 0x18, w->idle_frame, -1, 0u);
                    }
                    if (G<u8>(0x00485328) == 0 && !(G<u8>(0x004a9f78) == 1 && G<u16>(0x004aa288) == 3)) {
                        call_this(0x00447930, 0x004855e8u, 0x571eu);
                        call_this(0x00459180, 0x004a9ef0u, w);
                    }
                } else {
                    call_virtual(w, 0x1c, (s32)ev->variant);
                    w->timer = ev->delay + G<u32>(0x004a99b4);
                    if (G<u8>(0x00485328) == 0 && !(G<u8>(0x004a9f78) == 1 && G<u16>(0x004aa288) == 3)) {
                        call_this(0x00447930, 0x004855e8u, 0x571eu);
                        call_this(0x00459180, 0x004a9ef0u, w);
                    }
                }
            }
            i++;
        } while (i < call_virtual(list, 0x2c));
    }
}
DECOMP_THISCALL(0x00435580, WidgetPanel_Hit);

// 004356b0: pointer list (items at +4, count at +8): removes entry i through
// virtual slot 1Ch and clears it; returns 0 when i is past the end.
// DECOMP_TEMPLATE_MEMBER ?Remove@?$PtrArrayT@UM_004580a0@@$09@@UAEII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 PtrList_Remove(P<u32> self, u32 i) {
    if (i >= self[2]) return 0;
    u32 r = call_virtual(self, 0x1c, i);
    P<u32> items = self[1];
    items[i] = 0;
    return r;
}
DECOMP_THISCALL(0x004356b0, PtrList_Remove);

// 004356e0: asks the container (virtual slot 0Ch) for an item and, when there is
// one, deletes it (virtual destructor with flag 1).
// DECOMP_TEMPLATE_MEMBER ?DeleteAt@?$PtrArrayT@UM_004580a0@@$09@@UAEXI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void Container_DeleteItem(P<u32> self, u32 index) {
    P<u32> item = call_virtual(self, 0x0c, index);
    if (item != 0) call_virtual(item, 0x00, 1u);
}
DECOMP_THISCALL(0x004356e0, Container_DeleteItem);
#pragma pack(1)
struct Tail11 {
    u32 a, b;
    u16 c;
    u8 d;
};
#pragma pack()

// 00435700: allocates a new object and copies a 244-byte record (through its chain of copy constructors: the class vtables 477820, 477488, 477f18, 477eb8 are stored in turn), then hands it (or 0 when the allocation fails) to virtual slot 28h with the given id.
// DECOMP_TEMPLATE_MEMBER ?AddCopy@?$PtrArrayT@UM_004326f0@@$09@@UAEXIPAX@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void Object_CloneAndAdd_F4(P<u8> self, u32 id, P<u8> src) {
    u32 o = rt_call(0x00465ce0, 0xf4u);
    if (o != 0) {
        *P<u32>(o + 0x4) = *P<u32>(src + 0x4);
        *P<Rect>(o + 0x8) = *P<Rect>(src + 0x8);
        *P<u8>(o + 0x18) = *P<u8>(src + 0x18);
        *P<u32>(o + 0x1c) = *P<u32>(src + 0x1c);
        *P<u32>(o + 0x20) = *P<u32>(src + 0x20);
        *P<u32>(o) = 0x00477820u;
        *P<u8>(o + 0x24) = *P<u8>(src + 0x24);
        *P<u32>(o + 0x28) = *P<u32>(src + 0x28);
        *P<u32>(o + 0x2c) = *P<u32>(src + 0x2c);
        *P<Rect>(o + 0x30) = *P<Rect>(src + 0x30);
        *P<u32>(o + 0x40) = *P<u32>(src + 0x40);
        *P<u32>(o + 0x44) = *P<u32>(src + 0x44);
        *P<u32>(o + 0x48) = *P<u32>(src + 0x48);
        *P<u32>(o + 0x4c) = *P<u32>(src + 0x4c);
        *P<u32>(o + 0x50) = *P<u32>(src + 0x50);
        *P<u32>(o + 0x54) = *P<u32>(src + 0x54);
        *P<u32>(o + 0x58) = *P<u32>(src + 0x58);
        *P<u32>(o + 0x5c) = *P<u32>(src + 0x5c);
        *P<u32>(o + 0x60) = *P<u32>(src + 0x60);
        *P<u32>(o + 0x64) = *P<u32>(src + 0x64);
        *P<u32>(o + 0x68) = *P<u32>(src + 0x68);
        *P<u32>(o + 0x6c) = *P<u32>(src + 0x6c);
        *P<u8>(o + 0x70) = *P<u8>(src + 0x70);
        *P<u32>(o + 0x74) = *P<u32>(src + 0x74);
        *P<u32>(o + 0x78) = *P<u32>(src + 0x78);
        *P<Tail11>(o + 0x7c) = *P<Tail11>(src + 0x7c);
        *P<u32>(o) = 0x00477488u;
        *P<u8>(o + 0x88) = *P<u8>(src + 0x88);
        *P<u8>(o + 0x89) = *P<u8>(src + 0x89);
        *P<u8>(o + 0x8a) = *P<u8>(src + 0x8a);
        *P<u32>(o + 0x8c) = *P<u32>(src + 0x8c);
        *P<u32>(o + 0x90) = *P<u32>(src + 0x90);
        *P<u32>(o + 0x94) = *P<u32>(src + 0x94);
        *P<u32>(o + 0x98) = *P<u32>(src + 0x98);
        *P<u32>(o + 0x9c) = *P<u32>(src + 0x9c);
        *P<u32>(o + 0xa0) = *P<u32>(src + 0xa0);
        *P<u32>(o + 0xa4) = *P<u32>(src + 0xa4);
        *P<u32>(o + 0xa8) = *P<u32>(src + 0xa8);
        *P<u32>(o + 0xac) = *P<u32>(src + 0xac);
        *P<u32>(o + 0xb0) = *P<u32>(src + 0xb0);
        *P<u32>(o + 0xb4) = *P<u32>(src + 0xb4);
        *P<u32>(o + 0xb8) = *P<u32>(src + 0xb8);
        *P<u32>(o + 0xbc) = *P<u32>(src + 0xbc);
        *P<u32>(o + 0xc0) = *P<u32>(src + 0xc0);
        *P<u32>(o + 0xc4) = *P<u32>(src + 0xc4);
        *P<u32>(o + 0xc8) = *P<u32>(src + 0xc8);
        *P<u32>(o + 0xcc) = *P<u32>(src + 0xcc);
        *P<u32>(o + 0xd0) = *P<u32>(src + 0xd0);
        *P<u32>(o + 0xd4) = *P<u32>(src + 0xd4);
        *P<u32>(o + 0xd8) = *P<u32>(src + 0xd8);
        *P<u32>(o + 0xdc) = *P<u32>(src + 0xdc);
        *P<u32>(o + 0xe0) = *P<u32>(src + 0xe0);
        *P<u8>(o + 0xe4) = *P<u8>(src + 0xe4);
        *P<u32>(o + 0xe8) = *P<u32>(src + 0xe8);
        *P<u32>(o) = 0x00477f18u;
        *P<u32>(o + 0xec) = *P<u32>(src + 0xec);
        *P<u32>(o + 0xf0) = *P<u32>(src + 0xf0);
        *P<u32>(o) = 0x00477eb8u;
    } else {
        o = 0;
    }
    call_virtual(self, 0x28, id, o);
}
DECOMP_THISCALL(0x00435700, Object_CloneAndAdd_F4);

// 004359a0 / 00436040: pointer list (items at +4, count at +8): stores `item` at
// index i, first growing the list (virtual slot 0, by 1 - i * scale) when i is
// past the end and deleting the old entry; returns the stored item.
// DECOMP_TEMPLATE_MEMBER ?Set@?$PtrArrayT@UM_004326f0@@$09@@UAEIII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 PtrList_Set(P<u32> self, u32 i, u32 item) {
    if (i >= self[2]) {
        call_virtual(self, 0x00, 1 - (s32)(s64)((double)(u64)i * -1.1));
    }
    P<u32> old = P<u32>(self[1])[i];
    if (old != 0) {
        call_virtual(old, 0x00, 1u);
        *P<u32>(self[1] + i * 4) = 0;
    }
    *P<u32>(self[1] + i * 4) = item;
    return P<u32>(self[1])[i];
}
DECOMP_THISCALL(0x004359a0, PtrList_Set);

// DECOMP_SYMBOLS 4: names the original declared before this copy; without them the last load is [ecx+edi]
// 00435a10: like PtrList_Set, but refuses (returns 0) an index past the
// limit at +0Ch.
// DECOMP_TEMPLATE_MEMBER ?Set@?$SortedListT@UM_004326f0@@$09@@UAEIII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
// DECOMP_SYMBOLS 5: STAND-IN, register choices of 00435a10 in this file
static u32 PtrList_SetChecked(P<u32> self, u32 i, u32 item) {
    if (i > self[3]) return 0;
    if (i >= self[2]) {
        call_virtual(self, 0x00, 1 - (s32)(s64)((double)(u64)i * -1.1));
    }
    P<u32> old = *P<u32>(self[1] + i * 4);
    if (old != 0) {
        call_virtual(old, 0x00, 1u);
        *P<u32>(self[1] + i * 4) = 0;
    }
    *P<u32>(self[1] + i * 4) = item;
    return *P<u32>(i * 4 + self[1]);
}
DECOMP_THISCALL(0x00435a10, PtrList_SetChecked);

// 00435aa0: quicksort of the pointer list's entries lo..hi (items at +4); virtual slot
// 48h compares two entries, slot 3Ch sorts a sub-range.
// DECOMP_TEMPLATE_MEMBER ?Sort@?$SortedListT@UM_00405790@@$09@@UAEXHH@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void PtrList_QuickSort(P<u32> self, s32 lo_, s32 hi_) {
    s32 lo = lo_, hi = hi_;
    u32 pivot = P<u32>(self[1])[(hi + lo) / 2];
    do {
        s32 c = call_virtual(self, 0x48, P<u32>(self[1])[lo], pivot);
        while (c < 0) {
            lo++;
            c = call_virtual(self, 0x48, P<u32>(self[1])[lo], pivot);
        }
        c = call_virtual(self, 0x48, pivot, P<u32>(self[1])[hi]);
        while (c < 0) {
            hi--;
            c = call_virtual(self, 0x48, pivot, P<u32>(self[1])[hi]);
        }
        if (lo > hi) break;
        P<u32> items = self[1];
        lo++;
        u32 t = items[lo - 1];
        items[lo - 1] = items[hi];
        *P<u32>(self[1] + hi * 4) = t;
        hi--;
    } while (lo <= hi);
    if (lo_ < hi) call_virtual(self, 0x3c, lo_, hi);
    if (lo < hi_) call_virtual(self, 0x3c, lo, hi_);
}
DECOMP_THISCALL(0x00435aa0, PtrList_QuickSort);

// 00435b60: inserts `item` at index i of the pointer list (items at +4, count at +0Ch,
// capacity at +8): grows through virtual slot 0, moves the tail up one entry, stores
// through virtual slot 28h and counts it; returns i, or -1 when i is past the count.
// DECOMP_TEMPLATE_MEMBER ?Insert@?$SortedListT@UM_004326f0@@$09@@UAEHII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 PtrList_Insert(P<u32> self, u32 i, u32 item) {
    u32 count = self[3];
    if (i > count) return 0xffffffff;
    if (count + 1 > self[2]) {
        call_virtual(self, 0x00, (s32)(s64)((double)(u64)count * 1.1));
    }
    if (i != self[3]) {
        rt_call(0x00466ea0, P<u32>(self[1]) + (i + 1), P<u32>(self[1]) + i, (self[3] + i * 0x3fffffff) * 4);
        *P<u32>(self[1] + i * 4) = 0;
    }
    call_virtual(self, 0x28, i, item);
    self[3] = self[3] + 1;
    return i;
}
DECOMP_THISCALL(0x00435b60, PtrList_Insert);

// 00435c00: the same function as 004361e0 (a second copy).
// DECOMP_TEMPLATE_MEMBER ?KeyCompare@?$SortedListT@UM_004326f0@@$09@@UAEHII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
// DECOMP_SYMBOLS 3: STAND-IN, register choices of 00435c00 in this file
// DECOMP_SYMBOLS 6: STAND-IN, register choices of 00435c00 in this file
// DECOMP_SYMBOLS 2: STAND-IN, register choices of 00435c00 in this file
static s32 Key_Compare2(P<u32> self, u32 a, u32 b) {
    s32 r;
    switch ((s32)self[5]) {
    case -4:
    case -3:
        r = *P<s32>(a + self[4]) - *P<s32>(b + self[4]);
        break;
    case -2:
        r = (s32)*P<s16>(a + self[4]) - (s32)*P<s16>(b + self[4]);
        break;
    case -1:
        r = (u32)*P<u16>(a + self[4]) - (u32)*P<u16>(b + self[4]);
        break;
    default:
        r = mem_cmp(a + self[4], b + self[4], self[5]);
    }
    if (r == 0) r = a - b;
    return r;
}
DECOMP_THISCALL(0x00435c00, Key_Compare2);

// Fields through structs, so the compiler knows which accesses
// can't overlap and schedules them as the original does.

struct PtrBuf {
    u32 vtable;  // 0
    u32 items;  // 4
    u32 count;  // 8
    u32 capacity;  // C
};
// 00435ca0: reset of a pointer buffer object (items at +4, count at +8, capacity at +0Ch): sets its vtable,
// frees the buffer and clears the fields.
// DECOMP_TEMPLATE_MEMBER ??1?$SortedListT@UM_004326f0@@$09@@UAE@XZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void PtrBufA_Reset(P<PtrBuf> self) {
    u32 buf = self->items;
    self->capacity = 0;
    self->vtable = 0x00478070;
    self->count = 0;
    if (buf != 0) rt_call(0x00465cd0, buf);
    self->items = 0;
}
DECOMP_THISCALL(0x00435ca0, PtrBufA_Reset);

// 00435cd0: true when the first pair of neighbors out of order is found, i.e. the
// list (items at +4, count at +0Ch) compares below zero (virtual slot 48h) for
// some adjacent pair; scanning stops at the first pair that compares non-negative.
// DECOMP_TEMPLATE_MEMBER ?IsUnsorted@?$SortedListT@UM_00405790@@$09@@UAE_NXZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static bool PtrList_HasNegativePair(P<u32> self) {
    s32 cmp = -1;
    s32 i = 0;
    s32 last = self[3] - 1;
    for (; i < last; i++) {
        if (cmp >= 0) break;
        cmp = call_virtual(self, 0x48, P<u32>(self[1])[i], P<u32>(self[1])[i + 1]);
    }
    return cmp < 0;
}
DECOMP_THISCALL(0x00435cd0, PtrList_HasNegativePair);

struct PtrBlock435 { u32 vt; P<u32> items; u32 size; };
// 00435d10: resizes the pointer list's block (items at +4, capacity at +8) to `want`
// entries, but not below the last used entry: allocates a zeroed block (00465ce0),
// copies the old entries over, frees the old block (00465cd0); an empty list keeps no block.
// DECOMP_TEMPLATE_MEMBER ?Resize@?$PtrArrayT@UM_004580a0@@$09@@UAEXI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void PtrList_Resize(P<PtrBlock435> self, u32 want) {
    u32 size = self->size;
    if (size > want) {
        while (size > want) {
            if (self->items[size - 1] != 0) break;
            size--;
        }
    } else {
        size = want;
    }
    P<u32> old = self->items;
    if (size > 0u) {
        P<u32> block = rt_call(0x00465ce0, size * 4);
        self->items = block;
        mem_set(block, 0, size * 4);
    }
    if (old != 0) {
        if (size > 0u) {
            u32 n = size < self->size ? size : self->size;
            mem_copy(self->items, old, n * 4);
        }
        rt_call(0x00465cd0, old);
    }
    u32 kept;
    if (self->items != 0) kept = size;
    else kept = 0;
    self->size = kept;
    if (kept == 0) self->items = P<u32>(kept);
}
DECOMP_THISCALL(0x00435d10, PtrList_Resize);

// 00435db0: allocates a new object and copies a 240-byte record (class chain 477820, 477488, 477f18, 4780b8), then hands it (or 0 when the allocation fails) to virtual slot 28h with the given id.
// DECOMP_TEMPLATE_MEMBER ?AddCopy@?$PtrArrayT@UM_004533f0@@$09@@UAEXIPAX@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void Object_CloneAndAdd_F0(P<u8> self, u32 id, P<u8> src) {
    u32 o = rt_call(0x00465ce0, 0xf0u);
    if (o != 0) {
        *P<u32>(o + 0x4) = *P<u32>(src + 0x4);
        *P<Rect>(o + 0x8) = *P<Rect>(src + 0x8);
        *P<u8>(o + 0x18) = *P<u8>(src + 0x18);
        *P<u32>(o + 0x1c) = *P<u32>(src + 0x1c);
        *P<u32>(o + 0x20) = *P<u32>(src + 0x20);
        *P<u32>(o) = 0x00477820u;
        *P<u8>(o + 0x24) = *P<u8>(src + 0x24);
        *P<u32>(o + 0x28) = *P<u32>(src + 0x28);
        *P<u32>(o + 0x2c) = *P<u32>(src + 0x2c);
        *P<Rect>(o + 0x30) = *P<Rect>(src + 0x30);
        *P<u32>(o + 0x40) = *P<u32>(src + 0x40);
        *P<u32>(o + 0x44) = *P<u32>(src + 0x44);
        *P<u32>(o + 0x48) = *P<u32>(src + 0x48);
        *P<u32>(o + 0x4c) = *P<u32>(src + 0x4c);
        *P<u32>(o + 0x50) = *P<u32>(src + 0x50);
        *P<u32>(o + 0x54) = *P<u32>(src + 0x54);
        *P<u32>(o + 0x58) = *P<u32>(src + 0x58);
        *P<u32>(o + 0x5c) = *P<u32>(src + 0x5c);
        *P<u32>(o + 0x60) = *P<u32>(src + 0x60);
        *P<u32>(o + 0x64) = *P<u32>(src + 0x64);
        *P<u32>(o + 0x68) = *P<u32>(src + 0x68);
        *P<u32>(o + 0x6c) = *P<u32>(src + 0x6c);
        *P<u8>(o + 0x70) = *P<u8>(src + 0x70);
        *P<u32>(o + 0x74) = *P<u32>(src + 0x74);
        *P<u32>(o + 0x78) = *P<u32>(src + 0x78);
        *P<Tail11>(o + 0x7c) = *P<Tail11>(src + 0x7c);
        *P<u32>(o) = 0x00477488u;
        *P<u8>(o + 0x88) = *P<u8>(src + 0x88);
        *P<u8>(o + 0x89) = *P<u8>(src + 0x89);
        *P<u8>(o + 0x8a) = *P<u8>(src + 0x8a);
        *P<u32>(o + 0x8c) = *P<u32>(src + 0x8c);
        *P<u32>(o + 0x90) = *P<u32>(src + 0x90);
        *P<u32>(o + 0x94) = *P<u32>(src + 0x94);
        *P<u32>(o + 0x98) = *P<u32>(src + 0x98);
        *P<u32>(o + 0x9c) = *P<u32>(src + 0x9c);
        *P<u32>(o + 0xa0) = *P<u32>(src + 0xa0);
        *P<u32>(o + 0xa4) = *P<u32>(src + 0xa4);
        *P<u32>(o + 0xa8) = *P<u32>(src + 0xa8);
        *P<u32>(o + 0xac) = *P<u32>(src + 0xac);
        *P<u32>(o + 0xb0) = *P<u32>(src + 0xb0);
        *P<u32>(o + 0xb4) = *P<u32>(src + 0xb4);
        *P<u32>(o + 0xb8) = *P<u32>(src + 0xb8);
        *P<u32>(o + 0xbc) = *P<u32>(src + 0xbc);
        *P<u32>(o + 0xc0) = *P<u32>(src + 0xc0);
        *P<u32>(o + 0xc4) = *P<u32>(src + 0xc4);
        *P<u32>(o + 0xc8) = *P<u32>(src + 0xc8);
        *P<u32>(o + 0xcc) = *P<u32>(src + 0xcc);
        *P<u32>(o + 0xd0) = *P<u32>(src + 0xd0);
        *P<u32>(o + 0xd4) = *P<u32>(src + 0xd4);
        *P<u32>(o + 0xd8) = *P<u32>(src + 0xd8);
        *P<u32>(o + 0xdc) = *P<u32>(src + 0xdc);
        *P<u32>(o + 0xe0) = *P<u32>(src + 0xe0);
        *P<u8>(o + 0xe4) = *P<u8>(src + 0xe4);
        *P<u32>(o + 0xe8) = *P<u32>(src + 0xe8);
        *P<u32>(o) = 0x00477f18u;
        *P<u32>(o + 0xec) = *P<u32>(src + 0xec);
        *P<u32>(o) = 0x004780b8u;
    } else {
        o = 0;
    }
    call_virtual(self, 0x28, id, o);
}
DECOMP_THISCALL(0x00435db0, Object_CloneAndAdd_F0);

// 00436040: the same, a second copy: pointer list (items at +4, count at +8): stores `item` at
// index i, first growing the list (virtual slot 0, by 1 - i * scale) when i is
// past the end and deleting the old entry; returns the stored item.
// DECOMP_TEMPLATE_MEMBER ?Set@?$PtrArrayT@UM_004533f0@@$09@@UAEIII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 PtrList_Set2(P<u32> self, u32 i, u32 item) {
    if (i >= self[2]) {
        call_virtual(self, 0x00, 1 - (s32)(s64)((double)(u64)i * -1.1));
    }
    P<u32> old = P<u32>(self[1])[i];
    if (old != 0) {
        call_virtual(old, 0x00, 1u);
        *P<u32>(self[1] + i * 4) = 0;
    }
    *P<u32>(self[1] + i * 4) = item;
    return P<u32>(self[1])[i];
}
DECOMP_THISCALL(0x00436040, PtrList_Set2);

// DECOMP_SYMBOLS 25: names the original declared before this copy; the callee declarations of the
// functions after it shift the count, and without these the last load is [ecx+edi]
// 004360b0: the same, a second copy.
// DECOMP_TEMPLATE_MEMBER ?Set@?$SortedListT@UM_004533f0@@$09@@UAEIII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
// DECOMP_SYMBOLS 2: STAND-IN, register choices of 004360b0 in this file
static u32 PtrList_SetChecked2(P<u32> self, u32 i, u32 item) {
    if (i > self[3]) return 0;
    if (i >= self[2]) {
        call_virtual(self, 0x00, 1 - (s32)(s64)((double)(u64)i * -1.1));
    }
    P<u32> old = *P<u32>(self[1] + i * 4);
    if (old != 0) {
        call_virtual(old, 0x00, 1u);
        *P<u32>(self[1] + i * 4) = 0;
    }
    *P<u32>(self[1] + i * 4) = item;
    return *P<u32>(i * 4 + self[1]);
}
DECOMP_THISCALL(0x004360b0, PtrList_SetChecked2);

// 00436140: the same function as 00435b60 (a second copy).
// DECOMP_TEMPLATE_MEMBER ?Insert@?$SortedListT@UM_004533f0@@$09@@UAEHII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 PtrList_Insert2(P<u32> self, u32 i, u32 item) {
    u32 count = self[3];
    if (i > count) return 0xffffffff;
    if (count + 1 > self[2]) {
        call_virtual(self, 0x00, (s32)(s64)((double)(u64)count * 1.1));
    }
    if (i != self[3]) {
        rt_call(0x00466ea0, P<u32>(self[1]) + (i + 1), P<u32>(self[1]) + i, (self[3] + i * 0x3fffffff) * 4);
        *P<u32>(self[1] + i * 4) = 0;
    }
    call_virtual(self, 0x28, i, item);
    self[3] = self[3] + 1;
    return i;
}
DECOMP_THISCALL(0x00436140, PtrList_Insert2);

// DECOMP_SYMBOLS 43: STAND-IN, register choices of 004361e0 with the game calls named (the names and functions before it set them)
// 004361e0: orders two records by the key at +10h of this descriptor; the kind at +14h:
// -4 and -3 compare 32-bit values, -2 signed 16-bit, -1 unsigned 16-bit, anything
// else compares that many bytes. Equal keys fall back to the record addresses.
// DECOMP_TEMPLATE_MEMBER ?KeyCompare@?$SortedListT@UM_004533f0@@$09@@UAEHII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
// DECOMP_SYMBOLS 1: STAND-IN, register choices of 004361e0 in this file (with 00435c00 SYMBOLS 6)
static s32 Key_Compare(P<u32> self, u32 a, u32 b) {
    s32 r;
    switch ((s32)self[5]) {
    case -4:
    case -3:
        r = *P<s32>(a + self[4]) - *P<s32>(b + self[4]);
        break;
    case -2:
        r = (s32)*P<s16>(a + self[4]) - (s32)*P<s16>(b + self[4]);
        break;
    case -1:
        r = (u32)*P<u16>(a + self[4]) - (u32)*P<u16>(b + self[4]);
        break;
    default:
        r = mem_cmp(a + self[4], b + self[4], self[5]);
    }
    if (r == 0) r = a - b;
    return r;
}
DECOMP_THISCALL(0x004361e0, Key_Compare);

// 00436280: same as 00435ca0 for the class with vtable 00477fe0.
// DECOMP_TEMPLATE_MEMBER ??1?$SortedListT@UM_004533f0@@$09@@UAE@XZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void PtrBufB_Reset(P<PtrBuf> self) {
    u32 buf = self->items;
    self->capacity = 0;
    self->vtable = 0x00477fe0;
    self->count = 0;
    if (buf != 0) rt_call(0x00465cd0, buf);
    self->items = 0;
}
DECOMP_THISCALL(0x00436280, PtrBufB_Reset);

// 004362b0: finds how many leading entries are in order (virtual slot 30h says the
// entry exists, 48h compares `key` with the entry from slot 1Ch) and passes that
// index and `key` to virtual slot 44h; with no sort flag (+14h) the index is the count.
// DECOMP_TEMPLATE_MEMBER ?Append@?$SortedListT@UM_00405790@@$09@@UAEHI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void PtrList_InsertSorted(P<u32> self, u32 key) {
    u32 i;
    if (self[5] > 0u) {
        i = 0;
        while (i < self[3] && call_virtual<bool>(self, 0x30, i) &&
               (s32)call_virtual(self, 0x48, key, call_virtual(self, 0x1c, i)) > 0) {
            i++;
        }
    } else {
        i = self[3];
    }
    call_virtual(self, 0x44, i, key);
}
DECOMP_THISCALL(0x004362b0, PtrList_InsertSorted);

// 00436320: scalar deleting destructor of the class with vtable 00478070.
// DECOMP_TEMPLATE_MEMBER ??_G?$PtrArrayT@UM_004326f0@@$09@@UAEPAXI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static P<PtrBuf> PtrBufA_Delete(P<PtrBuf> self, u8 flags) {
    self->vtable = 0x00478070;
    self->count = 0;
    if (self->items != 0) rt_call(0x00465cd0, self->items);
    self->items = 0;
    if ((flags & 1) != 0) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00436320, PtrBufA_Delete);

// 00436360 / 004363c0 / 004363e0 / 00436460: scalar deleting destructors that
// run another destructor body and then free the object when flag bit 0 is set.
// DECOMP_TEMPLATE_MEMBER ??_G?$SortedListT@UM_004326f0@@$09@@UAEPAXI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static P<u32> Delete_Via00435ca0(P<u32> self, u8 flags) {
    call_this(0x00435ca0, self);
    if ((flags & 1) != 0) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00436360, Delete_Via00435ca0);

// 00436380: scalar deleting destructor, vtable 00477fe0.
// DECOMP_TEMPLATE_MEMBER ??_G?$PtrArrayT@UM_004533f0@@$09@@UAEPAXI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static P<PtrBuf> PtrBufB_Delete(P<PtrBuf> self, u8 flags) {
    self->vtable = 0x00477fe0;
    self->count = 0;
    if (self->items != 0) rt_call(0x00465cd0, self->items);
    self->items = 0;
    if ((flags & 1) != 0) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00436380, PtrBufB_Delete);

// VTABLE NAME (STAND-IN): this object's class has the vtable at 00477f18 (stored by
// 00433a20), whose two pure slots (00477f58, 00477f60) hold _purecall. The game's data is still a copy, so the
// object does not list that name; the original's did, between the first uses of strrchr (0042d8a0's file) and
// _itoa (00439240's): LIBCMT's purevirt.obj stands at 00467e90 between strrchr.obj and xtoa.obj. Goes when the
// class is real C++ and VC5 writes the vtable. It stands in front of the object's last function: further up
// it moved four functions' register choices (00435a10, 00435c00, 004360b0, 004361e0; the names and functions before a function set its registers).
#ifndef __clang__  // context only (VC5): dropped by the linker, only the name it lists counts
extern "C" int __cdecl _purecall(void);
void Dropped_004363c0() {
    _purecall();
}
#endif

// 004363c0: scalar deleting destructor.
// DECOMP_TEMPLATE_MEMBER ??_G?$SortedListT@UM_004533f0@@$09@@UAEPAXI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static P<u32> Delete_Via00436280(P<u32> self, u8 flags) {
    call_this(0x00436280, self);
    if ((flags & 1) != 0) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004363c0, Delete_Via00436280);
#pragma intrinsic(abs)
