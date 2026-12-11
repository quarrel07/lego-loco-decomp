// obj83_0045ee60: object 83 of the game code, functions 0045ee60..004611b0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 0045ee60: can the file named "<drive letter>:\" (template at 00481214, first character
// replaced by *drive) be opened for read and write? Closes it again. Takes one stack argument.
static bool Drive_CanOpen(P<u8> drive) {
    StackBuf path(8);
    bool ok;
    *P<u32>(path.a) = G<u32>(0x00481214);
    *P<u8>(path.a + 4) = G<u8>(0x00481218);
    *P<u8>(path.a + 3) = *drive;
    u32 h = call_import(0x004770b4, path.a, 0xc0000000u, 0u, 0u, 3u, 0u, 0u);
    if (h == 0xffffffff) {
        ok = false;
    } else {
        ok = true;
        call_import(0x004770a0, h);
    }
    return ok;
}
DECOMP_STDCALL(0x0045ee60, Drive_CanOpen);

struct LobbyObj {
    u8 pad0000[0xd48];
    s32 hr;  // D48
    u8 pad0d4c[0x24];
    u8 done;  // D70
    u8 pad0d71[0x813];
    u32 dp;  // 1584
    u32 lobby;  // 1588
    u8 pad158c[0x54];
    u32 handler;  // 15E0
};
// 0045eec0: makes the lobby's session (DirectPlay, +1584h; +1588h receives the second interface): done
// (false) when +1588h is set; creates the object for the 4-dword id at 00478FD8, asks it for the interface
// 00478F88 and drops the first; reads the size of that interface's data (slot 48h), allocates and locks
// memory for it, reads it, then hands it to the object at +15E0h (slot 14h with the callback 0045FBD0). The
// memory is freed and the interface released (slot 8) on every way out; true when +0D70h got set.
static bool Lobby_Open(P<LobbyObj> self) {
    u32 id[4];
    u32 size;
    if (self->lobby != 0) return false;
    id[0] = G<u32>(0x00478fd8);
    id[1] = G<u32>(0x00478fdc);
    id[2] = G<u32>(0x00478fe0);
    id[3] = G<u32>(0x00478fe4);
    s32 r = rt_call(0x004637d8, PARAM_ADDR(id, 0), P<u32>(&self->dp), 0u);
    self->hr = r;
    if (r != 0) return false;
    r = call_iface(self->dp, 0, 0x00478f88u, P<u32>(&self->lobby));
    self->hr = r;
    if (r != 0) {
        call_iface(self->dp, 8);
        self->dp = 0;
        return false;
    }
    call_iface(self->dp, 8);
    self->dp = 0;
    call_iface(self->lobby, 0x48, 0u, 0u, PARAM_ADDR(size, 0));
    u32 mem = call_import(0x00477134, call_import(0x00477138, 0x42u, size));
    r = call_iface(self->lobby, 0x48, 0u, mem, PARAM_ADDR(size, 0));
    self->hr = r;
    if (r != 0) {
        if (mem != 0) {
            call_import(0x0047712c, call_import(0x00477130, mem));
            call_import(0x00477128, call_import(0x00477130, mem));
        }
        call_iface(self->lobby, 8);
        self->lobby = 0;
        return false;
    }
    self->done = 0;
    r = call_iface(self->handler, 0x14, 0x0045fbd0u, mem, size, 0u);
    self->hr = r;
    if (r != 0) {
        if (mem != 0) {
            call_import(0x0047712c, call_import(0x00477130, mem));
            call_import(0x00477128, call_import(0x00477130, mem));
        }
        call_iface(self->lobby, 8);
        self->lobby = 0;
        return false;
    }
    if (mem != 0) {
        call_import(0x0047712c, call_import(0x00477130, mem));
        call_import(0x00477128, call_import(0x00477130, mem));
    }
    call_iface(self->lobby, 8);
    self->lobby = 0;
    return self->done != 0 ? true : false;
}
DECOMP_THISCALL(0x0045eec0, Lobby_Open);

// 0045f090: looks for sessions (named `name` when given, at most 128 characters): frees the
// earlier list (+D64h), sets up DirectPlay when needed (0045f390), fills the session
// description (size 50h, the GUID from 00479158) and enumerates the sessions (method 34h,
// callback 0045F2B0); while the result is 8877015Eh (still connecting) it runs the idle
// callback and retries every millisecond unless the connection is closing (then 0).
// Returns the session list.
struct NetSession {  // a found session (list at +D64h)
    u32 next;
    u32 data;  // +4: a global block
    u32 name;  // +8: malloc'd
};
struct NetFinder {  // the DirectPlay connection
    u8 p0;
    u8 closing;  // +1
    u8 pad2[0x498 - 2];
    u8 name[0x80];  // +498h: the session name to look for
    u8 pad518[0x938 - 0x518];
    u32 context;  // +938h
    u8 pad93c[0xd48 - 0x93c];
    s32 error;  // +D48h
    u32 idle;   // +D4Ch: called while waiting
    u8 padd50[0xd64 - 0xd50];
    P<NetSession> sessions;  // +D64h
    u8 padd68[0x1588 - 0xd68];
    u32 play;      // +1588h: the IDirectPlay interface
    u8 desc[0x18]; // +158Ch: DPSESSIONDESC (50h bytes)
    Rect guid;     // +15A4h: the application's GUID
    u8 pad15b4[0x15c0 - 0x15b4];
    u32 sessionName;  // +15C0h
};
// DECOMP_PLAIN
static u32 NetFinder_FindSessions(P<NetFinder> self, u32 name) {
    u32 next;
    P<NetFinder> finder = self;  // a second name for self: the next links are read through it
    self->name[0] = 0;
    if (name != 0) {
        if (str_len(name) < 0x80) {
            str_copy(P<u8>(&self->name[0]), name);
        } else {
            u8 c = *P<u8>(name + 0x80);
            *P<u8>(name + 0x80) = 0;
            str_copy(P<u8>(&self->name[0]), name);
            *P<u8>(name + 0x80) = c;
        }
    }
    if (self->closing == 0) {
        while (self->sessions != 0) {
            next = finder->sessions->next;
            if (self->sessions->name != 0) rt_call(0x00465cd0, self->sessions->name);
            if (self->sessions->data != 0) {
                call_import(0x0047712c, call_import(0x00477130, self->sessions->data));
                call_import(0x00477128, call_import(0x00477130, self->sessions->data));
                self->sessions->data = 0;
            }
            rt_call(0x00465cd0, self->sessions);
            self->sessions = next;
        }
    }
    if (self->play == 0 && !call_this<bool>(0x0045f390, self, 0u, 0u, 0u)) return 0;
    u32 desc = P<u8>(&self->desc[0]);
    mem_set(desc, 0, 0x50);
    *P<u32>(desc) = 0x50;
    self->guid = G<Rect>(0x00479158);
    u32 wanted = P<u8>(&self->name[0]);
    if (*P<u8>(wanted) != 0) self->sessionName = wanted;
    self->error = call_iface<s32>(self->play, 0x34, desc, 0u, 0x0045f2b0u, self->context, 0x81u);
    while (self->error == (s32)0x8877015e) {
        if (self->closing != 0) return 0;
        if (self->idle != 0) call_cdecl(self->idle);
        call_import(0x004770c4, 1u);
        self->error = call_iface<s32>(self->play, 0x34, desc, 0u, 0x0045f2b0u, self->context, 0x81u);
    }
    return self->sessions.a;
}
DECOMP_THISCALL(0x0045f090, NetFinder_FindSessions);

