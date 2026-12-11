// obj10_0040b5a0: object 10 of the game code, functions 0040b5a0..0040d340; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// ---- More small ones ----

// True while the global mode at 4851F4 is 10.
static inline bool ModeIs10() { return G<u32>(0x004851f4) == 10; }

// 0040b5a0: drops the reference at 14h: decrements the 16-bit count at +114h of the target (unless the global mode at 4851F4 is 10) and clears the pointer.
static void Ref_Drop(P<u8> self) {
    if (*P<u32>(self + 0x14) != 0 && !ModeIs10()) {
        *P<s16>(*P<u32>(self + 0x14) + 0x114) -= 1;
        *P<u32>(self + 0x14) = 0;
    }
}
DECOMP_THISCALL(0x0040b5a0, Ref_Drop);

// 0040b5d0: copies the seven values at +4..+1Ch from another object.
static void Obj_CopyFields(P<u32> self, P<u32> src) {
    self[1] = src[1];
    self[2] = src[2];
    self[3] = src[3];
    self[4] = src[4];
    self[5] = src[5];
    self[6] = src[6];
    self[7] = src[7];
}
DECOMP_THISCALL(0x0040b5d0, Obj_CopyFields);

struct TabPt { s16 x, y; };
struct TabRec {
    u8 pad0[0x630];
    P<TabPt> tab;      // +630h
    u8 pad634[2];
    u16 count;         // +636h
};
struct TabOwner {
    u8 pad0[0x40];
    P<TabRec> rec;     // +40h
    u8 pad44[0x88 - 0x44];
    s16 cx, cy;        // +88h, +8Ah: the owner's cell
};
struct TabFinder {
    u8 pad0[8];
    u32 index;         // +8
    s32 px, py;        // +0Ch, +10h
    P<TabOwner> owner; // +14h
};
// 0040b610: looks for the point (x, y) among the entries of the table at +630h of the owner's
// record (count at +636h; entries x, y as 16-bit values relative to the owner's cell at +88h /
// +8Ah, 16 pixels per cell): when x is not the first entry's, an entry with that x (stores its
// absolute x at +0Ch), else when y is not the first entry's, one with that y (+10h); the index
// goes to +8. True when found.
static u8 Table_Find(P<TabFinder> self, s32 x, s32 y) {
    u8 ok = 0;
    P<TabOwner> owner = self->owner;
    if (owner == 0) return 0;
    P<TabRec> rec = owner->rec;
    P<TabPt> t = rec->tab;
    if (x != (owner->cx << 4) + t->x) {
        s32 rx = x - (owner->cx << 4);
        for (u32 i = 0; i < rec->count; i++, t++) {
            if (rx == t->x) {
                self->index = i;
                self->px = rec->tab[i].x + (owner->cx << 4);
                ok = 1;
                break;
            }
        }
    } else if (y != (owner->cy << 4) + t->y) {
        s32 ry = y - (owner->cy << 4);
        for (u32 i = 0; i < rec->count; i++, t++) {
            if (ry == t->y) {
                self->index = i;
                self->py = rec->tab[i].y + (owner->cy << 4);
                ok = 1;
                break;
            }
        }
    }
    return ok;
}
DECOMP_THISCALL(0x0040b610, Table_Find);

// A cell position. Its (empty) constructor makes it non-POD, so 00455740 returns it through a
// hidden pointer as in the original (a 4-byte POD would come back in EAX).
struct CellPair {
    s16 x, y;
    CellPair() {}
};
struct CellRec {
    u8 pad0[4];
    u32 id;  // +4
    u8 pad8[0x630 - 8];
    P<CellPair> offsets;  // +630h
    u16 pad634;
    u16 count;  // +636h
};
struct CellInfo {
    u8 pad0[0x40];
    P<CellRec> rec;  // +40h
    u8 pad44[0x88 - 0x44];
    CellPair origin;  // +88h
};
struct CellSeeker {
    u8 pad0[4];
    u32 state;  // +4
    u32 index;  // +8
    s32 px;  // +0Ch
    s32 py;  // +10h
    P<CellInfo> cell;  // +14h
};
// 0040b740 helper: the cell coordinate of v (16 pixels a cell, -1 for negative values).
static inline s32 CellOf(s32 v) {
    return v < 0 ? -1 : v >> 4;
}
// 0040b740: finds the map cell holding the point (x, y) (16 pixels a cell, -1 for negative values)
// through 00455620 of the map 004AAD08 and keeps it at +14h; when its record (+40h) is of kind 3
// (00446030): state 1 at +4, the cell's origin (00455740) stored at +88h of the cell, and the index
// of the record's offset (+630h, count +636h) matching x inside the cell at +8, with the point it
// names (offset plus origin times 16) at +0Ch/+10h. The origin is assigned to a local declared
// first (`o = call(...)`), then stored: the cell pointer is read again after the call, as the original.
static bool Obj_LocateCell(P<CellSeeker> self, s32 x, s32 y, u32 unused) {
    self->cell = call_this(0x00455620, 0x004aad08u, CellOf(x), CellOf(y), 0u);
    if (self->cell == 0) return false;
    if ((u8)rt_call(0x00446030, self->cell->rec->id) != 3) return false;
    P<CellRec> rec = self->cell->rec;
    self->state = 1;
    CellPair o;
    o = call_this<struct CellPair>(0x00455740, 0x004aad08u, CellOf(x), CellOf(y), 0u);
    self->cell->origin = o;
    P<CellInfo> cell = self->cell;
    u16 count = rec->count;
    s32 dx = x - cell->origin.x * 16;
    for (u16 i = 0; i < count; i++) {
        if (dx == rec->offsets[i].x) {
            self->index = i;
            break;
        }
    }
    self->px = rec->offsets[self->index].x + cell->origin.x * 16;
    self->py = rec->offsets[self->index].y + cell->origin.y * 16;
    return true;
}
DECOMP_THISCALL(0x0040b740, Obj_LocateCell);

// 0040b880: here after 0040b5a0, its neighbor in the original's object; its form (y's
// address computed again) matches only after that function.

