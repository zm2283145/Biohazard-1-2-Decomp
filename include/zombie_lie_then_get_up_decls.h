/* BOTH GAMES | include > zombie_lie_then_get_up_decls.h */
#ifndef ZOMBIE_LIE_THEN_GET_UP_DECLS_H
#define ZOMBIE_LIE_THEN_GET_UP_DECLS_H

#include "common.h"
#include "zombie_script_f1.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "zombie_home.h"
#include "gamma_hunter_f1.h"
#include "partner_ai.h"
#include "actor_motion_step.h"
#include "game_enemies_targeting_decls.h"
#include "game_enemies_zombie_decls.h"
#include "shared_decls.h"
#include "game_enemies_types.h"
#include "game_enemies_zombie_types.h"
#include "gamma_hunter.h"
#include "room_model_turn.h"
#include "game_enemies_zombie_file_types.h"
#include "enums/act_zombie.h"

void Enemy_EnterState(Thing *t, s32 act, s32 step);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
extern Row60S D_0071A04E[];
extern u8 gFrameStep;
void Enemy_ForgetTargets(Thing *t);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);
s32 Enemy_IsRunByThisMachine(Thing *t);
extern u8 gFrameStep;
extern EnemySet gEnemySets[];

#endif
