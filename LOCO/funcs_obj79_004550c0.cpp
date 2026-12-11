// obj79_004550c0: object 79 of the game code, functions 004550c0..00458800; where it starts: guess (config/files.tsv)
#include "decomp/decomp.h"
// DECOMP_SYMBOLS 16: STAND-IN, the names the original's headers declared in front of this object's code
#include <math.h>
#include <stdlib.h>
// 004550c0 needs the DECOMP_EXTERN marker (tools/decomp_match.py): the map
// width global declared inside the function, after DECOMP_SYMBOLS names, so its operand sort key is above cy's.
// 0045a500 uses the same marker for the view origin.
struct PieceKind {  // a piece kind: its size and which cells of its box it fills
    u8 pad_0[0x168];
    u8 w;  // +168h
    u8 h;  // +169h
    u8 d;  // +16Ah: lower layers
    u8 top_w;  // +16Bh: the size of its upper part
    u8 top_h;  // +16Ch
    u8 pad_16d;
    u8 cells[13][9][7];  // +16Eh: 1 where the base fills a cell and layer
    u8 tops[16][9];  // +4A1h: the upper layer (+1) each upper cell fills, or 0
};
struct GridSlot {  // 40h bytes per grid cell
    u32 low[7];
    u32 high[7];  // +1Ch
    s8 high_top;  // +38h
    s8 low_top;  // +39h
    u8 pad_3a[6];
};
struct PlaceGrid {
    u8 pad_0[0x3e];
    s16 w;  // +3Eh
    s16 h;  // +40h
    u8 pad_42[6];
    GridSlot cells[64][65];  // +48h
};
struct PlacedObj {
    u32 vtable;
    u8 pad_4[0x88 - 4];
    s16 x;  // +88h
    s16 y;  // +8Ah
};
static const u32 BitMasks = 0x0047f108;  // 80h >> n for n = 0..7: a bitmap bit, the highest first

// 004550c0: places a new object of kind `id` at x, y on the grid (y is its base row when `at_base`, else the
// row of its upper part): checks the cells (004553e0, a dry run first in play), makes the object (0041dd80),
// enters it in the lower layers its base fills and the upper layers its top fills (marking those cells in
// the redraw bitmap 4FD18Ch), and moves it there (slot 0Ch). Returns the object, or 0.
static u32 Grid_Place(P<PlaceGrid> self, u32 id, s16 x, s16 y, u8 at_base, u32 arg) {
    P<PlacedObj> obj = 0u;
    if (x < 0 || x > self->w || y < 0 || y > self->h) return 0;
    P<PieceKind> piece = call_this(0x00446ea0, 0x004855e8u, id);
    if (piece == 0) return 0;
    u16 top_h = piece->top_h;
    u16 top_w = piece->top_w;
    s16 rise = top_h - piece->h;
    s16 top;
    if (at_base == 1) top = y;
    else top = y - rise;
    if (top < 0) return 0;
    if (G<u8>(0x004fd3dc) != 0 && !call_this<u8>(0x004553e0, self, (u8)0, piece, (s16)x, (s16)(top + rise), arg)) return 0;
    if (call_this<u8>(0x004553e0, self, (u8)1, piece, (s16)x, (s16)(top + rise), arg)) {
        obj = call_this(0x0041dd80, 0x004a9990u, id);
        if (obj != 0) {
            for (s16 j = 0; j < piece->h; j++) {
                for (s16 i = 0; i < piece->w; i++) {
                    for (s8 k = 0; k < piece->d; k++) {
                        if (piece->cells[i][j][k] == 1) {
                            s16 cx = x + i;
                            s16 cy = top + rise + j;
                            self->cells[cx][cy].low[k] = obj;
                            if (k >= self->cells[cx][cy].low_top) self->cells[cx][cy].low_top = k;
                        }
                    }
                }
            }
            for (s16 j = 0; j < (s16)top_h; j++) {
                for (s16 i = 0; i < (s16)top_w; i++) {
                    s16 cx = x + i;
                    s8 layer = piece->tops[i][j];
                    if ((u8)layer > 0) {
                        layer--;
                        s16 cy = top + j;
                        self->cells[cx][cy].high[layer] = obj;
                        if (layer >= self->cells[cx][cy].high_top) self->cells[cx][cy].high_top = layer;
                        // DECOMP_SYMBOLS 260: sort keys (matches from 200 up; the global below must sort above cy)
                        // DECOMP_EXTERN s16 0x004aad46: declared here so `movsx eax,[g]; imul eax,cy` keeps cy
                        u32 bit = G<s16>(0x004aad46) * cy + cx;
                        *P<u8>(G<u32>(0x004fd18c) + (bit >> 3)) |= *P<u8>(BitMasks + (bit & 7));
                    }
                }
            }
            PlacedObj* o = obj.n();
            o->y = top;
            o->x = x;
            call_virtual(o, 0xc, x * 16, top * 16);
        }
    }
    return obj;
}
DECOMP_THISCALL(0x004550c0, Grid_Place);


struct Piece {  // a piece placed on the grid
    u32 vtable;
    u32 id;  // +4
    u8 kind;  // +8
    u8 pad_9[0x168 - 9];
    u8 w;  // +168h
    u8 h;  // +169h
    u8 d;  // +16Ah
    u8 top_w;  // +16Bh: the size of its upper part
    u8 top_h;  // +16Ch
    u8 pad_16d;
    u8 cells[16][9][7];  // +16Eh
    u8 pad_55e[0x590 - 0x55e];
    u32 need_count;  // +590h: how many matching items in its area trigger it
    u32 pad_594;
    P<u32> need_kind;  // +598h: the kind they must be (-1: any), or 0
    u8 pad_59c[0x5c4 - 0x59c];
    u32 full_count;  // +5C4h: how many counted items fill it
    u32 pad_5c8;
    P<u32> full_kind;  // +5CCh: the kind counted (-1: any), or 0
    u8 pad_5d0[0x5f8 - 0x5d0];
    s32 delay;  // +5F8h: frames before it can trigger again (< 0: once)
};
struct GridTile {  // an object on a grid cell
    u8 pad_0[0xc0];
    u8 fixed;  // +C0h
};
struct Grid {  // the grid's fields used when a piece is placed
    u8 pad_0[0x3e];
    s16 w;  // +3Eh
    s16 h;  // +40h
    u8 pad_42[6];
    u32 cells[64][65][16];  // +48h
};
static inline bool PlayModeIs(u32 mode) { return G<u32>(0x004851f4) == mode; }
static inline u32 Grid_Cell(P<Grid> grid, s16 x, s16 y, s16 layer) { return grid->cells[x][y][layer]; }

// 004553e0: checks piece `piece` at x, y on the grid: fails when it runs past the grid's width (+3Eh) or
// height (+40h), or when its kind-3 check (0044bd10, 0044bdb0) fails; then for every filled cell of the piece
// whose grid cell holds an object: in play (4FD3DCh) a fixed object (+C0h) fails the check unless 4855ACh is 0
// or the mode (4851F4h) is 3 or 1; when `act`, plays sound 5024h at x, y and hands the object to 00455ab0.
static u8 Grid_CheckPiece(P<Grid> self, u8 act, P<Piece> piece, s16 x, s16 y, u32 arg) {
    u8 ok = 1;
    if (piece->w + x > self->w || piece->h + y > self->h) goto fail;
    if (piece->kind == 3 && call_this<u8>(0x0044bd10, piece) == 1) ok = call_this<u8>(0x0044bdb0, piece, (s16)x, (s16)y);
    if (ok == 1 && piece->w != 0 && piece->h != 0) {
        ok = 1;
        for (s16 k = 0; k < piece->d; k++) {
            for (s16 j = 0; j < piece->h; j++) {
                for (s16 i = 0; i < piece->w; i++) {
                    if (piece->cells[i][j][k] == 0) continue;
                    P<GridTile> tile = self->cells[i + x][j + y][k];
                    if (tile == 0) continue;
                    if (G<u8>(0x004fd3dc) == 1 && tile->fixed == 1 &&
                        (G<u8>(0x004855ac) == 0 || PlayModeIs(3) || PlayModeIs(1))) {
                        if (act) {
                            call_this(0x004479d0, 0x004855e8u, 0x5024u, x * 16, y * 16, 4u);
                            u32 obj = Grid_Cell(self, i + x, j + y, k);
                            if (obj != 0) call_this(0x00455ab0, self, obj, arg);
                        }
                    } else {
                        ok = 0;
                    }
                }
            }
        }
    }
    return ok;
fail:
    return 0;
}
DECOMP_THISCALL(0x004553e0, Grid_CheckPiece);

// ---- World grid (82 x 66 cells, 64 bytes each from offset 48h; see 004557c0) ----

// A grid cell (64 bytes): a word, objects by layer (00455620), a stack of
// objects (00455670) and the index of its top entry.
struct WorldCell {
    u32 head;
    u32 slot[7];
    u32 stack[7];
    s8 top;
    u8 pad[3];
};
struct WorldGrid {
    u8 before[0x44];
    WorldCell cell[82][65];
};

// 00455620: the object in cell (x, y) on a layer, or 0 outside the grid.
static u32 World_ObjectAt(P<u8> self, s16 x, s16 y, s16 layer) {
    if (x < 0 || x > 0x51 || y < 0 || y > 0x41) return 0;
    return P<WorldGrid>(self)->cell[x][y].slot[layer];
}
DECOMP_THISCALL(0x00455620, World_ObjectAt);

// 00455670: the topmost object in cell (x, y): scans down from the cell's top
// index (signed byte at +38h of the cell) through its slots (from +1Ch) and
// returns the first non-empty one, writing its index; 0 when none.
static u32 World_TopObjectAt(P<u8> self, s16 x, s16 y, P<u16> index_out) {
    u32 result = 0;
    if (x < 0 || x > 0x51 || y < 0 || y > 0x41) return 0;
    for (s16 i = P<WorldGrid>(self)->cell[x][y].top; i >= 0; i--) {
        u32 obj = P<WorldGrid>(self)->cell[x][y].stack[i];
        if (obj) {
            *index_out = (u16)i;
            result = obj;
            i = -1;  // ends the loop
        }
    }
    return result;
}
DECOMP_THISCALL(0x00455670, World_TopObjectAt);

// 004556f0: a map of 16x16-pixel cells (65 columns by 64 slots of 4 bytes each);
// returns the item in the cell's current slot (the signed byte at +80h of the cell
// picks the slot). Negative coordinates count as cell -1.
static u32 CellMap_ItemAt(P<u8> self, s32 x, s32 y) {
    s16 cx;
    s16 cy;
    if (x < 0) cx = -1;
    else cx = (s16)(x >> 4);
    if (y < 0) cy = -1;
    else cy = (s16)(y >> 4);
    s32 cell = (cx * 0x41 + cy) * 0x40;
    P<u8> p = self + cell + 0x44;
    return *P<u32>(p + *P<s8>(p + 0x3c) * 4 + 0x20);
}
DECOMP_THISCALL(0x004556f0, CellMap_ItemAt);

