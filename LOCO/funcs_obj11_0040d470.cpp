// obj11_0040d470: object 11 of the game code, functions 0040d470..0040e520; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
#include <math.h>
#include <stdlib.h>

struct CellRecord {
    u8 pad0[0x28];
    u16 w;  // +28h
    u16 h;  // +2Ah
    u16 pad2c;
    s16 x;  // +2Eh: grid cell, then pixels
    s16 y;  // +30h
};
struct CellOwner {
    u8 pad0[0xa8];
    s32 max_column;  // +A8h
};
struct CellObject {
    u8 pad0[8];
    Rect area;  // +8
    u8 pad18[0xc];
    P<CellOwner> owner;  // +24h
    u8 pad28[4];
    u8 flags;  // +2Ch
    u8 pad2d[0x17];
    P<CellRecord> rec;  // +44h
};
// 0040d470: places the object from its grid cell (+2Eh, +30h of the record at +44h): cell to
// pixels (x * 57 - 50, y * 57 - 40), the rectangle at +8 from the record's size (+28h, +2Ah); with
// bit 1 of +2Ch set raises the owner's (+24h) value at +A8h to x / 57 - 2 if smaller.
static void CellObject_Place(P<CellObject> self) {
    if (self->rec->y < 4) {
        self->rec->x = self->rec->x * 0x39 - 0x32;
        self->rec->y = self->rec->y * 0x39 - 0x28;
        P<CellRecord> r = self->rec;
        call_import(0x00477384, P<Rect>(&self->area), (s32)r->x, (s32)r->y, r->w + (s32)r->x, r->h + (s32)r->y);
        if ((self->flags & 2) != 0) {
            s32 v = self->rec->x / 0x39 - 2;
            if (self->owner->max_column < v) self->owner->max_column = v;
        }
    }
}
DECOMP_THISCALL(0x0040d470, CellObject_Place);

struct Child40d {  // fields set by the constructor 0040d500 (the class made in 0044c220)
    u32 vtable;
    u8 pad04[4];
    Rect area;                 // +08h
    u8 f18;                    // +18h: 1 when it can be used
    u8 pad19[0x24 - 0x19];
    u8 f24;                    // +24h
    u8 pad25[0x424 - 0x25];
    u8 f424;                   // +424h
    u8 pad425[3];
    u32 owner;                 // +428h
    u32 arg;                   // +42Ch
    u32 sub0, sub1;            // +430h, +434h: 20h-byte parts (0040b500)
    u16 s438, s43a;            // +438h, +43Ah
    u8 f43c;                   // +43Ch
    u8 pad43d[3];
    u32 f440, f444;            // +440h, +444h
    u16 s448;                  // +448h
    u8 pad44a[2];
    u32 f44c;                  // +44Ch
};

static const u32 SetRect = 0x00477384;

// 0040d500: constructor (base 00405790 with -1, 0, 0; member 00442850 at +88h): when the base set
// +18h to 1 it makes the two 20h-byte parts (0040b500, argument `flag`) and sets up the view.
static P<u8> Child40d_Construct(P<u8> self, u32 owner, u32 arg, u8 flag) {
    base_ctor(0x00405790, self, owner, 0xffffffffu, 0u, 0u);
    member_ctor(0x00442850, self + 0x88);
    P<Child40d> o = self;
    *P<u32>(self) = 0x00477590;
    o->sub0 = 0;
    o->sub1 = 0;
    o->f44c = 0;
    o->owner = owner;
    if (o->f18 == 1) {
        o->arg = arg;
        o->sub0 = new_object(0x20, 0x0040b500, (u8)flag);
        o->sub1 = new_object(0x20, 0x0040b500, (u8)flag);
        o->s438 = 0;
        o->s43a = 0;
        o->f43c = 0;
        if (flag == 0) {
            o->f444 = 2;
            o->f440 = 0;
        } else {
            o->f444 = 0;
            o->f440 = 2;
        }
        o->s448 = 0;
        call_import(SetRect, (u32)o + 8, 0u, 0u, 0u, 0u);
        call_this(0x00405de0, self, (u32)o->s438, 1u);
        o->f424 = 0;
        o->f24 = 0;
    }
    return self;
}
DECOMP_CONSTRUCTOR(0x0040d500, Child40d_Construct);
// DECOMP_COMPILER_MADE M_0040d500: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Obj_Delete_0040d680(P<u32> self, u32 flags) {
    call_this(0x0040d680, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0040d660, Obj_Delete_0040d680);

// 0040d680: destructor of the class with vtable 00477590: deletes the objects at +430h and
// +434h (virtual deleting destructor), hands back the rectangle at +8 to 00455840 of the
// global 004AAD08 when the object at +44Ch is not flagged (byte +88h), clears it, destroys the
// member at +88h (00442a00), then its base (00405870).
static void Obj477590_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477590;
    u32 held = *P<u32>(self + 0x430);
    if (held != 0) {
        call_virtual(held, 0, 1u);
        *P<u32>(self + 0x430) = 0;
    }
    held = *P<u32>(self + 0x434);
    if (held != 0) {
        call_virtual(held, 0, 1u);
        *P<u32>(self + 0x434) = 0;
    }
    if (*P<u32>(self + 0x44c) != 0) {
        if (*P<u8>(*P<u32>(self + 0x44c) + 0x88) == 0) {
            call_this(0x00455840, 0x004aad08u, *P<Rect>(self + 8));
        }
        *P<u32>(self + 0x44c) = 0;
    }
    member_dtor(0x00442a00, self + 0x88);
    base_dtor(0x00405870, self);
}
DECOMP_DESTRUCTOR(0x0040d680, Obj477590_Destroy);

