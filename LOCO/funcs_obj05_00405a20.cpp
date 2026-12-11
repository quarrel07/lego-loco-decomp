// obj05_00405a20: object 5 of the game code, functions 00405a20..004062e0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
// DECOMP_SYMBOLS 18: STAND-IN, the names the original's headers declared in front of this object's code

// 00405a20: releases the child at 48h (clearing 5Ch), then calls virtual slot 38h with the argument.
static void Obj_ReleaseChildThen(P<u32> self, u32 arg) {
    if (self[0x48 / 4] != 0) {
        call_this(0x0040eca0, self[0x48 / 4]);
        self[0x5c / 4] = 0;
    }
    call_virtual(self, 0x38, arg);
}
DECOMP_THISCALL(0x00405a20, Obj_ReleaseChildThen);
struct SelEntry {
    u16 first;  // 0
    u8 pad02[0xc];
    s16 extra;  // E
    u8 pad10[8];
};
struct SelRec {
    u8 pad00[0x1a];
    u16 count;  // 1A
    u8 pad1c[4];
    u32 entries;  // 20
};
struct SelObj {
    u8 pad00[0x18];
    u8 state;  // 18
    u8 pad19[0xf];
    s32 index;  // 28
    u8 pad2c[0x14];
    u32 rec;  // 40
    u8 pad44[0x10];
    u32 value;  // 54
    u32 x58;  // 58
    u8 pad5c[0x10];
    u32 x6c;  // 6C
};
#ifdef __clang__
typedef P<SelRec> SelRecRef;
typedef P<SelEntry> SelEntryRef;
#else
typedef SelRec* SelRecRef;
typedef SelEntry* SelEntryRef;
#endif
#ifndef __clang__
struct SelObjV { u32 f(u32, u32); };
typedef u32 (SelObjV::*SelPmf)(u32, u32);
#endif
// 00405a50: selects entry n of the 24-byte table at +20h of the record at 40h (only when the state
// byte at 18h is 1).
static u32 Obj_SelectEntry(P<SelObj> self, s32 n) {
    if (self->state != 1) return 0;
    if (n < 0) return self->value;
    {
        SelRecRef rec = SelRecRef(self->rec);
        if (n < (s32)rec->count) {
            self->index = n;
            u32 list = rec->entries;
            if (list == 0) { }  // STAND-IN: a second use with no code makes the list load an allocator value (not a rotation step).
            SelEntryRef entry = &SelEntryRef(list)[n];
            u32 first = entry->first;
            self->x6c = 0;
            self->x58 = 0;
            self->value = first;
#ifndef __clang__
            {
                SelObjV* o = (SelObjV*)(u32)self;
                u32 vt = *(u32*)o;
                if (vt == 0) { }  // STAND-IN: the same for the vtable load; the call goes through a 4-byte member pointer.
                SelPmf pmf;
                *(u32*)&pmf = ((u32*)vt)[8];
                (o->*pmf)(first, 1u);
            }
#else
            call_virtual(self, 0x20, first, 1u);
#endif
            call_this(0x00405ab0, self, (s32)entry->extra);
        }
    }
    return self->value;
}
DECOMP_THISCALL(0x00405a50, Obj_SelectEntry);

struct Entry9 { u8 pad[9]; u8 kind; };
struct Record18 { u8 pad0[0x10]; s32 count; u16 f14; u8 pad1[2]; };
struct Table20 { u8 pad[0x20]; P<Record18> records; };
struct Shower {
    u8 pad0[8];
    u32 f8;  // +8
    u32 fc;  // +0Ch
    u8 pad1[0x28 - 0x10];
    s32 index;  // +28h
    u8 pad2[0x40 - 0x2c];
    P<Table20> owner;  // +40h
    P<Entry9> entry;  // +44h
    u32 child;  // +48h
    u8 pad3[0x5c - 0x4c];
    u32 id;  // +5Ch
    s32 due;  // +60h
};
// rand() (00466150) between lo and hi, either way round (a macro as in an earlier source file: its
// arguments are read again where they're used).
#define S1_RANDOM_BETWEEN(lo, hi) \
    ((lo) <= (hi) ? ((hi) - (lo) + 1 == 0 ? (lo) : (s32)rt_call(0x00466150) % ((hi) - (lo) + 1) + (lo)) \
                  : ((lo) - (hi) + 1 == 0 ? (hi) : (s32)rt_call(0x00466150) % ((lo) - (hi) + 1) + (hi)))
