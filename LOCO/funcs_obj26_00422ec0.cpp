// obj26_00422ec0: object 26 of the game code, functions 00422ec0..00424ad0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
// DECOMP_SYMBOLS 63: STAND-IN, the names the original's headers declared in front of this object's code (it matches together with the 17 names an earlier source file carries in front of the list templates and the 40 in front of 004238c0)
#include <stdlib.h>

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
// 00422ec0 Wanderer_Construct.
// rand() (00466150) between lo and hi, either way round (a macro in the original: its
// arguments are read again where they're used).
#define WANDER_RANDOM_BETWEEN(lo, hi) \
    ((lo) <= (hi) ? ((s32)((u32)((hi) - (lo)) + 1) == 0 ? (lo) : (lo) + (s32)rt_call(0x00466150) % (s32)((u32)((hi) - (lo)) + 1)) \
                  : ((lo) - (hi) + 1 == 0 ? (hi) : (s32)rt_call(0x00466150) % ((lo) - (hi) + 1) + (hi)))
struct WanderFrame {  // 18h bytes per frame
    s16 a;  // +0
    s16 b;  // +2
    u8 pad_4[4];
    s32 delay;  // +8
    u8 pad_c[0x18 - 0xc];
};
struct WanderSprite {
    u8 pad_0[8];
    u8 type;  // +8
    u8 pad_9[3];
    s32 count;  // +Ch
    u8 pad_10[4];
    u16 w;  // +14h
    u16 h;  // +16h
    u8 pad_18[0x20 - 0x18];
    P<WanderFrame> frames;  // +20h
    u8 pad_24[0x32 - 0x24];
    s16 hot_x;  // +32h
    s16 hot_y;  // +34h
    u8 pad_36[2];
    s32 f38;  // +38h
    s32 f3c;  // +3Ch
    u8 pad_40[0x168 - 0x40];
    u8 style;  // +168h
};
struct Wanderer {
    u32 vtable;
    u8 pad_4[4];
    s32 x;  // +8
    s32 y;  // +Ch
    u8 pad_10[0x28 - 0x10];
    s32 frame;  // +28h
    u8 pad_2c[0x40 - 0x2c];
    P<WanderSprite> sprite;  // +40h
    u8 pad_44[0x58 - 0x44];
    s32 f58;  // +58h
    u8 pad_5c[0x88 - 0x5c];
    s8 side;  // +88h
    u8 pad_89;
    s16 id;  // +8Ah
    s32 to_x;  // +8Ch
    s32 to_y;  // +90h
    u8 style;  // +94h
    u8 pad_95[3];
    u32 badge;  // +98h
    s32 badge_dx;  // +9Ch
    s32 badge_dy;  // +A0h
};

// 00422ec0: constructor (base 00405790 with id, 0, 0): a figure that enters from side `side`
// ('C' center, 'N'/'S'/'E'/'W' edges... upper-cased by 00467710) at a random or given place
// (to_x, to_y; -1 for random), moved there by 00405c00; with a badge (00423c50) when its
// sprite has one.
// DECOMP_SYMBOLS 54: STAND-IN, register choices of 00422ec0 in this file (with the address names)
// DECOMP_SYMBOLS 2: STAND-IN, register choices of 00422ec0 in this file (with the literals)
static P<Wanderer> Wanderer_Construct(P<Wanderer> self, u32 param, s16 id, s8 side, s32 to_x, s32 to_y) {
    base_ctor(0x00405790, self, param, id, 0u, 0u);
    *P<u32>(self) = 0x00477a90;
    self->badge = 0;
    self->style = 1;
    self->side = (s8)rt_call(0x00467710, (s32)side);
    self->to_x = to_x;
    self->to_y = to_y;
    self->id = (s16)id;
    if (self->sprite != 0) {
        P<WanderFrame> f = &self->sprite.p->frames[self->frame];
        if (f->a == f->b) self->f58 = f->delay + G<s32>(0x004a99b4);
        if (self->sprite.p->type == 8) self->style = self->sprite.p->style;
        else self->style = (s32)rt_call(0x00466150) % 3 + 1;
        // DECOMP_SYMBOLS 1650: STAND-IN: sets the sort keys of the two map-size globals below so
        // `sub eax,G; lea edx,[eax+lo+1]` keeps the original's term order; matches only at 1648-1654 (and ~2100)
        // DECOMP_EXTERN s32 0x004aad10: declared here so the map height sorts after the temporaries (ORDER)
        // DECOMP_EXTERN s32 0x004aad0c: declared here so the map width sorts after the temporaries (ORDER)
        switch (self->side) {
        case 0x43:
            call_this(0x00405c00, self, G<s32>(0x004aad34) - self->sprite.p->hot_x, G<s32>(0x004aad38) - self->sprite.p->hot_y);
            break;
        case 0x52:
            call_this(0x00405c00, self, WANDER_RANDOM_BETWEEN(self->sprite.p->hot_x, G<s32>(0x004aad0c)) - self->sprite.p->hot_x,
                      WANDER_RANDOM_BETWEEN(self->sprite.p->hot_y, G<s32>(0x004aad10) - self->sprite.p->h) - self->sprite.p->hot_y);
            break;
        case 0x50:
            if (to_y < 0)
                call_this(0x00405c00, self, G<s32>(0x004aad0c),
                          WANDER_RANDOM_BETWEEN(self->sprite.p->hot_y, G<s32>(0x004aad10) - self->sprite.p->h) - self->sprite.p->hot_y);
            else
                call_this(0x00405c00, self, G<s32>(0x004aad0c), self->sprite.p->hot_y + to_y);
            if (to_x == -1) self->to_x = WANDER_RANDOM_BETWEEN(0, G<s32>(0x004aad0c));
            break;
        case 0x53:
            if (to_y < 0)
                call_this(0x00405c00, self, -(s32)self->sprite.p->w,
                          WANDER_RANDOM_BETWEEN(self->sprite.p->hot_y, G<s32>(0x004aad10) - self->sprite.p->h) - self->sprite.p->hot_y);
            else
                call_this(0x00405c00, self, -(s32)self->sprite.p->w, to_y - self->sprite.p->hot_y);
            if (to_x == -1) self->to_x = WANDER_RANDOM_BETWEEN(0, G<s32>(0x004aad0c));
            break;
        case 0x55:
            self->style = 1;
            if (to_x < 0)
                call_this(0x00405c00, self, WANDER_RANDOM_BETWEEN(-self->sprite.p->hot_x, G<s32>(0x004aad0c) + self->sprite.p->hot_x), G<s32>(0x004aad10));
            else
                call_this(0x00405c00, self, to_x - self->sprite.p->hot_y, to_y - self->sprite.p->hot_y);
            break;
        case 0x44:
            self->style = 1;
            if (to_x < 0)
                call_this(0x00405c00, self, WANDER_RANDOM_BETWEEN(-self->sprite.p->hot_x, G<s32>(0x004aad0c) + self->sprite.p->hot_x), 0);
            else
                call_this(0x00405c00, self, to_x - self->sprite.p->hot_y, to_y - self->sprite.p->hot_y);
            break;
        case 0x57:
            call_this(0x00405c00, self, to_x - self->sprite.p->hot_x, to_y - self->sprite.p->hot_y);
            break;
        }
        P<WanderSprite> spr = self->sprite;
        if (spr->count > 0) {
            if (spr->f3c > 0) {
                self->badge_dx = spr->f38;
                self->badge_dy = spr->f3c;
            } else {
                self->badge_dx = spr->f38;
                self->badge_dy = (s32)rt_call(0x00466150) % 0x1f + 0x28;
            }
            s32* pdx = &self->badge_dx;  // through a pointer: dx is loaded after the dy store, as in the original
            self->badge = call_this(0x00423c50, 0x004fd220u, self->sprite.p->count, (s16)self->id, self->x + *pdx, self->y + self->badge_dy);
        }
    }
    return self;
}
DECOMP_CONSTRUCTOR(0x00422ec0, Wanderer_Construct);