// 0040d750: address of the sub-object at 88h when the flag at 424h is set, else 0.
static u32 Obj_SubObjectIfSet(P<u8> self) {
    if (self[0x424] != 0) return self + 0x88;
    return 0;
}
DECOMP_THISCALL(0x0040d750, Obj_SubObjectIfSet);

// The record's two texts (structs, so a record's copy moves each as one block) and one 6-byte cell
// of its table at +96h (arrays are copied one element at a time).
struct RecName15 { char c[0x15]; };
struct RecName14 { char c[0x14]; };
#pragma pack(2)
struct RecCell {
    u32 a;
    u16 b;
};
#pragma pack()
// The 39Ch-byte record (a class with a virtual table: its copy leaves the table pointer alone).
#ifdef __clang__
struct Record39c {  // the port's view: the table pointer as a plain field, copied member by member as below
    u32 vt;
    u16 w4;
    u32 d8;
    u32 dc;
    RecName15 name;  // +10h
    RecName14 text;  // +25h
    u16 w3a;
    u32 d3c;
    u8 b40, b41, b42;
    u8 table[0x50];  // +43h
    u8 b93, b94, b95;
    RecCell cells[0x80];  // +96h
    u32 d398;
    Record39c& operator=(const Record39c& o) {
        w4 = o.w4; d8 = o.d8; dc = o.dc; name = o.name; text = o.text; w3a = o.w3a; d3c = o.d3c;
        b40 = o.b40; b41 = o.b41; b42 = o.b42;
        for (u32 i = 0; i < 0x50; i++) table[i] = o.table[i];
        b93 = o.b93; b94 = o.b94; b95 = o.b95;
        for (u32 i = 0; i < 0x80; i++) cells[i] = o.cells[i];
        d398 = o.d398;
        return *this;
    }
};
static_assert(sizeof(Record39c) == 0x39c, "Record39c layout");
#else
struct Record39c {
    virtual void Unused();
    u16 w4;
    u32 d8;
    u32 dc;
    RecName15 name;  // +10h
    RecName14 text;  // +25h
    u16 w3a;
    u32 d3c;
    u8 b40, b41, b42;
    u8 table[0x50];  // +43h
    u8 b93, b94, b95;
    RecCell cells[0x80];  // +96h
    u32 d398;
};
#endif
struct RecordHolder {
    u8 pad0[0x88];
    Record39c copy;  // +88h
    u8 held;  // +424h
};

// 0040d770: keeps a copy of the 39Ch-byte record `rec` at +88h (the flag at +424h says a copy is
// held): with a copy held and a record given it does nothing (false); with none held and a record,
// copies it and sets the flag (true); without a record the flag is cleared (true).
static bool Holder_StoreRecord(P<RecordHolder> self, P<Record39c> rec) {
    if (self->held != 0 && rec != 0) return false;
    if (rec == 0) {
        self->held = 0;
        return true;
    }
    self->held = 1;
    self->copy = *rec;
    return true;
}
DECOMP_THISCALL(0x0040d770, Holder_StoreRecord);

// 0040d890: positions the two child objects (430h, 434h) from a point; returns whether the first exists.
static bool Obj_PlaceChildren(P<u8> self, s32 x, s32 y) {
    if (*P<u32>(self + 0x430) != 0) {
        call_this(0x0040b740, *P<u32>(self + 0x430), x, y, 0u);
        P<u32> first = *P<u32>(self + 0x430);
        call_this(0x0040b740, *P<u32>(self + 0x434), first[3] + 0x16, first[4], 0u);
        call_this(0x0040d8e0, self);
        return true;
    }
    return false;
}
DECOMP_THISCALL(0x0040d890, Obj_PlaceChildren);

// STAND-IN FUNCTION StandIn_0040d8e0_fold: INFERRED, made up (INFERRED.md, "Functions that the linker merged"). LINK keeps one of
// several identical functions, and which one depends on the size, the number of references and the place of every
// function in the link, dropped ones included. One of a set of 12 dropped functions.
// Known: nothing but the set's result. This one: 64 bytes that refers to nothing, in front of 0040d8e0.
#ifndef __clang__  // context only (VC5): dropped by the linker, only its size, references and place count
void StandIn_0040d8e0_fold(u32 *p) { p[1] = 1; p[2] = 2; p[3] = 3; p[4] = 4; p[5] = 5; p[6] = 6; p[7] = 7; }
#endif

