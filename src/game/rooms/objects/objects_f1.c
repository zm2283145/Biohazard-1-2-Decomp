/* FILE 1 ONLY | game > rooms > objects > objects_f1.c */
/* Objects in the room, the grid they stand on, and pushing them. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"

typedef struct {
    s8 active;
    u8 pad1[0x13];
    u16 heading;
    u8 pad16[9];
    s8 halfWidth;
    u8 pad20;
    s8 halfDepth;
} QuadObject;

typedef struct {
    f32 x;
    f32 z;
} Point2;

typedef struct {
    s32 x;
    s32 z;
} MapPoint;

typedef struct {
    Point2 p[4];
} UnitQuad;

void RoomObj_GetPos(f32 *out, QuadObject *o);
void func_00340310(s32 a, s32 yaw, s32 c, f32 *m);

typedef struct {
    s8 used;
    u8 pad1[0x23];
    s32 flags;
    u8 *model;
    s32 soundA;
    s32 soundB;
    s32 soundC;
} GridObject;

typedef struct {
    u8 pad[0x1C0];
    Mat44 pose;
    u8 pad200[0x23C - 0x200];
    u32 flags;
    u8 pad240[2];
    u8 modelId;
} GridModel;

extern u8 D_00470BB0[];

GridObject *RoomObj_FindById(s8 id);
u8 resolve_resource_byte_id_table32(u8 model);
void unbind_model_slot_and_clear_external_pose_pointer(u8 n);
s32 Zone_Free();
s32 ItemObj_Free(void *o);
void RoomObj_AddAllCollision(void);
/* The front of every actor record (players, NPCs, things): in use, visible, and where it stands. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 pad2[0x38 - 2];
    f32 pos[3];         /* 0x38 */
} Occupant;

typedef struct {
    f32 v[8][2];
} FootprintOffsets;

extern FootprintOffsets D_006E5880;     /* the eight points around an actor that count as its footprint (x, z) */
extern u32 D_00710C00[][3];             /* the room grid's cells in use this frame: a bit per row cell */
extern u32 D_00711080[96][3];           /* the room grid's cells the room itself takes */
extern f32 D_00395EA4[];                /* the room's floor height */
extern u8 gPlayers[8][CHARACTER_SIZE];
extern u8 gNpcPool[10][NPC_SIZE];
extern u8 gEnemyPool[50][ENEMY_SIZE];
s32 RoomObj_GetCell(s32 *xy, f32 *pos);
void *memcpy(void *dst, const void *src, u32 n);

UnitQuad D_006E5860 = {
    {{-0.5f, -0.5f}, {-0.5f, 0.5f}, {0.5f, 0.5f}, {0.5f, -0.5f}},
};

/* Each frame, starts the combined room grid from the room's own cells and adds the cells every player, NPC and thing
   stands on. */
#ifdef NON_MATCHING /* same 258 instructions, 25 words differ: the loop indexes and footprint pointers land in other
                      saved registers */
#define MARK_OCCUPIED_CELLS(o)                                                                  \
    if ((o)->active != 0 && (o)->visible != 0 &&                                                \
        (s32)(1.0f + ((o)->pos[1] - D_00395EA4[0])) / 50 == 0) {                                \
        pz = &(o)->pos[2];                                                                      \
        px = &(o)->pos[0];                                                                      \
        for (k = 0; k < 8; k++) {                                                               \
            probe[0] = *px + offsets.v[k][0];                                                   \
            *probeZ = *pz + offsets.v[k][1];                                                   \
            if (RoomObj_GetCell(cell, probe) != 0) {                                            \
                D_00710C00[cell[0]][*column >> 5] |= 1 << (*column & 0x1F);                     \
            }                                                                                   \
        }                                                                                       \
    }
#endif

typedef struct {
    s8 used;
    u8 pad1[3];
    u16 type;
    u8 pad6[0x1B - 6];
    s8 count;
    u8 pad1C[4];
    s8 base;
    u8 pad21[3];
    s32 flags;
    u8 pad28[0x3C - 0x28];
} GridObjEntry;
typedef struct {
    s8 v;
    u8 pad[7];
} Cap8;
extern GridObjEntry gRoomObjects[];
extern Cap8 D_00716001[];
s32 is_session_submode_1_or_2(void);
void increment_room_grid_object_capacity(s32 id);
void decrement_room_grid_object_capacity(u8 id);
s32 RoomObj_FindUnder(u8 *area, f32 *pos);

/* Builds the four corners of a grid object's footprint, turned by its heading, as map coordinates.
   File 1 only. */