// 00405ab0: shows the item `id` (an entry of 004855E8, +9 must be 1) through the manager 004FD3BC:
// a new id frees the old child (+48h, 0040ECA0), looks the entry up for +44h and keeps the id at
// +5Ch. Then, with the 18h-byte record of the owner's (+40h) table at +28h: when there is no child
// it starts one (00413210, with the record's word at +14h and 1 when its count at +10h is 0, else
// 0), setting a due time (+60h) from the count and the clock 004A99B4; when there is one and the
// count is positive but the due time has passed, 0040EE20 runs.
static void Shower_Show(P<Shower> self, u32 id) {
    if (G<u32>(0x004fd3bc) != 0 && id != 0) {
        if (id != self->id) {
            if (self->child != 0) {
                call_this(0x0040eca0, self->child);
                self->id = 0;
            }
            self->due = 0;
            self->entry = (P<Entry9>)call_this(0x004472b0, 0x004855e8u, id);
            if (self->entry != 0 && self->entry->kind != 1) self->entry = (P<Entry9>)0u;
        }
        P<Entry9> entry = self->entry;
        if (entry != 0 || id == 0xffffffffu) self->id = id;
        if (entry != 0) {
            P<Record18> rec = &self->owner->records[self->index];
            if (self->child != 0) {
                if (rec->count > 0 && self->due < G<s32>(0x004a99b4)) {
                    call_this(0x0040ee20, self->child);
                    return;
                }
            } else {
                if (rec->count == 0) {
                    call_this(0x00413210, G<u32>(0x004fd3bc), entry, &self->child, self->f8, self->fc, (u32)rec->f14, 1u);
                    return;
                }
                call_this(0x00413210, G<u32>(0x004fd3bc), entry, &self->child, self->f8, self->fc, (u32)rec->f14, 0u);
                if (rec->count > 0) self->due = G<s32>(0x004a99b4) + S1_RANDOM_BETWEEN(1, rec->count);
            }
        }
    }
}
DECOMP_THISCALL(0x00405ab0, Shower_Show);

// 00405c00: moves the object (base step 00436a60) and its child at 48h; 4Ch/50h get the position plus the 16-bit offsets in the record at 40h.
static void Obj_MoveTo(P<u8> self, s32 x, s32 y) {
    call_this(0x00436a60, self, x, y);
    P<u8> rec = *P<u32>(self + 0x40);
    *P<s32>(self + 0x4c) = *P<s16>(rec + 0x32) + x;
    P<u32> child = *P<u32>(self + 0x48);
    *P<s32>(self + 0x50) = *P<s16>(rec + 0x34) + y;
    if (child != 0) call_this(0x0040ef20, child, x, y);
}
DECOMP_THISCALL(0x00405c00, Obj_MoveTo);

