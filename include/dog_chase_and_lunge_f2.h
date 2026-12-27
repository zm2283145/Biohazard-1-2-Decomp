/* FILE 2 ONLY | include > dog_chase_and_lunge_f2.h */
#ifndef DOG_CHASE_AND_LUNGE_F2_H
#define DOG_CHASE_AND_LUNGE_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "job.h"
#include "object.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "vu0.h"
#include "enemy_f2_steps.h"

extern u8 gFrameStep;
extern SpeedRow gEnemySpeeds[];
extern s32 gNavNodeCount;

u16 random_number(s32 n);
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
void Dog_StartAction();
void Dog_UpdateHeadTrack();
s16 func_00346C50();
s16 S16_ClampAbs(s16 v, s16 lim);
void Enemy_UpdateChaseGoal();
u8 Thing_IsPlayerHidden(Thing *t, s8 player);
void attach_contact_descriptor_from_three_banks_to_owner_packet();
s32 Enemy_TakeCachedTarget();
void Dog_PickIdleStepF2();
void Dog_ChooseAction();
void Dog_StartStepTimers();

void Dog_ChaseStepF2(ActorF2 *o);
void Dog_StepTurnRound(ActorF2 *o);
void Dog_StepTurnAndLunge(ActorF2 *o);
void Dog_ChooseNextAction(ActorF2 *o);
void Dog_MoveByMotionStep(ActorF2 *o);

extern Vec3 D_006DA988;
extern EnemyRowByte D_0071A074[];
extern f32 D_00239D30;
extern f32 D_00249298;

void Dog_BiteHeldTarget(ActorF2 *o);

void Enemy_UpdateRouteGoal();
s32 Thing_PickTarget();
void Dog_ChooseByDistance();
void Dog_RoamStepF2(ActorF2 *o);

typedef struct {
    u8 unk0[0xD18];
    s8 runFrame;
} DogRun;

extern SpeedRow gEnemySpeedsColumn1[];

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void Dog_StartTurnToTarget();
void Dog_StartTurnToTargetSide();
void Dog_StepRunToTarget(ActorF2 *o);

#endif
