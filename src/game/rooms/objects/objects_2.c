// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > objects > objects_2.c */
/* Objects in the room, the grid they stand on, and pushing them. */

#include "common.h"
#include "options.h"
#include "item.h"
#include "gamedecl.h"
#include "scene.h"
#include "object.h"
#include "model.h"
#include "enemy.h"
#include "camera.h"
#include "game.h"
#include "vu0.h"

typedef struct {
    s8 active;          /* 0x00 */
    s8 unk1;
    s8 unk2;
    u8 index;           /* 0x03 */
    s16 type;           /* 0x04 */
    u8 unk6[0x14 - 6];
    s16 unk14;          /* 0x14 */
    s8 unk16;
    s8 unk17;
    s8 unk18;
    s8 unk19;
    s8 unk1A;           /* 0x1A */
    s8 unk1B;           /* 0x1B: characters on it */
    s8 unk1C;           /* 0x1C */
    s8 unk1D;
    s8 unk1E;
    s8 unk1F[3];        /* 0x1F: width, the floor it is on (7: any), depth */
    u8 unk22;           /* 0x22 */
    u8 unk23;
    s32 flags;          /* 0x24 */
    s32 unk28[5];       /* 0x28 */
} RoomObj;

typedef struct {
    s8 model;           /* 0x00: D_006EF480's entry */
    s8 unk1;
    u8 unk2[2];
    u8 unk4;
    u8 unk5;
    u16 flags;          /* 0x06 */
} RoomObjType;

typedef struct {
    u8 unk0[0x10];
    s8 size[3];         /* 0x10: width, floor, depth */
    u8 unk13;
} ObjModelInfo;

typedef struct {
    u8 a;
    u8 b;
    s8 type;            /* 0x02 */
    s8 c;
    s8 d;
    u8 e;
    u8 f;
    s8 size[3];         /* 0x07 */
    u8 pad[2];
    s32 flags;          /* 0x0C: 4: its own size (type 0x1F) */
} RoomObjSpot;

/* The room objects' grid: cells of 50 from (x, z), at height y. */
typedef struct {
    f32 x;              /* 0x0 */
    f32 y;              /* 0x4 */
    f32 z;              /* 0x8 */
    u8 unkC[0x930 - 0xC];
} ObjGridAll;

/* The room objects' updates, by their type's kind. */
typedef struct {
    void *fn[4];
} RoomObjFns;

/* What's at pos on the walkable grid: -1 no pos, 0 nothing (or the floor under it is the same
   level), 1 a cell, 2 an object's (level 0) or a walkable cell (on its floor's grid), 3 over a
   drop; out gets the cell. */
typedef struct {
    s32 x;
    s32 z;
} GridXY;               /* a cell of the objects' grid */

extern RoomObj gRoomObjects[0x20];
extern ObjGridAll gRoomGrid;
extern RoomObjType gRoomObjTypes[0x20];
extern s16 D_00715FC0[0x20];
extern s16 D_0023BF68;          /* object types */
extern s8 gRoomObjectsActive;           /* objects are on */
extern s8 D_0023BF44;
extern ObjModelInfo D_006EF480[];
extern char D_0070BE60[];   /* "%s/r%03d.sto" */
extern char D_0070BE70[];   /* "data/rom/scene/obj_set" */
extern char D_0070BE88[];   /* "r%03d.sto" */
extern char D_0070BEA0[];   /* "data/rom/scene/obj_set/obj%03d.dat" */
extern char D_0070BEC8[];   /* "obj%03d.dat" */
extern RoomObjFns D_006E57F0;
extern u8 D_00470930[];
extern u8 D_00711080[4][0x480]; /* per floor: the walkable grid, 96 x 96 bits (0: blocked) */
extern s8 D_0023AE60[4];        /* the floors */
extern u8 D_003967B0[8][4];

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
RoomObj *RoomObj_New();
RoomObj *RoomObj_Place(RoomObjSpot *s);
s32 sprintf(char *dst, const char *fmt, ...);
ItemObj *RoomObj_MakeThing(RoomObj *o);
void RoomObj_AddCollision(RoomObj *o);
ItemObj *ItemObj_Alloc(s32 at);
u8 resolve_resource_byte_id_table32(u8 model);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, Mat44 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void RoomObj_UpdatePos(RoomObj *o);
void RoomObj_MakeAreas(RoomObj *o);
s32 RoomObj_GetCell(s32 *xy, f32 *pos);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s8 RoomObj_ProbeGrid(GridXY *out, f32 *pos);

