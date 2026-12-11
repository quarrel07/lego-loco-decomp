// obj25_0041f4e0: object 25 of the game code, functions 0041f4e0..00422ea0; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"

// 0041f4e0: empties the two lists at +8 (next at +30h) and +0Ch (next at +44h): each node is
// unlinked, destroyed (0041f540 / 0041f590) and freed.
struct NodeA { u8 _0[0x30]; P<NodeA> next; };
struct NodeB { u8 _0[0x44]; P<NodeB> next; };
struct TwoLists { u8 _0[8]; P<NodeA> listA; P<NodeB> listB; };
static void Lists_Clear(P<TwoLists> self) {
    P<NodeA> a = self->listA;
    while (a != 0) {
        self->listA = a->next;
        if (a != 0) {
            call_this(0x0041f540, a);
            rt_call(0x00465cd0, a);
        }
        a = self->listA;
    }
    P<NodeB> b = self->listB;
    while (b != 0) {
        self->listB = b->next;
        if (b != 0) {
            call_this(0x0041f590, b);
            rt_call(0x00465cd0, b);
        }
        b = self->listB;
    }
}
DECOMP_THISCALL(0x0041f4e0, Lists_Clear);

// 0041f540: destructor of a pair of 14h-byte lists (each destroyed by 00412660): the
// one at +14h first, then the one at +0.
static void ListPair_Destroy(P<u8> self) {
    member_dtor(0x00412660, self + 0x14);
    member_dtor(0x00412660, self);
}
DECOMP_DESTRUCTOR(0x0041f540, ListPair_Destroy);

// 0041f590: destructor of a pair of lists, the one at +14h first, then the one at +0
// (as 0041f540, with the second list as its own base-like member at +0).
static void ListPairB_Destroy(P<u8> self) {
    member_dtor(0x00412660, self + 0x14);
    member_dtor(0x00412660, self);
}
DECOMP_DESTRUCTOR(0x0041f590, ListPairB_Destroy);

// 0041f5e0: reads the "LoadEvents" entries 001, 002, ... of "<dir 004A99C8><name>.ini" in
// LOCO.INI until an empty one, handing each (0041fb20) to this list. Always true.
static bool EventList_Load(u32 self, u32 name) {
    LocalObject ini(0x10c, 0x00452ce0, 0x00452d50, 0x0047e628u);
    StackBuf path(0x104);
    StackBuf num(0x104);
    u32 n = 0;
    rt_call(0x00466d60, path.a, 0x0047e61cu, 0x004a99c8u, name);
    rt_call(0x00466d60, ini.a + 4, path.a);
    while (1) {
        n++;
        rt_call(0x00466d60, num.a, 0x0047e614u, n);
        call_this(0x00452d80, ini.a, 0x0047e608u, num.a, 0x004851d0u, path.a, 0x104u);
        if (*P<u8>(path.a) == 0) break;
        call_this(0x0041fb20, self, path.a);
    }
    return true;
}
DECOMP_THISCALL(0x0041f5e0, EventList_Load);

// 0041f6e0: reads the "TimeEvents" entries 001, 002, ... of "<dir 004A99C8><name>.ini" in LOCO.INI
// until an empty one, handing each (0041fbe0) to this list. Always true.
static bool TimeEvents_Load(u32 self, u32 name) {
    LocalObject ini(0x10c, 0x00452ce0, 0x00452d50, 0x0047e628u);
    StackBuf path(0x104);
    StackBuf num(0x104);
    rt_call(0x00466d60, path.a, 0x0047e61cu, 0x004a99c8u, name);
    rt_call(0x00466d60, ini.a + 4, path.a);
    u32 n = 0;
    while (1) {
        n++;
        rt_call(0x00466d60, num.a, 0x0047e614u, n);
        call_this(0x00452d80, ini.a, 0x0047e634u, num.a, 0x004851d0u, path.a, 0x104u);
        if (*P<u8>(path.a) == 0) break;
        call_this(0x0041fbe0, self, path.a);
    }
    return true;
}
DECOMP_THISCALL(0x0041f6e0, TimeEvents_Load);

// 0041f7e0: reads the "EasterEggs" keys 1, 2, ... (until one is missing) from the ini file
// "<dir>LOCO.INI" (a local file object 00452ce0 / 00452d50 whose own name buffer is at +4); each
// found name is looked up (00446ea0 on 004855e8) and its entry gets byte +163h set; stores the
// count at +10h. Returns true.
static bool EasterEggs_Load(P<u8> self, u32 name) {
    LocalObject ini(0x314, 0x00452ce0, 0x00452d50, 0x0047e628u);
    rt_call(0x00466d60, (ini.a + 0x210), 0x0047e61cu, 0x004a99c8u, name);
    rt_call(0x00466d60, ini.a + 4, (ini.a + 0x210));
    s32 n = 0;
    while (true) {
        n++;
        rt_call(0x00466d60, (ini.a + 0x10c), 0x0047e64cu, n);
        u32 v = call_this(0x00452d60, G<u32>(0x004a9eec), 0x0047e640u, (ini.a + 0x10c), 0u);
        if (v == 0) break;
        u32 e = call_this(0x00446ea0, 0x004855e8u, v);
        if (e != 0) *P<u8>(e + 0x163) = 1;
    }
    *P<u32>(self + 0x10) = n - 1;
    return true;
}
DECOMP_THISCALL(0x0041f7e0, EasterEggs_Load);




// 0041f8e0: for the item found by name in table 004855E8 (00446ea0) that isn't marked yet (+163): makes the next
// key text "<format 0047E64C, counter at +10>" and asks 00452db0 (on 004A9EEC, section 0047E640) with that key and
// the name; when it answers 1 the item is marked (+163 = 1). Result is that answer (0 when there was no such item).
static u8 Obj_MarkNamed(P<u8> self, u32 name) {
    StackBuf key(0x104);
    u32 item = call_this(0x00446ea0, 0x004855e8, name);
    if (item && *P<u8>(item + 0x163) != 1) {
        *P<u32>(self + 0x10) += 1;
        u32 n = *P<u32>(self + 0x10);
        rt_call(0x00466d60, key.a, 0x0047e64c, n);
        u8 ok = call_this<u8>(0x00452db0, G<u32>(0x004a9eec), 0x0047e640, key.a, name);
        if (ok == 1) *P<u8>(item + 0x163) = ok;
        return ok;
    }
    return 0;
}
DECOMP_THISCALL(0x0041f8e0, Obj_MarkNamed);

struct TmRec {
    u8 pad0[0xc];
    s32 mday;
    s32 mon;
};
struct EggNode {
    u8 pad0[0x28];
    u32 a, b;
    P<EggNode> next;
};
struct EggHolder {
    u8 pad0[4];
    u32 clock;
    P<EggNode> head;
    u8 pad1[0x10 - 0xc];
    s32 found;
};
struct EggItem {
    u8 pad0[0x163];
    u8 got;
    u32 flag;
};

// Rect g_004aad14_Rect;
// 0041f970: easter eggs: takes today's date (a fixed date on the holiday set at 00485230), and for
// every list entry whose date check (00412670) holds, marks the item and tries to record it in the
// ini; on October 31 every item 1800h..198Eh gets flag 400h and the view is redrawn.
static void Egg_Check(P<EggHolder> self) {
    StackBuf name(0x104);
    u8 changed = 0;
    G<u32>(0x0048523c) = 1;
    P<TmRec> tm = rt_call(0x004674e0, (u32)self + 4);
    switch (G<s32>(0x00485230)) {
    case 1:
        tm->mday = 1;
        tm->mon = 3;
        break;
    case 2:
        tm->mday = 0xb;
        tm->mon = 5;
        break;
    case 3:
        tm->mday = 0x1f;
        tm->mon = 9;
        break;
    case 4:
        tm->mday = 2;
        tm->mon = 0xb;
        break;
    case 5:
        tm->mday = 0x19;
        tm->mon = 0xb;
    }
    for (P<EggNode> n = self->head; n != 0; n = n->next) {
        if ((u8)rt_call(0x00412670, tm, n, (u32)n + 0x14) != 0) {
            call_this(0x00447290, 0x004855e8u, n->a, n->b);
            u32 id = n->b;
            P<EggItem> item = call_this(0x00446ea0, 0x004855e8u, id);
            if (item != 0 && item->got != 1) {
                self->found += 1;
                rt_call(0x00466d60, name.a, 0x0047e64cu, self->found);
                if ((u8)call_this(0x00452db0, G<u32>(0x004a9eec), 0x0047e640u, name.a, id) == 1) item->got = 1;
            }
        }
    }
    if (tm->mday == 0x1f && tm->mon == 9) {
        s32 i = 0x1800;
        do {
            P<EggItem> item = call_this(0x00446ea0, 0x004855e8u, i);
            if (item != 0) {
                item->flag = 0x400;
                changed = 1;
            }
            i++;
        } while (i < 0x198f);
    }
    if (changed == 1) call_this(0x00455840, 0x004aad08u, G<Rect>(0x004aad14));
}
DECOMP_THISCALL(0x0041f970, Egg_Check);

// ---- 0041fb20: new of a class built from two members ----

// The 34h-byte entry of an INI list: two members built by 00412620 (+0, +14h).
static P<u8> IniEntry_Construct(P<u8> self) {
    member_ctor(0x00412620, self);
    member_ctor(0x00412620, self + 0x14);
    return self;
}

// 0041fb20: makes an entry from a LOCO.INI line: cleared, six numbers read from the line
// (format 0047E650) into +0Ch, +10h, +20h, +24h, +28h, +2Ch, the second and fourth made
// 0-based, then put at the head of the list at +8. Returns the entry (0 without memory).
static P<u32> IniList_AddLine(P<u8> self, u32 line) {
    P<u32> e = new_object(0x34, IniEntry_Construct);
    if (e != 0) {
        mem_set(e, 0, 0x34);
        rt_call(0x00467490, line, 0x0047e650u, e + 3, e + 4, e + 8, e + 9, e + 10, e + 11);
        u32 first = e[4];
        u32 second = e[9];
        e[4] = first - 1;
        e[9] = second - 1;
        e[12] = *P<u32>(self + 8);
        *P<u32>(self + 8) = e;
    }
    return e;
}
DECOMP_THISCALL(0x0041fb20, IniList_AddLine);

struct RandEntry {  // an entry of the INI list made by 0041fbe0 (48h bytes)
    s32 f0[3];
    s32 a;  // +0Ch
    s32 top;  // +10h
    s32 pad_14[3];
    s32 c;  // +20h
    s32 bottom;  // +24h
    s32 d;  // +28h
    s32 e;  // +2Ch
    s32 range;  // +30h
    s32 value;  // +34h
    s32 f;  // +38h
    s32 g;  // +3Ch
    s32 h;  // +40h
    u32 next;  // +44h
};

// 0041fbe0: makes an entry of the other INI list (48h bytes, same two members) from a line:
// cleared, fourteen numbers read from the line (format 0047E668), the fields at +10h and +24h
// made 0-based, +34h set to the list's base (+4) plus a random number from 0 to the value at
// +30h (either sign), then put at the head of the list at +0Ch. Returns the entry.
static P<RandEntry> IniList_AddRandomLine(P<u8> self, u32 line) {
    P<RandEntry> e = new_object(0x48, IniEntry_Construct);
    if (e != 0) {
        mem_set(e, 0, 0x48);
        rt_call(0x00467490, line, 0x0047e668u, P<s32>(&e->a), P<s32>(&e->top), P<s32>(&e->c), P<s32>(&e->bottom), P<s32>(&e->f0[2]), P<s32>(&e->f0[1]), P<s32>(&e->pad_14[2]), P<s32>(&e->pad_14[1]),
                P<s32>(&e->d), P<s32>(&e->e), P<s32>(&e->range), P<s32>(&e->f), P<s32>(&e->g), P<s32>(&e->h));
        e->top = e->top - 1;
        s32 pick = e->range;
        e->bottom = e->bottom - 1;
        if (pick >= 0) {
            s32 n = pick + 1;
            pick = n;
            if (n != 0) pick = (s32)rt_call(0x00466150) % (e->range + 1);
        } else {
            if (1 - pick != 0) {
                pick = (s32)rt_call(0x00466150) % (1 - e->range) + e->range;
            }
        }
        e->value = *P<s32>(self + 4) + pick;
        e->next = *P<u32>(self + 0xc);
        *P<u32>(self + 0xc) = e;
    }
    return e;
}
DECOMP_THISCALL(0x0041fbe0, IniList_AddRandomLine);

