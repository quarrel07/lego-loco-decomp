// obj73_004533d0: object 73 of the game code, functions 004533d0..00454050; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
#include <stdlib.h>

// 004533d0: constructor: base constructor 00433a20 with the argument, then
// vtable 004780b8 and 4 at +88h. Returns `this`.
static P<u8> Ctor_4780b8(P<u8> self, u32 arg) {
    call_this(0x00433a20, self, arg);
    *P<u32>(self.a) = 0x004780b8;
    self[0x88] = 4;
    return self;
}
DECOMP_THISCALL(0x004533d0, Ctor_4780b8);

// 004533f0: destructor of the class with vtable 004780B8: when it is the current one
// (004855B0), tells the object 004854C8 (004113a0 with 0); then its base (00433be0).
static void Obj4780b8_Destroy(P<u8> self) {
    *P<u32>(self) = 0x004780b8;
    if (G<u32>(0x004855b0) == self) call_this(0x004113a0, 0x004854c8u, 0u);
    base_dtor(0x00433be0, self);
}
DECOMP_DESTRUCTOR(0x004533f0, Obj4780b8_Destroy);

struct Walker {
    u8 pad0[0x4c];
    Point pos;  // +4Ch
    u8 pad54[0x89 - 0x54];
    u8 frozen;  // +89h
    u8 pad8a[0xa0 - 0x8a];
    s32 count;  // +0A0h
    u8 pada4[0xa8 - 0xa4];
    Point target;  // +0A8h
    u8 padb0[0xc4 - 0xb0];
    Point home;  // +0C4h
    Point spot;  // +0CCh
    u8 padd4[0xdc - 0xd4];
    u32 goal;  // +0DCh
    u8 pade0[0xe8 - 0xe0];
    u32 goalArg;  // +0E8h
};
struct WalkEntry {
    u8 pad0[0x4c];
    Point pos;  // +4Ch
};
static inline bool SamePoint(Point a, Point b) {
    return a.x == b.x && a.y == b.y;
}
static inline bool SameXY(s32 y1, s32 y2, s32 x1, s32 x2) {
    return x1 == x2 && y1 == y2;
}
static inline bool PointMoved(Point a, Point b) {
    return a.x != b.x || a.y != b.y;
}
// 00453450: one step of a walker unless frozen (+89h): the base step (00433C50); while it has a
// goal (+0DCh) and hasn't arrived (virtual 58h) with its spot (+0CCh) set, it either reached its
// target (00434100 with +0E8h) or walks on (virtual 48h). Without a goal and below the limit at
// 004A99B4, it may move (virtual 40h) to the position of a random entry 3400h..3428h of 004A9990.
static void Walker_Step(P<Walker> self, u32 arg) {
    if (self->frozen == 0) {
        call_this(0x00433c50, self, arg);
        if (self->goal != 0) {
            if (call_virtual(self, 0x58) == 0) {
                if (!SameXY(self->spot.y, -1, self->spot.x, -1)) {
                    if (SamePoint(self->pos, self->target)) call_this(0x00434100, self, self->goalArg);
                    else call_virtual(self, 0x48, self->pos.x, self->pos.y);
                }
            }
            if (self->goal != 0) return;
        }
        if (self->count < G<s32>(0x004a99b4) && G<u32>(0x004855b0) != self.a) {
            u32 rnd = rt_call(0x00466150);
            P<WalkEntry> entry = call_this(0x0041e1f0, 0x004a9990u, (s32)rnd % 0x29 + 0x3400);
            if (entry != 0u) {
                if (PointMoved(entry->pos, self->home))
                    call_virtual(self, 0x40, entry->pos.x, entry->pos.y);
            }
        }
    }
}
DECOMP_THISCALL(0x00453450, Walker_Step);

struct TrackInfo {
    u32 x0;
    s32 id;
    u8 kind;
};