#ifndef VERSION_F2
void RoomObj_UpdateThing();
#endif

#ifndef VERSION_F2
RoomObjFns D_006E57F0 = {
    {
        (void *)RoomObj_UpdateThing,
        (void *)RoomObj_UpdateThing,
        (void *)RoomObj_UpdateThing,
        (void *)RoomObj_UpdateThing,
    },
};

char D_0070BE60[16] = "%s/r%03d.sto";

char D_0070BE70[24] = "data/rom/scene/obj_set";

char D_0070BE88[] = "r%03d.sto";

char D_0070BEA0[40] = "data/rom/scene/obj_set/obj%03d.dat";

char D_0070BEC8[] = "obj%03d.dat";
#endif

/* The cells object o takes for its turn: resolve_room_grid_object_rotated by another view of the record, for the drafts here.
   Both games. */
static s8 *RoomObj_TurnedCells(RoomObj *o) {
    return (s8 *)&D_006EF480[gRoomObjTypes[(u16)o->type].model] + ((u16)o->unk14 & 3) * 4;
}

typedef struct {
    f32 v[4][2];
} Quad8;

typedef struct {
    f32 v[4];
} Quad4;

extern Quad8 D_006E5820;
extern Quad4 D_006E5840;
extern Quad4 D_006E5850;
void RoomObj_GetPos(f32 *out, RoomObj *o);

/* The two quads of corners (x, z) around an object's footprint: A pushed out along x, B along z. */
void build_room_grid_object_pair_of_offset_quads_candidate(RoomObj *o, s32 (*quadA)[2], s32 (*quadB)[2]);
extern s8 D_007160F9[];
extern s8 D_007160FA[];
extern s8 D_007160FC[];
void RoomObj_ClearAll(void);
void RoomObj_LoadTypes(u16 room);

/* Clears the room objects, their types and the grid.
   File 1 only. */
void RoomObj_ClearAll(void) {
    memset(gRoomObjects, 0, sizeof(gRoomObjects));
    memset(&gRoomGrid, 0, sizeof(gRoomGrid));
    D_0023BF54 = 0;
    memset(gRoomObjTypes, 0, sizeof(gRoomObjTypes));
    memset(D_00715FC0, -1, sizeof(D_00715FC0));
    D_0023BF68 = 0;
    gRoomObjectsActive = 0;
    gRoomObjectsPlaced = 0;
    D_0023BF44 = 0;
}

/* Takes a free room object (1-31) for room a, id b, of type; NULL when 31 are in use.
   @bug: it returns nothing when the loop finds no free one. */
RoomObj *RoomObj_New(a, b, type)
s8 a;
s8 b;
s16 type;
{
    s32 i;
    RoomObj *o;

    if (D_0023BF54 >= 0x1F) {
        return NULL;
    }
    for (i = 1; i < 32; i++) {
        o = &gRoomObjects[i];
        if (o->active == 0) {
            memset(o, 0, sizeof(RoomObj));
            o->active = 1;
            o->unk1 = a;
            o->unk2 = b;
            o->index = i;
            o->type = type;
            D_0023BF54++;
            return o;
        }
    }
    /* no return value here in the original */
}

#pragma push

#pragma optimization_level 4

/* Makes the room object of placement s: its cell, heading, size (the type's, or with flag 4 its
   own, as type 0x1F) and flags.
   File 1 only. */