// Two 16-bit values returned together (through a hidden pointer, as every struct a member function returns).
struct CellPair {
    s16 a, b;
};
struct CellItem {
    u8 pad0[0x88];
    CellPair value;  // +88h
};
// The item in cell (cx, cy), slot `slot` of the cell map (16 slots per cell, 65 columns, from +64h),
// or 0 when the cell is outside 0-51h by 0-41h.
static inline P<CellItem> CellMap_At(P<u8> map, s16 cx, s16 cy, s16 slot) {
    P<CellItem> item = *P<u32>(map + ((cx * 0x41 + cy) * 0x10 + slot) * 4 + 100);
    if (item != 0 && (cx < 0 || cx > 0x51 || cy < 0 || cy > 0x41)) return 0u;
    return item;
}
// 00455740: the value at +88h of the item in cell (cx, cy), slot `slot`, or (-1, -1) when the slot is
// empty or the cell is outside the map. Matched with the lookup as an inline helper and one result
// local that starts as (-1, -1).
static CellPair CellMap_ItemValue(P<u8> self, s16 cx, s16 cy, s16 slot) {
    CellPair value;
    value.a = -1;
    value.b = -1;
    P<CellItem> item = CellMap_At(self, cx, cy, slot);
    if (item != 0) value = item->value;
    return value;
}
DECOMP_THISCALL(0x00455740, CellMap_ItemValue);

struct GridPos {  // a 16-bit grid position
    s16 x, y;
};
struct GridObject {
    u8 pad0[0x88];
    GridPos id;  // +88h
};
// The object in cell (x, y), layer `layer` of the world grid (82 x 65 cells of 16 layers, from +48h),
// or 0 when the cell is outside 0-51h by 0-41h.
static inline P<GridObject> WorldGrid_At(P<u8> grid, s16 x, s16 y, s16 layer) {
    P<GridObject> obj = *P<u32>(grid + ((x * 0x41 + y) * 0x10 + layer) * 4 + 0x48);
    if (obj != 0 && (x < 0 || x > 0x51 || y < 0 || y > 0x41)) return 0u;
    return obj;
}
// 004557c0: the id at +88h of the object in grid cell (x, y), layer `layer`, or (-1, -1) when the cell
// is empty or outside the grid (00455740's twin for the world grid).
static GridPos* World_ObjectIdAt(P<u8> self, GridPos* out, s16 x, s16 y, s16 layer) {
    GridPos id;
    id.x = -1;
    id.y = -1;
    P<GridObject> obj = WorldGrid_At(self, x, y, layer);
    if (obj != 0) id = obj->id;
    *out = id;
    return out;
}
DECOMP_THISCALL(0x004557c0, World_ObjectIdAt);

// 00455840: marks the 16-pixel tiles under rectangle r as changed (bit map at 004FD18C, row width
// 004AAD46) in screen modes 3 and 4. The row width read into an s16 local makes VC5 multiply into
// the register it loaded the global into (`movsx eax,[g]; imul eax,edi`), as the original.
inline bool Mode_Is(u32 mode, u32 m) { return mode == m; }
inline s16 TileOf(s32 v) { return v < 0 ? -1 : (s16)(v >> 4); }  // the 16-pixel tile, -1 left of or above 0
struct ScreenUpdates {  // the fields of the screen-update manager used here
    u8 pad[0x3e];
    s16 width;  // +3Eh: tiles across
    s16 height;  // +40h: tiles down
};
static void ScreenUpdates_MarkRect(P<ScreenUpdates> self, Rect r) {
    u32 mode = G<u32>(0x004851f4);
    if (Mode_Is(mode, 4) || Mode_Is(mode, 3)) {
        s16 x0 = TileOf(r.left);
        s16 y0 = TileOf(r.top);
        s16 x1 = TileOf(r.right - 1);
        s16 y1 = TileOf(r.bottom - 1);
        if (x0 < 0) x0 = 0;
        if (x1 > self->width - 1) x1 = self->width - 1;
        if (y0 < 0) y0 = 0;
        if (y1 > self->height - 1) y1 = self->height - 1;
        for (s16 y = y0; y <= y1; y++) {
            for (s16 x = x0; x <= x1; x++) {
                s16 w = G<s16>(0x004aad46);
                u32 bit = (u32)(w * y + x);
                *P<u8>((bit >> 3) + G<u32>(0x004fd18c)) |= G<u8>(0x0047f108 + (bit & 7));
            }
        }
    }
}
DECOMP_THISCALL(0x00455840, ScreenUpdates_MarkRect);
// A grid cell position as the grid's functions take it (two 16-bit halves).
struct Tile16 {
    s16 x;
    s16 y;
};

// A position or a step in world units, as doubles.
struct DPoint {
    double x;
    double y;
};

// A world coordinate's grid cell (16 units each), -1 left of or above the grid.
static inline s32 CellOf(s32 v) { return v < 0 ? -1 : v >> 4; }
#pragma intrinsic(abs)

// 00455960 Grid_ClearLine: needs the parentheses around the two squares in
// sqrt((x * x) + (y * y)): without them the x87 code loads y1 before the sum's faddp and stores pos.y
// before the fsqrt.
// 00455960: walks the grid from (x1, y1) toward (x2, y2) in steps of one unit for the length of
// the line and takes the topmost object of each cell passed (00455670) off the grid (00455ab0 on
// the grid at 004AAD08). Returns whether it took any.
static bool Grid_ClearLine(P<u8> self, s32 x1, s32 y1, Point to) {
    bool hit = false;
    DPoint step, pos;
    step.x = (double)(x1 - to.x);
    step.y = (double)(y1 - to.y);
    pos.x = (double)x1;
    pos.y = (double)y1;
    double len = sqrt((step.x * step.x) + (step.y * step.y));
    step.x = step.x / len;
    step.y = step.y / len;
    StackVar<u16> index;
    Tile16 cell;
    while (len > G<double>(0x00478528)) {
        pos.x = pos.x + step.x;
        pos.y = pos.y + step.y;
        cell.x = (s16)CellOf((s32)pos.x);
        cell.y = (s16)CellOf((s32)pos.y);
        u32 obj = call_this(0x00455670, self, (s16)cell.x, (s16)cell.y, index.a);
        if (obj != 0) {
            call_this(0x00455ab0, 0x004aad08u, obj, 1u);
            hit = true;
        }
        len = len - G<double>(0x00478530);
    }
    return hit;
}
DECOMP_THISCALL(0x00455960, Grid_ClearLine);

struct GridCell {  // 40h bytes per grid cell
    u32 low[7];  // the objects on the lower layers
    u32 high[7];  // +1Ch: the objects on the upper layers
    s8 high_top;  // +38h: the highest used upper layer
    s8 low_top;  // +39h: the highest used lower layer
    u8 pad_3a[6];
};
struct GridMap {  // the Grid seen as its cells
    u8 pad_0[0x48];
    GridCell cells[64][65];  // +48h
};
struct PlacedPiece {  // an object placed on the grid
    u8 pad_0[0x18];
    u8 placed;  // +18h
    u8 pad_19[0x40 - 0x19];
    P<Piece> piece;  // +40h
    u8 pad_44[0x88 - 0x44];
    s16 x;  // +88h
    s16 y;  // +8Ah
    u8 pad_8c[0xb8 - 0x8c];
    s32 ready_at;  // +B8h: the frame it can trigger again at (0: not yet triggered)
    u32 counted;  // +BCh: the counted items so far
    u8 fixed;  // +C0h
};
static const u32 Objects = 0x004a9990;  // the objects list
static const u32 Objects_Remove = 0x0041def0;
static const s8 UpperLayers = 7;  // a cell's upper layers (GridCell.high)
#pragma function(abs)

// 00455ab0: takes object `obj` off the grid: clears it from the upper layers of the cells its upper part
// covers (marking each cell in the redraw bitmap 4FD18Ch) and from the lower layers of the cells its base
// covers, lowering each cell's top layer marks past empty layers; then 0041def0 on 4A9990h.
static u8 Grid_Remove(P<GridMap> self, P<PlacedPiece> obj, u8 arg) {
    if (obj == 0 || obj->fixed == 0 || obj->placed != 1) return 0;
    s16 x, y;
    u16 x_end, y_end;
    s16 x0 = obj->x;
    s16 y0 = obj->y;
    P<Piece> piece = obj->piece;
    x_end = x0 + piece->top_w;
    y_end = y0 + piece->top_h;
    for (y = y0; y < y_end; y++) {
        for (x = x0; x < x_end; x++) {
            for (s8 k = UpperLayers - 1; k >= 0; k--) {
                if (self->cells[x][y].high[k] == obj) {
                    if (self->cells[x][y].high_top == k) self->cells[x][y].high_top--;
                    self->cells[x][y].high[k] = 0;
                    u32 bit = G<s16>(0x004aad46) * y + x;
                    *P<u8>(G<u32>(0x004fd18c) + (bit >> 3)) |= *P<u8>(BitMasks + (bit & 7));
                }
            }
            for (int n = self->cells[x][y].high_top; n >= 0; n--) {
                if (self->cells[x][y].high[n] == 0) self->cells[x][y].high_top--;
                else n = 0;
            }
        }
    }
    y0 += piece->top_h - piece->h;
    x_end = piece->w + x0;
    y_end = piece->h + y0;
    for (y = y0; y < y_end; y++) {
        for (x = x0; x < x_end; x++) {
            if (self->cells[x][y].low_top >= 0) {
                for (s8 k = self->cells[x][y].low_top; k >= 0; k--) {
                    if (self->cells[x][y].low[k] == obj) {
                        if (self->cells[x][y].low_top == k) self->cells[x][y].low_top--;
                        self->cells[x][y].low[k] = 0;
                    }
                }
            }
            for (int n = self->cells[x][y].low_top; n >= 0; n--) {
                if (self->cells[x][y].low[n] == 0) self->cells[x][y].low_top--;
                else n = 0;
            }
        }
    }
    call_this(Objects_Remove, Objects, obj, (u8)arg);
    return 1;
}
DECOMP_THISCALL(0x00455ab0, Grid_Remove);