static inline bool GameStateIs_fd(s32 state) { return G<s32>(0x004851f4) == state; }

// 0041fd00: periodic tick (tick count at +4): every 10th tick (while the game state is 3) runs 0041ff20, posts
// messages 403h/408h for every entry of list 004a9994 and 402h for random entries; every 20th posts 404h for
// the entries of lists 00485494 and 004854ac; every 60th posts 406h; then clears 00485298.
// The imports (PostMessageA 00477340, Sleep 004770C4) called directly: C2 keeps them in EDI/EBP and loads them
// after the `rem == 0` test. Loop 1's count read through its address (not the global symbol): the count is
// then no register candidate in the loop, and PostMessageA outweighs loop 1's i for EDI as in the original.
static void Tick_PostMessages(P<u8> self) {
    s32 rem;
    s32 tick = *P<s32>(self + 4);
    rem = tick % 10;
    if (rem == 0 && GameStateIs_fd(3)) call_this(0x0041ff20, self);
    if (rem == 0) {
        for (u32 i = 0; i < *P<u32>(0x004a99a0); i++) {
            if (!GameStateIs_fd(3)) break;
            u32 id = call_virtual(&G<u32>(0x004a9994), 0x20, i);
            call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x403u, id, 0u);
            call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x408u, id, 0u);
            call_import(0x004770c4, 0x19u);
        }
    }
    if (rem == 0 && GameStateIs_fd(3)) {
        u32 count = G<u32>(0x004a99a0);
        u32 n = count / 0xc;
        if (n < 2) n = 2;
        if (count > 0u) {
            s32 k = n + 1;
            do {
                u32 r = (u32)rt_call(0x00466150) % count;
                u32 id = call_virtual(&G<u32>(0x004a9994), 0x20, r);
                if (id != 0) call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x402u, id, 0u);
                k--;
            } while (k != 0);
            call_import(0x004770c4, 0x19u);
        }
    }
    s32 rem20 = tick % 0x14;
    if (rem20 == 0) {
        u32 i;
        for (i = 0; i < G<u32>(0x004854a0); i++) {
            if (!GameStateIs_fd(3)) break;
            u32 id = call_virtual(&G<u32>(0x00485494), 0x20, i);
            call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x404u, id, 0u);
            call_import(0x004770c4, 1u);
        }
    }
    if (rem20 == 0) {
        u32 i;
        for (i = 0; i < G<u32>(0x004854b8); i++) {
            if (!GameStateIs_fd(3)) break;
            u32 id = call_virtual(&G<u32>(0x004854ac), 0x20, i);
            call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x404u, id, 0u);
            call_import(0x004770c4, 1u);
        }
    }
    if (tick % 0x3c == 0 && GameStateIs_fd(3)) {
        call_import(0x00477340, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x406u, (u32)tick, 0u);
        call_import(0x004770c4, 1u);
    }
    G<u8>(0x00485298) = 0;
}
DECOMP_THISCALL(0x0041fd00, Tick_PostMessages);

struct Reminder {
    u8 pad0[0x28];
    u32 sound;
    s16 volume;
    u8 pad2e[2];
    s32 interval;
    s32 next_time;
    u8 flag;
    u8 pad39[3];
    u32 x3c;
    u32 x40;
    P<Reminder> next;
};
#ifdef __clang__
typedef P<Reminder> ReminderRef;
#else
typedef Reminder* ReminderRef;  // a plain pointer for Visual C++ 5.0 (the walk keeps it in a register)
#endif
struct Reminders {
    u8 pad0[4];
    s32 clock;
    u8 pad8[4];
    P<Reminder> head;
};
// Depends on the names before it: 13 of 30 tested counts in front fail (the first at 48 more).
// 0041ff20: fires the first reminder that is due: 00412790 tests it against the time from the
// clock (004674e0), and its next time must have passed; it plays its sound (00423ab0 on 004FD220)
// and sets its next time to the clock plus its interval (random below it when positive, random
// between it and 1 when not). Returns 1 when one fired.
static u8 Reminders_FireDue(P<Reminders> self) {
    Reminders* s = self.n();
    u8 fired = 0;
    s32* clk = &s->clock;
    u32 tm = rt_call(0x004674e0, clk);
    ReminderRef r = s->head.n();
    while (r != 0) {
        if ((u8)rt_call(0x00412790, tm, (u32)r, (u32)r + 0x14) != 0 && r->next_time < *clk) {
            call_this(0x00423ab0, 0x004fd220u, r->sound, (s16)r->volume, (s8)r->flag, r->x3c, r->x40, 1u);
            s32 delay = r->interval;
            if (delay >= 1) {
                if (delay == 0) delay = 1;
                else delay = (s32)rt_call(0x00466150) % r->interval + 1;
            } else if (2 - delay != 0) {
                delay = (s32)rt_call(0x00466150) % (2 - r->interval) + r->interval;
            }
            fired = 1;
            r->next_time = *clk + delay;
            break;
        }
        r = r->next.n();
    }
    return fired;
}
DECOMP_THISCALL(0x0041ff20, Reminders_FireDue);

struct Pos16 {
    s16 x, y;
};
struct Span16 {  // 00458310's result (the same 4 bytes as a Pos16)
    u16 a, b;
};

struct PieceDef {
    u32 x0;
    s32 id;
    u8 pad8[0x568 - 8];
    s32 link;
    s16 linkTurn;
    u16 pad56e;
    s32 linkFree;
    s16 linkDx;
    u16 pad576;
    s16 linkDy;
    u16 pad57a;
    s32 sound;
    s16 soundArg;
    u16 pad582;
    s32 anchor;
    s32 soundX;
    s32 soundY;
};

struct PlacedPiece {
    u32 vtable;
    u32 x4;
    Rect area;
    u8 pad18[0x40 - 0x18];
    P<PieceDef> def;
};

static inline bool ModeIs3() { return G<u32>(0x004851f4) == 3; }

// 00420000: with the redraw flag 004FD3DC held at 1, walks the placed pieces (list 004A9994, count
// 004A99A0) while the mode is 3; a piece the grid accepts (00456d90) gets its linked piece (+568h:
// turned in place when it is the piece's own id, else built by 004550c0 at its position, the walk
// starting over) and its sound piece (+57Ch: kind 0Eh plays 00423ab0 at an anchor, else builds it).
static void Pieces_BuildLinked() {
    u8 saved = G<u8>(0x004fd3dc);
    G<u8>(0x004fd3dc) = 1;
    Pos16 pos;
    for (u32 i = 0; i < G<u32>(0x004a99a0); i++) {
        if (!ModeIs3()) break;
        u8 ok = 0;
        P<PlacedPiece> piece = (P<PlacedPiece>)call_virtual(0x004a9994u, 0x20, i);
        if (piece == 0) continue;
        P<PieceDef> def = piece->def;
        Rect area = piece->area;
        if (def->link >= 0 || def->sound > 0) ok = call_this<u8>(0x00456d90, 0x004aad08u, piece);
        if (ok != 1) continue;
        s32 link = def->link;
        if (link >= 0) {
            s16 turn = def->linkTurn;
            if (link == 0 || link == piece->def->id) {
                call_virtual(piece, 0x1c, (s32)turn);
            } else {
                pos = (Pos16&)call_this<Span16>(0x00458310, piece);
                if (def->linkFree == -1) {
                    pos.x += def->linkDx;
                    pos.y += def->linkDy;
                }
                if (link != 0x3010 && link != 0x3011 && link != 0x3012 && link != 0x3013 && link != 0x3014 &&
                    link != 0x3015 && link != 0x3016 && link != 0x3017 && link != 0x3018 && link != 0x3019 &&
                    link != 0x301a && link != 0x301b)
                    piece = (P<PlacedPiece>)call_this(0x004550c0, 0x004aad08u, link, (s16)pos.x, (s16)pos.y, (u8)0, 1u);
                else
                    piece = (P<PlacedPiece>)call_this(0x004550c0, 0x004aad08u, link, (s16)pos.x, (s16)pos.y, (u8)0, 0u);
                if (piece != 0) {
                    call_virtual(piece, 0x1c, (s32)turn);
                    i = 0xffffffff;
                }
            }
        }
        if (def->sound > 0) {
            if (call_fn<u8>(0x00446030, def->sound) == 0xe) {
                s32 x;
                s32 y;
                switch (def->anchor) {
                case 0x53:
                    x = def->soundX + G<s32>(0x004aad24);
                    y = def->soundY + G<s32>(0x004aad28);
                    break;
                case 0x57:
                    x = def->soundX;
                    y = def->soundY;
                    break;
                default:
                    x = def->soundX + area.left;
                    y = def->soundY + area.top;
                    break;
                }
                call_this(0x00423ab0, 0x004fd220u, def->sound, (s16)def->soundArg, 0x57u, x, y, 1u);
            } else {
                pos = (Pos16&)call_this<Span16>(0x00458310, piece);
                call_this(0x004550c0, 0x004aad08u, def->sound, (s16)((s16)def->soundX + pos.x), (s16)((s16)def->soundY + pos.y), (u8)0, 1u);
            }
        }
    }
    G<u8>(0x004fd3dc) = saved;
}
DECOMP_CDECL(0x00420000, Pieces_BuildLinked);

// 004202b0: when the item (arg) is flagged (+18 = 1) and has a pending time (+68) that the clock at +04 has passed,
// calls the item's virtual slot 18h with its value (+64), -1 and 0, and clears the time.
static void Item_CheckTimeout(P<u8> self, P<u8> item) {
    if (item[0x18] == 1 && *P<u32>(item + 0x68) && *P<s32>(self + 4) > *P<s32>(item + 0x68)) {
        call_virtual(item, 0x18, *P<u32>(item + 0x64), 0xffffffff, 0);
        *P<u32>(item + 0x68) = 0;
    }
}
DECOMP_THISCALL(0x004202b0, Item_CheckTimeout);

// The window class with vtable 004779F8 (004202f0): fields from +E8h, the two brushes at +204h
// and +208h.
struct Win4779f8 {
    u32 vtbl;
    u8 pad0[0xe8 - 4];
    u32 fe8, fec, ff0;
    u8 ff4;
    u8 pad1[0xf8 - 0xf5];
    u32 ff8;
    u8 pad2[0x18c - 0xfc];
    u8 f18c;
    u8 pad3[0x204 - 0x18d];
    u32 brushRed, brushHatch;
    u8 pad4[0x210 - 0x20c];
    u32 f210;
    u8 pad4b[0x218 - 0x214];
    u32 f218;
    u32 f21c, f220;
};