struct TrackPiece {
    u8 pad0[0x40];
    P<TrackInfo> info;
    u8 pad44[0x4c - 0x44];
    u32 x4c;
    u32 x50;
    u8 pad54[0xe8 - 0x54];
    P<TrackPiece> branch[4];    // +E8h
    u32 uses[4];                // +F8h
    s32 route;                  // +108h
};

struct RouteCursor {
    u32 vtable;
    u8 pad4[0x4c - 4];
    Point pos;                  // +4Ch
    u8 pad54[0xa4 - 0x54];
    u32 time;                   // +A4h
    Point cell;                 // +A8h
    u8 padb0[0xb8 - 0xb0];
    u32 xb8;
    u32 xbc;
    s32 route;                  // +C0h
    Point last;                 // +C4h
};

static inline bool Point_IsNone(Point p) {
    return p.x == -1 && p.y == -1;
}

static inline bool Point_Differs(Point a, Point b) {
    return a.x != b.x || a.y != b.y;
}

static inline s32 Cell_Tile(s32 v) { return v < 0 ? -1 : v >> 4; }

// 00453570: moves the route cursor to `cell` (time 004A99B4): with no cell or no routes (004FD198)
// it resets (00433dc0); otherwise the old cell goes to +C4h, the track piece there (kind 0Dh, ids
// 3001h/3002h, else the nearest one 00457ce0) gives +B8h/+BCh and the route +C0h (its own, or that of
// its least used branch, else FFh), and the cursor redraws (slot 48h).
static void RouteCursor_SetCell(P<RouteCursor> self, Point cell) {
    Point none;
    none.x = -1;
    none.y = -1;
    s16 kind = 0;
    s32 id = 0;
    self->time = G<u32>(0x004a99b4);
    if (Point_IsNone(cell) || G<u8>(0x004fd198) == 0) {
        call_this<Point>(0x00433dc0, self, none, 1u);
        return;
    }
    if (Point_Differs(self->cell, cell)) {
        self->last = self->cell;
        self->cell = cell;
    }
    P<TrackPiece> piece = (P<TrackPiece>)call_this(0x00455620, 0x004aad08u, Cell_Tile(self->cell.x), Cell_Tile(self->cell.y), 0u);
    if (piece != 0) {
        kind = piece->info == 0 ? (u8)0 : piece->info->kind;
        id = piece->info == 0 ? -1 : piece->info->id;
    }
    if (kind != 0xd && id != 0x3001 && id != 0x3002)
        piece = (P<TrackPiece>)call_this(0x00457ce0, 0x004aad08u, 0xdu, self->cell.x, self->cell.y, 0x30u);
    if (piece != 0) {
        self->xb8 = piece->x4c;
        self->xbc = piece->x50;
        if (piece->route != -1) {
            self->route = piece->route;
            call_virtual(self, 0x48, self->pos.x, self->pos.y);
            return;
        }
        u8 best = 0;
        for (u8 i = 1; i < 4; i++) {
            if (piece->uses[i] > 0u && (piece->uses[i] < piece->uses[best] || piece->uses[best] == 0)) best = i;
        }
        P<TrackPiece> branch = piece->branch[best];
        if (branch != 0) {
            self->route = branch->route;
            call_virtual(self, 0x48, self->pos.x, self->pos.y);
            return;
        }
        self->route = 0xff;
    }
    call_virtual(self, 0x48, self->pos.x, self->pos.y);
}
DECOMP_THISCALL(0x00453570, RouteCursor_SetCell);
struct RoadPiece {  // the piece kind of a map object
    u32 vtable;
    u32 id;  // +4
    u8 kind;  // +8
};
struct RoadItem {  // a map object a walker can stand on
    u8 pad_0[0x40];
    P<RoadPiece> piece;  // +40h
    u8 pad_44[0x4c - 0x44];
    Point pos;  // +4Ch
    u8 pad_54[0xe8 - 0x54];
    P<RoadItem> next[4];  // +E8h: the neighbor on each side
    u32 dist[4];  // +F8h: the distance through each side, 0 for none
    u32 node;  // +108h: the road network node, -1 for none
};
struct RoadLink {  // a link between two nodes
    u8 pad_0[8];
    u32 a;  // +8
    u32 b;  // +Ch
};
struct RoadNode {  // a node of the road network
    u32 x0;
    P<RoadItem> item;  // +4
    P<RoadLink> links[4];  // +8
};
struct RoadNet {  // the road network (004FD194)
    u8 pad_0[8];
    u32 nodes;  // +8: P<RoadNode> per node
};
struct RoadWalker {  // a walker that follows the roads
    u32 vtable;
    u8 pad_4[0xa8 - 4];
    Point home;  // +A8h
    Point xb0;  // +B0h
    Point pos;  // +B8h
    u32 node;  // +C0h
    u8 pad_c4[0xcc - 0xc4];
    Point target;  // +CCh
};
static inline s32 Road_TileOf(s32 v) { return v < 0 ? -1 : v >> 4; }
static inline u8 Road_Kind(P<RoadItem> item) { return item->piece == 0 ? (u8)0 : item->piece->kind; }
static inline u32 Road_Id(P<RoadItem> item) { return item->piece == 0 ? 0xffffffff : item->piece->id; }
static inline bool Road_Differs(Point a, Point b) {
    return a.x != b.x || a.y != b.y;
}
static inline bool Road_Same(Point a, Point b) {
    return a.x == b.x && a.y == b.y;
}
#pragma intrinsic(abs)

