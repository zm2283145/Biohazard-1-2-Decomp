// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | game > rooms > objects > objects.c */
/* GAME.BIN: the room's four light sets (made lights by script ops), and the room objects' places
   on their grid: their things, areas, collision and pushing. */

#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"
#include "thing.h"
#include "roomslot.h"
#include "vu0.h"

/* Another room data block (kind unknown yet): a position, two 0x480-byte tables and eight
   switchable entries. */
typedef struct {
    f32 pos[3];         /* 0x000 */
    s32 unkC;           /* 0x00C */
    s32 unk10;          /* 0x010 */
    u8 a[0x480];        /* 0x014 */
    u8 b[0x480];        /* 0x494 */
    u32 flags[8];       /* 0x914: bit 0 on, bits 16-22 and 24-30 */
} RoomExtraDef;

typedef struct {
    f32 pos[3];         /* 0x000 */
    s16 unkC;           /* 0x00C */
    s16 unkE;           /* 0x00E */
    u8 a[0x480];        /* 0x010 */
    u8 b[0x480];        /* 0x490 */
    struct {
        u8 on;
        u8 x;
        u8 y;
        s8 unk3;
    } e[8];             /* 0x910 */
} RoomExtra;

typedef struct {
    s8 shape;
    s8 unk1;            /* 0x1: (> 0) it has side areas (build_room_grid_object_pair_of_offset_quads_candidate) */
    s8 unk2;            /* 0x2: (> 0) it has an area of its own */
    u8 unk3[5];
} PlaceKind;

typedef struct {
    f32 v[3];
} SlotVec3;

typedef struct {
    f32 v[4][3];
} SlotNormals;

typedef struct {
    s8 v[8][3];
} SlotTris;
extern PlaceKind gRoomObjTypes[];
extern PlaceShape D_006EF480[];
extern u32 D_00711080[4][96][3];   /* per floor: the grid's taken cells, 96 x 96 bits */
extern s8 D_0023AE60[4];        /* the floors */
extern u8 D_003967B0[8][4];
extern s8 gRoomObjectsActive;
extern RoomExtraSlot gRoomObjects[32];
#define N_ROOM_OBJECTS VER(32, 16) /* File 2 keeps 16 room objects */
extern RoomExtra gRoomGrid;
extern SlotNormals D_006E58C0;  /* the sides' normals */
extern SlotTris D_006E58F0;     /* the sides' triangles (corner numbers) */
extern SlotNormals D_006E5910;  /* the sides' outward directions */

/* A placed thing's item update: once pushed long enough it moves a cell the way it is pushed
   and its areas follow. */
extern u8 D_0023BF44;

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);

SlotDirs D_006E5800 = { { { -0.5f, -0.5f }, { -0.5f, 0.5f }, { 0.5f, 0.5f }, { 0.5f, -0.5f } } };

#ifndef VERSION_F2
SlotNormals D_006E58C0 = {
    { { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 1.0f } },
};

SlotTris D_006E58F0 = {
    { { 0, 1, 2 }, { 2, 3, 1 }, { 4, 5, 6 }, { 6, 5, 7 }, { 0, 1, 7 }, { 6, 7, 0 }, { 2, 3, 4 }, { 4, 5, 3 } },
};

SlotNormals D_006E5910 = {
    { { -1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f } },
};
#endif

/* The four corner points of slot s's own area: its size (w x h cells) turned by its heading, 10 units larger.
   Both games. */
void RoomObj_GetAreaCorners(RoomExtraSlot *s, s32 (*out)[2]) {
    f32 m[16];
    SlotDirs dirs = D_006E5800;
    f32 v[3];
    f32 c[3];
    f32 w;
    f32 d;
    s32 i;

    if (s == NULL || s->used == 0) {
        return;
    }
    w = 50.0f * s->w;
    d = 50.0f * s->h;
    RoomObj_GetPos(c, s);
    for (i = 0; i < 4; i++) {
        func_00340310(0, s->dir << 14, 0, m);
        v[0] = w * dirs.v[i][0];
        v[1] = 0.0f;
        v[2] = d * dirs.v[i][1];
        flvecApplyMat33_2(v, m);
        out[i][0] = c[0] + v[0] + 10.0f * dirs.v[i][0];
        out[i][1] = c[2] + v[2] + 10.0f * dirs.v[i][1];
    }
}

