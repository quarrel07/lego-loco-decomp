// Runtime for the decompiled game code.
// The original game is 32-bit: every pointer is 4 bytes. To keep its memory
// layout intact on 64-bit macOS, all game memory lives in one 4 GB "arena" and
// game pointers are 32-bit offsets into it (the P<T> type below).
#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>
#include <type_traits>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint64_t u64;

extern u8* g_arena;

[[noreturn]] void rt_fatal(const char* fmt, ...);
u32 rt_native_to_arena(const void* p);

struct code;  // a function in game memory; calling it dispatches by address

template <class T> struct P {
    u32 a;
    P() = default;
    constexpr P(u32 x) : a(x) {}
    constexpr P(int x) : a((u32)x) {}
    constexpr P(long x) : a((u32)x) {}
    constexpr P(unsigned long x) : a((u32)x) {}
    constexpr P(long long x) : a((u32)x) {}
    constexpr P(unsigned long long x) : a((u32)x) {}
    constexpr P(u16 x) : a(x) {}
    constexpr P(short x) : a((u32)(int)x) {}
    constexpr P(u8 x) : a(x) {}
    constexpr P(char x) : a((u32)(int)x) {}
    constexpr P(signed char x) : a((u32)(int)x) {}
    constexpr P(bool x) : a(x) {}
    constexpr P(std::nullptr_t) : a(0) {}
    template <class U> constexpr P(P<U> o) : a(o.a) {}
    template <class U> P(U* n) : a(rt_native_to_arena(n)) {}
    P(float) = delete;

    T* n() const { return (T*)(g_arena + a); }
    typename std::add_lvalue_reference<T>::type operator*() const { return *n(); }
    T* operator->() const { return n(); }
    template <class I> typename std::add_lvalue_reference<T>::type operator[](I i) const { return n()[(long)i]; }
    operator u32() const { return a; }
    explicit operator bool() const { return a != 0; }
    template <class U> operator U*() const { return (U*)n(); }

    static constexpr long sz() {
        if constexpr (std::is_void<T>::value || std::is_function<T>::value || std::is_same<T, code>::value) return 1;
        else return (long)sizeof(T);
    }
    template <class I, class = typename std::enable_if<std::is_integral<I>::value || std::is_enum<I>::value>::type>
    P operator+(I i) const { return P((u32)(a + (long)i * sz())); }
    template <class I, class = typename std::enable_if<std::is_integral<I>::value || std::is_enum<I>::value>::type>
    P operator-(I i) const { return P((u32)(a - (long)i * sz())); }
    int operator-(P o) const { return (int)((s32)(a - o.a) / sz()); }
    template <class I> P& operator+=(I i) { a += (long)i * sz(); return *this; }
    template <class I> P& operator-=(I i) { a -= (long)i * sz(); return *this; }
    P& operator++() { a += sz(); return *this; }
    P operator++(int) { P t = *this; a += sz(); return t; }
    P& operator--() { a -= sz(); return *this; }
    P operator--(int) { P t = *this; a -= sz(); return t; }
    bool operator!() const { return a == 0; }

    template <class... A> u32 operator()(A... args) const;
};

template <class T, class U> bool operator==(P<T> x, P<U> y) { return x.a == y.a; }
template <class T, class U> bool operator!=(P<T> x, P<U> y) { return x.a != y.a; }
template <class T, class U> bool operator<(P<T> x, P<U> y) { return x.a < y.a; }
template <class T, class U> bool operator>(P<T> x, P<U> y) { return x.a > y.a; }
template <class T, class U> bool operator<=(P<T> x, P<U> y) { return x.a <= y.a; }
template <class T, class U> bool operator>=(P<T> x, P<U> y) { return x.a >= y.a; }
#define RT_PCMP(op)                                                                                     \
    template <class T, class I, class = typename std::enable_if<std::is_arithmetic<I>::value>::type>  \
    bool operator op(P<T> x, I y) { return x.a op (u32)y; }                                           \
    template <class T, class I, class = typename std::enable_if<std::is_arithmetic<I>::value>::type>  \
    bool operator op(I y, P<T> x) { return (u32)y op x.a; }
RT_PCMP(==) RT_PCMP(!=) RT_PCMP(<) RT_PCMP(>) RT_PCMP(<=) RT_PCMP(>=)
#undef RT_PCMP

// Global variable at a fixed address in the original image.
template <class T> inline T& G(u32 addr) { return *(T*)(g_arena + addr); }

// ---- Indirect calls ----
typedef u32 (*rt_thunk)(const u32* args);
void rt_register(u32 addr, rt_thunk fn, const char* name, int nargs = 0);
rt_thunk rt_lookup(u32 addr);
// Native function info for an address: nargs = 4-byte stack arguments it pops (stdcall).
bool rt_native_info(u32 addr, rt_thunk& fn, int& nargs, const char*& name);
// Gives a native function (shim callback, COM method) an address game code can call.
u32 rt_new_native_addr(rt_thunk fn, const char* name, int nargs = 0);
// Calls game code at addr with 32-bit arguments; returns EAX.
u32 rt_invoke(u32 addr, const u32* args, int n);
// Runs body(arg) on a new game thread whose stack top is stack_top (in the arena).
void rt_thread_enter(u32 stack_top, void (*body)(void*), void* arg);

template <class T> inline u32 rt_to_u32(T v) {
    if constexpr (std::is_same<T, float>::value) { u32 r; memcpy(&r, &v, 4); return r; }
    else if constexpr (std::is_pointer<T>::value) return rt_native_to_arena(v);
    else return (u32)v;
}
template <class T> inline T rt_from_u32(u32 v) {
    if constexpr (std::is_same<T, float>::value) { float r; memcpy(&r, &v, 4); return r; }
    else return (T)v;
}