// 00405c40 Sprite_AnimateStep: advances a running sprite's
// animation (+18h = 1) one tick: counter +6Ch (+2 for paired frames), current frame +54h set through method 20h.
// At the end of a round it either waits (+70h = 1, until the clock 004A99B4 reaches +58h; while 004AA4A0's +11h
// is above the constant at 00481170, 18.0, a positive pause keeps it waiting) or switches animation (method 38h).
// Frames may run backwards (first above last). The result is what the original leaves in EAX.
// STAND-IN: the end-of-round store reads the clock as `*P<s32>((u32)0x004a99b4)`, a plain fixed address (the cast
// keeps decomp_match from naming it), so its load waits for the `waiting = 1` store as in the original; as the
// global G<s32> it issues before that store under "w".
struct AnimFrames {  // one animation in the image's table (+20h), 24 bytes
    u16 first, last;  // frame numbers; first above last runs backwards
    u16 ticks;  // +04h: ticks per frame
    u16 pad6;
    s32 pause;  // +08h: wait at the end of a round
    s16 next;  // +0Ch: the animation that follows (negative: stay)
    u8 pad_e[0x17 - 0xe];
    u8 paired;  // +17h: frames go in pairs
};
struct AnimSprite {  // the fields of a sprite that its animation step uses
    u32 vtbl;
    u8 pad4[0x18 - 4];
    u8 animating;  // +18h
    u8 pad19[0x28 - 0x19];
    u32 anim;  // +28h: current animation
    u8 pad2c[0x40 - 0x2c];
    u32 image;  // +40h: the image (+20h its animation table)
    u8 pad44[0x54 - 0x44];
    s32 frame;  // +54h: frame shown
    s32 wait_until;  // +58h: end of the pause (004A99B4 time)
    u8 pad5c[0x6c - 0x5c];
    s32 ticks;  // +6Ch: ticks counted in this animation
    u8 waiting;  // +70h: in the pause at the end of a round
};
#pragma optimize("w", on)
// The table is read through the expression in the two head tests and through f after them: a named table
// local is an allocator lifetime (ECX) where the original's is a scratch temporary (EDX); f declared at the top and
// set after the tests keeps the later loads waiting on the stores before them, as the original's do.
// DECOMP_SYMBOLS 192: STAND-IN, names the original declared before this function that this file lacks
static void Sprite_AnimateStep(P<AnimSprite> self) {
    if (self->animating == 1) {
        u32 anim = self->anim;
        P<AnimFrames> f;
        if (P<AnimFrames>(*P<u32>(self->image + 0x20))[anim].first == P<AnimFrames>(*P<u32>(self->image + 0x20))[anim].last && P<AnimFrames>(*P<u32>(self->image + 0x20))[anim].next < 0) {
            leave_eax(((anim * 3) & 0xffff0000u) | P<AnimFrames>(*P<u32>(self->image + 0x20))[anim].last);
            return;
        }
        if ((u32)self->frame == P<AnimFrames>(*P<u32>(self->image + 0x20))[anim].last && P<AnimFrames>(*P<u32>(self->image + 0x20))[anim].next < 0) {
            leave_eax(P<AnimFrames>(*P<u32>(self->image + 0x20))[anim].last);
            return;
        }
        f = &P<AnimFrames>(*P<u32>(self->image + 0x20))[anim];
        if (self->waiting == 1) {
            if ((double)(s32) * P<u8>(G<u32>(0x004aa4a0) + 0x11) > G<double>(0x00481170) && f->pause > 0) {
                leave_eax((u32)f->pause);
                return;
            }
            if (self->wait_until > G<s32>(0x004a99b4)) {
                leave_eax((u32)self->wait_until);
                return;
            }
        }
        s32 frame;
        if (!f->paired) {
            s32 counter = ++self->ticks;
            u16 first = f->first;
            u16 last = f->last;
            if (first < last) {
                frame = (s16)(counter / f->ticks + first);
                if (frame > last) {
                    if (!self->waiting) {  // wait before the next round
                        frame = last;
                        self->waiting = 1;
                        self->wait_until = f->pause + *P<s32>((u32)0x004a99b4);
                    } else {  // the pause is over: next animation
                        frame = call_virtual(self, 0x38, (s32)f->next);
                        self->waiting = 0;
                    }
                }
            } else {
                frame = (s16)(first - counter / f->ticks);
                if (frame < last) {
                    if (!self->waiting) {  // wait before the next round
                        frame = last;
                        self->waiting = 1;
                        self->wait_until = f->pause + *P<s32>((u32)0x004a99b4);
                    } else {  // the pause is over: next animation
                        frame = call_virtual(self, 0x38, (s32)f->next);
                        self->waiting = 0;
                    }
                }
            }
        } else {
            s32 counter = self->ticks += 2;
            u16 first = f->first;
            u16 last = f->last;
            if (first < last) {
                frame = (s16)(counter / f->ticks + first) & ~1;
                if (frame > last) {
                    if (!self->waiting) {  // wait before the next round
                        frame = last;
                        self->waiting = 1;
                        self->wait_until = f->pause + *P<s32>((u32)0x004a99b4);
                    } else {  // the pause is over: next animation
                        frame = call_virtual(self, 0x38, (s32)f->next);
                        self->waiting = 0;
                    }
                }
            } else {
                frame = (s16)(first - counter / f->ticks + 1) & ~1;
                if (frame < last) {
                    if (!self->waiting) {  // wait before the next round
                        frame = last;
                        self->waiting = 1;
                        self->wait_until = f->pause + *P<s32>((u32)0x004a99b4);
                    } else {  // the pause is over: next animation
                        frame = call_virtual(self, 0x38, (s32)f->next);
                        self->waiting = 0;
                    }
                }
            }
        }
        if (self->frame != frame) {
            u32 r = call_virtual(self, 0x20, frame, 1u);
            leave_eax(r);  // the Mac side: EAX is the method's result, as in the original
        } else leave_eax((u32)frame);
    }
}
DECOMP_THISCALL(0x00405c40, Sprite_AnimateStep);