// 0045f2b0: with bit 1 of `flags` clear, pushes a new 0Ch-byte entry on the list at +D64h of the
// record in 0048525C: next at +0, a global block with the item's rectangle (+8h) at +4 and a copy
// of the item's string (+30h) at +8; returns 1. With the bit set: 1 only if the record's kind at
// +518h is 1 and the list is empty, else 0.
static u32 Item_PushOnList(P<u8> item, u32 unused, u8 flags, u32 unused2) {
    if ((flags & 1) != 0) {
        if (*P<u32>(G<u32>(0x0048525c) + 0x518) != 1 || *P<u32>(G<u32>(0x0048525c) + 0xd64) != 0) return 0;
    } else {
        P<u32> entry = rt_call(0x00465ce0, 0xcu);
        P<u8> copy = rt_call(0x00465ce0, str_len(*P<u32>(item + 0x30)) + 0x18);
        entry[2] = copy.a;
        str_copy(copy, *P<u32>(item + 0x30));
        u32 mem = call_import(0x00477138, 0x42u, 0x10u);
        P<u32> block = call_import(0x00477134, mem);
        *P<Rect>(block.a) = *P<Rect>(item + 8);
        entry[1] = block.a;
        entry[0] = *P<u32>(G<u32>(0x0048525c) + 0xd64);
        *P<u32>(G<u32>(0x0048525c) + 0xd64) = entry.a;
    }
    return 1;
}
DECOMP_STDCALL(0x0045f2b0, Item_PushOnList);

struct DpAddrElem {  // one element of a DirectPlay compound address: data type, size, data
    Rect type;
    u32 size;
    u32 data;
};
struct ComPortSetup {  // the serial setup at +1570h (port, speed, stop bits, parity, flow)
    u32 port;
    u32 speed;
    u32 stop;
    u32 parity;
    u32 flow;
};
#pragma pack(1)
struct DpSetup {
    u8 pad0[0x518];
    s32 provider;       // +518h: 1 modem, 2 TCP/IP, 3 serial, 4 IPX
    char address[0x91c - 0x51c];  // +51Ch: phone number, host address or port name
    u16 port;           // +91Ch
    u8 pad91e[0x934 - 0x91e];
    u32 x934;           // +934h
    u32 hwnd;           // +938h
    u8 pad93c[0xd48 - 0x93c];
    s32 result;         // +D48h
    u8 padd4c[0xd70 - 0xd4c];
    char modem[0x1570 - 0xd70];  // +D70h: the modem name the enumeration picks
    ComPortSetup com;   // +1570h
    u32 dp1;            // +1584h: the first IDirectPlay
    u32 dplay;          // +1588h: IDirectPlay3A
    u8 pad158c[0x15e0 - 0x158c];
    u32 lobby;          // +15E0h: IDirectPlayLobby2A
};
#pragma pack()

// 0045f390: sets up DirectPlay for a provider (1 modem, 2 TCP/IP, 3 serial, 4 IPX; 0 asks
// with dialog 7D0Ah) and its address text and port: creates DirectPlay for the provider's GUID,
// gets IDirectPlay3A (+1588h), builds the compound address through the lobby (+15E0h, slot 38h;
// the modem name from EnumAddress, slot 14h), recreates IDirectPlay3A (CoCreateInstance, else
// DirectPlayCreate again) and initializes the connection (slot 98h). Errors are shown through
// 0045ff30 and 00460ea0 and return false.
static bool DpSetup_Open(P<DpSetup> self, s32 provider, u32 address, s32 port) {
    Rect guid;
    u32 size;
    DpAddrElem elems[3];
    u32 addr_size;
    StackBuf text(200);
    StackBuf msg(0x400);
    StackBuf addr(0x1000);
    s32 count;
    if (self->dplay != 0) call_this(0x0045fc30, self);
    self->address[0] = 0;
    if (provider == 0) {
        self->provider = 0;
        self->address[0] = 0;
        self->x934 = 0;
        // The dialog result compared as a pointer (NULL): xor ecx,ecx; cmp eax,edi; setne cl.
        bool ok = P<u8>(call_import(0x00477274, 0u, 0x7d0au, self->hwnd, 0x00461020u, 0u)) != 0;
        if (!ok) return false;
    } else {
        self->provider = provider;
        if (address != 0) str_copy(P<char>(self->address), address);
        if (port != 0) self->port = (u16)port;
        else self->port = 0;
    }
    switch (self->provider) {
    case 1: guid = G<Rect>(0x00478fd8); break;
    case 2: guid = G<Rect>(0x00478fb8); break;
    case 4: guid = G<Rect>(0x00478fa8); break;
    case 3: guid = G<Rect>(0x00478fc8); break;
    default: return false;
    }
    self->result = call_fn<s32>(0x004637d8, &guid, P<u32>(&self->dp1), 0u);
    if (self->result != 0) {
        call_this(0x0045ff30, self, text.a, self->result);
        call_import(0x00477370, msg.a, 0x004813acu, text.a);
        call_this(0x00460ea0, self, 0u, msg.a);
        return false;
    }
    self->result = call_iface(self->dp1, 0, 0x00478f88u, P<u32>(&self->dplay));
    if (self->result != 0) {
        call_this(0x0045ff30, self, text.a, self->result);
        call_import(0x00477370, msg.a, 0x00481374u, text.a);
        call_this(0x00460ea0, self, 0u, msg.a);
        return false;
    }
    call_iface(self->dp1, 8);
    self->dp1 = 0;
    switch (self->provider) {
    case 1: {
        elems[0].type = G<Rect>(0x004790b8);
        elems[0].data = 0x00478fd8;
        elems[0].size = 0x10;
        call_iface(self->dplay, 0x48, 0u, 0u, &size);
        u32 mem = call_import(0x00477134, call_import(0x00477138, 0x42u, size));
        self->result = call_iface(self->dplay, 0x48, 0u, mem, &size);
        if (self->result != 0) {
            if (mem != 0) {
                call_import(0x0047712c, call_import(0x00477130, mem));
                call_import(0x00477128, call_import(0x00477130, mem));
            }
            call_this(0x0045ff30, self, text.a, self->result);
            call_import(0x00477370, msg.a, 0x00481344u, text.a);
            call_this(0x00460ea0, self, 0u, msg.a);
            return false;
        }
        self->modem[0] = 0;
        self->result = call_iface(self->lobby, 0x14, 0x0045fbd0u, mem, size, 0u);
        if (self->result != 0) {
            if (mem != 0) {
                call_import(0x0047712c, call_import(0x00477130, mem));
                call_import(0x00477128, call_import(0x00477130, mem));
            }
            call_this(0x0045ff30, self, text.a, self->result);
            call_import(0x00477370, msg.a, 0x00481310u, text.a);
            call_this(0x00460ea0, self, 0u, msg.a);
            return false;
        }
        if (mem != 0) {
            call_import(0x0047712c, call_import(0x00477130, mem));
            call_import(0x00477128, call_import(0x00477130, mem));
        }
        elems[1].type = G<Rect>(0x004790f8);
        elems[1].data = P<char>(self->modem);
        elems[1].size = str_len(P<char>(self->modem)) + 1;
        elems[2].type = G<Rect>(0x004790d8);
        elems[2].data = P<char>(self->address);
        elems[2].size = str_len(P<char>(self->address)) + 1;
        count = 3;
        break;
    }
    case 4:
        elems[0].type = G<Rect>(0x004790b8);
        elems[0].size = 0x10;
        elems[0].data = 0x00478fa8;
        count = 1;
        break;
    case 2:
        elems[0].type = G<Rect>(0x004790b8);
        elems[1].type = G<Rect>(0x00479118);
        elems[0].size = 0x10;
        elems[0].data = 0x00478fb8;
        elems[1].data = P<char>(self->address);
        elems[1].size = str_len(P<char>(self->address)) + 1;
        count = 2;
        if (self->port != 0) {
            elems[2].type = G<Rect>(0x00479138);
            elems[2].size = 2;
            elems[2].data = P<u16>(&self->port);
            count = 3;
        }
        break;
    case 3:
        elems[0].type = G<Rect>(0x004790b8);
        elems[0].size = 0x10;
        elems[0].data = 0x00478fc8;
        count = 1;
        if (str_len(P<char>(self->address)) != 0) {
            elems[1].type = G<Rect>(0x00479148);
            mem_set(P<ComPortSetup>(&self->com), 0, 0x14);
            self->com.port = rt_call(0x00466390, P<char>(self->address));
            if (self->com.port < 1 || self->com.port > 4) self->com.port = 0;
            self->com.speed = 0x9600;
            self->com.stop = 0;
            self->com.parity = 0;
            self->com.flow = 2;
            count = 2;
            elems[1].data = P<ComPortSetup>(&self->com);
            elems[1].size = 0x14;
        }
        break;
    default:
        goto fail;
    }
    addr_size = 0x1000;
    self->result = call_iface(self->lobby, 0x38, &elems[0], count, addr.a, &addr_size);
    if (self->result != 0) {
        call_this(0x0045ff30, self, text.a, self->result);
        call_import(0x00477370, msg.a, 0x004812d4u, text.a);
        call_this(0x00460ea0, self, 0u, msg.a);
    fail:
        call_this(0x0045fc30, self);
        return false;
    }
    call_iface(self->dplay, 8);
    self->dplay = 0;
    self->result = call_import(0x004773d4, 0x00478f98u, 0u, 1u, 0x00478f88u, P<u32>(&self->dplay));
    if (self->result != 0) {
        guid = G<Rect>(0x00479170);
        self->result = call_fn<s32>(0x004637d8, &guid, P<u32>(&self->dp1), 0u);
        if (self->result != 0) {
            call_this(0x0045ff30, self, text.a, self->result);
            call_import(0x00477370, msg.a, 0x0048129cu, text.a);
            call_this(0x00460ea0, self, 0u, msg.a);
            return false;
        }
        self->result = call_iface(self->dp1, 0, 0x00478f88u, P<u32>(&self->dplay));
        if (self->result != 0) {
            call_this(0x0045ff30, self, text.a, self->result);
            call_import(0x00477370, msg.a, 0x0048125cu, text.a);
            call_this(0x00460ea0, self, 0u, msg.a);
            return false;
        }
        call_iface(self->dp1, 8);
        self->dp1 = 0;
    }
    self->result = call_iface(self->dplay, 0x98, addr.a, 0u);
    if (self->result != 0) {
        call_this(0x0045ff30, self, text.a, self->result);
        call_import(0x00477370, msg.a, 0x0048121cu, text.a);
        call_this(0x00460ea0, self, 0u, msg.a);
        goto fail;
    }
    return true;
}
DECOMP_THISCALL(0x0045f390, DpSetup_Open);

