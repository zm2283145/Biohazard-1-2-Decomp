/* FILE 2 ONLY | include > enemy_death_and_door_steps_f2.h */
#ifndef ENEMY_DEATH_AND_DOOR_STEPS_F2_H
#define ENEMY_DEATH_AND_DOOR_STEPS_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "thing.h"
#include "actord.h"
#include "game.h"
#include "actor_f2.h"

extern u8 gFrameStep;
extern u16 gOptionsRoom[];
extern EnemyRowByte D_0071A074[];    /* by set: how it died */
extern SpeedRow gEnemySpeeds[];
extern EnemyRowByte D_0071A05A[];    /* by set: how it comes back */
extern s8 D_0024B2A0;
extern f32 D_0024B2E4;
extern f32 D_0024B2E0;

u16 random_number(s32 n);
f32 Math_SafeSqrt(f32 x);
s8 Nav_NextPoint();
void GammaHunter_PlayMotion(Thing *, s32, f32);
void GammaHunter_StartAction();
void Enemy_ForgetTargets();
s32 get_first_room_owner();
void GammaHunter_AlignToFloor();
void func_006D36F0(Thing *, s32, u8, f32, f32);
void Enemy_RecoverFromHit();
s32 Thanatos_ScriptedTryRetarget();
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy();
void Scissortail_SetAction();
u8 *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate();
s32 func_00708AF0();
s16 Enemy_TurnTowardPosF2();
s16 Enemy_RandomWaitFrames();
s16 Enemy_ScaleDifficultyWait();
void select_variant_for_step();
void func_00701F10(Thing *, s32, u8, f32, f32);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate();
void func_00701FE0();
void Npc_PickRouteSpot();
void Enemy41_GlideToDoor();

void GammaHunter_StepDieForward(ActorF2 *o);
void GammaHunter_StepDieBackward(ActorF2 *o);
void Scissortail_StepDie(ActorF2 *o);
void Scissortail_StepComeBack(ActorF2 *o);
void Scissortail_SetStepTimersF2(ActorF2 *o);
void Enemy_StepHurtMotion(ActorF2 *o);
void Enemy_StepGoThroughDoor(ActorF2 *o);
void Enemy_StepWalkNavToDoor(ActorF2 *o);

#endif