// 00453790: heads the walker for the point `to`: on a road (kind Dh or id 3001h/3002h) toward the best
// neighbor (shortest distance at +F8h, turning back only when needed) or along the network link (004FD194,
// 0045DD80 gives the turn, FFh re-enters the network through slot 4Ch and 48h); elsewhere toward the nearest
// station (00457CE0, within 30h pixels) or nowhere (-1, -1). Then slot 5Ch takes the target (+CCh), the
// facing and the turn, and 00433DC0 moves there.
// DECOMP_SYMBOLS 3: STAND-IN, register choices of 00453790 in this file
static void Walker_HeadFor(P<RoadWalker> self, Point to) {
    u32 id = 0;
    s16 kind = 0;
    u8 turn = 0xff;
    u8 facing = 0xff;
    P<RoadItem> item = call_this(0x00455620, 0x004aad08u, Road_TileOf(to.x), Road_TileOf(to.y), 0u);
    if (item != 0) {
        kind = Road_Kind(item);
        id = Road_Id(item);
    }
    if (kind != 0xd && id != 0x3001 && id != 0x3002) {
        call_fn<s32>(0x0045c7a0, to, *P<Point>(&self->home));
        P<RoadItem> stop = call_this(0x00457ce0, 0x004aad08u, 0xdu, to.x, to.y, 0x30u);
        if (stop == 0) goto none;
        self->xb0.x = stop->pos.x;
        self->xb0.y = stop->pos.y;
        if ((u32)call_fn<s32>(0x0045c7a0, to, *P<Point>(&stop->pos)) > 0x900u) goto none;
        self->target.x = stop->pos.x;
        self->target.y = stop->pos.y;
    } else {
        u32 node = item->node;
        if (node == 0xffffffff && Road_Differs(to, self->pos)) {
            facing = 0;
            for (turn = 1; turn < 4; turn++) {
                if (item->dist[turn] > 0 && (item->dist[turn] < item->dist[facing] || item->dist[facing] == 0)) facing = turn;
            }
            P<RoadItem> nb0 = item->next[facing];
            if (nb0 == 0) goto none;
            turn = call_this<u8>(0x0045dd80, G<u32>(0x004fd194), nb0->node, self->node);

            if (turn == ((facing - 2) & 3) &&
                !call_fn<bool>(0x0045c7c0, *P<Point>(&self->pos), *P<Point>(&item->pos), *P<Point>(&item->next[facing]->pos)) &&
                item->next[turn] != 0) {
                facing = turn;
            }
            P<RoadItem> nb = item->next[facing];
            self->target.x = nb->pos.x;
            self->target.y = nb->pos.y;
            u32 there = item->next[facing]->node;
            if (there == self->node) {
                if (call_fn<bool>(0x0045c7c0, *P<Point>(&self->pos), *P<Point>(&item->pos), *P<Point>(&nb->pos))) {
                    self->target = self->pos;
                } else if (call_fn<bool>(0x0045c7c0, *P<Point>(&item->pos), *P<Point>(&self->pos), *P<Point>(&self->target))) {
                    self->target = self->pos;
                    facing = (facing - 2) & 3;
                }
            }
            turn = call_this<u8>(0x0045dd80, G<u32>(0x004fd194), there, self->node);
        } else if (node != 0xffffffff && node != self->node) {
            facing = call_this<u8>(0x0045dd80, G<u32>(0x004fd194), node, self->node);
            u8 r = facing;  // the switch and the link index use this copy (with `facing` itself the
                            // first 0045C7C0 call's neighbor pointer stops being a rotation temporary)
            switch (r) {
            case 0x80:
                break;
            case 0xff: {
                self->node = call_virtual(self, 0x4c, G<u32>(0x004fd194), item->node);
                P<RoadItem> at = P<RoadNode>(*P<u32>(P<RoadNet>(G<u32>(0x004fd194))->nodes + self->node * 4))->item;
                self->pos = at->pos;
                call_virtual(self, 0x48, to.x, to.y);
                break;
            }
            default: {
                P<RoadNode> from = *P<u32>(P<RoadNet>(G<u32>(0x004fd194))->nodes + item->node * 4);
                P<RoadLink> link = from->links[r];
                if (link == 0) break;
                u32 other = link->a;
                if (other == item->node) other = link->b;
                P<RoadItem> at = P<RoadNode>(*P<u32>(P<RoadNet>(G<u32>(0x004fd194))->nodes + other * 4))->item;
                self->target.x = at->pos.x;
                self->target.y = at->pos.y;
                if (other == self->node && call_fn<bool>(0x0045c7c0, *P<Point>(&self->pos), *P<Point>(&item->pos), *P<Point>(&at->pos))) {
                    self->target = self->pos;
                }
                if (other != self->node) {
                    turn = call_this<u8>(0x0045dd80, G<u32>(0x004fd194), other, self->node);
                } else if (to.x > self->pos.x) {
                    turn = 0;
                } else if (to.x < self->pos.x) {
                    turn = 2;
                } else if (to.y > self->pos.y) {
                    turn = 3;
                } else {
                    turn = to.y < self->pos.y ? (u8)1 : (u8)0xff;
                }
                break;
            }
            }
        } else {
            P<Point> pos = &self->pos;
            if (Road_Differs(to, *pos)) {
                self->target = self->pos;
                if (abs(item->pos.x - self->target.x) > abs(item->pos.y - self->target.y)) {
                    facing = item->pos.x > self->target.x ? (u8)0 : (u8)2;
                } else {
                    facing = item->pos.y > self->target.y ? (u8)3 : (u8)1;
                }
                if (Road_Same(*pos, self->home)) call_virtual(self, 0x5c, P<Point>(&self->home), (s8)facing, (u8)0xff);
                call_virtual(self, 0x5c, P<Point>(&self->pos), (u8)facing, (u8)0xff);
            } else {
                call_fn<s32>(0x0045c7a0, to, *P<Point>(&self->home));
                goto none;
            }
        }
    }
    goto finish;
none:
    self->target.x = -1;
    self->target.y = -1;
finish:
    call_virtual(self, 0x5c, P<Point>(&self->target), (u8)facing, (u8)turn);
    call_this<Point>(0x00433dc0, self, *P<Point>(&self->target), 1u);
}
DECOMP_THISCALL(0x00453790, Walker_HeadFor);
#pragma function(abs)

