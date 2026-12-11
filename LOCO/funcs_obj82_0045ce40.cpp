// obj82_0045ce40: object 82 of the game code, functions 0045ce40..0045eab0; where it starts: stand-in (config/files.tsv)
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

// ---- 0045ce40: a local pointer list built and destroyed inline (LocalObject with functions of the file) ----

// A pointer buffer (vtable 00477798): data +4, capacity +8; built with room for n (00435d10),
// destroyed by clearing the capacity and freeing the data.
static P<u8> PtrBuf477798_Construct(P<u8> self, u32 n) {
    *P<u32>(self) = 0x00477798;
    *P<u32>(self + 8) = 0;
    *P<u32>(self + 4) = 0;
    call_this(0x00435d10, self, n);
    return self;
}
static void PtrBuf477798_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477798;
    u32 data = *P<u32>(self + 4);
    *P<u32>(self + 8) = 0;
    if (data != 0) rt_call(0x00465cd0, data);
    *P<u32>(self + 4) = 0;
}
// The list on it (vtable 00477758): its count at +0Ch.
// DECOMP_TEMPLATE_CLASS PtrListT<M_004580a0> 0x10: for VC5 the list is the class template instance (block above)
static P<u8> PtrList477758_Construct(P<u8> self, u32 n) {
    base_ctor(PtrBuf477798_Construct, self, n);
    *P<u32>(self) = 0x00477758;
    *P<u32>(self + 0xc) = 0;
    return self;
}
// DECOMP_TEMPLATE_CLASS PtrListT<M_004580a0> 0x10: for VC5 the list is the class template instance (block above)
static void PtrList477758_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477758;
    *P<u32>(self + 0xc) = 0;
    base_dtor(PtrBuf477798_Destroy, self);
}

struct TrackNode {
    u32 index;
    u32 piece;
    u32 links[4];       // +8: TrackLink, one per side
    u32 next[4];        // +18h: the neighbor's node
    u32 x28;
};
struct TrackLink {
    u32 node;
    u32 x4;
    u32 from;
    u32 to;
};
struct TrackPiece {
    u8 pad0[0xc4];
    u32 neighbors[4];   // +C4h: the placed piece on each side
    u32 sides[4];       // +D4h
    s32 number;         // +E4h: its node
    u8 padE8[0x108 - 0xe8];
    s32 number2;        // +108h: its node in the other layout (0045d1c0)
};
struct TrackGraph {
    u32 count;
    u32 matrix;         // +4: count * (count - 1) / 2 bytes
    u32 nodes;          // +8: TrackNode pointers
    s16 kind;           // +Ch
};

// The side opposite to side d (0-3); an error message for any other.
static inline u8 Side_Opposite(s32 d) {
    switch (d) {
    case 0: return 2;
    case 1: return 3;
    case 2: return 0;
    case 3: return 1;
    }
    call_import(0x00477090, 0x00481198u);
    return 0xff;
}

// 0045ce40: the neighbor loop is `for (u8 k = 0; k < 4; k++)` with indexed fields (VC5 strength-
// reduces it to the original's two pointers and count of 4); the list count is refreshed in the
// grow arm and stored as `count = ++used`; the node offset `j * 4` is a local (base/index order).
// nodes of its four neighbors (+C4h) by 10h-byte links shared by both sides; then a fresh
// count x (count - 1) / 2 matrix filled with 80h.
static void TrackGraph_Rebuild(P<TrackGraph> self) {
    LocalObject list(0x10, PtrList477758_Construct, PtrList477758_Destroy, 10u);
    call_this(0x0045d8c0, self);
    u32 i;
    for (i = 0; i < G<u32>(0x004a99a0); i++) {
        u32 piece = call_virtual(0x004a9994u, 0x20, i);
        *P<s32>(piece + 0xe4) = -1;
        if (call_this<u8>(0x004573e0, 0x004aad08u, piece, (s16)self.p->kind)) {
            u32 used = *P<u32>(list.a + 0xc);
            if (used >= *P<u32>(list.a + 8)) {
                call_virtual(list.a, 0, 1 - (s32)(s64)((double)(u64)used * G<double>(0x004785a0)));
                used = *P<u32>(list.a + 0xc);
            }
            *P<u32>(list.a + 0xc) = ++used;
            u32 ok = call_virtual(list.a, 0x28, used - 1, piece);
            if (ok == 0) *P<u32>(list.a + 0xc) -= 1;
        }
    }
    u32 count = *P<u32>(list.a + 0xc);
    self.p->count = count;
    if (count > 0) {
        u32 nodes = rt_call(0x004673c0, count * 4);
        self.p->nodes = nodes;
        mem_set(nodes, 0, self.p->count * 4);
    }
    for (i = 0; i < self.p->count; i++) {
        *P<u32>(self.p->nodes + i * 4) = rt_call(0x00465ce0, 0x2cu);
        mem_set(*P<u32>(self.p->nodes + i * 4), 0, 0x2c);
        *P<u32>(*P<u32>(self.p->nodes + i * 4)) = i;
        *P<u32>(call_virtual(list.a, 0x20, i) + 0xe4) = i;
    }
    for (i = 0; i < G<u32>(0x004a99a0); i++)
        call_this(0x00457830, 0x004aad08u, call_virtual(0x004a9994u, 0x20, i));
    for (u32 n = 0; n < self.p->count; n++) {
        P<TrackPiece> piece = call_virtual(list.a, 0x20, n);
        P<TrackNode> node = *P<u32>(self.p->nodes + n * 4);
        node.p->piece = piece;
        for (u8 k = 0; k < 4; k++) {
            if (*P<u32>(piece.a + 0xc4 + k * 4) == 0) {
                *P<u32>(node.a + 0x18 + k * 4) = 0;
                *P<u32>(node.a + 8 + k * 4) = 0;
            } else {
                u32 j = P<TrackPiece>(*P<u32>(piece.a + 0xc4 + k * 4)).p->number;
                if (j < self.p->count) {
                    u32 off = j * 4;
                    *P<u32>(node.a + 0x18 + k * 4) = *P<u32>(self.p->nodes + off);
                    if (*P<u32>(node.a + 8 + k * 4) == 0) {
                        *P<u32>(node.a + 8 + k * 4) = rt_call(0x00465ce0, 0x10u);
                        P<TrackLink>(*P<u32>(node.a + 8 + k * 4))->x4 = 0;
                        P<TrackLink>(*P<u32>(node.a + 8 + k * 4))->node = *P<u32>(piece.a + 0xd4 + k * 4);
                        P<TrackLink>(*P<u32>(node.a + 8 + k * 4))->from = n;
                        P<TrackLink>(*P<u32>(node.a + 8 + k * 4))->to = j;
                        u8 side = Side_Opposite(k);
                        P<TrackNode>(*P<u32>(self.p->nodes + off))->links[side] = *P<u32>(node.a + 8 + k * 4);
                    }
                }
            }
        }
    }
    while (*P<u32>(list.a + 0xc) != 0) call_virtual(list.a, 0xc, *P<u32>(list.a + 0xc) - 1);
    if (self.p->matrix != 0) {
        rt_call(0x00466c70, self.p->matrix);
        self.p->matrix = 0;
    }
    u32 c = self.p->count;
    if (c > 0) {
        u32 bytes = (c - 1) * c >> 1;
        self.p->matrix = rt_call(0x004673c0, bytes);
        mem_set(self.p->matrix, 0x80, bytes);
    }
}
DECOMP_THISCALL(0x0045ce40, TrackGraph_Rebuild);

