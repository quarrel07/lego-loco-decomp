// obj65_0044da50: object 65 of the game code, functions 0044da50..0044e830; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 0044da50: like 0044d9b0, but only for the objects whose kind (+78h) equals the argument:
// frees their attachments, runs 0044E630 and 0044D8A0 (last argument 0).
static void Group_ReleaseKind(P<u8> self, u32 kind) {
    s32 left = 4;
    P<u32> slot = self + 8;
    do {
        P<u8> obj = *slot;
        if (obj.a != 0 && *P<u8>(obj + 0x78) == (u8)kind) {
            P<u32> att = obj + 0x38;
            s32 n = 8;
            do {
                if (*att != 0) {
                    call_this(0x004336a0, *att);
                    *att = 0;
                }
                att = att + 1;
                n--;
            } while (n != 0);
            call_this(0x0044e630, self, *slot);
            call_this(0x0044d8a0, self, (u32)*P<u16>(*slot + 0x7a), kind, 0u);
        }
        slot = slot + 1;
        left--;
    } while (left != 0);
}
DECOMP_THISCALL(0x0044da50, Group_ReleaseKind);



struct PanelMember {
    u8 pad0[8];
    Rect area;  // +8
};
struct Panel {
    u8 pad0[0x10];
    P<PanelMember> members[4];  // +10h
    u8 pad20[0x18];
    u32 images[8];  // +38h
    u8 pad58[0xc];
    s32 state;  // +64h
    u8 pad68[0x10];
    u8 f78;   // +78h
    u8 pad79;
    u16 f7a;  // +7Ah
};
struct PanelOther {
    u8 pad0[8];
    Rect area;  // +8
    u8 pad18[0x10c - 0x18];
    s32 kind;  // +10Ch
};
struct PanelSet {
    u8 pad0[8];
    P<Panel> panels[4];  // +8
};
// 0044dad0: for each of the four panels at +8: unless it is in state 2 (with the other panel not
// of kind 4), checks whether the rectangle of any of its members (+10h..+1Ch) intersects the other
// panel's rectangle (+8); if so frees its eight images from +38h (004336A0, each cleared), runs
// 0044E630 on it and 0044D8A0 with its fields +7Ah, +78h and 1.
static void PanelSet_ClearOverlapping(P<PanelSet> self, P<PanelOther> other) {
    StackBuf area(0x10);
    for (s32 i = 0; i < 4; i++) {
        if (self->panels[i] != 0u && (self->panels[i]->state != 2 || other->kind == 4)) {
            bool hit = false;
            for (u32 k = 0; k < 4; k++) {
                if (self->panels[i]->members[k] != 0u)
                    hit = hit || call_import(0x0047726c, area.a, P<Rect>(&self->panels[i]->members[k]->area), P<Rect>(&other->area)) != 0;
            }
            if (hit) {
                P<Panel> p = self->panels[i];
                for (u32 m = 0; m < 8; m++) {
                    if (p->images[m] != 0) {
                        call_this(0x004336a0, p->images[m]);
                        p->images[m] = 0;
                    }
                }
                call_this(0x0044e630, self, self->panels[i]);
                call_this(0x0044d8a0, self, self->panels[i]->f7a, (u8)self->panels[i]->f78, 1u);
            }
        }
    }
}
DECOMP_THISCALL(0x0044dad0, PanelSet_ClearOverlapping);

// 0044dbb0: false while the count at +4 is below 4 and the count at +6 is below 3.
static bool Group_IsFull(P<u8> self) {
    if (*P<u16>(self + 4) < 4 && *P<u16>(self + 6) < 3) return false;
    return true;
}
DECOMP_THISCALL(0x0044dbb0, Group_IsFull);

