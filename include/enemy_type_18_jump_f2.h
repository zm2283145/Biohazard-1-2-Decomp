/* FILE 2 ONLY | include > enemy_type_18_jump_f2.h */
#ifndef ENEMY_TYPE_18_JUMP_F2_H
#define ENEMY_TYPE_18_JUMP_F2_H

#include "common.h"
#include "enemy_f2_steps.h"

extern u8 gFrameStep;
extern Vec3 D_007202C8;    /* how much of its rise it keeps, by size */

f32 Coll_GetFloorHeight();

s32 Enemy18_FallAndLand(ActorF2 *o);

#endif