// 0045d1c0: the twin of 0045ce40 for the other piece list layout: neighbors at the piece's +E8h,
// its node number at +108h, accepted by 004576b0; for graph kind 7 the node number is stored at
// +E4h instead. Same forms as 0045ce40.
static void TrackGraph2_Rebuild(P<TrackGraph> self) {
    LocalObject list(0x10, PtrList477758_Construct, PtrList477758_Destroy, 10u);
    call_this(0x0045d8c0, self);
    u32 i;
    for (i = 0; i < G<u32>(0x004a99a0); i++) {
        u32 piece = call_virtual(0x004a9994u, 0x20, i);
        *P<s32>(piece + 0x108) = -1;
        if (call_this<u8>(0x004576b0, 0x004aad08u, piece, (s16)self.p->kind)) {
            u32 used = *P<u32>(list.a + 0xc);
            if (used >= *P<u32>(list.a + 8)) {
                call_virtual(list.a, 0, 1 - (s32)(s64)((double)(u64)used * G<double>(0x004785a0)));
                used = *P<u32>(list.a + 0xc);
            }
            *P<u32>(list.a + 0xc) = ++used;
            u32 ok = call_virtual(list.a, 0x28, used - 1, piece);
            if (ok == 0) *P<u32>(list.a + 0xc) -= 1;
        }
    }
    u32 count = *P<u32>(list.a + 0xc);
    self.p->count = count;
    if (count > 0) {
        u32 nodes = rt_call(0x004673c0, count * 4);
        self.p->nodes = nodes;
        mem_set(nodes, 0, self.p->count * 4);
    }
    for (i = 0; i < self.p->count; i++) {
        *P<u32>(self.p->nodes + i * 4) = rt_call(0x00465ce0, 0x2cu);
        mem_set(*P<u32>(self.p->nodes + i * 4), 0, 0x2c);
        *P<u32>(*P<u32>(self.p->nodes + i * 4)) = i;
        if (self.p->kind == 7) P<TrackPiece>(call_virtual(list.a, 0x20, i)).p->number = i;
        else P<TrackPiece>(call_virtual(list.a, 0x20, i)).p->number2 = i;
    }
    for (i = 0; i < G<u32>(0x004a99a0); i++)
        call_this(0x00457900, 0x004aad08u, call_virtual(0x004a9994u, 0x20, i));
    for (u32 n = 0; n < self.p->count; n++) {
        P<TrackPiece> piece = call_virtual(list.a, 0x20, n);
        P<TrackNode> node = *P<u32>(self.p->nodes + n * 4);
        node.p->piece = piece;
        for (u8 k = 0; k < 4; k++) {
            if (*P<u32>(piece.a + 0xe8 + k * 4) == 0) {
                *P<u32>(node.a + 0x18 + k * 4) = 0;
                *P<u32>(node.a + 8 + k * 4) = 0;
            } else {
                u32 j = *P<u32>(*P<u32>(piece.a + 0xe8 + k * 4) + 0x108);
                if (j < self.p->count) {
                    u32 off = j * 4;
                    *P<u32>(node.a + 0x18 + k * 4) = *P<u32>(self.p->nodes + off);
                    if (*P<u32>(node.a + 8 + k * 4) == 0) {
                        *P<u32>(node.a + 8 + k * 4) = rt_call(0x00465ce0, 0x10u);
                        P<TrackLink>(*P<u32>(node.a + 8 + k * 4))->x4 = 0;
                        P<TrackLink>(*P<u32>(node.a + 8 + k * 4))->node = *P<u32>(piece.a + 0xf8 + k * 4);
                        P<TrackLink>(*P<u32>(node.a + 8 + k * 4))->from = n;
                        P<TrackLink>(*P<u32>(node.a + 8 + k * 4))->to = j;
                        u8 side = Side_Opposite(k);
                        P<TrackNode>(*P<u32>(self.p->nodes + off))->links[side] = *P<u32>(node.a + 8 + k * 4);
                    }
                }
            }
        }
    }
    while (*P<u32>(list.a + 0xc) != 0) call_virtual(list.a, 0xc, *P<u32>(list.a + 0xc) - 1);
    if (self.p->matrix != 0) {
        rt_call(0x00466c70, self.p->matrix);
        self.p->matrix = 0;
    }
    u32 c = self.p->count;
    if (c > 0) {
        u32 bytes = (c - 1) * c >> 1;
        self.p->matrix = rt_call(0x004673c0, bytes);
        mem_set(self.p->matrix, 0x80, bytes);
    }
}
DECOMP_THISCALL(0x0045d1c0, TrackGraph2_Rebuild);

struct WorkTable {  // a table object with work arrays (count at +0)
    u32 count;
    u8 pad4[0xc];
    u32 bytes;        // +10h: count bytes
    u8 pad14[0xc];
    u32 words20;      // +20h: count dwords each
    u32 words24;
    u32 words28;
};

// 0045d560: sets up and tears down the work arrays of the table object: allocates +10h (count
// bytes) and +20h/+24h/+28h (count dwords), runs 0045d5f0 for each index, then frees them.
static void Table_Rebuild(P<WorkTable> self) {
    WorkTable* t = self.n();
    t->bytes = rt_call(0x004673c0, t->count);
    t->words20 = rt_call(0x004673c0, t->count << 2);
    t->words24 = rt_call(0x004673c0, t->count << 2);
    t->words28 = rt_call(0x004673c0, t->count << 2);
    for (u32 i = 0; i < t->count; i++) call_this(0x0045d5f0, self, i);
    rt_call(0x00466c70, t->words20);
    rt_call(0x00466c70, t->words24);
    rt_call(0x00466c70, t->words28);
    rt_call(0x00466c70, t->bytes);
}
DECOMP_THISCALL(0x0045d560, Table_Rebuild);

// 0045d5f0: resets the table of `count` slots (+0): each id at +20h is -1, the words at +24h and
// +28h and the bytes at +10h are cleared; builds the tree for `arg` (0045D6C0), lets each slot
// settle on it (0045DBC0), then frees the tree node's four children at +18h (0045D810) and the node.
struct Table {
    u32 count;  // +0
    u8 pad0[0x10 - 4];
    u32 flags;  // +10h
    u8 pad1[0x20 - 0x14];
    P<u32> ids;  // +20h
    u32 words1;  // +24h
    u32 words2;  // +28h
};
struct TreeNode { u8 pad[0x18]; u32 kids[4]; };
static void Table_Rebuild_c7(P<Table> self, u32 arg) {
    u32 i = 0;
    if (self->count > 0u) {
        do {
            self->ids[i] = 0xffffffffu;
            i++;
        } while (i < self->count);
    }
    mem_set(self->words1, 0, self->count * 4);
    mem_set(self->words2, 0, self->count * 4);
    mem_set(self->flags, 0, self->count);
    P<TreeNode> node = call_this(0x0045d6c0, self, arg, 0u, 0u, 0u);
    i = 0;
    if (self->count > 0u) {
        do {
            call_this(0x0045dbc0, self, node, arg, i);
            i++;
        } while (i < self->count);
    }
    if (node != 0) {
        u32* kid = &node->kids[0];
        s32 n = 4;
        do {
            if (*kid != 0) call_this(0x0045d810, self, *kid);
            kid++;
            n--;
        } while (n != 0);
        rt_call(0x00465cd0, node);
    }
}
DECOMP_THISCALL(0x0045d5f0, Table_Rebuild_c7);