struct GridPos {  // a 16-bit grid position
    s16 x, y;
};
#pragma pack(1)
struct RouteRec {  // a track piece's route record: points (x, y words), their count, the branch's count, the kind
    u8 pad0[0x630];
    P<s16> points;  // +630h
    u8 pad1[2];
    u16 count;      // +636h
    u16 branch;     // +638h
    u8 kind;        // +63Ah
};
struct RoutePiece {  // a track piece on the map
    u8 pad0[0x40];
    P<RouteRec> rec;  // +40h
    u8 pad1[0x88 - 0x44];
    s16 tileX;        // +88h
    s16 tileY;        // +8Ah
    u8 pad2[0x110 - 0x8c];
    u32 mode;         // +110h
    u16 users;        // +114h
};
struct RouteView {  // a train's view moving along the track
    u32 field_0;
    u32 forward;            // +4
    u32 index;              // +8: route point
    u32 x, y;               // +0Ch, +10h
    P<RoutePiece> piece;    // +14h
};
#pragma pack()

static u32 RouteView_NextPiece(P<RouteView> self) {
    P<RoutePiece> item;
    P<s16> at = self->piece->rec->points + self->index * 2;
    Point pt;
    pt.x = self->piece->tileX * 16 + at[0];
    pt.y = self->piece->tileY * 16 + (self->piece->rec->points + self->index * 2)[1];
    item = self->piece;
    if (pt.x >= 0 && pt.y >= 0) {
        GridPos id;
        id = *P<GridPos>(call_this(0x004557c0, 0x004aad08u, P<GridPos>(&id), pt.x >> 4, pt.y >> 4, 0u));
        if (id.x >= 0) {
            s32 bx, y;
            // STAND-IN: three identical arms on the flags of the id.x test (C2 merges them back, no code left); their two
            // extra id reads put id below by in the frame, as the original (a tie between frame slots)
            if (id.x > 0) { bx = id.x * 16; y = id.y; } else if (id.x == 0) { bx = id.x * 16; y = id.y; } else { bx = id.x * 16; y = id.y; }
            s32 by = y * 16;
            P<RoutePiece> obj = call_this(0x00455620, 0x004aad08u, pt.x >> 4, pt.y >> 4, 0u);
            // each failure returns self->piece on its own path (C2 merges them): the extra uses of self give it ESI over obj
            if ((u8)rt_call(0x00446030, *P<u32>(obj->rec.a + 4)) != 3) return self->piece.a;
            if (obj != 0) {
                P<RouteRec> rec = obj->rec;
                if (obj->mode != 4 || rec->kind == 0x0d) {
                    P<s16> first = rec->points;
                    if (pt.x == first[2] + bx && pt.y == first[3] + by) {
                        self->piece->users--;
                        self->piece = obj;
                        self->forward = 1;
                        self->index = 1;
                        obj->users++;
                        return 0;
                    }
                    P<s16> last = rec->points + (u32)rec->count * 2;
                    if (pt.x == last[-2] + bx && pt.y == last[-1] + by) {
                        if (rec->kind == 0x0b && obj->mode == 4) {
                            if (rec->points[0] != rec->points[(u32)rec->branch * 2 + 2]) return self->piece.a;
                            if (rec->points[1] != rec->points[(u32)rec->branch * 2 + 3]) return self->piece.a;
                        }
                        self->piece->users--;
                        self->piece = obj;
                        self->forward = 0;
                        self->index = (u32)rec->count - 1;
                        obj->users++;
                        return 0;
                    }
                }
                if (rec->branch != 0) {
                    u32 n = rec->count;
                    if (pt.x == rec->points[n * 2 + 4] + bx && pt.y == rec->points[n * 2 + 5] + by) {
                        if (rec->kind == 0x0b && obj->mode == 5) {
                            if (rec->points[0] != rec->points[(u32)rec->branch * 2 + 2] || rec->points[1] != rec->points[(u32)rec->branch * 2 + 3]) return obj.a;
                        }
                        self->piece->users--;
                        self->piece = obj;
                        self->forward = 1;
                        self->index = (u32)rec->count + 2;
                        obj->users++;
                        return 0;
                    }
                }
                if (rec->branch != 0 && pt.x == rec->points[(u32)rec->branch * 2 - 2] + bx && pt.y == rec->points[(u32)rec->branch * 2 - 1] + by) {
                    if (rec->kind == 0x0b && obj->mode == 5) {
                        if (rec->points[0] != rec->points[(u32)rec->branch * 2 + 2] || rec->points[1] != rec->points[(u32)rec->branch * 2 + 3]) return obj.a;
                    }
                    self->piece->users--;
                    self->piece = obj;
                    self->forward = 0;
                    self->index = (u32)rec->branch - 1;
                    obj->users++;
                    return 0;
                }
                return obj.a;
            }
            return self->piece.a;
        }
        item = self->piece;
    }
    return item.a;
}
DECOMP_THISCALL(0x0040b880, RouteView_NextPiece);

// The train either goes on (0044d5e0, when 0044d630 agrees) or waits:
// 0044d740(1), with +90h = 1 and the 16-bit +36h = 2.
static void Train_GoOnOrWait(u32 train) {
    if (call_this<bool>(0x0044d630, train)) {
        call_this(0x0044d5e0, train, *P<u32>(train + 8) == 0 ? 1u : 0u, 1u);
        return;
    }
    call_this(0x0044d740, train, 1u);
    *P<u8>(train + 0x90) = 1;
    *P<u16>(train + 0x36) = 2;
}

