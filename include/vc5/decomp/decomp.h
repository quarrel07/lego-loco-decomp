// The source's helpers for Visual C++ 5.0. tools/decomp_match.py compiles
// LOCO/funcs_*.cpp with this header (a port of the game to other systems can
// give the same names another meaning in its own decomp.h): P<T> becomes a real 32-bit pointer
// (same code as T*), G<T>(addr) the variable at that address, and calls by
// address become calls the tool declares (named after the address, so it can
// check each call goes where the original's does).
#include <string.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef __int64 s64;

// Visual C++ 5.0 keeps a for loop's variable alive after the loop (pre-standard
// scoping); this gives the standard rule without changing the generated code.
#define for if (0); else for

template <class T> struct P {
    union { T* p; u32 a; };
    P() {}
    P(u32 x) { p = (T*)x; }
    P(T* x) { p = x; }
    T* n() const { return p; }
    T* operator->() const { return p; }
    T& operator*() const { return *p; }
    T& operator[](int i) const { return p[i]; }
    P operator+(int n) const { return P(p + n); }
    P operator+(u32 n) const { return P(p + n); }
    P operator-(int n) const { return P(p - n); }
    P operator-(u32 n) const { return P(p - n); }
    P& operator+=(int n) { p += n; return *this; }
    P& operator+=(u32 n) { p += n; return *this; }
    P& operator-=(int n) { p -= n; return *this; }
    P& operator-=(u32 n) { p -= n; return *this; }
    P& operator++() { ++p; return *this; }
    P operator++(int) { P t = *this; ++p; return t; }
    P& operator--() { --p; return *this; }
    P operator--(int) { P t = *this; --p; return t; }
    operator u32() const { return a; }
};

struct Rect { s32 left, top, right, bottom; };
struct Point { s32 x, y; };
// leave_eax(v): the Mac side sets the emulated EAX; the original leaves it as
// a side effect, so nothing is compiled here.
#define leave_eax(v)
#define PARAM_ADDR(name, off) ((u32)&(name))

// Host-only helpers. They compile, but a function using them can't match yet:
// its plain form needs a local array (StackBuf), the incoming register
// (incoming_eax) or the argument address (stack_args) written out instead.
struct StackBuf {
    u32 a;
    StackBuf(u32 n) { a = n; }
};
u32 incoming_eax();
u32 stack_args();
u32 rt_call_unknown(u32 addr, ...);

#define DECOMP_CDECL(addr, fn)
#define DECOMP_STDCALL(addr, fn)
#define DECOMP_THISCALL(addr, fn)

// Block copies and fills: the compiler's own inline forms, as the
// original's memcpy/memset/strcpy/strlen/strcat/strcmp/memcmp were (/O2 makes them
// intrinsics: rep movsd, rep stosd, repne scasb, repe cmpsb). Pointers are arena addresses (P<T> or u32).
#define mem_copy(d, s, n) memcpy((void*)(u32)(d), (const void*)(u32)(s), (n))
#define mem_set(d, c, n) memset((void*)(u32)(d), (c), (n))
#define str_copy(d, s) strcpy((char*)(u32)(d), (const char*)(u32)(s))
#define str_len(s) strlen((const char*)(u32)(s))
#define str_cat(d, s) strcat((char*)(u32)(d), (const char*)(u32)(s))
#define str_cmp(a, b) strcmp((const char*)(u32)(a), (const char*)(u32)(b))
#define mem_cmp(a, b, n) memcmp((const void*)(u32)(a), (const void*)(u32)(b), (n))
// A destructor: the tool makes the function the destructor of a class
// whose members are the trailing member_dtor(dtor, self + off) calls, compiled
// with /GX, so the exception frame and state stores come out as the original's.
#define DECOMP_DESTRUCTOR(addr, fn)
#define DECOMP_CONSTRUCTOR(addr, fn)
// member_ctor / member_dtor / base_ctor / base_dtor / new_object with a function of the file in
// place of the address: the tool makes that function the inline constructor
// (K_<name>) or destructor (D_<name>) of a class, so nothing is needed here.
// new_array(size, count, ctor, dtor): the tool makes it `new E[count]` of a class of
// size bytes with that default constructor and destructor, so nothing is needed here.
// A string constant of the original by address, as a char* (to throw it).
#define str_ptr(a) ((char*)(u32)(a))