// 0044dbd0: runs 0044D500(arg) on each of the four objects at +8 whose state (+64h) is 0, 4, 5 or 1.
static void Group_Refresh(P<u8> self, u32 arg) {
    P<u32> p = self + 8;
    s32 n = 4;
    do {
        P<u8> obj = *p;
        if (obj.a != 0) {
            s32 st = *P<s32>(obj + 0x64);
            if (st == 0 || st == 4 || st == 5 || st == 1) call_this(0x0044d500, obj, arg);
        }
        p = p + 1;
        n--;
    } while (n != 0);
}
DECOMP_THISCALL(0x0044dbd0, Group_Refresh);

// DECOMP_FUNCS 1: right after a function with try/catch, the returns get their own epilogues

// ---- 0044dc10: two `new` of one class in one function (states 0 and 1) ----

// The trains on the layout: how many are placed (+4h) and running (+6h), four slots (+8h).
struct TrainSet {
    u32 vtbl;
    u16 placed;  // 4
    u16 running;  // 6
    u32 slots[4];  // 8
};
// 0044dc10: adds a train (0044be50, 94h bytes) in the first free slot, unless four are placed or
// three run: without `codes` an engine of a random kind (1804h + 0, 2 or 4) with up to four random
// cars (2: 1866h.., 3: 186Ch.., 4: 1870h), else the engine codes[0] and the cars codes[1..3]. When
// it has a body (+10h) whose kind (+18h) is 1, it gets the name "<player> <number>" (slot 34h),
// is counted and placed at `where` (0044c170); otherwise it is deleted. Returns the slot.
static u32 TrainSet_Add(P<TrainSet> self, u32 where, P<u32> codes) {
    if (self->placed >= 4) goto full;
    if (self->running >= 3) {
    full:
        return 0;
    }
    StackBuf name(0xc);
    u32 i;
    for (i = 0; i < 4; i++) {
        if (self->slots[i] != 0) continue;
        u32 train;
        if (codes == 0) {
            train = new_object(0x94, 0x0044be50, (s32)rt_call(0x00466150) % 3 * 2 + 0x1804, 0u, (u8)0, 0u);
            self->slots[i] = train;
            if (train == 0) break;
            if (*P<u32>(train + 0x10) != 0 && *P<u8>(*P<u32>(train + 0x10) + 0x18) == 1) {
                rt_call(0x00467ff0, name.a, 10u, 0x0047f030u, G<u32>(0x004aa4a8) + 6, (u32)*P<u16>(train + 0x7a));
                call_virtual(*P<u32>(self->slots[i] + 0x10), 0x34, name.a);
                u32 cars = (s32)rt_call(0x00466150) % 5;
                for (u32 k = 0; k < cars; k++) {
                    switch ((s32)rt_call(0x00466150) % 3 + 2) {
                    case 2:
                        call_this(0x0044c220, self->slots[i], (s32)rt_call(0x00466150) % 3 * 2 + 0x1866, 2u, (u8)0);
                        break;
                    case 3:
                        call_this(0x0044c220, self->slots[i], (s32)rt_call(0x00466150) % 2 * 2 + 0x186c, 3u, (u8)0);
                        break;
                    case 4:
                        call_this(0x0044c220, self->slots[i], 0x1870u, 4u, (u8)0);
                        break;
                    }
                }
            } else {
                call_virtual(train, 0, 1u);
                self->slots[i] = 0;
                break;
            }
        } else {
            train = new_object(0x94, 0x0044be50, *codes, 0u, (u8)0, 0u);
            self->slots[i] = train;
            if (train == 0) break;
            if (*P<u32>(train + 0x10) != 0 && *P<u8>(*P<u32>(train + 0x10) + 0x18) == 1) {
                rt_call(0x00467ff0, name.a, 10u, 0x0047f030u, G<u32>(0x004aa4a8) + 6, (u32)*P<u16>(train + 0x7a));
                call_virtual(*P<u32>(self->slots[i] + 0x10), 0x34, name.a);
                call_this(0x0044d500, self->slots[i], (u8)0);
                for (u32 k = 1; k < 4; k++) {
                    if (codes[k] != 0) {
                        call_this(0x0044c220, self->slots[i], codes[k], rt_call(0x0040eb60, codes[k]), (u8)0);
                        call_this(0x0044d500, self->slots[i], (u8)0);
                    }
                }
            } else {
                call_virtual(train, 0, 1u);
                self->slots[i] = 0;
                break;
            }
        }
        self->placed++;
        self->running++;
        call_this(0x0044c170, self->slots[i], where, (u8)1);
        break;
    }
    return self->slots[i];
}
DECOMP_THISCALL(0x0044dc10, TrainSet_Add);