// 004234e0: scalar deleting destructor around 00423500.
// DECOMP_COMPILER_MADE M_00422ec0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static u32 Obj423500_Delete(P<u8> self, u32 flags) {
    call_this(0x00423500, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004234e0, Obj423500_Delete);

// 00423500: destructor of the class with vtable 00477A90: hands the object at +98h (when
// there is one) to 00423d20 of the global 004FD220, then destroys its base class (00405870).
static void Obj477a90_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477a90;
    u32 held = *P<u32>(self + 0x98);
    if (held != 0) call_this(0x00423d20, 0x004fd220u, held);
    base_dtor(0x00405870, self);
}
DECOMP_DESTRUCTOR(0x00423500, Obj477a90_Destroy);

struct LiftSeq {  // 18h bytes: a run of a lift's frames
    u8 pad_0[2];
    u16 last;  // +2
    u8 pad_4[8];
    s16 next;  // +Ch: -1 at the end
    u8 pad_e[0x18 - 0xe];
};
struct LiftDef {
    u8 pad_0[0x14];
    u16 w;  // +14h
    u8 pad_16[0x1a - 0x16];
    u16 floors;  // +1Ah
    u8 pad_1c[0x20 - 0x1c];
    P<LiftSeq> seqs;  // +20h
};
struct LiftRider {
    u32 vtable;
    u8 pad_4[4];
    s32 x;  // +8
    s32 y;  // +Ch
};
struct Lift {
    u32 vtable;
    u8 pad_4[4];
    s32 x;  // +8
    s32 y;  // +Ch
    s32 left_x;  // +10h
    s32 top_y;  // +14h
    u8 pad_18[0x28 - 0x18];
    s32 seq;  // +28h
    u8 pad_2c[0x40 - 0x2c];
    P<LiftDef> def;  // +40h
    u8 pad_44[4];
    u32 link;  // +48h
    s32 right_x;  // +4Ch
    u8 pad_50[4];
    u32 tick;  // +54h
    s32 count;  // +58h
    u8 pad_5c[0x88 - 0x5c];
    s8 dir;  // +88h: 'D', 'U', 'P', 'S' or other
    u8 pad_89;
    s16 floor;  // +8Ah
    s32 target;  // +8Ch
    u8 pad_90[4];
    u8 step;  // +94h
    u8 pad_95[3];
    P<LiftRider> rider;  // +98h
    s32 rider_dx;  // +9Ch
    s32 rider_dy;  // +A0h
};

// 00423560 Lift_Step: one step of the lift by its direction (+88h): 'D' and 'U' move it a step down or up (odd
// or even sequence), 'P' and 'S' move it a floor (slot 1Ch) towards its target or sideways, others wait for the
// sequence's end; each path updates it (slot 28h). Returns 1 when it stopped; otherwise its rider (+98h) moves
// along (slot 0Ch). The turn arms write `dir = ..; target = 0;` in both paths and jump to the shared update: VC5
// merges the two copies after allocation (tail merge), but both target stores count as uses of the zero, which
// then keeps EBX as the original.
static u8 Lift_Step(P<Lift> self) {
    u8 stopped = 0;
    switch (self->dir) {
    case 'D':
    case 'U':
        if (self->seq != 0 && self->seq % 2) {
            if (self->top_y > 0) {
                call_virtual(self, 0xc, self->x, self->y - self->step);
                goto update;
            }
        } else if (self->seq != 0) {
            if (self->y < G<s32>(0x004aad10)) {
                call_virtual(self, 0xc, self->x, self->step + self->y);
                goto update;
            }
        } else
            goto update;
        stopped = 1;
        goto update;
    case 'P':
        if (self->target != 0 && self->left_x < self->target) {
            if (self->floor < self->def->floors - 2) {
                if (self->seq == self->floor) {
                    call_virtual(self, 0x1c, self->floor + 1);
                    goto update;
                }
                if (self->def->seqs[self->seq].next != -1 || self->tick != self->def->seqs[self->seq].last) goto update;
                call_virtual(self, 0x1c, self->floor + 2);
                self->dir = 'S';
                self->target = 0;
                goto turnP;
            }
            self->dir = 'S';
            self->target = 0;
        turnP:
            call_virtual(self, 0x28);
            break;
        }
        if (self->right_x > -self->def->w) {
            call_virtual(self, 0xc, self->x - self->step, self->y);
            call_virtual(self, 0x28);
            break;
        }
        goto stop;
    case 'S':
        if (self->target != 0 && self->x > self->target) {
            if (self->floor > 1) {
                if (self->seq == self->floor) {
                    call_virtual(self, 0x1c, self->floor - 1);
                    goto update;
                }
                if (self->def->seqs[self->seq].next != -1 || self->tick != self->def->seqs[self->seq].last) goto update;
                call_virtual(self, 0x1c, self->floor - 2);
                self->dir = 'P';
                self->target = 0;
                goto turnS;
            }
            self->dir = 'P';
            self->target = 0;
        turnS:
            call_virtual(self, 0x28);
            break;
        }
        if (self->right_x >= G<s32>(0x004aad0c)) goto stop;
        call_virtual(self, 0xc, self->step + self->x, self->y);
    update:
        call_virtual(self, 0x28);
        break;
    default:
        if (self->tick < self->def->seqs[self->seq].last || self->def->seqs[self->seq].next != -1 ||
            self->count >= G<s32>(0x004a99b4) || (self->link != 0 && !call_this<u8>(0x0040eeb0, self->link))) {
            call_virtual(self, 0x28);
            break;
        }
    stop:
        stopped = 1;
        break;
    }
    if (stopped == 0 && self->rider != 0)
        call_virtual(self->rider, 0xc, self->x + self->rider_dx, self->y + self->rider_dy);
    return stopped;
}
DECOMP_THISCALL(0x00423560, Lift_Step);

// 00423840: when the part at +98 exists, calls its virtual slot 1Ch with arg; then 00405a20(arg).
static void Obj_ForwardSlot1C(P<u8> self, u32 arg) {
    if (*P<u32>(self + 0x98)) call_virtual(*P<u32>(self + 0x98), 0x1c, arg);
    call_this(0x00405a20, self, arg);
}
DECOMP_THISCALL(0x00423840, Obj_ForwardSlot1C);

