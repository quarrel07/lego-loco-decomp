// obj72_00452e10: object 72 of the game code, functions 00452e10..00453320; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"
#pragma pack(1)
struct User452 {  // a player record: the name (text) at +06h, an id number at +18h
    u32 vtable;
    u16 kind;           // +04h
    u8 name[14];        // +06h
    u32 f14;            // +14h
    u32 number;         // +18h
    u32 f1c;            // +1Ch
    u8 pad20[0x120 - 0x20];
    u8 known;           // +120h
};
#pragma pack()

static const u32 GetUserNameA = 0x00477014;   // import table slot

// 00452e10: constructor of the player record: the name comes from LOCO.INI (004A9EEC, 0047E734/3C),
// else the Windows user name, else "LEGO LOCO"; when it differs from the stored one, the name is
// stored, the old state dropped (00401680) and the record looked up (004530C0): not found, it
// gets the next id (CLIENT/NextId in the ini, wrapping at 1000).
static P<User452> User452_Construct(P<User452> self) {
    StackBuf size(4);
    StackBuf name(16);
    *P<u32>(self) = 0x004784c0;
    self->kind = 0x66;
    self->name[0] = 0;
    self->f14 = 0;
    self->number = 0;
    self->f1c = 0;
    self->known = 0;
    *P<u32>(size.a) = 0xd;
    call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047e734u, 0x0047e73cu, 0x004851d0u, name.a, 0xdu);
    if (*P<u8>(name.a) == 0) {
        call_import(GetUserNameA, name.a, size.a);
        if (*P<u8>(name.a) == 0) str_copy(name.a, 0x0047e1c0u);
    }
    if (str_cmp((u32)self + 6, name.a) != 0) {
        str_copy((u32)self + 6, name.a);
        if (G<u32>(0x004fd3b4) != 0) call_this(0x00401680, G<u32>(0x004fd3b4));
        if (!call_this<bool>(0x004530c0, self)) {
            s32 id = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047f08cu, 0x0047f094u, 0u);
            if (id > 999) id = 1;
            call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047f08cu, 0x0047f094u, id + 1);
            self->number = id;
            self->known = 1;
        } else {
            self->known = 0;
        }
        if (G<u32>(0x004aa4a8) != 0) {
            call_this(0x0041a0e0, G<u32>(0x004fd380));
            call_this(0x00445170, G<u32>(0x004fd3b0));
        }
    }
    return self;
}
DECOMP_THISCALL(0x00452e10, User452_Construct);

// 00452fa0: the same with vtable 004784c0.
static P<u32> ScalarDelete_4784c0(P<u32> self, u8 flags) {
    self[0] = 0x004784c0;
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00452fa0, ScalarDelete_4784c0);

// 00452fc0: renames the player (name at +6) when the name differs: tells the table
// 004FD3B4 (00401680); unless 004530c0 finds the player, it takes the next number from
// the counter 47F08C/47F094 of 004A9EEC (wrapping above 999 to 1), stores it at +18h and
// sets the "new" flag at +120h (cleared otherwise); then, with a game loaded
// (004AA4A8), refreshes 004FD380 (0041a0e0) and 004FD3B0 (00445170).
static void Player_Rename(P<u8> self, u32 name) {
    if (str_cmp(self + 6, name) != 0) {
        str_copy(self + 6, name);
        if (G<u32>(0x004fd3b4)) call_this(0x00401680, G<u32>(0x004fd3b4));
        if (!call_this<bool>(0x004530c0, self)) {
            s32 n = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047f08cu, 0x0047f094u, 0u);
            if (n > 999) n = 1;
            call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047f08cu, 0x0047f094u, n + 1);
            *P<s32>(self + 0x18) = n;
            *P<u8>(self + 0x120) = 1;
        } else {
            *P<u8>(self + 0x120) = 0;
        }
        if (G<u32>(0x004aa4a8)) {
            call_this(0x0041a0e0, G<u32>(0x004fd380));
            call_this(0x00445170, G<u32>(0x004fd3b0));
        }
    }
}
DECOMP_THISCALL(0x00452fc0, Player_Rename);

struct Profile {
    u8 pad0[4];
    u16 magic;
    u8 name[0x14 - 6];
    u32 f14, f18, f1c;
};