// 004202f0: constructor of the window class with vtable 004779F8 (base 00425870): clears its
// fields, registers itself in 00485240 and makes a solid red brush (+204h, color 5252E7) and
// a hatch brush (+208h, style 5, color 0A5C0A).
static P<Win4779f8> Win4779f8_Construct(P<Win4779f8> self, u32 a, u32 b) {
    base_ctor(0x00425870, self, a, b);
    self->vtbl = 0x004779f8;
    self->ff0 = 0;
    G<u32>(0x00485240) = self;
    self->fe8 = 0;
    self->f210 = 0;
    self->ff4 = 0;
    self->fec = 0;
    self->ff8 = 0;
    self->f18c = 0;
    self->brushRed = call_import(0x00477070, 0x5252e7u);
    self->brushHatch = call_import(0x00477040, 5u, 0x0a5c0au);
    self->f21c = 0;
    self->f220 = 0;
    return self;
}
DECOMP_CONSTRUCTOR(0x004202f0, Win4779f8_Construct);

// 004203a0: scalar deleting destructor around 004203c0.
// DECOMP_COMPILER_MADE M_004202f0: VC5 makes this deleting destructor itself (with the class's vtable), as the original's compiler did; this text is for compilers that don't make it themselves
static u32 Obj4203c0_Delete(P<u8> self, u32 flags) {
    call_this(0x004203c0, self);
    if (flags & 1) rt_call(0x00465cd0, self);
    return self;
}
DECOMP_THISCALL(0x004203a0, Obj4203c0_Delete);

// 004203c0: destructor of the window class with vtable 004779F8: deletes the objects at +220h
// and +21Ch, frees both brushes, undoes what 00421ae0 set up when byte +18Ch is set, puts the
// window procedure (+218h) back (GWL_WNDPROC, -4) on the window of the object at +210h and
// deletes that object, closes the window found by 004472b0(5015h) in 004855E8 (00448ee0), then
// the base (00425910).
static void Win4779f8_Destroy(P<Win4779f8> self) {
    *P<u32>(self) = 0x004779f8;
    if (self->f220 != 0) {
        call_virtual(self->f220, 0, 1u);
        self->f220 = 0;
    }
    if (self->f21c != 0) {
        call_virtual(self->f21c, 0, 1u);
        self->f21c = 0;
    }
    if (self->brushRed != 0) {
        call_import(0x00477048, self->brushRed);
        self->brushRed = 0;
    }
    if (self->brushHatch != 0) {
        call_import(0x00477048, self->brushHatch);
        self->brushHatch = 0;
    }
    if (self->f18c != 0) call_this(0x00421ae0, self);
    if (self->f210 != 0) {
        call_import(0x00477314, *P<u32>(self->f210 + 4), 0xfffffffcu, self->f218);
        call_this(0x004544a0, self->f210);
        if (self->f210 != 0) call_virtual(self->f210, 0, 1u);
        self->f210 = 0;
    }
    u32 w = call_this(0x004472b0, 0x004855e8u, 0x5015u);
    if (w != 0) call_this(0x00448ee0, w);
    base_dtor(0x00425910, self);
}
DECOMP_DESTRUCTOR(0x004203c0, Win4779f8_Destroy);

static const u32 GetDesktopWindow = 0x00477364;   // import table slots
static const u32 GetClientRect = 0x00477368;
static const u32 LoadIconA = 0x0047736c;
static const u32 CreateWindowExA = 0x00477328;
static const u32 PostMessageA = 0x00477340;
static const u32 SetWindowLongA = 0x00477314;
static const u32 SetFocus = 0x00477360;

struct MainWin420 {
    u32 vtable;
    u32 instance;       // +04h
    u32 hwnd;           // +08h
    u8 pad0c[0xf8 - 0x0c];
    u32 icon;           // +F8h
    u8 pad0fc[0x15c - 0xfc];
    s32 left, top, right, bottom;  // +15Ch: the edit's rectangle
    u8 pad16c[0x20c - 0x16c];
    u32 edit;           // +20Ch
    u8 pad210[4];
    u32 oldProc;        // +214h
    u8 pad218[4];
    u32 viewA;          // +21Ch
    u32 viewB;          // +220h
};

// 004204d0: creates the main window over the desktop's client area (00425b70, icon 65h), the two
// views (00440f20 id 1F6, 00408aa0 id 1F9) and the 411h child window, which is sent two messages,
// subclassed (SetWindowLong with 00420B20) and focused. False if the window wasn't made.
static bool MainWin420_Create(P<MainWin420> self, u32 parent) {
    StackBuf rc(16);
    u32 desktop = call_import(GetDesktopWindow);
    call_import(GetClientRect, desktop, rc.a);
    self->icon = call_import(LoadIconA, self->instance, 0x65u);
    call_this(0x00421500, self);
    if (!call_this<bool>(0x00425b70, self, 0u, parent, *P<s32>(rc.a), *P<s32>(rc.a + 4),
                         *P<s32>(rc.a + 8) - *P<s32>(rc.a), *P<s32>(rc.a + 12) - *P<s32>(rc.a + 4),
                         0u, self->icon, 0u, 0x83000000u, 0u))
        return false;
    self->viewA = new_object(0x1e4, 0x00440f20, self->instance, 0x1f6u);
    call_this(0x004412f0, self->viewA, self->hwnd);
    self->viewB = new_object(0x260, 0x00408aa0, self->instance, 0x1f9u);
    call_this(0x00408f00, self->viewB, self->hwnd);
    self->edit = call_import(CreateWindowExA, 0x200u, 0x0047e464u, 0x004851d0u, 0x40000000u, self->left, self->top,
                             self->right - self->left, self->bottom - self->top, self->hwnd, 0x411u,
                             self->instance, 0u);
    call_import(PostMessageA, self->edit, 0x30u, G<u32>(0x004855f8), 1u);
    call_import(PostMessageA, self->edit, 0xc5u, 0xbu, 0u);
    self->oldProc = call_import(SetWindowLongA, self->edit, 0xfffffffcu, 0x00420b20u);
    call_import(SetFocus, self->edit);
    return true;
}
DECOMP_THISCALL(0x004204d0, MainWin420_Create);

// 004206b0: starts the text-entry view: clears +0ECh and +0F4h, runs 00421500, 00425f20(1),
// 00422820, 004419C0 for the child at +21Ch and 004259C0; brings the window to the top, hides
// the pointer, focuses the edit control (+20Ch), sets its text (004AA4A8 + 6) and selects all;
// tells 0043D2B0 of 004FD3AC 3 or 0 by a flag of 004FD3A8; then shows the edit control (hidden
// when +0E8h is 0, after view slot 10h) or runs 004208F0(7); finally 004472B0 of 004855E8 with
// 5015h, and 00448D60 of its result when there is one.
static void TextEntry_Start(P<u8> self) {
    *P<u32>(self + 0xec) = 0;
    *P<u8>(self + 0xf4) = 0;
    call_this(0x00421500, self);
    call_this(0x00425f20, self, 1u);
    call_this(0x00422820, self);
    call_this(0x004419c0, *P<u32>(self + 0x21c));
    call_this(0x004259c0, self);
    call_import(0x00477264, *P<u32>(self + 8));
    s32 shown = call_import(0x004772c8, 0u);
    while (shown >= 0) shown = call_import(0x004772c8, 0u);
    call_import(0x00477360, *P<u32>(self + 0x20c));
    call_import(0x00477294, *P<u32>(self + 0x20c), G<u32>(0x004aa4a8) + 6);
    call_import(0x00477260, *P<u32>(self + 0x20c), 0xb1u, 0u, 0xffffffffu);
    if (*P<u8>(G<u32>(0x004fd3a8) + 7) != 0) call_this(0x0043d2b0, G<u32>(0x004fd3ac), 3u);
    else call_this(0x0043d2b0, G<u32>(0x004fd3ac), 0u);
    if (*P<u32>(self + 0xe8) != 0) {
        call_this(0x004208f0, self, 7u);
    } else {
        call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
        call_import(0x0047735c, *P<u32>(self + 0x20c), 0u);
    }
    u32 found = call_this(0x004472b0, 0x004855e8u, 0x5015u);
    if (found != 0) call_this(0x00448d60, found);
}
DECOMP_THISCALL(0x004206b0, TextEntry_Start);

// 004207c0: window procedure hook for the main window object (004A... 00485240, window at +08, old procedure at
// +218): cursor message 0x20 sets the cursor (imports 004772FC, 00477360) and returns 1; key and mouse-button
// messages (0x100, 0x102, 0x201, 0x204, 0x207) post message 0x40A to the window and return 0; the rest goes to the
// old procedure through import 00477298.
static u32 MainWnd_Hook(u32 hwnd, u32 msgFull, u32 wparam, u32 lparam) {
    s32 msg = msgFull & 0xffff;
    switch (msg) {
    case 0x20:
        call_import(0x004772fc, 0);
        call_import(0x00477360, *P<u32>(G<u32>(0x00485240) + 8));
        return 1;
    case 0x100:
    case 0x201:
    case 0x102:
    case 0x204:
    case 0x207:
        call_import(0x00477340, *P<u32>(G<u32>(0x00485240) + 8), 0x40a, 0, 0);
        return 0;
    }
    return call_import(0x00477298, *P<u32>(G<u32>(0x00485240) + 0x218), hwnd, msg, wparam, lparam);
}
DECOMP_STDCALL(0x004207c0, MainWnd_Hook);

// 00420860: shuts the main screen: runs 00425990, clears the byte at +F4, and when there is a hooked window
// object at +210 restores the old window procedure (+218, import 00477314 with -4), runs 004544a0 on it and
// deletes it; then 004208f0(1), 00421ae0 and two imports on the main window (004AA4A0, window at +08).
static void Screen_Close(P<u8> self) {
    call_this(0x00425990, self);
    u32 hook = *P<u32>(self + 0x210);
    self[0xf4] = 0;
    if (hook) {
        call_import(0x00477314, *P<u32>(hook + 4), 0xfffffffc, *P<u32>(self + 0x218));
        call_this(0x004544a0, *P<u32>(self + 0x210));
        u32 obj = *P<u32>(self + 0x210);
        if (obj) call_virtual(obj, 0, 1);
        *P<u32>(self + 0x210) = 0;
    }
    call_this(0x004208f0, self, 1);
    call_this(0x00421ae0, self);
    call_import(0x00477360, *P<u32>(G<u32>(0x004aa4a0) + 8));
    call_import(0x00477308, *P<u32>(G<u32>(0x004aa4a0) + 8), 0, 0);
}
DECOMP_THISCALL(0x00420860, Screen_Close);

struct ScreenModeF {  // the screen's mode (+E8h) and helper objects (+21Ch, +220h)
    u8 pad0[0xe8];
    s32 mode;
    u8 pad1[0x21c - 0xec];
    u32 helper21c, helper220;
};

