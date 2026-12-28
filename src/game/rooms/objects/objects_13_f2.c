/* FILE 2 ONLY | game > rooms > objects > objects_13_f2.c */
/* Objects in the room, the grid they stand on, and pushing them. */

#include "thing.h"
#include "common.h"
#include "object.h"
#include "options.h"
#include "vu0.h"

typedef struct {
    s8 active;
    u8 pad1[0x13];
    u16 heading;
    u8 pad16[7];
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
    u8 pad1[0x1F];
    s32 flags;
    u8 pad24[8];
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

typedef struct {
    s8 active;
    u8 unk1[0x1B];
    u8 unk1C;
    u8 unk1D[3];
    s32 flags;
    u8 unk24[4];
    u8 unk28;
    u8 unk29[0x17];
} Slot40;
extern Slot40 gRoomObjects[16];

UnitQuad D_006E5860 = {
    {{-0.5f, -0.5f}, {-0.5f, 0.5f}, {0.5f, 0.5f}, {0.5f, -0.5f}},
};

/* Builds the four corners of a grid object's footprint, turned by its heading, as map coordinates.
   File 2 only. */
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
   File 2 only. */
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

/* Clears two counters of every active room object.
   File 2 only. */
void func_0068B8E0(void) {
    s32 i;
    Slot40 *s;

    for (i = 0, s = gRoomObjects; i < 16; i++, s++) {
        if (s->active != 0) {
            s->unk1C = 0;
            s->unk28 = 0;
        }
    }
}

/* Sets flag 0x80 on an active room slot.
   File 2 only. */
void func_0068BBD0(u8 i) {
    Slot40 *s = &gRoomObjects[i & 0x1F];

    if (s->active != 0) {
        s->flags |= 0x80;
    }
}