struct OffsetPair { s16 x, y; };
// The record of 0040d8e0: its size at +14h, the offsets of its entries at +168h.
struct PlaceRec {
    u8 pad0[0x14];
    u16 w, h;  // +14h
    u8 pad18[0x168 - 0x18];
    OffsetPair offs[1];  // +168h
};
struct PlaceAnchor { u8 pad0[0xc]; s32 x, y; };
struct Placed {
    u32 vtable;
    u32 f4;
    s32 left, top, right, bottom;  // +8
    u8 pad18[0x40 - 0x18];
    P<PlaceRec> rec;  // +40h
    u8 pad44[0x430 - 0x44];
    P<PlaceAnchor> anchor;  // +430h
    u8 pad434[4];
    u16 entry;  // +438h
};

// 0040d8e0: places the object relative to the anchor object at +430h: top-left = the anchor's
// position (+0Ch, +10h) minus the offsets of entry +438h of the record at +40h, size from the
// record's size (+14h, +16h); then virtual slot 0Ch with the new position.
static void Placed_FromAnchor(P<Placed> self) {
    P<PlaceRec> rec = self->rec;
    u32 entry = self->entry;
    self->left = self->anchor->x - rec->offs[entry].x;
    self->top = self->anchor->y - rec->offs[entry].y;
    self->right = rec->w + self->left;
    self->bottom = rec->h + self->top;
    call_virtual(self, 0xc, self->left, self->top);
}
DECOMP_THISCALL(0x0040d8e0, Placed_FromAnchor);

// The route piece under the train's end that leads: the last car's front view
// (+434h) going forwards (+8 = 0), the first car's back view (+430h) backwards.
static inline u32 Train_LeadPiece(u32 train) {
    if (*P<u32>(train + 8) == 0) return *P<u32>(*P<u32>(*P<u32>(train + 0x10 + *P<u16>(train + 0xc) * 4) + 0x434) + 0x14);
    return *P<u32>(*P<u32>(*P<u32>(train + 0x10) + 0x430) + 0x14);
}
struct CarView {  // a car's route view (see 0040c580): the fields used here
    u8 pad[0x10];
    s32 pos;  // +10h: position along the piece's route
    u32 piece;  // +14h: the piece it is on
    u32 end;  // +18h
};
struct CarPiece {  // the fields of a piece used here
    u8 pad[0x14];
    s32 route_len;  // +14h: its route length
};
// 0040d940: one step of a car (its two route views +430h back and +434h front,
// see 0040c580) for `train` and its step count `moves`. On a turntable-like
// piece (+10Ch = 5 under both views, its kind 63Ah = 5) 0040dc20 does the step;
// on other kind-5 pieces +448h says whether the car is fully on it; elsewhere
// it's 0 and 0044cab0 updates the train. Otherwise both views step (0040c580);
// when one moved, the car's old rectangle is marked for redrawing (00455840),
// it turns to the direction (0040df80), shows its frame (+438h, method 20h) and
// is placed (0040d8e0). Then arrival (+440h: 1 at a station end, 0040e2a0; 4 or
// with the train's +60h = 4, 0040e340) and vertical arrival (+64h, 0040db90).
// Last, a station piece the train has left is freed (+11Ch back to 0).
// (The 0040df80 argument is read into a local `dir` first, as the original does.)
static void Car_Step(P<u8> self, u32 train, u32 moves) {
    bool done = false;
    u32 lead = Train_LeadPiece(train);
    u32 back = *P<u32>(*P<u32>(self + 0x430) + 0x14);
    if (back != 0) {
        u32 front = *P<u32>(*P<u32>(self + 0x434) + 0x14);
        if (front != 0) {
            if (*P<u32>(back + 0x10c) == 5 && *P<u32>(front + 0x10c) == 5 && back == front) {
                *P<u8>(train + 0x2c) = 1;
                P<CarView> view(*P<u32>(self + 0x430));
                u32 piece = view->piece;
                P<CarView> other;
                if (*P<u8>(*P<u32>(piece + 0x40) + 0x63a) == 5) {
                    done = call_this<bool>(0x0040dc20, self, train, moves);
                } else if (view->pos <= P<CarPiece>(piece)->route_len - 0x20 &&
                           (other = P<CarView>(*P<u32>(self + 0x434)), other->pos <= P<CarPiece>(other->piece)->route_len - 0x20) &&
                           other->piece == piece) {
                    *P<u16>(self + 0x448) = 1;
                    done = false;
                } else {
                    *P<u16>(self + 0x448) = 0;
                    done = false;
                }
            } else {
                *P<u16>(self + 0x448) = 0;
                call_this(0x0044cab0, train);
            }
        }
    }
    if (!done) {
        u8 moved_back = call_this<u8>(0x0040c580, *P<u32>(self + 0x430), train, self);
        u8 moved_front = call_this<u8>(0x0040c580, *P<u32>(self + 0x434), train, self);
        if (moved_back == 1 || moved_front == 1) {
            call_this(0x00455840, 0x004aad08u, *P<Rect>(self + 8));
            u32 dir = *P<u32>(train + 8);
            call_this(0x0040df80, self, dir);
            call_virtual(self, 0x20, (u32)*P<u16>(self + 0x438), 1u);
            call_this(0x0040d8e0, self);
        }
        u32 state = *P<u32>(train + 0x60);
        if (state != 0) {
            switch (*P<u32>(self + 0x440)) {
                case 0:
                    if (state == 4) call_this(0x0040e340, self, train);
                    break;
                case 1:
                    if (*P<u32>(train + 8) == 0 && *P<u32>(*P<u32>(self + 0x434) + 0x18) == 2) call_this(0x0040e2a0, self, train);
                    else if (*P<u32>(train + 8) == 1 && *P<u32>(*P<u32>(self + 0x430) + 0x18) == 2) call_this(0x0040e2a0, self, train);
                    break;
                case 4:
                    call_this(0x0040e340, self, train);
                    break;
            }
        }
        if (*P<u32>(train + 0x64) != 0) call_this(0x0040db90, self, train);
    }
    if (lead != 0 && *P<u32>(lead + 0x40) != 0 && call_this<u8>(0x0044bd10, *P<u32>(lead + 0x40)) == 1) {
        u32 now = Train_LeadPiece(train);
        if (*P<u32>(now + 0x40) != 0 && call_this<u8>(0x0044bd10, *P<u32>(now + 0x40)) != 1 && *P<u32>(lead + 0x11c) == 1)
            *P<u32>(lead + 0x11c) = 0;
    }
}
DECOMP_THISCALL(0x0040d940, Car_Step);