// 0045fbd0: when the string at `first` is empty and `name` isn't, copies `name` to +0D70h of the
// object at 0048525C; returns 0 if so, else 1.
static u32 Name_StoreIfFirstEmpty(P<u8> first, u32 unused, P<u8> name, u32 unused2) {
    if (mem_cmp(first, 0x004790f8u, 0x10u) == 0) {
        if (call_import(0x0047713c, name) != 0) {
            str_copy(G<u32>(0x0048525c) + 0xd70, name);
            return 0;
        }
    }
    return 1;
}
DECOMP_STDCALL(0x0045fbd0, Name_StoreIfFirstEmpty);

// 0045fc30: releases the lobby's buffers: the global block at +92Ch (unless the flag at +930h is
// set), the session interface at +1588h (slot CCh with 0, 0, then slot 10h and slot 8; cleared),
// the two entry lists at +D64h (each entry: next at +0, a global block at +4, a text at +8) and
// +D68h (next, -, text), and clears the flags and counters.
struct LobbyEntry {  // an entry of the lobby's lists: next, a global block, a text
    u32 next;
    u32 block;
    u32 text;
};
struct LobbyFree {
    u8 pad_0[0x18];
    u8 f18;
    u8 pad_19[0x3ff];
    u8 f418;
    u8 pad_419[0xff];
    u32 f518;
    u8 f51c;
    u8 pad_51d[0x403];
    u32 f920;
    u8 pad_924[0x8];
    u32 block;
    u8 keep;
    u8 pad_931[0x3];
    u32 f934;
    u8 pad_938[0x418];
    u8 fd50;
    u8 pad_d51[0x13];
    P<LobbyEntry> list1;
    P<LobbyEntry> list2;
    u8 pad_d6c[0x81c];
    u32 session;
};
// DECOMP_PLAIN
static void Lobby_FreeAll(P<LobbyFree> self) {
    u32 next;
    P<LobbyFree> lobby = self;  // a second name for self: the next links are read through it (the original's register copy)
    if (self->block != 0 && self->keep == 0) {
        call_import(0x0047712c, call_import(0x00477130, self->block));
        call_import(0x00477128, call_import(0x00477130, self->block));
    }
    u32 session = self->session;
    self->keep = 0;
    self->block = 0;
    if (session != 0) {
        call_iface(session, 0xcc, 0u, 0u);
        call_iface(self->session, 0x10);
        call_iface(self->session, 8);
        self->session = 0;
    }
    while (self->list1 != 0) {
        next = lobby->list1->next;
        if (self->list1->text != 0) rt_call(0x00465cd0, self->list1->text);
        if (self->list1->block != 0) {
            call_import(0x0047712c, call_import(0x00477130, self->list1->block));
            call_import(0x00477128, call_import(0x00477130, self->list1->block));
            self->list1->block = 0;
        }
        rt_call(0x00465cd0, self->list1);
        self->list1 = next;
    }
    while (self->list2 != 0) {
        next = lobby->list2->next;
        if (self->list2->text != 0) rt_call(0x00465cd0, self->list2->text);
        rt_call(0x00465cd0, self->list2);
        self->list2 = next;
    }
    self->f18 = 0;
    self->f418 = 0;
    self->f518 = 0;
    self->f51c = 0;
    self->f920 = 0;
    self->f934 = 0;
    self->fd50 = 0;
}
DECOMP_THISCALL(0x0045fc30, Lobby_FreeAll);
struct SessionDesc {  // the 50h-byte description handed to the device's open-session call
    u32 size;  // +0 (50h)
    u32 flags;  // +4
    u8 pad0[0x18 - 8];
    Rect guid;  // +18h
    u32 owner;  // +28h
    u32 pad1;
    u32 name;  // +30h
    u32 password;  // +34h
};
struct SessionHost {  // a network host object: flags at +1 and +2, name at +18h, password at +498h, device at +1588h
    u8 pad0[1];
    u8 quit;  // +1
    u8 secure;  // +2
    u8 pad1[0x18 - 3];
    u8 name[0x498 - 0x18];  // +18h
    u8 password[0x920 - 0x498];  // +498h
    u32 owner;  // +920h
    u8 pad2[0xd48 - 0x924];
    s32 result;  // +0D48h
    u8 pad3[0xd50 - 0xd4c];
    u8 open;  // +0D50h
    u8 pad4[0x1588 - 0xd51];
    u32 device;  // +1588h
    SessionDesc desc;  // +158Ch
};

