/* GAME.BIN: room grid objects, their positions and collision footprints. */

#include "common.h"
#include "ver.h"

#define GRID_OBJECT_COUNT VER(32, 16)

typedef struct {
    u8 pad[0x1C0];
    Mat44 pose;
    u8 pad200[0x23C - 0x200];
    u32 flags;
    u8 pad240[2];
    u8 modelId;
} GridModel;

/* File 1 has 32 records of 0x3C bytes. File 2 has 16 of 0x40 bytes. */
typedef struct {
    s8 used;
    u8 room;
    u8 id;
    u8 slot;
    u8 pad4[0x14 - 4];
    u16 heading;
#ifndef VERSION_F2
    u8 pad16[2];
#endif
    u8 x;
    u8 y;
    u8 pad[5];
    s8 halfWidth;
    s8 height;
    s8 halfDepth;
#ifndef VERSION_F2
    u8 pad22[2];
#endif
    s32 flags;
#ifdef VERSION_F2
    u8 pad24[0x2C - 0x24];
#endif
    GridModel *model;
    struct Aot *area;
    struct Aot *sideA;
    struct Aot *sideB;
    struct Aot *top;
} GridObject;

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

extern GridObject D_00395720[GRID_OBJECT_COUNT];
extern u16 D_003065AC[];
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];
extern UnitQuad D_006E5860;
extern Mat44 D_00470BB0[];

GridObject *RoomObj_FindById(s8 id);
GridModel *RoomObj_MakeThing(GridObject *obj);
void RoomObj_AddAllCollision(void);
void RoomObj_GetPos(f32 *out, GridObject *obj);
void publish_room_grid_object_center(u8 slot);
void func_00340310(s32 a, s32 yaw, s32 c, f32 *m);
void flvecApplyMat33_2(f32 *v, f32 *m);
u8 resolve_resource_byte_id_table32(u8 model);
void unbind_model_slot_and_clear_external_pose_pointer(u8 n);
s32 func_00590CC0(struct Aot *area);
s32 ItemObj_Free(void *o);

/* Builds the four corners of a grid object's footprint, turned by its heading, as map coordinates. */
void build_grid_object_quad(GridObject *obj, MapPoint *out) {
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
    if (obj == NULL || obj->used == 0) {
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

/* Only objects in the current room need a model. */
void enable_room_grid_object_by_id_and_rebuild_collision_candidate(s8 id) {
    GridObject *obj;

    obj = RoomObj_FindById(id);
    if (obj == NULL || obj->used == 0) {
        return;
    }
    obj->flags |= 1;
    if (obj->room == D_003065AC[0] && obj->model == NULL) {
        RoomObj_MakeThing(obj);
    }
    RoomObj_AddAllCollision();
}

/* Switches a grid object off, releases its model and interaction areas, and rebuilds the room's collision. */
void disable_grid_object(s8 id) {
    GridObject *obj;
    u8 slot;
    GridModel *model;

    obj = RoomObj_FindById(id);
    if (obj == NULL || obj->used == 0) {
        return;
    }
    obj->flags &= ~1;
    model = obj->model;
    if (model != NULL) {
        if (model->flags & 8) {
            slot = resolve_resource_byte_id_table32(model->modelId);
            unbind_model_slot_and_clear_external_pose_pointer(slot);
            D_00470BB0[slot] = model->pose;
        }
        if (obj->area != NULL) {
            func_00590CC0(obj->area);
        }
        if (obj->sideA != NULL) {
            func_00590CC0(obj->sideA);
        }
        if (obj->sideB != NULL) {
            func_00590CC0(obj->sideB);
        }
        ItemObj_Free(obj->model);
        obj->model = NULL;
    }
    RoomObj_AddAllCollision();
}

/* Script op: moves the grid object with the given id to a cell inside the room and republishes its center. */
s32 script_op_set_grid_object_pos(u32 *args) {
    s16 i;
    u8 x;
    GridObject *obj;
    u8 id;
    u8 y;

    x = args[1];
    y = args[2];
    id = args[0];
    /* Both scripts check the lower bounds even though the arguments are bytes. */
    if (id < 0 || id >= GRID_OBJECT_COUNT) {
        return 0;
    }
    if (x < 0 || x >= D_00395EAC[0]) {
        return 0;
    }
    if (y < 0 || y >= D_00395EAE[0]) {
        return 0;
    }
    obj = D_00395720;
    for (i = 0; i < GRID_OBJECT_COUNT; i++, obj++) {
        if (obj->used != 0 && obj->id == id) {
            obj->x = x;
            obj->y = y;
            publish_room_grid_object_center(obj->slot);
            break;
        }
    }
    return 0;
}