// 0044dea0: refreshes the panel object at +120h (when the mode at +11Ch is 1) from the record
// `rec` (a value then three item ids): selects the first value (slot 3Ch of the object at +10h)
// if it differs from the current one, runs 0044c310 three times, then 0044c220 for each non-zero
// item. Finishes with 0044c170. True if anything was changed.
static bool Panel_Refresh(P<u8> self, P<u32> rec) {
    bool changed = false;
    if (*P<u32>(self + 0x11c) == 1) {
        P<u8> panel = *P<u32>(self + 0x120);
        if (panel != 0) {
            u32 value = rec[0];
            if (call_this(0x0040e0d0, *P<u32>(panel + 0x10)) != value) {
                call_virtual(*P<u32>(panel + 0x10), 0x3c, value, 0xffffffffu);
                changed = true;
            }
            s32 n = 3;
            do {
                call_this(0x0044c310, panel, 1u);
                n--;
            } while (n != 0);
            P<u32> item = rec + 1;
            n = 3;
            do {
                if (*item != 0) {
                    call_this(0x0044c220, panel, *item, rt_call(0x0040eb60, *item), 0u);
                    changed = true;
                }
                item++;
                n--;
            } while (n != 0);
            call_this(0x0044c170, panel, self, 1u);
            return changed;
        }
    }
    return false;
}
DECOMP_STDCALL(0x0044dea0, Panel_Refresh);

struct Tile16b {  // a board cell as two 16-bit halves
    s16 x;
    s16 y;
};
struct AddedPanel {
    u8 pad0[0x68];
    u32 x68;  // +68h
};
struct PanelSlots {  // four panel slots at +8, their count at +4
    u32 vt;
    u16 count;  // +4
    u8 pad6[2];
    P<AddedPanel> slots[4];  // +8
};
struct PanelBoard {  // the object at 4FD3AC
    u8 pad0[0x7c4];
    s32 kind;  // +7C4h
};

// 0044df40: adds the panel `panel` to the first free of the four slots at +8 (count at +4), and
// puts it on the board cell for `pos` (x in the low half, y in the high half; one row lower for
// modes 1 and 2 when the board kind at 004FD3AC+7C4 is 2). Falls back to the cell list 004A9990
// entry 1, and marks the panel failed (0044d740 with 3) if there is none. True if added.
static bool Panels_Add(P<PanelSlots> self, P<AddedPanel> panel, u32 pos, u8 mode) {
    bool added = false;
    if (self->count < 4) {
        for (u16 i = 0; i < 4; i++) {
            if (self->slots[i] != 0) continue;
            self->slots[i] = panel;
            added = true;
            panel->x68 = 0;
            self->count++;
            StackBuf at(4);
            *P<u32>(at.a) = pos;
            u32 cell;
            switch (P<PanelBoard>(G<u32>(0x004fd3ac))->kind) {
            case 1:
                cell = call_this(0x0041e1f0, 0x004a9990u, 1u);
                break;
            case 2:
                if (mode == 1 || mode == 2) P<Tile16b>(at.a)->y = (s16)(*P<u32>(PARAM_ADDR(pos, 4) + 2) + 1);
                cell = call_this(0x00455620, 0x004aad08u, (s16)P<Tile16b>(at.a)->x, (s16)P<Tile16b>(at.a)->y, 0u);
                break;
            default:
                cell = call_this(0x0041e1f0, 0x004a9990u, 0u);
            }
            if (cell == 0) cell = call_this(0x0041e1f0, 0x004a9990u, 1u);
            if (cell != 0) call_this(0x0044f3a0, cell, panel);
            else call_this(0x0044d740, panel, 3u);
            break;
        }
    }
    return added;
}
DECOMP_THISCALL(0x0044df40, Panels_Add);