// 0040db90: reacts to an event record: type at +64h (0: ignore; 1: when side +8 is 0 and the object at 434h has state 1, or side is 1 and the object at 430h has state 1, run 0040e440; other types: with the mode at 444h = 5 run 0040e520, with mode 4 and both objects idle, reset the mode to 0).
static void Obj_HandleEvent(P<u8> self, P<u8> ev) {
    if (*P<s32>(ev + 0x64) != 0) {
        if (*P<s32>(ev + 0x64) == 1) {
            if (*P<s32>(ev + 8) == 0 && *P<s32>(*P<u32>(self + 0x434) + 0x1c) == 1) {
                call_this(0x0040e440, self, ev);
                return;
            }
            if (*P<s32>(ev + 8) == 1 && *P<s32>(*P<u32>(self + 0x430) + 0x1c) == 1) {
                call_this(0x0040e440, self, ev);
                return;
            }
        } else {
            if (*P<s32>(self + 0x444) == 5) {
                call_this(0x0040e520, self, ev);
                return;
            }
            if (*P<s32>(self + 0x444) == 4 && *P<s32>(*P<u32>(self + 0x430) + 0x1c) == 0 && *P<s32>(*P<u32>(self + 0x434) + 0x1c) == 0)
                *P<s32>(self + 0x444) = 0;
        }
    }
}
DECOMP_THISCALL(0x0040db90, Obj_HandleEvent);

struct TrackPoint { s16 x, y; };
#ifdef __clang__
typedef P<TrackPoint> TrackPointRef;
#else
typedef TrackPoint* TrackPointRef;
#endif
struct Track {  // a track piece's path
    u8 pad_0[0x630];
    TrackPointRef points;  // +630h: the path's points, relative to the piece
    u8 pad_634[2];
    u16 count;  // +636h
};
struct TrackItem {  // a track piece on the map
    u8 pad_0[0x40];
    P<Track> track;  // +40h
    u8 pad_44[0x88 - 0x44];
    s16 x;  // +88h: its cell
    s16 y;  // +8Ah
};
struct TrainEnd {  // one end of a train on its path
    u32 vtable;
    s32 dir;  // +4: 1 forward along the path, 0 back
    s32 pos;  // +8: the point on the path
    s32 x;  // +Ch
    s32 y;  // +10h
    P<TrackItem> item;  // +14h: the piece it is on
};
struct TrainSprite {
    u8 pad_0[0x168];
    TrackPoint hot[1];  // +168h: the hot spot of each frame
};
struct Train {
    u32 vtable;
    u32 pad_4;
    Rect area;  // +8
    u8 pad_18[0x40 - 0x18];
    P<TrainSprite> sprite;  // +40h
    u8 pad_44[0x430 - 0x44];
    P<TrainEnd> front;  // +430h
    P<TrainEnd> back;  // +434h
    u16 frame;  // +438h
    u8 pad_43a[0x448 - 0x43a];
    u16 slow;  // +448h
};
struct TrainStep {
    u8 pad_0[8];
    u32 backward;  // +8
    u8 pad_c[0x2c - 0xc];
    u8 moved;  // +2Ch
};