// One STAND-IN goto. Case 4's tool-2 arm is
// one `result = true` after a nested `if (!busy) { if (placed) 501a; else if (!refused) 501b; }`, not one
// `result = true` per arm: x and y then weigh 7 and 13 (not 15 and 21), below case 3's cy (14), so cy is
// placed before y and takes ECX (EBX scores 4200: y and result wait with only EBX) where it would inherit
// y's EBX as its copy partner. The same form makes case 4's last `else` a plain `result = false` (no goto).

struct ClickDef {  // an item's definition: its kind at +4
    u32 pad0;
    s32 kind;  // +4
};
struct ClickItem {  // an item on the grid: vtable, definition at +40h
    u32 vtable;
    u8 pad4[0x40 - 4];
    P<ClickDef> def;  // +40h
};
struct ClickGrid {  // the grid's pointer state: the last position at +34h, set at +3Ch
    u8 pad0[0x34];
    Point last;  // +34h: the last held position
    u8 held;    // +3Ch
};

// The topmost item in the cell under world position (x, y) (00455670; its layer into `out`).
static inline u32 ClickGrid_ItemAt(P<ClickGrid> self, s32 x, s32 y, u32 out) {
    s32 cy = CellOf(y);
    s32 cx = CellOf(x);
    return call_this(0x00455670, self, (s16)cx, (s16)cy, out);
}

// 00455d60: a click on the grid at world position (x, y). In mode 4 (004851F4): with tool 1 (00485234)
// it takes the item under it off the grid, or wipes the line from the last position (00455960) when
// held and moved 16 or more; with tool 2 it places piece 00485550 there (004550c0) and reports it
// (004479d0 501Ah, or 501Bh when refused). In mode 3 it presses the item (slot 40h), asks it (slot 44h)
// and acts on its kind (00408130 sounds 5, 6, 7, 9, the 004FD390 object, or 0042d040). Returns
// whether the click was used.
static bool ClickGrid_Click(P<ClickGrid> self, s32 x, s32 y) {
    bool result = false;
    StackVar<s16> layer;
    s32 cx = CellOf(x);
    s32 cy = CellOf(y);
    switch (G<u32>(0x004851f4)) {
    case 4: {
        u32 item = call_this(0x00455670, self, (s16)cx, (s16)cy, layer.a);
        if (G<u32>(0x00485234) == 1 && G<u8>(0x0048556c) == 1 && G<u8>(0x004aa648) == 0) {
            if (item != 0) {
                if (self->held != 0 && (x - self->last.x >= 0x10 || y - self->last.y >= 0x10))
                    call_this(0x00455960, 0x004aad08u, x, y, *P<Point>(&self->last));
                else
                    call_this(0x00455ab0, 0x004aad08u, item, 1u);
            }
            self->last.x = x;
            self->held = 1;
            self->last.y = y;
            result = true;
        } else if (G<u32>(0x00485234) == 2 && G<s32>(0x00485550) != -1 && G<u8>(0x0048556c) == 1 &&
                   G<u8>(0x004aa648) == 0) {
            u32 placed = call_this(0x004550c0, 0x004aad08u, G<s32>(0x00485550), (s16)cx, (s16)cy, (u8)0, 1u);
            if (G<u8>(0x0048558c) == 0) {
                if (placed != 0)
                    call_this(0x004479d0, 0x004855e8u, 0x501au, x, y, 4u);
                else if (G<u8>(0x004855ac) == 0)
                    call_this(0x004479d0, 0x004855e8u, 0x501bu, x, y, 4u);
            }
            result = true;
        } else if (item != 0 && G<u8>(0x0048556c) == 1) {
            result = false;
        } else {
            result = false;
        }
        break;
    }
    case 3: {
        P<ClickItem> item;
        item = ClickGrid_ItemAt(self, x, y, layer.a);
        if (G<u8>(0x0048556c) != 0 && item != 0) {
            call_virtual((u32)item, 0x40);
            result = true;
        }
        if (item != 0) {
            if (G<u8>(0x0048557c) == 1) {
                result = call_virtual<bool>((u32)item, 0x44);
                switch (item->def->kind) {
                case 0x818:
                    rt_call(0x00408130, 7u);
                    break;
                case 0x820:
                    call_virtual(G<u32>(0x004fd390), 8);
                    break;
                case 0x848:
                    rt_call(0x00408130, 6u);
                    break;
                case 0xc5c:
                case 0xc5e:
                case 0xc60:
                    rt_call(0x00408130, 5u);
                    break;
                case 0xc42:
                case 0xc44:
                case 0xc46:
                case 0xc48:
                case 0x3011:
                case 0x3013:
                case 0x3015:
                case 0x3017:
                case 0x3019:
                case 0x301b:
                    if (*P<s32>(G<u32>(0x004fd3ac) + 0x7c4) == 2)
                        rt_call(0x00408130, 9u);
                    else
                        result = call_this<bool>(0x0042d040, 0x004852a0u, (u32)item);
                    break;
                default:
                    if (G<u8>(0x0048557c) == 1)
                        result = call_this<bool>(0x0042d040, 0x004852a0u, (u32)item);
                    break;
                }
            }
        } else if (G<u8>(0x0048557c) == 1) {
            if (call_this<bool>(0x0042d040, 0x004852a0u, 0u) || call_this<u8>(0x00459180, 0x004a9ef0u, 0u)) {
                result = true;
            } else {
                result = false;
            }
        }
        break;
    }
    }
    return result;
}
DECOMP_THISCALL(0x00455d60, ClickGrid_Click);

// 00456140: clears the flag at 3Ch and answers no (both arguments unused).
static bool Obj_ClearFlag3C(P<u8> self, u32, u32) {
    self[0x3c] = 0;
    return false;
}
DECOMP_THISCALL(0x00456140, Obj_ClearFlag3C);
static const u32 UnionRect = 0x004772a4;

static const u32 SetRectEmpty = 0x00477350;

// the display mode is m (004851F4)
inline bool ScreenUpdates_ModeIs(u32 m) { return G<u32>(0x004851f4) == m; }
// the 16-pixel tile of a coordinate (-1 left of or above the screen)
inline s32 ScreenUpdates_TileOf(s32 v) { return v < 0 ? -1 : v >> 4; }

// 00456150: the screen-update manager's step (self is 004AAD08), in display
// modes 3 and 4 unless 004851F0 is set. The parts list of 004A98B0 is sorted
// (0044e200), then the 16 x 16 tiles marked in the bitmap (+52484h; grid
// width +3Eh, height +40h, 16-bit) are turned into rectangles: runs of marked
// tiles along each row, a list of 14h-byte nodes (rectangle, next). The whole
// grid is scanned when `everything` is set or while 00485210 is clear and
// 004AAD0C is at most 004851D8; otherwise only the visible part (view position
// +1Ch/+20h, size 00485228/0048522C) one tile wider, joined with the panel's
// rectangle (0048538C) while 00485328 is set (as in the original, without
// that panel the range isn't clamped at 0). The background (004FD3C8's +10h)
// is drawn into each rectangle (0042b050, flags 1), the cursor area (004854D0)
// and, when 004855B0 is set, its rectangle (+8) are added while 004854EC is
// set, the list is merged (00456c60, until nothing changes) and clipped to the
// screen (00456d10); each rectangle then gets the world drawn into it
// (00456700, with the back buffer locked: description +52494h, flag +52510h),
// is shown (00401280 with the window 004AA4A0's +8, offset 004AAD24) and
// freed. Finally the bitmap is cleared and so is the parts list (0044e2d0).
// The result is what the original leaves in EAX. Matches with
// `tail = node` written in each arm of the list append: empty then weighs less
// than the tile's fields, so their right and bottom take ESI/EDI as the original.
struct UpdNode { Rect r; u32 next; };
static void ScreenUpdates_Flush(P<u8> self, u32 everything) {
    u32 head = 0;
    u32 tail = 0;
    if (!(ScreenUpdates_ModeIs(3) || ScreenUpdates_ModeIs(4))) {
        leave_eax(G<u32>(0x004851f4));
        return;
    }
    if (G<u8>(0x004851f0) == 1) {
        leave_eax(G<u32>(0x004851f4));
        return;
    }
    call_this(0x0044e200, 0x004a98b0u);
    StackBuf run(16);   // the current run of marked tiles
    StackBuf tile(16);  // the current tile
    P<Rect> R(run.a), T(tile.a);
    call_import(SetRectEmpty, R.a);
    s16 x0, x1, y0, y1;
    if ((G<u8>(0x00485210) || G<s32>(0x004aad0c) > G<s32>(0x004851d8)) && !(u8)everything) {
        s32 vx = *P<s32>(self + 0x1c);
        x0 = (s16)ScreenUpdates_TileOf(vx);
        x1 = (s16)ScreenUpdates_TileOf(vx + G<s32>(0x00485228));
        s32 vy = *P<s32>(self + 0x20);
        y0 = (s16)ScreenUpdates_TileOf(vy);
        y1 = (s16)ScreenUpdates_TileOf(vy + G<s32>(0x0048522c));
        s16 w = *P<s16>(self + 0x3e);
        if (x1 < w) x1++;
        s16 h = *P<s16>(self + 0x40);
        if (y1 < h) y1++;
        if (G<u8>(0x00485328)) {
            if (!(x0 < (s16)ScreenUpdates_TileOf(G<s32>(0x0048538c)))) x0 = (s16)ScreenUpdates_TileOf(G<s32>(0x0048538c));
            x0 = x0 <= 0 ? 0 : x0;
            if (!(x1 > (s16)ScreenUpdates_TileOf(G<s32>(0x00485394)))) x1 = (s16)ScreenUpdates_TileOf(G<s32>(0x00485394));
            if (!(x1 < w)) x1 = w;
            if (!(y0 < (s16)ScreenUpdates_TileOf(G<s32>(0x00485390)))) y0 = (s16)ScreenUpdates_TileOf(G<s32>(0x00485390));
            y0 = y0 <= 0 ? 0 : y0;
            if (!(y1 > (s16)ScreenUpdates_TileOf(G<s32>(0x00485398)))) y1 = (s16)ScreenUpdates_TileOf(G<s32>(0x00485398));
            if (!(y1 < h)) y1 = h;
        }
    } else {
        x0 = 0;
        x1 = *P<s16>(self + 0x3e);
        y0 = 0;
        y1 = *P<s16>(self + 0x40);
    }
    bool empty = true;  // no run open in R
    for (s16 y = y0; y < y1; y++) {
        for (s16 x = x0; x < x1; x++) {
            s16 w = G<s16>(0x004aad46);
            u32 bit = (u32)(w * y + x);
            if (*P<u8>(G<u32>(0x004fd18c) + (bit >> 3)) & G<u8>(0x0047f108 + (bit & 7))) {
                T->left = x * 16;
                T->top = y * 16;
                T->right = x * 16 + 16;
                T->bottom = y * 16 + 16;
                if (!empty) {
                    call_import(UnionRect, R.a, T.a, R.a);
                } else {
                    *R = *T;
                    empty = false;
                }
            } else if (!empty) {
                u32 node = rt_call(0x00465ce0, 0x14u);
                P<UpdNode>(node)->r = *R;
                P<UpdNode>(node)->next = 0;
                if (tail) {
                    P<UpdNode>(tail)->next = node;
                    tail = node;
                } else {
                    head = node;
                    tail = node;
                }
                empty = true;
            }
        }
        if (!empty) {
            u32 node = rt_call(0x00465ce0, 0x14u);
            P<UpdNode>(node)->r = *R;
            P<UpdNode>(node)->next = 0;
            if (tail) {
                P<UpdNode>(tail)->next = node;
                tail = node;
            } else {
                head = node;
                tail = node;
            }
            empty = true;
        }
    }
    for (u32 n = head; n; n = P<UpdNode>(n)->next)
        call_this(0x0042b050, *P<u32>(G<u32>(0x004fd3c8) + 0x10), *P<Rect>(n), G<u32>(0x004fd3c4), *P<Rect>(n), 1u);
    if (G<u8>(0x004854ec)) {
        if (G<u32>(0x004855b0)) {
            u32 node = rt_call(0x00465ce0, 0x14u);
            P<UpdNode>(node)->r = *P<Rect>(G<u32>(0x004855b0) + 8);
            P<UpdNode>(node)->next = 0;
            if (tail) P<UpdNode>(tail)->next = node;
            else head = node;
            tail = node;
        }
        u32 node = rt_call(0x00465ce0, 0x14u);
        P<UpdNode>(node)->r = *P<Rect>(0x004854d0);
        P<UpdNode>(node)->next = 0;
        if (tail) P<UpdNode>(tail)->next = node;
        else head = node;
    }
    if (head) {
        while (call_this<bool>(0x00456c60, self, head)) {}
        call_this(0x00456d10, self, head);
    }
    while (head) {
        if (!self[0x52510]) {
            u32 desc = self + 0x52494;
            for (u32 i = 0; i < 31; i++) *P<u32>(desc + i * 4) = 0;
            *P<u32>(desc) = 0x7c;
            u32 back = G<u32>(0x004fd3c4);
            if (rt_call(*P<u32>(*P<u32>(back) + 0x64), back, 0u, desc, 0u, 0u) == 0) self[0x52510] = 1;
        }
        call_this(0x00456700, self, *P<Rect>(head));
        if (self[0x52510]) {
            u32 back = G<u32>(0x004fd3c4);
            if (rt_call(*P<u32>(*P<u32>(back) + 0x80), back, 0u) == 0) self[0x52510] = 0;
        }
        rt_call(0x00401280, head, *P<u32>(G<u32>(0x004aa4a0) + 8), 0x004aad24u, 1u);
        u32 dead = head;
        head = P<UpdNode>(head)->next;
        rt_call(0x00465cd0, dead);
    }
    u32 bitmap = *P<u32>(self + 0x52484);
    if (bitmap) {
        s32 tiles = (s32)*P<s16>(self + 0x3e) * (s32)*P<s16>(self + 0x40);
        memset(P<u8>(bitmap).n(), 0, (u32)(tiles / 8 + 1));
    }
    call_this(0x0044e2d0, 0x004a98b0u);
    // STAND-IN: 33 empty blocks with no effect. They move the file-global operand-order
    // keys so the next function, 00456700, gets the original's code in this context.
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
    { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } }
}
DECOMP_THISCALL(0x00456150, ScreenUpdates_Flush);
static const u32 IntersectRect = 0x0047726c;


