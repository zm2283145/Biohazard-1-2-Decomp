/* FILE 2 ONLY | include > gamma_hunter_update_f2.h */
#ifndef GAMMA_HUNTER_UPDATE_F2_H
#define GAMMA_HUNTER_UPDATE_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"

extern void (*D_00718440[])();
extern u8 D_007184D8[];

void Enemy_DecayKnockDown();
void enqueue_work_pointer_with_tags2_7();
void Enemy_RunKnockbacks();
f32 Enemy_MeasureTargetDistance();
s16 Thing_GetTargetAngle();
u8 GammaHunter_TakeHitF2();
void GammaHunter_SetStepTimers();
void GammaHunter_UpdateWaterFloor();
void GammaHunter_ApplyRootMotion();
void *memset();

void GammaHunter_UpdateF2(ActorF2 *o);

#endif
