// obj31_00429490: object 31 of the game code, functions 00429490..00429dd0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
#include <stdlib.h>


// A 230h-byte file entry (vtable 00477D24): name +4 (10 chars), path +0Fh (40h chars), a picture
// member at +50h (built by 00447b20, destroyed by 00447b90), links +228h (previous), +22Ch (next).
static P<u8> FileEntry_Construct(P<u8> self) {
    member_ctor(0x00447b20, self + 0x50);
    *P<u32>(self) = 0x00477d24;
    self[4] = 0;
    self[0xf] = 0;
    *P<u32>(self + 0x228) = 0;
    *P<u32>(self + 0x22c) = 0;
    return self;
}
static void FileEntry_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477d24;
    member_dtor(0x00447b90, self + 0x50);
}
#pragma pack(1)
struct FileEntry {
    u32 vtable;
    char name[0xb];     // +4
    char path[0x41];    // +0Fh
    u8 pic[0x228 - 0x50];  // +50h
    P<FileEntry> prev;  // +228h
    P<FileEntry> next;  // +22Ch
};
#pragma pack()
struct FileScreen {
    u8 pad0[0x49c];
    s16 mode;           // +49Ch
    u8 pad49e[0x4d8 - 0x49e];
    P<FileEntry> first; // +4D8h
};
static bool FileList_Refresh(P<FileScreen> self) {
    StackBuf path(0x105);
    *P<u8>(path.a) = G<u8>(0x004851d0);
    mem_set(path.a + 1, 0, 0x104);
    StackBuf name(0x105);
    *P<u8>(name.a) = G<u8>(0x004851d0);
    mem_set(name.a + 1, 0, 0x104);
    LocalObject head(0x230, FileEntry_Construct, FileEntry_Destroy);
    StackBuf found(0x118);
    while (self->first != 0) {
        P<FileEntry> e = self->first;
        self->first = e->next;
        if (e != 0) call_virtual(e, 0, 1u);
    }
    P<FileEntry>(head.a)->next = self->first;
    str_copy(path.a, P<char>(&G<char>(0x004a99c8)));
    P<FileEntry>(head.a)->name[0] = 0;
    if (self->mode != 5) str_cat(path.a, 0x0047e8dcu);
    else str_cat(path.a, 0x0047e8ccu);
    s32 find = rt_call(0x00467a20, path.a, found.a);
    if (find != -1) {
        do {
            if (*P<u8>(found.a + 0x14) == '.') continue;
            rt_call(0x004678a0, found.a + 0x14, 0u, 0u, name.a, 0u);
            if (str_len(name.a) > 10) continue;
            P<FileEntry> e = new_object(0x230, FileEntry_Construct);
            if (e == 0) continue;
            rt_call(0x004661f0, P<char>(&e->name[0]), name.a, 10u);
            e->name[0xa] = 0;
            if (self->mode != 5) str_cat(P<char>(&e->path[0]), 0x0047e8a8u);
            else str_cat(P<char>(&e->path[0]), 0x0047e8c0u);
            rt_call(0x00467d30, P<char>(&e->path[0]), found.a + 0x14, 0x40u);
            e->path[0x40] = 0;
            P<FileEntry> next = P<FileEntry>(head.a)->next;
            P<FileEntry> prev = P<FileEntry>(head.a);
            while (next != 0 && (s32)rt_call(0x00471480, P<char>(&next->name[0]), P<char>(&e->name[0])) < 0) {
                prev = next;
                next = next->next;
            }
            e->next = next;
            e->prev = prev;
            prev->next = e;
            if (next != 0) next->prev = e;
        } while (rt_call(0x00467b50, find, found.a) == 0);
        rt_call(0x00467c70, find);
    } else {
        str_copy(path.a, P<char>(&G<char>(0x004a99c8)));
        str_cat(path.a, 0x0047e8b4u);
        call_import(0x004770dc, path.a, 0u);
    }
    P<FileEntry> first = P<FileEntry>(head.a)->next;
    self->first = first;
    if (first != 0) first->prev = (P<FileEntry>)0u;
    return true;
}
DECOMP_THISCALL(0x00429490, FileList_Refresh);
#pragma intrinsic(abs)

// 00429820: sets vtable 00477D24 and destroys the member at +50h (00447B90).
// DECOMP_COMPILER_MADE ??1 K_FileEntry_Construct: VC5 makes this out-of-line copy of the file entry's inline destructor (00429490's local and new entries, an earlier source file) itself, as the original's compiler did; this text is for compilers that don't make it themselves
static void Obj4_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477d24;
    call_this(0x00447b90, self + 0x50);
}
DECOMP_THISCALL(0x00429820, Obj4_Destroy);