// DECOMP_SYMBOLS 236: STAND-IN, register choices of 0045d6c0 with the library functions named (the names and functions before it set them)
struct PathNet {
    u32 count;      // 00
    u32 pad4;
    u32 recs;       // 08: array of 2Ch-byte records, one per node
    u32 padc;
    u32 seen;       // 10: byte flag per node
    u32 pad14[3];
    u32 best;       // 20: best cost per node
    u32 result;     // 24: result record per node
    u32 parent;     // 28
};
struct PathLink { u32 cost; u32 mark; u32 a; u32 b; };
struct PathRec { u32 d0, d1; P<PathLink> link[4]; u32 sub[4]; u32 d10; };

// 0045d6c0: walk of the node graph (only while the game state is 3): marks node `node` seen and, when
// `cost` beats its best so far, copies the node's 2Ch-byte record, stores it as the node's result (freeing
// the old one with 0045d850) and parent, then recurses along the four links of the copy, temporarily
// clearing each link's mark (+4) around the recursion. Returns the copy, or 0.
static inline bool GameStateIs3() { return G<s32>(0x004851f4) == 3; }
// DECOMP_SYMBOLS 67: STAND-IN, register choices of 0045d6c0 in this file (52-82 match)
static u32 PathNet_Walk(P<PathNet> self, u32 node, s32 depth, u32 cost, u32 from) {
    if (GameStateIs3() && node <= self->count) {
        *P<u8>(self->seen + node) = 1;
        if (cost < *P<u32>(self->best + node * 4)) {
            *P<u32>(self->best + node * 4) = cost;
            P<PathRec> rec = rt_call(0x00465ce0, 0x2cu);
            *rec = *P<PathRec>(*P<u32>(self->recs + node * 4));
            u32 old = *P<u32>(self->result + node * 4);
            if (old != 0) call_this(0x0045d850, self, old);
            *P<u32>(self->result + node * 4) = rec;
            *P<u32>(self->parent + node * 4) = from;
            u32 saved[4];
            s32 i;
            P<u32> lq((u32)rec + 8);
            for (i = 0; i < 4; i++, lq += 1) {
                if (*lq != 0) {
                    u32 m = P<PathLink>(*lq)->mark;
                    saved[i] = m;
                    if (m != 0) lq[4] = 0;
                }
            }
            P<P<PathLink> > lp = rec->link;
            for (from = 4; from != 0; from--) {
                if (lp[4] != 0) {
                    (*lp)->mark = 1;
                    P<PathLink> link = *lp;
                    u32 next = link->a == node ? link->b : link->a;
                    lp[4] = call_this(0x0045d6c0, self, next, depth + 1, cost + link->cost, rec);
                }
                lp += 1;
            }
            for (i = 0; i < 4; i++) {
                if (rec->link[i] != 0) rec->link[i]->mark = saved[i];
            }
            return rec;
        }
    }
    return 0;
}
DECOMP_THISCALL(0x0045d6c0, PathNet_Walk);

// 0045d810: frees a tree node and, first, its 4 children (pointers at +18h..+24h).
static void Tree_FreeNode(P<u8> self, P<u32> node) {
    if (node.a) {
        P<u32> child = node + 6;
        s32 left = 4;
        do {
            if (*child) call_this(0x0045d810, self, *child);
            child++;
            left--;
        } while (left != 0);
        rt_call(0x00465cd0, node);
    }
}
DECOMP_THISCALL(0x0045d810, Tree_FreeNode);

struct TreeNode_g2 {
    s32 index;  // +0
    u8 pad4[0x14];
    P<TreeNode_g2> children[4];  // +18h
};
struct Tree {
    u8 pad0[0x24];
    P<P<TreeNode_g2> > nodes;    // +24h: by index
    P<P<TreeNode_g2> > parents;  // +28h: by index
};
// 0045d850: unlinks a node from the tree: clears its entry in the node list (+24h) and the
// parent's child pointer to it (parent from the list at +28h), then removes its 4 children the
// same way and frees it.
static void Tree_Remove(P<Tree> self, P<TreeNode_g2> node) {
    if (node != 0u) {
        self->nodes[node->index] = 0u;
        for (u32 k = 0; k < 4; k++) {
            if (self->parents[node->index]->children[k] == node) self->parents[node->index]->children[k] = 0u;
        }
        for (u32 c = 0; c < 4; c++) {
            if (node->children[c] != 0u) call_this(0x0045d850, self, node->children[c]);
        }
        rt_call(0x00465cd0, node);
    }
}
DECOMP_THISCALL(0x0045d850, Tree_Remove);


// The graph's tables as plain pointers for Visual C++ 5.0: through P<T> the inner loop loads
// nodes[other] as [edi+ecx], the original's [ecx+edi] needs the raw pointer types.
struct GraphEdge {
    u8 pad0[8];
    u32 from;  // +8: node index of one end
    u32 to;    // +0Ch: the other end
};
struct GraphNode;
#ifdef __clang__
typedef P<GraphEdge> GraphEdgeRef;
typedef P<P<GraphNode> > GraphNodeTable;
#else
typedef GraphEdge* GraphEdgeRef;
typedef GraphNode** GraphNodeTable;
#endif
struct GraphNode {
    u8 pad0[8];
    GraphEdgeRef edges[4];  // +8..+14h
};
struct Graph {
    u32 count;  // +0
    u32 pad4;
    GraphNodeTable nodes;  // +8
};
// 0045d8c0: frees the graph's tables: for each node, each of its 4 edges is cleared in the other
// end's slots and freed; then the nodes and the table (00466c70); count and table are cleared.
static void Graph_Free(P<Graph> self) {
    if (self->nodes != 0) {
        u32 i;
        for (i = 0; i < self->count; i++) {
            for (u32 j = 0; j < 4; j++) {
                GraphEdgeRef e = self->nodes[i]->edges[j];
                if (e != 0) {
                    u32 other = e->from;
                    if (other == i) other = e->to;
                    for (u32 k = 0; k < 4; k++) {
                        if (self->nodes[other]->edges[k] == e) self->nodes[other]->edges[k] = 0;
                    }
                    rt_call(0x00465cd0, e);
                }
            }
        }
        for (i = 0; i < self->count; i++) {
            rt_call(0x00465cd0, self->nodes[i]);
            self->nodes[i] = 0;
        }
        rt_call(0x00466c70, self->nodes);
        self->count = 0;
        self->nodes = 0;
    }
}
DECOMP_THISCALL(0x0045d8c0, Graph_Free);

