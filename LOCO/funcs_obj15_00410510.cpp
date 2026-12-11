// obj15_00410510: object 15 of the game code, functions 00410510..00412600; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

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

// A list (vtable 00477758) on a buffer of 10 dwords (vtable 00477798): the buffer's part first
// (data from operator new, cleared, at +4; its capacity at +8, 0 and no data when there was no
// memory), then the list's vtable and its count at +0Ch cleared. Written as one function: as a
// base class the buffer's part stays a call (members and bases built inline need a function of the file).
// DECOMP_TEMPLATE_CLASS PtrListT<M_004580a0> 0x10: for VC5 the list is the class template instance (block above)
static P<u8> List477758_Construct(P<u8> self) {
    *P<u32>(self) = 0x00477798;
    *P<u32>(self + 8) = 0;
    *P<u32>(self + 4) = 0;
    u32 data = rt_call(0x00465ce0, 0x28u);
    *P<u32>(self + 4) = data;
    mem_set(data, 0, 0x28);
    u32 cap;
    if (*P<u32>(self + 4) != 0) cap = 10;
    else cap = 0;
    *P<u32>(self + 8) = cap;
    if (cap == 0) {
        *P<u32>(self + 4) = 0;
    }
    *P<u32>(self) = 0x00477758;
    *P<u32>(self + 0xc) = 0;
    return self;
}

struct Obj477718 {
    u8 pad000[0x24];
    u8 f24;
    u8 pad025[0x88 - 0x25];
    s32 f88;
    u8 pad08c;
    u8 f8d;
    u8 pad08e[0xa4 - 0x8e];
    u8 fa4;
    u8 pada5[0xb4 - 0xa5];
    u8 fb4;
    u8 padb5[0xc4 - 0xb5];
    u8 fc4;
    u8 padc5[0xd4 - 0xc5];
    u8 fd4;
    u8 padd5[0xe4 - 0xd5];
    u8 fe4, fe5, fe6, fe7;
    u32 fe8;
    u8 fec;
    u8 padED[3];
    u8 ff0[12];
    u8 ffc[12];
    u32 f108;
};
// 00410510: constructor of the class with vtable 00477718: its base (00405790 with -1, -1, 0, 0),
// the list member at +10Ch, the byte at +24h = 1, 00411DC0 (0, 1, 0), the fields +88h = -1 and
// +E8h..+108h cleared, the two system settings (3 at +F0h, 4 at +FCh), the flag bytes cleared,
// and 00410840.
// DECOMP_PLAIN
static P<u8> Obj477718_Construct(P<u8> self) {
    base_ctor(0x00405790, self, 0xffffffffu, 0xffffffffu, 0u, 0u);
    member_ctor(List477758_Construct, self + 0x10c);
    *P<u32>(self) = 0x00477718;
    P<Obj477718> o = self;
    self[0x24] = 1;
    call_this(0x00411dc0, self, 0u, 1u, 0u);
    o->f88 = -1;
    o->fe8 = 0;
    o->fec = 0;
    mem_set(self + 0xf0, 0, 12);
    mem_set(self + 0xfc, 0, 12);
    call_import(0x004772ec, 3u, 0u, self + 0xf0, 0u);
    call_import(0x004772ec, 4u, 0u, self + 0xfc, 0u);
    o->fa4 = 0;
    o->fb4 = 0;
    o->fc4 = 0;
    o->fd4 = 0;
    o->fe4 = 0;
    o->fe5 = 0;
    o->fe6 = 0;
    o->fe7 = 0;
    o->f108 = 0;
    o->f8d = 0;
    call_this(0x00410840, self);
    return self;
}
DECOMP_CONSTRUCTOR(0x00410510, Obj477718_Construct);
// DECOMP_COMPILER_MADE M_00410510: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Obj_Delete_00410680(P<u32> self, u32 flags) {
    call_this(0x00410680, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00410660, Obj_Delete_00410680);

// A buffer (vtable 00477798): data at +4, its capacity at +8; its destructor clears the
// capacity, frees (00465cd0) and clears the data.
static void Buffer477798_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477798;
    u32 data = *P<u32>(self + 4);
    *P<u32>(self + 8) = 0;
    if (data != 0) rt_call(0x00465cd0, data);
    *P<u32>(self + 4) = 0;
}
// A list (vtable 00477758) on that buffer: its count at +0Ch cleared, then the buffer's destructor.
static void List477758_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477758;
    *P<u32>(self + 0xc) = 0;
    base_dtor(Buffer477798_Destroy, self);
}

// 00410680: destructor of the class with vtable 00477718: its list member at +10Ch destroyed
// inline, then its base (00405870).
static void Obj477718_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477718;
    member_dtor(List477758_Destroy, self + 0x10c);
    base_dtor(0x00405870, self);
}
DECOMP_DESTRUCTOR(0x00410680, Obj477718_Destroy);

// 00410700: reads the system parameter 4 into F0h, lets the sub-object at 10Ch run its slot 14h, then 00411dc0(0, 1, 0) and virtual slot 18h (0, -1, 0).
static void Win_RefreshSystemInfo(P<u8> self) {
    call_import(0x004772ec, 4u, 0u, self + 0xf0, 0u);
    call_virtual(self + 0x10c, 0x14);
    call_this(0x00411dc0, self, 0u, 1u, 0u);
    call_virtual(self, 0x18, 0u, 0xffffffffu, 0u);
}
DECOMP_THISCALL(0x00410700, Win_RefreshSystemInfo);

// 00410750: checks that the four records 5015h, 5014h, 501Ah and 501Bh exist in the table
// 004855E8 (004472b0): each one found is set up (00448d60), flagged 1 at +8 and released
// (00448ee0); true only when all four were found. The record is kept at +44h meanwhile.
static bool Obj_CheckRecords(P<u8> self) {
    bool all = true;
    P<u8> rec = call_this(0x004472b0, 0x004855e8u, 0x5015u);
    *P<u32>(self + 0x44) = rec;
    if (rec != 0) {
        call_this(0x00448d60, rec);
        *P<u8>(*P<u32>(self + 0x44) + 8) = 1;
        call_this(0x00448ee0, *P<u32>(self + 0x44));
        *P<u32>(self + 0x44) = 0;
    } else all = false;
    rec = call_this(0x004472b0, 0x004855e8u, 0x5014u);
    *P<u32>(self + 0x44) = rec;
    if (rec != 0) {
        call_this(0x00448d60, rec);
        *P<u8>(*P<u32>(self + 0x44) + 8) = 1;
        call_this(0x00448ee0, *P<u32>(self + 0x44));
        *P<u32>(self + 0x44) = 0;
    } else all = false;
    rec = call_this(0x004472b0, 0x004855e8u, 0x501au);
    *P<u32>(self + 0x44) = rec;
    if (rec != 0) {
        call_this(0x00448d60, rec);
        *P<u8>(*P<u32>(self + 0x44) + 8) = 1;
        call_this(0x00448ee0, *P<u32>(self + 0x44));
        *P<u32>(self + 0x44) = 0;
    } else all = false;
    rec = call_this(0x004472b0, 0x004855e8u, 0x501bu);
    *P<u32>(self + 0x44) = rec;
    if (rec != 0) {
        call_this(0x00448d60, rec);
        *P<u8>(*P<u32>(self + 0x44) + 8) = 1;
        call_this(0x00448ee0, *P<u32>(self + 0x44));
        *P<u32>(self + 0x44) = 0;
        return all;
    }
    return false;
}
DECOMP_THISCALL(0x00410750, Obj_CheckRecords);

