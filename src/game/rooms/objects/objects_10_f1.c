/* FILE 1 ONLY | game > rooms > objects > objects_10_f1.c */
/* GAME.BIN (File 1 only): the room's grid objects: capacity counter and request tests. */

#include "common.h"
#include "vu0.h"

/* One of the room's extra object slots (gRoomObjects[32], 0x3C bytes): the grid objects. */
typedef struct {
    s8 active;
    u8 unk1[3];
    u16 type;
    u8 unk6[0x12];
    s8 x;
    s8 y;
    u8 dirMask;
    s8 count;
    s8 request;
    u8 direction;
    s8 w;
    s8 d;
    s8 h;
    u8 unk22[2];
    s32 flags;
    u8 unk28[0x14];
} GridObject;

/* The room's grid: size and, from 0x490, one 96-bit row of taken cells per column (gRoomGrid). */
typedef struct {
    f32 pos[3];
    s16 width;
    s16 height;
    u8 pad10[0x490 - 0x10];
    u32 taken[96][3];
} GridDef;

/* Per grid object type (8 bytes, gRoomObjTypes). */
typedef struct {
    s8 shape;
    s8 capacity;
    s8 threshold;
    u8 unk3;
    s8 param4;
    u8 param5;
    u8 unk6[2];
} GridType;

/* Per shape (0x14 bytes, D_006EF480): its height in cells of 50 units at 0x11. */
typedef struct {
    u8 unk0[0x11];
    s8 height;
    u8 unk12[2];
} GridShape;

typedef struct {
    f32 v[4][3];
} GridNormals;

typedef struct {
    s8 v[8][3];
} GridTris;

extern GridObject gRoomObjects[32];
extern GridShape D_006EF480[];
extern GridNormals D_006E58C0;
extern GridTris D_006E58F0;
extern GridNormals D_006E5910;
void *memset(void *p, s32 c, u32 n);
s8 *resolve_room_grid_object_rotated(GridObject *g);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s8 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void Coll_AddObjectTriangle(f32 *a, f32 *b, f32 *c, f32 *n);
extern GridType gRoomObjTypes[];
extern GridDef gRoomGrid;
s8 RoomObj_AtCell(s8 x, s8 y);

/* Adds one to a room grid object's count while it is below its type's capacity.
   File 1 only. */
void increment_room_grid_object_capacity(u8 id) {
    GridObject *g = &gRoomObjects[id & 0x1F];

    if (g->active != 0 && g->count < gRoomObjTypes[g->type].capacity) {
        g->count++;
    }
}

/* Takes one off a room grid object's count while it is above zero.
   File 1 only. */
void decrement_room_grid_object_capacity(u8 id) {
    GridObject *g = &gRoomObjects[id & 0x1F];

    if (g->active != 0 && g->count > 0) {
        g->count--;
    }
}

/* Tells whether a room grid object is active, not changing and below its type's capacity.
   File 1 only. */
s32 test_room_grid_object_counter_below_capacity_and_not_transitioning_candidate(u8 id) {
    GridObject *g = &gRoomObjects[id & 0x1F];

    if (g->active == 0) {
        return 0;
    }
    if (g->flags & 2) {
        return 0;
    }
    return g->count < gRoomObjTypes[g->type].capacity;
}

/* Whether the grid object in slot id can move one cell towards dir (1 +y, 2 +x, 4 -y, 8 -x): the strip of mask
   cells it would enter is free and no other object takes the matching real cells.
   File 1 only. */
