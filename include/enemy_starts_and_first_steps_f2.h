/* FILE 2 ONLY | include > enemy_starts_and_first_steps_f2.h */
#ifndef ENEMY_STARTS_AND_FIRST_STEPS_F2_H
#define ENEMY_STARTS_AND_FIRST_STEPS_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

typedef struct {
    u8 a;               /* 0x00 */
    u8 b;               /* 0x01 */
    u8 shape;           /* 0x02 */
    u8 shadow;          /* 0x03 */
} StartLook;

extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern EnemyRowByte gEnemySetsDead[];
extern u32 gEventFlags[];
extern s32 D_0024A3F0;
extern Vec3 D_0074E948;
extern s32 D_002496FC[];
extern FourFloats *D_00249700[];
extern StartLook D_0073F2D0[];    /* by variant */
extern void (*D_0073F170[])();    /* by variant */
extern s32 D_0073F2B8[];    /* the hit shapes */
extern s32 D_24A1A8[2];    /* the shadows */
extern EnemyRowByte gEnemySetsReleased[];
extern s32 gNavNodeCount;
extern SpeedRow gEnemySpeedsColumn1[];
extern s32 D_00249C34[];
extern s32 D_00249C38[];
extern FourFloats *D_00249C3C[];

void Actor_ChangeMotion(ActorF2 *a, s32 motion, f32 start);
void hand_actor_over_to_target();
void func_00595390(s16 a, u8 b, f32 d, s16 c, s32 mode);
void func_00701F10(Thing *, s32, u8, f32, f32);
void clear_active_byte_zero_for_both_actor_animation_track_banks();
void *Effect_SpawnWithCounter();
void func_00701FE0();
u16 random_number(s32 n);
void Actor_PlayMotionOnAllTracks();
s32 Thing_PickTarget();
void func_0056A330(ActorF2 *a, u8 act, u8 step);
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Enemy_PlayOrContinueMotion();
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
void Enemy_ResetTimersForAction();
f32 Coll_GetFloorHeight();
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start, f32 blend);
s16 func_00346C50();
s16 S16_ClampAbs(s16 v, s16 lim);
void Char_StartMotionIfNew(DrawObjFull *, s32, f32);
void Enemy16_ChooseStep();
void func_0058DBF0();
void Enemy_UpdateChaseGoal();
void Enemy16_SetStepTimer(ActorF2 *o);
void func_0058DA60();
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate();
void Effect_Spawn54AtOffset();
void Light_SpawnFollowFlash();
void request_bank1_sound_no_owner();
void attach_contact_descriptor_from_three_banks_to_owner_packet();
void Enemy60_StartAction();
void *memset();

void Enemy12_Start(ActorF2 *o);
void Enemy12_StepWatchForTarget(ActorF2 *o);
void Enemy16_Start(ActorF2 *o);
void Enemy16_StepChase(ActorF2 *o);
void Enemy48_Start(ActorF2 *o);
void Enemy58_Start(ActorF2 *o);
void Enemy18_StepGetUp(ActorF2 *o);
void Enemy41_StepDropIn(ActorF2 *o);
void Enemy60_StepSpark(ActorF2 *o);

#endif