// 00423870: when the part at +98 exists, calls its virtual slot 28h; then 00405c40.
static void Obj_ForwardSlot28(P<u8> self) {
    if (*P<u32>(self + 0x98)) call_virtual(*P<u32>(self + 0x98), 0x28);
    call_this(0x00405c40, self);
}
DECOMP_THISCALL(0x00423870, Obj_ForwardSlot28);

// 00423890: when the part at +98 exists, calls its virtual slot 24h with arg; then 004061b0(arg).
static void Obj_ForwardSlot24(P<u8> self, u32 arg) {
    if (*P<u32>(self + 0x98)) call_virtual(*P<u32>(self + 0x98), 0x24, arg);
    call_this(0x004061b0, self, arg);
}
DECOMP_THISCALL(0x00423890, Obj_ForwardSlot24);

// A list (vtable `list`) on a buffer (vtable `buf`) sized to n entries by 00435d10.
// DECOMP_SYMBOLS 17: STAND-IN, register choices of the list members 00424290, 004243c0, 00424790 and 00424960 this file compiles (names in front of the first use of the list templates; 17, 49, 70, 81, 97, 113 and 134 of 0-140 match)
// DECOMP_TEMPLATE_CLASS SortedListT<M_00405790> 0x18: for VC5 the list is the class template instance (block above)
static P<u8> List477b78_Construct(P<u8> self, u32 n) {
    *P<u32>(self) = 0x00477bd0;
    *P<u32>(self + 8) = 0;
    *P<u32>(self + 4) = 0;
    call_this(0x00435d10, self, n);
    *P<u32>(self + 0xc) = 0;
    *P<u32>(self) = 0x00477b78;
    *P<u32>(self + 0x10) = 0;
    *P<u32>(self + 0x14) = 0;
    return self;
}
// DECOMP_TEMPLATE_CLASS SortedListT<M_00422ec0,100> 0x18: for VC5 the list is the class template instance (block above)
static P<u8> List477ae8_Construct(P<u8> self, u32 n) {
    *P<u32>(self) = 0x00477b40;
    *P<u32>(self + 8) = 0;
    *P<u32>(self + 4) = 0;
    call_this(0x00435d10, self, n);
    *P<u32>(self + 0xc) = 0;
    *P<u32>(self) = 0x00477ae8;
    *P<u32>(self + 0x10) = 0;
    *P<u32>(self + 0x14) = 0;
    return self;
}
// The same list with its own 100 entries allocated and cleared in place (capacity 0 and no
// data when there was no memory).
// DECOMP_TEMPLATE_CLASS SortedListT<M_00422ec0,100> 0x18: for VC5 the list is the class template instance (block above)
static P<u8> List477ae8_ConstructAlloc(P<u8> self) {
    *P<u32>(self) = 0x00477b40;
    *P<u32>(self + 8) = 0;
    *P<u32>(self + 4) = 0;
    u32 data = rt_call(0x00465ce0, 0x190u);
    *P<u32>(self + 4) = data;
    mem_set(data, 0, 0x190);
    if (*P<u32>(self + 4) != 0) {
        *P<u32>(self + 8) = 100;
    } else {
        *P<u32>(self + 8) = 0;
    }
    if (*P<u32>(self + 8) == 0) {
        *P<u32>(self + 4) = 0;
    }
    *P<u32>(self + 0xc) = 0;
    *P<u32>(self) = 0x00477ae8;
    *P<u32>(self + 0x10) = 0;
    *P<u32>(self + 0x14) = 0;
    return self;
}
// 004238c0: constructor of the class with vtable 00477ad0 (destructor 004239e0): three lists
// built inline (+4 and +1Ch of 100 entries, +34h allocated in place), then the last list's
// virtual slot 4Ch called (0xC, -4).
// DECOMP_SYMBOLS 40: STAND-IN, register choices of 00422ec0 and the list members 00424290, 004243c0, 00424790, 00424960 in this file (names in front of the list's owner, after the 17 that an earlier source file carries in front of the list templates' first use: 57 in all; only 40 of 38-42 matches, and 57 of 0-100 on the first line)
static P<u8> Obj477ad0_Construct(P<u8> self) {
    member_ctor(List477b78_Construct, self + 4, 0x64u);
    member_ctor(List477ae8_Construct, self + 0x1c, 0x64u);
    member_ctor(List477ae8_ConstructAlloc, self + 0x34);
    *P<u32>(self.a) = 0x00477ad0;
    call_virtual(self.a + 0x34, 0x4c, 0xcu, (u32)-4);
    return self;
}
DECOMP_CONSTRUCTOR(0x004238c0, Obj477ad0_Construct);

// 004239c0: scalar deleting destructor around 004239e0.
// DECOMP_COMPILER_MADE M_004238c0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static u32 Obj4239e0_Delete(P<u8> self, u32 flags) {
    call_this(0x004239e0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004239c0, Obj4239e0_Delete);

// ---- 004239e0, 004345f0: destructors of classes with inline-destroyed buffer members ----

// A buffer (base of the list members below): vtable, data at +4, its capacity at +8. Its
// destructor clears the capacity and frees (00465cd0) and clears the data. One per vtable (the
// original's classes differ only in it).
static void Buffer477b40_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477b40;
    u32 data = *P<u32>(self + 4);
    *P<u32>(self + 8) = 0;
    if (data != 0) rt_call(0x00465cd0, data);
    *P<u32>(self + 4) = 0;
}
static void Buffer477bd0_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477bd0;
    u32 data = *P<u32>(self + 4);
    *P<u32>(self + 8) = 0;
    if (data != 0) rt_call(0x00465cd0, data);
    *P<u32>(self + 4) = 0;
}

// A list member (18h bytes) on such a buffer: its count at +0Ch cleared, then the buffer's
// destructor. Its own vtable store is overwritten by the buffer's (the original keeps only that).
// DECOMP_TEMPLATE_CLASS SortedListT<M_00405790> 0x18: for VC5 the list is the class template instance (block above)
static void List477b78_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477b78;
    *P<u32>(self + 0xc) = 0;
    base_dtor(Buffer477bd0_Destroy, self);
}
// DECOMP_TEMPLATE_CLASS SortedListT<M_00422ec0,100> 0x18: for VC5 the list is the class template instance (block above)
static void List477ae8_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477ae8;
    *P<u32>(self + 0xc) = 0;
    base_dtor(Buffer477b40_Destroy, self);
}

// 004239e0: destructor of the class with vtable 00477ad0: its three list members (+34h, +1Ch,
// +4), each destroyed inline.
static void Obj477ad0_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477ad0;
    member_dtor(List477ae8_Destroy, self + 0x34);
    member_dtor(List477ae8_Destroy, self + 0x1c);
    member_dtor(List477b78_Destroy, self + 4);
}
DECOMP_DESTRUCTOR(0x004239e0, Obj477ad0_Destroy);