RoomObj *RoomObj_Place(RoomObjSpot *s) {
    u16 type;
    RoomObj *o;

    if (s->flags & 4) {
        type = 0x1F;
    } else {
        type = s->type;
    }
    o = RoomObj_New(s->a, s->b, type);
    if (o == NULL) {
        return NULL;
    }
    o->unk16 = o->unk18 = s->c;
    o->unk17 = o->unk19 = s->d;
    o->unk14 = s->e & 3;
    o->unk1A = s->f & 0xF;
    o->flags = s->flags | 1;
    if (s->flags & 4) {
        memcpy(o->unk1F, s->size, 3);
    } else {
        memcpy(o->unk1F, D_006EF480[gRoomObjTypes[type].model].size, 3);
    }
    if (gRoomObjTypes[type].unk1 == 0) {
        o->unk1F[1] = 7;
    }
    o->flags |= gRoomObjTypes[type].flags;
    o->unk22 = gRoomObjTypes[type].unk4;
    return o;
}

#pragma pop

/* The room's objects when the room starts.
   File 1 only. */
void RoomObj_SetUpRoom(void) {
    s32 i;
    RoomObj *o;

    func_005E8600();
    for (i = 0, o = gRoomObjects; i < 32; i++, o++) {
        if (o->active == 0) {
            continue;
        }
        o->unk28[0] = 0;
        o->unk28[1] = 0;
        o->unk28[2] = 0;
        o->unk28[3] = 0;
        o->unk28[4] = 0;
        o->flags &= ~2;
        o->unk1C = 0;
        o->unk1D = 0;
        o->unk1E = 0;
        if (gRoomObjectsActive != 0 && (o->flags & 1) && (u8)o->unk1 == gOptions.room) {
            RoomObj_MakeThing(o);
            RoomObj_AddCollision(o);
            gRoomObjectsPlaced++;
        }
    }
}

/* Resets the room's objects, loads their types for the current room and loads their placements.
   File 1 only. */
void func_0067B2C0(void) {
    RoomObj_ClearAll();
    RoomObj_LoadTypes(gOptions.scenario);
    D_007160FA[0] = 0;
    D_007160F9[0] = 4;
    D_007160FC[0] = 0;
    RoomObj_LoadPlacements();
}

/* Loads the room's placements (r%03d.sto: {2, n, n spots of 0x10}).
   File 1 only. */
void RoomObj_LoadPlacements(void) {
    char name[0x40];
    s32 *buf = (s32 *)gOptions.workMemory;
    s32 size;
    s32 n;
    s32 i;
    RoomObjSpot *spot;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_0070BE60, D_0070BE70, gOptions.scenario);
        if ((size = flFileLength(name)) == 0) {
            return;
        }
        if (flFileRead(name, buf, size) == 0) {
            return;
        }
    } else {
        sprintf(name, D_0070BE88, gOptions.scenario);
        if (read_room_file(name, buf) == 0) {
            return;
        }
    }
    n = buf[1];
    spot = (RoomObjSpot *)(buf + 2);
    if (buf[0] != 2 || n == 0) {
        return;
    }
    for (i = 0; i < n; i++, spot++) {
        RoomObj_Place(spot);
    }
}

/* Types: {?, n, offset of n types, offset of n s16}.
   File 1 only. */
void RoomObj_LoadTypes(u16 room) {
    char name[0x40];
    s32 size;
    s32 n;
    s32 *p = (s32 *)gOptions.workMemory;
    s32 off;
    s32 *buf;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_0070BEA0, room);
        if ((size = flFileLength(name)) == 0) {
            return;
        }
        if (flFileRead(name, p, size) == 0) {
            return;
        }
    } else {
        sprintf(name, D_0070BEC8, room);
        if (read_room_file(name, p) == 0) {
            return;
        }
    }
    buf = p;
    n = p[1];
    D_0023BF68 = n;
    p += 2;
    if ((off = *p++) != 0) {
        memcpy(gRoomObjTypes, (u8 *)buf + off, n * 8);
    }
    if ((off = *p++) != 0) {
        memcpy(D_00715FC0, (u8 *)buf + off, n * 2);
    }
}