// 00429830: deleting form of 00429820.
// DECOMP_COMPILER_MADE K_FileEntry_Construct: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u8> Obj4_DestroyDelete(P<u8> self, u32 flags) {
    call_this(0x00429820, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00429830, Obj4_DestroyDelete);

// 0042c220 Shade_Block: compiled in another source file.

struct PanelRec {  // a record shown in the panel: text at +0Fh, count at +100h, flag at +228h, next at +22Ch
    u8 pad0[0x100];
    s16 count;  // +100h
    u8 pad1[0x228 - 0x102];
    s32 flag;  // +228h
    u32 next;  // +22Ch
};
struct PanelBox {  // the panel: mode at +49Ch, three items from +4B4h, six rows from +4C0h, records at +4D8h / +4DCh
    u8 pad0[0x49c];
    s16 mode;  // +49Ch
    u8 pad1[0x4b4 - 0x49e];
    u32 item_a;  // +4B4h
    u32 item_b;  // +4B8h
    u32 item_c;  // +4BCh
    u32 row[6];  // +4C0h
    u32 first;  // +4D8h
    u32 shown;  // +4DCh
};
#pragma function(abs)

// 00429850: shows a chain of records on the six rows (+4C0h): each row gets its record (+30h), its name
// (00449070 from +4 of the record), the text built from 004A99C8 + the record's text at +0Fh
// when its count is 0 (00447ba0), and its state (0040d170: 1 when the mode at +49Ch is 3, 4
// or 5 or 00448030 says yes, else 3); the next record is the one at +22Ch. Then the three items
// at +4B4h.. get their states and are redrawn (virtual 20h).
static void Panel_Show(P<PanelBox> self, u32 rec) {
    StackBuf text(0x104);
    P<u32> slot;
    s32 left;
    *P<u8>(text.a) = G<u8>(0x004851d0);
    mem_set(text.a + 1, 0, 0x103);
    if (rec == 0) rec = self->first;
    self->shown = rec;
    slot = &self->row[0];
    left = 6;
    do {
        *P<u32>(*slot + 0x30) = rec;
        if (rec != 0) {
            call_this(0x00449070, *slot, rec + 4);
            if (P<PanelRec>(rec)->count == 0) {
                str_copy(text.a, 0x004a99c8u);
                str_cat(text.a, rec + 0xf);
                call_this(0x00447ba0, rec + 0x50, text.a);
            }
            s16 mode = self->mode;
            if (mode != 3 && mode != 4 && mode != 5 && !call_this<bool>(0x00448030, rec + 0x50)) {
                call_this(0x0040d170, *slot, 3u);
                rec = P<PanelRec>(rec)->next;
            } else {
                call_this(0x0040d170, *slot, 1u);
                rec = P<PanelRec>(rec)->next;
            }
        } else {
            call_this(0x00449070, *slot, 0x004851d0u);
            call_this(0x0040d170, *slot, 3u);
        }
        call_virtual(*slot, 0x20);
        slot++;
        slot++;  // this (net +1) gives the original's register choice
        slot--;
        left--;
    } while (left != 0);
    u32 cur = self->shown;
    if (cur == 0 || P<PanelRec>(cur)->flag == 0) call_this(0x0040d170, self->item_a, 3u);
    else call_this(0x0040d170, self->item_a, 1u);
    if (call_this(0x004490e0, *P<u32>((u32)self + 0x4d4)) == 0) call_this(0x0040d170, self->item_b, 3u);
    else call_this(0x0040d170, self->item_b, 1u);
    call_virtual(self->item_a, 0x20);
    call_virtual(self->item_b, 0x20);
    call_virtual(self->item_c, 0x20);
}
DECOMP_THISCALL(0x00429850, Panel_Show);

// The savegame manager of 00429a10 / 00429dd0: the current file path at +2EAh, the name object
// at +4BCh (its text from 004490d0), the saved-game list head at +4D8h (next at +22Ch).
struct SaveMgr {
    u8 pad0[0x2ea];
    u8 path[0x1d2];
    u32 nameObj;
    u8 pad1[0x4d8 - 0x4c0];
    u32 head;
};

