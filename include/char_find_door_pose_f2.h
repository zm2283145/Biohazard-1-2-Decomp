#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > char_find_door_pose_f2.h */
#ifndef CHAR_FIND_DOOR_POSE_F2_H
#define CHAR_FIND_DOOR_POSE_F2_H

#include "common.h"
#include "zone.h"
#include "ver.h"
#include "gamedecl.h"
#include "enums/actor_type.h"
#include "game.h"
#include "npc.h"
#include "options.h"
#include "room.h"
#include "tentacle_tip.h"
#include "vu0.h"
#include "door_zones.h"

/* The zone of a door. */
typedef struct PoseDoor {
    u8 unk0[0x28];
    struct PoseDoor *next;
    u8 unk2C[4];
    u8 kind;
    u8 unk31[0xF];
    s32 id;
    s32 part2;
    s32 type2;
    union {
        s32 part;
        u16 turn;
    } u;
    s32 sub;
    s32 type;
    s32 turn;
} PoseDoor;

extern Vec3 D_007195B0[];
extern Vec3 D_00719610[];



s32 Char_FindDoorPose(u8 id, DrawObjFull *o, f32 *pos, s32 *angle, u8 sub);

#endif
#endif