// 00423a90: calls virtual slot 18h on the parts at +1C, +34 and +04.
static void Obj_ReleaseParts3(P<u8> self) {
    call_virtual(self + 0x1c, 0x18);
    call_virtual(self + 0x34, 0x18);
    call_virtual(self + 4, 0x18);
}
DECOMP_THISCALL(0x00423a90, Obj_ReleaseParts3);

// A picture record of the table at 004855E8 (00446ea0 finds one by id): the one before and after
// it at +40h/+44h, in use +158h of at most +15Ch.
struct PictureRec {
    u8 pad0[0x40];
    u32 prev;       // +40
    u32 next;       // +44
    u8 pad48[0x158 - 0x48];
    u16 used;       // +158
    u16 f15a;
    u32 most;       // +15C
};

// 00423ab0: makes a new A4h-byte item (00422ec0 with the five arguments) for picture `id` when
// the detail level (004AA4A0 +14h) is at most the value at 00481170 or id is 3861h, and the
// picture has room, its previous one (if any) is in use and its next one isn't. A kind-1 item
// goes into the list at +34h (`front`) or +1Ch (slot 34h); any other is deleted. Returns the item
// or 0. Matched with one shared `return item;`: the delete arm sets item to 0 and falls to it
// (separate returns per arm let the `new` result carry the returns in ESI).
static u32 Scene_AddItem(P<u8> self, u32 id, s16 a, s8 b, u32 c, u32 d, u8 front) {
    if (!((double)*P<u8>(G<u32>(0x004aa4a0) + 0x14) <= G<double>(0x00481170) || id == 0x3861)) return 0;
    P<PictureRec> pic = call_this(0x00446ea0, 0x004855e8u, id);
    if (!pic || pic->used >= pic->most) return 0;
    P<PictureRec> prev = call_this(0x00446ea0, 0x004855e8u, pic->prev);
    if (pic->prev != 0xffffffff && (!prev || !prev->used)) return 0;
    P<PictureRec> next = call_this(0x00446ea0, 0x004855e8u, pic->next);
    if (next && next->used > 0u) return 0;
    u32 item = new_object(0xa4, 0x00422ec0, id, a, b, c, d);
    if (item && *P<u8>(item + 0x18) == 1) {
        if (front) call_virtual(self + 0x34, 0x34, item);
        else call_virtual(self + 0x1c, 0x34, item);
    } else if (item) {
        call_virtual(item, 0, 1u);
        item = 0;
    }
    return item;
}
DECOMP_THISCALL(0x00423ab0, Scene_AddItem);

// 00423c50: builds a 88h-byte object (00405790 with a, b, 0, 0); when its byte +18h is 1: slot 0Ch
// with (c, d), sets bit 2 of the word at +2Ch and hands it to slot 34h of the object at +4;
// otherwise deletes it (slot 0 with 1). Returns the object, or 0.
struct Spawned { u32 vtbl; u8 pad0[0x18 - 4]; u8 ok; u8 pad1[0x2c - 0x19]; u32 flags; };
struct Spawner { u32 vtbl; u32 sink; };
static P<Spawned> Spawner_Make(P<Spawner> self, u32 a, s16 b, u32 c, u32 d) {
    P<Spawned> obj = (P<Spawned>)new_object(0x88, 0x00405790, a, (s16)b, 0u, 0u);
    if (obj != 0 && obj->ok == 1) {
        call_virtual(obj, 0xc, c, d);
        obj->flags = obj->flags | 2;
        call_virtual((u32)self + 4, 0x34, obj);
    } else if (obj != 0) {
        call_virtual(obj, 0, 1u);
        obj = (P<Spawned>)0u;
    }
    return obj;
}
DECOMP_THISCALL(0x00423c50, Spawner_Make);

// 00423d00: calls virtual slot 18h on the parts at +1C and +34.
static void Obj_ReleaseParts2(P<u8> self) {
    call_virtual(self + 0x1c, 0x18);
    call_virtual(self + 0x34, 0x18);
}
DECOMP_THISCALL(0x00423d00, Obj_ReleaseParts2);

// 00423d20: finds the pointer in the list at +04 (virtual slot 20h item, 2Ch count) and removes it through slot 10h.
static void List_RemoveItem(P<u8> self, u32 item) {
    P<u8> list = self + 4;
    for (u32 i = 0; i < call_virtual(list, 0x2c); i++) {
        if (call_virtual(list, 0x20, i) == item) {
            call_virtual(list, 0x10, i);
            return;
        }
    }
}
DECOMP_THISCALL(0x00423d20, List_RemoveItem);

// 00423d70: walks the two lists at +34h and +1Ch (count slot 2Ch, get slot 20h, remove slot
// 10h): each entry for which 00423560 answers 1 is removed (the index still advances).
static void Owner_PurgeLists(P<u8> self) {
    u32 list = self + 0x34;
    u32 i = 0;
    if (call_virtual(list, 0x2c) > 0u) {
        do {
            u32 item = call_virtual(list, 0x20, i);
            if (item != 0) {
                if (call_this<u8>(0x00423560, item) == true) call_virtual(list, 0x10, i);
            }
            i++;
        } while (i < call_virtual(list, 0x2c));
    }
    list = self + 0x1c;
    i = 0;
    if (call_virtual(list, 0x2c) > 0u) {
        do {
            u32 item = call_virtual(list, 0x20, i);
            if (item != 0) {
                if (call_this<u8>(0x00423560, item) == true) call_virtual(list, 0x10, i);
            }
            i++;
        } while (i < call_virtual(list, 0x2c));
    }
}
DECOMP_THISCALL(0x00423d70, Owner_PurgeLists);

// 00423e00 / 00423e80 / 00423f00: draws the active, visible items (+18h and +24h
// both 1) of one of the panel's three lists (at +4, +1Ch, +34h) through each
// item's method 2Ch, passing the rectangle, the extra argument and the item's
// +2Ch. The count is asked again after each item. Declared void: callers see
// the last count left in EAX, as with the original. `extra` is a byte (the
// transparency flag of 00405e60): a byte can't live in EBP, so it is re-read.
static void DrawListItems(u32 list, Rect r, u8 extra) {
    for (u32 i = 0; i < call_virtual(list, 0x2c); i++) {
        P<u8> item = call_virtual(list, 0x20, i);
        if (item && item[0x18] == 1 && item[0x24] == 1)
            call_virtual(item, 0x2c, r, (u8)extra, *P<u32>(item + 0x2c));
    }
}
static void Panel_DrawList1(P<u8> self, Rect r, u8 extra) { DrawListItems(self + 0x04, r, extra); }
DECOMP_THISCALL(0x00423e00, Panel_DrawList1);
static void Panel_DrawList2(P<u8> self, Rect r, u8 extra) { DrawListItems(self + 0x1c, r, extra); }
DECOMP_THISCALL(0x00423e80, Panel_DrawList2);
static void Panel_DrawList3(P<u8> self, Rect r, u8 extra) { DrawListItems(self + 0x34, r, extra); }
DECOMP_THISCALL(0x00423f00, Panel_DrawList3);