// 004208f0: switches the screen to a new mode (the value stored at E8h): shows or hides the window at 20Ch, starts or stops the two helper objects at 21Ch and 220h (virtual slots 4 and 8), and runs the mode's extra work (music, hook removal).
static void Screen_SetMode(P<u8> self, s32 mode) {
    StackBuf path(0x504);
    s32 old = *P<s32>(self + 0xe8);
    *P<s32>(self + 0xe8) = mode;
    if (mode == 2) {
        call_import(0x0047735c, *P<u32>(self + 0x20c), 0u);
        call_virtual(*P<u32>(self + 0x21c), 0x08);
        if (old == 4 || old == 5) call_virtual(*P<u32>(self + 0x220), 0x04);
        return;
    }
    if (mode == 5) {
        call_import(0x0047735c, *P<u32>(self + 0x20c), 0u);
        call_virtual(*P<u32>(self + 0x220), 0x08);
        return;
    }
    if (mode == 4) {
        call_import(0x0047735c, *P<u32>(self + 0x20c), 0u);
        call_virtual(*P<u32>(self + 0x220), 0x08);
        return;
    }
    if (mode == 3) {
        call_virtual(*P<u32>(self + 0x21c), 0x04);
        P<ScreenModeF> s(self);
        if (*P<u8>(G<u32>(0x004fd3a8) + 0x18) != 0) {
            s->mode = 5;
            call_virtual(s->helper220, 0x08);
            return;
        }
        s->mode = 4;
        call_virtual(s->helper220, 0x08);
        return;
    }
    if (mode == 6) {
        call_virtual(*P<u32>(self + 0x220), 0x04);
        call_virtual(*P<u32>(self + 0x21c), 0x04);
        if (*P<u8>(G<u32>(0x004fd3a8) + 7) != 0) {
            call_this(0x0043d2b0, G<u32>(0x004fd3ac), 1u);
            call_this(0x004616c0, G<u32>(0x004fd398), 1u);
        } else {
            call_this(0x004616c0, G<u32>(0x004fd398), 1u);
        }
        rt_call(0x00408130, 1u);
        return;
    }
    if (mode == 7) {
        if (*P<u32>(self + 0x210) != 0) {
            call_import(0x00477314, *P<u32>(*P<u32>(self + 0x210) + 4), 0xfffffffcu, *P<u32>(self + 0x218));
            call_this(0x004544a0, *P<u32>(self + 0x210));
            u32 o = *P<u32>(self + 0x210);
            if (o != 0) call_virtual(o, 0x00, 1u);
            *P<u32>(self + 0x210) = 0;
            *P<u32>(self + 0xec) = 99;
        }
        if (old == 0) rt_call(0x0045b7e0);
        if (old == 1 || old == 0) {
            call_import(0x00477370, path.a, 0x0047e6a0u, 0x004a99c8u);
            call_import(0x004773b8, path.a, 0u, 9u);
        }
        call_virtual(*P<u32>(self + 0x220), 0x04);
        call_virtual(*P<u32>(self + 0x21c), 0x04);
        return;
    }
    if (mode != 1) return;
    call_import(0x004773b8, 0u, 0u, 0u);
    call_import(0x0047735c, *P<u32>(self + 0x20c), 0u);
}
DECOMP_THISCALL(0x004208f0, Screen_SetMode);

// 00420b20: window procedure hook (old procedure at +214 of 00485240): cursor message 0x20 loads the cursor
// 7F01 (import 004772E0) and sets it (004772FC), result 1; the Enter and Escape keys (0x0D, 0x1B in message 0x100)
// are forwarded to the main window by import 00477340, result 0; the rest goes to the old procedure.
static u32 MainWnd_KeyHook(u32 hwnd, u32 msgFull, u32 wparam, u32 lparam) {
    s32 msg = msgFull & 0xffff;
    switch (msg) {
    case 0x20:
        call_import(0x004772fc, call_import(0x004772e0, 0, 0x7f01));
        return 1;
    case 0x100:
        if (wparam == 0xd || wparam == 0x1b) {
            call_import(0x00477340, *P<u32>(G<u32>(0x00485240) + 8), 0x100, wparam, lparam);
            return 0;
        }
        break;
    }
    return call_import(0x00477298, *P<u32>(G<u32>(0x00485240) + 0x214), hwnd, msg, wparam, lparam);
}
DECOMP_STDCALL(0x00420b20, MainWnd_KeyHook);

// 0045f090: compiled in another source file

struct KeyDlg {  // a dialog with an OK and a cancel button that answers Enter and Escape
    u32 vt;
    u32 p4;
    u32 hwnd;           // +8
    u8 pad0c[0xe8 - 0xc];
    u32 active;         // +E8h
    u8 padec[0xf4 - 0xec];
    u8 shown;           // +F4h
    u8 padf5[0x13c - 0xf5];
    Rect okRect;        // +13Ch
    Rect cancelRect;    // +14Ch
    u8 pad15c[0x16c - 0x15c];
    s32 offX;           // +16Ch
    s32 offY;           // +170h
    u8 pad174[0x1b8 - 0x174];
    u32 okInfo;         // +1B8h
    u32 okPic;          // +1BCh
    u8 pad1c0[0x1c8 - 0x1c0];
    u32 cancelInfo;     // +1C8h
    u32 cancelPic;      // +1CCh
    u8 pad1d0[0x1f0 - 0x1d0];
    u32 back;           // +1F0h
};
static const u32 CopyRect = 0x00477354;
static const u32 OffsetRect = 0x00477374;
static const u32 DefWindowProcA = 0x00477358;
static const u32 Sleep = 0x004770c4;

// 00420bb0: key handler: without +E8h posts 40Ah to the main window; Enter and Escape
// press the OK or cancel button when shown (background under the button from +1F0h,
// then its pressed picture), redraw, wait 150 ms and close (OK: 00422660; cancel:
// method 10h, then state 10); other keys go to DefWindowProcA.
static u32 KeyDlg_Key(P<KeyDlg> self, u32 hwnd, u32 msg, u32 wp, u32 lp) {
    if (self->active == 0) {
        call_import(PostMessageA, *P<u32>(G<u32>(0x00485240) + 8), 0x40au, 0u, 0u);
        return 0;
    }
    switch (wp) {
    case 0xd:
        if (self->shown != 0) {
            u32 pic = self->okPic;
            u32 info = self->okInfo;
            P<Rect> r(&self->okRect);
            StackBuf rects(16);  // the button's place on the background
            if (self->back != 0) {
                call_import(CopyRect, rects.a, r.a);
                call_import(OffsetRect, rects.a, self->offX, self->offY);
                call_this(0x0042b050, self->back, *P<Rect>(r.a), G<u32>(0x004fd3c4), *P<Rect>(rects.a), 0u);
            }
            {
            StackBuf area(16);  // the picture's area, in a block opened after info was read
            P<Rect> s(area.a);
            s->right = *P<u16>(info + 0x14);
            s->left = 0;
            s->top = 0;
            s->bottom = *P<u16>(info + 0x16);
            if (pic != 0) call_this(0x0042b050, pic, *P<Rect>(r.a), G<u32>(0x004fd3c4), *P<Rect>(area.a), 0u);
#ifndef __clang__
            // STAND-IN (not the original's form, which is unknown; see 0040f890). Never runs. Keeps the
            // picture area's four stores in the frame: VC5 keeps them only when its address reaches a call.
            if (0) call_import(OffsetRect, area.a, 0u, 0u);
#endif
            }
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
            call_import(Sleep, 0x96u);
            call_this(0x00422660, self);
        }
        break;
    case 0x1b:
        if (self->shown != 0) {
            u32 pic = self->cancelPic;
            u32 info = self->cancelInfo;
            P<Rect> r(&self->cancelRect);
            StackBuf rects(16);  // the button's place on the background
            if (self->back != 0) {
                call_import(CopyRect, rects.a, r.a);
                call_import(OffsetRect, rects.a, self->offX, self->offY);
                call_this(0x0042b050, self->back, *P<Rect>(r.a), G<u32>(0x004fd3c4), *P<Rect>(rects.a), 0u);
            }
            {
            StackBuf area(16);  // the picture's area, in a block opened after info was read
            P<Rect> s(area.a);
            s->right = *P<u16>(info + 0x14);
            s->left = 0;
            s->top = 0;
            s->bottom = *P<u16>(info + 0x16);
            if (pic != 0) call_this(0x0042b050, pic, *P<Rect>(r.a), G<u32>(0x004fd3c4), *P<Rect>(area.a), 0u);
#ifndef __clang__
            // STAND-IN (not the original's form, which is unknown; see 0040f890). Never runs. Keeps the
            // picture area's four stores in the frame: VC5 keeps them only when its address reaches a call.
            if (0) call_import(OffsetRect, area.a, 0u, 0u);
#endif
            }
            call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
            call_import(Sleep, 0x96u);
            call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
            rt_call(0x00408130, 0xau);
            return 0;
        }
        break;
    default:
        return call_import(DefWindowProcA, hwnd, msg, wp, lp);
    }
    return 0;
}
DECOMP_THISCALL(0x00420bb0, KeyDlg_Key);


// 00420e90: calls import 00477308 on the window at +08, then import 00477358 with the four arguments.
static u32 Window_Forward(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    call_import(0x00477308, *P<u32>(self + 8), 0, 0);
    return call_import(0x00477358, a, b, c, d);
}
DECOMP_THISCALL(0x00420e90, Window_Forward);