// 00453d70: moves a point (x, y) one step in the tile layout: `dir` (0-3) is the
// way it is facing and `turn` (0-3) the way it turns; each pair of values has its
// own offset. Does nothing when the point is (-1, -1).
static void Point_Step(P<s32> pt, u8 dir, u8 turn) {
    s32 x = pt[0];
    s32 y;
    s32 none = x == -1 && pt[1] == -1;
    if (!(u8)none) {
        switch (dir) {
        case 0: {
            pt[1] += 2;
            y = pt[1];
            switch (turn) {
            case 0: break;
            case 1: pt[0] = x + 0xc; return;
            case 2: pt[1] = y - 8; return;
            case 3: pt[0] = x - 4; return;
            }
            break;
        }
        case 1:
            x += 8;
            pt[0] = x;
            switch (turn) {
            case 0: pt[1] -= 4; return;
            case 2: pt[1] -= 0xc; return;
            case 3: pt[0] = x - 8; return;
            }
            break;
        case 2: {
            pt[1] -= 8;
            y = pt[1];
            switch (turn) {
            case 0: pt[1] = y + 2; return;
            case 1: pt[0] = x + 4; return;
            case 3: pt[0] = x - 0xc; return;
            }
            break;
        }
        case 3:
            pt[0] -= 8;
            x = pt[0];
            switch (turn) {
            case 0: pt[1] += 4; break;
            case 1: pt[0] = x + 8; return;
            }
        }
    }
}
DECOMP_STDCALL(0x00453d70, Point_Step);