struct GridPos {  // a 16-bit grid position
    s16 x, y;
};
// (A comparison helper: the original tests each mode as a separate true/false.)
static bool Mode_Is(s32 mode, s32 m) { return mode == m; }

// 0044e020: updates the trains of a group (16-bit count at +4, four slots from
// +8; the group at 004A98B0 is the game's), in display modes 3 and 9 only.
// Each train is moved (0044e3f0) and updated (0044c3a0). A train in state 3
// (+5Ch) drops its 8 attached sounds or effects (+38h, released through
// 004336a0), is redrawn (0044e630) and placed back on the track via 0044d8a0
// (its +7Ah and +78h). A train marked for removal (+68h = 1) is marked done (2),
// drops the same attachments when it has a +4, is redrawn, leaves its slot
// (count - 1), and the network session (004FD3AC) is told, with the 16-bit
// pair at +88h of its track piece (+20h, then +14h).
// Releases a train's 8 attached sounds or effects (+38h) through 004336a0.
static void Train_DropAttachments(u32 train) {
    for (u32 k = 0; k < 8; k++) {
        P<u32> slot(train + 0x38 + k * 4);
        if (*slot) {
            call_this(0x004336a0, *slot);
            *slot = 0;
        }
    }
}
static void Trains_Update(P<u8> self) {
    if (*P<u16>(self + 4) == 0) return;
    s32 mode = G<s32>(0x004851f4);
    if (!Mode_Is(mode, 3) && !Mode_Is(mode, 9)) return;
    P<u32> slot(self.a + 8);
    for (int k = 4; k != 0; k--, slot++) {
        if (!*slot) continue;
        call_this(0x0044e3f0, self, *slot);
        call_this(0x0044c3a0, *slot);
        if (*P<u32>(*slot + 0x5c) == 3) {
            Train_DropAttachments(*slot);
            call_this(0x0044e630, self, *slot);
            call_this(0x0044d8a0, self, (u32)*P<u16>(*slot + 0x7a), (u8)*P<u8>(*slot + 0x78), 1u);
        } else if (*P<u32>(*slot + 0x68) == 1) {
            u32 train = *slot;
            GridPos where = *P<GridPos>(*P<u32>(*P<u32>(train + 0x20) + 0x14) + 0x88);
            *P<u32>(*slot + 0x68) = 2;
            if (*P<u32>(*slot + 4)) Train_DropAttachments(*slot);
            call_this(0x0044e630, self, *slot);
            *slot = 0;
            *P<u16>(self + 4) -= 1;
            call_this(0x0043e560, G<u32>(0x004fd3ac), (u32)(s32)where.x, (u32)(s32)where.y, train);
        }
    }
}
DECOMP_THISCALL(0x0044e020, Trains_Update);

struct RefOwner {  // an object whose +14h is the value looked for
    u8 pad0[0x14];
    s32 id;  // +14h
};
struct RefSlot {  // a slot's object: two links at +430h / +434h
    u8 pad0[0x430];
    P<RefOwner> a;  // +430h
    P<RefOwner> b;  // +434h
};
struct RefMember {  // a group member: last slot index at +0Ch, slots from +10h, owner at +20h
    u8 pad0[0xc];
    u16 last;  // +0Ch
    u8 padE[2];
    P<RefSlot> slots[4];  // +10h
    P<RefOwner> owner;  // +20h
};
struct RefGroup {
    u8 pad0[8];
    P<RefMember> members[4];  // +8
};