// 00420ec0: the title screen's window procedure. WM_SYSCOMMAND SC_SCREENSAVE switches to mode 7
// (004208f0) unless already in a mode, then calls 00463670; WM_CTLCOLORSTATIC for the control at
// +20Ch sets text color 8Ch and transparent mode and returns the brush at +204h; message 40Ah
// switches to mode 7; message 3B9h plays the next intro video: state +ECh 0 plays
// "<dir 004A99C8>video\IgSpin.avi", state 1 the video named in the registry (00452d80), each
// in a player window (00454250, 524h bytes) subclassed with 004207C0; a video that fails to
// open moves on to the next, and after the last the screen switches to mode 7.
struct IntroVideo {
    u32 vtable;
    u32 hwnd;
};
struct IntroScreen {
    u32 vtable;
    u32 f4;
    u32 hwnd;
    u8 pad_c[0xe8 - 0xc];
    u32 mode;
    u32 intro_state;
    u8 pad_f0[0x204 - 0xf0];
    u32 brush;
    u32 f208;
    u32 label;
    u32 video;
    u32 f214;
    u32 old_proc;
};
static u32 IntroScreen_WndProc(P<IntroScreen> self, u32 hwnd, u32 msg, u32 wParam, u32 lParam) {
    switch (msg) {
    case 0x112:
        if ((wParam & 0xfff0) == 0xf140) {
            if (self->mode == 0) call_this(0x004208f0, self, 7u);
            rt_call(0x00463670);
        }
        break;
    case 0x133:
        if (lParam == self->label) {
            call_import(0x00477060, wParam, 0x8cu);
            call_import(0x00477064, wParam, 1u);
            return self->brush;
        }
        break;
    case 0x3b9: {
        StackBuf path(0x504);
        switch (self->intro_state) {
        case 0:
            self->intro_state = 1;
            if (self->video != 0) {
                call_import(0x00477314, P<IntroVideo>(self->video)->hwnd, 0xfffffffcu, self->old_proc);
                call_this(0x004544a0, self->video);
                if (self->video != 0) call_virtual(self->video, 0x00, 1u);
                self->video = 0;
            }
            call_import(0x00477370, path.a, 0x0047e708u, 0x004a99c8u);
            self->video = new_object(0x524, 0x00454250, self->f4, self->hwnd, path.a);
            if (P<IntroVideo>(self->video)->hwnd != 0) {
                self->old_proc = call_import(0x00477314, P<IntroVideo>(self->video)->hwnd, 0xfffffffcu, 0x004207c0u);
                // STAND-IN: the empty tests below give each window handle a second use (it then stays the
                // allocator's value in EAX, as in the original); the original's form is unknown.
                u32 h1 = P<IntroVideo>(self->video)->hwnd; if (h1 == 0) { }
                call_import(0x0047735c, h1, 5u);
                u32 h2 = P<IntroVideo>(self->video)->hwnd; if (h2 == 0) { }
                call_import(0x00477360, h2);
                u32 h3 = P<IntroVideo>(self->video)->hwnd; if (h3 == 0) { }
                call_import(0x00477304, h3, 1u);
                break;
            }
        case 1:
            u32 v; v = self->video;
            self->intro_state++;
            if (v != 0) {
                u32 h0 = P<IntroVideo>(v)->hwnd; if (h0 == 0) { }  // STAND-IN: as h1 in case 0
                call_import(0x00477314, h0, 0xfffffffcu, self->old_proc);
                call_this(0x004544a0, self->video);
                if (self->video != 0) call_virtual(self->video, 0x00, 1u);
                self->video = 0;
            }
            call_this(0x00452d80, G<u32>(0x004a9eec), 0x0047e6b4u, 0x0047e6bcu, 0x0047e6c0u, path.a, 0x504u);
            self->video = new_object(0x524, 0x00454250, self->f4, self->hwnd, path.a);
            if (P<IntroVideo>(self->video)->hwnd != 0) {
                self->old_proc = call_import(0x00477314, P<IntroVideo>(self->video)->hwnd, 0xfffffffcu, 0x004207c0u);
                u32 h1 = P<IntroVideo>(self->video)->hwnd; if (h1 == 0) { }
                call_import(0x0047735c, h1, 5u);
                u32 h2 = P<IntroVideo>(self->video)->hwnd; if (h2 == 0) { }
                call_import(0x00477360, h2);
                u32 h3 = P<IntroVideo>(self->video)->hwnd; if (h3 == 0) { }
                call_import(0x00477304, h3, 1u);
                break;
            }
        default:
            if (self->mode != 7) call_this(0x004208f0, self, 7u);
        }
        call_import(0x00477360, self->hwnd);
        break;
    }
    case 0x40a:
        call_this(0x004208f0, self, 7u);
        break;
    }
    return call_import(0x00477358, hwnd, msg, wParam, lParam);
}
DECOMP_THISCALL(0x00420ec0, IntroScreen_WndProc);
// DECOMP_FUNCS 8: functions the original compiled before this one (STAND-IN)
// DECOMP_SYMBOLS 40: names the original declared before this one (STAND-IN)
struct LayPic {
    u8 pad00[0x14];
    u16 w;  // 14
    u16 h;  // 16
};
struct ScreenSize {  // 004851D8: the screen size (width, then the height 3Ch later)
    u32 w;  // 0
    u8 pad04[0x38];
    u32 h;  // 3C
};
struct LayPart {
    P<LayPic> pic;
    u8 pad04[0xc];
};
struct ScreenLayout {
    u8 pad000[0xfc];
    Rect r_fc, r_10c, r_11c, r_12c, r_13c, r_14c, r_15c;  // FC: button rectangles; 15C an area
    u32 offx, offy;  // 16C: where the background sits (half the spare room)
    u32 right, bottom;  // 174
    Rect r_17c;  // 17C: an area
    u8 shown;  // 18C: laid out
    u8 pad18d[3];
    LayPart part[6];  // 190: the buttons' pictures
};
// 00421200: lays out the screen's controls after the base layout (00425d30): centers the background
// (+1F0h) against the 4851D8 x 485214 size, stores the offset at +16Ch/+170h and the window rectangle,
// then sets six button rectangles (each as wide and tall as its picture) and two larger areas, all
// shifted by minus that offset.
// DECOMP_SYMBOLS 4: STAND-IN, register choices of 00421200 in this file
// DECOMP_SYMBOLS 21: STAND-IN, register choices of 00421200 in this file
static void Screen_LayoutControls(P<u8> self) {
    P<ScreenLayout> s(self);
    u32 rc;
    P<LayPic> pic;
    // DECOMP_SYMBOLS 150: names the original declared before the screen size global (140 and up match here)
    // DECOMP_EXTERN struct ScreenSize 0x004851d8: declared here so `G.w + offx` loads G first (ORDER sort key)
    call_this(0x00425d30, self);
    if (s->shown != 0) {
        *P<u32>(self + 0x16c) = (*P<u32>(*P<u32>(self + 0x1f0) + 8) - G<struct ScreenSize>(0x004851d8).w) >> 1;
        *P<u32>(self + 0x170) = (*P<u32>(*P<u32>(self + 0x1f0) + 0xc) - G<struct ScreenSize>(0x004851d8).h) >> 1;
        *P<u32>(self + 0x174) = G<struct ScreenSize>(0x004851d8).w + *P<u32>(self + 0x16c);
        *P<u32>(self + 0x178) = G<struct ScreenSize>(0x004851d8).h + *P<u32>(self + 0x170);
        rc = self + 0x13c;
        call_import(0x00477384, rc, 0x387u, 0x2a5u, 0u, 0u);
        pic = s->part[2].pic;
        s->r_13c.right = pic->w + *P<s32>(rc);
        s->r_13c.bottom = s->r_13c.top + pic->h;
        call_import(0x00477374, rc, 0u - s->offx, 0u - s->offy);
        rc = self + 0x14c;
        call_import(0x00477384, rc, 0x18bu, 0x2a5u, 0u, 0u);
        pic = s->part[3].pic;
        s->r_14c.right = pic->w + *P<s32>(rc);
        s->r_14c.bottom = s->r_14c.top + pic->h;
        call_import(0x00477374, rc, 0u - s->offx, 0u - s->offy);
        rc = self + 0xfc;
        call_import(0x00477384, rc, 0x212u, 0x1eau, 0u, 0u);
        pic = s->part[0].pic;
        s->r_fc.right = pic->w + *P<s32>(rc);
        s->r_fc.bottom = s->r_fc.top + pic->h;
        call_import(0x00477374, rc, 0u - s->offx, 0u - s->offy);
        rc = self + 0x10c;
        call_import(0x00477384, rc, 0x2c9u, 0x1eau, 0u, 0u);
        pic = s->part[1].pic;
        s->r_10c.right = pic->w + *P<s32>(rc);
        s->r_10c.bottom = s->r_10c.top + pic->h;
        call_import(0x00477374, rc, 0u - s->offx, 0u - s->offy);
        rc = self + 0x11c;
        call_import(0x00477384, rc, 0x387u, 0x1bdu, 0u, 0u);
        pic = s->part[4].pic;
        s->r_11c.right = pic->w + *P<s32>(rc);
        s->r_11c.bottom = s->r_11c.top + pic->h;
        call_import(0x00477374, rc, 0u - s->offx, 0u - s->offy);
        rc = self + 0x12c;
        call_import(0x00477384, rc, 0x387u, 0x231u, 0u, 0u);
        pic = s->part[5].pic;
        s->r_12c.right = pic->w + *P<s32>(rc);
        s->r_12c.bottom = s->r_12c.top + pic->h;
        call_import(0x00477374, rc, 0u - s->offx, 0u - s->offy);
        call_import(0x00477384, self + 0x17c, 300u, 0xacu, 0x3d4u, 0x354u);
        call_import(0x00477374, self + 0x17c, 0u - s->offx, 0u - s->offy);
        call_import(0x00477384, self + 0x15c, 0x232u, 0x2ccu, 0x34du, 0x2edu);
        call_import(0x00477374, self + 0x15c, 0u - s->offx, 0u - s->offy);
    }
}
DECOMP_THISCALL(0x00421200, Screen_LayoutControls);

struct Pic { P<u32> pic; u32 handle; };  // a picture of the resource table and its first image
struct Pics421 {
    u8 pad0[0x18c];
    u8 loaded;          // +18Ch
    u8 pad18d[3];
    Pic p190, p198, p1a0, p1a8, p1b0, p1b8, p1c0, p1c8, p1d0, p1d8, p1e0, p1e8;
};

#define LOAD_PIC(field, id) \
    self->field.pic = (P<u32>)call_this(0x00446ea0, 0x004855e8u, id); \
    self->field.handle = call_virtual(self->field.pic, 4, 0u, 0u);

// 00421500: the first time, loads the twelve pictures 403h..40Fh of the resource table
// (00446ea0), takes the first image of each (virtual 4) and sets up the rest (004216f0).
static void Pics421_Load(P<Pics421> self) {
    if (self->loaded == 0) {
        LOAD_PIC(p1b0, 0x403u)
        LOAD_PIC(p1b8, 0x404u)
        LOAD_PIC(p1c0, 0x405u)
        LOAD_PIC(p1c8, 0x406u)
        LOAD_PIC(p190, 0x407u)
        LOAD_PIC(p198, 0x408u)
        LOAD_PIC(p1a0, 0x409u)
        LOAD_PIC(p1a8, 0x40au)
        LOAD_PIC(p1d0, 0x40bu)
        LOAD_PIC(p1d8, 0x40cu)
        LOAD_PIC(p1e0, 0x40eu)
        LOAD_PIC(p1e8, 0x40fu)
        call_this(0x004216f0, self);
        self->loaded = 1;
    }
}
DECOMP_THISCALL(0x00421500, Pics421_Load);

struct MapPictureOwner {
    u8 pad0[0x1f0];
    u32 picture;    // +1F0h
};

// 004216f0: builds the 500h x 400h map picture at +1F0h (a 20h-byte picture 0042a110, sized by
// 0042a850) and draws the five resources 413h, 444h, 445h, 446h and 443h (from 004855E8, 00446ea0;
// opened and closed through their slots 4 and 8) into it at their places with 0042b960.
static void MapPicture_Build(P<MapPictureOwner> self) {
    StackBuf size(16);
    StackBuf place(16);
    self->picture = new_object(0x20, 0x0042a110);
    call_this(0x0042a850, self->picture, 0x500u, 0x400u, 1u, 0u, 0u);
    u32 res;
    u32 img;
    res = call_this(0x00446ea0, 0x004855e8u, 0x413u);
    img = call_virtual(res, 4, 0u, 0u);
    call_import(0x00477384, size.a, 0u, 0u, *P<u32>(img + 8), *P<u32>(img + 0xc));
    call_import(0x00477354, place.a, size.a);
    call_import(0x00477374, place.a, 0x0u, 0x0u);
    call_this(0x0042b960, img, *P<Rect>(place.a), self->picture, *P<Rect>(size.a), 0u);
    call_virtual(res, 8);
    res = call_this(0x00446ea0, 0x004855e8u, 0x444u);
    img = call_virtual(res, 4, 0u, 0u);
    call_import(0x00477384, size.a, 0u, 0u, *P<u32>(img + 8), *P<u32>(img + 0xc));
    call_import(0x00477354, place.a, size.a);
    call_import(0x00477374, place.a, 0xf4u, 0x1d6u);
    call_this(0x0042b960, img, *P<Rect>(place.a), self->picture, *P<Rect>(size.a), 0u);
    call_virtual(res, 8);
    res = call_this(0x00446ea0, 0x004855e8u, 0x445u);
    img = call_virtual(res, 4, 0u, 0u);
    call_import(0x00477384, size.a, 0u, 0u, *P<u32>(img + 8), *P<u32>(img + 0xc));
    call_import(0x00477354, place.a, size.a);
    call_import(0x00477374, place.a, 0x204u, 0xf9u);
    call_this(0x0042b960, img, *P<Rect>(place.a), self->picture, *P<Rect>(size.a), 0u);
    call_virtual(res, 8);
    res = call_this(0x00446ea0, 0x004855e8u, 0x446u);
    img = call_virtual(res, 4, 0u, 0u);
    call_import(0x00477384, size.a, 0u, 0u, *P<u32>(img + 8), *P<u32>(img + 0xc));
    call_import(0x00477354, place.a, size.a);
    call_import(0x00477374, place.a, 0x11au, 0xf0u);
    call_this(0x0042b960, img, *P<Rect>(place.a), self->picture, *P<Rect>(size.a), 0u);
    call_virtual(res, 8);
    res = call_this(0x00446ea0, 0x004855e8u, 0x443u);
    img = call_virtual(res, 4, 0u, 0u);
    call_import(0x00477384, size.a, 0u, 0u, *P<u32>(img + 8), *P<u32>(img + 0xc));
    call_import(0x00477354, place.a, size.a);
    call_import(0x00477374, place.a, 0x20bu, 0x2a8u);
    call_this(0x0042b960, img, *P<Rect>(place.a), self->picture, *P<Rect>(size.a), 0u);
    call_virtual(res, 8);
}
DECOMP_THISCALL(0x004216f0, MapPicture_Build);