// DECOMP_SYMBOLS 5: STAND-IN, register choices of 00456700 with the game calls named (the names and functions before it set them)
// 00456700: draws the world into a screen rectangle (self is the screen-update
// manager 004AAD08), tile by tile for the 16 x 16 tiles marked for redraw. For
// each tile, layer by layer up to the cell's top layer (signed byte at +38h of
// the 64-byte cell record, at least 2), the cell's object on that layer (slot
// from +1Ch; only inside the 82 x 66 grid) draws itself (method 2Ch) and, if
// its frame has an overlay, its overlay (method 30h). In display mode 3 the
// trains, panels and the station master's picture list are woven in: on layer
// 0 the trains' parts (0044e2e0 of 004A98B0) and 00485448's items, in that
// order when the ground object's packed value (00446030 of its image's +4) is
// 3, else the other way round; on layer 1 the trains' parts and 004FD220's
// second list. Then the overlays on top: 004FD220's first and third lists, the
// toolbox, the 004A9EF0 window, 004852A0 when shown, and the pointer (while
// 00485328 is clear). Finally, where the rectangle meets the panel rectangle
// (0048538C) while 00485328 is set, the panel is drawn with the back buffer
// unlocked (0042d280, 0042d3a0), and the pointer is told (00411d10) when the
// rectangle meets the cursor area (004854D0) or the carried object's
// rectangle (004855B0, +8).
// Matches with tx0..ty1 as if/else, not ?: (area's symbol is then numbered before tx0, so `this` ends with
// a lower lifetime number than cellp0 and is reloaded first at the column-loop exit); other forms differ.
static inline bool Mode_Is3() { return G<u32>(0x004851f4) == 3; }
#ifndef __clang__  // context only (VC5): STAND-IN, 84 empty blocks move the file-wide operand-order keys so 00456700 gets the original's operand order in this object (72..96 work)
static void Context_00456700() { { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } }
#endif
static void ScreenUpdates_DrawRect(P<u8> self, Rect area) {
    s32 tx0;
    if (area.left < 0) tx0 = -1; else tx0 = area.left >> 4;
    s32 tx1;
    if (area.right < 0) tx1 = -1; else tx1 = area.right >> 4;
    s32 ty0;
    if (area.top < 0) ty0 = -1; else ty0 = area.top >> 4;
    s32 ty1;
    if (area.bottom < 0) ty1 = -1; else ty1 = area.bottom >> 4;
    s16 y = (s16)ty0;
    if (y < (s16)ty1) {
    s32 yi = y;
    s32 t = y * 16; u32 rc = (s16)tx0 * 65 + yi;
    do {
        u32 cell = rc;
        for (s16 x = (s16)tx0; x < (s16)tx1; cell += 65, x++) {
            s16 w = G<s16>(0x004aad46);
            u32 bit = (u32)(w * yi + x);
            if (!(*P<u8>(G<u32>(0x004fd18c) + (bit >> 3)) & G<u8>(0x0047f108 + (bit & 7)))) continue;
            Rect tile;
            tile.left = x * 16;
            tile.top = t;
            tile.right = x * 16 + 16;
            tile.bottom = t + 16;
            s8 layers = *P<s8>(self + (cell + 2) * 64);
            if (layers <= 2) layers = 2;
            s8 layer;
            for (layer = 0; layer <= layers; layer++) {
                u32 obj;
                if (x >= 0 && x <= 0x51 && y >= 0 && y <= 0x41) obj = P<u32>(self + 0x64)[(x * 65 + yi) * 16 + layer];
                else obj = 0;
                if (obj) call_virtual(obj, 0x2c, tile, 0u, 0u);
                if (Mode_Is3()) {
                    switch (layer) {
                    case 1:
                        call_this(0x0044e2e0, 0x004a98b0u, tile, (s16)layer);
                        call_this(0x00423e80, 0x004fd220u, tile, 1u);
                        break;
                    case 0: {
                        if (obj && (u8)rt_call(0x00446030, *P<u32>(*P<u32>(obj + 0x40) + 4)) == 3) {
                            call_this(0x0044e2e0, 0x004a98b0u, tile, (s16)layer);
                            call_this(0x004348a0, 0x00485448u, (s16)layer, tile, 0u);
                        } else {
                            call_this(0x004348a0, 0x00485448u, (s16)layer, tile, 0u);
                            call_this(0x0044e2e0, 0x004a98b0u, tile, (s16)layer);
                        }
                        break;
                    }
                    }
                }
                if (obj && *P<u8>(*P<u32>(*P<u32>(obj + 0x40) + 0x20) + *P<u32>(obj + 0x28) * 24 + 0x17) == 1)
                    call_virtual(obj, 0x30, tile, 0u, 0u);
            }
            call_this(0x00423e00, 0x004fd220u, tile, 1u);
            call_this(0x00423f00, 0x004fd220u, tile, 1u);
            call_this(0x00449c00, 0x004aa5b8u, tile, 1u);
            call_this(0x0045a1a0, 0x004a9ef0u, tile, 1u);
            call_this(0x0042d400, 0x004852a0u, tile, 1u);
            if (!G<u8>(0x00485328)) call_this(0x00411c50, 0x004854c8u, tile, 1u);
        }
        y++, rc++, t += 16, yi++;
    } while (y < (s16)ty1);
    }
    u32 rect_arg = PARAM_ADDR(area, 0);
    StackVar<Rect> inter;
    if (call_import(IntersectRect, inter.a, 0x0048538cu, rect_arg) && G<u8>(0x00485328)) {
        if (self[0x52510]) {
            u32 back = G<u32>(0x004fd3c4);
            if (call_iface(back, 0x80, 0u) == 0) self[0x52510] = 0;
        }
        call_this(0x0042d280, 0x004852a0u, *P<Rect>(inter.a));
        call_this(0x0042d3a0, 0x004852a0u, *P<Rect>(inter.a));
        if (!self[0x52510]) {
            u32 desc = self + 0x52494;
            mem_set(desc, 0, 0x7c);
            *P<u32>(desc) = 0x7c;
            u32 back = G<u32>(0x004fd3c4);
            if (call_iface(back, 0x64, 0u, desc, 0u, 0u) == 0) self[0x52510] = 1;
        }
    }
    if (G<u8>(0x00485328)) {
        if (call_import(IntersectRect, inter.a, 0x004854d0u, rect_arg) != 0 ||
            (G<u32>(0x004855b0) != 0 && call_import(IntersectRect, inter.a, G<u32>(0x004855b0) + 8, rect_arg) != 0))
            call_this(0x00411d10, 0x004854c8u);
    }
}
DECOMP_THISCALL(0x00456700, ScreenUpdates_DrawRect);

static const u32 InflateRect = 0x00477290;