// 0044e160: does any of the four objects at +8 reference the value (the object at +20h, or the
// objects in its slots at +10h whose +430h / +434h link to it)? True when found.
static bool Group_References(P<RefGroup> self, s32 target) {
    bool found = false;
    for (u16 i = 0; i < 4; i++) {
        if (found) return found;
        P<RefMember> obj = self->members[i];
        if (obj == 0) continue;
        if (obj->owner != 0 && obj->owner->id == target) return true;
        for (s32 j = 0; j <= (s32)obj->last; j++) {
            if (obj->slots[j]->a->id == target) { found = true; break; }
            if (obj->slots[j]->b->id == target) { found = true; break; }
        }
        if (found) return found;
    }
    return found;
}
DECOMP_THISCALL(0x0044e160, Group_References);

struct DepthRec {  // a part's draw record: depth at +10h
    u8 pad_0[0x10];
    s32 depth;
};
struct DrawPart {  // a part: its draw record, mode and state
    u8 pad_0[0x430];
    P<DepthRec> rec;
    u8 pad_434[0x440 - 0x434];
    u32 mode;
    u32 state;
};
struct PartGroup {  // a group: last index (16-bit) at +0Ch, the parts from +10h
    u8 pad_0[0xc];
    u16 last;
    u16 pad_e;
    P<DrawPart> parts[1];
};
struct PartGatherer {
    u32 vtable;
    u16 count;
    u16 pad_6;
    P<PartGroup> groups[4];
    P<DrawPart> slots[16];
};
// 0044e200: gathers the parts to draw. The object has up to four groups (pointers at 8h..14h,
// used when the 16-bit count at 4 is nonzero); each group lists parts at +10h (last index,
// 16-bit, at +0Ch). Parts whose state (+444h) is 2 or 5, or whose mode (+440h) is 2, are left
// out. The rest fill the 16-slot list at 18h (cleared beforehand by 0044e2d0), which is then
// bubble sorted by the depth at +10h of each part's +430h record, until the first empty slot.
// The part is read again through the P fields at each use (VC5 then reloads state, as the original).
static void Obj_GatherPartsByDepth(P<PartGatherer> self) {
    s32 n = 0;
    if (self->count != 0) {
        for (int g = 0; g < 4; g++) {
            if (self->groups[g] != 0) {
                for (s32 i = 0; i <= (s32)self->groups[g]->last; i++) {
                    if (self->groups[g]->parts[i]->state != 2 && self->groups[g]->parts[i]->state != 5 && self->groups[g]->parts[i]->mode != 2) self->slots[n++] = self->groups[g]->parts[i];
                }
            }
        }
        if (n != 0) {
            bool swapped;
            do {
                swapped = false;
                for (int j = 0; j < 15; j++) {
                    P<DrawPart> cur;
                    P<DrawPart> next = self->slots[j + 1];
                    if (next == 0) break;
                    cur = self->slots[j];
                    if (cur->rec->depth > next->rec->depth) {
                        self->slots[j] = next;
                        swapped = true;
                        self->slots[j + 1] = cur;
                    }
                }
            } while (swapped);
        }
    }
}
DECOMP_THISCALL(0x0044e200, Obj_GatherPartsByDepth);

// 0044e2d0: clears the 16 values at offset 18h.
static u32 Obj_Clear16(P<u32> self) {
    for (int i = 0; i < 16; i++) self[6 + i] = 0;
    return 0;  // the original leaves EAX = 0 (the fill value)
}
DECOMP_THISCALL(0x0044e2d0, Obj_Clear16);