// Rect g_00479158_Rect;
// 0045fd80: opens a new session on the device at +1588h (slot 60h with the 50h-byte description
// at +158Ch: size, flags A040h (+4 when +2 is set), the 4 words at 00479158, owner, name, and the
// password when there is one), retrying every millisecond while it answers 8877015Eh (busy) and
// +1 is clear. Success sets +0D50h and returns true; 88770118h returns false at once; any other
// failure reports "Failed to Open new session: " plus the error text through 00460ea0 and returns false.
static u8 Session_Open(P<SessionHost> self) {
    StackBuf msg(300);
    StackBuf text(200);
    if (self->device == 0) return false;
    u32 flags = (self->secure != 0 ? 4 : 0) + 0xa040;
    mem_set(P<SessionDesc>(&self->desc), 0, 0x50);
    self->desc.size = 0x50;
    self->desc.flags = flags;
    self->desc.guid = G<Rect>(0x00479158);
    self->desc.owner = self->owner;
    self->desc.name = P<u8>(&self->name[0]);
    if (self->password[0] != 0) self->desc.password = P<u8>(&self->password[0]);
    self->result = call_iface(self->device, 0x60, P<SessionDesc>(&self->desc), 0x82u);
    while (self->result == 0x8877015e && self->quit == 0) {
        call_import(0x004770c4, 1u);
        self->result = call_iface(self->device, 0x60, P<SessionDesc>(&self->desc), 0x82u);
    }
    if (self->result != 0) {
        if (self->result == 0x88770118) return false;
        u32 err = text.a;
        s32 hr = self->result;
        call_this(0x0045ff30, self, err, hr);
        mem_copy(msg.a, 0x004813dcu, 30);
        mem_set(msg.a + 30, 0, 270);
        str_cat(msg.a, text.a);
        call_this(0x00460ea0, self, 0u, msg.a);
        return false;
    }
    self->open = 1;
    return true;
}
DECOMP_THISCALL(0x0045fd80, Session_Open);

// 0045ff30: writes the name of a DirectPlay result code (DP_OK, DPERR_...) into buf, or
// "Unknown Error Code (%d)" for any other value.
static void DirectPlay_ErrorName(u32 buf, s32 result) {
    switch (result) {
    case (s32)0x00000000: str_copy(buf, 0x00481424u); return;
    case (s32)0x8000000a: str_copy(buf, 0x00481820u); return;
    case (s32)0x80004001: str_copy(buf, 0x0048180cu); return;
    case (s32)0x80004002: str_copy(buf, 0x004817f8u); return;
    case (s32)0x80004005: str_copy(buf, 0x004817e8u); return;
    case (s32)0x80040110: str_copy(buf, 0x004817d0u); return;
    case (s32)0x8007000e: str_copy(buf, 0x004817c0u); return;
    case (s32)0x80070057: str_copy(buf, 0x004817acu); return;
    case (s32)0x88770005: str_copy(buf, 0x00481790u); return;
    case (s32)0x8877000a: str_copy(buf, 0x0048177cu); return;
    case (s32)0x88770014: str_copy(buf, 0x00481768u); return;
    case (s32)0x8877001e: str_copy(buf, 0x00481750u); return;
    case (s32)0x88770028: str_copy(buf, 0x00481738u); return;
    case (s32)0x88770032: str_copy(buf, 0x00481720u); return;
    case (s32)0x8877003c: str_copy(buf, 0x00481708u); return;
    case (s32)0x88770046: str_copy(buf, 0x004816f0u); return;
    case (s32)0x88770050: str_copy(buf, 0x004816d4u); return;
    case (s32)0x8877005a: str_copy(buf, 0x004816c0u); return;
    case (s32)0x88770078: str_copy(buf, 0x004816acu); return;
    case (s32)0x88770082: str_copy(buf, 0x00481698u); return;
    case (s32)0x88770096: str_copy(buf, 0x00481684u); return;
    case (s32)0x8877009b: str_copy(buf, 0x00481670u); return;
    case (s32)0x887700a0: str_copy(buf, 0x00481660u); return;
    case (s32)0x887700aa: str_copy(buf, 0x0048164cu); return;
    case (s32)0x887700be: str_copy(buf, 0x00481638u); return;
    case (s32)0x887700c8: str_copy(buf, 0x00481620u); return;
    case (s32)0x887700d2: str_copy(buf, 0x00481610u); return;
    case (s32)0x887700dc: str_copy(buf, 0x004815fcu); return;
    case (s32)0x887700e6: str_copy(buf, 0x004815e8u); return;
    case (s32)0x887700f0: str_copy(buf, 0x004815d8u); return;
    case (s32)0x887700fa: str_copy(buf, 0x004815c4u); return;
    case (s32)0x8877010e: str_copy(buf, 0x004815b8u); return;
    case (s32)0x88770118: str_copy(buf, 0x004815a4u); return;
    case (s32)0x8877012c: str_copy(buf, 0x00481590u); return;
    case (s32)0x88770136: str_copy(buf, 0x0048157cu); return;
    case (s32)0x88770140: str_copy(buf, 0x00481568u); return;
    case (s32)0x8877014a: str_copy(buf, 0x00481554u); return;
    case (s32)0x88770168: str_copy(buf, 0x0048153cu); return;
    case (s32)0x88770172: str_copy(buf, 0x00481524u); return;
    case (s32)0x8877017c: str_copy(buf, 0x00481510u); return;
    case (s32)0x88770186: str_copy(buf, 0x004814f8u); return;
    case (s32)0x88770190: str_copy(buf, 0x004814e4u); return;
    case (s32)0x8877019a: str_copy(buf, 0x004814d4u); return;
    case (s32)0x887701a4: str_copy(buf, 0x004814c4u); return;
    case (s32)0x887703e8: str_copy(buf, 0x004814acu); return;
    case (s32)0x887703f2: str_copy(buf, 0x00481490u); return;
    case (s32)0x887703fc: str_copy(buf, 0x00481478u); return;
    case (s32)0x88770406: str_copy(buf, 0x00481460u); return;
    case (s32)0x8877041a: str_copy(buf, 0x00481444u); return;
    case (s32)0x8877042e: str_copy(buf, 0x004813fcu); return;
    case (s32)0x88770816: str_copy(buf, 0x00481410u); return;
    }
    call_import(0x00477370, buf, 0x0048142cu, result);
}
DECOMP_STDCALL(0x0045ff30, DirectPlay_ErrorName);