// 004530c0: loads the profile record (120h bytes, from the file named by the profile's name; wsprintf
// 0047F09C with the folder 004A99C8): false when the file is missing or short. When its marker (+4)
// is not 66h, the record is reset (marker 66h, the name kept, +14h/+18h/+1Ch cleared) and given the
// next free profile number from the [..] counter (000-3E7, wrapping to 1; stored back as n+1), and
// written out to the file of its name.
static bool Profile_Load(P<Profile> self) {
    StackBuf saved(0x10);
    // STAND-IN (not the original's form): the WriteFile and ReadFile byte counts as one 8-byte buffer
    // (written at +0, read at +4); as two buffers the compiler puts written below saved.
    StackBuf io(8);
    StackBuf path1(0x504);
    StackBuf path2(0x504);
    str_copy(saved.a, P<u8>(&self->name[0]));
    P<u16> head = P<u16>(&self->magic);
    *head = 0x66;
    self->name[0] = 0;
    self->f14 = 0;
    self->f18 = 0;
    self->f1c = 0;
    str_copy(P<u8>(&self->name[0]), saved.a);
    call_import(0x00477370, path1.a, 0x0047f09cu, 0x004a99c8u, saved.a);
    u32 file = call_import(0x004770b4, path1.a, 0x80000000u, 1u, 0u, 3u, 0x8000000u, 0u);
    if (file == (u32)-1) return false;
    if (call_import(0x004770bc, file, head, 0x120u, io.a + 4, 0u) == 0) {
        call_import(0x004770a0, file);
        return false;
    }
    call_import(0x004770a0, file);
    if (*head != 0x66) {
        *head = 0x66;
        self->name[0] = 0;
        self->f14 = 0;
        self->f18 = 0;
        self->f1c = 0;
        str_copy(P<u8>(&self->name[0]), saved.a);
        s32 n = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047f08cu, 0x0047f094u, 0u);
        if (n > 999) n = 1;
        call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047f08cu, 0x0047f094u, n + 1);
        self->f18 = n;
        call_import(0x00477370, path2.a, 0x0047f09cu, 0x004a99c8u, P<u8>(&self->name[0]));
        u32 out = call_import(0x004770b4, path2.a, 0x40000000u, 1u, 0u, 2u, 0x8000000u, 0u);
        if (out != (u32)-1) {
            if (call_import(0x004770a4, out, head, 0x120u, io.a, 0u) != 0) call_import(0x004770a0, out);
            else call_import(0x004770a0, out);
        }
    }
    return true;
}
DECOMP_THISCALL(0x004530c0, Profile_Load);
static const u32 wsprintfA = 0x00477370;
static const u32 CreateFileA = 0x004770b4;
static const u32 WriteFile = 0x004770a4;
static const u32 CloseHandle = 0x004770a0;

// 004532a0: writes the 120h bytes at +4 to a file whose path is built from a
// global string (004a99c8), the name at +6 and a format string (0047f09c).
static void Save_WriteFile(P<u8> self) {
    StackBuf path(1284);
    u32 written;
    call_import(wsprintfA, path.a, 0x0047f09cu, 0x004a99c8u, self + 6);
    u32 file = call_import(CreateFileA, path.a, 0x40000000u, 1u, 0u, 2u, 0x8000000u, 0u);
    if (file != 0xffffffff) {
        if (call_import(WriteFile, file, self + 4, 0x120u, PARAM_ADDR(written, 0), 0u)) {
            call_import(CloseHandle, file);
        } else {
            call_import(CloseHandle, file);
        }
    }
}
DECOMP_THISCALL(0x004532a0, Save_WriteFile);

struct SaveSlot {
    u8 pad00[4];
    u8 data[2];  // 4: the 120h bytes saved start here
    u8 name[0x12];  // 6
    s32 group;  // 18
    s32 counter;  // 1C
    u8 text[0x20];  // 20
};
// 00453320: builds the name text "%03d%04d" at +20h from the counters at +18h and +1Ch, steps the
// counter at +1Ch (wraps to 0 past 9999), then saves the 120h bytes at +4 to a file whose path
// is made from a global string (004a99c8) and the name at +6. Returns the text at +20h.
static P<u8> Save_NextName(P<SaveSlot> self) {
    StackBuf written(4);
    StackBuf path(1284);
    call_import(0x00477370, P<u8>(&self->text[0]), 0x0047f0a8u, self->group, self->counter);
    if (++self->counter > 9999) self->counter = 0;
    call_import(0x00477370, path.a, 0x0047f09cu, 0x004a99c8u, P<u8>(&self->name[0]));
    u32 file = call_import(0x004770b4, path.a, 0x40000000u, 1u, 0u, 2u, 0x8000000u, 0u);
    if (file != 0xffffffff) {
        // Both arms close the file: the compiler merges them and keeps only the test of the result.
        if (call_import(0x004770a4, file, P<u8>(&self->data[0]), 0x120u, written.a, 0u) != 0)
            call_import(0x004770a0, file);
        else
            call_import(0x004770a0, file);
    }
    return P<u8>(&self->text[0]);
}
DECOMP_THISCALL(0x00453320, Save_NextName);
