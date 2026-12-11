// obj74_00454250: object 74 of the game code, functions 00454250..00454380; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 00454250: constructor of the movie-player class with vtable 004784C4: copies the file name
// `name` to +20h, stores the two arguments at +1Ch and +18h, and tries to open the file: if it
// can't, posts message 3B9h to the window at +18h; else closes it, takes the window's client
// area, puts a 280h x 1E0h box at +8h placed by 00425a50, and starts 00454380 with the name and box.
struct Player {
    u32 vtable;
    u32 field_4;
    s32 left, top, right, bottom;  // +8h box
    u32 window;                    // +18h
    u32 arg;                       // +1Ch
    u8 file[1];                    // +20h
};
static P<Player> Player_Construct(P<Player> self, u32 a, u32 window, P<u8> name) {
    StackBuf client(0x10);
    self->vtable = 0x004784c4;
    self->field_4 = 0;
    str_copy(self.a + 0x20, name);
    self->window = window;
    self->arg = a;
    u32 h = call_import(0x004770b4, self.a + 0x20, 0x80000000u, 1u, 0u, 3u, 0x8000000u, 0u);
    if (h == 0xffffffff) {
        call_import(0x00477340, self->window, 0x3b9u, 0u, 0u);
        return self;
    }
    call_import(0x004770a0, h);
    call_import(0x00477368, self->window, client.a);
    self->left = 0;
    self->right = 0x280;
    self->top = 0;
    self->bottom = 0x1e0;
    rt_call(0x00425a50, client.a, self.a + 8);
    call_this(0x00454380, self, self.a + 0x20, self.a + 8);
    return self;
}
DECOMP_THISCALL(0x00454250, Player_Construct);
static const u32 SendMessageA = 0x00477260;

// 00454330: scalar deleting destructor (vtable 004784c4): closes the window held at +4
// like 004544a0, then frees the object when bit 0 is set. Returns `this`.
static P<u32> ScalarDelete_4784c4(P<u32> self, u8 flags) {
    u32 wnd = self[1];
    self[0] = 0x004784c4;
    if (wnd) {
        call_import(SendMessageA, wnd, 0x804u, 0u, 0u);
        call_import(SendMessageA, self[1], 0x10u, 0u, 0u);
        self[1] = 0;
    }
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x00454330, ScalarDelete_4784c4);

// 00454380 MciWnd_Create: opens the MCI window for a movie file in rect, sizes it, and plays it with notify
// to the owner (memset for the zeroed play block, `&=` on the notify field; two STAND-IN empty tests).
struct MciOwner {
    u32 field_0;
    u32 wnd;
    u8 pad_8[0x10];
    u32 parent;
    u32 instance;
};
struct MciPlay {
    u32 callback;
    u32 from;
    u32 to;
};
struct MciFrame {
    u32 notify;
    MciPlay play;
    Rect movie;
};
static void MciWnd_Create(P<MciOwner> self, u32 file, P<Rect> rect) {
    u32 send = G<u32>(0x00477260);
    StackVar<MciFrame> m;
    P<MciFrame> f = m.a;
    f->notify = self->parent; f->notify &= 0xffff;
    memset(&f->play, 0, sizeof(MciPlay));
    if (self->wnd != 0) {
        call_stdcall(send, self->wnd, 0x804u, 0u, 0u);
        call_stdcall(send, self->wnd, 0x10u, 0u, 0u);
        self->wnd = 0;
    }
    rt_call(0x004637fc);
    u32 wnd = call_import(0x00477328, 0u, 0x0047f0f4u, 0x0047f100u, 0x4000400bu, rect->left, rect->top,
                          rect->right - rect->left, rect->bottom - rect->top, self->parent, 0u, self->instance, 0u);
    self->wnd = wnd;
    if (wnd != 0) {
        call_stdcall(send, wnd, 0x499u, 0u, file);
        f->movie.left = 0;
        f->movie.right = rect->right - rect->left;
        f->movie.bottom = rect->bottom - rect->top;
        f->movie.top = 0;
        u32 hw = self->wnd;
        if (hw == 0) { }  // STAND-IN: a second use keeps this load out of the scratch rotation
        call_stdcall(send, hw, 0x48fu, 0u, P<Rect>(&f->movie));
        u32 hw2 = self->wnd;
        if (hw2 == 0) { }  // STAND-IN: as above
        u32 id = call_stdcall(send, hw2, 0x464u, 0u, 0u);
        f->play.callback = f->notify;
        call_import(0x004773c0, id, 0x806u, 0x1000001u, P<MciPlay>(&f->play));
    }
}
DECOMP_THISCALL(0x00454380, MciWnd_Create);