// 00460360: joins the chosen DirectPlay session. Fills the session description at +158Ch (size
// 50h, the game's application GUID, the password at +498h when one is typed); with no session
// name at +18h it runs the join dialog 7D0Bh instead. Otherwise it frees the old session block
// (unless shared), enumerates sessions until the call stops returning DPERR_CONNECTING (sleeping
// 1 ms, calling the idle hook at +D4Ch, giving up on the cancel flag at +1), then opens the
// session found the same way. Errors other than 88770118h are reported with message 7D05h.
struct Guid16 { u32 a; u32 b; u32 c; u32 d; };
struct JoinDesc {
    u32 size;
    u32 flags;
    Guid16 instance;
    Guid16 app_guid;
    u32 max_players;
    u32 cur_players;
    u32 name;
    u32 password;
    u8 pad_38[0x18];
};
struct LobbyJoin {
    u8 f0;
    u8 cancel;
    u8 pad_2[0x16];
    char name[0x480];
    char password[0x494];
    u32 block;
    u8 block_shared;
    u8 pad_931[7];
    u32 hwnd;
    u8 pad_93c[0xd48 - 0x93c];
    s32 result;
    u32 idle_hook;
    u8 joined;
    u8 pad_d51[0x1588 - 0xd51];
    u32 dplay;
    JoinDesc desc;
};
static bool Lobby_Join(P<LobbyJoin> self) {
    mem_set(P<JoinDesc>(&self->desc), 0, 0x50);
    self->desc.size = 0x50;
    self->desc.app_guid = G<struct Guid16>(0x00479158);
    if (self->password[0] != 0) self->desc.password = (u32)P<char>(self->password);
    if (str_len(P<char>(self->name)) != 0) {
        if (self->dplay == 0) return false;
        if (self->cancel == 0) {
            if (self->block != 0 && self->block_shared == 0) {
                call_import(0x0047712c, call_import(0x00477130, self->block));
                call_import(0x00477128, call_import(0x00477130, self->block));
            }
            self->block_shared = 0;
            self->block = 0;
        }
        if (self->block == 0) {
            while ((self->result = call_iface(self->dplay, 0x34, &self->desc, 0u, 0x00460620u, 0u, 0x81u)) == (s32)0x8877015e) {
                if (self->cancel != 0) return false;
                if (self->idle_hook != 0) call_cdecl(self->idle_hook);
                call_import(0x004770c4, 1u);
            }
            if (self->block == 0) return false;
        }
    } else {
        if (call_import(0x00477274, 0u, 0x7d0bu, self->hwnd, 0x004611b0u, 0u) == 0) return false;
    }
    self->desc.instance = *P<Guid16>(self->block);
    while ((self->result = call_iface(self->dplay, 0x60, &self->desc, 0x81u)) == (s32)0x8877015e) {
        if (self->cancel != 0) return false;
        call_import(0x004770c4, 1u);
    }
    if (self->result != 0) {
        if (self->result == (s32)0x88770118) return false;
        StackBuf text(0x12c);
        StackBuf message(200);
        call_this(0x0045ff30, self, message.a, self->result);
        mem_copy(text.a, 0x00481830u, 0x2c);
        mem_set(text.a + 0x2c, 0, 0x100);
        str_cat(text.a, message.a);
        call_this(0x00460ea0, self, 0x7d05u, text.a);
        return false;
    }
    self->joined = 1;
    return true;
}
DECOMP_THISCALL(0x00460360, Lobby_Join);

// 00460620: with bit 1 of `flags` set, true if the kind at +518h of the record in 0048525C is 1.
// Otherwise, when the string at +30h of `item` equals the record's string at +18h, stores the
// item's rectangle (+8h) in a new 10h-byte global block (flags 42h) whose pointer goes to +92Ch of
// the record and returns false; true for any other string.
static u32 Item_CheckSelected(P<u8> item, u32 unused, u8 flags, u32 unused2) {
    if ((flags & 1) != 0) return *P<u32>(G<u32>(0x0048525c) + 0x518) == 1;
    if (str_cmp(*P<u32>(item + 0x30), G<u32>(0x0048525c) + 0x18) == 0) {
        u32 mem = call_import(0x00477138, 0x42u, 0x10u);
        P<u32> block = call_import(0x00477134, mem);
        if (block != 0) {
            *P<Rect>(block.a) = *P<Rect>(item + 8);
            *P<u32>(G<u32>(0x0048525c) + 0x92c) = block.a;
        }
        return 0;
    }
    return 1;
}
DECOMP_STDCALL(0x00460620, Item_CheckSelected);
#pragma pack(1)
struct NetSession_d1 {  // the network session (DirectPlay)
    u8 joined;  // +0
    u8 f1;
    u8 f2;
    u8 pad_3[0x18 - 3];
    u8 name[0x908];  // +18h: the session name
    u32 f920;  // +920h
    u32 my_id;  // +924h
    u8 pad_928[0xd48 - 0x928];
    s32 result;  // +D48h: the last Receive result
    u8 pad_d4c[0xd54 - 0xd4c];
    u32 blob_size;  // +D54h
    u32 blob;  // +D58h
    u8 pad_d5c[0x1588 - 0xd5c];
    u32 dplay;  // +1588h: the IDirectPlay interface
};
#pragma pack()
struct NetSysMsg {  // a DirectPlay system message
    u32 type;
    u32 f4;
    u32 player;  // +8
    u32 fc[3];
    u32 name18;  // +18h
    u32 f1c[2];
    u32 name24;  // +24h
    u32 f28[3];
    u32 name34;  // +34h
};
struct NetUserMsg {  // a game message
    u16 type;
    u16 version;  // +2: 300
    u16 f4;
    u16 size;  // +6
    u16 count;  // +8
    u8 bytes[2];  // +Ah
};
struct NetReply {
    u16 type;
    u16 version;  // +2
    u32 player;  // +4
    u8 text[0x80];  // +8
};
struct NetPacket {
    u32 from;
    u32 data;
};