// 0044e2e0: redraws the object's parts (the depth-sorted list at +18h, see
// 0044e200) that are near the rectangle's top-left corner on the given layer
// (0040e250), each through 0040e160. On layer 1, after a part is drawn, the
// next part of the same kind (+44Ch) lying on layer 0 (+448h) that is near
// too is drawn as well.
static void Obj_RedrawPartsIn(P<u32> self, Rect area, s16 layer) {
    for (int i = 0; i < 16; i++) {
        u32 part = P<u32>(self.a + 0x18)[i];
        if (!part) return;
        if (!call_this<bool>(0x0040e250, part, (u32)area.left, (u32)area.top, layer, (u8)*P<u8>(*P<u32>(part + 0x44c) + 0x2c))) continue;
        call_this(0x0040e160, P<u32>(self.a + 0x18)[i], area);
        if ((s16)layer != 1) continue;
        for (int j = i + 1; j < 16; j++) {
            u32 q = P<u32>(self.a + 0x18)[j];
            if (!q) break;
            u32 q_kind = *P<u32>(q + 0x44c);
            if (q_kind == *P<u32>(P<u32>(self.a + 0x18)[i] + 0x44c) && *P<u16>(q + 0x448) == 0 &&
                call_this<bool>(0x0040e250, q, (u32)area.left, (u32)area.top, 0u, (u8)*P<u8>(q_kind + 0x2c))) {
                call_this(0x0040e160, self[6 + j], area);
                break;
            }
        }
    }
}
DECOMP_THISCALL(0x0044e2e0, Obj_RedrawPartsIn);
// 0044e3f0 Groups_CheckCrash: the Rect local filled field by field and the Point
// by value give the right registers when the multiply's operands come in the original's
// order (width first, so the car stays live and x takes ECX); that order follows the operand keys, which a
// name count of 211 to 1200 before the function flips (DECOMP_SYMBOLS below). The other group's
// timer goes through a local so its pointer is read after the 00466150 call, as the original's reload.
// 0044e3f0: checks a train group (arg) against the other groups (+8, four slots; only with at
// least two groups, +4): when the group (mode 2 at +5Ch, not in state 2 or 3 at +60h, not
// busy +64h = 2) has its view (+20h) point inside a car of another active group (one in mode 4
// needs its timer +28h; same view id +14h at the car's +430h or +434h; view kind +1Ch not 2),
// and that car's picture (+40h: 0042cb10 on its +10h, with the car's rectangle +30h and the
// point within it, the picture's width +14h times the car's frame +438h added) is not clear
// there, both groups go to mode 4 with a new timer of 1-100 and sound 3861h plays at the
// point (00423ab0 of 004FD220). Always false.
struct CrashCar {
    u8 pad0[8];
    s32 left;           // +8
    s32 top;            // +0Ch
    s32 right;          // +10h
    s32 bottom;         // +14h
    u8 pad1[0x30 - 0x18];
    Rect frame;         // +30h
    u32 picture;        // +40h (+10h its image, +14h its frame width, 16-bit)
    u8 pad2[0x430 - 0x44];
    u32 viewA;          // +430h
    u32 viewB;          // +434h
    u16 frameNo;        // +438h
};
struct CrashView {
    u8 pad0[0xc];
    s32 x;              // +0Ch
    s32 y;              // +10h
    s32 id;             // +14h
    u8 pad1[4];
    s32 kind;           // +1Ch
};
struct CrashGroup {
    u8 pad0[0xc];
    u16 carCount;       // +0Ch (the last car's index)
    u8 pad1[2];
    u32 cars[4];        // +10h
    u32 view;           // +20h
    u8 pad2[4];
    s32 timer;          // +28h
    u8 pad3[0x5c - 0x2c];
    s32 mode;           // +5Ch
    s32 state;          // +60h
    s32 busy;           // +64h
};
struct CrashGroups {
    u8 pad0[4];
    u16 count;          // +4
    u8 pad1[2];
    u32 groups[4];      // +8
};
// DECOMP_SYMBOLS 400: names the original declared before this function; it matches with 211-1200
static bool Groups_CheckCrash(P<CrashGroups> self, P<CrashGroup> group) {
    if (self->count < 2) return false;
    if (group == 0 || group->mode != 2 || group->state == 2 || group->state == 3 || group->busy == 2) return false;
    P<CrashView> view = group->view;
    for (s32 k = 0; k < 4; k++) {
#define OTHER P<CrashGroup>(self->groups[k])
        if (OTHER == 0 || OTHER->state == 2 || OTHER->state == 3 || OTHER->busy == 2) continue;
        if (OTHER->mode == 4 && OTHER->timer == 0) continue;
        if (OTHER == group) continue;
        for (u16 i = 0; i <= OTHER->carCount; i++) {
            if (OTHER->state != 2 || OTHER->state != 3 || OTHER->busy != 2) {
                P<CrashCar> car = OTHER->cars[i];
                if (*P<s32>(car->viewA + 0x14) != view->id && *P<s32>(car->viewB + 0x14) != view->id) continue;
                s32 left = car->left;
                if (left >= view->x || car->right <= view->x) continue;
                s32 top = car->top;
                if (top >= view->y || car->bottom <= view->y) continue;
                if (P<CrashView>(group->view)->kind == 2) continue;
                Rect r;
                r.left = car->frame.left; r.top = car->frame.top; r.right = car->frame.right; r.bottom = car->frame.bottom;
                u32 pic = car->picture;
                if (call_this<u8>(0x0042cb10, *P<u32>(pic + 0x10),
                                    r,
                                    Point(*P<u16>(pic + 0x14) * car->frameNo - left + view->x, view->y - top)))
                    continue;
                call_this(0x0044d740, group, 4u);
                group->timer = (s32)rt_call(0x00466150) % 100 + 1;
                call_this(0x00423ab0, 0x004fd220u, 0x3861u, 0u, 0x57u, P<CrashView>(group->view)->x, P<CrashView>(group->view)->y, 1u);
                if (OTHER->mode != 0) {
                    call_this(0x0044d740, OTHER, 4u);
                    s32 t = (s32)rt_call(0x00466150) % 100 + 1;
                    OTHER->timer = t;
                }
                break;
            }
        }
#undef OTHER
    }
    return false;
}
DECOMP_THISCALL(0x0044e3f0, Groups_CheckCrash);