// 0040bbd0: one step of the route view for `train`. Returns whether the view
// moved (or is turning in place, states 4 and 2); false when it has no track
// piece under it (piece +18h not 1) or the train was stopped or handed on.
//
// Turning (+18h = 4): the position steps by the piece's kind (63Ah of its
// record +40h: 1 x+1, 2 x-1, 3 y+1, 4 y-1) and the state goes back to 0 once
// inside the area 004AAD0C x 004AAD10. +18h = 2 or +1Ch = 4/5: the view
// scrolls (0040cb10; at the end the piece is told, its method 1Ch(0)).
// Otherwise, when the record accepts the view's index (0044bcd0), the view
// tries the next piece (0040b880); staying on the same piece, a station piece
// (kinds 1-4, 0044bd10) or a junction (7-10, 0044bd30) can stop the train.
// Then 0040c3d0 may end the step; a starting train (+5Ch = 1) checks the piece
// kind (+10Ch: 1 shed, 2 junction ends, 7 off screen); a running one moves the
// view one route point (states 0) or along the piece (states 1 and 4).
// STAND-IN (two empty tests, r1 and r2): each makes its piece record pointer an allocator value. r1 held in
// EAX at the byte load byte-cuts `state` to EDI; r2 puts the second switch's temps in the original's rotation.
static bool RouteView_Move(P<u32> self, u32 train) {
    u8 moved = 0;
    bool result = false;
    u32 piece = self[5];
    if (piece == 0 || *P<u8>(piece + 0x18) != 1) return false;
    u32 rec = *P<u32>(piece + 0x40);
    if (self[6] != 4 && self[6] != 2 && self[7] != 4 && self[7] != 5) {
        if (call_this<bool>(0x0044bcd0, rec, (s16)*P<u16>(self + 2)) == true) {
            u32 next = call_this(0x0040b880, self);
            if (next == 0) {
                moved = 1;
                rec = *P<u32>(self[5] + 0x40);
                if (call_this<bool>(0x0044bd10, rec) == true) {
                    u32 station = *P<u32>(*P<u32>(train + 0x20) + 0x14);
                    if (*P<u32>(station + 0x11c) == 1 && *P<u32>(train + 0x60) != 1) {
                        Train_GoOnOrWait(train);
                        return false;
                    }
                    *P<u32>(station + 0x11c) = 1;
                    self[6] = 1;
                    *P<u32>(train + 0x60) = 1;
                    *P<u32>(train + 0x2e) = *P<u32>(*P<u32>(*P<u32>(train + 0x20) + 0x14) + 0x88);
                } else if (call_this<bool>(0x0044bd30, rec) == true) {
                    if (*P<u32>(train + 0x64) != 0) {
                        Train_GoOnOrWait(train);
                        return false;
                    }
                    if (call_this<bool>(0x004129c0, self[5], train)) self[7] = 1;
                }
                if (*P<u32>(piece + 0x118) == train) *P<u32>(piece + 0x118) = 0;
            } else {
                u32 kind = *P<u32>(next + 0x10c);
                if (kind == 8) {
                    call_this(0x0044d740, train, 0u);
                    return false;
                }
                if (kind == 2) {
                    if (!call_this<bool>(0x0040c460, self, train, next)) return false;
                } else if (kind == 7) {
                    bool go_on = false;
                    if (call_this(0x00435020, 0x00485448u, *P<Rect>(next + 8)) != 0) {
                        call_this(0x0044d740, train, 1u);
                        self[5] = piece;
                    } else {
                        call_virtual(next, 0x1c, 0u);
                        if (call_this(0x0040b880, self) != 0) {
                            call_this(0x0044d740, train, 1u);
                        } else {
                            call_this(0x0044d740, train, 2u);
                            go_on = true;
                        }
                    }
                    if (!go_on) return false;
                } else if (kind == 3) {
                    Train_GoOnOrWait(train);
                    return false;
                } else {
                    call_this(0x0044d740, train, 1u);
                    return false;
                }
            }
        }
        if (call_this<bool>(0x0040c3d0, self, train)) return false;
        if (*P<u32>(train + 0x5c) == 1) {
            u32 p = self[5];
            if (p != 0) {
                switch (*P<u32>(p + 0x10c)) {
                case 1:
                    call_this(0x0044ca50, train);
                    break;
                case 2: {
                    if (*P<s16>(p + 0x114) > 1) return false;
                    u32 dir = self[1];
                    u32 prec = *P<u32>(p + 0x40);
                    if ((dir == 1 && self[2] == 1) || (dir == 0 && self[2] == (u32)*P<u16>(prec + 0x636) - 1) ||
                        (dir == 1 && self[2] == (u32)*P<u16>(prec + 0x636) + 2) ||
                        (dir == 0 && self[2] == (u32)*P<u16>(prec + 0x638) - 1)) {
                        call_this(0x0044d740, train, 2u);
                    } else if (*P<u32>(p + 0x110) == 4) {
                        *P<u32>(p + 0x110) = 5;
                    } else if (*P<u32>(p + 0x110) == 5) {
                        *P<u32>(p + 0x110) = 4;
                    }
                    break;
                }
                case 7:
                    if (call_this(0x00435020, 0x00485448u, *P<Rect>(p + 8)) == 0) {
                        *P<u32>(self[5] + 0x110) = 5;
                        call_virtual(self[5], 0x1c, 0u);
                        call_this(0x0044d740, train, 2u);
                    }
                    break;
                default:
                    if (moved == 1) call_this(0x0044d740, train, 2u);
                    break;
                }
            } else {
                call_this(0x0044d740, train, 1u);
            }
        } else {
            u32 p = self[5];
            if (p != 0) {
                u32 state = self[6];
                if (state == 0 && self[7] == 0) {
                    u32 i = self[1] == 1 ? self[2] + 1 : self[2] - 1;
                    self[2] = i;
                    result = true;
                    self[3] = *P<s16>(*P<u32>(rec + 0x630) + i * 4) + *P<s16>(p + 0x88) * 16;
                    self[4] = *P<s16>(*P<u32>(rec + 0x630) + i * 4 + 2) + *P<s16>(p + 0x8a) * 16;
                } else if (state != 1 && self[7] != 1) {
                    if (state == 4) {
                        u32 r4 = *P<u32>(p + 0x40);
                        switch (*P<u8>(r4 + 0x63a)) {
                        case 1: self[3]++; break;
                        case 2: self[3]--; break;
                        case 3: self[4]++; break;
                        case 4: self[4]--; break;
                        }
                        switch (*P<u8>(r4 + 0x63a)) {
                        case 1: if ((s32)self[3] >= 0) self[6] = 0; break;
                        case 2: if ((s32)self[3] < G<s32>(0x004aad0c)) self[6] = 0; break;
                        case 3: if ((s32)self[4] >= 0) self[6] = 0; break;
                        case 4: if ((s32)self[4] <= G<s32>(0x004aad10)) self[6] = 0; break;
                        }
                        result = true;
                    } else if (self[7] == 4 || self[7] == 5) {
                        if (call_this<bool>(0x0040cb10, self)) call_virtual(self[5], 0x1c, 0u);
                        result = true;
                    }
                } else {
                    u32 r1 = *P<u32>(p + 0x40);
                    if (r1 == 0) { }  // STAND-IN: see the note above the function
                    switch (*P<u8>(r1 + 0x63a)) {
                    case 1: case 7: self[3]--; break;
                    case 2: case 8: self[3]++; break;
                    case 3: case 9: self[4]--; break;
                    case 4: case 10: self[4]++; break;
                    }
                    result = true;
                    if (state == 1) {
                        u32 r2 = *P<u32>(p + 0x40);
                        if (r2 == 0) { }  // STAND-IN: see the note above the function
                        switch (*P<u8>(r2 + 0x63a)) {
                        case 1: if ((s32)self[3] < 1) self[6] = 2; break;
                        case 2: if ((s32)self[3] > G<s32>(0x004aad0c)) self[6] = 2; break;
                        case 3: if ((s32)self[4] < 1) self[6] = 2; break;
                        case 4: if ((s32)self[4] >= G<s32>(0x004aad10)) self[6] = 2; break;
                        }
                    }
                }
                p = self[5];
                if (*P<u32>(p + 0x10c) == 4 && (*P<u32>(train + 0x64) == 4 || *P<u32>(train + 0x64) == 5) &&
                    *P<u32>(p + 0x11c) != 0) {
                    call_virtual(p, 0x1c, 0u);
                    *P<u32>(self[5] + 0x11c) = 0;
                }
            }
        }
    } else if (self[6] == 4) {
        switch (*P<u8>(rec + 0x63a)) {
        case 1: self[3]++; break;
        case 2: self[3]--; break;
        case 3: self[4]++; break;
        case 4: self[4]--; break;
        }
        switch (*P<u8>(rec + 0x63a)) {
        case 1:
            if ((s32)self[3] >= 0) { self[6] = 0; result = true; goto done; }
            break;
        case 2:
            if ((s32)self[3] < G<s32>(0x004aad0c)) { self[6] = 0; result = true; goto done; }
            break;
        case 3:
            if ((s32)self[4] >= 0) { self[6] = 0; result = true; goto done; }
            break;
        case 4:
            if ((s32)self[4] <= G<s32>(0x004aad10)) { self[6] = 0; result = true; goto done; }
            break;
        }
        result = true;
    } else if (self[7] == 4 || self[7] == 5) {
        if (call_this<bool>(0x0040cb10, self)) call_virtual(self[5], 0x1c, 0u);
        result = true;
    }
done:
    return result;
}
DECOMP_THISCALL(0x0040bbd0, RouteView_Move);