// 004606d0: takes the next message from DirectPlay (IDirectPlay::Receive, slot 64h) into heap
// buffers, growing the buffer while it is too small. A system message (from 0) becomes a reply
// for the game (player joined 3, left 5, 31h, 101h, 103h, session name 104h); a game message
// (version 300) is returned as it is, except type 32h, the shared data blob kept at D58h; a
// message of another version is answered with 1Eh. Returns a NetPacket, or 0 when there is none.
// DECOMP_PLAIN q
static u32 Net_Receive(P<NetSession_d1> self) {
    if (self->dplay == 0) return 0;
    u32 from;
    u32 reply;
    u32 err;
    u32 size;
    u32 text;
    u32 data;
    text = call_import(0x004770ec, call_import(0x004770e8), 0u, 0x7ffu);
    err = call_import(0x004770ec, call_import(0x004770e8), 0u, 0x400u);
    while (1) {
        *P<u32>(&size) = 0x7ff;
        from = call_import(0x004770ec, call_import(0x004770e8), 0u, 4u);
        data = call_import(0x004770ec, call_import(0x004770e8), 0u, *P<u32>(&size));
        self->result = call_iface(self->dplay, 0x64, from, P<u32>(&self->my_id), 1u, data, P<u32>(&size));
        while (self->result == (s32)0x8877001e) {
            call_import(0x004770e4, call_import(0x004770e8), 0u, data);
            *P<u32>(&size) = *P<u32>(&size) + 0x7ff;
            data = call_import(0x004770ec, call_import(0x004770e8), 0u, *P<u32>(&size));
            self->result = call_iface(self->dplay, 0x64, from, P<u32>(&self->my_id), 1u, data, P<u32>(&size));
        }
        switch (self->result) {
        case 0:
            if (*P<u32>(from) != 0) {
            if (P<NetUserMsg>(data)->version != 300) {
                call_this(0x00460ea0, self, 0u, 0x0048189cu);
                if (from != 0 && self->dplay != 0) {
                    StackBuf nack(4);
                    *P<u16>(nack.a) = 0x1e;
                    *P<u16>(nack.a + 2) = 300;
                    call_this(0x00460d40, self, *P<u32>(from), nack.a, 4u, 1u);
                }
                call_import(0x004770e4, call_import(0x004770e8), 0u, data);
                call_import(0x004770e4, call_import(0x004770e8), 0u, from);
                continue;
            }
            u32 out;
            if (P<NetUserMsg>(data)->type == 0x32) {
                if (self->blob != 0) {
                    rt_call(0x00465cd0, self->blob);
                    self->blob_size = 0;
                }
                self->blob = rt_call(0x00465ce0, (u32)P<NetUserMsg>(data)->size);
                mem_copy(self->blob, P<u8>(&P<NetUserMsg>(data)->bytes[0]), (u32)P<NetUserMsg>(data)->count);
                self->blob_size = P<NetUserMsg>(data)->size;
                u32 ack = call_import(0x004770ec, call_import(0x004770e8), 0u, 4u);
                P<NetReply>(ack)->type = 0x28;
                P<NetReply>(ack)->version = 300;
                out = call_import(0x004770ec, call_import(0x004770e8), 0u, 8u);
                P<NetPacket>(out)->from = 0;
                P<NetPacket>(out)->data = ack;
                goto blob_free;
            }
            if (0) {  // STAND-IN: puts the error block where the original has it (see header)
        default:
                call_import(0x004770e4, call_import(0x004770e8), 0u, data);
                call_import(0x004770e4, call_import(0x004770e8), 0u, from);
                if (self->result == (s32)0x887700be) {
                    call_import(0x004770e4, call_import(0x004770e8), 0u, text);
                    call_import(0x004770e4, call_import(0x004770e8), 0u, err);
                    return 0;
                }
                call_this(0x0045ff30, self, err, self->result);
                call_import(0x00477370, text, 0x0048185cu, err);
                call_this(0x00460ea0, self, 0u, text);
                call_import(0x004770e4, call_import(0x004770e8), 0u, text);
                call_import(0x004770e4, call_import(0x004770e8), 0u, err);
                return 0;
            }
            if (0) {  // STAND-IN: the shared frees walked after the error block, as in the original (see header)
        blob_free:
                call_import(0x004770e4, call_import(0x004770e8), 0u, data);
                call_import(0x004770e4, call_import(0x004770e8), 0u, from);
                call_import(0x004770e4, call_import(0x004770e8), 0u, text);
                call_import(0x004770e4, call_import(0x004770e8), 0u, err);
                return out;
            }
            {
                u32 pkt = call_import(0x004770ec, call_import(0x004770e8), 0u, 8u);
                P<NetPacket>(pkt)->from = *P<u32>(from);
                P<NetPacket>(pkt)->data = data;
                call_import(0x004770e4, call_import(0x004770e8), 0u, from);
                call_import(0x004770e4, call_import(0x004770e8), 0u, text);
                call_import(0x004770e4, call_import(0x004770e8), 0u, err);
                return pkt;
            }
            }
            break;
        }
        reply = 0;
        P<NetReply> q;
        switch (P<NetSysMsg>(data)->type) {
        case 5: {
            P<NetReply> r = call_import(0x004770ec, call_import(0x004770e8), 0u, 8u);
            r->type = 0x14;
            r->version = 300;
            reply = r;
            r->player = P<NetSysMsg>(data)->player;
            break;
        }
        case 3: {
            q = call_import(0x004770ec, call_import(0x004770e8), 0u, 0x88u);
            q->type = 0x46;
            q->version = 300;
            q->player = P<NetSysMsg>(data)->player;
            q->text[0] = 0;
            if (str_len(P<NetSysMsg>(data)->name24) < 0x80) {
                str_copy(P<u8>(&q->text[0]), P<NetSysMsg>(data)->name24);
            } else {
                u8 cut = *P<u8>(P<NetSysMsg>(data)->name24 + 0x80);
                *P<u8>(P<NetSysMsg>(data)->name24 + 0x80) = 0;
                str_copy(P<u8>(&q->text[0]), P<NetSysMsg>(data)->name24);
                *P<u8>(P<NetSysMsg>(data)->name24 + 0x80) = cut;
            }
            reply = q;
            break;
        }
        case 0x31:
            call_this(0x0045fc30, self);
            q = call_import(0x004770ec, call_import(0x004770e8), 0u, 4u);
            reply = q;
            q->type = 10;
            q->version = 300;
            break;
        case 0x101:
            self->joined = 1;
            self->f920 = 0;
            self->f1 = 0;
            self->f2 = 0;
            q = call_import(0x004770ec, call_import(0x004770e8), 0u, 4u);
            reply = q;
            q->type = 0x3c;
            q->version = 300;
            break;
        case 0x103: {
            q = call_import(0x004770ec, call_import(0x004770e8), 0u, 0x88u);
            q->type = 0x50;
            q->version = 300;
            q->player = P<NetSysMsg>(data)->player;
            q->text[0] = 0;
            if (str_len(P<NetSysMsg>(data)->name18) < 0x80) {
                str_copy(P<u8>(&q->text[0]), P<NetSysMsg>(data)->name18);
            } else {
                u8 cut = *P<u8>(P<NetSysMsg>(data)->name18 + 0x80);
                *P<u8>(P<NetSysMsg>(data)->name18 + 0x80) = 0;
                str_copy(P<u8>(&q->text[0]), P<NetSysMsg>(data)->name18);
                *P<u8>(P<NetSysMsg>(data)->name18 + 0x80) = cut;
            }
                    reply = q;
            break;
        }
        case 0x104:
            if (str_cmp(P<NetSysMsg>(data)->name34, P<u8>(&self->name[0])) != 0) {
                q = call_import(0x004770ec, call_import(0x004770e8), 0u, 0x404u);
                q->type = 0x5a;
                q->version = 300;
                str_copy(u32(q) + 4, P<NetSysMsg>(data)->name34);
                str_copy(P<u8>(&self->name[0]), P<NetSysMsg>(data)->name34);
    reply = q;
            }
            break;
        }
        if (reply != 0) break;
        if (data != 0) call_import(0x004770e4, call_import(0x004770e8), 0u, data);
        call_import(0x004770e4, call_import(0x004770e8), 0u, from);
        continue;
    }
        u32 out = call_import(0x004770ec, call_import(0x004770e8), 0u, 8u);
        P<NetPacket>(out)->from = 0;
        P<NetPacket>(out)->data = reply;
        if (data != 0) call_import(0x004770e4, call_import(0x004770e8), 0u, data);
        call_import(0x004770e4, call_import(0x004770e8), 0u, from);
        call_import(0x004770e4, call_import(0x004770e8), 0u, text);
        call_import(0x004770e4, call_import(0x004770e8), 0u, err);
        return out;
}
DECOMP_THISCALL(0x004606d0, Net_Receive);

