#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > enemy_type_44_choose_next_step_f2.h */
#ifndef ENEMY_TYPE_44_CHOOSE_NEXT_STEP_F2_H
#define ENEMY_TYPE_44_CHOOSE_NEXT_STEP_F2_H

#include "enemy_type_44_spot_and_turn_f2.h"
#include "game.h"
#include "enemy_type_44_work_f2.h"
#include "options.h"
#include "model.h"



s32 get_first_room_owner();
u16 random_number(s32 n);
void Enemy44_SetStepTimer(ActorF2 *o);
s8 Enemy44_AnswerNearestPlayer(ActorF2 *o);

void Enemy44_ChooseNextStep(ActorF2 *o);

#endif
#endif