struct RouteNode {  // a tree node: id, four links (cost at the link's +0) and their subtrees
    s32 id;
    u32 pad4;
    P<s32> links[4];  // +8
    P<RouteNode> children[4];  // +18h
    u8 best;  // +28h: index of the cheapest link
};

// 0045d980: finds the cheapest route from tree node `node` to the node with id `target`:
// -1 when there is none or the depth limit (`limit`, against the depth so far) is reached;
// otherwise the cost. The best link's index is stored at +28h; `pass` goes on unchanged.
static s32 Route_Cost(P<u8> self, P<RouteNode> node, u32 pass, s32 target, u32 limit, u32 depth) {
    s32 best = -1;
    u8 bestIndex = 0xff;
    if (node == 0) return -1;
    if (node->id == target) return 0;
    if (depth >= limit) return -1;
    for (u8 i = 0; i < 4; i++) {
        if (node->links[i] != 0) {
            s32 cost = call_this(0x0045d980, self, node->children[i], pass, target, limit, depth + *node->links[i]);
            if (cost != -1) {
                cost += *node->links[i];
                if (best == -1 || cost < best) {
                    best = cost;
                    bestIndex = i;
                }
            }
        }
    }
    node->best = bestIndex;
    return best;
}
DECOMP_THISCALL(0x0045d980, Route_Cost);

// 0045da40: walks a tree from node until a node whose first field is key:
// each step follows the child chosen by the node's byte at +28h (children from
// +18h). Counts the visited nodes in +14h. Returns the node found.
static u32 Tree_Find(P<u32> self, u32 node, u32 key) {
    self[0x14 / 4] += 1;
    while (*P<u32>(node) != key) {
        node = *P<u32>(node + 0x18 + (u32)*P<u8>(node + 0x28) * 4);
        self[0x14 / 4] += 1;
    }
    return node;
}
DECOMP_THISCALL(0x0045da40, Tree_Find);

// 0045da70: records the path from `node` up to the node whose id (first field) is `stop`: appends each
// node's id to the list at +1Ch and its byte at +28h to the list at +18h (count at +14h).
static void Path_Record(P<u8> self, P<s32> node, s32 stop) {
    *P<s32>(*P<u32>(self + 0x1c) + *P<s32>(self + 0x14) * 4) = node[0];
    *P<u8>(*P<u32>(self + 0x18) + *P<s32>(self + 0x14)) = (u8)node[10];
    s32 count = *P<s32>(self + 0x14) + 1;
    *P<s32>(self + 0x14) = count;
    s32 id = node[0];
    while (id != stop) {
        node = P<s32>(node[*P<u8>(node + 10) + 6]);
        *P<s32>(*P<u32>(self + 0x1c) + count * 4) = node[0];
        *P<u8>(*P<u32>(self + 0x18) + *P<s32>(self + 0x14)) = (u8)node[10];
        count = *P<s32>(self + 0x14) + 1;
        *P<s32>(self + 0x14) = count;
        id = node[0];
    }
}
DECOMP_THISCALL(0x0045da70, Path_Record);

// 0045dad0: for every pair of nodes (i, j > i) of the path table (count at +14h, directions
// +18h, node ids +1Ch) whose link is still unset (0045dd80 gives 80h), stores the direction of
// the walk i->j (0045dde0) and the opposite direction (a quarter turn the other way: 0<->2,
// 1<->3; anything else logs "ERROR: Invalid path in GetOpposite" and stores FFh) for j->i.
struct PathTable {
    u8 pad[0x14];
    u32 count;
    P<u8> dirs;
    P<u32> nodes;
};
static void Paths_FillOpposites(P<PathTable> self) {
    u32 i = 0;
    u8 opposite;
    if (self->count - 1 > 0u) {
        do {
            u32 next = i + 1;
            u32 a = self->nodes[i];
            u32 j = next;
            if (j < self->count) {
                do {
                    u32 b = self->nodes[j];
                    if ((u8)call_this(0x0045dd80, self, a, b) == 0x80) {
                        call_this(0x0045dde0, self, a, b, (u8)self->dirs[i]);
                        switch (self->dirs[j - 1]) {
                        case 0:
                            opposite = 2;
                            break;
                        case 1:
                            opposite = 3;
                            break;
                        case 2:
                            opposite = 0;
                            break;
                        case 3:
                            opposite = 1;
                            break;
                        default:
                            call_import(0x00477090, 0x00481198u);
                            opposite = 0xff;
                        }
                        call_this(0x0045dde0, self, b, a, (u8)opposite);
                    }
                    j++;
                } while (j < self->count);
            }
            i = next;
        } while (i < self->count - 1);
    }
}
DECOMP_THISCALL(0x0045dad0, Paths_FillOpposites);

struct PickSet {  // the route finder: reachable flags at +10h, the route being built at +14h..+1Ch
    u8 pad0[0x10];
    u32 reach;  // +10h: a byte per node id
    u32 count;  // +14h
    u32 steps;  // +18h: bytes
    u32 ids;    // +1Ch: dwords
};
struct PickNode {  // a route tree node (as in 0045d980): id, its subtrees at +18h, the chosen link at +28h
    s32 id;
    u8 pad4[0x14];
    u32 children[4];  // +18h
    u8 best;  // +28h
};
// 0045dbc0 (inline): can a route from `from` to `target` be looked for? Stores 0FFh as the
// result (0045dde0) when the target is not reachable or is `from` itself.
static inline bool Route_CanPick(P<PickSet> self, u32 from, s32 target) {
    if (*P<u8>(self->reach + target) == 0 || from == (u32)target) {
        call_this(0x0045dde0, self, from, target, 0xffu);
        return false;
    }
    return true;
}

// 0045dbc0 (inline): records the chosen link r of node and builds the route towards target, or
// stores 0FFh as the result when no link reaches it. Returns the link or 0FFh.
static inline u8 Route_Record(P<PickSet> self, P<PickNode> node, u32 from, s32 target, u8 r, s32 total) {
    if (total != -1) {
        node->best = r;
        self->count = 1;
        if (node->id != target) call_this(0x0045da40, self, node->children[node->best], target);
        self->steps = rt_call(0x004673c0, self->count);
        u32 ids = rt_call(0x004673c0, self->count << 2);
        self->ids = ids;
        self->count = 0;
        *P<s32>(ids) = node->id;
        *P<u8>(self->steps + self->count) = node->best;
        self->count = self->count + 1;
        if (node->id != target) call_this(0x0045da70, self, node->children[node->best], target);
        call_this(0x0045dad0, self);
        rt_call(0x00466c70, self->steps);
        rt_call(0x00466c70, self->ids);
    }
    if (total == -1) {
        call_this(0x0045dde0, self, from, target, 0xffu);
        r = 0xff;
    }
    return r;
}
// 0045dbc0: unless the route from `from` to `target` is closed (0045dd80 not 80h), picks the cheapest of
// the four links of node `node` towards `target` (0045d980 on each subtree, with the best cost so far), records the
// choice (+28h) and, when one exists, builds the route in the scratch lists at +18h/+1Ch (0045da40,
// 0045da70, 0045dad0) before freeing them; else stores 0FFh as the route result (0045dde0). Returns the
// chosen link number or 0FFh.
static u8 Route_Pick(P<PickSet> self, P<PickNode> node, u32 from, s32 target) {
    if (call_this<u8>(0x0045dd80, self, from, target) != 0x80) return 0xff;
    if (!Route_CanPick(self, from, target)) return 0xff;
    s32 best = -1;
    s32 costs[4];
    for (s32 i = 0; i < 4; i++) {
        s32 c = call_this<s32>(0x0045d980, self, node->children[i], from, target, best, 0u);
        costs[i] = c;
        if (c != -1 && (best == -1 || c < best)) best = c;
    }
    u8 r = 0;
    s32 m = costs[0];
    for (u8 k = 1; k < 4; k++) {
        s32 c = costs[k];
        if (c != -1 && (m == -1 || c < m)) {
            m = c;
            r = k;
        }
    }
    return Route_Record(self, node, from, target, r, costs[r]);
}
DECOMP_THISCALL(0x0045dbc0, Route_Pick);