// DirectPlay's broadcast player id (dplay.h): "to everyone" is 0.
#define DPID_ALLPLAYERS 0

struct LobbySend {
    u8 pad_0[0x924];
    u32 f924;        // +924h: our player id
    u8 pad_928[0x420];
    s32 result;      // +D48h: last DirectPlay result
    u8 pad_d4c[0x10];
    u32 throttle;    // +D5Ch: most messages allowed in the send queue (0: no limit)
    u8 pad_d60[0x828];
    u32 session;     // +1588h: the IDirectPlay4 interface
    u8 pad_158c[0x5c];
    u32 mode;        // +15E8h: 10000h = use SendEx
};
struct MsgOut {
    u8 pad[2];
    u16 size;
};
// 00460d40 Lobby_Send: sends a message to player `to` (0: everyone) through the DirectPlay session
// (Send, slot 68h, or SendEx, slot C4h); unless flags bit 0 is set, first refuses when the send queue
// (GetMessageQueue, slot C8h) holds more than the throttle. The no-op `to = DPID_ALLPLAYERS` keeps the
// original's test of `to`. The result is read back from its field (with a local the saved registers
// of `to` and the limit swap).
static u32 Lobby_Send(P<LobbySend> self, u32 to, P<MsgOut> out, u32 size, u32 flags) {
    StackBuf pending(8);
    *P<u32>(pending.a + 4) = 1;
    *P<u32>(pending.a) = 0;
    if (self->session == 0) return 0;
    out->size = 300;
    if (to == 0) to = DPID_ALLPLAYERS;
    if ((flags & 1) == 0 && self->throttle != 0) {
        u32 limit = self->throttle;
        call_iface(self->session, 0xc8, 0u, 0u, 1u, pending.a, 0u);
        if (*P<u32>(pending.a) > limit) {
            self->result = 0x8877010e;
            call_this(0x00460ea0, self, 0u, 0x004818c4u);
            return 0;
        }
    }
    if ((self->mode & 0x10000) != 0)
        self->result = call_iface(self->session, 0xc4, self->f924, to, flags | 0x600, out.a, size, 0u, 0u, 0u, 0u);
    else
        self->result = call_iface(self->session, 0x68, self->f924, to, flags, out.a, size);
    if (self->result < 0 && self->result != -0x7ffffff6) {
        StackBuf message(0x100);
        call_this(0x0045ff30, self, message.a, self->result);
        call_this(0x00460ea0, self, 0x7d03u, message.a);
        return 0;
    }
    return *P<u32>(pending.a + 4);
}
DECOMP_THISCALL(0x00460d40, Lobby_Send);

// 00460ea0: shows an error: the text is the string `id` (when not 0) of the module at +93Ch followed by
// `extra` (when given), each joined onto the text after the separator 004818E0 (only after the
// string); the title is string 7D06h. Keeps a copy of the text at +945h and hands the text to the handler
// at +940h when there is one (result 0), else shows a message box when +944h is set (its result).
struct ErrorBox {
    u8 pad0[0x938];
    u32 hwnd;  // +938h
    u32 module;  // +93Ch
    u32 handler;  // +940h
    u8 show;  // +944h
    char last[1];  // +945h
};
static s32 Error_Show(P<ErrorBox> self, u32 id, u32 extra) {
    StackBuf title(0x200);
    StackBuf text(0x200);
    *P<u8>(title.a) = G<u8>(0x004851d0);
    mem_set(title.a + 1, 0, 0x1ff);
    *P<u8>(text.a) = G<u8>(0x004851d0);
    mem_set(text.a + 1, 0, 0x1ff);
    u32 loadString = G<u32>(0x0047738c);
    if (id != 0) call_stdcall(loadString, self->module, id, text.a, 0x200u);
    if (extra != 0) {
        if (id != 0) str_cat(text.a, 0x004818e0u);
        str_cat(text.a, extra);
    }
    call_stdcall(loadString, self->module, 0x7d06u, title.a, 0x200u);
    str_copy((u32)P<char>(self->last), text.a);
    if (self->handler != 0) {
        call_cdecl(self->handler, text.a);
        return 0;
    }
    if (self->show != 0) return call_import(0x00477334, self->hwnd, text.a, title.a, 0x40000u);
    return 0;
}
DECOMP_THISCALL(0x00460ea0, Error_Show);

// 00461020: dialog procedure of a four-way choice (radio buttons 7D32h..7D35h): on init it checks the
// first button; on OK (id 1) it stores which button is checked (1st: 4, 2nd: 2, 3rd: 1, 4th: 3) at
// +518h of the object at 0048525C and closes with 1 (the 4th choice is taken when none of the others is);
// on Cancel (id 2) it closes with 0.
static u32 ChoiceDlg_Proc(u32 dlg, u32 msg, u32 wparam, u32 lparam) {
    switch (msg) {
    case 0x111:
        switch (wparam & 0xffff) {
        case 1:
            if (call_import(0x00477278, dlg, 0x7d32u, 0xf0u, 0u, 0u) == 1) {
                *P<u32>(G<u32>(0x0048525c) + 0x518) = 4;
                call_import(0x0047727c, dlg, 1u);
                return 1;
            }
            if (call_import(0x00477278, dlg, 0x7d33u, 0xf0u, 0u, 0u) == 1) {
                *P<u32>(G<u32>(0x0048525c) + 0x518) = 2;
                call_import(0x0047727c, dlg, 1u);
                return 1;
            }
            if (call_import(0x00477278, dlg, 0x7d34u, 0xf0u, 0u, 0u) == 1) {
                *P<u32>(G<u32>(0x0048525c) + 0x518) = 1;
                call_import(0x0047727c, dlg, 1u);
                return 1;
            }
            if (call_import(0x00477278, dlg, 0x7d35u, 0xf0u, 0u, 0u) == 1) {
                *P<u32>(G<u32>(0x0048525c) + 0x518) = 3;
            }
            call_import(0x0047727c, dlg, 1u);
            return 1;
        case 2:
            call_import(0x0047727c, dlg, 0u);
            return 1;
        }
        break;
    case 0x110:
        call_import(0x00477278, dlg, 0x7d32u, 0xf1u, 1u, 0u);
        call_import(0x00477278, dlg, 0x7d33u, 0xf1u, 0u, 0u);
        call_import(0x00477278, dlg, 0x7d34u, 0xf1u, 0u, 0u);
        call_import(0x00477278, dlg, 0x7d35u, 0xf1u, 0u, 0u);
        break;
    }
    return 0;
}
DECOMP_STDCALL(0x00461020, ChoiceDlg_Proc);
#pragma pack(1)
struct Connection {
    u32 next;
    u32 data;               // global memory handle's data
    u32 name;
};
struct NetSession_y4 {
    u8 _0[0x18];
    u8 name[0x92c - 0x18];  // +18

