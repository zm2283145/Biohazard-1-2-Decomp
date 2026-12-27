/* FILE 2 ONLY | include > enemy_type_18_moves_f2.h */
#ifndef ENEMY_TYPE_18_MOVES_F2_H
#define ENEMY_TYPE_18_MOVES_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "vu0.h"
#include "enemy_f2_steps.h"

extern ThreeSizes D_00720268;    /* how high it lifts, by size */

void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);

void Enemy18_MoveByMotion(ActorF2 *o);

#endif