// 0040dc20: moves the train one point along its path (both ends, from the end `step` names): at the path's
// last point (or the first, going back) it only places both ends and returns 0; near the ends sets `slow`;
// otherwise marks the step moved, places both ends, redraws the old area (00455840) and moves the train
// (slot 0Ch) to its lead point less the frame's hot spot, 11 ahead. Returns 1 when it moved.
// DECOMP_PLAIN
static u8 Train_Step(P<Train> self, P<TrainStep> step, u32 unused) {
    P<TrainEnd> end;
    if (step->backward == 0) end = self->front;
    else end = self->back;
    P<Track> track = end->item->track;
    if ((end->dir == 1 && end->pos == track->count - 1) || (end->dir == 0 && end->pos == 1)) {
        self->front->x = track->points[self->front->pos].x + self->front->item->x * 16;
        self->front->y = track->points[self->back->pos].y + self->front->item->y * 16;
        self->back->x = track->points[self->back->pos].x + self->back->item->x * 16;
        self->back->y = track->points[self->back->pos].y + self->back->item->y * 16;
        return 0;
    }
    if (end->dir == 1) {
        if (end->pos > track->count - 0x32) self->slow = 0;
        else if (end->pos > 0x50) self->slow = 1;
        if (end->pos == track->count) return 0;
    } else {
        if (end->pos < 0x32) self->slow = 0;
        else if (end->pos < track->count - 0x55) self->slow = 1;
        if (end->pos == 0) return 0;
    }
    step->moved = 1;
    if (self->front->dir == 1) {
        self->front->pos++;
        self->back->pos++;
    } else {
        self->front->pos--;
        self->back->pos--;
    }
    s32 at;
    if (step->backward == 0) {
        if (self->front->dir == 1) at = self->front->pos - 11;
        else at = self->front->pos + 11;
    } else {
        if (self->front->dir == 1) at = self->back->pos - 11;
        else at = self->back->pos + 11;
    }
    P<TrainEnd> front = self->front;
    front->x = track->points[at].x + front->item->x * 16;
    self->front->y = track->points[at].y + self->front->item->y * 16;
    self->back->x = track->points[self->back->pos].x + self->back->item->x * 16;
    self->back->y = track->points[self->back->pos].y + self->back->item->y * 16;
    call_this(0x00455840, 0x004aad08u, *P<Rect>(&self->area));
    if (step->backward == 0) {
        P<TrainEnd> lead = self->front;
        s32 dir = lead->dir;
        if (dir == 1) {
            P<TrainSprite> sprite = self->sprite;
            call_virtual(self, 0xc, lead->x - sprite->hot[self->frame].x - 11, lead->y - sprite->hot[self->frame].y);
        } else {
            P<TrainSprite> sprite = self->sprite;
            call_virtual(self, 0xc, lead->x - sprite->hot[self->frame].x + 11, lead->y - sprite->hot[self->frame].y);
        }
        return 1;
    } else {
        P<TrainEnd> lead = self->front;
        s32 dir = lead->dir;
        if (dir == 1) {
            P<TrainSprite> sprite = self->sprite;
            call_virtual(self, 0xc, lead->x - sprite->hot[self->frame].x + 11, lead->y - sprite->hot[self->frame].y);
        } else {
            P<TrainSprite> sprite = self->sprite;
            call_virtual(self, 0xc, lead->x - sprite->hot[self->frame].x - 11, lead->y - sprite->hot[self->frame].y);
        }
        return 1;
    }
}
DECOMP_THISCALL(0x0040dc20, Train_Step);

// Something placed on the layout: its position at +0Ch/+10h.
struct Placed_f1 {
    u8 pad0[0xc];
    s32 x;          // +C
    s32 y;          // +10
};

// An object that points from one placed thing (+430h) toward another (+434h): the direction at
// +438h in 256ths of a turn.
struct Pointer40d {
    u8 pad0[0x430];
    P<Placed_f1> from;  // +430
    P<Placed_f1> to;    // +434
    s16 direction;   // +438
};
#pragma intrinsic(abs)

// 0040df80: the direction from `from` to `to`: atan(dy / dx) in degrees put in its quarter
// (0..360; straight lines 0, 90, 180, 270), times 256/720 (0.3555...), 80h stored as 0.
static void Pointer_Aim(P<Pointer40d> self, u32 /*unused*/) {
    double angle = G<double>(0x004775d0);
    s32 x1 = self->from->x;
    s32 y1 = self->from->y;
    s32 x2 = self->to->x;
    s32 y2 = self->to->y;
    double dx, dy;
    if (x1 < x2) dx = (double)(x2 - x1);
    else dx = (double)(x1 - x2);
    if (y1 < y2) dy = (double)(y2 - y1);
    else dy = (double)(y1 - y2);
    if (dx != G<double>(0x004775d0) && dy != G<double>(0x004775d0)) angle = atan(dy / dx) * G<double>(0x004775d8);
    if (x1 > x2 && y1 > y2) angle = G<double>(0x004775e0) - angle;
    else if (x1 > x2 && y1 < y2) angle = angle - G<double>(0x004775e8);
    else if (x1 < x2 && y1 < y2) angle = G<double>(0x004775f0) - angle;
    else if (dy == G<double>(0x004775d0)) {
        if (x1 < x2) angle = G<double>(0x004775d0);
        else angle = G<double>(0x004775e0);
    }
    if (dx == G<double>(0x004775d0)) {
        if (y1 < y2) angle = G<double>(0x004775f8);
        else angle = G<double>(0x00477600);
    }
    self->direction = (s16)(angle * G<double>(0x00477608));
    if (self->direction == 0x80) self->direction = 0;
}
DECOMP_THISCALL(0x0040df80, Pointer_Aim);
#pragma function(abs)

// 0040e0d0: the value at 428h when the field at 40h is set, else -1.
static u32 Obj_ValueIfSet(P<u32> self) {
    if (self[0x40 / 4] != 0) return self[0x428 / 4];
    return 0xffffffffu;
}
DECOMP_THISCALL(0x0040e0d0, Obj_ValueIfSet);