s32 Zone_Free();
s32 create_active_type81_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top);
s32 create_active_type82_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top, s32 side);
s32 create_active_type83_proxy(ItemObj *o, s32 (*c)[2], s32 bottom, s32 top);
void build_room_grid_object_pair_of_offset_quads_candidate(RoomExtraSlot *s, s32 (*a)[2], s32 (*b)[2]);
void build_grid_object_quad(RoomExtraSlot *s, s32 (*c)[2]);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s8 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void Coll_AddObjectTriangle(f32 *a, f32 *b, f32 *c, f32 *n);
void RoomObj_AddCollision(RoomExtraSlot *s);

/* With D_0023BF54: when a slot is for this room, takes d (and sets gRoomObjectsActive).
   Both games. */
void RoomObj_LoadGrid(RoomExtraDef *d) {
    s32 i;
    RoomExtraSlot *s;
    s32 j;
    u16 room;

    if (D_0023BF54 != 0) {
        room = gOptions.room;
        for (s = gRoomObjects, i = 0; i < N_ROOM_OBJECTS; i++, s++) {
            if (s->used != 0 && s->room == room) {
                *(Vec3 *)gRoomGrid.pos = *(Vec3 *)d->pos;
                gRoomGrid.unkC = d->unkC;
                gRoomGrid.unkE = d->unk10;
                memcpy(gRoomGrid.a, d->a, sizeof(d->a));
                memcpy(gRoomGrid.b, d->b, sizeof(d->b));
                for (j = 0; j < 8; j++) {
                    if (d->flags[j] & 1) {
                        gRoomGrid.e[j].on = 1;
                        gRoomGrid.e[j].x = (d->flags[j] >> 16) & 0x7F;
                        gRoomGrid.e[j].y = (d->flags[j] >> 24) & 0x7F;
                    }
                    gRoomGrid.e[j].unk3 = -1;
                }
                gRoomObjectsActive = 1;
                break;
            }
        }
        RoomObj_BuildBlockedGrid();
    }
}

/* The cells (x0, y0, x1, y1) slot s takes for its turn. (Static: its callers keep values in
   a/t registers across it, which only a static callee gives. zombie_go_to_target_f2.c's callers, from the same
   original file, use their own copy.)
   File 1 only. */
static s8 *resolve_room_grid_object_rotated(RoomExtraSlot *s) {
    return D_006EF480[gRoomObjTypes[s->kind].shape].rect[s->dir & 3];
}

/* Where slot s's thing stands: the room's origin plus its cells (50 units each), centred on
   what it takes up.
   Both games. */
void RoomObj_GetPos(f32 *out, RoomExtraSlot *s);
#ifndef VERSION_F2
void RoomObj_GetPos(f32 *out, RoomExtraSlot *s) {
    s8 *r;

    if (s == NULL || s->used == 0) {
        return;
    }
    if (out == NULL) {
        return;
    }
    *(SlotVec3 *)out = *(SlotVec3 *)gRoomGrid.pos;
    out[0] += 50.0f * s->x;
    out[2] += 50.0f * s->y;
#ifdef VERSION_F2
    /* File 2's objects always use their own size. */
    out[0] += 0.5f * (50.0f * s->w);
    out[2] += 0.5f * (50.0f * s->h);
#else
    if (s->flags & 4) {
        out[0] += 0.5f * (50.0f * s->w);
        out[2] += 0.5f * (50.0f * s->h);
    } else {
        r = resolve_room_grid_object_rotated(s);
        out[0] += 0.5f * (50.0f * (r[0] + r[2]));
        out[2] += 0.5f * (50.0f * (r[1] + r[3]));
    }
#endif
}
#endif