// 00410840: the mouse pointer object's step (00410840 of 004854C8, called by
// the game step): animates it (00405c40), then, when it has an image (+40h),
// runs its pending jobs: +8Eh (00410a40 decides, 00410d20 does it), +A4h
// (00411000), +B4h (00411230), dropping what it carries (+E8h, when +ECh is
// set, +E6h clear and the carried object's method 54h agrees: 00411580, and
// with +E4h the link is cleared both ways), and two position updates (+C4h:
// +C8h through 00412060 into +CCh/+D0h; +D4h: +D8h into +DCh/+E0h; each also
// clears 004AAD08's flag through 00456140). When any job was pending, the
// pointer's shape is refreshed for the display mode (004851F4: 3 through
// 00411ae0, 4 through 004117b0 and 00410d20, others but 1 plain 1400h) and set
// to 1400h when the pointer isn't active (+18h). The result is what the
// original leaves in EAX.
struct PointerPts {  // the pointer object's two map positions (00412060 results)
    u8 pad0[0xcc];
    Point world_a;  // +CCh: from the screen position at +C8h
    u8 pad1[0xdc - 0xd4];
    Point world_b;  // +DCh: from the screen position at +D8h
};
static void Pointer_Step(P<u8> self) {
    if (!self[0x24]) return;
    call_this(0x00405c40, self);
    bool pending;
    if (self[0xa4] || self[0xc4] || self[0xb4]) {
        pending = true;
    } else {
        leave_eax((incoming_eax() & ~0xffu) | self[0x8e]);  // the original tests AL
        pending = false;
        if (self[0x8e]) pending = true;
    }
    if (*P<u32>(self + 0x40)) {
        if (self[0x8e] && call_this<bool>(0x00410a40, self)) {
            call_this(0x00410d20, self);
            self[0x8e] = 0;
        }
        if (self[0xa4]) call_this(0x00411000, self);
        if (self[0xb4]) call_this(0x00411230, self);
        u32 carried = *P<u32>(self + 0xe8);
        if (carried && self[0xec] && !self[0xe6] && call_virtual<bool>(carried, 0x54, *P<u32>(carried + 0x4c), *P<u32>(carried + 0x50))) {
            call_this(0x00411580, self);
            if (self[0xe4]) {
                u32 c = *P<u32>(self + 0xe8);
                leave_eax(c);
                *P<u32>(c + 0xa0) = 0;
                *P<u32>(self + 0xe8) = 0;
            }
        }
        if (self[0xc4]) {
            u32 v = *P<u32>(self + 0xc8);
            Point p = call_this<Point>(0x00412060, self, Point(v & 0xffff, v >> 16));
            P<PointerPts>(self)->world_a = p;
            self[0xc4] = 0;
            call_this(0x00456140, 0x004aad08u, 0u, 0u);
            self[0xe4] = 0;
        }
        if (self[0xd4]) {
            u32 v = *P<u32>(self + 0xd8);
            Point p = call_this<Point>(0x00412060, self, Point(v & 0xffff, v >> 16));
            P<PointerPts>(self)->world_b = p;
            self[0xb4] = 0;
            self[0xd4] = 0;
            self[0xe5] = 0;
            call_this(0x00456140, 0x004aad08u, 0u, 0u);
        }
    }
    if (pending) {
        switch (G<u32>(0x004851f4)) {
            case 1: leave_eax(0); break;
            case 3: call_this(0x00411ae0, self); break;
            case 4:
                call_this(0x004117b0, self);
                call_this(0x00410d20, self);
                break;
            default: call_this(0x00411fb0, self, 0x1400u); break;
        }
        if (self[0x18] != 1) call_this(0x00411fb0, self, 0x1400u);
    }
}
DECOMP_THISCALL(0x00410840, Pointer_Step);

// 00410a20: when 00410a40 says yes, runs 00410d20 and clears the byte at 8Eh.
static void Obj_FinishIfReady(P<u8> self) {
    if (call_this<bool>(0x00410a40, self)) {
        call_this(0x00410d20, self);
        self[0x8e] = 0;
    }
}
DECOMP_THISCALL(0x00410a20, Obj_FinishIfReady);

static const u32 ClientToScreen = 0x00477378;
static const u32 WindowFromPoint = 0x004772e4;
static const u32 SetCursorPos = 0x00477250;

// Pointer: +24h, +40h the object under it (its id at +4), +88h the id it is
// dragging, +90h the position in the main window (x low word, y high word),
// +94h/+98h on the screen, +9Ch/+0A0h in the world, +0E4h/+0E6h, +0E8h an
// object that follows it (shown when +0ECh).

#ifdef __clang__
// The Mac side returns EAX whole: callers pass its upper bytes on (what the last call left).
typedef u32 FollowResult;
static inline u32 Follow_Result(u32 eax, u8 al) { return (eax & 0xffffff00u) | al; }
#else
typedef bool FollowResult;
static inline bool Follow_Result(u32, u8 al) { return al != 0; }
#endif
static inline bool Pointer_ModeIs(u32 m) { return G<u32>(0x004851f4) == m; }
static inline bool Points_Same(Point p1, Point p2) { return p1.x == p2.x && p1.y == p2.y; }

// 00410a40: follows the system pointer: the position (+90h) on the screen
// (ClientToScreen of the main window, 004AA4A0) goes to +94h/+98h. Over
// another window: one of the game's floating windows (004FD378-004FD388) or,
// with +24h set, anything else gives the pointer up (00411dc0(0, 0, 0) or
// (0, 1, 0), result false). Over the main window it converts to the world
// (00412060); when that moved: in display mode 4 and game mode 2 the toolbox
// (004AA5B8, 00449d00) is told, a drag (+88h, the object under the pointer's id)
// along one axis (0C1Ch/3408h vertical, 0C1Ah/3409h horizontal) holds the
// system pointer on the other (SetCursorPos), the follower moves, and the
// pointer is placed on the object (its method 0Ch; true). Returns false when
// nothing moved. EAX outside AL is what the original leaves there: a caller
// passes it on. The forms it needs: the world position comes back into a
// temporary of an inner block and is copied (`pt = r`), then pt itself is held
// on the dragged axis; written into pt directly, the toolbox call (00449d00)
// counts as rewriting it and its y is read again after that call.
static FollowResult Pointer_Follow(P<u8> self) {
    u32 pos = *P<u32>(self + 0x90);
    s32 px = *P<u16>(self + 0x90);
    s32 py = pos >> 16;
    if (px >= 0 && py >= 0 && px <= G<s32>(0x00485228) && py <= G<s32>(0x0048522c)) {
        u32 under;
        {
            StackBuf pt(8);
            P<s32> p(pt.a);
            u32 v = *P<u32>(self + 0x90);
            u32 lo = v & 0xffff;
            v >>= 16;
            p[1] = v;
            p[0] = lo;
            call_import(ClientToScreen, *P<u32>(G<u32>(0x004aa4a0) + 8), pt.a);
            *P<s32>(self + 0x94) = p[0];
            *P<s32>(self + 0x98) = p[1];
            under = call_import(WindowFromPoint, p[0], p[1]);
        }
        if (under == *P<u32>(G<u32>(0x004aa4a0) + 8) || self[0x24] == 0) {
            u32 v = *P<u32>(self + 0x90);
            Point pt;
            { Point r = call_this<Point>(0x00412060, self, Point(v & 0xffff, v >> 16)); pt = r; }
            if (Points_Same(pt, *P<Point>(self + 0x9c))) return Follow_Result(0, 0);
            if (Pointer_ModeIs(4) && G<u32>(0x00485234) == 2) call_this(0x00449d00, 0x004aa5b8u, pt.x, pt.y);
            if (self[0xe6]) self[0xe4] = 1;
            u32 under_obj = *P<u32>(self + 0x40);
            u32 id = under_obj == 0 ? 0xffffffffu : *P<u32>(under_obj + 4);
            if (id == *P<u32>(self + 0x88) && self[0xe4] == 1) {
                u32 drag = *P<u32>(self + 0x88);
                if (drag == 0xc1c || drag == 0x3408) {
                    *P<s32>(self + 0x98) += *P<s32>(self + 0xa0) - pt.y;
                    call_import(SetCursorPos, *P<u32>(self + 0x94), *P<u32>(self + 0x98));
                    pt.y = *P<s32>(self + 0xa0);
                }
                drag = *P<u32>(self + 0x88);
                if (drag == 0xc1a || drag == 0x3409) {
                    u8* m = self.n();
                    *(s32*)(m + 0x94) += *(s32*)(m + 0x9c) - pt.x;
                    call_import(SetCursorPos, *(u32*)(m + 0x94), *(u32*)(m + 0x98));
                    pt.x = *P<s32>(self + 0x9c);
                }
            }
            s32 x = pt.x, y = pt.y;
            u8* m2 = self.n();
            *(s32*)(m2 + 0x9c) = x;
            *(s32*)(m2 + 0xa0) = y;
            u32 follower = *(u32*)(m2 + 0xe8);
            if (follower != 0 && self[0xec]) {
                u32 h = *P<u16>(*P<u32>(follower + 0x40) + 0x14);
                call_virtual(follower, 0x0c, x - (h >> 1), y - (h >> 2));
            }
            u32 obj = *P<u32>(self + 0x40);
            if (obj == 0) return Follow_Result(0, 0);
            u32 r;
            if (*P<u8>(obj + 8) == 5)
                r = call_virtual(self, 0x0c, *P<s32>(self + 0x9c) - *P<s16>(obj + 0x32), *P<s32>(self + 0xa0) - *P<s16>(obj + 0x34));
            else
                r = call_virtual(self, 0x0c, *P<u32>(self + 0x9c), *P<u32>(self + 0xa0) - *P<u8>(obj + 0x16d));
            return Follow_Result(r, 1);
        }
        u32 w;
        if (((w = G<u32>(0x004fd37c)) != 0 && under == *P<u32>(w + 8)) ||
            ((w = G<u32>(0x004fd380)) != 0 && under == *P<u32>(w + 8)) ||
            ((w = G<u32>(0x004fd384)) != 0 && under == *P<u32>(w + 8)) ||
            ((w = G<u32>(0x004fd388)) != 0 && under == *P<u32>(w + 8)) ||
            ((w = G<u32>(0x004fd378)) != 0 && under == *P<u32>(w + 8))) {
            return Follow_Result(call_this(0x00411dc0, self, 0u, 0u, 0u), 0);
        }
    }
    return Follow_Result(call_this(0x00411dc0, self, 0u, 1u, 0u), 0);
}
DECOMP_THISCALL(0x00410a40, Pointer_Follow);