// 00421ae0: when the flag at +18C is set, releases (virtual slot 8) and clears the twelve objects at +1B0, +1B8,
// +1C0, +1C8, +190, +198, +1A0, +1A8, +1D0, +1D8, +1E0, +1E8, deletes the one at +1F0 (virtual slot 0 with 1) and
// clears the flag.
static void Screen_ReleaseAll(P<u8> self) {
    if (self[0x18c]) {
        u32 cur = *P<u32>(self + 0x1b0);
        call_virtual(cur, 8);
        cur = *P<u32>(self + 0x1b8);
        *P<u32>(self + 0x1b0) = 0;
        call_virtual(cur, 8);
        cur = *P<u32>(self + 0x1c0);
        *P<u32>(self + 0x1b8) = 0;
        call_virtual(cur, 8);
        cur = *P<u32>(self + 0x1c8);
        *P<u32>(self + 0x1c0) = 0;
        call_virtual(cur, 8);
        cur = *P<u32>(self + 0x190);
        *P<u32>(self + 0x1c8) = 0;
        call_virtual(cur, 8);
        cur = *P<u32>(self + 0x198);
        *P<u32>(self + 0x190) = 0;
        call_virtual(cur, 8);
        cur = *P<u32>(self + 0x1a0);
        *P<u32>(self + 0x198) = 0;
        call_virtual(cur, 8);
        cur = *P<u32>(self + 0x1a8);
        *P<u32>(self + 0x1a0) = 0;
        call_virtual(cur, 8);
        cur = *P<u32>(self + 0x1d0);
        *P<u32>(self + 0x1a8) = 0;
        call_virtual(cur, 8);
        cur = *P<u32>(self + 0x1d8);
        *P<u32>(self + 0x1d0) = 0;
        call_virtual(cur, 8);
        cur = *P<u32>(self + 0x1e0);
        *P<u32>(self + 0x1d8) = 0;
        call_virtual(cur, 8);
        cur = *P<u32>(self + 0x1e8);
        *P<u32>(self + 0x1e0) = 0;
        call_virtual(cur, 8);
        cur = *P<u32>(self + 0x1f0);
        *P<u32>(self + 0x1e8) = 0;
        if (cur) call_virtual(cur, 0, 1);
        *P<u32>(self + 0x1f0) = 0;
        self[0x18c] = 0;
    }
}
DECOMP_THISCALL(0x00421ae0, Screen_ReleaseAll);
#pragma pack(1)
struct PicPairWnd {
    u32 vtable;
    u32 x04;
    u32 hwnd;            // +8
    u8 x0c[0x54];
    s32 x;               // +60
    s32 y;               // +64
    u8 x68[0x80];
    s32 state;           // +E8
    u8 xec[8];
    u8 drawn;            // +F4
    u8 xf5[0x47];
    Rect first_box;      // +13C
    Rect second_box;     // +14C
    u8 x15c[0x10];
    Rect view;           // +16C
    u8 x17c[0x34];
    u32 first_pic;       // +1B0
    u32 first_obj;       // +1B4
    u8 x1b8[8];
    u32 second_pic;      // +1C0
    u32 second_obj;      // +1C4
    u8 x1c8[0x28];
    u32 board;           // +1F0
};
#pragma pack()

// Forms that do not give the original's code: `Rect sz = { 0, 0, pic->width, pic->height }; *P<Rect>(rr.a + 0x10) = sz;`
// for block 1 gives the original's loads first and the l,t,r,b store order, but takes a second
// zero register for top (worse with both blocks this way). An inline Rect_Set helper is further off;
// a real `Rect two[2]` with direct stores is close.
// 00421be0: a constructed temporary copied into the size rect (`*P<SizeBox>(rr.a + 0x10) =
// SizeBox(0, 0, w, h)`, or (w, h) with the zeros set in the constructor, chained or from a parameter) gives
// block 1 the original's loads-first order but a second zero register for top. A `Set(w, h)` member
// or `u32 w, h` locals give the loads first too, but swap EBX/EBP in the whole function.
// Raw pointers: the size rect as `Rect* sz = P<Rect>(rr.a + 0x10).n()` and the picture as a raw
// `PicHdr*` (width +14h, height +16h): the loads still interleave with the stores.
// 00421be0: redraws the window; in state 7 it first moves it (virtual 0Ch), restores the
// backdrop (0042b050), lays out (00422010) and draws both pictures into their boxes (onto the
// board offset by the view, and into their own objects), then marks it drawn (+F4h).
// Takes one stack argument, unused.
static void PicPairWnd_Draw(P<PicPairWnd> self, u32 /*unused*/) {
if (self->state != 0 && self->state != 7) { call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u); return; }
if (self->state != 7) { call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u); return; }
StackBuf rr(16);
u32 obj;
u32 pic;
P<Rect> box;
call_virtual(self, 0x0c, self->x, self->y, 1u, 0u);
Rect a;
a.left = 0;
a.top = 0;
a.right = G<s32>(0x004851d8);
a.bottom = G<s32>(0x00485214);
call_this(0x0042b050, self->board, a, G<u32>(0x004fd3c4), *P<Rect>(&self->view), 1u);
call_this(0x00422010, self);
obj = self->first_obj;
pic = self->first_pic;
box = P<Rect>(&self->first_box);
if (self->board != 0) {
    call_import(0x00477354, rr.a, box);
    call_import(0x00477374, rr.a, self->view.left, self->view.top);
    call_this(0x0042b050, self->board, *P<Rect>(box), G<u32>(0x004fd3c4), *P<Rect>(rr.a), 0u);
}
{
    StackBuf area(16);  // the picture's area, in a block opened after pic was read
    P<Rect> pa(area.a);
    pa->left = 0;
    pa->top = 0;
    pa->right = *P<u16>(pic + 0x14);
    pa->bottom = *P<u16>(pic + 0x16);
    if (obj != 0) call_this(0x0042b050, obj, *P<Rect>(box), G<u32>(0x004fd3c4), *P<Rect>(area.a), 0u);
#ifndef __clang__
    // STAND-IN (not the original's form, which is unknown; see 0040f890). Never runs. Keeps the
    // picture area's four stores in the frame: VC5 keeps them only when its address reaches a call.
    if (0) call_import(0x00477374, area.a, 0u, 0u);
#endif
}
obj = self->second_obj;
pic = self->second_pic;
box = P<Rect>(&self->second_box);
if (self->board != 0) {
    call_import(0x00477354, rr.a, box);
    call_import(0x00477374, rr.a, self->view.left, self->view.top);
    call_this(0x0042b050, self->board, *P<Rect>(box), G<u32>(0x004fd3c4), *P<Rect>(rr.a), 0u);
}
{
    StackBuf area(16);  // the picture's area, in a block opened after pic was read
    P<Rect> pa(area.a);
    pa->right = *P<u16>(pic + 0x14);
    pa->left = 0;
    pa->top = 0;
    pa->bottom = *P<u16>(pic + 0x16);
    if (obj != 0) call_this(0x0042b050, obj, *P<Rect>(box), G<u32>(0x004fd3c4), *P<Rect>(area.a), 0u);
#ifndef __clang__
    // STAND-IN (not the original's form, which is unknown; see 0040f890). Never runs. Keeps the
    // picture area's four stores in the frame: VC5 keeps them only when its address reaches a call.
    if (0) call_import(0x00477374, area.a, 0u, 0u);
#endif
}
call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
self->drawn = 1;
}
DECOMP_THISCALL(0x00421be0, PicPairWnd_Draw);
#pragma pack(1)
struct VideoObj { u32 f0; u32 hwnd; };
struct VideoScreen {
    u32 vtbl;
    u32 f4;
    u32 hwnd;           // +08
    u8 _c[0xe8 - 0xc];
    s32 state;          // +E8
    u8 _ec[0x20c - 0xec];
    u32 window;         // +20C
    P<VideoObj> video;  // +210
    u8 _214[4];
    u32 old_proc;       // +218
};
#pragma pack()
static void Video_Start(P<VideoScreen> self) {
    StackBuf path(0x504);
    if (call_import(0x00477388, self->window) == 0 && self->state == 7) {
        call_import(0x0047735c, self->window, 5u);
        call_import(0x00477360, self->window);
    }
    if (self->video == 0 && *P<u8>(G<u32>(0x004aa4a0) + 0x10) == 0 && self->state == 0) {
        call_import(0x00477370, path.a, 0x0047e71cu, 0x004a99c8u);
        P<VideoObj> v = new_object(0x524, 0x00454250, self->f4, self->hwnd, path.a);
        self->video = v;
        if (v->hwnd != 0) {
            self->old_proc = call_import(0x00477314, v->hwnd, -4, 0x004207c0u);
            // STAND-IN: the three empty tests. The original keeps each handle in EAX outside the EAX, ECX, EDX
            // rotation, which Visual C++ 5.0 does only for a value that is used twice; a test with nothing under
            // it (what a debug-only report leaves in a release build) is such a second use and makes no code.
            u32 shown = self->video->hwnd;
            if (shown == 0) {
            }
            call_import(0x0047735c, shown, 5u);
            u32 focused = self->video->hwnd;
            if (focused == 0) {
            }
            call_import(0x00477360, focused);
            u32 enabled = self->video->hwnd;
            if (enabled == 0) {
            }
            call_import(0x00477304, enabled, 1u);
        }
        call_import(0x00477360, self->hwnd);
        call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
    }
}
DECOMP_THISCALL(0x00421eb0, Video_Start);
// The game's mode flags at 004FD3A8 (as read here).
struct Mode422 {
    u8 pad0[7];
    u8 networked;  // +7
    u8 hosting;    // +8
    u8 pad9[7];
    u32 board;     // +10h
};

// A picture: width and height at +14h/+16h.
struct Pic422 {
    u8 pad0[0x14];
    u16 width, height;
};

// A panel screen with picture boxes (00422010).
struct Panel422 {
    u8 pad0[0xfc];
    Rect boxA;       // +FCh
    Rect boxB;       // +10Ch
    Rect boxC;       // +11Ch
    Rect boxD;       // +12Ch
    u8 pad13c[0x16c - 0x13c];
    s32 offX, offY;  // +16Ch, +170h
    u8 pad174[0x190 - 0x174];
    P<Pic422> picA0; u32 pieceA0;  // +190h, +194h
    P<Pic422> picA1; u32 pieceA1;  // +198h, +19Ch
    P<Pic422> picB1; u32 pieceB1;  // +1A0h, +1A4h
    P<Pic422> picB0; u32 pieceB0;  // +1A8h, +1ACh
    u8 pad1b0[0x1d0 - 0x1b0];
    P<Pic422> picC0; u32 pieceC0;  // +1D0h, +1D4h
    P<Pic422> picC1; u32 pieceC1;  // +1D8h, +1DCh
    P<Pic422> picD1; u32 pieceD1;  // +1E0h, +1E4h
    u32 textA, textB;              // +1E8h, +1ECh
    u32 pieceC2;                   // +1F0h
};

// A picture's whole area as a rect: {0, 0, width, height}.
static inline Rect Pic422_Rect(P<Pic422> pic) {
    Rect r;
    r.left = 0;
    r.top = 0;
    r.right = pic->width;
    r.bottom = pic->height;
    return r;
}

// draws `pic` whole (frame `frame` of a strip, 0 here) through `piece` into `box` on the screen (0042b050).
static inline void Panel422_DrawPic(u32 piece, Pic422* pic, Rect* box, s32 frame) {
    StackBuf r(16);
    s32 w = pic->width;
    s32 h = pic->height;
    P<Rect>(r.a)->right = w;
    P<Rect>(r.a)->left = 0;
    P<Rect>(r.a)->top = 0;
    P<Rect>(r.a)->bottom = h;
    if (frame != 0) call_import(0x00477374, r.a, frame * w, 0);
    if (piece != 0) call_this(0x0042b050, piece, *P<Rect>(box), G<u32>(0x004fd3c4), *P<Rect>(r.a), 0u);
}