// 0040e0f0: stores the id at 428h, asks 00405900; when it says yes, stores the kind of the id (0040eb60) at 42Ch. Returns the answer.
static bool Obj_SetKindFor(P<u8> self, s32 id, u32 arg) {
    *P<s32>(self + 0x428) = id;
    bool ok = call_this<bool>(0x00405900, self, id, arg, 0u);
    if (ok) *P<u32>(self + 0x42c) = rt_call(0x0040eb60, id);
    return ok;
}
DECOMP_THISCALL(0x0040e0f0, Obj_SetKindFor);

struct ValueEntry {  // 18h-byte table entry
    u8 pad0[0xe];
    s16 value;        // +0Eh
    u8 pad10[8];
};
struct ValueTable {
    u8 pad0[0x20];
    P<ValueEntry> entries;  // +20h
};
struct ValueUser {
    u8 pad0[0x28];
    s32 index;        // +28h
    u8 pad2c[0x14];
    P<ValueTable> table;    // +40h
};

// 0040e130 helper: entry i of the table (an inline accessor keeps the entry address in its own
// register, `lea eax, [edx+8*eax]`, with the table loaded first, as the original).
static inline P<ValueEntry> Table_Entry(P<ValueTable> t, s32 i) {
    return &t->entries[i];
}
// 0040e130: applies the current entry's 16-bit value (+0Eh of entry `index` (+28h) of the table at +20h
// of the record at +40h) with 00405ab0 when it is not 0.
// DECOMP_SYMBOLS 3: STAND-IN, register choices of 0040e130 in this file
static void Obj_ApplyEntryValue(P<ValueUser> self) {
    P<ValueEntry> e = Table_Entry(self->table, self->index);
    if (e->value != 0) call_this(0x00405ab0, self, (s32)e->value);
}
DECOMP_THISCALL(0x0040e130, Obj_ApplyEntryValue);

// 00455840 ScreenUpdates_MarkRect: compiled in another source file.

// 0042bec0 Image_BlitHalfTransparent: compiled in another source file.

// ---- Redrawing parts of the world ----
// A world piece keeps its screen rectangle at +8, its image's source position
// at +30h/+34h and source size limits at +38h/+3Ch, its layer flag +2Ch, and
// its drawing surface at +40h (whose +10h draws).

static const u32 IntersectRect = 0x0047726c;  // import table slot

// 0040e160: redraws the part of the piece inside the rectangle: clips with
// IntersectRect, works out the matching source rectangle in the piece's image
// (only up to 16 pixels past the rectangle's left/top edge are taken into
// account; the vertical source start for a rectangle below the piece's top is
// the distance alone, without +34h, as in the original), and draws through
// 0042b050 with the global 004FD3C4. False when they don't overlap.
#ifdef __clang__
static bool Piece_RedrawIn(P<u32> self, s32 left, s32 top, s32 right, s32 bottom) {
    (void)right;
    (void)bottom;
    u32 rect = stack_args();  // the rectangle, passed by value: its address is its argument slots
    StackBuf clip(16);
    if (!call_import(IntersectRect, clip.a, self + 2, rect)) return false;
    s32 p_left = (s32)self[2], p_top = (s32)self[3];
    u32 src_x = p_left >= left ? self[0x30 / 4] : ((u32)left - (u32)p_left) + self[0x30 / 4];
    u32 src_y = p_top >= top ? self[0x34 / 4] : ((u32)top - (u32)p_top);
    u32 src_r = (s32)self[4] > (s32)((u32)left + 16) ? ((u32)left - (u32)p_left) + self[0x30 / 4] + 16 : self[0x38 / 4];
    u32 src_b = (s32)self[5] > (s32)((u32)top + 16) ? ((u32)top - (u32)p_top) + 16 : self[0x3c / 4];
    P<u32> c(clip.a);
    u32 c0 = c[0], c1 = c[1], c2 = c[2], c3 = c[3];
    u32 drawer = *P<u32>(self[0x40 / 4] + 0x10);
    call_this(0x0042b050, drawer, c0, c1, c2, c3, G<u32>(0x004fd3c4), src_x, src_y, src_r, src_b, self[0x2c / 4]);
    return true;
}
#else
// The matching form: the rectangle is a by-value Rect parameter and the locals are real stack objects (Windows build only).
struct PieceDraw {  // a world piece as 0040e160 reads it
    u8 pad0[8];
    s32 left, top, right, bottom;  // +8: screen rectangle
    u8 pad1[0x2c - 0x18];
    u32 layer;  // +2Ch
    s32 src_x, src_y, src_r, src_b;  // +30h: source position and limits
    u32 surface;  // +40h: its +10h draws
};
static bool Piece_RedrawIn(P<PieceDraw> self, Rect area) {
    u32 area_at = PARAM_ADDR(area, 0);
    Rect piece_src;
    Rect clip;
    if (call_import(IntersectRect, PARAM_ADDR(clip, 0), (u32)self + 8, area_at)) {
        u32 surface = self->surface;
        if (surface == 0) { }  // STAND-IN: gives surface a second use, so it is spilled early as in the original
        s32 left = self->left;
        s32 src_x;  // STAND-IN: the unused declaration moves the allocator's order
        piece_src.left = left >= area.left ? self->src_x : area.left - left + self->src_x;
        piece_src.top = self->top >= area.top ? self->src_y : area.top - self->top;
        piece_src.right = self->right <= area.left + 16 ? self->src_r : area.left - left + self->src_x + 16;
        piece_src.bottom = self->bottom <= area.top + 16 ? self->src_b : area.top - self->top + 16;
        call_this(0x0042b050, *P<u32>(surface + 0x10), clip, G<u32>(0x004fd3c4), piece_src, self->layer);
        return true;
    }
    return false;
}
#endif
DECOMP_THISCALL(0x0040e160, Piece_RedrawIn);

