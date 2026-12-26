#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > type_45_walk_to_spot_f2.h */
#ifndef TYPE_45_WALK_TO_SPOT_F2_H
#define TYPE_45_WALK_TO_SPOT_F2_H

#include "common.h"
#include "type_45_attack_and_doors_f2.h"
#include "enums/act_zombie.h"

typedef struct {
    u8 kind;
    u8 which;
} DoorSpot;

typedef struct {
    Vec3 pos;
    s16 yaw;
} DoorSpotPose;

extern DoorSpot D_0071CD80[];
extern DoorSpotPose D_0071CDD0[];

s32 Char_FindPosePlace();

void Enemy45_StepWalkToSpot(ActorF2 *o);

#endif
#endif
