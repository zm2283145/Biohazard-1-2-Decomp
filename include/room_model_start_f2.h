#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > room_model_start_f2.h */
#ifndef ROOM_MODEL_START_F2_H
#define ROOM_MODEL_START_F2_H

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "shot.h"
#include "talkcond.h"
#include "room_variant_step.h"
#include "scenario_room_tasks.h"
#include "room_change_decls.h"
#include "game_player_f2_decls.h"
#include "game_rooms_decls.h"
#include "rooms_2_decls.h"
#include "actor_f2.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 state;           /* 0x03 */
    u8 unk4;
    u8 unk5;
    u8 model;           /* 0x06 */
    u8 anim;            /* 0x07 */
    u8 step;            /* 0x08 */
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC[0x20 - 0xC];
    Mat44 mtx;          /* 0x20 */
} DoorProgramSlot;

typedef struct {
    u16 broken;
    u8 unk2[10];
} DoorBitsRow;

/* The room's models, as far as the places of the doors that run a program. */
typedef struct {
    u8 unk0[0x4F40];
    DoorProgramSlot doors[80];  /* 0x4F40 */
} RoomDoorModels;

extern RoomDoorModels D_00470090;
extern u8 *D_006ED840[];
extern u8 D_006ED780[][2];
extern DoorBitsRow D_0048AFB4[];

void bind_model_slot_to_pose(u8 k, Mat44 *m);
u8 Room_FindModelIndex(u8 k);

void RoomModel_StartDoorProgram(void *who, u8 model);

#endif
#endif