struct PointerPos {  // the pointer object's fields used to choose its shape
    u8 pad0[0x2c];
    u32 redraw;  // +2Ch: 400h asks for a redraw
    u8 pad3[0x40 - 0x30];
    u32 over;  // +40h: the object under it (its +8: shown)
    u8 pad1[0x88 - 0x44];
    s32 shape;  // +88h: drag id / shape
    u8 pad4[0x90 - 0x8c];
    u32 held;  // +90h: what a drag carries
    u8 pad2[0x9c - 0x94];
    s32 x, y;  // +9Ch, +0A0h: position
    u8 dropped;  // +0A4h: a drag ended here
    u8 pad5[3];
    u32 drop;  // +0A8h: what it dropped
    u8 pad6[0xe4 - 0xac];
    u8 dragging;  // +0E4h
    u8 pad7;
    u8 drag_moved;  // +0E6h
};
// Shifts a world coordinate down to a 16-pixel tile (-1 for negative ones).
inline s32 Tile_Of(s32 v) { return v < 0 ? -1 : v >> 4; }
// The object's entry in the object table (004A9998, 004A99A0 entries), or -1.
inline s32 Object_Index(u32 o) {
    s32 found = -1;
    for (u32 k = 0; k < G<u32>(0x004a99a0); k++) {
        if (G<P<u32>>(0x004a9998)[k] == o) {
            found = (s32)k;
            break;
        }
    }
    return found;
}
inline bool Display_ModeIs(u32 m) { return G<u32>(0x004851f4) == m; }

// 00410d20: the pointer let go (or clicked) at its world position (+9Ch,
// +0A0h). First the objects it had marked (the list at +10Ch: count method
// 2Ch, item 20h, clear 14h, add 34h) that are still in the object table
// (004A9998, 004A99A0 entries) and active (+18h = 1) are unmarked (+2Ch = 0,
// method 4); +2Ch = 0. Then, in display mode 4 with a game mode set
// (00485234): over the toolbox (004AA5B8, 00449d00) a drag of the object under
// the pointer (+88h) ends (+0E4h, +0E6h cleared) and +2Ch = 400h. Elsewhere a
// drag in progress (+0E4h) records the release point (+0A4h = 1, +0A8h);
// in game mode 1 the top object of the tile is marked (+2Ch = 400h, method 4,
// added to the list); in game mode 2 the tiles the dragged object covers (its
// +168h x +169h cells from +16Eh, rows of 3Fh bytes, 7 bytes a cell) are
// collected (and marked when 004FD3DC is set), and +2Ch = 400h when any were.
// Leaves in EAX what the original does at each exit (callers pass it on).
// (The cell is a 16-bit read target, and i, list are declared first, set after under, as the original needs.)
static void Pointer_Release(P<PointerPos> self) {
    u32 row;
    u32 i;
    u32 list;
    u32 under = self->over;
    StackVar<u16> cell;  // the tile's cell from 00455670 (a 16-bit read target)
    i = 0;
    list = (u32)self + 0x10c;
    for (; i < call_virtual(list, 0x2c); i++) {
        u32 o = call_virtual(list, 0x20, i);
        if (o == 0) continue;
        if (Object_Index(o) >= 0 && *P<u8>(o + 0x18) == 1) {
            *P<u32>(o + 0x2c) = 0;
            call_virtual(o, 0x04);
        }
    }
    call_virtual(list, 0x14);
    self->redraw = 0;
    if (!Display_ModeIs(4)) {
        leave_eax(0);
        return;
    }
    if (G<u32>(0x00485234) == 0) {
        leave_eax(0);
        return;
    }
    bool hit = call_this<bool>(0x00449d00, 0x004aa5b8u, self->x, self->y);
    if (hit) {
        if (G<u32>(0x00485234) != 2) {
            leave_eax(hit);
            return;
        }
        u32 now = self->over;
        u32 id = now == 0 ? 0xffffffffu : *P<u32>(now + 4);
        if (id != (u32)self->shape) {
            leave_eax(id);
            return;
        }
        if (self->dragging == 1) {
            self->dragging = 0;
            self->drag_moved = 0;
        }
        self->redraw = 0x400;
        leave_eax(id);
        return;
    }
    u32 eax = hit;
    if (self->dragging == 1) {
        u32 held = self->held;
        self->dropped = 1;
        self->drop = held;
        eax = held;
    }
    if (G<u32>(0x00485234) == 1) {
        u32 obj = call_this(0x00455670, 0x004aad08u, Tile_Of(self->x), Tile_Of(self->y), cell.a);
        eax = obj;
        if (obj != 0 && *P<u8>(obj + 0x18) == 1) {
            eax = (obj & 0xffffff00u) | *P<u8>(obj + 0xc0);
            if (*P<u8>(obj + 0xc0) != 0) {
                *P<u32>(obj + 0x2c) = 0x400;
                call_virtual(obj, 0x04);
                eax = call_virtual(list, 0x34, obj);
            }
        }
    }
    if (G<u32>(0x00485234) != 2) {
        leave_eax(eax);
        return;
    }
    u32 now = self->over;
    u32 id = now == 0 ? 0xffffffffu : *P<u32>(now + 4);
    if (id != (u32)self->shape) {
        leave_eax(id);
        return;
    }
    eax = under;
    for (u32 i = 0; i < *P<u8>(under + 0x168); i++) {
        row = under + 0x16e + i * 0x3f;
        for (u32 j = 0; j < *P<u8>(under + 0x169); j++) {
            if (*P<u8>(row + j * 7) == 0) continue;
            u32 obj = call_this(0x00455620, 0x004aad08u, Tile_Of(self->x) + i, Tile_Of(self->y) + j, 0u);
            if (obj != 0 && *P<u8>(obj + 0x18) == 1) {
                if (G<u8>(0x004fd3dc) == 1) {
                    *P<u32>(obj + 0x2c) = 0x400;
                    call_virtual(obj, 0x04);
                }
                call_virtual(list, 0x34, obj);
            }
        }
        eax = row + 0x3f;
    }
    if (G<u8>(0x004fd3dc) == 1) {
        leave_eax(eax);
        return;
    }
    u32 n = call_virtual(list, 0x2c);
    if (n > 0) {
        self->redraw = 0x400;
        leave_eax(n);
        return;
    }
    leave_eax(0);
}
DECOMP_THISCALL(0x00410d20, Pointer_Release);