// 00456c60: merges overlapping or touching rectangles of a dirty-rectangle
// list (rectangle, then next at +10h): for each rectangle, every later one
// that meets it after growing by a pixel is joined into it (UnionRect),
// unlinked and freed (00465cd0). True when anything was merged.
// A member function that never uses `this` (its caller passes it): as __stdcall the bytes are the same except
// that C2 then holds every stack access one cycle longer after a call that pops its own arguments, and the
// first load of the copy comes after `mov edx,edi` and `push esi`.
static bool DirtyList_Merge(u32 /*self*/, u32 list) {
    StackBuf tmp(16);
    bool merged = false;
    for (u32 a = list; a; a = *P<u32>(a + 0x10)) {
        u32 prev = a;
        for (u32 b = *P<u32>(a + 0x10); b; prev = b, b = *P<u32>(b + 0x10)) {
            call_import(InflateRect, b, 1u, 1u);
            if (call_import(IntersectRect, tmp.a, a, b)) {
                call_import(InflateRect, b, 0xffffffffu, 0xffffffffu);
                call_import(UnionRect, tmp.a, b, a);
                merged = true;
                *P<Rect>(a) = *P<Rect>(tmp.a);
                *P<u32>(prev + 0x10) = *P<u32>(b + 0x10);
                rt_call(0x00465cd0, b);
                b = prev;
            } else {
                call_import(InflateRect, b, 0xffffffffu, 0xffffffffu);
            }
        }
    }
    return merged;
}
DECOMP_THISCALL(0x00456c60, DirtyList_Merge);

static const u32 OutputDebugStringA = 0x00477090;

// 00456d10: clips a list of dirty rectangles (rectangle, then next at +10h) to
// the screen rectangle 004AAD14. Rectangles that fall outside are logged with
// OutputDebugStringA (0047F124), unlinked (the first one only from its
// successor's point of view: the caller's head pointer isn't changed) and freed
// (00465cd0). The result is what the original leaves in EAX: the last kept
// rectangle's bottom, or the last free's result.
static void DirtyList_ClipToScreen(u32 node) {
    StackBuf clip(16);
    u32 prev = 0;
    while (node) {
        if (call_import(IntersectRect, clip.a, node, 0x004aad14u)) {
            *P<Rect>(node) = *P<Rect>(clip.a);
            leave_eax(*P<u32>(clip.a + 12));
            prev = node;
        } else {
            call_import(OutputDebugStringA, 0x0047f124u);
            u32 dead = node;
            if (prev) *P<u32>(prev + 0x10) = *P<u32>(node + 0x10);
            node = *P<u32>(node + 0x10);
            rt_call(0x00465cd0, dead);
            continue;
        }
        node = *P<u32>(node + 0x10);
    }
}
DECOMP_STDCALL(0x00456d10, DirtyList_ClipToScreen);

struct Pos16 {
    s16 x, y;
};
struct Span16 {  // 00458310's result (the same 4 bytes as a Pos16)
    u16 a, b;
};
#pragma pack(1)
struct FootDef {
    u32 x0;
    s32 id;
    u8 pad8[0x16b - 8];
    u8 w, h;
    u8 pad16d[0x560 - 0x16d];
    u32 count;
    P<s32> wants;
};
#pragma pack()
struct GridObj {
    u8 pad0[0x40];
    P<FootDef> def;
};
struct GridPiece {
    u8 pad0[0x40];
    P<FootDef> def;
    u8 pad44[0x88 - 0x44];
    s16 x, y;
};
struct GridCell_d5 {
    u32 obj;
    u8 pad4[0x3c];
};
struct Grid_d5 {
    u8 pad0[0x48];
    GridCell_d5 cells[1][65];
};

// DECOMP_FUNCS 1: the original compiled other functions first; x lands in ESI with 1 when the game calls are named (the count of functions before it sets its registers)
// 00456d90: whether `piece` fits its neighbors: walks the cells around its footprint (from the
// corner 00458310 gives, the top row, right column, bottom row and left column) against its
// list of wanted neighbor kinds; a wanted kind off the map (004AAD46 x 004AAD48), or a cell whose
// object's kind differs (an empty cell where one is wanted), fails it.
// DECOMP_SYMBOLS 6: STAND-IN, register choices of 00456d90 in this file
static u8 Grid_PieceFits(P<Grid_d5> self, P<GridPiece> piece) {
    u8 ok = 1;
    P<FootDef> def = piece->def;
    Pos16 p;
    {
        p = (Pos16&)call_this<Span16>(0x00458310, piece);
    }
    s16 x1 = def->w + piece->x - 1;
    s16 y1 = def->h + piece->y - 1;
    s16 y = p.y - 1;
    s16 x = p.x;
    u32 i = 0;
    for (; x <= x1 + 1 && i < def->count && ok == 1; i++, x++) {
        s32 want = def->wants[i];
        if (want != -1) {
            if (x < 0 || x >= G<s16>(0x004aad46) || y < 0 || y >= G<s16>(0x004aad48)) {
                ok = 0;
            } else {
                u32 obj = self->cells[x][y].obj;
                if ((obj == 0 && want != 0) || (obj != 0 && want != ((P<GridObj>)obj)->def->id)) ok = 0;
            }
        }
    }
    x--;
    y++;
    for (; y <= y1 + 1 && i < def->count && ok == 1; i++, y++) {
        s32 want = def->wants[i];
        if (want != -1) {
            if (x < 0 || x >= G<s16>(0x004aad46) || y < 0 || y >= G<s16>(0x004aad48)) {
                ok = 0;
            } else {
                u32 obj = self->cells[x][y].obj;
                if ((obj == 0 && want != 0) || (obj != 0 && want != ((P<GridObj>)obj)->def->id)) ok = 0;
            }
        }
    }
    y--;
    x--;
    for (; x >= p.x - 1 && i < def->count && ok == 1; i++, x--) {
        s32 want = def->wants[i];
        if (want != -1) {
            if (x < 0 || x >= G<s16>(0x004aad46) || y < 0 || y >= G<s16>(0x004aad48)) {
                ok = 0;
            } else {
                u32 obj = self->cells[x][y].obj;
                if ((obj == 0 && want != 0) || (obj != 0 && want != ((P<GridObj>)obj)->def->id)) ok = 0;
            }
        }
    }
    x++;
    for (; y >= p.y - 1 && i < def->count && ok == 1; i++, y--) {
        s32 want = def->wants[i];
        if (want != -1) {
            if (x < 0 || x >= G<s16>(0x004aad46) || y < 0 || y >= G<s16>(0x004aad48)) {
                ok = 0;
            } else {
                u32 obj = self->cells[x][y].obj;
                if ((obj == 0 && want != 0) || (obj != 0 && want != ((P<GridObj>)obj)->def->id)) ok = 0;
            }
        }
    }
    return ok;
}
DECOMP_THISCALL(0x00456d90, Grid_PieceFits);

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
struct MapCell {  // 40h bytes per grid cell
    P<MapItem> low[7];
    u8 pad_1c[0x40 - 0x1c];
};
struct MapGrid {  // the grid of cells
    u8 pad_0[0x3e];
    s16 w;  // +3Eh
    s16 h;  // +40h
    u8 pad_42[6];
    MapCell cells[64][65];  // +48h
};
struct MapImage {  // a one-byte-per-cell picture of the grid
    u8 pad_0[0x18];
    P<u8> bits;  // +18h
};

static inline u8 ItemKind(P<MapItem> item) { return item->piece == 0 ? (u8)0 : item->piece->kind; }
static inline u32 ItemId(P<MapItem> item) { return item->piece == 0 ? 0xffffffff : item->piece->id; }
static inline P<MapItem> Map_Item(P<MapGrid> grid, s16 x, s16 y) {
    if (x >= 0 && x <= 0x51 && y >= 0 && y <= 0x41) return grid->cells[x][y].low[0];
    return (u32)0;
}

// 00457080: draws the grid into `image` (0042a850 sizes it to the grid): one byte per cell holding an object:
// 3 for kind 2, 2 for kind 4, 7 for kind 0Ch, 6 for kind 0Dh; kind 3 gives 5, except the cells of pieces
// C1Eh, C20h, C22h, C24h that their own tests leave out.
static u8 Map_Draw(P<MapGrid> self, P<MapImage> image, u32 arg) {
    call_this(0x0042a850, image, (s32)self->w, (s32)self->h, 0u, 0u, arg);
    P<u8> p = image->bits;
    u16 y, x;
    for (y = 0; y < self->h; y++) {
        for (x = 0; x < self->w; p++, x++) {
            if (self->cells[x][y].low[0] == 0) continue;
            P<MapItem> obj = Map_Item(self, x, y);
            switch (ItemKind(obj)) {
            case 3:
                switch (ItemId(obj)) {
                case 0xc24:
                    if (obj->x == x && obj->y == y && !(obj->x + 2 == x && obj->y + 1 == y)) {
                        if (obj->x + 1 == x && obj->y + 2 == y) *p = 5;
                        continue;
                    }
                    break;
                case 0xc22:
                    if (obj->x + 2 == x && obj->y == y && !(obj->x == x && obj->y + 1 == y)) {
                        if (obj->x + 1 == x && obj->y + 2 != 0) *p = 5;
                        continue;
                    }
                    break;
                case 0xc20:
                    if (obj->x == x && obj->y + 2 == y && !(obj->x + 1 == x && obj->y == y)) {
                        if (obj->x + 2 == x && obj->y + 1 != 0) *p = 5;
                        continue;
                    }
                    break;
                case 0xc1e:
                    if (obj->x + 2 == x && obj->y + 2 == y && !(obj->x + 1 == x && obj->y == y)) {
                        if (obj->x == x && obj->y + 1 == y) *p = 5;
                        continue;
                    }
                    break;
                }
                *p = 5;
                break;
            case 2:
                *p = 3;
                break;
            case 4:
                *p = 2;
                break;
            case 0xd:
                *p = 6;
                break;
            case 0xc:
                *p = 7;
                break;
            }
        }
    }
    return 1;
}
DECOMP_THISCALL(0x00457080, Map_Draw);
static const u32 Sleep = 0x004770c4;

// 00457320: clears the flag at +52490h, waits (50 ms naps) while 00461710 on the
// object at 004a9ad0 says it is busy, then stops the two objects at +52488h and +5248Ch.
static void Players_Stop(P<u8> self) {
    *P<u8>(self + 0x52490) = 0;
    while (call_this<bool>(0x00461710, 0x004a9ad0u)) call_import(Sleep, 0x32u);
    if (*P<u32>(self + 0x52488)) call_this(0x0045ce40, *P<u32>(self + 0x52488));
    if (*P<u32>(self + 0x5248c)) call_this(0x0045d1c0, *P<u32>(self + 0x5248c));
}
DECOMP_THISCALL(0x00457320, Players_Stop);