// 0040c3d0: tries to catch a piece on this spot: only for kinds 12h/13h of the record at 40h. A piece with 16-bit state 1 at +36h is reset to 0 (returns false); otherwise when 0044c370 accepts it and the spot is the first (4: 0, 8: 1) or the last (4: 1, 8: the record's 16-bit count at +636h minus 1), it is stored at 118h of the owner (14h), its state set to 200 (0044d740(1)) and true is returned.
static bool Spot_TryCatch(P<u8> self, P<u8> piece) {
    bool caught = false;
    P<u8> rec = *P<u32>(*P<u32>(self + 0x14) + 0x40);
    s8 kind = rec[0x63a];
    if (kind == 0x12 || kind == 0x13) {
        if (*P<s16>(piece + 0x36) == 1) {
            *P<s16>(piece + 0x36) = 0;
        } else {
            s8 ok = call_this<s8>(0x0044c370, piece);
            if (ok != 0 && ((*P<s32>(self + 4) == 0 && *P<s32>(self + 8) == 1) ||
                            (*P<s32>(self + 4) == 1 && *P<s32>(self + 8) == *P<u16>(rec + 0x636) - 1))) {
                *P<u32>(*P<u32>(self + 0x14) + 0x118) = piece;
                *P<s16>(piece + 0x36) = 200;
                call_this(0x0044d740, piece, 1u);
                caught = true;
            }
        }
    }
    return caught;
}
DECOMP_THISCALL(0x0040c3d0, Spot_TryCatch);

// 0040c460: steps the state (4 <-> 5 at +110h of the second object) unless the position at +8 sits on an end given by the mode at +4 and the counts in the record at +40h; when the move is not possible the owner at +14h gets slot 1Ch (1 when its state is 4, 0 when 5); true when that path was taken.
static bool Step_Toggle(P<u8> self, P<u8> first, P<u8> other) {
    bool ok = false;
    if (*P<s16>(other + 0x114) >= 1) {
        call_this(0x0044d740, first, 1u);
        return false;
    }
    u32 mode = *P<u32>(self + 4);
    P<u8> rec = *P<u32>(other + 0x40);
    if ((mode != 1 || *P<u32>(self + 8) != 0) &&
        (mode != 0 || *P<u32>(self + 8) != *P<u16>(rec + 0x636)) &&
        (mode != 1 || *P<u32>(self + 8) != (u32)*P<u16>(rec + 0x636) + 1) &&
        (mode != 0 || *P<u32>(self + 8) != *P<u16>(rec + 0x638))) {
        u32 st = *P<u32>(other + 0x110);
        if (st == 4) *P<u32>(other + 0x110) = 5;
        else if (st == 5) *P<u32>(other + 0x110) = 4;
        if (call_this(0x0040b880, self) == 0) {
            P<u8> h = *P<u32>(self + 0x14);
            u32 hs = *P<u32>(h + 0x110);
            if (hs == 4) {
                call_virtual(h, 0x1c, 1u);
                ok = true;
            } else {
                if (hs == 5) call_virtual(h, 0x1c, 0u);
                ok = true;
            }
        } else {
            u32 st2 = *P<u32>(other + 0x110);
            if (st2 == 4) *P<u32>(other + 0x110) = 5;
            else if (st2 == 5) *P<u32>(other + 0x110) = 4;
        }
        return ok;
    }
    return false;
}
DECOMP_THISCALL(0x0040c460, Step_Toggle);

