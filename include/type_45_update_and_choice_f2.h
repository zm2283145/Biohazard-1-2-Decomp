/* FILE 2 ONLY | include > type_45_update_and_choice_f2.h */
#ifndef TYPE_45_UPDATE_AND_CHOICE_F2_H
#define TYPE_45_UPDATE_AND_CHOICE_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "clearbytes.h"

extern u16 gOptionsScenario[];
extern f32 D_0024928C;
extern Vec3 D_0071CD60;
extern Vec3 D_0071CD70;
extern Vec3 D_0071CD50;
extern void (*D_0071CC50[])();
extern u8 D_0071CD30[];
extern EnemyRowByte D_0071A052[];

s32 Enemy_IsRunByThisMachine();
void Enemy45_SetStep();
void Enemy45_SetStepTimers();
s32 Enemy45_TryAttack();
void request_spatial_actor_sound_bank12();
void func_003404F0();
void Enemy45_GoOnWithMotion();
s32 Zombie_IsDeadToRespawnF2();
void Thing_UpdateTargetRelation();
void Enemy_DecayKnockDown();
s32 Enemy45_TakeHit();
void func_005EA0C0();
void Zone_CheckFloorSwitches();
void Char_RotatedDisplacement();
void enqueue_work_pointer_with_tags2_7();
void Enemy_RunKnockbacks();
void Enemy45_ApplyPushes();
void send_once_actor_event_from_four_scenario_tables_candidate();

void Enemy45_Update(ActorF2 *o);
void Enemy45_ChooseNextStep(ActorF2 *o);
void Enemy45_StepAttackFromAhead(ActorF2 *o);
void Enemy45_StepLieAtSpot(ActorF2 *o);

#endif