// 00423f80: calls virtual slot 24h with arg on every item of the lists at +34 and then +1C (each list: slot 20h
// item, slot 2Ch count; null items skipped).
static void Parts_NotifyAll(P<u8> self, u32 arg) {
    P<u8> list = self + 0x34;
    for (u32 i = 0; i < call_virtual(list, 0x2c); i++) {
        u32 item = call_virtual(list, 0x20, i);
        if (item) call_virtual(item, 0x24, arg);
    }
    list = self + 0x1c;
    for (u32 i = 0; i < call_virtual(list, 0x2c); i++) {
        u32 item = call_virtual(list, 0x20, i);
        if (item) call_virtual(item, 0x24, arg);
    }
}
DECOMP_THISCALL(0x00423f80, Parts_NotifyAll);

// 00424000: the value at offset 0Ch (the size of a pointer list, see 00424530).
// DECOMP_TEMPLATE_MEMBER ?Size@?$PtrListT@UM_004580a0@@$09@@UAEIXZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 Obj_Field0C(P<u32> self) { return self[3]; }
DECOMP_THISCALL(0x00424000, Obj_Field0C);

// 00424010: the value at offset 08.
// DECOMP_TEMPLATE_MEMBER ?Size@?$PtrArrayT@UM_004580a0@@$09@@UAEIXZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 Obj_Field08(P<u32> self) { return self[2]; }
DECOMP_THISCALL(0x00424010, Obj_Field08);

// 00424020: calls virtual slot 0 with 0 (the deleting destructor with the flag clear).
// DECOMP_TEMPLATE_MEMBER ?Clear@?$PtrArrayT@UM_004580a0@@$09@@UAEXXZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 Obj_CallSlot0(P<u8> self) { return call_virtual(self, 0, 0u); }
DECOMP_THISCALL(0x00424020, Obj_CallSlot0);

// 00424030: forwards to the object's virtual method 1Ch.
// DECOMP_TEMPLATE_MEMBER ?Get@?$PtrArrayT@UM_004580a0@@$09@@UAEII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 Obj_Forward1C(P<u32> self, u32 arg) { return call_virtual(self, 0x1c, arg); }
DECOMP_THISCALL(0x00424030, Obj_Forward1C);

struct Quad { u32 a, b, c, d; };
#pragma pack(1)
struct Tail11 { u32 a, b; u16 c; u8 d; };
#pragma pack()
struct Record88 {  // 88h bytes; vtable 00477488 (00477820 for a moment while it is copied)
    u32 vtable;
    u32 f04;
    Quad q08;
    u8 f18;
    u8 pad19[3];
    u32 f1c, f20;
    u8 f24;
    u8 pad25[3];
    u32 f28, f2c;
    Quad q30;
    u32 f40, f44, f48, f4c, f50, f54, f58, f5c, f60, f64, f68, f6c;
    u8 f70;
    u8 pad71[3];
    u32 f74, f78;
    Tail11 tail;  // +7Ch
    u8 pad87;
};

// 00424040: hands a copy (88h bytes, made field by field) of the record `rec` to this object's
// virtual 28h together with `key`; with no memory it hands 0.
// DECOMP_TEMPLATE_MEMBER ?AddCopy@?$PtrArrayT@UM_00405790@@$09@@UAEXIPAX@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void Records_AddCopy(P<u8> self, u32 key, P<Record88> rec) {
    P<Record88> copy = (P<Record88>)rt_call(0x00465ce0, 0x88u);
    u32 arg;
    if (copy != 0) {
        copy->f04 = rec->f04;
        copy->q08 = rec->q08;
        copy->f18 = rec->f18;
        copy->f1c = rec->f1c;
        copy->f20 = rec->f20;
        copy->vtable = 0x00477820;
        copy->f24 = rec->f24;
        copy->f28 = rec->f28;
        copy->f2c = rec->f2c;
        copy->q30 = rec->q30;
        copy->f40 = rec->f40;
        copy->f44 = rec->f44;
        copy->f48 = rec->f48;
        copy->f4c = rec->f4c;
        copy->f50 = rec->f50;
        copy->f54 = rec->f54;
        copy->f58 = rec->f58;
        copy->f5c = rec->f5c;
        copy->f60 = rec->f60;
        copy->f64 = rec->f64;
        copy->f68 = rec->f68;
        copy->f6c = rec->f6c;
        copy->f70 = rec->f70;
        copy->f74 = rec->f74;
        copy->f78 = rec->f78;
        copy->tail = rec->tail;
        copy->vtable = 0x00477488;
        arg = copy;
    } else {
        arg = 0;
    }
    call_virtual(self, 0x28, key, arg);
}
DECOMP_THISCALL(0x00424040, Records_AddCopy);

// 00424170: puts `item` in slot `index` of the pointer table at +4 (count at +8). An index past
// the count first asks slot 0 of this object to grow to 1 - (int)(index * scale) (scale 00477c08);
// the old entry is deleted (slot 0 of its table, argument 1). Returns the stored item.
// DECOMP_FUNCS 1: STAND-IN, the function this file compiled here before VC5 made it as a template member
// DECOMP_TEMPLATE_MEMBER ?Set@?$PtrArrayT@UM_00405790@@$09@@UAEIII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 Table_SetSlot(P<u8> self, u32 index, u32 item) {
    if (index >= *P<u32>(self + 8)) {
        call_virtual(self, 0, 1 - (s32)((double)(u64)index * -1.1));
    }
    u32 old = *P<u32>(*P<u32>(self + 4) + index * 4);
    if (old != 0) {
        call_virtual(old, 0, 1u);
        *P<u32>(*P<u32>(self + 4) + index * 4) = 0;
    }
    *P<u32>(*P<u32>(self + 4) + index * 4) = item;
    return P<u32>(*P<u32>(self + 4))[index];
}
DECOMP_THISCALL(0x00424170, Table_SetSlot);

// 004241e0: removes the item at index i from the pointer list (items at +04, count at +0C): fetches it through
// virtual slot 1Ch, closes the gap with a memmove (00466ea0), clears the last slot and decrements the count.
// Returns the removed item (0 when there was none).
// DECOMP_TEMPLATE_MEMBER ?Remove@?$PtrListT@UM_004580a0@@$09@@UAEII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 PtrList_RemoveAt(P<u8> self, u32 i) {
    u32 item = call_virtual(self, 0x1c, i);
    if (item) {
        if (i < *P<u32>(self + 0xc) - 1) {
            u32 next = i + 1;
            P<u32> items = *P<u32>(self + 4);
            rt_call(0x00466ea0, (u32)(items + i), (u32)(items + next), (*P<u32>(self + 0xc) - next) * 4);
        }
        P<u32> items2 = *P<u32>(self + 4);
        items2[*P<u32>(self + 0xc) - 1] = 0;
        *P<u32>(self + 0xc) -= 1;
    }
    return item;
}
DECOMP_THISCALL(0x004241e0, PtrList_RemoveAt);