// 00411000: pointer click job (flag +A4h): finds the world position of the pointer, refreshes the
// shape, then tries the click targets in turn (004852a0, 004a9ef0, 004aa5b8 hits play sound 5015h;
// otherwise the carried object at +E8h is dropped on 004aad08's item or the pointer is set via 00455d60).
// The x store and the record read go through the plain pointer: VC5 then loads the record between the
// two halves of the point, as the original does.
static void Pointer_ClickJob(P<u8> self) {
    u32 v = *P<u32>(self + 0xa8);
    u32 lo = v & 0xffff;
    v >>= 16;
    PointC q(lo, v);
    Point pt = call_this<Point>(0x00412060, self, q);
    *(u32*)(self.n() + 0xac) = pt.x;
    P<u8> rec = *(u32*)(self.n() + 0x40);
    *P<u32>(self + 0xb0) = pt.y;
    s32 kind;
    if (!rec) kind = -1;
    else kind = *P<s32>(rec + 4);
    if (kind == 0x1402 && *P<s32>(self + 0x28) != *P<s16>(rec + 0x1e)) call_virtual(self, 0x1c, (s32)*P<s16>(rec + 0x1e));
    if (G<u8>(0x00485328) && call_this<bool>(0x00436a10, 0x004852a0u, *P<u32>(self + 0xac), *P<u32>(self + 0xb0))) {
        if (call_this<bool>(0x0042d670, 0x004852a0u, *P<u32>(self + 0xac), *P<u32>(self + 0xb0)))
            call_this(0x004479d0, 0x004855e8u, 0x5015u, *P<u32>(self + 0xac), *P<u32>(self + 0xb0), 4u);
    } else if (G<u8>(0x004a9f78) && call_this<u8>(0x00459d60, 0x004a9ef0u, *P<u32>(self + 0xac), *P<u32>(self + 0xb0))) {
        if (call_this<bool>(0x0045a740, 0x004a9ef0u, *P<u32>(self + 0xac), *P<u32>(self + 0xb0)))
            call_this(0x004479d0, 0x004855e8u, 0x5015u, *P<u32>(self + 0xac), *P<u32>(self + 0xb0), 4u);
    } else if (call_this<bool>(0x00449d00, 0x004aa5b8u, *P<u32>(self + 0xac), *P<u32>(self + 0xb0))) {
        if (call_this<bool>(0x0044a0c0, 0x004aa5b8u, *P<u32>(self + 0xac), *P<u32>(self + 0xb0)))
            call_this(0x004479d0, 0x004855e8u, 0x5015u, *P<u32>(self + 0xac), *P<u32>(self + 0xb0), 4u);
    } else if (*P<u32>(self + 0xe8) == 0 || self[0xec] != 0) {
        if (!call_this<bool>(0x00434c50, 0x00485448u, *P<u32>(self + 0xac), *P<u32>(self + 0xb0)))
            call_this(0x00455d60, 0x004aad08u, *P<u32>(self + 0x9c), *P<u32>(self + 0xa0));
    } else {
        u32 item = call_this(0x004556f0, 0x004aad08u, *P<u32>(self + 0xac), *P<u32>(self + 0xb0));
        if (item != 0) {
            P<u8> c = *P<u32>(self + 0xe8);
            u8 n = c[0x88];
            if (n <= 6) c[0x88] = n + 1;
            call_virtual(*P<u32>(self + 0xe8), 0x44, item);
            call_this(0x00423ab0, 0x004fd220u, 0x386du, 0u, 0x57u, *P<u32>(self + 0xac), *P<u32>(self + 0xb0), 1u);
            *P<u32>(*P<u32>(self + 0xe8) + 0xa0) = 0;
            call_this(0x004113a0, self, 0u);
        }
    }
    self[0xa4] = 0;
}
DECOMP_THISCALL(0x00411000, Pointer_ClickJob);

struct ClickOwnerG {
    u8 pad0[4];
    s32 id;
    u8 pad1[0x1a - 8];
    u16 count;
    u8 pad2[0x52e - 0x1c];
    s16 sel;
};
struct ClickWinG {
    u32 vtbl;
    u8 pad0[0x28 - 4];
    s32 cur;
    u8 pad1[0x40 - 0x2c];
    P<ClickOwnerG> owner;
    u8 pad2[0x88 - 0x44];
    s32 id;
    u8 pad3[0xac - 0x8c];
    u32 notifyA;
    u32 notifyB;
    u8 f_b4;
    u8 pad4[0xb8 - 0xb5];
    u32 pos;
    Point at;  // +0BCh
    u8 pad5[0xec - 0xc4];
    u8 fec;
};

// 00411230: handles a click: finds what lies under the pointer and posts the matching message. The position
// word is split as `lo = x & 0xffff; x >>= 16` (the high word in x's own register, as the original).
static void Click_Handle(P<ClickWinG> self) {
    u32 x = self->pos;
    u32 lo = x & 0xffff;
    x >>= 16;
    PointC q(lo, x);
    Point pt = call_this<Point>(0x00412060, self, q);
    self->at = pt;
    P<ClickOwnerG> o = self->owner;
    if (o == 0) return;
    s32 oid = o->id;
    if (self->id == oid && o->sel == 0) {
        if (self->cur + 1 < (s32)self->owner->count) call_virtual(self, 0x1c, (s32)(s16)((s16)self->cur + 1));
        else call_virtual(self, 0x1c, 0u);
        call_this(0x004479d0, 0x004855e8u, 0x502cu, self->notifyA, self->notifyB, 4u);
    } else if (self->id == oid && o->sel > 0) {
        self->id = self->owner->sel;
        call_this(0x004479d0, 0x004855e8u, 0x502cu, self->notifyA, self->notifyB, 4u);
    } else if (call_this<bool>(0x00434c50, 0x00485448u, self->at.x, self->at.y)) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, self->at.x, self->at.y, 4u);
    } else if (call_this<bool>(0x0044e830, 0x004a98b0u, self->at.x, self->at.y)) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, self->at.x, self->at.y, 4u);
    } else if (call_this<bool>(0x00455d60, 0x004aad08u, self->at.x, self->at.y)) {
        call_this(0x004479d0, 0x004855e8u, 0x5015u, self->at.x, self->at.y, 4u);
    }
    if (self->fec == 0) call_this(0x004113a0, self, 0u);
    self->f_b4 = 0;
}
DECOMP_THISCALL(0x00411230, Click_Handle);

