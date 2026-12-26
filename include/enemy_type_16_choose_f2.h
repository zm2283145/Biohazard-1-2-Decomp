/* FILE 2 ONLY | include > enemy_type_16_choose_f2.h */
#ifndef ENEMY_TYPE_16_CHOOSE_F2_H
#define ENEMY_TYPE_16_CHOOSE_F2_H

#include "common.h"
#include "enemy_starts_and_first_steps_f2.h"

typedef s16 InterestRow[10];

void func_0058D5F0();
void Enemy_ResetToIdle();
void activate_actor_animation_track_banks();

void Enemy16_StepTurnRound(ActorF2 *o);
void Enemy16_ChooseStep(ActorF2 *o);

#endif