    u32 chosen;             // +92C
    u8 picked;              // +930
    u8 _931[0xd48 - 0x931];
    u32 error;              // +D48
    u8 _d4c[0xd64 - 0xd4c];
    u32 connections;        // +D64
};
#pragma pack()

// 004611b0: dialog procedure of the connection picker (stdcall, 4 arguments): fills the list box
// (control 7D20h) with the available connections, and on OK / double click remembers the
// chosen one (+92Ch, flag +930h) and closes the dialog.
static u32 ConnectDialog_Proc(u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    switch (msg) {
    case 0x111:
        switch (wparam >> 16) {
        case 2: {
            u32 sel;
            if (call_import(0x00477278, hwnd, 0x7d20u, 0x18bu, 0u, 0u) != 0) sel = call_import(0x00477278, hwnd, 0x7d20u, 0x188u, 0u, 0u);
            else sel = 0xffffffff;
            if (sel == 0xffffffff) goto ret1;
            call_import(0x00477278, hwnd, 0x7d20u, 0x189u, sel, G<u32>(0x0048525c) + 0x18);
            P<NetSession_y4>(G<u32>(0x0048525c))->chosen = call_import(0x00477278, hwnd, 0x7d20u, 0x199u, sel, 0u);
            break;
        }
        default:
            switch (wparam & 0xffff) {
            case 0x7d01: {
                P<NetSession_y4> obj = G<u32>(0x0048525c);
                while (obj->connections != 0) {
                    u32 more = P<Connection>(obj->connections)->next;
                    if (P<Connection>(obj->connections)->name != 0) rt_call(0x00465cd0, P<Connection>(obj->connections)->name);
                    if (P<Connection>(obj->connections)->data != 0) {
                        call_import(0x0047712c, call_import(0x00477130, P<Connection>(obj->connections)->data));
                        call_import(0x00477128, call_import(0x00477130, P<Connection>(obj->connections)->data));
                        P<Connection>(obj->connections)->data = 0;
                    }
                    rt_call(0x00465cd0, obj->connections);
                    obj->connections = more;
                }
                call_import(0x00477278, hwnd, 0x7d20u, 0x184u, 0u, 0u);
                u32 node = call_this(0x0045f090, G<u32>(0x0048525c), 0u);
                while (node == 0 && P<NetSession_y4>(G<u32>(0x0048525c))->error == 0x8877015eu) {
                    call_import(0x004770c4, 1u);
                    node = call_this(0x0045f090, G<u32>(0x0048525c), 0u);
                }
                if (node == 0) goto ret1;
                do {
                    u32 idx = call_import(0x00477278, hwnd, 0x7d20u, 0x180u, 0u, *P<u32>(node + 8));
                    call_import(0x00477278, hwnd, 0x7d20u, 0x19au, idx, *P<u32>(node + 4));
                    node = *P<u32>(node);
                } while (node != 0);
                return 1;
            }
            case 2:
                P<NetSession_y4>(G<u32>(0x0048525c))->chosen = 0;
                P<NetSession_y4>(G<u32>(0x0048525c))->picked = 0;
                call_import(0x0047727c, hwnd, 0u);
                return 1;
            case 1: {
                u32 sel;
                if (call_import(0x00477278, hwnd, 0x7d20u, 0x18bu, 0u, 0u) != 0) sel = call_import(0x00477278, hwnd, 0x7d20u, 0x188u, 0u, 0u);
                else sel = 0xffffffff;
                if (sel != 0xffffffff) {
                    P<NetSession_y4>(G<u32>(0x0048525c))->chosen = call_import(0x00477278, hwnd, 0x7d20u, 0x199u, sel, G<u32>(0x0048525c) + 0x18);
                    call_import(0x00477278, hwnd, 0x7d20u, 0x189u, sel, G<u32>(0x0048525c) + 0x18);
                    P<NetSession_y4>(G<u32>(0x0048525c))->picked = 1;
                    call_import(0x0047727c, hwnd, 1u);
                    return 1;
                }
                P<NetSession_y4>(G<u32>(0x0048525c))->name[0] = 0;
                P<NetSession_y4>(G<u32>(0x0048525c))->chosen = 0;
                P<NetSession_y4>(G<u32>(0x0048525c))->picked = 0;
                call_import(0x0047727c, hwnd, 0u);
                return 1;
            }
            default:
                return 0;
            }
        }
        P<NetSession_y4>(G<u32>(0x0048525c))->picked = 1;
        call_import(0x0047727c, hwnd, 1u);
    ret1:
        return 1;
    case 0x110: {
        P<NetSession_y4> obj = G<u32>(0x0048525c);
        if (obj->chosen != 0 && obj->picked == 0) {
            call_import(0x0047712c, call_import(0x00477130, obj->chosen));
            call_import(0x00477128, call_import(0x00477130, P<NetSession_y4>(G<u32>(0x0048525c))->chosen));
        }
        P<NetSession_y4>(G<u32>(0x0048525c))->picked = 0;
        P<NetSession_y4>(G<u32>(0x0048525c))->chosen = 0;
        P<NetSession_y4> owner = G<u32>(0x0048525c);
        while (owner->connections != 0) {
            u32 more = P<Connection>(owner->connections)->next;
            if (P<Connection>(owner->connections)->name != 0) rt_call(0x00465cd0, P<Connection>(owner->connections)->name);
            if (P<Connection>(owner->connections)->data != 0) {
                call_import(0x0047712c, call_import(0x00477130, P<Connection>(owner->connections)->data));
                call_import(0x00477128, call_import(0x00477130, P<Connection>(owner->connections)->data));
                P<Connection>(owner->connections)->data = 0;
            }
            rt_call(0x00465cd0, owner->connections);
            owner->connections = more;
        }
        u32 node = call_this(0x0045f090, G<u32>(0x0048525c), 0u);
        while (node == 0 && P<NetSession_y4>(G<u32>(0x0048525c))->error == 0x8877015eu) {
            call_import(0x004770c4, 1u);
            node = call_this(0x0045f090, G<u32>(0x0048525c), 0u);
        }
        if (node != 0) {
            do {
                u32 idx = call_import(0x00477278, hwnd, 0x7d20u, 0x180u, 0u, *P<u32>(node + 8));
                call_import(0x00477278, hwnd, 0x7d20u, 0x19au, idx, *P<u32>(node + 4));
                node = *P<u32>(node);
            } while (node != 0);
        }
        call_import(0x00477278, hwnd, 0x7d20u, 0x186u, 0u, 0u);
        call_import(0x00477360, call_import(0x00477280, hwnd, 0x7d20u));
        return 0;
    }
    }
    return 0;
}
DECOMP_STDCALL(0x004611b0, ConnectDialog_Proc);
