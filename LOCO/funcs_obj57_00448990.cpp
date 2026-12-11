// obj57_00448990: object 57 of the game code, functions 00448990..00448c90; where it starts: stand-in (config/files.tsv)
#include "decomp/decomp.h"

// 00448990: stores the owner at +4, sets the vtable (00478278), builds the wave file name
// "%s%s.wav" at +18h when a name is given, then runs 00448a70.
static P<u32> Sound_Init(P<u32> self, u32 owner, u32 name) {
    self[1] = owner;
    self[0] = 0x478278;
    if (name != 0) rt_call(0x00466d60, self + 6, 0x0047ef38u, 0x004a99c8u, name);
    call_this(0x00448a70, self);
    return self;
}
DECOMP_THISCALL(0x00448990, Sound_Init);

// 004489d0: scalar-deleting destructor (vtable 00478278): releases the object at +0Ch
// (method 48h, then deletes it through slot 8) and clears the flag at +9.
static P<u32> Sound_Destroy(P<u32> self, u8 flags) {
    P<u32> sub = self[3];
    self[0] = 0x478278;
    if (sub.a != 0) {
        u32 slot = *P<u32>(sub) + 0x48;
        call_import(slot, sub);
        P<u32> again = self[3];
        u32 slot2 = *P<u32>(again) + 8;
        call_import(slot2, again);
        self[3] = 0;
    }
    *P<u8>(self.a + 9) = 0;
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004489d0, Sound_Destroy);

// 00448a20: constructor of the class with vtable 00478278: its setup (00448a70), -1 at +4, and the
// name (when given) copied to +18h.
static P<u8> Obj478278_Construct(P<u8> self, P<u8> name) {
    *P<u32>(self) = 0x00478278;
    call_this(0x00448a70, self);
    *P<u32>(self + 4) = 0xffffffff;
    if (name != 0) str_copy(self + 0x18, name);
    return self;
}
DECOMP_THISCALL(0x00448a20, Obj478278_Construct);

static inline bool Archive_IsOpen() { return G<u32>(0x00485600) != 0; }

struct ResourceFile {  // a resource file object: its name and the state of its last read
    u32 vtbl;
    u32 pad4;
    u8 open;  // +8
    u8 missing;  // +9: set when read, or when no file of that name exists
    u8 padA[2];
    u32 data;  // +Ch
    u32 size;  // +10h
    u32 used;  // +14h
    char name[0x108];  // +18h
    u32 count;  // +120h
    s32 current;  // +124h
    u8 ready;  // +128h
};

// 00448a70: resets the file object and reads "<name without its 3-letter extension>" + 0047EF44
// (virtual slot 4): from the open archive (the path after the dir 004A99C8; 0045cd00, a reader
// 00464490 deleted after) or else from disk through an ifstream (open 00463aa0, close 00463b10).
// Unread, a name with no file (GetFileAttributes fails) counts as done.
static void ResourceFile_Read(P<ResourceFile> self) {
    StackBuf size(4);
    LocalObjectV file(0x5c, 0xc, 0x00463890, 0x00463a80, 0x00464620);
    StackBuf path(0x108);
    StackBuf entry_name(0x108);
    self->count = 0;
    self->current = -1;
    self->size = 0;
    self->used = 0;
    self->ready = 0;
    self->open = 0;
    self->data = 0;
    self->missing = 0;
    str_copy(path.a, (u32)self + 0x18);
    *P<u8>(path.a + str_len(path.a) - 3) = 0;
    str_cat(path.a, 0x0047ef44u);
    if (Archive_IsOpen()) {
        str_copy(entry_name.a, path.a + str_len(0x004a99c8u));
        u32 entry = call_this(0x0045cd00, 0x00485600u, entry_name.a, size.a);
        if (entry != 0) {
            u32 r = new_object(0x5c, 0x00464490, entry, *P<u32>(size.a), 1u);
            if (r != 0) {
                self->missing = call_virtual<u8>(self, 4, r);
                call_virtual(r + *P<u32>(*P<u32>(r) + 4), 0, 1u);
            }
            rt_call(0x00466c70, entry);
        }
    }
    if (self->missing == 0) {
        call_this(0x00463aa0, file.a, path.a, 0x20u, G<u32>(0x00479190));
        if (*P<s32>(*P<u32>(*P<u32>(*P<u32>(file.a) + 4) + file.a + 4) + 0x4c) != -1) {
            self->missing = call_virtual<u8>(self, 4, file.a);
            call_this(0x00463b10, file.a);
        }
    }
    if (self->missing != 1) {
        if (call_import(0x0047709c, path.a) == -1) self->missing = 1;
    }
}
DECOMP_THISCALL(0x00448a70, ResourceFile_Read);

// 00448c90: reads "name value" entries from the stream until it reports end (bit 1) or an
// error (bit 4): MaxInstances goes to +124h (00464f70), ResourceReplayDelay to +10h (004646c0)
// and Global sets the byte at +128h. Returns false if the stream was already bad.
static bool Config_ReadEntries(P<u8> self, P<u8> stream) {
    StackBuf word(0x108);
    bool more = false;
    if ((*P<u32>(*P<u32>(*P<u32>(stream) + 4) + stream.a + 8) & 4) == 0) {
        more = true;
        if ((more & *P<u32>(*P<u32>(*P<u32>(stream) + 4) + stream.a + 8)) == 0) {
            do {
                call_this(0x004649f0, stream, word.a);
                if (rt_call(0x00471480, word.a, 0x0047e804u) == 0) {
                    call_this(0x00464f70, stream, self + 0x124);
                } else if (rt_call(0x00471480, word.a, 0x0047ef50u) == 0) {
                    call_this(0x004646c0, stream, self + 0x10);
                } else if (rt_call(0x00471480, word.a, 0x0047ef48u) == 0) {
                    *P<u8>(self + 0x128) = more;
                }
                *P<u8>(word.a) = 0;
            } while ((*P<u8>(*P<u32>(*P<u32>(stream) + 4) + stream.a + 8) & more) == 0);
        }
    }
    return more;
}
DECOMP_THISCALL(0x00448c90, Config_ReadEntries);