// 0045dd80 / 0045dde0: a table of links between pairs of n items (n at +0,
// bytes at +4: one per unordered pair, a triangular matrix). Each byte holds
// two 2-bit directions (low bits: from the higher index; bits 2-3: from the
// lower); 80h means "none yet" and FFh "blocked".
// 0045dd80 reads the direction from a to b: FFh when a == b, out of range or
// blocked, 80h when none. Returns a byte (callers read AL only).
static u8 PairTable_Get(P<u32> self, u32 a, u32 b) {
    if (a == b || a >= self[0] || b >= self[0]) return 0xff;
    u32 lo, hi;
    bool a_lower;
    if (a < b) {
        lo = a;
        hi = b;
        a_lower = true;
    } else {
        lo = b;
        hi = a;
        a_lower = false;
    }
    u8 v = *P<u8>(((hi - 1) * hi >> 1) + self[1] + lo);
    if (v == 0xff) return 0xff;
    if (v == 0x80) return 0x80;
    if (a_lower) v >>= 2;
    v &= 3;
    return v;
}
DECOMP_THISCALL(0x0045dd80, PairTable_Get);

// 0045dde0: adds a direction (2 bits) from a to b to the pair's byte ("none
// yet" counts as 0); FFh blocks the pair. No range check, nothing returned
// (callers ignore AL). The direction comes in as a full argument and is used as a byte.
static void PairTable_Set(P<u32> self, u32 a, u32 b, u8 dir_arg) {
    if (a == b) return;
    u32 lo, hi;
    bool a_lower;
    if (a < b) {
        lo = a;
        hi = b;
        a_lower = true;
    } else {
        lo = b;
        hi = a;
        a_lower = false;
    }
    u32 idx = ((hi - 1) * hi >> 1) + lo;
    u8 v = P<u8>(self[1])[idx];
    if (v == 0x80) v = 0;
    u8 dir = (u8)dir_arg;
    if (dir == 0xff) v |= dir;
    else {
        if (a_lower) dir <<= 2;
        v |= dir;
    }
    ((P<u8>)self[1])[idx] = v;
}
DECOMP_THISCALL(0x0045dde0, PairTable_Set);
static inline bool LoadStateIs(s32 state) { return G<s32>(0x004851f4) == state; }
// 0045de40: the loader started by 00408350: builds the game's parts (00410750, the sound set
// 0041f6e0, 00454fe0, 00449600, the parts window 00458c90, 0042ce10), posting message 10h with an
// error code (1, 3, 5, 6, 7) to the main window when one fails; waits for the loading state to
// end, then (unless cancelled) loads the layout as 00408350 does and finishes (00448970).
static void Loader_Run() {
    bool ok;
    StackBuf path(0x100);
    *P<u8>(path.a) = G<u8>(0x004851d0);
    StackBuf layout(0x105);
    *P<u8>(layout.a) = G<u8>(0x004851d0);
    mem_set(path.a + 1, 0, 0xff);
    StackBuf name(0x105);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(layout.a + 1, 0, 0x104);
    mem_set(name.a + 1, 0, 0x104);
    if (!call_this<bool>(0x00410750, 0x004854c8u)) {
        call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x10u, 1u, 0u);
        return;
    }
    ok = call_this<bool>(0x0041f6e0, 0x004a99b0u, 0x0047e29cu);
    if (!ok) ok = false;  // STAND-IN: redundant clear; gives the original's doubled `test al,al; jne`
    if (!ok) {
        call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x10u, 3u, 0u);
        return;
    }
    call_this(0x00454fe0, 0x004aad08u);
    ok = call_this<bool>(0x00449600, 0x004aa5b8u);
    if (!ok) ok = false;  // STAND-IN: redundant clear; gives the original's doubled `test al,al; jne`
    if (!ok) {
        call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x10u, 5u, 0u);
        return;
    }
    ok = call_this<bool>(0x00458c90, 0x004a9ef0u);
    if (!ok) ok = false;  // STAND-IN: redundant clear; gives the original's doubled `test al,al; jne`
    if (!ok) {
        call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x10u, 6u, 0u);
        return;
    }
    ok = call_this<bool>(0x0042ce10, 0x004852a0u);
    if (!ok) ok = false;  // STAND-IN: redundant clear; gives the original's doubled `test al,al; jne`
    if (!ok) {
        call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x10u, 7u, 0u);
        return;
    }
    rt_call(0x00466d60, path.a, 0x004811c0u, 0x004a99c8u);
    while (!LoadStateIs(1) && !LoadStateIs(10)) call_import(0x004770c4, 0x14u);
    if (LoadStateIs(10)) return;
    if (G<u32>(0x004a9918) == 1) {
        call_this(0x004481b0, 0x004a9910u, name.a);
        if (!call_this<u8>(0x0041d320, 0x004a9990u, name.a) && G<u8>(0x00485218) != 0)
            call_this(0x0041d320, 0x004a9990u, 0x0047e2a0u);
    } else if (*P<u32>(G<u32>(0x004fd3ac) + 0x7c4) == 2) {
        u32 board_layout = call_this(0x0043d210, G<u32>(0x004fd3ac));
        if (board_layout != 0) {
            call_import(0x00477370, layout.a, 0x0047e2a8u, board_layout + 0x12);
            call_this(0x0041d320, 0x004a9990u, layout.a);
            call_this(0x0041d9b0, 0x004a9990u, 0x0047e2a0u);
            call_this(0x00448970, 0x004a9910u);
            return;
        }
    } else if (G<u8>(0x00485218) != 0) {
        call_this(0x0041d320, 0x004a9990u, 0x0047e2a0u);
    }
    call_this(0x00448970, 0x004a9910u);
}
DECOMP_CDECL(0x0045de40, Loader_Run);