/* A new thing for a room object of type.
   File 1 only. */
ItemObj *RoomObj_NewThing(u16 type) {
    RoomObjFns fns = D_006E57F0;
    ItemObj *o;

    if ((o = ItemObj_Alloc(1)) == NULL) {
        return NULL;
    }
    o->active = 1;
    o->modelLoaded = 0;
    o->unk2 = 8;
    o->id = type;
    o->unk4 = 2;
    o->update = fns.fn[gRoomObjTypes[type].unk2[1]];
    o->draw = D_00341EB0;
    o->model = (u8)D_00715FC0[type];
    o->flags = 0;
    o->pos[2] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[0] = 0.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    flmatInit(o->mat);
    return o;
}

/* NOT USED BY FILE 2: its own is in game/rooms/objects/objects_11_f2.c. */
/* Makes room object o's thing, turned and set up.
   File 1 only. */
ItemObj *RoomObj_MakeThing(RoomObj *r) {
    ItemObj *o;
    u8 k;

    if (r->flags & 4) {
        return NULL;
    }
    o = RoomObj_NewThing(r->type);
    if (o == NULL) {
        return NULL;
    }
    r->unk28[0] = (s32)o;
    o->rot[1] = (u16)r->unk14 << 14;
    o->flags = r->flags;
    o->index = r->index;
    if (o->flags & 8) {
        o->modelLoaded = 0;
        k = resolve_resource_byte_id_table32(o->model);
        D_00470930[k] = 1;
        if (k != 0xFF) {
            bind_model_slot_to_external_pose_and_copy_current_pose(k, (Mat44 *)o->mat);
        }
    }
    func_00340310(0, o->rot[1], 0, o->mat);
    RoomObj_UpdatePos(r);
    RoomObj_MakeAreas(r);
    return o;
}

/* Both games. */
void build_room_grid_object_pair_of_offset_quads_candidate(RoomObj *o, s32 (*quadA)[2], s32 (*quadB)[2]) {
    Vec3 off;
    Vec3 pos;
    f32 mat[16];
    Quad8 corner;
    Quad4 tableC;
    Quad4 tableB;
    f32 sx;
    f32 sz;
    s32 i;

    corner = D_006E5820;
    tableC = D_006E5840;
    tableB = D_006E5850;
    if (o == NULL || o->active == 0) {
        return;
    }
#ifdef VERSION_F2 /* File 2's record keeps the footprint two bytes lower */
    sx = 50.0f * o->unk1D;
    sz = 50.0f * o->unk1F[0];
#else
    sx = 50.0f * o->unk1F[0];
    sz = 50.0f * o->unk1F[2];
#endif
    RoomObj_GetPos(&pos.x, o);
    for (i = 0; i < 4; i++) {
        func_00340310(0, (u16)o->unk14 << 14, 0, mat);
        off.x = sx * corner.v[i][0];
        off.y = 0;
        off.z = sz * corner.v[i][1];
        flvecApplyMat33_2(&off.x, mat);
        quadA[i][0] = pos.x + off.x + 10.0f * corner.v[i][0];
        quadA[i][1] = pos.z + off.z + tableC.v[i];
        quadB[i][0] = pos.x + off.x + tableB.v[i];
        quadB[i][1] = pos.z + off.z + 10.0f * corner.v[i][1];
    }
}

/* A character moved from object prev onto now (-1: none): counts it off the one and onto the other (up to
   the type's limit).
   File 1 only. */