// 00422010: lays out the panel's boxes (00422570) and draws each box's picture piece into it
// (0042b050 on the screen surface), choosing the pictures by the network and host flags.
// Each box has its own rect (the helper's; its dead frame offset keeps the stores), w and h read before
// the stores (pic comes from memory, so each store into the rect would block a later load through it).
static void Panel422_Layout(P<Panel422> self) {
    if (P<Mode422>(G<u32>(0x004fd3a8))->networked != 0) {
        {
            u32 piece = self->pieceA1;
            P<Pic422> pic = self->picA1;
            call_this(0x00422570, self, &self->boxA);
            Panel422_DrawPic(piece, pic.n(), &self->boxA, 0);
        }
        if (P<Mode422>(G<u32>(0x004fd3a8))->board == 0) goto boxes;
        {
            u32 piece = self->pieceB1;
            P<Pic422> pic = self->picB1;
            call_this(0x00422570, self, &self->boxB);
            Panel422_DrawPic(piece, pic.n(), &self->boxB, 0);
        }
    } else {
        {
            u32 piece = self->pieceA0;
            P<Pic422> pic = self->picA0;
            call_this(0x00422570, self, &self->boxA);
            Panel422_DrawPic(piece, pic.n(), &self->boxA, 0);
        }
        if (P<Mode422>(G<u32>(0x004fd3a8))->board == 0) goto boxes;
        {
            u32 piece = self->pieceB0;
            P<Pic422> pic = self->picB0;
            call_this(0x00422570, self, &self->boxB);
            Panel422_DrawPic(piece, pic.n(), &self->boxB, 0);
        }
    }
boxes:
    if (P<Mode422>(G<u32>(0x004fd3a8))->networked == 0) {
        if (P<Mode422>(G<u32>(0x004fd3a8))->hosting != 0) {
            {
                u32 piece = self->pieceC1;
                P<Pic422> pic = self->picC1;
                call_this(0x00422570, self, &self->boxC);
                Panel422_DrawPic(piece, pic.n(), &self->boxC, 0);
            }
            {
                StackBuf pr(16);
                if (0) call_import(0x00477374, pr.a, 0, 0);  // STAND-IN: a dead call keeps pr's stores (the other boxes get this from their helper's frame offset)
                u32 piece = self->pieceD1;
                P<Pic422> pic = self->picD1;
                call_this(0x00422570, self, &self->boxD);
                *P<Rect>(pr.a) = Pic422_Rect(pic);
                if (piece != 0) call_this(0x0042b050, piece, *P<Rect>(&self->boxD), G<u32>(0x004fd3c4), *P<Rect>(pr.a), 0u);
            }
            return;
        }
        {
            u32 piece = self->pieceC0;
            P<Pic422> pic = self->picC0;
            call_this(0x00422570, self, &self->boxC);
            Panel422_DrawPic(piece, pic.n(), &self->boxC, 0);
        }
        call_this(0x00422440, self, &self->boxD, 0u, self->textA, self->textB);
        return;
    }
    P<Rect> box = &self->boxC;
    if (self->pieceC2 != 0) {
        StackBuf src(16);
        call_import(0x00477354, src.a, box);
        call_import(0x00477374, src.a, self->offX, self->offY);
        call_this(0x0042b050, self->pieceC2, *P<Rect>(box), G<u32>(0x004fd3c4), *P<Rect>(src.a), 0u);
    }
    call_this(0x00422570, self, &self->boxD);
}
DECOMP_THISCALL(0x00422010, Panel422_Layout);

// 00422440: like 00422570 (the surface at +1F0h gets `srcrect` and its copy moved by the offset
// (+16Ch, +170h)), then draws one tile of `image`'s strip: the rectangle (0, 0, width, height)
// from the 16-bit size at +14h/+16h of `image`, moved right by frame * width, from the picture
// `strip` over `srcrect`, when there is one.
static void Owner_BlitTile(P<u8> self, u32 srcrect, s32 frame, u32 image, u32 strip) {
    StackBuf tile(0x10);
    StackBuf moved(0x10);
    if (*P<u32>(self + 0x1f0) != 0) {
        call_import(0x00477354, moved.a, srcrect);
        call_import(0x00477374, moved.a, *P<u32>(self + 0x16c), *P<u32>(self + 0x170));
        call_this(0x0042b050, *P<u32>(self + 0x1f0), *P<Rect>(srcrect), G<u32>(0x004fd3c4),
                  *P<Rect>(moved.a), 0u);
    }
    P<Rect> t = P<Rect>(tile.a);
    t->left = 0;
    t->top = 0;
    t->right = *P<u16>(image + 0x14);
    t->bottom = *P<u16>(image + 0x16);
    if (frame != 0 && image != 0) call_import(0x00477374, tile.a, frame * *P<u16>(image + 0x14), 0u);
    if (strip != 0) {
        call_this(0x0042b050, strip, *P<Rect>(srcrect), G<u32>(0x004fd3c4), *P<Rect>(tile.a), 0u);
    }
}
DECOMP_THISCALL(0x00422440, Owner_BlitTile);

// 00422570: with the surface at +1F0h present, copies `area`, moves the copy by the offset
// (+16Ch, +170h) and hands both to 0042b050 (source area, 004FD3C4, offset area, 0).
static void Owner_BlitOffset(P<u8> self, u32 srcrect) {
    if (*P<u32>(self + 0x1f0) != 0) {
        StackBuf moved(0x10);
        call_import(0x00477354, moved.a, srcrect);
        call_import(0x00477374, moved.a, *P<u32>(self + 0x16c), *P<u32>(self + 0x170));
        call_this(0x0042b050, *P<u32>(self + 0x1f0), *P<Rect>(srcrect), G<u32>(0x004fd3c4),
                  *P<Rect>(moved.a), 0u);
    }
}
DECOMP_THISCALL(0x00422570, Owner_BlitOffset);

static inline bool ModeIs10() { return G<u32>(0x004851f4) == 0xa; }

// 00422610: the same with 0Ah as the argument of 00408130.
static u32 Window_OnMessageF(P<u8> self, u32 a, u32 b, u32 c, u32 d) {
    if (G<u32>(0x004aa4a0) && !ModeIs10()) {
        call_virtual(self, 4);
        rt_call(0x00408130, 0xa);
    }
    return call_this(0x00426a90, self, a, b, c, d);
}
DECOMP_THISCALL(0x00422610, Window_OnMessageF);

struct NetInfo {  // the object at 4FD3A8
    u8 pad0[7];
    u8 b7;  // +7
    u8 b8;  // +8
    u8 pad9[0x18 - 9];
    u8 b18;  // +18h
    u8 pad19[3];
    s32 d1c;  // +1Ch
    u8 pad20[4];
    u8 b24;  // +24h
    u8 pad25[3];
    s32 d28;  // +28h
};
struct Flags1e0 {
    u8 pad0[0x1e0];
    u8 f1e0;  // +1E0h
    u8 f1e1;  // +1E1h
};
struct NameScreen2 {
    u32 vt;
    u8 pad4[0x20c - 4];
    u32 edit;  // +20Ch: the name edit control
    u8 pad210[0x21c - 0x210];
    P<Flags1e0> flags;  // +21Ch
};

// 00422660: leaves the name screen: virtual slot 10h(0, 0, 0, 0, 1); reads the edit control's
// text (12 characters); a non-empty name with none of the characters of 0047E77C but one of the
// letters 0047E744 becomes the player's name (004AA4A8: 00452FC0, 004532A0, 00452DF0 with the
// ini keys 0047E734 / 0047E73C); shows the name back in the control, saves the net settings
// (00440EA0) and goes on: in its normal case to screen 5 or 4 when the net object has its
// option set (+18h / +24h) with kind 4 and flag 1E0 or kind 2 and flag 1E1 of the screen's
// flags, else to screen 2; otherwise (net object +7 set) it resets the map (00454E60), asks the
// board for kind 1 (0043D2B0), and runs 004616C0 and 00408130 with 1.
static void NameScreen_Leave(P<NameScreen2> self) {
    StackBuf name(13);
    call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
    call_import(0x004772c0, self->edit, name.a, 0xdu);
    if (str_len(name.a) != 0) {
        if (rt_call(0x004676d0, name.a, 0x0047e77cu) == 0) {
            if (rt_call(0x004676d0, name.a, 0x0047e744u) != 0) {
                call_this(0x00452fc0, G<u32>(0x004aa4a8), name.a);
                call_this(0x004532a0, G<u32>(0x004aa4a8));
                call_this(0x00452df0, G<u32>(0x004a9eec), 0x0047e734u, 0x0047e73cu, name.a);
            }
        }
    }
    call_import(0x00477294, self->edit, G<u32>(0x004aa4a8) + 6);
    call_this(0x00440ea0, G<u32>(0x004fd3a8));
    if (P<NetInfo>(G<u32>(0x004fd3a8))->b7 == 0) {
        call_this(0x00454e60, 0x004aad08u, 1u);
        if (P<NetInfo>(G<u32>(0x004fd3a8))->b8 != 0) {
            if (P<NetInfo>(G<u32>(0x004fd3a8))->b18 != 0 &&
                ((P<NetInfo>(G<u32>(0x004fd3a8))->d1c == 4 && self->flags->f1e0 != 0) ||
                 (P<NetInfo>(G<u32>(0x004fd3a8))->d1c == 2 && self->flags->f1e1 != 0))) {
                call_this(0x004208f0, self, 5u);
                return;
            }
        } else if (P<NetInfo>(G<u32>(0x004fd3a8))->b24 != 0 &&
                   ((P<NetInfo>(G<u32>(0x004fd3a8))->d28 == 4 && self->flags->f1e0 != 0) ||
                    (P<NetInfo>(G<u32>(0x004fd3a8))->d28 == 2 && self->flags->f1e1 != 0))) {
            call_this(0x004208f0, self, 4u);
            return;
        }
        call_this(0x004208f0, self, 2u);
        return;
    }
    call_this(0x00454e60, 0x004aad08u, 0u);
    if (P<NetInfo>(G<u32>(0x004fd3a8))->b7 != 0) {
        call_this(0x0043d2b0, G<u32>(0x004fd3ac), 1u);
        call_this(0x004616c0, G<u32>(0x004fd398), 1u);
    } else {
        call_this(0x004616c0, G<u32>(0x004fd398), 1u);
    }
    rt_call(0x00408130, 1u);
}
DECOMP_THISCALL(0x00422660, NameScreen_Leave);

struct NetFlags {  // the object at 4FD3A8h
    u8 pad0[7];
    u8 wide;     // +7
    u8 pad8[4];
    u32 limit;   // +0Ch
};
struct Screen422 {  // the window whose +4 and +0Ch are handed to the 38h-byte object
    u32 vtable;
    u32 f4;
    u32 f8;
    u32 fc;
};