void build_grid_object_quad(QuadObject *obj, MapPoint *out) {
    f32 offset[3];
    f32 pos[3];
    f32 rot[16];
    UnitQuad unit;
    f32 sx;
    f32 sz;
    s32 i;
    f32 *offY;
    f32 *offZ;
    f32 *posZ;

    unit = D_006E5860;
    if (obj == NULL || obj->active == 0) {
        return;
    }
    sx = 50.0f * obj->halfWidth;
    sz = 50.0f * obj->halfDepth;
    RoomObj_GetPos(pos, obj);
    /* match: the loop keeps the addresses of offset[1], offset[2] and pos[2] in registers. */
    for (i = 0, offY = &offset[1], offZ = &offset[2], posZ = &pos[2]; i < 4; i++) {
        func_00340310(0, obj->heading << 14, 0, rot);
        offset[0] = sx * unit.p[i].x;
        *offY = 0;
        *offZ = sz * unit.p[i].z;
        flvecApplyMat33_2(offset, rot);
        out[i].x = pos[0] + offset[0];
        out[i].z = *posZ + *offZ;
    }
}

/* Switches a grid object off, frees its model and sounds, and rebuilds the room's collision.
   File 1 only. */
void disable_grid_object(s8 id) {
    GridObject *obj;
    u8 slot;
    GridModel *model;

    obj = RoomObj_FindById(id);
    if (obj == NULL || obj->used == 0) {
        return;
    }
    obj->flags &= ~1;
    model = (GridModel *)obj->model;
    if (model != NULL) {
        if (model->flags & 8) {
            slot = resolve_resource_byte_id_table32(model->modelId);
            unbind_model_slot_and_clear_external_pose_pointer(slot);
            *(Mat44 *)(D_00470BB0 + (slot << 6)) = model->pose;
        }
        if (obj->soundA != 0) {
            Zone_Free(obj->soundA);
        }
        if (obj->soundB != 0) {
            Zone_Free(obj->soundB);
        }
        if (obj->soundC != 0) {
            Zone_Free(obj->soundC);
        }
        ItemObj_Free(obj->model);
        obj->model = NULL;
    }
    RoomObj_AddAllCollision();
}
#ifdef NON_MATCHING /* same 258 instructions, 25 words differ: the loop indexes and footprint pointers land in other
                      saved registers */

/* File 1 only. */
void rebuild_room_grid_combined_object_and_actor_occupancy_candidate(void) {
    FootprintOffsets offsets = D_006E5880;
    s32 i;
    s32 cell[2];
    f32 *probeZ;
    s32 k;
    f32 *pz;
    f32 probe[3];
    s32 *column;
    f32 *px;

    memcpy(D_00710C00, D_00711080, 0x480);
    i = 0;
    probeZ = &probe[2];
    column = &cell[1];
    for (; i < 8; i++) {
        Occupant *o = (Occupant *)gPlayers[i];
        MARK_OCCUPIED_CELLS(o)
    }
    for (i = 0; i < 10; i++) {
        Occupant *o = (Occupant *)gNpcPool[i];
        MARK_OCCUPIED_CELLS(o)
    }
    for (i = 0; i < 50; i++) {
        Occupant *o = (Occupant *)gEnemyPool[i];
        MARK_OCCUPIED_CELLS(o)
    }
}
#endif

/* Returns half the difference between a grid object's base height and the actor's height above D_00395EA4, in units of
   50, and offline counts the object's use; 0 when the object is unused, disabled or full.
   File 1 only. */
s8 derive_room_grid_object_entry_half_height_and_conditionally_count_candidate(s32 id, Thing *t) {
    GridObjEntry *e = &gRoomObjects[(u8)id & 0x1F];
    s8 r = 0;
    s32 d;

    if (e == NULL || e->used == 0) {
        return 0;
    }
    if (e->flags & 2) {
        return 0;
    }
    if (e->count < D_00716001[e->type].v) {
        if (is_session_submode_1_or_2() == 0) {
            increment_room_grid_object_capacity(id);
        }
        d = e->base - (s8)((s32)(1.0f + (t->pos[1] - D_00395EA4[0])) / 50);
        r = d / 2;
    }
    return r;
}

/* Returns half the actor's height above D_00395EA4, in units of 50, and offline takes back one use of the grid object
   under it; 0 when the actor is not above that height or the object is not in use.
   File 1 only. */
s32 derive_room_grid_object_exit_half_height_and_conditionally_uncount_candidate(Thing *t) {
    u8 id = 0xFF;
    s8 h = (s32)(1.0f + (t->pos[1] - D_00395EA4[0])) / 50;
    GridObjEntry *e;

    if (h <= 0) {
        return 0;
    }
    RoomObj_FindUnder(&id, t->pos);
    /* @bug: id is unsigned, so this never catches the 0xFF of "no object found"; entry 0x1F is used instead. */
    if (id < 0) {
        return 0;
    }
    e = &gRoomObjects[id & 0x1F];
    if (e->used == 0 || e->count <= 0) {
        return 0;
    }
    if (is_session_submode_1_or_2() == 0) {
        decrement_room_grid_object_capacity(id);
    }
    return (s8)(h / 2);
}