struct ActorObj {  // has a state at +10Ch (7 = shown) and a virtual slot 1Ch (show/hide)
    u32 vt;
    u8 pad4[0x10c - 4];
    s32 state;  // +10Ch
};
struct ActorPart {
    u8 pad0[0x14];
    P<ActorObj> obj;  // +14h
};
struct ActorSlot {
    u8 pad0[0x430];
    P<ActorPart> part_a;  // +430h
    P<ActorPart> part_b;  // +434h
};
struct Spot {  // the map cell object at 004AAD08 (00455620)
    u32 vt;
    u8 pad4[0x11c - 4];
    u32 f11c;  // +11Ch
    P<Spot> held;  // +120h
    u8 pad124[4];
    u8 held_flag;  // +128h
};
struct Actor {
    u8 pad0[0xc];
    u16 count;  // +Ch
    u8 padE[2];
    P<ActorSlot> slots[4];  // +10h
    P<ActorPart> owner;  // +20h
    u8 pad24[0x2e - 0x24];
    s16 ax;  // +2Eh
    s16 ay;  // +30h
    s16 bx;  // +32h
    s16 by;  // +34h
    u8 pad36[0x60 - 0x36];
    s32 mode_a;  // +60h
    s32 mode_b;  // +64h
    u8 pad68[0x78 - 0x68];
    u8 b78;  // +78h
    u8 pad79;
    u16 w7a;  // +7Ah
};

