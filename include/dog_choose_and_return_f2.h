/* FILE 2 ONLY | include > dog_choose_and_return_f2.h */
#ifndef DOG_CHOOSE_AND_RETURN_F2_H
#define DOG_CHOOSE_AND_RETURN_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

/* Four floats that are copied at once. */
typedef union {
    u128 whole;
    f32 v[4];
} FourFloatsAligned;

extern EnemyRowByte gEnemySetsDead[];
extern EnemyRowByte D_0071A05A[];
extern f32 D_006DA9A0[4];    /* how far it jumps, by its number */

u16 random_number(s32 n);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
void Dog_StartAction();
void Dog_StartJumpTimer(Thing *t, f32 height, f32 speed);
u16 Enemy_GetRawPlayerAngle(Actor *t, s8 player);

void Dog_ChooseAction(ActorF2 *o);
void Dog_DropInStepF2(ActorF2 *o);

#endif