// 0040c580: one step of a view that follows a train along a route. The view
// (+0Ch, +10h, in pixels) moves by the direction of its arrow item (+14h, its
// +40h record's kind at 63Ah: 1/7 left, 2/8 right, 3/9 up, 4/10 down); +18h
// and +1Ch are the horizontal and vertical states (0 following, 1 started,
// 2 at the edge, 4 coming back, 4/5 vertical: scrolling through 0040cb10).
// While following (both 0) and the train (`train`, its +5Ch = 2) is moving,
// the view takes the next point of the record's route (+630h, 16-bit pairs,
// index +8 stepping by +4's direction) offset by the item's tile (+88h,
// +8Ah). When the route item accepts the view's index (0044bcd0) the train's
// engine is consulted (0044d4c0, 0040b880): kinds 1-4 start the horizontal
// state (and set `piece`+440h), 7-10 the vertical one (`piece`+444h); an
// engine at +114h = 0 gets method 1Ch(1); a view that runs off the screen
// (004AAD0C x 004AAD10) goes to state 2. False only when there's no item.
// STAND-IN: the four `if (rN == 0) { }` tests give each record pointer a second use, so it is the
// allocator's value (not a rotation pick); this sets the scratch registers of the switch heads and v[5]'s weight.
static bool RouteView_Step(P<s32> self, u32 train, u32 piece) {
    P<u32> v(self.a);
    u32 rec;
    u32 item;
    if (v[5] == 0) return false;
    if (self[6] == 2) {  // at the edge: back one pixel
        u32 r1 = *P<u32>(v[5] + 0x40);
        if (r1 == 0) { }  // STAND-IN: second use, see above
        switch (*P<u8>(r1 + 0x63a)) {
            case 1: case 7: self[3] -= 1; goto done;
            case 2: case 8: self[3] += 1; goto done;
            case 3: case 9: self[4] -= 1; goto done;
            case 4: case 10: self[4] += 1; goto done;
        }
        goto done;
    }
    rec = *P<u32>(v[5] + 0x40);
    if (self[6] == 4 || self[7] == 4 || self[7] == 5) goto back;
    if (call_this<u8>(0x0044bcd0, rec, (s16)*P<s16>(self.a + 8)) == 1) {
        u32 engine = call_this(0x0044d4c0, train);
        if (call_this(0x0040b880, self) == 0) {
            rec = *P<u32>(v[5] + 0x40);
            if (*P<u32>(train + 0x60) != 4 && call_this<bool>(0x0044bd10, rec)) {
                self[6] = 1;
                *P<u32>(piece + 0x440) = 1;
            } else if (*P<u32>(train + 0x64) != 4 && *P<u32>(train + 0x64) != 5 && call_this<bool>(0x0044bd30, rec)) {
                self[7] = 1;
                *P<u32>(piece + 0x444) = 1;
            }
            if (engine && *P<u16>(engine + 0x114) == 0) call_virtual(engine, 0x1c, 1u);
        } else {
            u32 it2 = v[5];
            u32 r2 = *P<u32>(it2 + 0x40);
            if (r2 == 0) { }  // STAND-IN: second use, see above
            switch (*P<u8>(r2 + 0x63a)) {  // off the screen?
                case 1: if (self[3] < 1) self[6] = 2; break;
                case 2: if (self[3] > G<s32>(0x004aad0c)) self[6] = 2; break;
                case 3: if (self[4] < 1) self[6] = 2; break;
                case 4: if (self[4] >= G<s32>(0x004aad10)) self[6] = 2; break;
            }
            if (self[6] != 2 && self[6] != 3) {
                call_this(0x0044d740, train, 1u);
            } else {
                switch (*P<u8>(*P<u32>(it2 + 0x40) + 0x63a)) {
                    case 1: case 7: self[3] -= 1; break;
                    case 2: case 8: self[3] += 1; break;
                    case 3: case 9: self[4] -= 1; break;
                    case 4: case 10: self[4] += 1; break;
                }
            }
        }
    }
    if (*P<u32>(train + 0x5c) == 2 && (item = v[5]) != 0 && self[6] == 0 && self[7] == 0) {  // follow the route
        u32 i = v[1] == 1 ? v[2] + 1 : v[2] - 1;
        v[2] = i;
        self[3] = *P<s16>(*P<u32>(rec + 0x630) + i * 4) + *P<s16>(item + 0x88) * 16;
        self[4] = *P<s16>(*P<u32>(rec + 0x630) + i * 4 + 2) + *P<s16>(item + 0x8a) * 16;
        goto done;
    }
    if (self[6] == 1 || self[7] == 1) {
        u32 it = v[5];
        u32 r3 = *P<u32>(it + 0x40);
        if (r3 == 0) { }  // STAND-IN: second use, see above
        switch (*P<u8>(r3 + 0x63a)) {
            case 1: case 7: self[3] -= 1; break;
            case 2: case 8: self[3] += 1; break;
            case 3: case 9: self[4] -= 1; break;
            case 4: case 10: self[4] += 1; break;
        }
        u32 r4 = *P<u32>(it + 0x40);
        if (r4 == 0) { }  // STAND-IN: second use, see above
        switch (*P<u8>(r4 + 0x63a)) {
            case 1: if (self[3] < 1) { self[6] = 2; goto done; } break;
            case 2: if (self[3] > G<s32>(0x004aad0c)) { self[6] = 2; goto done; } break;
            case 3: if (self[4] < 1) { self[6] = 2; goto done; } break;
            case 4: if (self[4] >= G<s32>(0x004aad10)) { self[6] = 2; goto done; } break;
        }
    } else if (self[6] == 4) {
        u32 r = *P<u32>(v[5] + 0x40);
        switch (*P<u8>(r + 0x63a)) {
            case 1: self[3] += 1; break;
            case 2: self[3] -= 1; break;
            case 3: self[4] += 1; break;
            case 4: self[4] -= 1; break;
        }
        switch (*P<u8>(r + 0x63a)) {
            case 1: if (self[3] >= 0) { self[6] = 0; goto done; } break;
            case 2: if (self[3] < G<s32>(0x004aad0c)) { self[6] = 0; goto done; } break;
            case 3: if (self[4] >= 0) { self[6] = 0; goto done; } break;
            case 4: if (self[4] <= G<s32>(0x004aad10)) { self[6] = 0; goto done; } break;
        }
    } else if (self[7] == 4 || self[7] == 5) {
        call_this(0x0040cb10, self);
    }
done:
    return true;
back:
        if (self[6] == 4) {  // coming back
            switch (*P<u8>(rec + 0x63a)) {
                case 1: self[3] += 1; break;
                case 2: self[3] -= 1; break;
                case 3: self[4] += 1; break;
                case 4: self[4] -= 1; break;
            }
            switch (*P<u8>(rec + 0x63a)) {
                case 1: if (self[3] >= 0) { self[6] = 0; goto done; } break;
                case 2: if (self[3] < G<s32>(0x004aad0c)) { self[6] = 0; goto done; } break;
                case 3: if (self[4] >= 0) { self[6] = 0; goto done; } break;
                case 4: if (self[4] <= G<s32>(0x004aad10)) { self[6] = 0; goto done; } break;
            }
        } else if (self[7] == 4 || self[7] == 5) {
            call_this(0x0040cb10, self);
        }
        goto done;
}
DECOMP_THISCALL(0x0040c580, RouteView_Step);

