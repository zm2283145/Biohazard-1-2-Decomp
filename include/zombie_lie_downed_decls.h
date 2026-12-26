/* BOTH GAMES | include > zombie_lie_downed_decls.h */
#ifndef ZOMBIE_LIE_DOWNED_DECLS_H
#define ZOMBIE_LIE_DOWNED_DECLS_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_zombie_decls.h"
#include "game_enemies_types.h"
#include "game_enemies_zombie_types.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_zombie.h"

void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
extern Row60S D_0071A04E[];
void Enemy_ForgetTargets(Thing *t);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);
void Enemy_EnterState(Thing *t, s32 act, s32 step);
s32 Enemy_IsRunByThisMachine(Thing *t);

#endif
