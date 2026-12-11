// obj84_00461610: object 84 of the game code, functions 00461610..00461890; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

// ---- Worker thread object (vtable 00479168): handle at +40Ch, entry function
// +410h and its argument +414h, running flag at +418h ----

// 00461610: constructor: vtable, handle/function/argument and the flag cleared. Returns `this`.
static P<u8> Thread_Ctor(P<u8> self) {
    *P<u32>(self.a) = 0x00479168;
    *P<u32>(self + 0x40c) = 0;
    *P<u32>(self + 0x410) = 0;
    *P<u32>(self + 0x414) = 0;
    self[0x418] = 0;
    return self;
}
DECOMP_THISCALL(0x00461610, Thread_Ctor);
static const u32 CloseHandle = 0x004770a0;

// 00461640: scalar deleting destructor: same as 00461690, frees the object when bit 0 is set. Returns `this`.
static P<u8> Thread_ScalarDelete(P<u8> self, u8 flags) {
    u32 handle = *P<u32>(self + 0x40c);
    *P<u32>(self.a) = 0x00479168;
    if (handle) {
        call_import(CloseHandle, handle);
        *P<u32>(self + 0x40c) = 0;
        self[0x418] = 0;
    }
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00461640, Thread_ScalarDelete);

// 00461690: destructor body: vtable, closes the handle and clears handle and flag.
static void Thread_Dtor(P<u8> self) {
    u32 handle = *P<u32>(self + 0x40c);
    *P<u32>(self.a) = 0x00479168;
    if (handle) {
        call_import(CloseHandle, handle);
        *P<u32>(self + 0x40c) = 0;
        self[0x418] = 0;
    }
}
DECOMP_THISCALL(0x00461690, Thread_Dtor);

// DROPPED (STAND-IN): a function the original's linker dropped stood between 0045fbd0
// and 004616c0. Evidence: the import names lie in the exe in the order LINK met them: lstrlenA (0045fbed),
// WaitForSingleObject, SetThreadPriority; 004616c0 calls WaitForSingleObject before SetThreadPriority, so VC5
// lists SetThreadPriority first (a function's names come in reverse order of use) unless an earlier function
// listed WaitForSingleObject. INFERRED: what it did.
#ifndef __clang__  // context only (VC5): dropped by the linker, only the name it lists counts
void Dropped_004616c0(u32 thread) {
    call_import(0x00477140, thread, 0xffffffffu);
}
#endif
static const u32 WaitForSingleObject = 0x00477140;
static const u32 SetThreadPriority = 0x00477144;

// 004616c0: sets the thread's priority, when it is still running. (The goto form
// is what the original's code layout needs; the running test is the same as 00461710.)
static u32 Thread_SetPriority(P<u8> self, u32 priority) {
    bool running;
    if (*P<u32>(self + 0x40c)) {
        if (call_import(WaitForSingleObject, *P<u32>(self + 0x40c), 0u) == 0x102) goto yes;
        self[0x418] = 0;
    }
    running = false;
    goto done;
yes:
    running = true;
done:
    if (!running) return 0;
    return call_import(SetThreadPriority, *P<u32>(self + 0x40c), priority);
}
DECOMP_THISCALL(0x004616c0, Thread_SetPriority);

// 00461710: is the thread still running? (waiting on it with no timeout times out.) When it has
// ended, clears the running flag.
static bool Thread_IsRunning(P<u8> self) {
    u32 handle = *P<u32>(self + 0x40c);
    if (handle) {
        if (call_import(WaitForSingleObject, handle, 0u) == 0x102) return true;
        self[0x418] = 0;
    }
    return false;
}
DECOMP_THISCALL(0x00461710, Thread_IsRunning);
static const u32 ResumeThread = 0x00477148;

// 00461740: resumes the thread when it is still running and was marked suspended (flag +418h), then clears the flag.
static void Thread_Resume(P<u8> self) {
    bool running;
    if (*P<u32>(self + 0x40c)) {
        if (call_import(WaitForSingleObject, *P<u32>(self + 0x40c), 0u) == 0x102) goto yes;
        self[0x418] = 0;
    }
    running = false;
    goto done;
yes:
    running = true;
done:
    if (running && self[0x418]) {
        call_import(ResumeThread, *P<u32>(self + 0x40c));
        self[0x418] = 0;
    }
}
DECOMP_THISCALL(0x00461740, Thread_Resume);

// Is the worker thread (handle at +40Ch) still running? Clears the flag at +418h once it ended.
static inline bool Worker_Running(u32 self) {
    if (*P<u32>(self + 0x40c) != 0) {
        if (call_import(0x00477140, *P<u32>(self + 0x40c), 0u) == 0x102) return true;
        *P<u8>(self + 0x418) = 0;
    }
    return false;
}

// 00461790: starts the worker thread (00468870 with the thread function 00461890 and the object)
// with the two arguments kept at +410h and +414h. If one is already running it records the message
// "Thread already active" at +8 and returns -21 (also stored at +4). Otherwise closes the old
// handle; returns 1 on success, or -22 with the message "CreateThread failed".
static u32 Worker_Start(P<u8> self, u32 a, u32 b) {
    if (Worker_Running(self.a)) {
        str_copy(self + 8, 0x004818fcu);
        *P<u32>(self + 4) = 0xffffffeb;
        return 0xffffffeb;
    }
    if (*P<u32>(self + 0x40c) != 0) {
        call_import(0x004770a0, *P<u32>(self + 0x40c));
        *P<u32>(self + 0x40c) = 0;
        *P<u8>(self + 0x418) = 0;
    }
    *P<u32>(self + 0x414) = b;
    *P<u32>(self + 0x410) = a;
    *P<u32>(self + 0x40c) = rt_call(0x00468870, 0u, 0u, 0x00461890u, self.a, 0u, self + 0x408);
    if (*P<u32>(self + 0x40c) == 0) {
        str_copy(self + 8, 0x004818e4u);
        return 0xffffffea;
    }
    return 1;
}
DECOMP_THISCALL(0x00461790, Worker_Start);

// 00461890: runs the thread's entry function with its argument, then ends the thread (004689a0 with 0).
static u32 Thread_Entry(P<u8> self) {
#ifdef __clang__
    call_fn<u32>(*P<u32>(self + 0x410), *P<u32>(self + 0x414));  // the port: an address in the emulated program
#else
    ((void (*)(u32))*P<u32>(self + 0x410))(*P<u32>(self + 0x414));
#endif
    rt_call(0x004689a0, 0u);
    return 0;
}
DECOMP_STDCALL(0x00461890, Thread_Entry);