// 00422820: sets the limit (+0Ch of 4FD3A8) to 32h or 1Eh, and the first time makes the 38h-byte
// object (00438bc0, kept in 4FD3A4) and the 41Ch-byte object (00461610, 4FD398); if
// 00461790 doesn't answer 1 the window is told (virtual 14h) to close, else 004616c0(1).
static void Screen422_Start(P<Screen422> self) {
    if (P<NetFlags>(G<u32>(0x004fd3a8))->wide != 0)
        P<NetFlags>(G<u32>(0x004fd3a8))->limit = 0x32;
    else
        P<NetFlags>(G<u32>(0x004fd3a8))->limit = 0x1e;
    if (G<u32>(0x004fd3a4) == 0) {
        G<u32>(0x004fd39c) = 0;
        G<u32>(0x004fd3a4) = new_object(0x38, 0x00438bc0, self->f4, self->fc);
        G<u32>(0x004fd398) = new_object(0x41c, 0x00461610);
        if (call_this(0x00461790, G<u32>(0x004fd398), 0x00439240u, G<u32>(0x004fd3a4)) != 1) {
            call_virtual(self, 0x14, 0u);
            return;
        }
        call_this(0x004616c0, G<u32>(0x004fd398), 1u);
    }
}
DECOMP_THISCALL(0x00422820, Screen422_Start);
#pragma pack(1)
struct ClickPanel {
    u32 vtbl;
    u32 _4;
    u32 hwnd;               // +8
    u8 _c[0x60 - 0xc];
    u32 x60;                // +60
    u32 x64;                // +64
    u8 _68[0xe8 - 0x68];
    u32 ready;              // +E8
    u8 _ec[0xf4 - 0xec];
    u8 active;              // +F4
    u8 _f5[0xfc - 0xf5];
    Rect switch_a;          // +FC
    Rect switch_b;          // +10C
    Rect switch_c;          // +11C
    Rect switch_d;          // +12C
    Rect button_1;          // +13C
    Rect button_2;          // +14C
    u8 _15c[0x16c - 0x15c];
    s32 origin_x;           // +16C
    s32 origin_y;           // +170
    u8 _174[0x1b8 - 0x174];
    u32 button_1_image;     // +1B8
    u32 button_1_board;     // +1BC
    u8 _1c0[0x1c8 - 0x1c0];
    u32 button_2_image;     // +1C8
    u32 button_2_board;     // +1CC
    u8 _1d0[0x1f0 - 0x1d0];
    u32 backdrop;           // +1F0
};
#pragma pack()

struct Picture {
    u8 _0[0x14];
    u16 width;              // +14
    u16 height;             // +16
};

// 00422930: mouse click on the panel (thiscall, 4 arguments, the position in the last): without
// +E8h it only calls 004208f0(7). While active, a click on one of the two buttons draws it pressed
// (backdrop under it from +1F0h, then its picture), plays its sound and runs its action (00422660,
// or the sound stop, the list walk 004131c0 / 0040eeb0 and 00408130(0Ah)); a click on one of the
// four switches at +FCh..+12Ch flips its flag in 004FD3A8 (+7, +8), redraws and clicks. Each switch
// case written out with its own tail and return: VC5 merges the tails, but they set its register rotation.
static u32 ClickPanel_OnClick(P<ClickPanel> self, u32 /*hwnd*/, u32 /*msg*/, u32 /*wparam*/, u32 lparam) {
    u32 x = lparam & 0xffff;
    u32 y = lparam >> 16;
    if (self->ready == 0) {
        call_this(0x004208f0, self, 7u);
        return 0;
    }
    if (self->active == 0) return 0;
    u32 button = P<Rect>(&self->button_1);
    if (call_import(0x0047734c, button, x, y) != 0) {
        u32 board = self->button_1_board;
        u32 image = self->button_1_image;
        StackBuf rects(16);  // the button's place on the backdrop
        if (self->backdrop != 0) {
            call_import(0x00477354, rects.a, button);
            call_import(0x00477374, rects.a, self->origin_x, self->origin_y);
            call_this(0x0042b050, self->backdrop, *P<Rect>(button), G<u32>(0x004fd3c4), *P<Rect>(rects.a), 0u);
        }
        {
            StackBuf area(16);  // the picture's area, in a block opened after image was read
            P<Rect> pa(area.a);
            pa->right = P<Picture>(image)->width;
            pa->left = 0;
            pa->top = 0;
            pa->bottom = P<Picture>(image)->height;
            if (board != 0) call_this(0x0042b050, board, *P<Rect>(button), G<u32>(0x004fd3c4), *P<Rect>(area.a), 0u);
#ifndef __clang__
            // STAND-IN (not the original's form, which is unknown; see 0040f890). Never runs. Keeps the
            // picture area's four stores in the frame: VC5 keeps them only when its address reaches a call.
            if (0) call_import(0x00477374, area.a, 0u, 0u);
#endif
        }
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_virtual(self, 0xc, self->x60, self->x64, 0u, 1u);
        call_import(0x004770c4, 0x96u);
        call_this(0x00422660, self);
        return 0;
    }
    button = P<Rect>(&self->button_2);
    if (call_import(0x0047734c, button, x, y) != 0) {
        u32 board = self->button_2_board;
        u32 image = self->button_2_image;
        StackBuf rects(16);  // the button's place on the backdrop
        if (self->backdrop != 0) {
            call_import(0x00477354, rects.a, button);
            call_import(0x00477374, rects.a, self->origin_x, self->origin_y);
            call_this(0x0042b050, self->backdrop, *P<Rect>(button), G<u32>(0x004fd3c4), *P<Rect>(rects.a), 0u);
        }
        {
            StackBuf area(16);  // the picture's area, in a block opened after image was read
            P<Rect> pa(area.a);
            pa->right = P<Picture>(image)->width;
            pa->left = 0;
            pa->top = 0;
            pa->bottom = P<Picture>(image)->height;
            if (board != 0) call_this(0x0042b050, board, *P<Rect>(button), G<u32>(0x004fd3c4), *P<Rect>(area.a), 0u);
#ifndef __clang__
            // STAND-IN (not the original's form, which is unknown; see 0040f890). Never runs. Keeps the
            // picture area's four stores in the frame: VC5 keeps them only when its address reaches a call.
            if (0) call_import(0x00477374, area.a, 0u, 0u);
#endif
        }
        call_import(0x004773b8, 0u, 0u, 0x40u);
        *P<u32>(PARAM_ADDR(lparam, 12)) = 0;
        if (G<u32>(0x004fd3bc) != 0) {
            call_this(0x004131c0, G<u32>(0x004fd3bc), 0x5015u, PARAM_ADDR(lparam, 12));
            while (*P<u32>(PARAM_ADDR(lparam, 12)) != 0) {
                if (call_this<bool>(0x0040eeb0, *P<u32>(PARAM_ADDR(lparam, 12)))) break;
            }
            if (*P<u32>(PARAM_ADDR(lparam, 12)) != 0) {
                call_this(0x0040eca0, *P<u32>(PARAM_ADDR(lparam, 12)));
                *P<u32>(PARAM_ADDR(lparam, 12)) = 0;
            }
        }
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_virtual(self, 0xc, self->x60, self->x64, 0u, 1u);
        call_import(0x004770c4, 0x96u);
        call_virtual(self, 0x10, 0u, 0u, 0u, 0u, 1u);
        rt_call(0x00408130, 0xau);
        return 0;
    }
    if (call_import(0x0047734c, P<Rect>(&self->switch_a), x, y) != 0) {
        if (*P<u8>(G<u32>(0x004fd3a8) + 7) != 0) return 0;
        *P<u8>(G<u32>(0x004fd3a8) + 7) = 1;
        call_this(0x0043d2b0, G<u32>(0x004fd3ac), 3u);
        call_this(0x00422010, self);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_virtual(self, 0xc, self->x60, self->x64, 0u, 1u);
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        return 0;
    }
    if (call_import(0x0047734c, P<Rect>(&self->switch_b), x, y) != 0 && *P<u32>(G<u32>(0x004fd3a8) + 0x10) != 0) {
        if (*P<u8>(G<u32>(0x004fd3a8) + 7) == 0) return 0;
        *P<u8>(G<u32>(0x004fd3a8) + 7) = 0;
        call_this(0x0043d2b0, G<u32>(0x004fd3ac), 0u);
        call_this(0x00422010, self);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_virtual(self, 0xc, self->x60, self->x64, 0u, 1u);
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        return 0;
    }
    if (*P<u8>(G<u32>(0x004fd3a8) + 7) != 0) return 0;
    if (call_import(0x0047734c, P<Rect>(&self->switch_c), x, y) != 0) {
        if (*P<u8>(G<u32>(0x004fd3a8) + 8) != 0) return 0;
        *P<u8>(G<u32>(0x004fd3a8) + 8) = 1;
        call_this(0x00422010, self);
        call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
        call_virtual(self, 0xc, self->x60, self->x64, 0u, 1u);
        call_this(0x00447930, 0x004855e8u, 0x5015u);
        return 0;
    }
    if (call_import(0x0047734c, P<Rect>(&self->switch_d), x, y) == 0) return 0;
    if (*P<u8>(G<u32>(0x004fd3a8) + 8) == 0) return 0;
    *P<u8>(G<u32>(0x004fd3a8) + 8) = 0;
    call_this(0x00422010, self);
    call_this(0x00426b90, self, self->hwnd, 0u, 0u, 0u);
    call_virtual(self, 0xc, self->x60, self->x64, 0u, 1u);
    call_this(0x00447930, 0x004855e8u, 0x5015u);
    return 0;
}
DECOMP_THISCALL(0x00422930, ClickPanel_OnClick);






struct HotWindow {
    u32 vt;  // 0
    u8 pad04[0x10];
    u32 areas;  // 14
    u8 pad18[0x48];
    u32 idle_a;  // 60
    u32 idle_b;  // 64
    u32 hot_a;  // 68
    u32 hot_b;  // 6C
    u8 pad70[0x8c];
    Rect r0fc;  // FC
    Rect r10c;  // 10C
    Rect r11c;  // 11C
    Rect r12c;  // 12C
    Rect r13c;  // 13C
    Rect r14c;  // 14C
};
struct GameFlags {
    u8 pad00[7];
    u8 flag7;  // 7
    u8 flag8;  // 8
    u8 pad09[7];
    u32 x10;  // 10
};
// 00422d80: pointer-move message for the window with hot areas: with no area set (+14h = 0) it
// is the plain forward (00426900). Else the point (low and high words of lparam) picks the
// view slot 0Ch: over the areas at +13Ch or +14Ch, or the ones at +0FCh, +10Ch, +11Ch, +12Ch when
// the flags in 004FD3A8 allow, it gives the pair at +68h, otherwise the pair at +60h.
static u32 Window_PointerMove(P<HotWindow> self, u32 hwnd, u32 msg, u32 wparam, u32 lparam) {
    if (self->areas == 0) return call_this(0x00426900, self, hwnd, msg, wparam, lparam);
    u32 x = lparam & 0xffff;
    u32 y = lparam >> 16;
    if (call_import(0x0047734c, P<Rect>(&self->r13c), x, y) || call_import(0x0047734c, P<Rect>(&self->r14c), x, y) ||
        (call_import(0x0047734c, P<Rect>(&self->r0fc), x, y) && P<GameFlags>(G<u32>(0x004fd3a8))->flag7 == 0) ||
        (call_import(0x0047734c, P<Rect>(&self->r10c), x, y) && P<GameFlags>(G<u32>(0x004fd3a8))->x10 != 0 &&
         P<GameFlags>(G<u32>(0x004fd3a8))->flag7 != 0) ||
        (call_import(0x0047734c, P<Rect>(&self->r11c), x, y) && P<GameFlags>(G<u32>(0x004fd3a8))->flag8 == 0) ||
        (call_import(0x0047734c, P<Rect>(&self->r12c), x, y) && P<GameFlags>(G<u32>(0x004fd3a8))->flag8 != 0)) {
        call_virtual(self, 0xc, self->hot_a, self->hot_b, 0u, 1u);
    } else {
        call_virtual(self, 0xc, self->idle_a, self->idle_b, 0u, 1u);
    }
    return 0;
}
DECOMP_THISCALL(0x00422d80, Window_PointerMove);


// 00422ea0: passes its four arguments to import 00477358.
static u32 Forward_Import477358(u32 a, u32 b, u32 c, u32 d) { return call_import(0x00477358, a, b, c, d); }
DECOMP_STDCALL(0x00422ea0, Forward_Import477358);