// The mover of 00453eb0 and its definition (+40h: step at +168h, tick limit at +169h).
struct StepMoverDef { u8 pad0[0x168]; u8 step; u8 limit; };
struct StepMover {
    u32 vtable;
    u32 f4;
    Rect area;  // +8
    u8 pad18[0x24 - 0x18];
    u8 active;  // +24h
    u8 pad25[0x40 - 0x25];
    P<StepMoverDef> def;  // +40h
    u8 pad44[0xcc - 0x44];
    s32 dir_x;  // +CCh
    s32 dir_y;  // +D0h
    u8 padd4[0xdc - 0xd4];
    u32 result;  // +DCh
    u8 pade0[4];
    u8 tick;  // +E4h
};
// 00453eb0: one step of a mover: counts a tick (+E4h); once the object is active (+24h) and the
// count reaches the limit, restarts the count, works out the next spot (00433DC0), moves there
// (virtual slot 0Ch) and checks it (00435200 and slot 54h). If the spot is accepted and 00435200
// gave 0, picks a new direction (00453FB0); otherwise moves back and, unless the answer was 7,
// calls 00434260. Returns the value at +DCh.
static u32 Mover_Step(P<StepMover> self) {
    u8 t = self->tick + 1;
    self->tick = t;
    if (self->active && t >= self->def->limit) {
        Point old = *P<Point>(&self->area);
        self->tick = 0;
        Point spot = (Point)call_this<Point>(0x00433dc0, self, *P<Point>(&self->dir_x), (u32)self->def->step);
        call_virtual(self, 0xc, spot.x, spot.y);
        u32 hit = call_this(0x00435200, 0x00485448u, *P<Rect>(&self->area), self);
        if (call_virtual<bool>(self, 0x54, spot.x, spot.y) && hit == 0) {
            call_this(0x00453fb0, self);
            return self->result;
        }
        call_virtual(self, 0xc, old.x, old.y);
        if (hit != 7) call_this(0x00434260, self, 0u);
    }
    return self->result;
}
DECOMP_THISCALL(0x00453eb0, Mover_Step);

// 00453fb0: picks a state number from the signs of two values (+D4h, +D8h) and
// asks virtual slot 1Ch to switch to it unless the current one (+28h) is already it.
static void Obj_PickDirection(P<s32> self) {
    if (self[0x35] > 0) {
        if (self[0x36] > 0) {
            if (self[10] != 6) call_virtual(self, 0x1c, 6u);
        } else if (self[0x36] < 0) {
            if (self[10] != 10) call_virtual(self, 0x1c, 10u);
        } else if (self[10] != 8) {
            call_virtual(self, 0x1c, 8u);
        }
    } else if (self[0x35] < 0) {
        if (self[0x36] > 0) {
            if (self[10] != 2) call_virtual(self, 0x1c, 2u);
        } else if (self[0x36] < 0) {
            if (self[10] != 14) call_virtual(self, 0x1c, 14u);
        } else if (self[10] != 0) {
            call_virtual(self, 0x1c, 0u);
        }
    } else if (self[0x36] > 0) {
        if (self[10] != 4) call_virtual(self, 0x1c, 4u);
    } else if (self[0x36] < 0) {
        if (self[10] != 12) call_virtual(self, 0x1c, 12u);
    }
}
DECOMP_THISCALL(0x00453fb0, Obj_PickDirection);