// 00424250: while the count at +0C is not zero, calls virtual slot 0Ch with count - 1.
// DECOMP_TEMPLATE_MEMBER ?ClearAll@?$PtrListT@UM_004580a0@@$09@@UAEXXZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void List_ClearViaSlot0C(P<u8> self) {
    while (*P<u32>(self + 0xc)) call_virtual(self, 0xc, *P<u32>(self + 0xc) - 1);
}
DECOMP_THISCALL(0x00424250, List_ClearViaSlot0C);

// 00424270: the same through virtual slot 10h.
// DECOMP_TEMPLATE_MEMBER ?DeleteAll@?$PtrListT@UM_004580a0@@$09@@UAEXXZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void List_ClearViaSlot10(P<u8> self) {
    while (*P<u32>(self + 0xc)) call_virtual(self, 0x10, *P<u32>(self + 0xc) - 1);
}
DECOMP_THISCALL(0x00424270, List_ClearViaSlot10);

struct PtrListS {
    u32 vtable;  // 0
    u32 items;  // 4
    u32 capacity;  // 8
    u32 count;  // C
};
// 00424290: sets item i of the pointer list (items at +04, capacity at +08, count at +0C): 0 when i is past the
// count; grows through virtual slot 0 when i is past the capacity; deletes the old item (virtual slot 0 with 1),
// stores the new one and returns it.
// DECOMP_TEMPLATE_MEMBER ?Set@?$SortedListT@UM_00405790@@$09@@UAEIII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 PtrList_SetAt(P<PtrListS> self, u32 i, u32 value) {
    if (i > self->count) return 0;
    if (i >= self->capacity) call_virtual(self, 0, 1 - (s32)((double)i * -1.1));
    if (P<u32>(self->items)[i]) {
        call_virtual(P<u32>(self->items)[i], 0, 1);
        P<u32>(self->items)[i] = 0;
    }
    P<u32>(self->items)[i] = value;
    return P<u32>(self->items)[i];
}
DECOMP_THISCALL(0x00424290, PtrList_SetAt);

// The pointer table of 00424320: item array at +4, capacity at +8, used count at +0Ch.
struct PtrTable {
    u32 vtbl;
    P<u32> items;
    u32 capacity;
    u32 count;
};

// 00424320: inserts `item` at `index` (not past the used count; else -1): grows the table
// (slot 0 with ftol(count * 00477c10)) when full, moves the tail up one entry (00466ea0 =
// memmove), clears the gap, stores through slot 28h and counts it. Returns index.
// DECOMP_TEMPLATE_MEMBER ?Insert@?$SortedListT@UM_00405790@@$09@@UAEHII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 PtrTable_Insert(P<PtrTable> self, u32 index, u32 item) {
    u32 count = self->count;
    if (index > count) return 0xffffffff;
    if (count + 1 > self->capacity) {
        call_virtual(self, 0, (s32)((double)(u64)count * 1.1));
    }
    if (index != self->count) {
        P<u32> items = self->items;
        rt_call(0x00466ea0, (u32)(items + (index + 1)), (u32)(items + index), (self->count - index) * 4);
        self->items[index] = 0;
    }
    call_virtual(self, 0x28, index, item);
    self->count += 1;
    return index;
}
DECOMP_THISCALL(0x00424320, PtrTable_Insert);

// The record sorter of 004243c0: key offset at +10h, key kind at +14h.
struct Sorter {
    u8 unknown[0x10];
    s32 off;
    s32 kind;
};

// 004243c0: compares two records by the sorter's key (kind -4/-3 a 32-bit value, -2 a
// signed and -1 an unsigned 16-bit value, otherwise that many bytes); records with
// equal keys keep their order (a - b).
// DECOMP_TEMPLATE_MEMBER ?KeyCompare@?$SortedListT@UM_00405790@@$09@@UAEHII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static s32 Sorter_Compare(P<Sorter> self, P<u8> a, P<u8> b) {
    s32 r;
    switch (self->kind) {
    case -4:
    case -3:
        r = *P<s32>(a + self->off) - *P<s32>(b + self->off);
        break;
    case -2:
        r = (s32)*P<s16>(a + self->off) - (s32)*P<s16>(b + self->off);
        break;
    case -1:
        r = (s32)*P<u16>(a + self->off) - (s32)*P<u16>(b + self->off);
        break;
    default:
        r = mem_cmp(a + self->off, b + self->off, self->kind);
        break;
    }
    if (r == 0) r = (s32)(a - b);
    return r;
}
DECOMP_THISCALL(0x004243c0, Sorter_Compare);

struct BufPart {
    u32 vtable;  // 0
    u32 block;  // 4
    u32 size;  // 8
    u32 used;  // C
};

// 00424460: destructor of the object with vtable 00477BD0: clears +0C and +08 and frees the buffer at +04.
// DECOMP_TEMPLATE_MEMBER ??1?$SortedListT@UM_00405790@@$09@@UAE@XZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void Obj477bd0_Destroy(P<BufPart> self) {
    u32 buf = self->block;
    self->used = 0;
    self->vtable = 0x00477bd0;
    self->size = 0;
    if (buf) rt_call(0x00465cd0, buf);
    self->block = 0;
}
DECOMP_THISCALL(0x00424460, Obj477bd0_Destroy);
#pragma intrinsic(abs)

// 00424490: stores two values at +10h/+14h, then runs virtual method 50h.
// DECOMP_TEMPLATE_MEMBER ?SetKey@?$SortedListT@UM_00405790@@$09@@UAEIII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 Obj_SetPairAndNotify(P<u8> self, u32 a, u32 b) {
    *P<u32>(self + 0x10) = a;
    u32 o = self;
    *P<u32>(o + 0x14) = b;
    call_virtual(o, 0x50);
    return 0;
}
DECOMP_THISCALL(0x00424490, Obj_SetPairAndNotify);

// 004244b0: with a nonempty list (count at +0Ch), calls virtual method 40h
// (arg, 0, count - 1); returns -1 for an empty list, else the call's result.
// DECOMP_TEMPLATE_MEMBER ?IndexOf@?$SortedListT@UM_00405790@@$09@@UAEHI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 List_CallLast(P<u8> self, u32 arg) {
    u32 n = *P<u32>(self + 0xc);
    u32 r = 0xffffffff;
    if (n > 0) r = call_virtual(self, 0x40, arg, 0u, n - 1);
    return r;
}
DECOMP_THISCALL(0x004244b0, List_CallLast);

// 004244d0: with more than one entry, calls virtual method 3Ch (0, count - 1); returns 0.
// DECOMP_TEMPLATE_MEMBER ?SortAll@?$SortedListT@UM_00405790@@$09@@UAEIXZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 List_CallIfMany(P<u8> self) {
    u32 n = *P<u32>(self + 0xc);
    if (n > 1) call_virtual(self, 0x3c, 0u, n - 1);
    return 0;
}
DECOMP_THISCALL(0x004244d0, List_CallIfMany);