/* Puts slot s (and its thing) where it stands.
   File 1 only. */
void RoomObj_UpdatePos(RoomExtraSlot *s) {
    f32 p[3];

    if (s == NULL || s->used == 0) {
        return;
    }
    RoomObj_GetPos(p, s);
    *(SlotVec3 *)s->pos = *(SlotVec3 *)p;
    if (s->obj != NULL) {
        *(SlotVec3 *)s->obj->pos = *(SlotVec3 *)p;
        query_floor_height_and_return_class_with_local_scratch_candidate(s->pos, s->obj->unk241, 0xFF);
    }
    if (s->unk2C != 0) {
        RoomObj_GetAreaCorners(s, (s32 (*)[2])s->unk2C);
    }
}

/* (Re)makes slot s's areas: its own, its sides and its top, by its kind.
   File 1 only. */
void RoomObj_MakeAreas(RoomExtraSlot *s) {
    s32 c[4][2];
    s32 b[4][2];
    s32 y;
    s32 top;
    s8 shape;

    if (s == NULL || s->obj == NULL) {
        return;
    }
    shape = gRoomObjTypes[s->kind].shape;
    if (shape == 7) {
        return;
    }
    y = s->obj->pos[1];
    top = y + D_006EF480[shape].height * 50 - 1;
    if (gRoomObjTypes[s->kind].unk2 > 0 && (s->sides & 0xF)) {
        RoomObj_GetAreaCorners(s, c);
        if (s->unk2C != 0) {
            Zone_Free(s->unk2C);
        }
        s->unk2C = create_active_type81_proxy(s->obj, c, y, top);
    }
    if (gRoomObjTypes[s->kind].unk1 > 0) {
        build_room_grid_object_pair_of_offset_quads_candidate(s, c, b);
        if (s->unk30 != 0) {
            Zone_Free(s->unk30);
        }
        if (s->unk34 != 0) {
            Zone_Free(s->unk34);
        }
        s->unk30 = create_active_type82_proxy(s->obj, c, y, top, 0);
        s->unk34 = create_active_type82_proxy(s->obj, b, y, top, 1);
        build_grid_object_quad(s, c);
        if (s->unk38 != 0) {
            Zone_Free(s->unk38);
        }
        s->unk38 = create_active_type83_proxy(s->obj, c, top, top + 50);
    }
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Slot s's box (its cells, at least 300 units high unless it has side areas) as collision
   walls; a side with something within 90 units in front of it is pushed out by that much.
   File 1 only. */
void RoomObj_AddCollision(RoomExtraSlot *s) {
    f32 c[3];
    f32 to[3];
    f32 dir[3];
    s32 hit;
    f32 box[8][3];
    f32 offs[8][3];
    SlotNormals nrm = D_006E58C0;
    SlotTris tris = D_006E58F0;
    SlotNormals dirs = D_006E5910;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 z0;
    f32 z1;
    s8 *r;
    s32 i;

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
        y1 = gRoomGrid.pos[1] + 50.0f * D_006EF480[gRoomObjTypes[s->kind].shape].height;
        z0 = gRoomGrid.pos[2] + 50.0f * (s->y + r[1]);
        z1 = gRoomGrid.pos[2] + 50.0f * (s->y + r[3]);
    }
    if (gRoomObjTypes[s->kind].unk1 <= 0 && y1 - y0 < 300.0f) {
        y1 = 300.0f + y0;
    }
    box[0][0] = box[1][0] = box[2][0] = box[3][0] = x0;
    box[4][0] = box[5][0] = box[6][0] = box[7][0] = x1;
    box[1][1] = box[3][1] = box[5][1] = box[7][1] = y0;
    box[0][1] = box[2][1] = box[4][1] = box[6][1] = y1;
    box[0][2] = box[1][2] = box[6][2] = box[7][2] = z0;
    box[4][2] = box[5][2] = box[2][2] = box[3][2] = z1;
    memset(offs, 0, sizeof(offs));
    for (i = 0; i < 8; i += 2) {
        s32 j = (i + 2) & 7;
        s32 k = (i + 3) & 7;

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

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Once a frame: the grid the room's solid objects block, per floor.
   File 1 only. */
void RoomObj_BuildBlockedGrid(void) {
    u32 (*grid)[3];
    s32 k;
    s8 *r;
    s32 i;
    s32 x;
    s32 j;
    u32 *row;
    s32 x0;
    s32 x1;
    s32 y;
    RoomExtraSlot *o;
    s32 y1;
    u8 (*e)[4];

    if (gRoomObjectsActive == 0) {
        return;
    }
    RoomObj_BuildGrid();
    for (k = 1; k < 4; k++) {
        grid = D_00711080[k];
        memset(grid, 0xFF, sizeof(D_00711080[k]));
        for (o = gRoomObjects, i = 0; i < 32; i++, o++) {
            if (o->used == 0 || !(o->flags & 1) || o->room != gOptions.room ||
                gRoomObjTypes[o->kind].unk1 <= 0 || o->d != D_0023AE60[k]) {
                continue;
            }
            if (o->flags & 4) {
                x0 = o->x;
                y = o->y;
                x1 = x0 + o->w;
                y1 = y + o->h;
            } else {
                r = resolve_room_grid_object_rotated(o);
                x0 = o->x + r[0];
                x1 = o->x + r[2];
                y = o->y + r[1];
                y1 = o->y + r[3];
            }
            for (x = x0; x < x1; x++) {
                row = grid[x];
                for (j = y; j < y1; j++) {
                    row[j >> 5] &= ~(1u << (j & 0x1F));
                }
            }
        }
    }
    for (i = 0, e = D_003967B0; i < 8; i++, e++) {
        if ((s8)(*e)[0] != 0) {
            (*e)[3] = RoomObj_AtCell((*e)[1], (*e)[2]);
        }
    }
}

/* The room grid: the room's own cells (from the room data) plus what is placed.
   File 1 only. */
void RoomObj_BuildGrid(void) {
    s32 i;
    RoomExtraSlot *s;
    s32 x;
    s32 xi;
    s32 x1;
    s8 *r;
    s32 y0;
    s32 y;
    s32 y1;

    memcpy(D_00711080[0], gRoomGrid.a, sizeof(gRoomGrid.a));
    for (i = 0, s = gRoomObjects; i < 32; i++, s++) {
        if (s->used != 0 && (s->flags & 1) && s->room == gOptions.room) {
            if (s->flags & 4) {
                x = s->x;
                x1 = s->x + s->w;
                y0 = s->y;
                y1 = s->y + s->h;
            } else {
                r = resolve_room_grid_object_rotated(s);
                x = s->x + r[0];
                x1 = s->x + r[2];
                y0 = s->y + r[1];
                y1 = s->y + r[3];
            }
            for (xi = x; xi < x1; xi++) {
                for (y = y0; y < y1; y++) {
                    D_00711080[0][xi][y >> 5] |= 1 << (y & 0x1F);
                }
            }
        }
    }
}

/* The slot that takes cell (x, y) of the room grid, or -1.
   File 1 only. */
s8 RoomObj_AtCell(s8 x, s8 y) {
    s32 i;
    RoomExtraSlot *s;
    s8 x1;
    s8 x0;
    s8 y0;
    s8 y1;
    s8 *r;

    if (x < 0 || x >= gRoomGrid.unkC || y < 0 || y >= gRoomGrid.unkE) {
        return -1;
    }
    for (i = 0, s = gRoomObjects; i < 32; i++, s++) {
        if (s->used != 0 && (s->flags & 1) && s->room == gOptions.room) {
            if (s->flags & 4) {
                x0 = s->x;
                x1 = s->x + s->w - 1;
                y0 = s->y;
                y1 = s->y + s->h - 1;
            } else {
                r = resolve_room_grid_object_rotated(s);
                x0 = s->x + r[0];
                x1 = s->x + r[2] - 1;
                y0 = s->y + r[1];
                y1 = s->y + r[3] - 1;
            }
            if (x >= x0 && x <= x1 && y >= y0 && y <= y1) {
                return i;
            }
        }
    }
    return -1;
}

/* The room grid's cell (50 units each from its origin) under p, into cell when given: whether
   it is inside the grid.
   File 1 only. */
s32 RoomObj_GetCell(s32 *cell, const f32 *p) {
    f32 x;
    f32 z;

    if (p == NULL) {
        return 0;
    }
    x = (p[0] - gRoomGrid.pos[0]) / 50.0f;
    z = (p[2] - gRoomGrid.pos[2]) / 50.0f;
    if (cell != NULL) {
        cell[0] = x;
        cell[1] = z;
    }
    if (x < 0.0f || x >= gRoomGrid.unkC || z < 0.0f || z >= gRoomGrid.unkE) {
        return 0;
    }
    return 1;
}

/* Whether o, at the point it reaches (0x1AC through its matrix), is at a side of slot item's
   thing it faces from (by its heading, the slot's sides) and not on a cell of the slot.
   Both games. */
s32 RoomObj_IsAtPushSide(Character *o, u8 item) {
    s32 c[2];
    Vec3 p;
    s32 r;
    RoomExtraSlot *s;
    s32 lo;
    s32 hi;

    s = &gRoomObjects[item & 0x1F];
    r = 0;

    if (s == NULL || s->used == 0) {
        return 0;
    }
    flvecApplyMat33(&p.x, o->sphere, o->mtx);
    func_003404F0(&p.x, &p.x, o->pos);
#ifdef VERSION_F2
    if (world_position_to_grid_cell(c, &p.x) && item == (s8)Grid_FindOccupant((s8)c[0], (s8)c[1])) {
        return 0;
    }
#else
    if (RoomObj_GetCell(c, &p.x) && item == (s8)RoomObj_AtCell((s8)c[0], (s8)c[1])) {
        return 0;
    }
#endif
    switch ((1 << ((((u16)o->rot[1] + 0x2000) / 0x4000) & 3)) & s->sides & 0xFF) {
    case 2:
    case 8:
        lo = (s32)gRoomGrid.pos[2] + s->y * 50;
        hi = lo + s->h * 50;
        if (!(p.z < (f32)lo) && p.z <= (f32)hi) {
            r = 1;
        }
        break;
    case 1:
    case 4:
        lo = (s32)gRoomGrid.pos[0] + s->x * 50;
        hi = lo + s->w * 50;
        if (!(p.x < (f32)lo) && p.x <= (f32)hi) {
            r = 1;
        }
        break;
    }
    return r;
}

/* A placed object's item update: shown unless flag 8; one with an area of its own, once pushed as
   long as its type asks, moves a cell the way it is pushed and its areas follow.
   File 1 only. */
void RoomObj_UpdateThing(ItemObj *o) {
    RoomExtraSlot *s = &gRoomObjects[o->index];

    if (o->flags & 8) {
        o->modelLoaded = 0;
    } else {
        o->modelLoaded = 1;
    }
    if (gRoomObjTypes[s->kind].unk2 > 0) {
        if (s->flags & 2) {
            if (s->unk2C != 0) {
                RoomObj_GetAreaCorners(s, (s32 (*)[2])s->unk2C);
                *(SlotVec3 *)s->pos = *(SlotVec3 *)o->pos;
            }
        } else if (s->push >= gRoomObjTypes[s->kind].unk2) {
            if (s->move != 0) {
                switch (s->move) {
                case 1:
                    s->y++;
                    break;
                case 2:
                    s->x++;
                    break;
                case 4:
                    s->y--;
                    break;
                case 8:
                    s->x--;
                    break;
                }
                if (s->unk30 != 0 && s->unk34 != 0) {
                    build_room_grid_object_pair_of_offset_quads_candidate(s, (s32 (*)[2])s->unk30, (s32 (*)[2])s->unk34);
                }
                if (s->unk38 != 0) {
                    build_grid_object_quad(s, (s32 (*)[2])s->unk38);
                }
                s->flags |= 2;
                s->move = 0;
                D_0023BF44 = 1;
            }
        }
    }
    if (o->flags & 8) {
        *(SlotVec3 *)&o->mat[12] = *(SlotVec3 *)o->pos;
    }
}

/* RoomObj_AddCollision for every slot in use with flag 1 that belongs to the current room, after
   func_005E8600.
   Both games. */
void RoomObj_AddAllCollision(void) {
    s32 i;
    RoomExtraSlot *s;

    func_005E8600();
    for (s = gRoomObjects, i = 0; i < N_ROOM_OBJECTS; i++, s++) {
        if (s->used != 0 && (s->flags & 1) && s->room == gOptions.room) {
            RoomObj_AddCollision(s);
        }
    }
}

/* The slot whose unk2 is id; NULL when there is none (or id is negative).
   Both games. */
RoomExtraSlot *RoomObj_FindById(s8 id) {
    RoomExtraSlot *s;
    s32 i;

    if (id < 0) {
        return NULL;
    }
    for (s = gRoomObjects, i = 0; i < N_ROOM_OBJECTS; i++, s++) {
        if (FIELD(s, u8, 0x2) == id) {
            return s;
        }
    }
    return NULL;
}

/* Whether the cells just past one edge of slot s's footprint are on the grid and free. x and y are the grid's two
   axes (gRoomGrid.unkC and unkE bound them); the footprint is (w, h) with its own size, else the cells of its
   shape (the static resolver above, as the callers keep values in a/t registers across it). */
extern u32 D_00710C00[][3];

/* Tells whether the grid cells just beyond a room object's positive x edge are inside the grid and free.
   File 1 only. */
s32 test_room_grid_object_positive_x_leading(RoomExtraSlot *s) {
    s8 *r;
    s32 x;
    s32 z;
    s32 zmax;
    s32 nz;
    u32 *row;

    if (s->flags & 4) {
        x = s->x + s->w;
        z = s->y;
        zmax = s->y + (s->h - 1);
    } else {
        r = resolve_room_grid_object_rotated(s);
        x = s->x + r[2];
        z = s->y + r[1];
        zmax = s->y + (r[3] - 1);
    }
    if (x >= gRoomGrid.unkC) {
        return 0;
    }
    nz = gRoomGrid.unkE;
    row = D_00710C00[x];
    for (; z <= zmax; z++) {
        if (z < 0 || z >= nz) {
            return 0;
        }
        if ((1 << (z & 0x1F)) & row[z >> 5]) {
            return 0;
        }
    }
    return 1;
}

/* Tells whether the grid cells just beyond a room object's negative x edge are inside the grid and free.
   File 1 only. */
s32 test_room_grid_object_negative_x_leading(RoomExtraSlot *s) {
    s8 *r;
    s32 x;
    s32 z;
    s32 zmax;
    s32 n;
    u32 *row;

    if (s->flags & 4) {
        x = s->x - 1;
        z = s->y;
        zmax = s->y + (s->h - 1);
    } else {
        r = resolve_room_grid_object_rotated(s);
        x = s->x + r[0] - 1;
        z = s->y + r[1];
        zmax = s->y + (r[3] - 1);
    }
    if (x < 0) {
        return 0;
    }
    n = gRoomGrid.unkE;
    row = D_00710C00[x];
    for (; z <= zmax; z++) {
        if (z < 0 || z >= n) {
            return 0;
        }
        if ((1 << (z & 0x1F)) & row[z >> 5]) {
            return 0;
        }
    }
    return 1;
}

/* Tells whether the grid cells just beyond a room object's positive z edge are inside the grid and free.
   File 1 only. */
s32 test_room_grid_object_positive_z_leading(RoomExtraSlot *s) {
    s8 *r;
    s32 x;
    s32 z;
    s32 xmax;
    s32 nx;

    if (s->flags & 4) {
        x = s->x;
        xmax = s->x + (s->w - 1);
        z = s->y + s->h;
    } else {
        r = resolve_room_grid_object_rotated(s);
        x = s->x + r[0];
        xmax = s->x + (r[2] - 1);
        z = s->y + r[3];
    }
    if (z >= gRoomGrid.unkE) {
        return 0;
    }
    nx = gRoomGrid.unkC;
    for (; x <= xmax; x++) {
        if (x < 0 || x >= nx) {
            return 0;
        }
        if ((1 << (z & 0x1F)) & D_00710C00[x][z >> 5]) {
            return 0;
        }
    }
    return 1;
}

/* Tells whether the grid cells just beyond a room object's negative z edge are inside the grid and free.
   File 1 only. */
s32 test_room_grid_object_negative_z_leading(RoomExtraSlot *s) {
    s8 *r;
    s32 x;
    s32 z;
    s32 xmax;
    s32 nx;

    if (s->flags & 4) {
        x = s->x;
        xmax = s->x + (s->w - 1);
        z = s->y - 1;
    } else {
        r = resolve_room_grid_object_rotated(s);
        x = s->x + r[0];
        xmax = s->x + (r[2] - 1);
        z = s->y + r[1] - 1;
    }
    if (z < 0) {
        return 0;
    }
    nx = gRoomGrid.unkC;
    for (; x <= xmax; x++) {
        if (x < 0 || x >= nx) {
            return 0;
        }
        if ((1 << (z & 0x1F)) & D_00710C00[x][z >> 5]) {
            return 0;
        }
    }
    return 1;
}

void rebuild_room_grid_combined_object_and_actor_occupancy_candidate(void);

/* Whether a push towards dir (a way bit) is allowed: the leading edge of the object's footprint is clear.
   match: the result is narrowed to s8 as the original does (dsll32/dsra32 into the result register).
   File 1 only. */
static s32 test_room_grid_object_allowed_occupancy(s32 id, s32 dir) {
    s32 r;
    RoomExtraSlot *s;
    s32 d;

    s = &gRoomObjects[(u8)id & 0x1F];
    r = 0;
    if (s->used == 0 || (d = (u8)dir) == 0) {
        return 0;
    }
    if (s->flags & 0x10) {
        return 0;
    }
    if (s->unk1B > 0) {
        return 0;
    }
    if (gRoomObjTypes[s->kind].unk2 <= 0) {
        return 0;
    }
    rebuild_room_grid_combined_object_and_actor_occupancy_candidate();
    switch (s->sides & d) {
    case 1:
        r = (s8)test_room_grid_object_positive_z_leading(s);
        break;
    case 2:
        r = (s8)test_room_grid_object_positive_x_leading(s);
        break;
    case 4:
        r = (s8)test_room_grid_object_negative_z_leading(s);
        break;
    case 8:
        r = (s8)test_room_grid_object_negative_x_leading(s);
        break;
    }
    return r;
}

/* Returns 0 to 4 for how a room object can be pushed by an actor, from the object's flags and the actor's facing.
   File 1 only. */
s32 classify_actor_room_grid_object_direction_interaction_candidate(s32 id, Thing *t) {
    s32 r;
    RoomExtraSlot *s;
    u8 m;
    u8 v;

    r = 1;
    s = &gRoomObjects[(u8)id & 0x1F];
    if (s->used == 0) {
        return r;
    }
    if (s->flags & 0x10) {
        return r;
    }
    if (s->flags & 2) {
        return 4;
    }
    if (s->flags & 0x20) {
        return 3;
    }
    m = (1 << (((s32)(u16)t->rot[1] + 0x2000) / 0x4000 & 3)) & s->sides;
    if (test_room_grid_object_allowed_occupancy(id, m) != 0) {
        v = s->move;
        if (v == 0) {
            return 0;
        }
        r = 2;
        if (v == m) {
            r = 0;
        }
    }
    return r;
}