// 0045e090: clears the screen to the stock brush (0) through the display's device context
// (004FD3C4 slots 44h/68h, FillRect on the area 00485220), builds the banner 004FD3D8 (00405790
// with 402h, -1), centers it (slot 0Ch: a quarter of the screen width, half the screen height
// less half its picture's height), shows it (slot 1Ch), draws it (slot 2Ch) and redraws the area
// 00485220 (00401280) for the main window.
// Rect g_00485220_Rect;
static void Banner_Create() {
    StackBuf dc(4);
    *P<u32>(dc.a) = 0;
    call_import(0x004773b8, 0u, 0u, 0u);
    call_iface(G<u32>(0x004fd3c4), 0x44, dc.a);
    call_import(0x004772e8, *P<u32>(dc.a), 0x00485220u, call_import(0x00477074, 0u));
    call_iface(G<u32>(0x004fd3c4), 0x68, *P<u32>(dc.a));
    G<u32>(0x004fd3d8) = new_object(0x88, 0x00405790, 0x402u, -1, 0u, 0u);
    call_virtual(G<u32>(0x004fd3d8), 0xc, (s32)call_import(0x00477338, 0u) / 4,
                 (s32)call_import(0x00477338, 1u) / 2 - (*P<u16>(*P<u32>(G<u32>(0x004fd3d8) + 0x40) + 0x16) >> 1));
    call_virtual(G<u32>(0x004fd3d8), 0x1c, 0u);
    call_virtual(G<u32>(0x004fd3d8), 0x2c, *P<Rect>(G<u32>(0x004fd3d8) + 8), 0u, 0u);
    rt_call(0x00401280, 0x00485220u, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u, 0u);
}
DECOMP_CDECL(0x0045e090, Banner_Create);
static const u32 SendMessageA = 0x00477260;

// 0045e1e0: sends message 407h (value = the argument's low byte, 0) to the main window at 004aa4a0's +8.
static u32 MainWindow_SendByte(u32 value) {
    return call_import(SendMessageA, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x407u, value & 0xff, 0u);
}
DECOMP_CDECL(0x0045e1e0, MainWindow_SendByte);

// 0045e210: flashes the object at 004FD3D8 (when there is one): clears 004AA4A4, then with the flag 0 runs
// its virtual slot 28h once; otherwise slot 1Ch(1) and, three times with pauses of 75 ms (250 ms the last
// time), slot 28h; each step is followed by slot 2Ch (given its rectangle at +8) and the screen update 00401280.
static void Flash_Run(u8 flag) {
    G<u8>(0x004aa4a4) = 0;
    if (G<u32>(0x004fd3d8) != 0) {
        if (flag == 0) {
            call_virtual(G<u32>(0x004fd3d8), 0x28);
            call_virtual(G<u32>(0x004fd3d8), 0x2c, *P<Rect>(G<u32>(0x004fd3d8) + 8), 0u, 0u);
            rt_call(0x00401280, G<u32>(0x004fd3d8) + 8, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u, 0u);
            return;
        }
        call_virtual(G<u32>(0x004fd3d8), 0x1c, 1u);
        call_virtual(G<u32>(0x004fd3d8), 0x2c, *P<Rect>(G<u32>(0x004fd3d8) + 8), 0u, 0u);
        rt_call(0x00401280, G<u32>(0x004fd3d8) + 8, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u, 0u);
        call_import(0x004770c4, 0x4bu);
        call_virtual(G<u32>(0x004fd3d8), 0x28);
        call_virtual(G<u32>(0x004fd3d8), 0x2c, *P<Rect>(G<u32>(0x004fd3d8) + 8), 0u, 0u);
        rt_call(0x00401280, G<u32>(0x004fd3d8) + 8, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u, 0u);
        call_import(0x004770c4, 0x4bu);
        call_virtual(G<u32>(0x004fd3d8), 0x28);
        call_virtual(G<u32>(0x004fd3d8), 0x2c, *P<Rect>(G<u32>(0x004fd3d8) + 8), 0u, 0u);
        rt_call(0x00401280, G<u32>(0x004fd3d8) + 8, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u, 0u);
        call_import(0x004770c4, 0x4bu);
        call_virtual(G<u32>(0x004fd3d8), 0x28);
        call_virtual(G<u32>(0x004fd3d8), 0x2c, *P<Rect>(G<u32>(0x004fd3d8) + 8), 0u, 0u);
        rt_call(0x00401280, G<u32>(0x004fd3d8) + 8, *P<u32>(G<u32>(0x004aa4a0) + 8), 0u, 0u);
        call_import(0x004770c4, 0xfau);
    }
}
DECOMP_CDECL(0x0045e210, Flash_Run);
static const u32 PlaySoundA = 0x004773b8;
static const u32 EnableWindow = 0x00477304;
static const u32 SetFocus = 0x00477360;

// 0045e400: closes the sound/intro state: tells the main window (004aa4a0's +8) 407h with 1, calls 00408130 with 3,
// deletes the two objects at 004fd3d4 and 004fd3d8 (virtual destructor with 1), stops any sound, then
// enables the main window and gives it the focus.
static void Sound_Shutdown() {
    call_import(SendMessageA, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x407u, 1u, 0u);
    rt_call(0x00408130, 3u);
    if (G<u32>(0x004fd3d4)) {
        call_virtual(G<u32>(0x004fd3d4), 0, 1u);
        G<u32>(0x004fd3d4) = 0;
    }
    if (G<u32>(0x004fd3d8)) {
        call_virtual(G<u32>(0x004fd3d8), 0, 1u);
        G<u32>(0x004fd3d8) = 0;
    }
    call_import(PlaySoundA, 0u, 0u, 0u);
    call_import(EnableWindow, *P<u32>(G<u32>(0x004aa4a0) + 8), 1u);
    call_import(SetFocus, *P<u32>(G<u32>(0x004aa4a0) + 8));
}
DECOMP_CDECL(0x0045e400, Sound_Shutdown);

// 0045e490: calls 0045e4b0 with the two arguments. Returns `this`.
static P<u8> Forward_0045e4b0(P<u8> self, u32 a, u32 b) {
    call_this(0x0045e4b0, self, a, b);
    return self;
}
DECOMP_THISCALL(0x0045e490, Forward_0045e4b0);