// 00457380: only when the mode (global 004851f4) is 3: starts the two objects at
// +52488h and +5248Ch if they have something set (first word nonzero), then sets the flag at +52490h.
static inline bool ModeIs3() { return G<u32>(0x004851f4) == 3; }
static void Players_Start(P<u8> self) {
    if (ModeIs3()) {
        P<u32> a(*P<u32>(self + 0x52488));
        if (a.a && a[0]) call_this(0x0045d560, a);
        if (ModeIs3()) {
            P<u32> b(*P<u32>(self + 0x5248c));
            if (b.a && b[0]) call_this(0x0045d560, b);
            *P<u8>(self + 0x52490) = 1;
        }
    }
}
DECOMP_THISCALL(0x00457380, Players_Start);

static inline u8 PieceKind_b2(u32 item) { return P<PlacedPiece>(item)->piece == 0 ? (u8)0 : P<PlacedPiece>(item)->piece->kind; }
static inline u32 PieceId(u32 item) { return P<PlacedPiece>(item)->piece == 0 ? 0xffffffff : P<PlacedPiece>(item)->piece->id; }
static inline u32 Grid_Object(P<GridMap> grid, s16 x, s16 y) {
    if (x >= 0 && x <= 0x51 && y >= 0 && y <= 0x41) return grid->cells[x][y].low[0];
    return 0;
}

// 004573e0: counts the sides of `obj` with a neighbor (004579d0 per direction, skipping neighbors whose piece
// 0041f430 accepts, and dropping those that 00457b60 ranks below obj's piece): a side counts when it has a
// neighbor and the next side has one too or the opposite side has none. For `dir` 7 with all four, the
// diagonal cells' objects of kind 0Ch take one off each. Any of the four (diagonal) objects with id C50h
// (first and third) or C52h (second and fourth) makes the answer 1. Returns 0 for no object or when its
// piece is accepted by 0041f430.
static u8 Grid_CountSides(P<GridMap> self, P<PlacedPiece> obj, s16 dir) {
    u32 side[4];
    if (obj == 0) return 0;
    u32 piece = obj->piece;
    if (call_this<u8>(0x0041f430, piece)) return 0;
    for (u8 i = 0; i < 4; i++) {
        side[i] = call_this(0x004579d0, self, obj, i);
        if (side[i] == 0) continue;
        u32 other = P<PlacedPiece>(side[i])->piece;
        while (other != 0 && call_this<u8>(0x0041f430, other)) {
            side[i] = call_this(0x004579d0, self, side[i], i);
            if (side[i] != 0) other = P<PlacedPiece>(side[i])->piece;
            else other = 0;
        }
        if (side[i] != 0 && call_this<s32>(0x00457b60, self, piece, other) < 0) side[i] = 0;
    }
    u8 count = 0;
    for (u8 j = 0; j < 4; j++) {
        if (side[j] != 0 && (side[(j + 1) & 3] != 0 || side[(j - 2) & 3] == 0)) count++;
    }
    if (dir == 7 && count == 4) {
        side[0] = Grid_Object(self, obj->x - 1, obj->y - 1);
        side[1] = Grid_Object(self, obj->x - 1, obj->y + 1);
        side[2] = Grid_Object(self, obj->x + 1, obj->y - 1);
        side[3] = Grid_Object(self, obj->x + 1, obj->y + 1);
        for (u8 j = 0; j < 4; j++) {
            if (side[j] != 0 && PieceKind_b2(side[j]) == 0xc) count--;
        }
    }
    if ((side[0] != 0 && PieceId(side[0]) == 0xc50) || (side[1] != 0 && PieceId(side[1]) == 0xc52) ||
        (side[2] != 0 && PieceId(side[2]) == 0xc50) || (side[3] != 0 && PieceId(side[3]) == 0xc52))
        count = 1;
    return count;
}
DECOMP_THISCALL(0x004573e0, Grid_CountSides);

struct Kind457 { u32 pad0; s32 id; };            // a record whose +4 is a kind id
struct Cell457 { u8 pad[0x40]; P<Kind457> kind; };   // a grid object: +40h is its kind record

// 004576b0: counts (and tests) the four neighbors of a cell (004579d0 looks one up, skipping those
// of the same kind as 0041f430 says; 00457c20 orders them): true as soon as one of the pairs of
// neighbors has the kind C50h / C52h, else the number that count as connected.
static u8 Cell457_Neighbors(P<u8> self, P<Cell457> cell, s16 /*unused*/) {
    if (cell == 0) return 0;
    u32 start = (u32)cell->kind;
    if (call_this<bool>(0x0041f430, start)) return 0;
    StackBuf nb(16);
    P<u32> found = nb.a;
    s32 i = 0;
    P<u32> slot = found;
    s32 left = 4;
    do {
        P<Cell457> n = (P<Cell457>)call_this(0x004579d0, self, cell, i);
        *slot = n;
        if (n != 0) {
            u32 k = n->kind;
            while (k != 0 && call_this<bool>(0x0041f430, k)) {
                n = (P<Cell457>)call_this(0x004579d0, self, *slot, i);
                *slot = n;
                if (n != 0)
                    k = n->kind;
                else
                    k = 0;
            }
            if (*slot != 0 && (s32)call_this(0x00457c20, self, start, k) < 0) *slot = 0;
        }
        i++;
        slot++;
        left--;
    } while (left != 0);
    u8 count = 0;
    s32 j = 0;
    slot = found;
    left = 4;
    do {
        if (*slot != 0 && (found[(j + 1) & 3] != 0 || found[(j - 2) & 3] == 0)) count++;
        j++;
        slot++;
        left--;
    } while (left != 0);
    s32 id;
    if (found[0] != 0) {
        if (P<Cell457>(found[0])->kind == 0)
            id = -1;
        else
            id = P<Cell457>(found[0])->kind->id;
        if (id == 0xc50) return 1;
    }
    if (found[1] != 0) {
        if (P<Cell457>(found[1])->kind == 0)
            id = -1;
        else
            id = P<Cell457>(found[1])->kind->id;
        if (id == 0xc52) return 1;
    }
    if (found[2] != 0) {
        if (P<Cell457>(found[2])->kind == 0)
            id = -1;
        else
            id = P<Cell457>(found[2])->kind->id;
        if (id == 0xc50) return 1;
    }
    if (found[3] == 0) return count;
    if (P<Cell457>(found[3])->kind == 0)
        id = -1;
    else
        id = P<Cell457>(found[3])->kind->id;
    if (id == 0xc52) return 1;
    return count;
}
DECOMP_THISCALL(0x004576b0, Cell457_Neighbors);

// 00457830: for each of the 4 directions, finds the nearest neighbors of `obj`
// (found by 004579d0, then followed while the object's value at +E4h is negative):
// stores the last usable one in obj's slot (+C4h + 4*i) and the sum of the
// distances (00457b60) in the slot at +D4h + 4*i.
static void Neighbors_Scan(P<u8> self, P<u8> obj) {
    if (obj.a) {
        P<u8> rec(*P<u32>(obj + 0x40));
        s32 dir = 0;
        P<s32> slot(obj + 0xd4);
        s32 left = 4;
        do {
            slot[-4] = 0;
            slot[0] = 0;
            P<u8> other = call_this(0x004579d0, self, obj, dir);
            if (other.a) {
                while (true) {
                    P<u8> otherRec(*P<u32>(other + 0x40));
                    s32 dist = call_this(0x00457b60, self, rec, otherRec);
                    if (dist < 0) break;
                    if (!call_this<bool>(0x0041f430, otherRec)) slot[-4] = other.a;
                    slot[0] += dist;
                    if (*P<s32>(other + 0xe4) >= 0) break;
                    other = call_this(0x004579d0, self, other, dir);
                    if (!other.a) break;
                }
            }
            dir++;
            slot++;
            left--;
        } while (left != 0);
    }
}
DECOMP_THISCALL(0x00457830, Neighbors_Scan);

// 00457900: for each of the 4 directions, finds the nearest neighbors of `obj`
// (found by 004579d0, then followed while the object's value at +108h is negative):
// stores the last usable one in obj's slot (+E8h + 4*i) and the sum of the
// distances (00457c20) in the slot at +F8h + 4*i.
static void Neighbors_Scan2(P<u8> self, P<u8> obj) {
    if (obj.a) {
        P<u8> rec(*P<u32>(obj + 0x40));
        s32 dir = 0;
        P<s32> slot(obj + 0xf8);
        s32 left = 4;
        do {
            slot[-4] = 0;
            slot[0] = 0;
            P<u8> other = call_this(0x004579d0, self, obj, dir);
            if (other.a) {
                while (true) {
                    P<u8> otherRec(*P<u32>(other + 0x40));
                    s32 dist = call_this(0x00457c20, self, rec, otherRec);
                    if (dist < 0) break;
                    if (!call_this<bool>(0x0041f430, otherRec)) slot[-4] = other.a;
                    slot[0] += dist;
                    if (*P<s32>(other + 0x108) >= 0) break;
                    other = call_this(0x004579d0, self, other, dir);
                    if (!other.a) break;
                }
            }
            dir++;
            slot++;
            left--;
        } while (left != 0);
    }
}
DECOMP_THISCALL(0x00457900, Neighbors_Scan2);

struct GridRec {
    u8 pad_0[0x5fc];
    s32 ends[4][2];         // +5FC: per direction
};
struct GridObj_y2 {
    u8 pad_0[0x40];
    P<GridRec> rec;         // +40
};
struct Grid_y2 {
    u8 pad_0[0x48];
    u32 cells[0x52][0x41][0x10];   // +48: 82 x 65 cells of 40h bytes, the object first
};
// The object in grid cell (x, y), 0 outside the 82 x 65 grid.
static inline u32 Grid_CellAt(P<Grid_y2> self, s16 x, s16 y) {
    if (x < 0 || x > 0x51 || y < 0 || y > 0x41) return 0;
    return self->cells[x][y][0];
}
// 004579d0: the neighbor of `obj` in direction `dir` (0 left, 1 down, 2 right, 3 up) on the 82 x 65
// grid of cells (64 bytes each from +48h): none when obj has no record (+40h) or no position for that
// direction, or when the cell is outside the grid, or when the distance (0045c7a0) to the cell's
// record is over 17. The tests nest and `return 0` ends the function: VC5 then puts the `return cell`
// exit first and the shared return-0 epilogue last, as the original has them.
static u32 Grid_Neighbor(P<Grid_y2> self, P<GridObj_y2> obj, s32 dir) {
    u32 cell = 0;
    P<GridRec> rec = obj->rec;
    s32 empty;
    Point at;
    s16 cx;
    s16 cy;
    if (rec != 0u) {
        empty = rec->ends[dir][0] == 0 && rec->ends[dir][1] == 0;
        if (!(u8)empty) {
            at = call_this<Point>(0x00458350, obj, dir);
            cx = at.x < 0 ? -1 : (s16)(at.x >> 4);
            cy = at.y < 0 ? -1 : (s16)(at.y >> 4);
            switch (dir) {
            case 0: cell = Grid_CellAt(self, cx - 1, cy); break;
            case 1: cell = Grid_CellAt(self, cx, cy + 1); break;
            case 2: cell = Grid_CellAt(self, cx + 1, cy); break;
            case 3: cell = Grid_CellAt(self, cx, cy - 1); break;
            }
            if (cell == 0 || P<GridObj_y2>(cell)->rec == 0u
                || call_fn<s32>(0x0045c7a0, at, call_this<Point>(0x00458350, cell, (dir - 2) & 3)) <= 0x11)
                return cell;
        }
    }
    return 0;
}
DECOMP_THISCALL(0x004579d0, Grid_Neighbor);

