#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > lift_zone.h */
#ifndef LIFT_ZONE_H
#define LIFT_ZONE_H

/* Shared types and declarations for lift trigger zone placement. */

#include "common.h"
#include "object.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} LiftStandVec;

typedef DrawObjFull LiftActor;

extern Vec3 D_006D77F0[];

void Zone_PlaceActorAtLift(s32 arg, void *actor);
void Zone_PlaceActorAtSide(void *actor, u8 side);
s32 Zone_CheckLiftFloor(s32 upper, DrawObjFull *actor);

#endif

#else
#ifndef LIFT_ZONE_H
#define LIFT_ZONE_H

/* Shared types and declarations for lift trigger zone placement. */

#include "common.h"
#include "object.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} LiftStandVec;

typedef DrawObjFull LiftActor;

extern Vec3 D_006D77F0[];

void Zone_PlaceActorAtLift(s32 arg, void *actor);
void Zone_PlaceActorAtSide(void *actor, u8 side);
s32 Zone_CheckLiftFloor(s32 upper, DrawObjFull *actor);

#endif

#endif