// 0045e4b0: resets the lobby record (flags and counters cleared, 10 at +D5Ch, the two arguments
// kept at +93Ch and +938h), then asks DirectPlay for a lobby object (004637d2 =
// DirectPlayLobbyCreateA) into +15DCh, queries its second interface (IID 00479048) into +15E0h,
// releases the first one and clears it. The results of the two calls go to +D48h.
struct Lobby {
    u8 f_0;
    u8 f_1;
    u8 f_2;
    u8 f_3;
    u8 f_4;
    u8 pad_5[0x13];
    u8 f_18;
    u8 pad_19[0x3ff];
    u8 f_418;
    u8 pad_419[0xff];
    u32 f_518;
    u8 pad_51c[0x404];
    u32 f_920;
    u32 f_924;
    u8 pad_928[0x4];
    u32 f_92c;
    u8 f_930;
    u8 pad_931[0x7];
    u32 f_938;
    u32 f_93c;
    u32 f_940;
    u8 f_944;
    u8 f_945;
    u8 pad_946[0x402];
    u32 f_d48;
    u32 f_d4c;
    u8 f_d50;
    u8 pad_d51[0x3];
    u32 f_d54;
    u32 f_d58;
    u32 f_d5c;
    u32 f_d60;
    u32 f_d64;
    u32 f_d68;
    u32 f_d6c;
    u8 pad_d70[0x818];
    u32 f_1588;
    u8 pad_158c[0x50];
    u32 f_15dc;
    u32 f_15e0;
};
static void Lobby_Reset(P<Lobby> self, u32 a, u32 b) {
    self->f_944 = 1;
    self->f_2 = 1;
    self->f_d4c = 0;
    self->f_940 = 0;
    self->f_945 = 0;
    self->f_d48 = 0;
    self->f_d50 = 0;
    self->f_0 = 0;
    self->f_1 = 0;
    self->f_920 = 0;
    self->f_3 = 0;
    self->f_4 = 0;
    self->f_1588 = 0;
    self->f_18 = 0;
    self->f_92c = 0;
    self->f_930 = 0;
    self->f_418 = 0;
    self->f_924 = 0;
    self->f_518 = 0;
    self->f_93c = a;
    self->f_938 = b;
    self->f_d54 = 0;
    self->f_d58 = 0;
    self->f_d60 = 0;
    self->f_d64 = 0;
    self->f_d68 = 0;
    self->f_d6c = 0;
    self->f_d5c = 10;
    self->f_15dc = 0;
    self->f_15e0 = 0;
    self->f_d48 = rt_call(0x004637d2, 0u, self.a + 0x15dc, 0u, 0u, 0u);
    self->f_d48 = call_iface(self->f_15dc, 0, 0x00479048u, self.a + 0x15e0);
    call_iface(self->f_15dc, 8);
    self->f_15dc = 0;
}
DECOMP_THISCALL(0x0045e4b0, Lobby_Reset);

// 0045e5a0: releases everything the network object holds: runs 0045fc30, releases and clears the
// object at +15E0h, frees the buffer at +D58h, then empties the four chains at +D60h..+D6Ch, freeing
// each node's block (+8) and, for the chain at +D64h, unlocking and freeing its global handle (+4).
struct NetChainNode {  // a chain node: next, a global handle, a block
    u32 next;
    u32 handle;
    u32 block;
};
struct NetHolder {
    u8 pad_0[0xd54];
    u32 buf_len;
    u32 buf;
    u32 pad_d5c;
    P<NetChainNode> list_a;
    P<NetChainNode> list_b;
    P<NetChainNode> list_c;
    P<NetChainNode> list_d;
    u8 pad_d70[0x15e0 - 0xd70];
    u32 sink;
};
// DECOMP_PLAIN
static void NetHolder_Free(P<NetHolder> self) {
    u32 next;
    P<NetHolder> holder = self;  // a second name for self: the next links are read through it
    call_this(0x0045fc30, self);
    u32 obj = self->sink;
    if (obj != 0) {
        call_iface(obj, 8);
        self->sink = 0;
    }
    if (self->buf != 0) {
        rt_call(0x00465cd0, self->buf);
        self->buf = 0;
        self->buf_len = 0;
    }
    while (self->list_a != 0) {
        next = holder->list_a->next;
        if (self->list_a->block != 0) rt_call(0x00465cd0, self->list_a->block);
        rt_call(0x00465cd0, self->list_a);
        self->list_a = next;
    }
    while (self->list_b != 0) {
        next = holder->list_b->next;
        if (self->list_b->block != 0) rt_call(0x00465cd0, self->list_b->block);
        if (self->list_b->handle != 0) {
            call_import(0x0047712c, call_import(0x00477130, self->list_b->handle));
            call_import(0x00477128, call_import(0x00477130, self->list_b->handle));
            self->list_b->handle = 0;
        }
        rt_call(0x00465cd0, self->list_b);
        self->list_b = next;
    }
    while (self->list_c != 0) {
        next = holder->list_c->next;
        if (self->list_c->block != 0) rt_call(0x00465cd0, self->list_c->block);
        rt_call(0x00465cd0, self->list_c);
        self->list_c = next;
    }
    while (self->list_d != 0) {
        next = holder->list_d->next;
        rt_call(0x00465cd0, self->list_d);
        self->list_d = next;
    }
}
DECOMP_THISCALL(0x0045e5a0, NetHolder_Free);

// 0045e700: stores three bytes (+0, +1, +2) and a dword (+920h). Returns nothing.
static void Fields_Set4(P<u8> self, u8 a, u32 d, u8 b, u8 c) {
    self[0] = a;
    *P<u32>(self + 0x920) = d;
    self[1] = b;
    self[2] = c;
}
DECOMP_THISCALL(0x0045e700, Fields_Set4);
#pragma pack(1)
struct NetGame {
    u8 host;            // +0
    u8 quiet;           // +1
    u8 pad0[0x18 - 2];
    char session[0x400]; // +18h
    char player[0x80];  // +418h
    char other[0x80];   // +498h
    u8 pad1[0x924 - 0x518];
    u32 playerId;       // +924h
    u8 pad2[0xd48 - 0x928];
    u32 result;         // +D48h
    u8 pad3[0x1588 - 0xd4c];
    u32 play;           // +1588h (IDirectPlay)
    u8 pad4[0x15e4 - 0x158c];
    u32 caps[10];       // +15E4h
};
#pragma pack()
struct NetName {  // DPNAME
    u32 size;
    u32 flags;
    u32 shortName;
    u32 longName;
};
static inline void Net_CopyName(u32 dst, u32 src) {
    *P<char>(dst) = 0;
    if (src != 0) {
        if (str_len(src) < 0x80) {
            str_copy(dst, src);
        } else {
            char c = *P<char>(src + 0x80);
            *P<char>(src + 0x80) = 0;
            str_copy(dst, src);
            *P<char>(src + 0x80) = c;
        }
    }
}
static inline bool Net_CreatePlayer(P<NetGame> self, u32 name, u32 err, u32 msg) {
    if (self->play == 0) return false;
    u32 play = self->play;
    P<NetName>(name)->size = 0x10;
    P<NetName>(name)->flags = 0;
    P<NetName>(name)->longName = P<char>(self->player).a;
    P<NetName>(name)->shortName = 0x004851d0;
    self->result = call_iface(play, 0x18, &self->playerId, name, 0u, 0u, 0u, 0u);
    if (self->result != 0) {
        call_this(0x0045ff30, G<u32>(0x0048525c), err, self->result);
        call_import(0x00477370, msg, 0x004811c4u, P<char>(self->player).a, err);
        call_this(0x00460ea0, self, 0u, msg);
        return false;
    }
    return true;
}
static bool NetGame_Start(P<NetGame> self, u32 player, u32 session, u32 other) {
    StackBuf name(0x10);
    StackBuf err(0xc8);
    StackBuf msg(0x12c);
    P<char> dst = self->session;
    *dst = 0;
    if (session != 0) str_copy(dst, session);
    Net_CopyName(P<char>(self->player).a, player);
    Net_CopyName(P<char>(self->other).a, other);
    bool ok;
    if (self->host != 0) {
        if (self->play == 0 && !call_this<bool>(0x0045f390, self, 0u, 0u, 0u)) {
            call_this(0x0045fc30, self);
            ok = false;
        } else if (!call_this<u8>(0x0045fd80, self)) {
            if (self->quiet != 0 && self->result == 0x8877015e) {
                ok = false;
            } else {
                call_this(0x0045fc30, self);
                ok = false;
            }
        } else if (!Net_CreatePlayer(self, name.a, err.a, msg.a)) {
            call_this(0x0045fc30, self);
            ok = false;
        } else {
            ok = true;
        }
    } else {
        if (self->play == 0 && !call_this<bool>(0x0045f390, self, 0u, 0u, 0u)) {
            call_this(0x0045fc30, self);
            ok = false;
        } else if (!call_this<bool>(0x00460360, self)) {
            call_this(0x0045fc30, self);
            ok = false;
        } else if (!Net_CreatePlayer(self, name.a, err.a, msg.a)) {
            call_this(0x0045fc30, self);
            ok = false;
        } else {
            ok = true;
        }
    }
    if (ok && self->play != 0) {
        mem_set(P<u32>(self->caps), 0, 0x28);
        u32 play = self->play;
        self->caps[0] = 0x28;
        call_iface(play, 0x38, P<u32>(self->caps), 0u);
    }
    return ok;
}
DECOMP_THISCALL(0x0045e730, NetGame_Start);

