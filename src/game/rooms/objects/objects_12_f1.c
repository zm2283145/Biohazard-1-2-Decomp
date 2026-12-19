/* FILE 1 ONLY | game > rooms > objects > objects_12_f1.c */
/* GAME.BIN (File 1 only): grid object type reads and the saved actor records */

#include "common.h"
#include "thing.h"
#include "object.h"

typedef struct {
    s8 used;
    u8 pad1[3];
    u16 type;
    u8 pad6[2];
    f32 x;
    u8 padC[4];
    f32 z;
    u8 pad14[0x1F - 0x14];
    s8 halfW;
    u8 pad20;
    s8 halfD;
    u8 pad22[0x3C - 0x22];
} GridSlot;

typedef struct {
    s8 b0;
    s8 b1;
    s8 b2;
    s8 b3;
    s8 b4;
    u8 b5;
    u8 pad[2];
} GridType;

extern GridSlot gRoomObjects[];
extern u16 D_00395E68[];
extern GridType gRoomObjTypes[];

/* Returns the request threshold of a room grid object's type.
   File 1 only. */
s8 get_room_grid_object_type_primary_request_threshold_candidate(u8 id) {
    u16 type;

    if (id < 0x20) {
        type = gRoomObjects[id].type;
    } else {
        type = D_00395E68[0];
    }
    return gRoomObjTypes[type].b2;
}

/* Returns the fourth parameter of a room grid object's type.
   File 1 only. */
s8 get_room_grid_object_type_signed_parameter4_candidate(u8 id) {
    u16 type;

    if (id < 0x20) {
        type = gRoomObjects[id].type;
    } else {
        type = D_00395E68[0];
    }
    return gRoomObjTypes[type].b4;
}

/* Returns the fifth parameter of a room grid object's type.
   File 1 only. */
u8 get_room_grid_object_type_param5(u8 id) {
    u16 type;

    if (id < 0x20) {
        type = gRoomObjects[id].type;
    } else {
        type = D_00395E68[0];
    }
    return gRoomObjTypes[type].b5;
}

/* Sets where an actor stands, and the heading it takes, to go through a room grid object, by the side it faces.
   File 1 only. */
void set_actor_room_grid_object_approach_coordinate_and_facing_candidate(DrawObjFull *o, u8 id);
void set_actor_room_grid_object_approach_coordinate_and_facing_candidate(DrawObjFull *o, u8 id) {
    GridSlot *g = &gRoomObjects[id & 0x1F];
    f32 hw, hd;

    if (g == NULL || g->used == 0) {
        return;
    }
    hw = 0.5f * (50.0f * g->halfW);
    hd = 0.5f * (50.0f * g->halfD);
    switch ((1 << ((((u16)o->unk92 + 0x2000) / 0x4000) & 3)) & 0xFF) {
    case 2:
        o->standPos[0] = g->x - (50.0f + hw);
        o->standHeading = 0x4000;
        break;
    case 8:
        o->standPos[0] = g->x + (50.0f + hw);
        o->standHeading = 0xC000;
        break;
    case 1:
        o->standPos[2] = g->z - (50.0f + hd);
        o->standHeading = 0;
        break;
    case 4:
        o->standPos[2] = g->z + (50.0f + hd);
        o->standHeading = 0x8000;
        break;
    }
}
