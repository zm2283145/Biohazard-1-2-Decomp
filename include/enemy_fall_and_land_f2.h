/* FILE 2 ONLY | include > enemy_fall_and_land_f2.h */
#ifndef ENEMY_FALL_AND_LAND_F2_H
#define ENEMY_FALL_AND_LAND_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"

extern u8 gFrameStep;
extern f32 D_0024928C;

f32 Coll_GetFloorHeight();

s32 Enemy_FallAndLand(ActorF2 *o);

#endif