template <class... A> inline u32 rt_call(u32 addr, A... args) {
    u32 v[sizeof...(A) + 1] = {rt_to_u32(args)...};
    return rt_invoke(addr, v, (int)sizeof...(A));
}

struct code {
    template <class... A> u32 operator()(A... args) { return rt_call(rt_native_to_arena(this), args...); }
};
template <class T> template <class... A> u32 P<T>::operator()(A... args) const { return rt_call(a, args...); }

// ---- Ghidra helper operations ----
#define CONCAT11(a, b) ((u16)(((u32)(u8)(a) << 8) | (u8)(b)))
#define CONCAT12(a, b) ((u32)(((u32)(u8)(a) << 16) | (u16)(b)))
#define CONCAT13(a, b) ((u32)(((u32)(u8)(a) << 24) | ((u32)(b) & 0xffffff)))
#define CONCAT14(a, b) ((u64)(((u64)(u8)(a) << 32) | (u32)(b)))
#define CONCAT21(a, b) ((u32)(((u32)(u16)(a) << 8) | (u8)(b)))
#define CONCAT22(a, b) ((u32)(((u32)(u16)(a) << 16) | (u16)(b)))
#define CONCAT31(a, b) ((u32)(((u32)(a) << 8) | (u8)(b)))
#define CONCAT44(a, b) ((u64)(((u64)(u32)(a) << 32) | (u32)(b)))
#define SUB41(x, o) ((u8)((u32)(x) >> ((o) * 8)))
#define SUB42(x, o) ((u16)((u32)(x) >> ((o) * 8)))
#define SUB81(x, o) ((u8)((u64)(x) >> ((o) * 8)))
#define SUB84(x, o) ((u32)((u64)(x) >> ((o) * 8)))
#define SUB21(x, o) ((u8)((u16)(x) >> ((o) * 8)))
#define ZEXT14(x) ((u32)(u8)(x))
#define ZEXT24(x) ((u32)(u16)(x))
#define ZEXT48(x) ((u64)(u32)(x))
#define SEXT14(x) ((s32)(int8_t)(x))
#define SEXT24(x) ((s32)(int16_t)(x))
#define SEXT48(x) ((int64_t)(s32)(x))
template <class A, class B> inline bool CARRY4(A a, B b) { return (u32)a + (u32)b < (u32)a; }
template <class A, class B> inline bool CARRY1(A a, B b) { return (u8)((u8)a + (u8)b) < (u8)a; }
template <class A, class B> inline bool CARRY2(A a, B b) { return (u16)((u16)a + (u16)b) < (u16)a; }
template <class A, class B> inline bool SCARRY4(A a, B b) { s32 r = (s32)((u32)a + (u32)b); return (((s32)a ^ r) & ((s32)b ^ r)) < 0; }
template <class A, class B> inline bool SBORROW4(A a, B b) { s32 r = (s32)((u32)a - (u32)b); return (((s32)a ^ (s32)b) & ((s32)a ^ r)) < 0; }
template <class A, class B> inline bool SBORROW2(A a, B b) { int16_t r = (int16_t)((u16)a - (u16)b); return (((int16_t)a ^ (int16_t)b) & ((int16_t)a ^ r)) < 0; }
template <class A, class B> inline bool SBORROW1(A a, B b) { int8_t r = (int8_t)((u8)a - (u8)b); return (((int8_t)a ^ (int8_t)b) & ((int8_t)a ^ r)) < 0; }
inline int POPCOUNT(u32 x) { return __builtin_popcount(x); }
#define NAN_CHK(x) std::isnan(x)

// Local arrays: behave like native arrays but convert to arena pointers/ints the
// way the original 32-bit code expects.
template <class T, int N> struct ARR {
    T v[N];
    template <class I> T& operator[](I i) { return v[(long)i]; }
    template <class I> const T& operator[](I i) const { return v[(long)i]; }
    operator T*() { return v; }
    template <class U> operator P<U>() const { return P<U>(rt_native_to_arena(v)); }
    explicit operator u32() const { return rt_native_to_arena(v); }
    explicit operator int() const { return (int)rt_native_to_arena(v); }
    template <class I, class = typename std::enable_if<std::is_integral<I>::value>::type>
    P<T> operator+(I i) const { return P<T>(rt_native_to_arena(v)) + i; }
};

// Ghidra partial access: x._2_2_ = 2 bytes at offset 2 of x
template <int S> struct PT_;
template <> struct PT_<1> { typedef u8 t; };
template <> struct PT_<2> { typedef u16 t; };
template <> struct PT_<3> { typedef u32 t; };
template <> struct PT_<4> { typedef u32 t; };
template <> struct PT_<8> { typedef u64 t; };
#define PART(x, o, s) (*(typename PT_<s>::t*)((u8*)&(x) + (o)))
template <class T> struct ARRT_ { typedef T t; };
template <class T> using ARRT = typename ARRT_<T>::t;

// ---- Runtime services ----
u32 rt_malloc(u32 n);
u32 rt_calloc(u32 n);
u32 rt_realloc(u32 p, u32 n);
void rt_free(u32 p);
u32 rt_msize(u32 p);
// Turns a Windows path used by the game (e.g. "C:\\Game\\Data\\x.bmp") into a
// path on this Mac, resolving case differences. Returns a pointer to a static buffer.
const char* rt_host_path(const char* winpath);

// A C++ exception thrown by game code (_CxxThrowException): the thrown object's
// address and its MSVC ThrowInfo.
struct LocoThrow { u32 obj, info; };