void RoomObj_MoveChar(s8 now, s8 prev) {
    RoomObj *o;

    if (now == prev) {
        return;
    }
    if (now >= 0) {
        o = &gRoomObjects[now & 0x1F];
        if (o == NULL || o->active == 0) {
            return;
        }
        if (o->unk1B < gRoomObjTypes[(u16)o->type].unk1) {
            o->unk1B++;
        }
    }
    if (prev >= 0) {
        o = &gRoomObjects[prev & 0x1F];
        if (o == NULL || o->active == 0) {
            return;
        }
        if (o->unk1B > 0) {
            o->unk1B--;
        }
    }
}

/* The object (area) under pos, when pos is on top of one.
   File 1 only. */
s32 RoomObj_FindUnder(s8 *out, f32 *pos) {
    s32 xy[2];
    s32 r = 0;
    s8 i;

    if (pos == NULL) {
        return 0;
    }
    if (pos[1] - gRoomGrid.y < 50.0f) {
        return 0;
    }
    if (RoomObj_GetCell(xy, pos) != 0) {
        i = RoomObj_AtCell(xy[0], xy[1]);
        *out = i;
        if (i >= 0) {
            r = 1;
        }
    }
    return r;
}

/* How high the object (area) i lifts who stands on it.
   File 1 only. */
f32 RoomObj_GetLift(u8 i) {
    RoomObj *o = &gRoomObjects[i & 0x1F];

    if (o->active == 0) {
        return 0.0f;
    }
    if (o->flags & 4) {
        return 0.0f;
    }
    return 50.0f * o->unk1F[1];
}

#pragma push

#pragma optimization_level 4

/* File 1 only. */
s8 RoomObj_ProbeGrid(GridXY *out, f32 *pos) {
    s8 r = 0;
    s8 k = -1;
    s8 lvl;
    s32 i;
    GridXY xy;
    u8 kind;

    if (pos == NULL) {
        return k;
    }
    lvl = (s32)(1.0f + (pos[1] - gRoomGrid.y)) / 50;
    if (D_0023BF48 == 0) {
        k = 0;
        lvl = 0;
    } else {
        for (i = 0; i < 4; i++) {
            if (D_0023AE60[i] == lvl) {
                k = i;
                break;
            }
        }
    }
    if (RoomObj_GetCell(&xy.x, pos)) {
        r = 1;
        if (lvl == 0) {
            if (RoomObj_AtCell(xy.x, xy.z) >= 0) {
                r = 2;
            }
        } else if (((u32 (*)[3])D_00711080[k])[xy.x][xy.z >> 5] & (r << (xy.z & 0x1F))) {
            r = 2;
        }
    } else if (lvl > 0) {
        if (lvl == (s8)((s32)(1.0f + (Coll_GetFloorHeight(pos, &kind, 0xFF) - gRoomGrid.y)) / 50)) {
            r = 0;
        } else {
            r = 3;
        }
    }
    if (out != NULL) {
        *out = xy;
    }
    return r;
}

#pragma pop

/* RoomObj_ProbeGrid, where a cell (1) taken by an object other than skip that is full (as many
   characters on it as its type allows) counts as 2.
   File 1 only. */
s8 RoomObj_ProbeGridFor(GridXY *out, f32 *pos, s8 skip) {
    s8 r = RoomObj_ProbeGrid(out, pos);
    s8 n;
    RoomObj *o;

    if (r == 1) {
        n = RoomObj_AtCell(out->x, out->z);
        o = &gRoomObjects[n];
        if (skip != n) {
            if (gRoomObjTypes[(u16)o->type].unk1 <= o->unk1B) {
                r = 2;
            }
        }
    }
    return r;
}

Quad8 D_006E5820 = {
    {{-0.5f, -0.5f}, {-0.5f, 0.5f}, {0.5f, 0.5f}, {0.5f, -0.5f}},
};

Quad4 D_006E5840 = {
    {15.0f, -15.0f, -15.0f, 15.0f},
};

Quad4 D_006E5850 = {
    {15.0f, 15.0f, -15.0f, -15.0f},
};