// 004113a0: makes `view` the current view (+0E8h; the old one is released by 00411580): lets it
// prepare (slot 44h), and when its record (+40h) has kind 7 (or 8) removes the view from the global
// pointer list 00485494 (or 004854AC): finds its index (slot 40h), takes it out (slot 1Ch), moves the
// tail down (00466EA0), clears the last slot and counts it. Then (unless +C4h) sets +ECh, posts
// 00423AB0 (386Dh, 0, 'W', the view's x and y at +4Ch and +50h, 1) and, when the record has a
// sound at +174h, starts it (00413180) through the manager 004FD3BC. Returns whether a view was set.
struct ViewRec { u8 pad0[8]; u8 kind; u8 pad1[0x174 - 9]; u32 sound; };
struct ViewObj { u8 pad0[0x40]; P<ViewRec> rec; u8 pad1[0x4c - 0x44]; u32 x; u32 y; };
struct ViewHolder {
    u8 pad0[0xc4];
    u8 flagC4;  // +C4h
    u8 pad1[0xe8 - 0xc5];
    P<ViewObj> cur;  // +E8h
    u8 flagEC;  // +ECh
};
struct ViewList { u32 vtbl; P<u32> items; u32 cap; u32 count; };
static bool ViewHolder_Set(P<ViewHolder> self, P<ViewObj> view) {
    bool set = false;
    if (self->cur != view) {
        call_this(0x00411580, self);
        self->cur = (P<ViewObj>)0u;
    }
    if (view != 0) {
        self->cur = view;
        call_virtual(view, 0x44, 0u);
        P<ViewRec> rec = self->cur->rec;
        u8 kind = rec == 0 ? (u8)0 : rec->kind;
        if (kind == 7) {
            u32 at = 0xffffffffu;
            if (G<struct ViewList>(0x00485494).count > 0u) at = call_virtual(0x00485494u, 0x40, self->cur, 0u, G<struct ViewList>(0x00485494).count - 1);
            if (call_virtual(0x00485494u, 0x1c, at) != 0) {
                if (at < G<struct ViewList>(0x00485494).count - 1) {
                    rt_call(0x00466ea0, (u32)(G<struct ViewList>(0x00485494).items + at), (u32)(G<struct ViewList>(0x00485494).items + (at + 1)),
                            (G<struct ViewList>(0x00485494).count + (at + 1) * 0x3fffffff) * 4);
                }
                G<struct ViewList>(0x00485494).items[G<struct ViewList>(0x00485494).count - 1] = 0;
                G<struct ViewList>(0x00485494).count = G<struct ViewList>(0x00485494).count - 1;
            }
        }
        rec = self->cur->rec;
        kind = rec == 0 ? (u8)0 : rec->kind;
        if (kind == 8) {
            u32 at = 0xffffffffu;
            if (G<struct ViewList>(0x004854ac).count > 0u) at = call_virtual((u32)P<u32>(&G<struct ViewList>(0x004854ac).vtbl), 0x40, self->cur, 0u, G<struct ViewList>(0x004854ac).count - 1);
            if (call_virtual(0x004854acu, 0x1c, at) != 0) {
                if (at < G<struct ViewList>(0x004854ac).count - 1) {
                    rt_call(0x00466ea0, (u32)(G<struct ViewList>(0x004854ac).items + at), (u32)(G<struct ViewList>(0x004854ac).items + (at + 1)),
                            (G<struct ViewList>(0x004854ac).count + (at + 1) * 0x3fffffff) * 4);
                }
                G<struct ViewList>(0x004854ac).items[G<struct ViewList>(0x004854ac).count - 1] = 0;
                G<struct ViewList>(0x004854ac).count = G<struct ViewList>(0x004854ac).count - 1;
            }
        }
        set = true;
        if (self->flagC4 == 0) self->flagEC = 1;
        call_this(0x00423ab0, 0x004fd220u, 0x386du, 0u, 0x57u, view->x, view->y, 1u);
        u32 sound = self->cur->rec->sound;
        if (sound != 0 && G<u32>(0x004fd3bc) != 0) call_this(0x00413180, G<u32>(0x004fd3bc), sound);
    }
    return set;
}
DECOMP_THISCALL(0x004113a0, ViewHolder_Set);

struct PieceLink {
    u8 pad0[8];
    u8 kind;
};
struct PieceObj {
    u32 vtbl;
    u8 pad0[0x18 - 4];
    u8 state;
    u8 pad1[0x40 - 0x19];
    P<PieceLink> link;
    u8 pad2[0x4c - 0x44];
    s32 x, y;  // +4Ch, +50h: map position in pixels
    u8 pad3[0x88 - 0x54];
    u8 level;
};
struct PieceWin {
    u8 pad0[0xe8];
    P<PieceObj> obj;
    u8 f0ec;
};

// 00411580 (written with the sorted insert as `if (sorted) for (pos = 0; pos < count; pos++) {...} else pos = count;`,
// the level changed inside each arm of the cell test): when its object is in state 1: files it in the sorted list of its kind (7 or 8: lists
// 00485494 and 004854AC, found by virtual 40h, else inserted at the sorted position through 30h/48h/44h);
// for kind 7 also moves its level (+88h) up or down by whether the map cell under it (00455620) is set;
// then runs the object's virtual 4. Always ends with +ECh cleared.
static void Piece_File(P<PieceWin> self) {
    P<PieceObj> o = self->obj;
    if (o != 0 && o->state == 1) {
        u8 kind = o->link == 0 ? 0 : o->link->kind;
        if (kind == 7) {
            s32 r = -1;
            if (G<u32>(0x004854a0) > 0u) r = call_virtual(0x00485494u, 0x40, o, 0u, G<u32>(0x004854a0) - 1);
            if (r == -1) {
                P<PieceObj> obj = self->obj;
                u32 pos;
                if (G<u32>(0x004854a8) > 0u) {
                    for (pos = 0; pos < G<u32>(0x004854a0); pos++) {
                        if ((u8)call_virtual(0x00485494u, 0x30, pos) == 0) break;
                        if (call_virtual<s32>(0x00485494u, 0x48, obj, call_virtual(0x00485494u, 0x1c, pos)) <= 0) break;
                    }
                } else {
                    pos = G<u32>(0x004854a0);
                }
                call_virtual(0x00485494u, 0x44, pos, obj);
            }
            s32 y = self->obj->y;
            s32 ty = y < 0 ? -1 : y >> 4;
            s32 x = self->obj->x;
            s32 tx = x < 0 ? -1 : x >> 4;
            if (call_this(0x00455620, 0x004aad08u, tx, ty, 0u) == 0) {
                if (self->obj->level > 0) self->obj->level--;
            } else {
                if (self->obj->level <= 6) self->obj->level++;
            }
        }
        P<PieceLink> l2 = self->obj->link;
        u8 kind2 = l2 == 0 ? 0 : l2->kind;
        if (kind2 == 8) {
            s32 r = -1;
            if (G<u32>(0x004854b8) > 0u) r = call_virtual(0x004854acu, 0x40, self->obj, 0u, G<u32>(0x004854b8) - 1);
            if (r == -1) {
                P<PieceObj> obj = self->obj;
                u32 pos;
                if (G<u32>(0x004854c0) > 0u) {
                    for (pos = 0; pos < G<u32>(0x004854b8); pos++) {
                        if ((u8)call_virtual(0x004854acu, 0x30, pos) == 0) break;
                        if (call_virtual<s32>(0x004854acu, 0x48, obj, call_virtual(0x004854acu, 0x1c, pos)) <= 0) break;
                    }
                } else {
                    pos = G<u32>(0x004854b8);
                }
                call_virtual(0x004854acu, 0x44, pos, obj);
            }
        }
        call_virtual(self->obj, 4);
    }
    self->f0ec = 0;
}
DECOMP_THISCALL(0x00411580, Piece_File);

// 00411760: acts by the pointer mode at 4851F4: 1: nothing; 3: 00411ae0; 4: 004117b0 then 00410d20; otherwise 00411fb0(1400h). Then, when the byte at 18h is not 1, 00411fb0(1400h) again.
static void Pointer_ApplyMode(P<u8> self) {
    switch (G<u32>(0x004851f4)) {
    case 1:
        break;
    case 3:
        call_this(0x00411ae0, self);
        break;
    case 4:
        call_this(0x004117b0, self);
        call_this(0x00410d20, self);
        break;
    default:
        call_this(0x00411fb0, self, 0x1400u);
    }
    if (self[0x18] != 1) call_this(0x00411fb0, self, 0x1400u);
}
DECOMP_THISCALL(0x00411760, Pointer_ApplyMode);

// 00410d20 Pointer_Release: compiled in another source file.