// 0040cb10: scrolls the view one step in the direction of the pressed arrow
// item (the item at +14h, its +40h record's kind byte at 63Ah: 7 right, 8 left,
// 9 down, 10 up), moving the position (+0Ch, +10h), and when that crosses the
// edge of the visible area (sizes at +88h / +8Ah of the item, +16Bh / +16Ch of
// the record, in 16-pixel tiles), re-centers through 0040b610 and clears +1Ch.
// True when +1Ch is 0 afterwards.
static bool View_ScrollStep(P<u8> self) {
    u32 item = *P<u32>(self + 0x14);
    u32 rec = *P<u32>(item + 0x40);
    P<s32> x(self.a + 0xc), y(self.a + 0x10);
    switch (*P<u8>(rec + 0x63a)) {
        case 7: *x += 1; break;
        case 8: *x -= 1; break;
        case 9: *y += 1; break;
        case 10: *y -= 1; break;
    }
    switch (*P<u8>(rec + 0x63a)) {
        case 7:
            if (*x > (s32)(((u32)*P<u8>(rec + 0x16b) + *P<s16>(item + 0x88)) * 16 - 16)) {
                call_this(0x0040b610, self, (u32)*x, (u32)*y);
                *P<u32>(self + 0x1c) = 0;
            }
            break;
        case 8:
            if (*x < (*P<s16>(item + 0x88) + 1) * 16) {
                call_this(0x0040b610, self, (u32)*x, (u32)*y);
                *P<u32>(self + 0x1c) = 0;
            }
            break;
        case 9:
            if (*y > (s32)(((u32)*P<u8>(rec + 0x16c) + *P<s16>(item + 0x8a) - 2) * 16)) {
                call_this(0x0040b610, self, (u32)*x, (u32)*y);
                *P<u32>(self + 0x1c) = 0;
            }
            break;
        case 10:
            if (*y < (*P<s16>(item + 0x8a) + 1) * 16) {
                call_this(0x0040b610, self, (u32)*x, (u32)*y);
                *P<u32>(self + 0x1c) = 0;
            }
            break;
    }
    return *P<u32>(self + 0x1c) == 0 ? true : false;
}
DECOMP_THISCALL(0x0040cb10, View_ScrollStep);

// 0040cc20: checks the object's position against the world edges by its kind (byte at 63Ah of the record at 40h of the owner at 14h): kinds 1/2 test the value at +0Ch against 0 / the limit at 4AAD0C, kinds 3/4 the value at +10h against 0 / the limit at 4AAD10; past an edge the state at 18h becomes 2.
static void Mover_CheckEdges(P<u8> self) {
    switch (*P<u8>(*P<u32>(*P<u32>(self + 0x14) + 0x40) + 0x63a)) {
    case 1:
        if (*P<s32>(self + 0x0c) < 1) {
            *P<u32>(self + 0x18) = 2;
            return;
        }
        break;
    case 2:
        if (*P<s32>(self + 0x0c) > G<s32>(0x004aad0c)) {
            *P<u32>(self + 0x18) = 2;
            return;
        }
        break;
    case 3:
        if (*P<s32>(self + 0x10) < 1) {
            *P<u32>(self + 0x18) = 2;
            return;
        }
        break;
    case 4:
        if (*P<s32>(self + 0x10) >= G<s32>(0x004aad10)) *P<u32>(self + 0x18) = 2;
    }
}
DECOMP_THISCALL(0x0040cc20, Mover_CheckEdges);

// DECOMP_SYMBOLS 100: names the original declared before this function; without them Visual C++ 5.0 swaps eax and edx here (100..136 match, 0..63 do not)
// 0040cc90: while the state at 1Ch is 1, checks the position (+0Ch / +10h) against the owner's (14h) cell box by the kind in the record (63Ah): kinds 7..10 test one edge each (box origin from the owner's 16-bit cell at +88h / +8Ah, size from the record's byte at +16Bh / +16Ch, 16 pixels per cell); past that edge the state becomes 2.
static void Mover_CheckBox(P<u8> self) {
    if (*P<s32>(self + 0x1c) == 1) {
        P<u8> owner = *P<u32>(self + 0x14);
        P<u8> rec = *P<u32>(owner + 0x40);
        switch (rec[0x63a]) {
        case 7:
            if (*P<s32>(self + 0x0c) < (s32)(((u32)rec[0x16b] + (u32)(s32)*P<s16>(owner + 0x88)) * 0x10 - 0x10)) {
                *P<u32>(self + 0x1c) = 2;
                return;
            }
            break;
        case 8:
            if (*P<s32>(self + 0x0c) > (*P<s16>(owner + 0x88) + 1) * 0x10) {
                *P<u32>(self + 0x1c) = 2;
                return;
            }
            break;
        case 9:
            if (*P<s32>(self + 0x10) < (s32)(((u32)rec[0x16c] + (u32)(s32)*P<s16>(owner + 0x8a)) * 0x10 - 0x10)) {
                *P<u32>(self + 0x1c) = 2;
                return;
            }
            break;
        case 10:
            if (*P<s32>(self + 0x10) > (*P<s16>(owner + 0x8a) + 1) * 0x10) *P<u32>(self + 0x1c) = 2;
        }
    }
}
DECOMP_THISCALL(0x0040cc90, Mover_CheckBox);
// `move_at = input + 0x60` at the top keeps `input` in its stack slot.
struct MoverRecord {  // the piece record a mover runs on
    u32 vtbl;
    s32 id;  // +4
    u8 pad0[0x636 - 8];
    u16 last;  // +636h
    u8 pad1[2];
    u8 kind;  // +63Ah
};
struct MoverOwner {  // the train the mover belongs to
    u8 pad0[0x40];
    P<MoverRecord> rec;  // +40h
    u8 pad1[0x10c - 0x44];
    s32 mode;  // +10Ch
};
struct Mover {  // a train's mover: the piece index, position and two states
    u32 vtbl;
    s32 flipped;  // +4
    s32 index;  // +8
    s32 x;  // +Ch
    s32 y;  // +10h
    P<MoverOwner> owner;  // +14h
    s32 state;  // +18h
    s32 action_state;  // +1Ch
};