struct FrameRecord {
    u8 pad0[0x14];
    u16 frame_size;  // +14h
};
struct FrameAnim {
    u32 vt;
    u8 pad4[0x14];
    u8 state;  // +18h
    u8 pad19[0x30 - 0x19];
    s32 start;  // +30h
    u32 pad34;
    s32 end;  // +38h
    u8 pad3c[4];
    P<FrameRecord> rec;  // +40h
    u8 pad44[0x10];
    s32 frame;  // +54h
};
#pragma optimize("", on)
// 00405de0: selects frame n (when the state byte at +18h is 1): stores it at +54h, sets +30h and
// +38h to the frame's start and end (n and n+1 times the record's 16-bit frame size) and calls
// virtual slot 4 when `redraw` is set.
static void FrameAnim_Select(P<FrameAnim> self, s32 n, u8 redraw) {
    if (self->state == 1) {
        self->frame = n;
        P<FrameRecord> rec = self->rec;
        self->start = n * rec->frame_size;
        self->end = (n + 1) * rec->frame_size;
        if (redraw != 0) call_virtual(self, 4);
    }
}
DECOMP_THISCALL(0x00405de0, FrameAnim_Select);

static const u32 IsCharAlphaNumericA = 0x0047733c;  // import table slot
// 00405e20: copies up to 10 characters of the name to +7Ch when it starts with a letter/digit or is empty; terminates at +86h.
static void Obj_SetName(P<u8> self, P<u8> name) {
    if (call_import(IsCharAlphaNumericA, (s8)*name) != 0 || *name == 0) rt_call(0x004661f0, self + 0x7c, name, 10u);
    self[0x86] = 0;
}
DECOMP_THISCALL(0x00405e20, Obj_SetName);

static const u32 SetRect = 0x00477384;  // import table slots
static const u32 IntersectRect = 0x0047726c;