// 004244f0: clears every item pointer of the list (items at +4, count at +8).
// DECOMP_TEMPLATE_MEMBER ?ClearAll@?$PtrArrayT@UM_004580a0@@$09@@UAEXXZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 PtrList_Clear(P<u8> self) {
    u32 i = 0;
    if (*P<u32>(self + 8) > 0) {
        do {
            (*P<P<u32> >(self + 4))[i] = 0;
            i++;
        } while (i < *P<u32>(self + 8));
    }
    return i;
}
DECOMP_THISCALL(0x004244f0, PtrList_Clear);

// 00424510: calls virtual method 10h for each index 0..count-1 (count at +8).
// DECOMP_TEMPLATE_MEMBER ?DeleteAll@?$PtrArrayT@UM_004580a0@@$09@@UAEXXZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void PtrList_ForEachIndex(P<u8> self) {
    u32 i = 0;
    if (*P<u32>(self + 8) > 0) {
        do {
            call_virtual(self, 0x10, i);
            i++;
        } while (i < *P<u32>(self + 8));
    }
}
DECOMP_THISCALL(0x00424510, PtrList_ForEachIndex);

// Pointer list: items at +04, count at +08.
struct PtrList {
    u32 vtable;
    P<u32> items;
    u32 count;
};
#pragma function(abs)
// 00424530: the item at index i, or 0 when i is past the end.
// DECOMP_TEMPLATE_MEMBER ?At@?$PtrArrayT@UM_004580a0@@$09@@UAEII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 PtrList_At(P<PtrList> self, u32 i) {
    if (i >= self->count) return 0;
    return self->items[i];
}
DECOMP_THISCALL(0x00424530, PtrList_At);
#pragma pack(1)
struct Tail11_c5 {  // 11 bytes copied as one piece (dword, dword, word, byte)
    u32 a;
    u32 b;
    u16 c;
    u8 d;
};
#pragma pack()
struct CloneSrc {  // an object of 0A4h bytes: 3 vtable generations, copied member by member
    u32 vtable;  // +0
    u32 f04;
    Rect r08;  // +8
    u8 b18;
    u32 f1c;
    u32 f20;
    u8 b24;
    u32 f28;
    u32 f2c;
    Rect r30;  // +30h
    u32 f40, f44, f48, f4c, f50, f54, f58, f5c, f60, f64, f68, f6c;
    u8 b70;
    u32 f74;
    u32 f78;
    Tail11_c5 t7c;  // +7Ch
    u8 pad87;
    u8 b88;
    u16 w8a;
    u32 f8c;
    u32 f90;
    u8 b94;
    u32 f98;
    u32 f9c;
    u32 fa0;
};

// 00424550: makes a 0A4h-byte copy of the object `src` (copying every field) and hands it to
// the owner's virtual slot 28h together with `arg`; with no memory it hands 0.
// DECOMP_TEMPLATE_MEMBER ?AddCopy@?$PtrArrayT@UM_00422ec0@@$0GE@@@UAEXIPAX@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void Clone_Add(P<u32> self, u32 arg, P<CloneSrc> src) {
    u32 r;
    P<CloneSrc> c = rt_call(0x00465ce0, 0xa4u);
    if (c != 0) {
        c->f04 = src->f04;
        c->r08 = src->r08;
        c->b18 = src->b18;
        c->f1c = src->f1c;
        c->f20 = src->f20;
        c->vtable = 0x00477820;
        c->b24 = src->b24;
        c->f28 = src->f28;
        c->f2c = src->f2c;
        c->r30 = src->r30;
        c->f40 = src->f40;
        c->f44 = src->f44;
        c->f48 = src->f48;
        c->f4c = src->f4c;
        c->f50 = src->f50;
        c->f54 = src->f54;
        c->f58 = src->f58;
        c->f5c = src->f5c;
        c->f60 = src->f60;
        c->f64 = src->f64;
        c->f68 = src->f68;
        c->f6c = src->f6c;
        c->b70 = src->b70;
        c->f74 = src->f74;
        c->f78 = src->f78;
        c->t7c = src->t7c;
        c->vtable = 0x00477488;
        c->b88 = src->b88;
        c->w8a = src->w8a;
        c->f8c = src->f8c;
        c->f90 = src->f90;
        c->b94 = src->b94;
        c->f98 = src->f98;
        c->f9c = src->f9c;
        c->fa0 = src->fa0;
        c->vtable = 0x00477a90;
        r = c.a;
    } else {
        r = 0;
    }
    call_virtual(self, 0x28, arg, r);
}
DECOMP_THISCALL(0x00424550, Clone_Add);

// 004246f0: same as 00424170 (a second copy): puts `item` in slot `index` of the pointer table at +4 (count at +8). An index past
// the count first asks slot 0 of this object to grow to 1 - (int)(index * scale) (scale 00477c08);
// the old entry is deleted (slot 0 of its table, argument 1). Returns the stored item.
// DECOMP_FUNCS 1: STAND-IN, the function this file compiled here before VC5 made it as a template member
// DECOMP_TEMPLATE_MEMBER ?Set@?$PtrArrayT@UM_00422ec0@@$0GE@@@UAEIII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 Table2_SetSlot(P<u8> self, u32 index, u32 item) {
    if (index >= *P<u32>(self + 8)) {
        call_virtual(self, 0, 1 - (s32)((double)(u64)index * -1.1));
    }
    u32 old = *P<u32>(*P<u32>(self + 4) + index * 4);
    if (old != 0) {
        call_virtual(old, 0, 1u);
        *P<u32>(*P<u32>(self + 4) + index * 4) = 0;
    }
    *P<u32>(*P<u32>(self + 4) + index * 4) = item;
    return P<u32>(*P<u32>(self + 4))[index];
}
DECOMP_THISCALL(0x004246f0, Table2_SetSlot);
#pragma intrinsic(abs)

// 00424760: is there an item at index i (in range and not null)?
// DECOMP_TEMPLATE_MEMBER ?Has@?$PtrArrayT@UM_004580a0@@$09@@UAE_NI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 PtrList_Has(P<u8> self, u32 i) {
    if (i < *P<u32>(self + 8) && (*P<P<u32> >(self + 4))[i] != 0) return 1;
    return 0;
}
DECOMP_THISCALL(0x00424760, PtrList_Has);

struct PtrTable424 { u32 vtbl; P<u32> items; u32 capacity; u32 used; };
#pragma function(abs)
// DECOMP_SYMBOLS 25: names the original declared before this copy; without them the last load is [ecx+edi]
// 00424790: Table_SetSlot with a bounds check: an index past the used count (+0Ch) stores
// nothing and returns 0.
// DECOMP_FUNCS 1: STAND-IN, the function this file compiled here before VC5 made it as a template member
// DECOMP_TEMPLATE_MEMBER ?Set@?$SortedListT@UM_00422ec0@@$0GE@@@UAEIII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
// DECOMP_SYMBOLS 43: STAND-IN, names the original declared before this function that this file lacks
static u32 Table_SetSlotChecked(P<PtrTable424> self, u32 index, u32 item) {
    if (index > self->used) return 0;
    if (index >= self->capacity) {
        call_virtual(self, 0, 1 - (s32)((double)(u64)index * -1.1));
    }
    u32 old = self->items[index];
    if (old != 0) {
        call_virtual(old, 0, 1u);
        self->items[index] = 0;
    }
    self->items[index] = item;
    return *P<u32>(index * 4 + self->items.a);
}
DECOMP_THISCALL(0x00424790, Table_SetSlotChecked);