struct PointerPos_pointer {  // the pointer object's fields used to choose its shape
    u8 pad0[0x40];
    u32 over;  // +40h: the object under it (its +8: shown)
    u8 pad1[0x88 - 0x44];
    s32 shape;  // +88h: drag id / shape
    u8 pad2[0x9c - 0x8c];
    s32 x, y;  // +9Ch, +0A0h: position
};
// Picks an edge-scroll pointer for an id of one group: near the left edge
// (x < 16) `left`, the right (x > 004AAD0C - 80) `right`, the top (y <= 16)
// `top`, the bottom (y > 004AAD10 - 64) `bottom`; later tests win.
inline void Pointer_EdgeShape(P<PointerPos_pointer> self, s32 left, s32 right, s32 top, s32 bottom) {
    s32 x = self->x;
    if (x < 0x10 && self->y > 0x10 && self->y < G<s32>(0x004aad10) - 0x50) self->shape = left;
    if (x > G<s32>(0x004aad0c) - 0x50 && self->y > 0x10 && self->y < G<s32>(0x004aad10) - 0x50) self->shape = right;
    s32 y = self->y;
    if (y <= 0x10 && x > 0x10 && x < G<s32>(0x004aad0c) - 0x50) self->shape = top;
    if (y > G<s32>(0x004aad10) - 0x40 && x > 0x10 && x < G<s32>(0x004aad0c) - 0x50) self->shape = bottom;
}
inline u8 Obj_Shown(u32 obj) { return obj == 0 ? (u8)0 : *P<u8>(obj + 8); }  // the object's shown flag (+8), 0 for none

// 004117b0: chooses the pointer's shape (00411fb0 with a shape id) for where
// it is: busy (004AA648 set: 1404h and method 1Ch(2)); over the toolbox
// (004AA5B8: 00449d80, 1404h and method 1Ch(0); 00449ce0 inside it: 1400h once,
// remembered in 004AA664); over the panel 004AA730 when shown (004AA7B8; above
// its bottom - 34h the drag id +88h when positive, else 1404h) or 004AA818
// (004AA8A0): 1400h; in game mode 1: 1402h (no drag id); otherwise the drag id
// over an object (+40h, its +8), turned into the edge-scroll shape near the
// screen's edges (0C26h-0C2Ch, 0C42h-0C48h groups), else 1400h.
static void Pointer_ChooseShape(P<PointerPos_pointer> self) {
    if (G<u8>(0x004aa648) == 1) {
        call_this(0x00411fb0, self, 0x1404u);
        call_virtual(self, 0x1c, 2u);
        return;
    }
    if (call_this<bool>(0x00449d80, 0x004aa5b8u, self->x, self->y)) {
        call_this(0x00411fb0, self, 0x1404u);
        call_virtual(self, 0x1c, 0u);
        G<u8>(0x004aa664) = 0;
        return;
    }
    if (call_this<bool>(0x00449ce0, 0x004aa5b8u, self->x, self->y)) {
        if (G<u8>(0x004aa664) == 0) {
            call_this(0x00411fb0, self, 0x1400u);
            return;
        }
    } else {
        G<u8>(0x004aa664) = 0;
    }
    if (G<u8>(0x004aa7b8) && call_this<bool>(0x00436a10, 0x004aa730u, self->x, self->y)) {
        if (self->y <= G<s32>(0x004aa744) - 0x34) {
            if (G<u8>(0x004aa648) == 0 && self->shape > 0) {
                call_this(0x00411fb0, self, self->shape);
                return;
            }
            call_this(0x00411fb0, self, 0x1404u);
            return;
        }
    } else if (!G<u8>(0x004aa8a0) || !call_this<bool>(0x00436a10, 0x004aa818u, self->x, self->y)) {
        if (G<u32>(0x00485234) == 1) {
            self->shape = -1;
            call_this(0x00411fb0, self, 0x1402u);
            return;
        }
        if (self->shape >= 0 && Obj_Shown(self->over)) {
            if (self->shape == 0xc26 || self->shape == 0xc28 || self->shape == 0xc2a || self->shape == 0xc2c)
                Pointer_EdgeShape(self, 0xc2c, 0xc26, 0xc28, 0xc2a);
            if (self->shape == 0xc46 || self->shape == 0xc48 || self->shape == 0xc42 || self->shape == 0xc44)
                Pointer_EdgeShape(self, 0xc44, 0xc42, 0xc46, 0xc48);
            call_this(0x00411fb0, self, self->shape);
            return;
        }
    }
    call_this(0x00411fb0, self, 0x1400u);
}
DECOMP_THISCALL(0x004117b0, Pointer_ChooseShape);

// 00411ae0: picks the mouse pointer shape for the position the pointer object
// holds (+9Ch, +A0h), through 00411fb0: 1404h and then its method 1Ch(2) when
// +E8h and +ECh are both set or the flags 004AA648 / 004A9F80 are; 1404h and
// method 1Ch(0) inside the toolbox (004AA5B8, rectangle at +168h) or, while
// 004A9F78 is set, inside 004A9FD0; 1400h over the toolbox's buttons
// (00449ce0), the 004A9EF0 panel (while 004A9F78) or 004852A0 (while
// 00485328); 1405h when +E8h is set without +ECh; else 1400h.
static void Pointer_UpdateShape(P<u8> self) {
    if (*P<u32>(self + 0xe8) && self[0xec]) {
        call_this(0x00411fb0, self, 0x1404u);
        call_virtual(self, 0x1c, 2u);
        return;
    }
    if (G<u8>(0x004aa648) || G<u8>(0x004a9f80)) {
        call_this(0x00411fb0, self, 0x1404u);
        call_virtual(self, 0x1c, 2u);
        return;
    }
    if (call_this<bool>(0x00449d80, 0x004aa5b8u, *P<u32>(self + 0x9c), *P<u32>(self + 0xa0)) ||
        (G<u8>(0x004a9f78) && call_this<bool>(0x00436a10, 0x004a9fd0u, *P<u32>(self + 0x9c), *P<u32>(self + 0xa0)))) {
        call_this(0x00411fb0, self, 0x1404u);
        call_virtual(self, 0x1c, 0u);
        return;
    }
    if (call_this<bool>(0x00449ce0, 0x004aa5b8u, *P<u32>(self + 0x9c), *P<u32>(self + 0xa0))) { call_this(0x00411fb0, self, 0x1400u); return; }
    if (G<u8>(0x004a9f78) && call_this<u8>(0x00459d60, 0x004a9ef0u, *P<u32>(self + 0x9c), *P<u32>(self + 0xa0)))
        { call_this(0x00411fb0, self, 0x1400u); return; }
    if (G<u8>(0x00485328) && call_this<bool>(0x00436a10, 0x004852a0u, *P<u32>(self + 0x9c), *P<u32>(self + 0xa0)))
        { call_this(0x00411fb0, self, 0x1400u); return; }
    if (*P<u32>(self + 0xe8) && !self[0xec]) { call_this(0x00411fb0, self, 0x1405u); return; }
    call_this(0x00411fb0, self, 0x1400u);
}
DECOMP_THISCALL(0x00411ae0, Pointer_UpdateShape);

// 00411c50: draws the mouse pointer object when shown (+24h) and not hidden
// (+8Dh): first what it carries (+E8h, method 2Ch, when +ECh is set), then
// itself through 00405e60 and 00405fd0, each with the rectangle and `extra`
// (the byte transparency flag).
// No caller reads the result.
static void Pointer_Draw(P<u8> self, Rect r, u8 extra) {
    if (!self[0x24]) return;
    if (self[0x8d]) return;
    u32 carried = *P<u32>(self + 0xe8);
    if (carried && self[0xec]) call_virtual(carried, 0x2c, r, (u8)extra, 0u);
    call_this(0x00405e60, self, r, (u8)extra, *P<u32>(self + 0x2c));
    call_this(0x00405fd0, self, r, (u8)extra, *P<u32>(self + 0x2c));
}
DECOMP_THISCALL(0x00411c50, Pointer_Draw);