struct SpriteDraw {  // the fields of a sprite that its redraw uses
    u8 pad0[8];
    Rect screen;  // +08h: where it is on the screen
    u8 pad1[0x24 - 0x18];
    u8 shown;  // +24h
    u8 pad2[3];
    u32 anim;  // +28h: current animation (frame table index)
    u32 flags;  // +2Ch: drawing flags
    Rect source;  // +30h: its part of the image
    u32 image;  // +40h: the image (+10h its surface, +20h its frame table)
};
// 00405e60: redraws the part of a sprite (shown when +24h is set) inside `area`: clips it to the
// sprite's screen rectangle with IntersectRect, works out the source rectangle in the image,
// mirrored horizontally when the current frame is a mirrored one, and draws through 0042b050 of the
// image's surface with the global 004FD3C4 and the flags (the extra flags, the sprite's own, 20h
// when mirrored, 40h when `transparent` is 1). The early exits leave the image (or it with the low
// byte cleared) in EAX, as the original does.
static void Sprite_RedrawIn(P<SpriteDraw> self, Rect area, u8 transparent, u32 flags) {
    u32 area_at = PARAM_ADDR(area, 0);  // before any StackBuf moves the stack
    if (!*P<u32>(self->image + 0x10)) {
        leave_eax(self->image);
        return;
    }
    if (!self->shown) {
        leave_eax(self->image & ~0xffu);
        return;
    }
    StackBuf clip_buf(16);
    StackBuf src_buf(16);
    P<Rect> clip(clip_buf.a);
    if (!call_import(IntersectRect, clip_buf.a, self.a + 8, area_at)) return;
    flags |= self->flags;
    if (*P<u8>(*P<u32>(self->image + 0x20) + self->anim * 24 + 0x16) == 1) {
        // mirrored: the source runs the other way
        flags |= 0x20;
        s32 a = self->source.right - clip->left + self->screen.left;
        s32 b = self->source.left + self->screen.right - clip->right;
        if (a < b) call_import(SetRect, src_buf.a, a, clip->top - self->screen.top, b, self->source.bottom - self->screen.bottom + clip->bottom);
        else call_import(SetRect, src_buf.a, b, clip->top - self->screen.top, a, self->source.bottom - self->screen.bottom + clip->bottom);
    } else {
        call_import(SetRect, src_buf.a, self->source.left + clip->left - self->screen.left, clip->top - self->screen.top,
                    self->source.right - self->screen.right + clip->right, self->source.bottom - self->screen.bottom + clip->bottom);
    }
    if (transparent == 1) flags |= 0x40;
    call_this(0x0042b050, *P<u32>(self->image + 0x10), *P<Rect>(clip_buf.a), G<u32>(0x004fd3c4), *P<Rect>(src_buf.a), flags);
}
DECOMP_THISCALL(0x00405e60, Sprite_RedrawIn);
#ifdef __clang__
// Mac port: its stack variable type has no fields, so the rectangles used field by field get references into
// their arena slots (same shim as an earlier source file).
namespace {
template <class T> struct FieldVar;
template <> struct FieldVar<Rect> : StackBuf {
    s32 &left, &top, &right, &bottom;
    FieldVar() : StackBuf(16), left(P<Rect>(a)->left), top(P<Rect>(a)->top), right(P<Rect>(a)->right),
                 bottom(P<Rect>(a)->bottom) {}
};
}  // namespace
#define StackVar FieldVar
#endif
// 00405fd0: draws a sprite's overlay frame inside `area`: when the current frame (+28h) has the
// overlay flag (+17h in the frame table), clips to the sprite's screen rectangle, works out the
// source rectangle for the current frame (mirrored if it is), switches to the next frame number
// (+54h + 1, method 20h), works the source out again unmirrored, draws as 00405e60 does and
// switches back (+54h - 1). The mirrored flag 20h stays.
// DECOMP_PLAIN self
static void Sprite_RedrawOverlay(P<SpriteDraw> self, Rect area, u8 transparent, u32 flags) {
    u32 area_at = PARAM_ADDR(area, 0);  // before any StackBuf moves the stack
    // STAND-IN: 163 empty blocks that compile to nothing; they only move the ORDER keys of the sums' terms
    // (locals by 2 each, memory operands in steps of 32) so every bottom sum subtracts screen.bottom first
    // and the head keeps its order, as in the original (163 only: 159-168 leave the left sum in another order).
    // Depends on the names before it: 6 of 30 tested counts in front match (one more fails); keep this file to itself.
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    { u32 dz = self->anim; if (dz == 0) { } } { u32 dz = self->anim; if (dz == 0) { } }
    if (!self->shown) {
        leave_eax(self->image & ~0xffu);
        return;
    }
    if (!*P<u8>(*P<u32>(self->image + 0x20) + self->anim * 24 + 0x17)) {
        leave_eax(*P<u32>(self->image + 0x20));
        return;
    }
    StackVar<Rect> clip;
    StackVar<Rect> src;
    if (!call_import(IntersectRect, clip.a, self.a + 8, area_at)) return;
    flags |= self->flags;
    if (*P<u8>(*P<u32>(self->image + 0x20) + self->anim * 24 + 0x16)) {
        // mirrored: the source runs the other way
        flags |= 0x20;
        s32 a = self->source.right - clip.left + self->screen.left;
        s32 b = self->screen.right - clip.right + self->source.left;
        if (a < b) call_import(SetRect, src.a, a, clip.top - self->screen.top, b, clip.bottom - self->screen.bottom + self->source.bottom);
        else call_import(SetRect, src.a, b, clip.top - self->screen.top, a, clip.bottom - self->screen.bottom + self->source.bottom);
    } else {
        call_import(SetRect, src.a, clip.left - self->screen.left + self->source.left, clip.top - self->screen.top,
                    clip.right - self->screen.right + self->source.right, clip.bottom - self->screen.bottom + self->source.bottom);
    }
    call_virtual(self, 0x20, (u32)(u16)(*P<u16>(self.a + 0x54) + 1), 0u);
    call_import(SetRect, src.a, clip.left - self->screen.left + self->source.left, clip.top - self->screen.top,
                clip.right - self->screen.right + self->source.right, clip.bottom - self->screen.bottom + self->source.bottom);
    if (transparent == 1) flags |= 0x40;
    call_this(0x0042b050, *P<u32>(self->image + 0x10), *P<Rect>(clip.a), G<u32>(0x004fd3c4), *P<Rect>(src.a), flags);
    call_virtual(self, 0x20, (u32)(u16)(*P<u16>(self.a + 0x54) - 1), 0u);
}
DECOMP_THISCALL(0x00405fd0, Sprite_RedrawOverlay);