// Screen-space rectangle stored inside many game objects at offset 8:
// left, top, right, bottom (right and bottom are exclusive in ContainsPoint).
struct ObjRect {
    u32 vtable;
    u32 field_04;
    s32 left, top, right, bottom;  // +08..+14
};

// 0040e250: is the point (x, y) within 16 pixels of this object's rectangle, on
// the given layer? (The layer number is the 16-bit value at offset 448h; the
// fourth argument is unused.)
static bool Obj_NearPointOnLayer(P<u8> self, s16 x, s16 y, s16 layer, u8 /*unused*/) {
    P<ObjRect> r = self;
    bool hit = false;
    if (layer == *P<u16>(self + 0x448))
        hit = r->left <= x + 16 && r->right >= x && r->top <= y + 16 && r->bottom >= y ? true : false;
    return hit;
}
DECOMP_THISCALL(0x0040e250, Obj_NearPointOnLayer);

// 0040e2a0: the same for the mode 2 when the side's object (430h / 434h, side 0: 434h) has state 2: kinds 1..4 test the edges of the world (+10h < 0, +8 > limit 4AAD0C, +14h < 0, +0Ch > limit 4AAD10); then calls virtual slot 24h(0) if the mode at 440h is 2. Returns false.
static bool Obj_UpdateModeEdges(P<u8> self, P<u8> ev) {
    P<u8> mover;
    if (*P<s32>(ev + 8) == 0) mover = *P<u32>(self + 0x434);
    else mover = *P<u32>(self + 0x430);
    if (*P<s32>(mover + 0x18) == 2) {
        switch (*P<u8>(*P<u32>(*P<u32>(mover + 0x14) + 0x40) + 0x63a)) {
        case 1:
            if (*P<s32>(self + 0x10) < 0) *P<u32>(self + 0x440) = 2;
            break;
        case 2:
            if (*P<s32>(self + 0x08) > G<s32>(0x004aad0c)) *P<u32>(self + 0x440) = 2;
            break;
        case 3:
            if (*P<s32>(self + 0x14) < 0) *P<u32>(self + 0x440) = 2;
            break;
        case 4:
            if (*P<s32>(self + 0x0c) > G<s32>(0x004aad10)) *P<u32>(self + 0x440) = 2;
        }
        if (*P<s32>(self + 0x440) == 2) call_virtual(self, 0x24, 0u);
    }
    return false;
}
DECOMP_THISCALL(0x0040e2a0, Obj_UpdateModeEdges);

// The records of 0040e340. Link: a part pointer at +40h. Cell: a link at +14h and a busy count at +18h.
// Slot: two cells at +430h/+434h and a flag at +440h. Event: kind at +8h, the slot index word at +0Ch,
// the slots from +10h, a position at +2Eh/+30h and a flag at +60h. Found: a flag at +11Ch.
struct Link {
    u8 pad[0x40];
    u32 part;
};
struct Cell {
    u8 pad0[0x14];
    P<Link> link;
    s32 busy;
};
struct Slot {
    u32 vtbl;
    u8 pad0[0x430 - 4];
    P<Cell> cellA;
    P<Cell> cellB;
    u8 pad1[0x440 - 0x438];
    s32 flag;
};
struct Event {
    u8 pad0[8];
    s32 kind;
    u16 index;
    u8 pad1[2];
    P<Slot> slots[1];
};
struct EventB {
    u8 pad0[0x2e];
    s16 x, y;
    u8 pad1[0x60 - 0x32];
    s32 flag;
};
struct Found {
    u8 pad[0x11c];
    s32 flag;
};

// 0040e340: when neither cell of this slot is busy and its flag (+440h) is set, clears it and calls
// virtual 24h with 1; stops (false) while the flag is still set. Then, unless the event's own flag
// (+60h) is already clear: kind 0 asks the part of the index'th slot's second cell's link (0044bd10)
// and kind 1 the same through the event's first slot's first cell, clearing the event's flag when it
// is not accepted. With the flag clear it looks up 00455620 (004AAD08, x, y + 1) and, when that
// entry has its +11Ch set, clears it and the event's position (-1, -1). True.
static bool Slot_CheckEvent(P<Slot> self, P<Event> ev) {
    if (self->cellA->busy == 0 && self->cellB->busy == 0) {
        if (self->flag != 0) {
            self->flag = 0;
            call_virtual(self, 0x24, 1u);
        }
    }
    if (self->flag != 0) return false;
    P<EventB> evb = (P<EventB>)(u32)ev;
    if (ev->kind == 0 && ev->slots[ev->index]->cellB->busy == 0) {
        P<Link> link = ev->slots[ev->index]->cellB->link;
        if (link != 0 && link->part != 0) {
            if (!call_this<bool>(0x0044bd10, link->part)) evb->flag = 0;
        }
    } else if (ev->kind == 1) {
        P<Cell> first = ev->slots[0]->cellA;
        if (first->busy == 0 && ev->slots[ev->index]->cellB->link != 0) {
            u32 part = first->link->part;
            if (part != 0 && !call_this<bool>(0x0044bd10, part)) evb->flag = 0;
        }
    }
    if (evb->flag == 0) {
        P<Found> found = call_this(0x00455620, 0x004aad08u, (s16)evb->x, (s16)(evb->y + 1), 0u);
        if (found != 0 && found->flag != 0) {
            found->flag = 0;
            evb->x = -1;
            evb->y = -1;
        }
        return true;
    }
    return false;
}
DECOMP_THISCALL(0x0040e340, Slot_CheckEvent);