// 00411d10: when the object is active (byte +24h): tells the helper at +0E8h (when it has
// one and +0ECh is set) to redraw its rectangle (virtual 2Ch), then redraws its own rectangle
// at +8 through 00405e60 and 00405fd0 with the flag at +2Ch.
static void Obj_Redraw(P<u8> self) {
    if (*P<u8>(self + 0x24) != 0) {
        u32 helper = *P<u32>(self + 0xe8);
        if (helper != 0 && *P<u8>(self + 0xec) != 0) {
            call_virtual(helper, 0x2c, *P<Rect>(helper + 8), 1u, 0u);
        }
        call_this(0x00405e60, self, *P<Rect>(self + 8), 1u, *P<u32>(self + 0x2c));
        call_this(0x00405fd0, self, *P<Rect>(self + 8), 1u, *P<u32>(self + 0x2c));
    }
}
DECOMP_THISCALL(0x00411d10, Obj_Redraw);

struct CursorObj {
    u8 pad0[8];
    Rect area;
    u8 pad1[0x24 - 0x18];
    u8 captured;
    u8 pad2[0x8d - 0x25];
    u8 busy;
    u8 pending;
    u8 pad3[0x90 - 0x8f];
    u32 pos;
    u8 pad4[0x108 - 0x94];
    u32 busyCursor;
};

// 00411dc0: switches pointer capture on or off (param1), optionally with the busy animation cursor (param3);
// off restores the arrow and, when param2 is set, the pointer; on hides or shows it and starts tracking.
static void Cursor_Capture(P<CursorObj> self, u8 on, u8 show, u8 busy) {
    StackBuf name(0x104);
    StackBuf pt(8);
    if ((self->captured != on || self->busy != busy) && G<u32>(0x004a9918) != 1) {
        self->captured = on;
        call_this(0x00455840, 0x004aad08u, *P<Rect>((u32)self + 8));
        if (on != 0) {
            if (busy == 0) {
                s32 n = call_import(0x004772c8, 0u);
                while (n >= 0) n = call_import(0x004772c8, 0u);
                self->busy = 0;
            } else {
                if (self->busy == 0) {
                    if (self->busyCursor == 0) {
                        call_import(0x00477370, name.a, 0x0047e3f0u, 0x004a99c8u, 0x0047e400u);
                        self->busyCursor = call_import(0x004772cc, name.a);
                    }
                    self->busy = 1;
                }
                s32 n = call_import(0x004772c8, 1u);
                while (n < 0) n = call_import(0x004772c8, 1u);
                call_import(0x004772fc, self->busyCursor);
            }
            call_import(0x004772d0, *P<u32>(G<u32>(0x004aa4a0) + 8));
            if (call_import(0x004772d4, pt.a) != 0) {
                self->pending = 1;
                call_import(0x004772d8, *P<u32>(G<u32>(0x004aa4a0) + 8), pt.a);
                self->pos = (u16)*P<u32>(pt.a) | ((u32)(u16)*P<u32>(pt.a + 4) << 16);
                if ((u8)call_this(0x00410a40, self) != 0) {
                    call_this(0x00410d20, self);
                    self->pending = 0;
                }
            }
        } else {
            G<u8>(0x004855ae) = 0;
            call_import(0x004772dc);
            if (self->busy != 0) {
                call_import(0x004772fc, call_import(0x004772e0, 0u, 0x7f00u));
                self->busy = 0;
            }
            if (show != 0) {
                s32 n = call_import(0x004772c8, 1u);
                while (n < 0) n = call_import(0x004772c8, 1u);
            }
        }
    }
}
DECOMP_THISCALL(0x00411dc0, Cursor_Capture);

// 00411fb0: switches the object to the kind `id` (the kind's id is at +4 of the one at +40h,
// -1 without): looks it up in the table 004855E8 (00446ea0), calls virtual 18h with the
// id and its value at +1Ch; when active (+18h), repositions: a kind with type 5 moves by its
// offset (+32h, +34h), others record the id at +88h and move by the byte at +16Dh.
static void Obj_SwitchKind(P<u8> self, s32 id) {
    P<u8> cur = *P<u32>(self + 0x40);
    s32 curId;
    if (cur == 0) curId = -1;
    else curId = *P<s32>(cur + 4);
    if (curId != id) {
        P<u8> entry = call_this(0x00446ea0, 0x004855e8u, id);
        if (entry != 0) {
            call_virtual(self, 0x18, id, (s32)*P<s16>(entry + 0x1c), 0u);
            if (*P<u8>(self + 0x18) != 0) {
                P<u8> kind = *P<u32>(self + 0x40);
                if (*P<u8>(kind + 8) == 5) {
                    call_this(0x00405c00, self, *P<s32>(self + 0x9c) - (s32)*P<s16>(kind + 0x32),
                              *P<s32>(self + 0xa0) - (s32)*P<s16>(kind + 0x34));
                    return;
                }
                s32 kid;
                if (kind == 0) kid = -1;
                else kid = *P<s32>(kind + 4);
                *P<s32>(self + 0x88) = kid;
                call_this(0x00405c00, self, *P<s32>(self + 0x9c), *P<s32>(self + 0xa0) - (u32)*P<u8>(kind + 0x16d));
            }
        }
    }
}
DECOMP_THISCALL(0x00411fb0, Obj_SwitchKind);

// 00412060: the world position (into `out`) for the pointer at (x, y) on the
// screen: moved by the view's scroll (004AAD24/28) and kept inside the world
// (004AAD46/48 tiles, 16-bit). With an object under it (+40h, not of kind 5)
// it is also kept where the object fits (screen width 004AAD0C minus its
// width, height 004AAD10 minus its +169h rows; at least +16Dh from the top),
// and, outside the toolbox (00449d00), snapped to the 16-pixel tile grid.
static Point Pointer_ToWorld(P<u8> self, PointC at) {
    s32 wx = at.x + G<s32>(0x004aad24);
    s32 wy = at.y + G<s32>(0x004aad28);
    if (wx < 0) wx = 0;
    if (wx >= (G<s16>(0x004aad46) + 1) * 16) wx = G<s16>(0x004aad46) * 16 + 15;
    if (wy < 0) wy = 0;
    if (wy >= (G<s16>(0x004aad48) + 1) * 16) wy = G<s16>(0x004aad48) * 16 + 15;
    u32 obj = *P<u32>(self + 0x40);
    if (obj != 0 && *P<u8>(obj + 8) != 5) {
        if (wx > G<s32>(0x004aad0c) - *P<u16>(obj + 0x14)) wx = G<s32>(0x004aad0c) - *P<u16>(obj + 0x14);
        if (wy < (s32)*P<u8>(obj + 0x16d)) wy = *P<u8>(obj + 0x16d);
        if (wy > G<s32>(0x004aad10) - *P<u8>(obj + 0x169) * 16) wy = G<s32>(0x004aad10) - *P<u8>(obj + 0x169) * 16;
        if (!call_this<bool>(0x00449d00, 0x004aa5b8u, wx, wy)) {
            wx -= wx % 16;
            wy -= wy % 16;
        }
    }
    Point r;
    r.x = wx;
    r.y = wy;
    return r;
}
DECOMP_THISCALL(0x00412060, Pointer_ToWorld);