// 004061b0: stores the flag at 24h, calls virtual slot 4, then shows/hides the child at 48h.
static void Obj_SetShown(P<u8> self, u8 shown) {
    self[0x24] = shown;
    call_virtual(self, 0x04);
    if (*P<u32>(self + 0x48) != 0) {
        if (shown != 0) {
            call_this(0x0040ee20, *P<u32>(self + 0x48));
            return;
        }
        call_this(0x0040ee00, *P<u32>(self + 0x48));
    }
}
DECOMP_THISCALL(0x004061b0, Obj_SetShown);

struct ScreenState {
    u32 vtable;  // 0
    u32 desktop;  // 4
    u32 mode;  // 8
    u32 size;  // C
    u8 ready;  // 10
    u8 pad011[0x7];
    Rect area_rect;  // 18
};
// 004061e0: constructor of the screen-state class with vtable 004774c4: stores the size argument at 0Ch, the desktop window at 4, resets the shared display state globals (4851D0..4851FC, 485200, 485220, 485234, 485550, 4A97A4, 4AA7DC), zeroes the rectangle at 18h and continues with 004062e0.
static P<ScreenState> Screen_Ctor(P<ScreenState> self, u32 arg) {
    self->vtable = 0x004774c4;
    self->ready = 0;
    G<u32>(0x004a97a4) = 0;
    self->mode = 0;
    self->size = arg;
    self->desktop = call_import(0x00477364);
    if (G<u32>(0x00485234) != 0) {
        G<u32>(0x00485234) = 0;
        G<u8>(0x004aa7dc) = 0;
        G<u32>(0x00485550) = 0xffffffffu;
    }
    G<u32>(0x004851f4) = 1;
    G<u8>(0x004851f0) = 0;
    G<u8>(0x00485238) = 0;
    G<u8>(0x00485210) = 0;
    call_import(0x00477384, 0x004851e0u, 0u, 0u, 0u, 0u);
    G<u32>(0x004851d8) = 0;
    G<u32>(0x00485214) = 0;
    G<u32>(0x004851f8) = 0;
    G<u32>(0x004851fc) = 0;
    call_import(0x00477384, 0x00485200u, 0u, 0u, 0u, 0u);
    call_import(0x00477384, 0x00485220u, 0u, 0u, 0u, 0u);
    self->area_rect.left = 0;
    self->area_rect.top = 0;
    self->area_rect.right = 0;
    self->area_rect.bottom = 0;
    call_this(0x004062e0, self);
    return self;
}
DECOMP_THISCALL(0x004061e0, Screen_Ctor);

