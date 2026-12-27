/* FILE 2 ONLY | include > enemy_lunge_and_come_back_f2.h */
#ifndef ENEMY_LUNGE_AND_COME_BACK_F2_H
#define ENEMY_LUNGE_AND_COME_BACK_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"
#include "clearbytes.h"

/* A model, as far as its head. */
typedef struct {
    u8 unk0[0x854];
    BonePlace *head;
} SwarmModel;

extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern EnemyRowByte gEnemySetsDead[];
extern f32 D_00239D30;
extern EnemyRowByte D_0071A05A[];
extern u8 gRoomVariant[];
extern u8 gEnemySetTimer[];
extern EnemyRowByte D_0071A073[];
extern f32 D_00715C70[];    /* the three places */
extern s32 D_00249CB0[];
extern FourFloats *D_00249CC0[];
extern s32 D_00249CB8[];
extern s32 D_00249CBC[];
extern Vec3 D_00715C80;    /* where the splash is */

void request_spatial_actor_sound_bank12();
u16 random_number(s32 n);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy();
void Enemy_ForgetTargets();
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void attach_contact_descriptor_from_three_banks_to_owner_packet();
u8 *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate();
void Crow_SetMotion(Thing *t, s32 motion, f32 start);
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void Crow_StartActionF2();
void Enemy_EnterActionStep();
void func_00548D70();
void Dog_StraightenUpperBody();
void Dog_StartStepTimers();
void Dog_StartSetupMotion();
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase();
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void Actor_PlayOrContinueMotion();
void Effect_SpawnScaled(s32, void *, f32 *, s32, f32);

void Enemy_StartLurking(ActorF2 *o);
void Enemy_StepLungeOut(ActorF2 *o);
void Crow_StepFadeAndReturn(ActorF2 *o);
void Enemy49_StepFadeAndReturn(ActorF2 *o);
void Scissortail_StepFlyBack(ActorF2 *o);
void Dog_StartF2(ActorF2 *o);

#endif