struct RecName11 { char c[11]; };
struct RecBlock20 { u32 d[5]; };
struct RecBase {  // vtable 00477820
    u32 vt; u32 f4; Rect r8; u8 b18; u32 f1c; u32 f20;
};
struct RecMid : RecBase {  // vtable 00477488
    u8 b24; u32 f28; u32 f2c; Rect r30;
    u32 f40, f44, f48, f4c, f50, f54, f58, f5c, f60, f64, f68, f6c;
    u8 b70; u32 f74; u32 f78; RecName11 n7c;
};
struct RecFull : RecMid {  // vtable 004777D0, 10Ch bytes
    u32 f88; u8 b8c, b8d, b8e; RecBlock20 k90; RecBlock20 ka4; u32 fb8; u32 fbc; u8 bc0;
    Rect rc4; Rect rd4; u32 fe4; Rect re8; Rect rf8; u32 f108;
};
// 00412140: makes a copy of the 10Ch-byte record `s` (the copy constructor of a three-level
// class, each level's vtable stored after its members) and hands it to slot 28h of this with
// `id` (0 when the allocation fails).
// DECOMP_PLAIN
// DECOMP_TEMPLATE_MEMBER ?AddCopy@?$PtrArrayT@UM_004580a0@@$09@@UAEXIPAX@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void Record_Clone(P<u8> self, u32 id, P<RecFull> s) {
    P<RecFull> r;
    P<RecFull> o = rt_call(0x00465ce0, 0x10cu);
    if (o != 0) {
        o->f4 = s->f4; o->r8 = s->r8; o->b18 = s->b18; o->f1c = s->f1c; o->f20 = s->f20;
        o->vt = 0x00477820;
        o->b24 = s->b24; o->f28 = s->f28; o->f2c = s->f2c; o->r30 = s->r30;
        o->f40 = s->f40; o->f44 = s->f44; o->f48 = s->f48; o->f4c = s->f4c; o->f50 = s->f50; o->f54 = s->f54;
        o->f58 = s->f58; o->f5c = s->f5c; o->f60 = s->f60; o->f64 = s->f64; o->f68 = s->f68; o->f6c = s->f6c;
        o->b70 = s->b70; o->f74 = s->f74; o->f78 = s->f78; o->n7c = s->n7c;
        o->vt = 0x00477488;
        o->f88 = s->f88; o->b8c = s->b8c; o->b8d = s->b8d; o->b8e = s->b8e; o->k90 = s->k90; o->ka4 = s->ka4;
        o->fb8 = s->fb8; o->fbc = s->fbc; o->bc0 = s->bc0; o->rc4 = s->rc4; o->rd4 = s->rd4; o->fe4 = s->fe4;
        o->re8 = s->re8; o->rf8 = s->rf8; o->f108 = s->f108;
        o->vt = 0x004777d0;
        r = o;
    } else {
        r = 0;
    }
    call_virtual(self, 0x28, id, r);
}
DECOMP_THISCALL(0x00412140, Record_Clone);

// __ftol (00466d30): x87 value to integer, rounding toward zero.
static u32 s1_ftol(double v) { return (u32)(s64)v; }

// 004123a0: stores `value` in slot `index` of the pointer array at +4 (capacity at +8),
// after growing it through virtual 0 (by 1 - index * the factor at 00477838) when the
// index is past the capacity; the object already in that slot is deleted first. Returns the stored value.
struct PtrArray {
    u32 vtbl;
    P<u32> items;
    u32 capacity;
    u32 count;
};
// DECOMP_TEMPLATE_MEMBER ?Set@?$PtrArrayT@UM_004580a0@@$09@@UAEIII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 Array_SetSlot(P<PtrArray> self, u32 index, u32 value) {
    if (index >= self->capacity) {
        call_virtual(self, 0, 1 - s1_ftol((double)(u64)index * G<double>(0x00477838)));
    }
    u32 old = self->items[index];
    if (old != 0) {
        call_virtual(old, 0, 1u);
        self->items[index] = 0;
    }
    self->items[index] = value;
    return self->items[index];
}
DECOMP_THISCALL(0x004123a0, Array_SetSlot);

struct SmallBuffer {
    u32 vtable;  // 0
    u32 block;  // 4
    u32 size;  // 8
    u32 used;  // C
};
// 00412410: clears a small buffer object: vtable 00477798, frees the block at 4.
// DECOMP_TEMPLATE_MEMBER ??1?$PtrListT@UM_004580a0@@$09@@UAE@XZ: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static void Buffer_Reset(P<SmallBuffer> self) {
    u32 block = self->block;
    self->used = 0;
    self->vtable = 0x00477798;
    self->size = 0;
    if (block != 0) rt_call(0x00465cd0, block);
    self->block = 0;
}
DECOMP_THISCALL(0x00412410, Buffer_Reset);


struct ValueArray {  // a growable array: items +4, capacity +8, count +0Ch
    u32 vtbl;
    P<u32> items;
    u32 capacity;
    u32 count;
};
static inline u32 g1_ftol(double v) { return (u32)(s64)v; }

// 00412440: appends `value` to the array: grows it through virtual 0 (by 1 - count * the factor
// at 00477838) when full, stores it through virtual 28h at the old count; returns that index, or -1
// (count restored) when the store fails.
// DECOMP_TEMPLATE_MEMBER ?Append@?$PtrListT@UM_004580a0@@$09@@UAEHI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static s32 Array_Append(P<ValueArray> self, u32 value) {
    ValueArray* a = self.n();
    if (a->count >= a->capacity) {
        call_virtual(a, 0, 1 - g1_ftol((double)(u64)a->count * G<double>(0x00477838)));
    }
    a->count++;
    if (call_virtual(a, 0x28, a->count - 1, value) != 0) return a->count - 1;
    a->count = a->count - 1;
    return -1;
}
DECOMP_THISCALL(0x00412440, Array_Append);

// DECOMP_SYMBOLS 4: STAND-IN, register choices of 004124b0 with the classes named (the names and functions before it set them)
// 004124b0: as 004123a0, but gives up (returns 0) when the index is past the count at +0Ch.
// DECOMP_TEMPLATE_MEMBER ?Set@?$PtrListT@UM_004580a0@@$09@@UAEIII@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 Array_SetSlotChecked(P<PtrArray> self, u32 index, u32 value) {
    if (index > self->count) return 0;
    if (index >= self->capacity) {
        call_virtual(self, 0, 1 - s1_ftol((double)(u64)index * G<double>(0x00477838)));
    }
    u32 old = self->items[index];
    if (old != 0) {
        call_virtual(old, 0, 1u);
        self->items[index] = 0;
    }
    self->items[index] = value;
    return *P<u32>(index * 4 + self->items.a);
}
DECOMP_THISCALL(0x004124b0, Array_SetSlotChecked);

// 00412540: index of the pointer in the list (items at +04, count at +0Ch), or -1.
// DECOMP_TEMPLATE_MEMBER ?IndexOf@?$PtrListT@UM_004580a0@@$09@@UAEHI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static s32 PtrList_IndexOf(P<u8> self, u32 item) {
    s32 found = -1;
    if (item == 0) return -1;
    u32 n = *P<u32>(self + 0xc);
    for (u32 i = 0; i < n; i++) {
        if (P<u32>(*P<u32>(self + 4))[i] == item) {
            found = i;
            break;
        }
    }
    return found;
}
DECOMP_THISCALL(0x00412540, PtrList_IndexOf);

// 00412580: destructor step with deleting flag: sets the vtable, clears the count (+08),
// frees the buffer at +04 and clears it.
// DECOMP_TEMPLATE_MEMBER ??_G?$PtrArrayT@UM_004580a0@@$09@@UAEPAXI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 Buffer_Delete(P<u8> self, u32 flags) {
    u32 buf = *P<u32>(self + 4);
    *P<u32>(self) = 0x00477798;
    *P<u32>(self + 8) = 0;
    if (buf) rt_call(0x00465cd0, buf);
    *P<u32>(self + 4) = 0;
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00412580, Buffer_Delete);

// 004125c0: scalar deleting destructor: runs 00412410, frees when bit 0 of flags is set.
// DECOMP_TEMPLATE_MEMBER ??_G?$PtrListT@UM_004580a0@@$09@@UAEPAXI@Z: VC5 makes this function as the container template instance's member (the template in this file); this text is for compilers that don't make it themselves
static u32 Obj412410_Delete(P<u8> self, u32 flags) {
    call_this(0x00412410, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004125c0, Obj412410_Delete);

// 004125e0: scalar deleting destructor around 00458270.
// DECOMP_COMPILER_MADE M_004580a0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static u32 Obj458270_Delete(P<u8> self, u32 flags) {
    call_this(0x00458270, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004125e0, Obj458270_Delete);

// 00412600: scalar deleting destructor around 00436a00.
// DECOMP_COMPILER_MADE M_004369d0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static u32 Obj436a00_Delete(P<u8> self, u32 flags) {
    call_this(0x00436a00, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00412600, Obj436a00_Delete);