s32 test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate(s32 id, s32 dir);
#ifdef NON_MATCHING   /* same behaviour, 272 against 256 instructions: the early returns put the epilogue load in the branch delay slot, the slot address and id mask use other registers */
s32 test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate(s32 id, s32 dir) {
    GridObject *s = &gRoomObjects[(u8)id & 0x1F];
    s8 px;
    s8 py;
    s8 edge;
    s8 c;
    s32 n;

    if (s == 0 || s->active == 0) {
        return 0;
    }
    if (s->x < 0 || s->x >= gRoomGrid.width) {
        return 0;
    }
    if (s->y < 0 || s->y >= gRoomGrid.height) {
        return 0;
    }
    px = s->x + 1;
    py = s->y + 1;
    switch ((u8)dir) {
    case 2:
        edge = px + s->w;
        c = py;
        for (n = 0; n < s->h; n++, c++) {
            if (gRoomGrid.taken[edge][c >> 5] & (1 << (c & 0x1F))) {
                return 0;
            }
            if (RoomObj_AtCell(edge - 1, c - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 1:
        edge = py + s->h;
        c = px;
        for (n = 0; n < s->w; n++, c++) {
            if (gRoomGrid.taken[c][edge >> 5] & (1 << (edge & 0x1F))) {
                return 0;
            }
            if (RoomObj_AtCell(c - 1, edge - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 8:
        edge = px - 1;
        c = py;
        for (n = 0; n < s->h; n++, c++) {
            if (gRoomGrid.taken[edge][c >> 5] & (1 << (c & 0x1F))) {
                return 0;
            }
            if (RoomObj_AtCell(edge - 1, c - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 4:
        edge = py - 1;
        c = px;
        for (n = 0; n < s->w; n++, c++) {
            if (gRoomGrid.taken[c][edge >> 5] & (1 << (edge & 0x1F))) {
                return 0;
            }
            if (RoomObj_AtCell(c - 1, edge - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    default:
        return 0;
    }
}
#endif

/* Slot s's box (its cells, at least 300 units high unless it has side areas) as collision
   walls; a side with something within 90 units in front of it is pushed out by that much.
   File 1 only. */
void RoomObj_AddCollision(GridObject *s);
#ifdef NON_MATCHING   /* 345 against 342 instructions: the original keeps the slot pointer in a2 across the call to resolve_room_grid_object_rotated and keeps the corner offsets (i*12, wrapped i+2 and i+3) plus &c[1], &c[2] in s registers (six saved registers, frame 0x1E0); here fewer registers are saved and the frame is 0x1B0 */
void RoomObj_AddCollision(GridObject *s) {
    s32 hit;
    f32 c[3];
    f32 to[3];
    f32 dir[3];
    f32 box[8][3];
    f32 offs[8][3];
    GridNormals nrm = D_006E58C0;
    GridTris tris = D_006E58F0;
    GridNormals dirs = D_006E5910;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 z0;
    f32 z1;
    s8 *r;
    s32 i;
    s32 j;
    s32 k;

    if (s->flags & 4) {
        x0 = gRoomGrid.pos[0] + 50.0f * s->x;
        x1 = gRoomGrid.pos[0] + 50.0f * (s->x + s->w);
        y0 = gRoomGrid.pos[1];
        y1 = gRoomGrid.pos[1] + 50.0f * s->d;
        z0 = gRoomGrid.pos[2] + 50.0f * s->y;
        z1 = gRoomGrid.pos[2] + 50.0f * (s->y + s->h);
    } else {
        r = resolve_room_grid_object_rotated(s);
        x0 = gRoomGrid.pos[0] + 50.0f * (s->x + r[0]);
        x1 = gRoomGrid.pos[0] + 50.0f * (s->x + r[2]);
        y0 = gRoomGrid.pos[1];
        y1 = gRoomGrid.pos[1] + 50.0f * D_006EF480[gRoomObjTypes[s->type].shape].height;
        z0 = gRoomGrid.pos[2] + 50.0f * (s->y + r[1]);
        z1 = gRoomGrid.pos[2] + 50.0f * (s->y + r[3]);
    }
    if (gRoomObjTypes[s->type].capacity <= 0 && y1 - y0 < 300.0f) {
        y1 = 300.0f + y0;
    }
    box[0][0] = x0;
    box[0][1] = y1;
    box[0][2] = z0;
    box[1][0] = x0;
    box[1][1] = y0;
    box[1][2] = z0;
    box[2][0] = x0;
    box[2][1] = y1;
    box[2][2] = z1;
    box[3][0] = x0;
    box[3][1] = y0;
    box[3][2] = z1;
    box[4][0] = x1;
    box[4][1] = y1;
    box[4][2] = z1;
    box[5][0] = x1;
    box[5][1] = y0;
    box[5][2] = z1;
    box[6][0] = x1;
    box[6][1] = y1;
    box[6][2] = z0;
    box[7][0] = x1;
    box[7][1] = y0;
    box[7][2] = z0;
    memset(offs, 0, sizeof(offs));
    for (i = 0; i < 8; i += 2) {
        j = (i + 2) & 7;
        k = (i + 3) & 7;
        c[0] = (box[k][0] + (box[j][0] + (box[i][0] + box[i + 1][0]))) / 4.0f;
        c[1] = (box[k][1] + (box[j][1] + (box[i][1] + box[i + 1][1]))) / 4.0f;
        c[2] = (box[k][2] + (box[j][2] + (box[i][2] + box[i + 1][2]))) / 4.0f;
        Vec3_Scale(dir, dirs.v[i / 2], 90.0f);
        func_003404F0(to, c, dir);
        if (Coll_IsBlockedOnGrid0(c, to, 0x4FFFF, 0, &hit)) {
            func_003404F0(offs[i], offs[i], dir);
            func_003404F0(offs[i + 1], offs[i + 1], dir);
            func_003404F0(offs[j], offs[j], dir);
            func_003404F0(offs[k], offs[k], dir);
        }
    }
    for (i = 0; i < 8; i++) {
        func_003404F0(box[i], box[i], offs[i]);
    }
    for (i = 0; i < 8; i++) {
        Coll_AddObjectTriangle(box[tris.v[i][0]], box[tris.v[i][1]], box[tris.v[i][2]], nrm.v[i / 2]);
    }
}
#endif