// 00429a10: makes sure the folder "<dir>\savegame" exists, builds the file path in +2EAh from
// "savegame\", the name object's text and the extension, then loads that file (0041d320 on
// 004A9990) after resetting the lists (00411dc0 on 004854C8, 00456150 on 004AAD08).
static void Save_LoadFile(P<SaveMgr> self) {
    StackBuf dir(0x104);
    call_import(0x00477370, dir.a, 0x0047e8a0u, 0x004a99c8u, 0x0047e8b4u);
    if (call_import(0x0047709c, dir.a) == 0xffffffff) call_import(0x004770dc, dir.a, 0u);
    str_copy(P<u8>(&self->path[0]), 0x0047e8a8u);
    str_cat(P<u8>(&self->path[0]), call_this(0x004490d0, self->nameObj));
    str_cat(P<u8>(&self->path[0]), 0x0047e4f4u);
    call_this(0x00411dc0, 0x004854c8u, 1u, 1u, 1u);
    call_this(0x00456150, 0x004aad08u, 0u);
    call_this(0x0041d320, 0x004a9990u, P<u8>(&self->path[0]));
    call_this(0x00411dc0, 0x004854c8u, 1u, 1u, 0u);
}
DECOMP_THISCALL(0x00429a10, Save_LoadFile);
#pragma pack(1)
struct SaveDialog {
    u8 pad0[0x2ea];
    char path[0x104];   // +2EAh
    u8 pad1[0x4bc - 0x3ee];
    u32 nameBox;        // +4BCh
    u32 listEntry;      // +4C0h
    u8 pad2[0x10];
    u32 list;           // +4D4h
    u32 firstEntry;     // +4D8h (next at +22Ch)
    u32 current;        // +4DCh
};
#pragma pack()
static inline void SaveEntry_Delete(u32 entry) {
    if (entry != 0) call_virtual(entry, 0, 1u);
}
static void SaveDialog_Save(P<SaveDialog> self) {
    if (call_this(0x004490e0, self->nameBox) == 0) return;
    StackBuf dir(0x104);
    call_import(0x00477370, dir.a, 0x0047e8a0u, 0x004a99c8u, 0x0047e8b4u);
    if (call_import(0x0047709c, dir.a) == 0xffffffff) call_import(0x004770dc, dir.a, 0u);
    P<char> path = self->path;
    str_copy(path, 0x0047e8a8u);
    str_cat(path, call_this(0x004490d0, self->nameBox));
    str_cat(path, 0x0047e4f4u);
    call_this(0x00411dc0, 0x004854c8u, (u8)1, (u8)1, (u8)1);
    u32 e;
    while ((e = self->firstEntry) != 0) {
        self->firstEntry = *P<u32>(e + 0x22c);
        SaveEntry_Delete(e);
    }
    call_this(0x0041d9b0, 0x004a9990u, path);
    call_this(0x00429490, self);
    call_this(0x00429850, self, self->firstEntry);
    u32 next;
    while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) > 0 &&
           (next = *P<u32>(self->current + 0x228)) != 0)
        call_this(0x00429850, self, next);
    while (str_cmp(call_this(0x004490d0, self->listEntry), call_this(0x004490d0, self->nameBox)) < 0 &&
           call_this(0x004490e0, self->list) > 0u)
        call_this(0x00429850, self, *P<u32>(self->current + 0x22c));
    call_this(0x00411dc0, 0x004854c8u, (u8)1, (u8)1, (u8)0);
}
DECOMP_THISCALL(0x00429b20, SaveDialog_Save);

// The saved-game entry of 00429dd0: next entry at +22Ch.
struct SaveEntry {
    u8 pad[0x22c];
    u32 next;
};

// 00429dd0: builds the file path in +2EAh ("<dir>", "savegame\", the name object's text and the
// extension), deletes all entries of the list at +4D8h, deletes the file (DeleteFileA) and
// updates the lists (00429490). When that worked, clears the name object's text (00449070) and
// calls 00429850 with the list head; otherwise reads GetLastError.
static void Save_DeleteFile(P<SaveMgr> self) {
    str_copy(P<u8>(&self->path[0]), 0x004a99c8u);
    str_cat(P<u8>(&self->path[0]), 0x0047e8a8u);
    str_cat(P<u8>(&self->path[0]), call_this(0x004490d0, self->nameObj));
    str_cat(P<u8>(&self->path[0]), 0x0047e4f4u);
    while (self->head != 0) {
        P<SaveEntry> entry = self->head;
        self->head = entry->next;
        if (entry != 0) call_virtual(entry, 0, 1u);
    }
    u32 deleted = call_import(0x004770b8, P<u8>(&self->path[0]));
    call_this(0x00429490, self);
    if (deleted == 1) {
        call_this(0x00449070, self->nameObj, 0x004851d0u);
        call_this(0x00429850, self, self->head);
    } else {
        call_import(0x004770b0);
    }
}
DECOMP_THISCALL(0x00429dd0, Save_DeleteFile);
#pragma intrinsic(abs)
