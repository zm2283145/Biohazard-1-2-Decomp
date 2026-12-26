/* FILE 2 ONLY | include > enemy_type_32_steps_f2.h */
#ifndef ENEMY_TYPE_32_STEPS_F2_H
#define ENEMY_TYPE_32_STEPS_F2_H

#include "common.h"
#include "effect.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "actord.h"
#include "row_views_f2.h"

extern u8 gFrameStep;
extern EnemyRowByte D_0071A069[];
extern u32 gEventFlags[];
extern SpeedRow gEnemySpeeds[];
extern Vec3 D_0071C490;
extern s32 gNavNodeCount;
extern Vec3 D_0071C4C8;
extern Vec3 D_0071C4D8;
extern f32 D_002492E0;

f32 Enemy32_SteerAlongNav();
s8 Enemy32_ChooseAttack();
void func_005D8C20();
void func_003404F0();
s32 Thing_PickTarget();
void Actor_ChangeMotionSlow(ActorD *, s32, f32);
s32 func_005DA710();
s8 Nav_NextPoint();
void Enemy32_ChooseNextAction();
s16 func_00346C50(const f32 *a, const f32 *b);
s16 S16_ClampAbs(s16 v, s16 lim);
void Actor_SetAction();
f32 flAbs(f32 x);

s8 Enemy32_CheckWallAhead(ActorF2 *o, f32 far);
void Enemy32_StepChase(ActorF2 *o);
void Enemy32_StepTurnToRoute(ActorF2 *o);
void Enemy32_ChooseNearStep(ActorF2 *o);
void Enemy32_StepWalkToSpot(ActorF2 *o);

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
void Enemy32_UpdateChaseGoal(Thing *t, s32 restart);

extern void (*gHitEffects[])();

s32 get_first_room_owner();
void Vec3_Sub();
void Enemy_ChooseApproach();
void func_005D9440();
void func_005D9490();
void Enemy_PickAttackStep();
void Enemy_RollStepTimer();
void request_spatial_actor_sound_bank12();
void *Enemy_FindAttacker();
s32 Enemy_ApplyHitDamage();
void clear_class_zero_actor_d2c_word_candidate();
s8 Enemy32_ChooseAttack(ActorF2 *o);
void Enemy32_ChooseNextAction(ActorF2 *o);
void Enemy32_StepAlongEdge(ActorF2 *o);
u8 Enemy32_TakeHit(ActorF2 *o);

typedef struct {
    s16 turn;
    s16 unk2[7];
} PerchTurn2;

extern PerchTurn2 D_007530B2[];
extern s32 D_0071E3C8[];
extern s32 D_0071E3CC[];
extern s32 D_00249CA0[];
extern s32 D_00249CA4[];
extern FourFloats *D_00249CA8[];
extern EnemyRowByte D_0071A05A[];
extern EnemyRowByte D_0071A052[];
extern EnemyRowByte gEnemySetsReleased[];

void EvFlag_PutAsOurs();
void func_005D9E40();
void *Effect_SpawnForEnemy();
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Enemy32_StepWalkToPerch(ActorF2 *o);
void Enemy32_Init(ActorF2 *o);

#endif
