/* FILE 2 ONLY | include > gamma_hunter_start_and_grab_f2.h */
#ifndef GAMMA_HUNTER_START_AND_GRAB_F2_H
#define GAMMA_HUNTER_START_AND_GRAB_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

extern u8 gFrameStep;
extern EnemyRowByte gEnemySetsDead[];
extern Vec3 D_006D6330;
extern Vec3 D_006D6340;
extern f32 kTwoPi;
extern FourFloats *D_0023AB70[];
extern s32 D_00249B54[];
extern s32 D_00249B58[];

void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate();
void GammaHunter_PlayMotion(Thing *, s32, f32);
void GammaHunter_StartAction();
void GammaHunter_SetStepTimers();
void GammaHunter_RestartMotion(DrawObjFull *o);

void GammaHunter_StartF2(ActorF2 *o);
void GammaHunter_GrabSwallowFront(ActorF2 *t);
void GammaHunter_GrabSwallowJump(ActorF2 *t);

#endif