// 0044e630: takes an actor off the map: 0044d500(0), clears the cell it stood on (+2Eh, +30h + 1:
// the object there gets 0044f410 for modes 2 and 3 and its +11Ch cleared) and the cell at
// (+32h, +34h + 1) for modes 1, 2, 4 and 5 (00412b50 for mode 2; when it held this actor it lets
// go), hides the parts (virtual 1Ch(1) when their state is 7) of its owner and of every slot, and
// releases the slots' parts (0040b5a0) and its owner.
static void Actor_TakeOff(P<Actor> self) {
    if (self != 0) {
        call_this(0x0044d500, self, (u8)0);
        P<Spot> spot = call_this(0x00455620, 0x004aad08u, (s16)self->ax, (s16)(self->ay + 1), 0u);
        if (spot != 0) {
            switch (self->mode_a) {
            case 2:
            case 3:
                call_this(0x0044f410, spot, (u32)self->w7a, (s8)self->b78);
            case 0:
            case 1:
            case 4:
            case 5:
                spot->f11c = 0;
            }
        }
        self->ax = -1;
        self->ay = -1;
        switch (self->mode_b) {
        case 1:
        case 2:
        case 4:
        case 5: {
            P<Spot> other = call_this(0x00455620, 0x004aad08u, (s16)self->bx, (s16)(self->by + 1), 0u);
            if (other != 0) {
                if (self->mode_b == 2) {
                    call_this(0x00412b50, other, (u32)self->w7a, (s8)self->b78);
                }
                if (other->held == self) {
                    other->held = 0u;
                    other->held_flag = 0;
                    call_virtual(other, 0x1c, 0u);
                    other->f11c = 0;
                }
            }
        }
        case 3:
            break;
        }
        self->bx = -1;
        self->by = -1;
        P<ActorObj> shown = self->owner->obj;
        if (shown != 0 && shown->state == 7) {
            call_virtual(shown, 0x1c, 1u);
        }
        for (s32 i = 0; i <= self->count; i++) {
            P<ActorObj> a = self->slots[i]->part_a->obj;
            if (a != 0 && a->state == 7) {
                call_virtual(a, 0x1c, 1u);
            }
            P<ActorObj> b = self->slots[i]->part_b->obj;
            if (b != 0 && b->state == 7) {
                call_virtual(b, 0x1c, 1u);
            }
        }
        for (s32 i = 0; i <= self->count; i++) {
            if (self->slots[i] != 0) {
                call_this(0x0040b5a0, self->slots[i]->part_a);
                call_this(0x0040b5a0, self->slots[i]->part_b);
            }
        }
        if (self->owner != 0) {
            call_this(0x0040b5a0, self->owner);
        }
    }
}
DECOMP_STDCALL(0x0044e630, Actor_TakeOff);

// 0044e800: frees the 8 attachments at +38h of the object (004336A0 each) and clears the slots.
static void Obj_FreeAttachments(P<u8> obj) {
    P<u32> p = obj + 0x38;
    s32 n = 8;
    do {
        if (*p != 0) {
            call_this(0x004336a0, *p);
            *p = 0;
        }
        p = p + 1;
        n--;
    } while (n != 0);
}
DECOMP_STDCALL(0x0044e800, Obj_FreeAttachments);

struct HitChild {
    u8 pad00[0x24];
    u8 active;  // 24
};
struct HitMember {
    u8 pad00[0xc];
    u16 last;  // C
    u8 pad0e[2];
    u32 children[1];  // 10
};
struct HitGroup {
    u8 pad00[8];
    u32 members[4];  // 8
};
// 0044e830: asks each child object (flag +24h set) of the four group members at +8 whether it takes the
// point (method 8); the first that does is passed to 0042D040 of the global 004852A0. True when one did.
// False at once while the global flag 0048557C is clear. The indexed outer loop (not a slot pointer
// counted down) gives the original's [eax+edi] child load.
static bool Group_HitChild(P<HitGroup> self, u32 x, u32 y) {
    bool hit = false;
    if (G<u8>(0x0048557c) == 0) return false;
    for (u32 g = 0; g < 4; g++) {
        if (self->members[g] != 0) {
            for (u32 i = 0; i <= (u32)P<HitMember>(self->members[g])->last; i++) {
                P<HitChild> child = P<HitMember>(self->members[g])->children[i];
                if (child != 0 && child->active == 1 && call_virtual<bool>(child, 8, x, y)) {
                    call_this(0x0042d040, 0x004852a0u, P<HitMember>(self->members[g])->children[i]);
                    hit = true;
                    break;
                }
            }
        }
    }
    return hit;
}
DECOMP_THISCALL(0x0044e830, Group_HitChild);
