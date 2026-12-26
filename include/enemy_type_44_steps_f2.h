/* FILE 2 ONLY | include > enemy_type_44_steps_f2.h */
#ifndef ENEMY_TYPE_44_STEPS_F2_H
#define ENEMY_TYPE_44_STEPS_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "effect.h"
#include "row_views_f2.h"

extern DrawObjFull gPlayers[];
extern u8 gFrameStep;
extern f32 D_0024928C;
extern s32 gNavNodeCount;
extern PlayerPlace D_00476E08[];
extern u32 D_0023BE14;
extern ActorF2 *gEnemyList;
extern s8 D_00750AC0[];    /* by motion: the foot it starts on */

s16 Enemy_ScaleDifficultyWait(Thing *t, u8 p);
void request_spatial_actor_sound_bank12();
u16 random_number(s32 n);
void func_003404F0();
s32 Thing_PickTarget();
s16 func_00346C50(const f32 *a, const f32 *b);
s16 S16_ClampAbs(s16 v, s16 lim);
void Enemy_UpdateChaseGoal();
s16 Enemy44_GetTurnTo();
s8 Enemy44_AdvanceMotions(Thing *t, f32 speed);
s32 func_0070F8F0();
void Enemy44_ChooseStep();
void Enemy44_StartTrackMotion(DrawObjFull *o, s32 motion, u16 track, f32 start);
void func_0070D990();
void Enemy_UpdateRouteGoal();

void Enemy44_StepRouteWalk(ActorF2 *o);
void Enemy44_StepChase(ActorF2 *o);
void Enemy44_PickMotion(ActorF2 *o, s32 how, s32 motion);
void Enemy44_StartMotions(ActorF2 *o);
void Enemy44_SetStepTimer(ActorF2 *o);
void Enemy44_SendPart(ActorF2 *o, u8 n);

#endif
