// obj59_004493a0: object 59 of the game code, functions 004493a0..004493f0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 004493a0: constructor of a lock object (vtable 004782A4): initializes the critical section at +4.
static P<u32> Lock_Init(P<u32> self) {
    self[0] = 0x4782a4;
    call_import(0x0047710c, self + 1);
    return self;
}
DECOMP_THISCALL(0x004493a0, Lock_Init);

// 004493c0: scalar-deleting destructor of the lock object: deletes the critical section.
static P<u32> Lock_Destroy(P<u32> self, u8 flags) {
    self[0] = 0x4782a4;
    call_import(0x00477110, self + 1);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004493c0, Lock_Destroy);

// 004493f0: the lock object's destructor body.
static void Lock_Free(P<u32> self) {
    self[0] = 0x4782a4;
    call_import(0x00477110, self + 1);
}
DECOMP_THISCALL(0x004493f0, Lock_Free);