// 00457b60: how two neighboring pieces connect (by kind, byte at +8): two of
// kind 0Ch give 50; two of kind 3 give 10; kind 3 next to 0Ch gives 10 when
// the kind-3 piece passes 0044bd50, or passes 0044bd90 while the 0Ch piece's id
// (+4) is at least 3011h. Otherwise -1.
static s32 Piece_ConnectCost(P<u8> a, P<u8> b) {
    s32 r = -1;
    u16 ka = a[8], kb = b[8];
    if (ka == 0x0c && kb == ka) {
        r = 50;
    } else if (ka == 3 && kb == ka) {
        r = 10;
    } else if (ka == 0x0c && kb == 3) {
        if (call_this<bool>(0x0044bd90, b) && *P<s32>(a + 4) >= 0x3011) r = 10;
        if (call_this<bool>(0x0044bd50, b)) r = 10;
    } else if (ka == 3 && kb == 0x0c) {
        if (call_this<bool>(0x0044bd90, a) && *P<s32>(b + 4) >= 0x3011) r = 10;
        if (call_this<bool>(0x0044bd50, a)) r = 10;
    }
    return r;
}
DECOMP_STDCALL(0x00457b60, Piece_ConnectCost);

// 00457c20: whether piece a can join piece b, by kinds (byte at +8): 100 yes,
// -1 no. b of kind 3: when b passes 0044bd70 and a is kind 0Dh. b of kind 0Ch:
// when b passes 0041f430 and a is kind 0Dh, or kind 0Ch and passes 0041f430
// too. b of kind 0Dh: a of kind 0Ch or 0Dh, or of kind 3 passing 0044bd70.
static s32 Piece_CanJoin(P<u8> a, P<u8> b) {
    u16 ka = a[8];
    switch (b[8]) {
        case 3:
            if (!call_this<bool>(0x0044bd70, b)) return -1;
            switch (ka) {
                case 0x0c: return -1;
                case 0x0d: return 100;
            }
            return -1;
        case 0x0c:
            if (!call_this<bool>(0x0041f430, b)) return -1;
            switch (ka) {
                case 0x0c: return call_this<bool>(0x0041f430, a) ? 100 : -1;
                case 0x0d: return 100;
            }
            return -1;
        case 0x0d:
            switch (ka) {
                case 3: return call_this<bool>(0x0044bd70, a) ? 100 : -1;
                case 0x0c: return 100;
                case 0x0d: return 100;
            }
            return -1;
    }
    return -1;
}
DECOMP_STDCALL(0x00457c20, Piece_CanJoin);
// An item on the 82 x 66 grid at 004AAD08 (first layer at +48h, 40h bytes per cell).
struct NearItem {
    u8 pad0[0x40];
    P<u8> def;      // +40: its definition; kind byte at +8
    u8 pad44[0x4c - 0x44];
    s32 x;          // +4C
    s32 y;          // +50
};
// The grid object (width and height in cells at +3Eh, +40h).
struct NearGrid {
    u8 pad0[0x3e];
    s16 width;      // +3E
    s16 height;     // +40
};
// The item in cell (x, y) of the grid at 004AAD08, 0 outside it.
static inline u32 NearGrid_Cell(s16 x, s16 y) {
    if (x < 0 || x > 0x51 || y < 0 || y > 0x41) return 0;
    return *P<u32>(0x004aad50u + ((s32)x * 0x41 + (s32)y) * 0x40);
}
// The item's kind (its definition's byte +8), 0 without a definition.
static inline u8 NearItem_Kind(P<NearItem> item) {
    if (item->def == 0) return 0;
    return item->def[8];
}
// Keeps the item when it is of the kind and nearer to (x, y) than the best so far.
static inline void NearItem_Consider(P<NearItem> item, u16 kind, s32 x, s32 y, s32* best, u32* found) {
    if (item != 0 && (u16)NearItem_Kind(item) == kind) {
        Point at; at.x = x; at.y = y;
        s32 d = call_fn<s32>(0x0045c7a0, *P<Point>(&item->x), at);
        if (d < *best) { *found = item; *best = d; }
    }
}

// DECOMP_FUNCS 3: the original compiled other functions first; the ring counter gets ECX with 2-5 here
// 00457ce0: the item of the given kind nearest to (x, y) (squared distance 0045c7a0), searched
// ring by ring of grid cells around (x, y) out to `range` (in world units, 16 per cell); stops
// after the first ring that has one. 0 when none.
static u32 Grid_FindNearest(P<NearGrid> self, u16 kind, s32 x, s32 y, s32 range) {
    u32 found = 0;
    s32 best = 999999999;
    s16 rings;
    if (range < 0) rings = -1;
    else rings = (s16)(range >> 4);
    Tile16 center;
    if (x < 0) center.x = -1;
    else center.x = (s16)(x >> 4);
    if (y < 0) center.y = -1;
    else center.y = (s16)(y >> 4);
    for (s16 r = 0; r <= rings; r++) {
        if (found != 0) break;
        s16 cx, cy;
        // the top row, left to right
        cx = (s16)(center.x - r > 0 ? center.x - r : 0);
        s32 left = center.x - r;
        s32 top = center.y - r;
        cy = (s16)(top > 0 ? top : 0);
        s32 right = r + center.x;
        for (; cx <= right && cx < self->width; cx++)
            NearItem_Consider((P<NearItem>)NearGrid_Cell(cx, cy), kind, x, y, &best, &found);
        // the right column, downward
        cx = (s16)(right < self->width ? right : self->width);
        cy = (s16)(top + 1 > 0 ? top + 1 : 0);
        s32 bottom = r + center.y;
        for (; cy <= bottom && cy < self->height; cy++)
            NearItem_Consider((P<NearItem>)NearGrid_Cell(cx, cy), kind, x, y, &best, &found);
        // the bottom row, right to left
        s32 last = right - 1;
        cx = (s16)(last < self->width ? last : self->width);
        cy = (s16)(bottom < self->height ? bottom : self->height);
        for (; cx >= left && cx >= 0; cx--)
            NearItem_Consider((P<NearItem>)NearGrid_Cell(cx, cy), kind, x, y, &best, &found);
        // the left column, upward
        cx = (s16)(left > 0 ? left : 0);
        s32 lowest = bottom - 1;
        cy = (s16)(lowest < self->height ? lowest : self->height);
        for (; cy > top && cy >= 0; cy--)
            NearItem_Consider((P<NearItem>)NearGrid_Cell(cx, cy), kind, x, y, &best, &found);
    }
    return found;
}
DECOMP_THISCALL(0x00457ce0, Grid_FindNearest);

struct Setup522 {
    u8 pad0[0x20];
    u32 table;
    u8 pad1[0x14d - 0x24];
    u8 name[1];
    u8 pad2[0x522 - 0x14e];
    u8 count;
};
struct Win4777d0 {
    u32 vtbl;
    u32 kind;
    u8 pad0[0x28 - 8];
    s32 index;
    u8 pad1[0x40 - 0x2c];
    u32 setup;
    u8 pad2[0x58 - 0x44];
    u32 f58;
    u8 pad3[0x88 - 0x5c];
    u16 f88, f8a;
    u8 f8c, f8d, f8e;
    u8 pad4;
    u32 g90[5];
    u32 ga4[5];
    u32 gb8, gbc;
    u8 fc0;
    u8 pad5[3];
    u32 gc4[4];
    u32 gd4[4];
    s32 fe4;
    u32 ge8[4];
    u32 gf8[4];
    s32 f108;
};

// 004580a0: constructor of the window class with vtable 004777D0 (base 00405790 with `arg`, -1, 0,
// 0): kind 3; when the setup object (+40h) exists it picks the start frame (+8Ch) at random from
// 1 to the setup's count (+522h) and clears the position fields, opens the setup's named entry
// (+14Dh, 00405E20) when it has one, takes a random start (+58h, 3Dh values from 004A99B4) when the
// entry for +28h has a non-negative value, and clears the remaining rect fields. The start frame is the
// game's random-range expression (lo 1, hi the count) written out with the count read each time.
static P<Win4777d0> Win4777d0_Construct(P<Win4777d0> self, u32 arg) {
    base_ctor(0x00405790, self, arg, 0xffffffffu, 0u, 0u);
    *P<u32>(self) = 0x004777d0;
    self->kind = 3;
    self->f88 = 0;
    self->f8a = 0;
    if (self->setup != 0) {
        if (P<Setup522>(self->setup)->count > 0)
            self->f8c = (u8)(P<Setup522>(self->setup)->count >= 1 ? (s32)rt_call(0x00466150) % P<Setup522>(self->setup)->count + 1
                                      : (2 - P<Setup522>(self->setup)->count == 0 ? P<Setup522>(self->setup)->count : (s32)rt_call(0x00466150) % (2 - P<Setup522>(self->setup)->count) + P<Setup522>(self->setup)->count));
        else
            self->f8c = 0;
        self->f8d = 0;
        self->f8e = 0;
        self->gbc = 0;
        self->gb8 = 0;
        mem_set(P<u32>(&self->g90[0]), 0, 20);
        mem_set(P<u32>(&self->ga4[0]), 0, 20);
        P<u8> name = P<u8>(&P<Setup522>(self->setup)->name[0]);
        self->fc0 = 1;
        if (*name != 0) call_this(0x00405e20, self, name);
        if (*P<s32>(P<Setup522>(self->setup)->table + self->index * 24 + 8) >= 0)
            self->f58 = (s32)rt_call(0x00466150) % 0x3d + G<u32>(0x004a99b4);
        mem_set(P<u32>(&self->gc4[0]), 0, 16);
        mem_set(P<u32>(&self->gd4[0]), 0, 16);
        self->fe4 = -1;
        mem_set(P<u32>(&self->ge8[0]), 0, 16);
        mem_set(P<u32>(&self->gf8[0]), 0, 16);
        self->f108 = -1;
    }
    return self;
}
DECOMP_CONSTRUCTOR(0x004580a0, Win4777d0_Construct);