// DECOMP_FUNCS 168: names the original declared before this function (the names and functions before it set its registers); without them Visual C++ 5.0
// swaps eax and edx in cases 7 and 9 (was DECOMP_SYMBOLS 12 before the library functions were named)
// 0040e440: after an event for side `ev+8` (0: the object at 430h, 1: the one at 434h): when that object's state (+1Ch) is 1, checks the position against its owner's cell box as 0040cc90 does (kinds 7..10, one edge each) and, inside, sets the mode at 444h to 2; when the mode is 2, calls virtual slot 24h(0). Returns false.
static bool Obj_UpdateMode(P<u8> self, P<u8> ev) {
    u32 two = 2;
    P<u8> mover;
    if (*P<s32>(ev + 8) == 0) mover = *P<u32>(self + 0x430);
    else mover = *P<u32>(self + 0x434);
    if (*P<s32>(mover + 0x1c) == 1) {
        P<u8> owner = *P<u32>(mover + 0x14);
        P<u8> rec = *P<u32>(owner + 0x40);
        switch (rec[0x63a]) {
        case 7:
            if (*P<s32>(self + 0x10) < (s32)(((u32)rec[0x16b] + (u32)(s32)*P<s16>(owner + 0x88)) * 0x10 - 0x10)) *P<u32>(self + 0x444) = two;
            break;
        case 8:
            if (*P<s32>(self + 0x08) > (*P<s16>(owner + 0x88) + 1) * 0x10) *P<u32>(self + 0x444) = two;
            break;
        case 9:
            if (*P<s32>(self + 0x14) < (s32)(((u32)rec[0x16c] + (u32)(s32)*P<s16>(owner + 0x8a) - 2) * 0x10)) *P<u32>(self + 0x444) = two;
            break;
        case 10:
            if (*P<s32>(self + 0x0c) > (*P<s16>(owner + 0x8a) + 1) * 0x10) *P<u32>(self + 0x444) = two;
        }
    }
    if (*P<s32>(self + 0x444) == (s32)two) call_virtual(self, 0x24, 0u);
    return false;
}
DECOMP_THISCALL(0x0040e440, Obj_UpdateMode);

// DECOMP_SYMBOLS 110: names the original declared before it (it matches with about 44-170 here)
// 0040e520: the end check of 0040E440 for mode 4: after an event for side `ev+8` (0: the object
// at 430h, 1: the one at 434h), when the position is past its owner's cell box edge (kinds 7..10,
// one edge each), sets the mode at 444h to 4 and calls virtual slot 24h(1). Returns false.
// The mode store written `self.a + 0x444` (the raw-address form) lands after `push 1` as in the original.
static bool Obj_UpdateModeEnd(P<u8> self, P<u8> ev) {
    P<u8> mover;
    if (*P<s32>(ev + 8) == 0) mover = *P<u32>(self + 0x430);
    else mover = *P<u32>(self + 0x434);
    P<u8> owner = *P<u32>(mover + 0x14);
    P<u8> rec = *P<u32>(owner + 0x40);
    switch (rec[0x63a]) {
    case 7:
        if (*P<s32>(self + 0x10) > (s32)(((u32)rec[0x16b] + (u32)(s32)*P<s16>(owner + 0x88)) * 0x10 - 0x10)) {
            *P<u32>(self.a + 0x444) = 4;
            call_virtual(self, 0x24, 1u);
            return false;
        }
        break;
    case 8:
        if (*P<s32>(self + 0x08) < (*P<s16>(owner + 0x88) + 1) * 0x10) {
            *P<u32>(self.a + 0x444) = 4;
            call_virtual(self, 0x24, 1u);
            return false;
        }
        break;
    case 9:
        if (*P<s32>(self + 0x14) > (s32)(((u32)rec[0x16c] + (u32)(s32)*P<s16>(owner + 0x8a) - 2) * 0x10)) {
            *P<u32>(self.a + 0x444) = 4;
            call_virtual(self, 0x24, 1u);
            return false;
        }
        break;
    case 10:
        if (*P<s32>(self + 0x0c) < (*P<s16>(owner + 0x8a) + 1) * 0x10) {
            *P<u32>(self.a + 0x444) = 4;
            call_virtual(self, 0x24, 1u);
            return false;
        }
        break;
    }
    return false;
}
DECOMP_THISCALL(0x0040e520, Obj_UpdateModeEnd);
#pragma intrinsic(abs)