// 0040cd60: one step of a train's mover: flips +4, advances the edge state at 18h (4 = left the
// world: back to 0 inside the edges, then re-centered or its index reset by the record's kind) and
// the action state at 1Ch by the input and the record id.
static void Mover_Step(P<Mover> self, u32 input) {
    P<MoverRecord> rec = self->owner->rec;
    u32 move_at = input + 0x60;
    call_this<bool>(0x0044bcd0, rec, (s16)self->index);
    if (call_this<bool>(0x0044bcd0, rec, (s16)self->index) == false) {
        self->flipped = self->flipped == 0;
    } else if (call_this(0x0040b880, self) == 0) {
        self->flipped = self->flipped == 0;
    } else {
        self->flipped = self->flipped == 0;
    }
    switch (self->state) {
    case 1:
        self->state = 4;
        break;
    case 2:
        self->state = 4;
        break;
    case 0:
        if (*P<s32>(move_at) == 1 && self->owner->mode == 3) self->state = 1;
        break;
    case 4:
        self->state = 1;
        break;
    case 5:
        self->state = 1;
        break;
    }
    if (self->state == 4) {
        switch (rec->kind) {
        case 1:
            if (self->x >= 0) self->state = 0;
            break;
        case 2:
            if (*P<s32>((u32)self + 0xc) < G<s32>(0x004aad0c)) self->state = 0;
            break;
        case 3:
            if (self->y >= 0) self->state = 0;
            break;
        case 4:
            if (*P<s32>((u32)self + 0x10) <= G<s32>(0x004aad10)) self->state = 0;
            break;
        }
        if (self->state == 0 && self->owner->mode == 3) {
            call_this(0x0040b610, self, self->x, self->y);
        } else if (self->state != 0) {
            switch (rec->kind) {
            case 1:
                self->index = rec->last - 1;
                break;
            case 2:
                self->index = 1;
                break;
            case 3:
                self->index = 1;
                break;
            case 4:
                self->index = rec->last - 1;
                break;
            }
        }
    }
    switch (self->action_state) {
    case 1:
        self->action_state = 4;
        return;
    case 0: {
        if (self->owner->mode != 4) return;
        s32 action = *P<s32>(input + 0x64);
        if (action == 4 || action == 5) {
            self->action_state = 1;
            return;
        }
        if (action != 0) return;
        P<MoverRecord> r = self->owner->rec;
        switch (r == 0 ? -1 : r->id) {
        case 0xc54:
            if (self->flipped == 0) self->action_state = 1;
            return;
        case 0xc56:
            if (self->flipped == 1) self->action_state = 1;
            return;
        case 0xc5a:
            if (self->flipped == 1) self->action_state = 1;
            return;
        case 0xc58:
            if (self->flipped == 0) self->action_state = 1;
            return;
        }
        return;
    }
    case 4:
        self->action_state = 1;
        return;
    case 5:
        self->action_state = 1;
        return;
    }
}
DECOMP_THISCALL(0x0040cd60, Mover_Step);


// 0040cfa0: constructor of the class with vtable 00477568: its base (004369d0), clears +28h,
// +2Ch (word), +4Ch, +50h and +30h, sets kind 7 at +4, -1 at +54h (word) and 1 at +56h, then
// runs its setup (0040d0b0 with the three arguments).
struct Obj477568 {
    u32 vtbl;
    u32 kind;
    u8 pad0[0x28 - 8];
    u32 f28;
    u16 f2c;
    u16 pad1;
    u32 f30;
    u8 pad2[0x4c - 0x34];
    u32 f4c;
    u32 f50;
    u16 f54;
    u8 f56;
};
static P<Obj477568> Obj477568_Construct(P<Obj477568> self, u32 a, u32 b, u32 c) {
    base_ctor(0x004369d0, self);
    *P<u32>(self) = 0x00477568;
    self->f28 = 0;
    self->f2c = 0;
    self->f4c = 0;
    self->f50 = 0;
    self->f30 = 0;
    self->kind = 7;
    self->f54 = 0xffff;
    self->f56 = 1;
    call_this(0x0040d0b0, self, a, b, c);
    return self;
}
DECOMP_CONSTRUCTOR(0x0040cfa0, Obj477568_Construct);

// 0040d020 / 0040d660 / 0040e660 / 0040f270 / 00410660: deleting destructors (flags bit 0: free the memory).
// DECOMP_COMPILER_MADE M_0040cfa0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static P<u32> Obj_Delete_0040d040(P<u32> self, u32 flags) {
    call_this(0x0040d040, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x0040d020, Obj_Delete_0040d040);

// 0040d040: destructor of the class with vtable 00477568: 00436a00 first, deletes the
// object at +28h (virtual deleting destructor, argument 1) and clears it, then its base (00436a00).
static void Obj477568_Destroy(P<u8> self) {
    *P<u32>(self) = 0x00477568;
    call_this(0x00436a00, self);
    u32 held = *P<u32>(self + 0x28);
    if (held != 0) {
        call_virtual(held, 0, 1u);
        *P<u32>(self + 0x28) = 0;
    }
    base_dtor(0x00436a00, self);
}
DECOMP_DESTRUCTOR(0x0040d040, Obj477568_Destroy);

// 0040d0b0: attaches the image `img` (+44h) and its owner `owner` (+24h): without either it
// clears the flag byte at +18h; otherwise sets the rectangle at +8 from the image's position
// (+2Eh, +30h) and size (+28h, +2Ah) and the one at +34h from (0, 0) and its size, step 1 at +48h,
// the flags at +2Ch and -1 at +54h; with flag 2 raises the owner's limit at +0A8h to
// (position x / 57) - 2.
struct ImgOwner {
    u8 pad[0xa8];
    s32 limit;
};
struct ImgInfo {
    u8 pad[0x28];
    u16 w;
    u16 h;
    u16 padx;
    s16 x;
    s16 y;
};
struct AttachObj {
    u32 vtbl;
    u32 pad0;
    Rect box;
    u8 flag;
    u8 pad1[0x24 - 0x19];
    P<ImgOwner> owner;
    u8 pad2[0x2c - 0x28];
    u16 flags;
    u8 pad3[0x34 - 0x2e];
    Rect local;
    P<ImgInfo> img;
    u16 step;
    u8 pad4[0x54 - 0x4a];
    u16 f54;
};
static void Obj_AttachImage(P<AttachObj> self, P<ImgOwner> owner, P<ImgInfo> img, u16 flags) {
    self->owner = owner;
    self->img = img;
    if (owner == 0 || img == 0) {
        self->flag = 0;
    } else {
        call_import(0x00477384, (u32)self + 8, (s32)img->x, (s32)img->y,
                    (u32)img->w + (s32)img->x, (u32)img->h + (s32)img->y);
        call_import(0x00477384, (u32)self + 0x34, 0u, 0u, (u32)self->img->w, (u32)self->img->h);
        self->step = 1;
        self->flags = flags;
        self->f54 = 0xffff;
        if ((flags & 2) != 0) {
            s32 limit = (s32)self->img->x / 0x39 - 2;
            if (self->owner->limit < limit) self->owner->limit = limit;
        }
    }
}
DECOMP_THISCALL(0x0040d0b0, Obj_AttachImage);