// 00458270: destructor of the class with vtable 004777D0: hands each of the five objects at +90h
// (if any) to 00434b60 of 00485448 and clears it, clears the links +90h and +A0h of the five
// objects at +A4h, then runs its base's destructor (00405870).
static void Obj4777d0_Destroy(P<u8> self) {
    *P<u32>(self) = 0x004777d0;
    P<u32> slot = self + 0x90;
    s32 n = 5;
    do {
        if (*slot != 0) {
            call_this(0x00434b60, 0x00485448u, *slot, 1u);
            *slot = 0;
        }
        slot++;
        n--;
    } while (n != 0);
    P<u32> link = self + 0xa4;
    n = 5;
    do {
        if (*link != 0) {
            *P<u32>(*link + 0x90) = 0;
            *P<u32>(*link + 0xa0) = 0;
        }
        link++;
        n--;
    } while (n != 0);
    base_dtor(0x00405870, self);
}
DECOMP_DESTRUCTOR(0x00458270, Obj4777d0_Destroy);

struct SpanRec {
    u8 pad000[0x169];
    u8 first;  // 169
    u8 pad16a[2];
    u8 last;  // 16C
};
struct SpanObj {
    u8 pad00[0x40];
    u32 rec;  // 40
    u8 pad44[0x44];
    u16 a;  // 88
    u16 b;  // 8A
};
// DECOMP_SYMBOLS 309: 00458310 matches at 301-303, 308-311, 316-319 ... names before it
// 00458310: the pair (+88h, +8Ah plus the difference of the bytes at +16Ch and +169h of the record at +40h).
// DECOMP_SYMBOLS 1: STAND-IN, register choices of 00458310 in this file
#ifndef __clang__  // context only (VC5): STAND-IN, 186 empty blocks after 00456700's 84 bring 00458310's keys back (157..221, 2 of every 4)
static void Context_00458310() { { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } { u32 dz = G<u32>(0x004851f4); if (dz == 0) { } } }
#endif
static Span16 Obj_GetSpan(P<SpanObj> self) {
    Span16 pair;
    P<SpanRec> rec = self->rec;
    pair.a = self->a;
    pair.b = (u16)rec->last - (u16)rec->first + self->b;
    return pair;
}
DECOMP_THISCALL(0x00458310, Obj_GetSpan);

// 00458350: the screen position of attachment point i of the object's model
// (model at offset 40h, point table at 5FCh): the object's position plus the
// point's offset, or (-1, -1) when there's no model or no such point. Returns
// a point by hidden pointer, which is also the return value.
// A point with both coordinates -1 stands for none.
static bool Point_IsNone(P<s32> p) {
    return p[0] == -1 && p[1] == -1;
}
static Point Obj_AttachmentPoint(P<s32> self, s32 i) {
    Point r;
    r.x = -1;
    r.y = -1;
    u32 model = (u32)self[0x40 / 4];
    if (!model) return r;
    P<s32> pt(model + 0x5fc + i * 8);
    if (!Point_IsNone(pt)) {
        r.x = (s32)((u32)self[2] + (u32)pt[0]);
        r.y = (s32)((u32)pt[1] + (u32)self[3]);
    }
    return r;
}
DECOMP_THISCALL(0x00458350, Obj_AttachmentPoint);
static const u32 IsRectEmpty = 0x00477268;
static const u32 OffsetRect = 0x00477374;

// 004583c0: fills `out` with the rectangle stored at +61Ch of the record at +40h,
// moved by the object's position (+8, +0Ch). False (and an empty rectangle) when
// there is no output, no record, or the stored rectangle is empty.
static bool Obj_GetBounds(P<u8> self, P<s32> out) {
    P<u8> rec(*P<u32>(self + 0x40));
    if (out.a && rec.a) {
        call_import(SetRectEmpty, out);
        P<s32> stored(rec + 0x61c);
        if (!call_import(IsRectEmpty, stored)) {
            *P<Rect>(out) = *P<Rect>(stored);
            call_import(OffsetRect, out, *P<u32>(self + 8), *P<u32>(self + 0xc));
            return true;
        }
    }
    return false;
}
DECOMP_THISCALL(0x004583c0, Obj_GetBounds);

struct Spawner {  // an object that emits other objects (smoke, animals) into an area of its owner
    u8 pad0[8];
    s32 x;  // +8
    s32 y;  // +0Ch
    u8 pad1[0x18 - 0x10];
    u8 state;  // +18h
    u8 pad2[0x40 - 0x19];
    u32 owner;  // +40h
    u8 pad3[0x4c - 0x44];
    s32 spawn_x;  // +4Ch
    s32 spawn_y;  // +50h
    u8 pad4[0x8c - 0x54];
    u8 slots;  // +8Ch
    u8 emitted;  // +8Dh
    u8 pad5[0x90 - 0x8e];
    u32 items[1];  // +90h
};

// rand() (00466150) from lo to hi; lo itself when the range is empty or reversed.
#define RANDOM_FROM(lo, hi) \
    ((lo) <= (hi) ? ((hi) - (lo) + 1 == 0 ? (lo) : (s32)rt_call(0x00466150) % ((hi) - (lo) + 1) + (lo)) : (lo))
// rand() (00466150) between lo and hi, either way round.
#define RANDOM_BETWEEN(lo, hi) \
    ((lo) <= (hi) ? ((hi) - (lo) + 1 == 0 ? (lo) : (s32)rt_call(0x00466150) % ((hi) - (lo) + 1) + (lo)) \
                  : ((lo) - (hi) + 1 == 0 ? (hi) : (s32)rt_call(0x00466150) % ((lo) - (hi) + 1) + (hi)))

struct Kind {  // an object kind (00446ea0)
    u8 pad0[8];
    u8 type;  // +8
    u8 pad9[0x14 - 9];
    u16 width;  // +14h
    u16 height;  // +16h
    u8 pad18[0x32 - 0x18];
    s16 offset_x;  // +32h
    s16 offset_y;  // +34h
    u8 pad36[0x158 - 0x36];
    u16 count;  // +158h
    u8 pad15a[0x16b - 0x15a];
    u8 limit;  // +16Bh
};

// 004583c0 Obj_GetBounds (an earlier source file), inlined here.
static inline void Spawner_GetBounds(Spawner* self, Rect* out) {
    u32 rec = self->owner;
    if (out != 0 && rec != 0) {
        call_import(SetRectEmpty, P<Rect>(out));
        Rect* stored = P<Rect>(rec + 0x61c).n();
        if (!call_import(IsRectEmpty, P<Rect>(stored))) {
            *out = *stored;
            call_import(OffsetRect, P<Rect>(out), self->x, self->y);
        }
    }
}

// 00458430: emits one object of kind `id` (or one of the owner's five kinds at +524h when id <= 0) into
// the first free slot (+90h, +8Ch slots) while fewer than 100 objects exist (485484h + 485488h): kind 7
// objects go to a random place inside the owner's area (+61Ch, moved by +8/+0Ch) or at +4Ch/+50h less the
// kind's offset, kind 8 objects at +4Ch/+50h; each must accept its place (slot 54h) or is removed again.
// Returns the new object or 0.
// DECOMP_FUNCS 420: functions the original compiled before this one (STAND-IN; 380-476 and 612-700 match)
static u32 Spawner_Emit(P<Spawner> self, s32 id) {
    u32 result = 0;
    if (self->state != 1) return 0;
    if (self->slots == 0) return 0;
    u32 total = G<u32>(0x00485484);
    total += G<u32>(0x00485488);
    if (total < 100) {
        StackBuf area(16);
        Spawner_GetBounds(self.n(), P<Rect>(area.a).n());
        P<Kind> kind;
        s32 n;
        for (n = 0; n < (s32)self->slots; n++) {
            if (self->items[n] == 0) break;
        }
        if (id <= 0) id = *P<s16>(self->owner + 0x524 + (s32)rt_call(0x00466150) % 5 * 2);
        kind = call_this(0x00446ea0, 0x004855e8u, id);
        if (n < (s32)self->slots && kind != 0) {
            if (kind->type == 7 && kind->count < (u16)kind->limit) {
                call_this(0x00449410, 0x0048544cu);
                Rect* r = P<Rect>(area.a).n();
                if (call_import(IsRectEmpty, area.a) != 0) {
                    self->items[n] = call_this(0x004349d0, 0x00485448u, id, self, self->spawn_x - kind->offset_x,
                                    self->spawn_y - kind->offset_y);
                } else if (r->top <= r->bottom - (s32)kind->height) {
                    result = RANDOM_FROM(r->top, r->bottom - (s32)kind->height);
                    self->items[n] = call_this(0x004349d0, 0x00485448u, id, self,
                                    RANDOM_BETWEEN(r->left, r->right - (s32)kind->width), result);
                } else {
                    self->items[n] = call_this(0x004349d0, 0x00485448u, id, self,
                                    RANDOM_BETWEEN(r->left, r->right - (s32)kind->width), r->top);
                }
                if (self->items[n] != 0) {
                    if (!call_virtual<bool>(self->items[n], 0x54, self->spawn_x, self->spawn_y)) {
                        call_this(0x00434b60, 0x00485448u, self->items[n], 0u);
                        self->items[n] = 0;
                    } else {
                        call_virtual(self->items[n], 0x50);
                        self->emitted++;
                    }
                }
                result = self->items[n];
                call_this(0x00449420, 0x0048544cu);
            } else if (call_fn<u8>(0x00446030, id) == 8 && kind->count < (u16)kind->limit) {
                call_this(0x00449410, 0x00485468u);
                self->items[n] = call_this(0x004349d0, 0x00485448u, id, self, self->spawn_x, self->spawn_y);
                if (self->items[n] != 0) {
                    if (!call_virtual<bool>(self->items[n], 0x54, self->spawn_x, self->spawn_y)) {
                        call_this(0x00434b60, 0x00485448u, self->items[n], 0u);
                        self->items[n] = 0;
                    } else {
                        self->emitted++;
                    }
                }
                call_this(0x00449420, 0x00485468u);
                result = self->items[n];
            }
        }
    }
    return result;
}
DECOMP_THISCALL(0x00458430, Spawner_Emit);

// 00458800: calls virtual slot 1Ch with the value at +28h; ignores the result and returns false (EAX keeps the call's upper bytes).
static u8 Obj_CallSlot1c(P<u32> self) {
    call_virtual(self, 0x1c, self[0x28 / 4]);
    return 0;
}
DECOMP_THISCALL(0x00458800, Obj_CallSlot1c);
#pragma intrinsic(abs)