// 0045eab0 Link_List: the failure arm of the third provider written as an
// if/else with no early return (one `return self->links` at the end) lowers the weight of `this` below
// that of &self->dp, which then takes ESI as in the original.
// The list of DirectPlay connections of 0045eab0: 8-byte nodes, newest first.
struct LinkNode { u32 next; u32 kind; };
struct LinkGuid { u32 a, b, c, d; };
struct LinkObj {
    u8 pad0000[0xd48];
    s32 hr;  // +D48h
    u8 pad0d4c[0xd6c - 0xd4c];
    u32 links;  // +D6Ch
    u8 pad0d70[0x1584 - 0xd70];
    u32 dp;  // +1584h
    u32 lobby;  // +1588h
};

// 0045eab0: lists the connections once, the list at +D6Ch, none while +1588h is set: kind 1 when
// 0045EEC0 opens the lobby, then each DirectPlay service provider whose object answers the interface
// 00478F88: ids 00478FA8 (kind 4), 00478FB8 (kind 2) and, when one of COM1-COM4 opens, 00478FC8 (kind 3).
static u32 Link_List(P<LinkObj> self) {
    StackBuf id(16);
    StackBuf port(8);
    bool found;
    u32 file;
    if (self->links != 0) return self->links;
    if (self->lobby != 0) return 0;
    if (call_this<bool>(0x0045eec0, self)) {
        P<LinkNode> n = rt_call(0x00465ce0, 8u);
        n->kind = 1;
        n->next = self->links;
        self->links = n;
    }
    *P<struct LinkGuid>(id.a) = G<struct LinkGuid>(0x00478fa8);
    s32 r = rt_call(0x004637d8, id.a, P<u32>(&self->dp), 0u);
    self->hr = r;
    if (r == 0) {
        r = call_iface(self->dp, 0, 0x00478f88u, P<u32>(&self->lobby));
        self->hr = r;
        if (r != 0) {
            call_iface(self->dp, 8);
            self->dp = 0;
        } else {
            call_iface(self->dp, 8);
            self->dp = 0;
            call_iface(self->lobby, 8);
            self->lobby = 0;
            P<LinkNode> n = rt_call(0x00465ce0, 8u);
            n->kind = 4;
            n->next = self->links;
            self->links = n;
        }
    }
    *P<struct LinkGuid>(id.a) = G<struct LinkGuid>(0x00478fb8);
    r = rt_call(0x004637d8, id.a, P<u32>(&self->dp), 0u);
    self->hr = r;
    if (r == 0) {
        r = call_iface(self->dp, 0, 0x00478f88u, P<u32>(&self->lobby));
        self->hr = r;
        if (r != 0) {
            call_iface(self->dp, 8);
            self->dp = 0;
        } else {
            call_iface(self->dp, 8);
            self->dp = 0;
            call_iface(self->lobby, 8);
            self->lobby = 0;
            P<LinkNode> n = rt_call(0x00465ce0, 8u);
            n->kind = 2;
            n->next = self->links;
            self->links = n;
        }
    }
    *P<u32>(port.a) = G<u32>(0x00481214);
    P<u8>(port.a)[4] = G<u8>(0x00481218);
    P<u8>(port.a)[3] = G<u8>(0x00481210);
    file = call_import(0x004770b4, port.a, 0xc0000000u, 0u, 0u, 3u, 0u, 0u);
    if (file == 0xffffffff) found = false;
    else {
        found = true;
        call_import(0x004770a0, file);
    }
    if (!found) {
        *P<u32>(port.a) = G<u32>(0x00481214);
        P<u8>(port.a)[4] = G<u8>(0x00481218);
        P<u8>(port.a)[3] = G<u8>(0x0048120c);
        file = call_import(0x004770b4, port.a, 0xc0000000u, 0u, 0u, 3u, 0u, 0u);
        if (file == 0xffffffff) found = false;
        else {
            found = true;
            call_import(0x004770a0, file);
        }
        if (!found) {
            *P<u32>(port.a) = G<u32>(0x00481214);
            P<u8>(port.a)[4] = G<u8>(0x00481218);
            P<u8>(port.a)[3] = G<u8>(0x00481208);
            file = call_import(0x004770b4, port.a, 0xc0000000u, 0u, 0u, 3u, 0u, 0u);
            if (file == 0xffffffff) found = false;
            else {
                found = true;
                call_import(0x004770a0, file);
            }
            if (!found) {
                *P<u32>(port.a) = G<u32>(0x00481214);
                P<u8>(port.a)[4] = G<u8>(0x00481218);
                P<u8>(port.a)[3] = G<u8>(0x00481204);
                file = call_import(0x004770b4, port.a, 0xc0000000u, 0u, 0u, 3u, 0u, 0u);
                if (file == 0xffffffff) found = false;
                else {
                    found = true;
                    call_import(0x004770a0, file);
                }
                if (!found) return self->links;
            }
        }
    }
    *P<struct LinkGuid>(id.a) = G<struct LinkGuid>(0x00478fc8);
    r = rt_call(0x004637d8, id.a, P<u32>(&self->dp), 0u);
    self->hr = r;
    if (r == 0) {
        r = call_iface(self->dp, 0, 0x00478f88u, P<u32>(&self->lobby));
        self->hr = r;
        if (r != 0) {
            call_iface(self->dp, 8);
            self->dp = 0;
        } else {
            call_iface(self->dp, 8);
            self->dp = 0;
            call_iface(self->lobby, 8);
            self->lobby = 0;
            P<LinkNode> n = rt_call(0x00465ce0, 8u);
            n->kind = 3;
            n->next = self->links;
            self->links = n;
        }
    }
    return self->links;
}
DECOMP_THISCALL(0x0045eab0, Link_List);