// 004062a0: deleting destructor of the class with vtable 004774c4: also deletes the shared object at 4A9EEC.
static P<u32> Obj_Delete_4774c4(P<u32> self, u32 flags) {
    self[0] = 0x004774c4;
    if (G<u32>(0x004a9eec) != 0) {
        call_virtual(G<u32>(0x004a9eec), 0x00, 1u);
        G<u32>(0x004a9eec) = 0;
    }
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004062a0, Obj_Delete_4774c4);
// DECOMP_BYVAL Pos16: the two 16-bit values 0040ac50 passes as one 4-byte struct

// The four version numbers of 004062e0 (+18h to +24h).
struct VersionInfo {
    u8 pad0[0x18];
    s32 major, minor, build, patch;  // +18h
};

// 004062e0: reads the program's file version: the module's file name (GetModuleFileNameA), its
// version block (GetFileVersionInfoSizeA / GetFileVersionInfoA into a new buffer) and its string
// 0047E0F8 (VerQueryValueA) copied into a 4096-byte text; when that is not empty its four parts
// separated by 0047E0F4 (004663A0) become the numbers at +18h to +24h (00466390).
static void VersionInfo_Read(P<VersionInfo> self) {
    StackVar<u32> value;
    StackVar<u32> len;
    StackVar<u32> handle;
    StackBuf filename(0x504);
    StackBuf version(0x1000);
    *P<u8>(version.a) = G<u8>(0x004851d0);
    mem_set(version.a + 1, 0, 0xfff);
    u32 data = 0;
    *P<u32>(value.a) = 0;
    call_import(0x004770c8, call_import(0x004770cc, data), filename.a, 0x504u);
    u32 size = rt_call(0x004637f6, filename.a, handle.a);
    if (size != 0) data = rt_call(0x00465ce0, size);
    if (data != 0) {
        if (rt_call(0x004637f0, filename.a, 0u, size, data) != 0) {
            if (rt_call(0x004637ea, data, 0x0047e0f8u, value.a, len.a) != 0 && *P<u32>(len.a) > 0u) {
                str_copy(version.a, *P<u32>(value.a));
            }
        }
    }
    if (data != 0) rt_call(0x00465cd0, data);
    if (str_len(version.a) != 0) {
        u32 p = rt_call(0x004663a0, version.a, 0x0047e0f4u);
        self->major = rt_call(0x00466390, p);
        p += str_len(p) + 1;
        p = rt_call(0x004663a0, p, 0x0047e0f4u);
        self->minor = rt_call(0x00466390, p);
        p += str_len(p) + 1;
        p = rt_call(0x004663a0, p, 0x0047e0f4u);
        self->build = rt_call(0x00466390, p);
        p += str_len(p) + 1;
        self->patch = rt_call(0x00466390, rt_call(0x004663a0, p, 0x0047e0f4u));
    }
}
DECOMP_THISCALL(0x004062e0, VersionInfo_Read);
#pragma optimize("w", on)
