// obj46_00440c60: object 46 of the game code, functions 00440c60..00440d00; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

// 00440c60: constructor (vtable 004781cc): sets the defaults, then runs 00440d00.
static P<u8> Ctor_4781cc(P<u8> self) {
    *P<u32>(self.a) = 0x004781cc;
    *P<u32>(self.a + 0x10) = 0;
    *P<u16>(self.a + 0x4) = 0x6a;
    *P<u8>(self.a + 0x18) = 0;
    *P<u32>(self.a + 0x1c) = 4;
    *P<u32>(self.a + 0x20) = 2;
    *P<u32>(self.a + 0xac) = 2;
    *P<u8>(self.a + 0x24) = 0;
    *P<u32>(self.a + 0x28) = 4;
    *P<u8>(self.a + 0x2c) = 0;
    *P<u8>(self.a + 0x6c) = 0;
    *P<u8>(self.a + 0x6) = 0;
    *P<u8>(self.a + 0x7) = 1;
    *P<u8>(self.a + 0x8) = 0;
    *P<u32>(self.a + 0xc) = 0x1e;
    call_this(0x00440d00, self);
    return self;
}
DECOMP_CONSTRUCTOR(0x00440c60, Ctor_4781cc);

// 00440cc0: scalar deleting destructor (vtable 004781cc): frees the chain at +10h
// (next at +0), then the object when flag bit 0 is set.
static P<u32> ChainHolder_Delete(P<u32> self, u8 flags) {
    P<u32> n = self[4];
    self[0] = 0x004781cc;
    while (n != 0) {
        self[4] = n[0];
        rt_call(0x00465cd0, n);
        n = self[4];
    }
    if ((flags & 1) != 0) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00440cc0, ChainHolder_Delete);

struct NetSettings {
    u8 pad0[4];
    u16 version;  // +4: 6Ah when the file is current
    u8 loaded;  // +6
    u8 b7;  // +7
    u8 b8;  // +8
    u8 pad9[3];
    u32 dword_c;  // +Ch
    u32 kept;  // +10h: not part of the file contents
    u8 pad14[4];
    u8 b18;  // +18h
    u8 pad19[3];
    u32 d1c;  // +1Ch
    u32 d20;  // +20h
    u8 b24;  // +24h
    u8 pad25[3];
    u32 d28;  // +28h
    u8 b2c;  // +2Ch
    u8 pad2d[0x6c - 0x2d];
    u8 b6c;  // +6Ch
    u8 pad6d[0xac - 0x6d];
    u32 dac;  // +ACh
};

// 00440d00: reads the 0ACh bytes at +4 from "<folder>NetSettings.dat" (0047EB74): +6 says it was
// read with the current version (6Ah); an older file is replaced with the defaults (+0Ch = 30) and
// written back. The dword at +10h is kept as it was.
static void NetSettings_Load(P<NetSettings> self) {
    StackBuf path(0x504);
    *P<u8>(path.a) = G<u8>(0x004851d0);
    mem_set(path.a + 1, 0, 0x503);
    StackVar<u32> count;
    StackVar<u32> written;
    *P<u32>(count.a) = 0;
    u32 old_kept = self->kept;
    self->kept = 0;
    self->loaded = 0;
    call_import(0x00477370, path.a, 0x0047e8a0u, 0x004a99c8u, 0x0047eb74u);
    u32 h = call_import(0x004770b4, path.a, 0x80000000u, 1u, 0u, 3u, 0x8000000u, 0u);
    if (h != 0xffffffff) {
        if (!call_import(0x004770bc, h, P<u16>(&self->version), 0xacu, count.a, 0u)) {
            call_import(0x004770a0, h);
            return;
        }
        call_import(0x004770a0, h);
        if (self->version != 0x6a) {
            StackBuf path2(0x504);
            self->version = 0x6a;
            self->b18 = 0;
            self->d1c = 4;
            self->d20 = 2;
            self->b24 = 0;
            self->d28 = 4;
            self->b2c = 0;
            self->b6c = 0;
            self->dac = 2;
            self->b7 = 1;
            self->b8 = 0;
            self->dword_c = 0x1e;
            self->loaded = 0;
            call_import(0x00477370, path2.a, 0x0047e8a0u, 0x004a99c8u, 0x0047eb74u);
            u32 w = call_import(0x004770b4, path2.a, 0x40000000u, 1u, 0u, 2u, 0x8000000u, 0u);
            if (w != 0xffffffff) {
                if (!call_import(0x004770a4, w, P<u16>(&self->version), 0xacu, written.a, 0u)) call_import(0x004770a0, w);
                else call_import(0x004770a0, w);
            }
        } else {
            self->loaded = 1;
        }
        self->kept = old_kept;
    }
}
DECOMP_THISCALL(0x00440d00, NetSettings_Load);