struct SortedList {
    u32 vt;
    P<u32> items;  // +4
};
// 00424820: binary search in the sorted item list (items at +4) for key, between indexes lo and
// hi; virtual method 48h compares (key, item), method 40h is this search. Returns the index, or
// -1 when it is not there.
// DECOMP_TEMPLATE_MEMBER ?Find@?$SortedListT@UM_00405790@@$09@@UAEHIII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static s32 SortedList_Find(P<SortedList> self, u32 key, u32 lo, u32 hi) {
    if (hi - lo <= 2) {
        while (lo <= hi && (s32)call_virtual(self, 0x48, key, self->items[lo]) > 0) lo++;
        if (lo <= hi && key == self->items[lo]) return lo;
        return -1;
    }
    u32 mid = ((hi - lo) >> 1) + lo;
    if ((s32)call_virtual(self, 0x48, key, self->items[mid]) < 0) return call_virtual(self, 0x40, key, lo, mid);
    return call_virtual(self, 0x40, key, mid, hi);
}
DECOMP_THISCALL(0x00424820, SortedList_Find);

// 004248c0: inserts `item` at `index` (not past the used count at +0Ch; else -1): grows the
// table (slot 0 with ftol(count * 00477c10)) when full, moves the tail up one entry
// (00466ea0 = memmove), clears the gap, stores through slot 28h and counts it. Returns index.
// DECOMP_FUNCS 1: STAND-IN, the function this file compiled here before VC5 made it as a template member
// DECOMP_TEMPLATE_MEMBER ?Insert@?$SortedListT@UM_00422ec0@@$0GE@@@UAEHII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 Table_Insert(P<u8> self, u32 index, u32 item) {
    u32 count = *P<u32>(self + 0xc);
    if (index > count) return 0xffffffff;
    if (count + 1 > *P<u32>(self + 8)) {
        call_virtual(self, 0, (s32)((double)(u64)count * 1.1));
    }
    if (index != *P<u32>(self + 0xc)) {
        P<u32> items = *P<u32>(self + 4);
        rt_call(0x00466ea0, (u32)(items + (index + 1)), (u32)(items + index), (*P<u32>(self + 0xc) - index) * 4);
        P<u32>(*P<u32>(self + 4))[index] = 0;
    }
    call_virtual(self, 0x28, index, item);
    *P<u32>(self + 0xc) += 1;
    return index;
}
DECOMP_THISCALL(0x004248c0, Table_Insert);

// The record sorter of 00424960 (a second copy of 004243c0): key offset at +10h, kind at +14h.
struct Sorter2 {
    u8 unknown[0x10];
    s32 off;
    s32 kind;
};

// DECOMP_FIXED_ARGS sprintf: STAND-IN, sprintf (00466d60, called by 00428400 in this file) declared with its call's four arguments, not as stdio.h does; with the variadic declaration 00424960 swaps registers (the declarations change the name count before it)
// DECOMP_SYMBOLS 2: STAND-IN, register choices of 00424960 with the library functions named (the names and functions before it set them)
// 00424960: compares two records by the sorter's key (kind -4/-3 a 32-bit value, -2 a signed
// and -1 an unsigned 16-bit value, otherwise that many bytes); equal keys keep their order.
// DECOMP_FUNCS 1: STAND-IN, the function this file compiled here before VC5 made it as a template member
// DECOMP_TEMPLATE_MEMBER ?KeyCompare@?$SortedListT@UM_00422ec0@@$0GE@@@UAEHII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
// DECOMP_SYMBOLS 1: STAND-IN, names the original declared before this function that this file lacks
static s32 Sorter2_Compare(P<Sorter2> self, P<u8> a, P<u8> b) {
    s32 r;
    switch (self->kind) {
    case -4:
    case -3:
        r = *P<s32>(a + self->off) - *P<s32>(b + self->off);
        break;
    case -2:
        r = (s32)*P<s16>(a + self->off) - (s32)*P<s16>(b + self->off);
        break;
    case -1:
        r = (s32)*P<u16>(a + self->off) - (s32)*P<u16>(b + self->off);
        break;
    default:
        r = mem_cmp(a + self->off, b + self->off, self->kind);
        break;
    }
    if (r == 0) r = (s32)(a - b);
    return r;
}
DECOMP_THISCALL(0x00424960, Sorter2_Compare);

struct PtrListObj {
    u32 vtable, items, used, count;
};
#pragma intrinsic(abs)

// 00424a00: resets the list to the empty base state (vtable 00477B40) and frees its item array.
// DECOMP_TEMPLATE_MEMBER ??1?$SortedListT@UM_00422ec0@@$0GE@@@UAE@XZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void PtrList_Reset(P<u8> self) {
    P<PtrListObj> l = self;
    l->count = 0;
    l->vtable = 0x00477b40;
    l->used = 0;
    if (l->items) rt_call(0x00465cd0, l->items);
    l->items = 0;
}
DECOMP_THISCALL(0x00424a00, PtrList_Reset);

// 00424a30: destructor of a list class with vtable 00477BD0; frees the item
// array, and the object itself when bit 0 of flags is set (the deleting form).
// DECOMP_TEMPLATE_MEMBER ??_G?$PtrArrayT@UM_00405790@@$09@@UAEPAXI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static P<PtrListObj> PtrListB_Destroy(P<PtrListObj> self, u32 flags) {
    self->vtable = 0x00477bd0;
    self->used = 0;
    if (self->items) rt_call(0x00465cd0, self->items);
    self->items = 0;
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00424a30, PtrListB_Destroy);

// 00424a70: deleting form of the destructor that calls 00424460.
// DECOMP_TEMPLATE_MEMBER ??_G?$SortedListT@UM_00405790@@$09@@UAEPAXI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static P<PtrListObj> PtrListC_Destroy(P<PtrListObj> self, u32 flags) {
    call_this(0x00424460, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00424a70, PtrListC_Destroy);

// 00424a90: the same for vtable 00477B40.
// DECOMP_TEMPLATE_MEMBER ??_G?$PtrArrayT@UM_00422ec0@@$0GE@@@UAEPAXI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static P<PtrListObj> PtrListA_Destroy(P<PtrListObj> self, u32 flags) {
    self->vtable = 0x00477b40;
    self->used = 0;
    if (self->items) rt_call(0x00465cd0, self->items);
    self->items = 0;
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00424a90, PtrListA_Destroy);

// 00424ad0: deleting form of the destructor that calls 00424a00 (PtrList_Reset).
// DECOMP_TEMPLATE_MEMBER ??_G?$SortedListT@UM_00422ec0@@$0GE@@@UAEPAXI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static P<PtrListObj> PtrListD_Destroy(P<PtrListObj> self, u32 flags) {
    call_this(0x00424a00, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00424ad0, PtrListD_Destroy);