static const u32 PtInRect = 0x0047734c;  // import table slot

struct MapPiece {  // a piece kind placed on the map grid
    u32 vtable;
    u32 id;  // +4
    u8 kind;  // +8
};
struct MapItem {  // an object placed on the map grid
    u8 pad_0[0x28];
    u32 open;  // +28h
    u8 pad_2c[0x40 - 0x2c];
    P<MapPiece> piece;  // +40h
    u8 pad_44[0x88 - 0x44];
    s16 x;  // +88h
    s16 y;  // +8Ah
};

struct Sprite {  // a moving object's picture: its size and hot spot
    u8 pad_0[0x14];
    u16 w;  // +14h
    u16 h;  // +16h
    u8 pad_18[0x32 - 0x18];
    s16 hot_x;  // +32h
    s16 hot_y;  // +34h
};
struct Walker_d2 {  // an object that moves over the map grid
    u8 pad_0[0x40];
    P<Sprite> sprite;  // +40h
};

static inline u8 ItemKind(P<MapItem> item) { return item->piece == 0 ? (u8)0 : item->piece->kind; }
static inline u32 ItemId(P<MapItem> item) { return item->piece == 0 ? 0xffffffff : item->piece->id; }
static inline s32 TileOf(s32 v) { return v < 0 ? -1 : v >> 4; }

// 00454050: can the walker stand at x, y? The cells under its front (x + 4, half its height down) and under its
// back corner (size less hot spot, less 4) must each hold an object of kind 0Ch or 0Dh, of kind 2 or 4 whose
// bounds (004583c0) hold the point, or of kind 3 with id C4Ah or C4Ch that is open (+28h).
static u8 Walker_CanStand(P<Walker_d2> self, s32 px, s32 py) {
    StackBuf bounds(16);
    u8 ok = 1;
    s32 x = px + 4;
    s32 y = (self->sprite->h >> 1) - 1 + py;
    P<MapItem> obj = call_this(0x00455620, 0x004aad08u, TileOf(x), TileOf(y), 0u);
    u32 id;
    if (obj != 0) {
        switch (ItemKind(obj)) {
        case 2:
        case 4:
            call_this(0x004583c0, obj, bounds.a);
            if (call_import(PtInRect, bounds.a, x, y) == 0) ok = 0;
            break;
        case 3:
            id = ItemId(obj);
            if ((id == 0xc4a || id == 0xc4c) && obj->open != 0) break;
        default:
            ok = 0;
            break;
        case 0xc:
        case 0xd:
            break;
        }
    } else {
        ok = 0;
    }
    x = self->sprite->w - self->sprite->hot_x - 4 + px;
    y = self->sprite->h - self->sprite->hot_y - 4 + py;
    obj = call_this(0x00455620, 0x004aad08u, TileOf(x), TileOf(y), 0u);
    if (ok != 0 && obj != 0) {
        switch (ItemKind(obj)) {
        case 2:
        case 4:
            call_this(0x004583c0, obj, bounds.a);
            if (call_import(PtInRect, bounds.a, x, y) == 0) ok = 0;
            break;
        case 3:
            id = ItemId(obj);
            if ((id == 0xc4a || id == 0xc4c) && obj->open != 0) break;
        default:
            ok = 0;
            break;
        case 0xc:
        case 0xd:
            break;
        }
    } else {
        ok = 0;
    }
    return ok;
}
DECOMP_THISCALL(0x00454050, Walker_CanStand);
#pragma intrinsic(abs)