// 0040d170: sets a button's look (state 1-4, 16-bit at +48h) when it is
// active (+18h = 1) and the state changes, through its virtual method 18h:
// 1 normal (frame 0); 2 hover (frame count - 2 of its image +44h, or 1 when
// the image has 2 frames or fewer); 3 pressed (frame count - 1). State 4 copies
// the button's rectangle to the panel's button (+24h, its +9Ch), shifted left
// by 57 pixels per +A4h of the panel, sets that one to state 2 and calls its
// method 20h. The result is the last call's, or what the original leaves in
// EAX on the early exits.
struct WorldRect {  // a rectangle, copied as one
    u32 left, top, right, bottom;
};
static void Button_SetState(P<u8> self, s16 state) {
    if (self[0x18] != 1) return;
    if (*P<s16>(self + 0x48) == state) {
        leave_eax((incoming_eax() & 0xffff0000u) | (u16)state);
        return;
    }
    *P<s16>(self + 0x48) = state;
    switch (state) {
        case 1:
            call_virtual(self, 0x18, 0u);
            return;
        case 2:
            if (*P<u16>(*P<u32>(self + 0x44) + 0x2c) > 2) {
                call_virtual(self, 0x18, (u32)*P<u16>(*P<u32>(self + 0x44) + 0x2c) - 2);
                return;
            }
            call_virtual(self, 0x18, 1u);
            return;
        case 3:
            call_virtual(self, 0x18, (u32)*P<u16>(*P<u32>(self + 0x44) + 0x2c) - 1);
            return;
        case 4:
            *P<WorldRect>(*P<u32>(*P<u32>(self + 0x24) + 0x9c) + 8) = *P<WorldRect>(self + 8);
            P<u32>(*P<u32>(*P<u32>(self + 0x24) + 0x9c))[2] += 0u - *P<u32>(*P<u32>(self + 0x24) + 0xa4) * 57;
            P<u32>(*P<u32>(*P<u32>(self + 0x24) + 0x9c))[4] += 0u - *P<u32>(*P<u32>(self + 0x24) + 0xa4) * 57;
            call_this(0x0040d170, *P<u32>(*P<u32>(self + 0x24) + 0x9c), 2u);
            call_virtual(*P<u32>(*P<u32>(self + 0x24) + 0x9c), 0x20);
            return;
    }
    leave_eax((u32)((s32)state - 1));
}
DECOMP_THISCALL(0x0040d170, Button_SetState);

struct FrameRec {  // an animation record: frame size at +28h
    u8 pad0[0x28];
    u16 frame_size;  // +28h
};
struct FrameObj {  // an animated object
    u32 vt;
    u8 pad4[0x14];
    u8 state;  // +18h
    u8 pad19[0x34 - 0x19];
    s32 start;  // +34h
    u32 pad38;
    s32 end;  // +3Ch
    u8 pad40[4];
    P<FrameRec> rec;  // +44h
    u32 pad48;
    s32 frame;  // +4Ch
    u32 x50;  // +50h
};

// 0040d2a0: selects frame n (state byte 18h = 1): stores it at 4Ch, sets 34h / 3Ch to its start and
// end from the 16-bit frame size at +28h of the record at 44h, calls virtual slot 20h and clears 50h.
static void FrameObj_SelectFrame(P<FrameObj> self, s32 n) {
    if (self->state == 1) {
        self->frame = n;
        P<FrameRec> rec = self->rec;
        self->start = n * rec->frame_size;
        self->end = (n + 1) * rec->frame_size;
        call_virtual(self, 0x20);
        self->x50 = 0;
    }
}
DECOMP_THISCALL(0x0040d2a0, FrameObj_SelectFrame);

// 0040d2f0: advances the step counter at +50h of a type-1 object (byte +18h == 1) whose
// list at +44h has more than 3 entries (word +2Ch); from the third step on, moves the
// position at +4Ch to the next one (wrapping after entries - 3) through virtual 18h.
struct StepObj {
    u8 pad0[0x18];
    u8 kind;
    u8 pad1[0x44 - 0x19];
    P<u8> list;
    u16 mode;
    u16 pad2;
    u32 pos;
    s32 steps;
};
static bool Obj_StepPosition(P<StepObj> self) {
    if (self->kind == 1) {
        s32 steps = self->steps + 1;
        self->steps = steps;
        if (self->mode == 1) {
            u16 count = *P<u16>(self->list + 0x2c);
            if (count >= 4) {
                if (steps >= 3) {
                    u32 pos = self->pos;
                    u32 next;
                    if (pos < (u32)(count - 3)) next = pos + 1;
                    else next = 0;
                    if (pos != next) call_virtual(self, 0x18, next);
                }
                return true;
            }
        }
    }
    return false;
}
DECOMP_THISCALL(0x0040d2f0, Obj_StepPosition);

static const u32 OffsetRect = 0x00477374;

// 0040d340: draws a button that is active (+18h = 1) and visible (+56h) onto
// its panel (+24h). The button's rectangle (+8), shifted left by 57 pixels per
// +A4h of the panel when bit 2 of +2Ch is set, is drawn at the panel's origin
// (+30h, +34h) if it fits inside the panel's limits (+30h..+3Ch), from the
// source rectangle at +34h, by the image (+44h, its +24h) through 0042b960
// onto the panel's surface (+40h, its +10h). The rectangle, moved by the
// panel's screen position (+8, +0Ch) with OffsetRect, is then marked for
// redraw. The result is the marking's, or what the original leaves in EAX.
static void Button_Draw(P<u8> self) {
    if (self[0x18] != 1) return;
    if (!self[0x56]) {
        leave_eax(incoming_eax() & ~0xffu);
        return;
    }
    Rect r = *P<Rect>(self + 8);
    if (self[0x2c] & 2) {
        s32 d = *P<s32>(*P<u32>(self + 0x24) + 0xa4) * 57;
        r.left -= d;
        r.right -= d;
    }
    StackBuf rect(16);
    *P<Rect>(rect.a) = r;
    u32 panel = *P<u32>(self + 0x24);
    s32 ox = *P<s32>(panel + 0x30);
    r.left += ox;
    r.right += ox;
    if (r.left < ox || r.top < *P<s32>(panel + 0x34) || r.right > *P<s32>(panel + 0x38) || r.bottom > *P<s32>(panel + 0x3c)) {
        leave_eax((u32)r.left);
        return;
    }
    call_this(0x0042b960, *P<u32>(*P<u32>(self + 0x44) + 0x24), r, *P<u32>(*P<u32>(panel + 0x40) + 0x10), *P<Rect>(self + 0x34), 1u);
    panel = *P<u32>(self + 0x24);
    call_import(OffsetRect, rect.a, *P<u32>(panel + 8), *P<u32>(panel + 0xc));
    call_this(0x00455840, 0x004aad08u, *P<Rect>(rect.a));
}
DECOMP_THISCALL(0x0040d340, Button_Draw);
