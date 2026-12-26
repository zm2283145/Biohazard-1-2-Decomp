#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > enemy_steps_and_timers_f2.h */
#ifndef ENEMY_STEPS_AND_TIMERS_F2_H
#define ENEMY_STEPS_AND_TIMERS_F2_H

#include "common.h"
#include "object.h"
#include "actord.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"

/* A spot to hide in: its room. */
typedef struct {
    s8 room;
    u8 unk1[0xF];
} HideSpot;

/* Its model, as far as the bones that reach out. */
typedef struct {
    u8 unk0[0x82C];
    Mat44 *spine;       /* 0x82C */
    Mat44 *neck;        /* 0x830 */
    u8 unk834[0x40];
    BonePlace *head;    /* 0x874 */
} ChaserModel;

extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern EnemyRowByte D_0071A069[];
extern EnemyRowByte D_00760670[];
extern f32 D_0024928C;
extern EnemyRowByte D_0071A05A[];
extern EnemyRowByte D_0071A054[];
extern EnemyRowByte D_00760650[];
extern HideSpot D_007530B0[];    /* the spots to hide in */
extern Vec3 D_0071F728;
extern Vec3 D_00717D90;
extern f32 D_002492E0;
extern s8 D_0024B26C;    /* 1 while its motion ended this frame */

s16 Enemy_RollWaitByDifficulty(Thing *t, u8 p);
void func_005D8C20();
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void Thanatos_SetMotion(Thing *, s32, u8, f32, f32);
void Thanatos_ChooseNext();
void Actor_ClearTrackRestartMarks();
u16 random_number(s32 n);
void Effect_StartPairAtPoint();
void Scissortail_StartMotion();
void Vec3_Add();
void Enemy_ForgetTargets();
void or_primary_motion_track_flags_82();
void Actor_ChangeMotionSlow(ActorD *, s32, f32);
s16 Enemy_RandomWaitFrames();
void Licker_PickStepVariant();
s32 Spots_Get();
s32 func_005DA920();
void Effect_SpawnForEnemy();
void Scissortail_SetAction();
void Quat_FromDirections();
void Enemy_RunHitReaction();
void Caterpillar_SetMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void Caterpillar_ChooseNextF2();
s32 Enemy_IsRunHere();
s32 Thanatos_CompareDoorFloor();
s32 Thanatos_PickRoomNode();

void Enemy12_ReachForHead(ActorF2 *o, s32 step, f32 from, f32 to);
void Enemy32_StepComeOutOfHiding(ActorF2 *o);
void Scissortail_StepCallOut(ActorF2 *o);
void Caterpillar_StepStunned(ActorF2 *o);
void Thanatos_StepStand(ActorF2 *o);
void Licker_SetStepTimers(ActorF2 *o);

typedef struct BiteSizes {
    f32 v[8];
} BiteSizes __attribute__((aligned(16)));

extern BiteSizes D_00717D70;

void Actor_PlayMotionOnAllTracks();
void func_0056A330(ActorF2 *a, u8 act, u8 step);
void *create_callback_task();
void Task_PinPartToTargetHead();
void request_spatial_actor_sound_bank12();
void Enemy12_StepHoldAndBite(ActorF2 *o);
void Sound_StartFromBank();
s32 Enemy_TakeCachedTarget();
void Enemy12_StepStretchToTarget(ActorF2 *o);

#endif
#else
/* FILE 2 ONLY | include > enemy_steps_and_timers_f2.h */
#ifndef ENEMY_STEPS_AND_TIMERS_F2_H
#define ENEMY_STEPS_AND_TIMERS_F2_H

#include "common.h"
#include "object.h"
#include "actord.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"

/* A spot to hide in: its room. */
typedef struct {
    s8 room;
    u8 unk1[0xF];
} HideSpot;

/* Its model, as far as the bones that reach out. */
typedef struct {
    u8 unk0[0x82C];
    Mat44 *spine;       /* 0x82C */
    Mat44 *neck;        /* 0x830 */
    u8 unk834[0x40];
    BonePlace *head;    /* 0x874 */
} ChaserModel;

extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern EnemyRowByte D_0071A069[];
extern EnemyRowByte D_00760670[];
extern f32 D_0024928C;
extern EnemyRowByte D_0071A05A[];
extern EnemyRowByte D_0071A054[];
extern EnemyRowByte D_00760650[];
extern HideSpot D_007530B0[];    /* the spots to hide in */
extern Vec3 D_0071F728;
extern Vec3 D_00717D90;
extern f32 D_002492E0;
extern s8 D_0024B26C;    /* 1 while its motion ended this frame */

s16 Enemy_ScaleDifficultyWait(Thing *t, u8 p);
void func_005D8C20();
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void func_006C4300(Thing *, s32, u8, f32, f32);
void func_006C4410();
void clear_active_byte_zero_for_both_actor_animation_track_banks();
u16 random_number(s32 n);
void Effect_StartPairAtPoint();
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy();
void func_003404F0();
void Enemy_ForgetTargets();
void or_primary_animation_track_flags_82();
void Actor_ChangeMotionSlow(ActorD *, s32, f32);
s16 Enemy_RandomWaitFrames();
void Licker_PickStepVariant();
s32 Spots_Get();
s32 func_005DA920();
void Effect_SpawnForEnemy();
void Scissortail_SetAction();
void build_direction_pair_quaternion_from_normalized_sum_candidate();
void Enemy_RunHitReaction();
void Caterpillar_SetMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void Caterpillar_ChooseNextF2();
s32 Enemy_IsRunHere();
s32 func_006D0CA0();
s32 Thanatos_PickRoomNode();

void Enemy12_ReachForHead(ActorF2 *o, s32 step, f32 from, f32 to);
void Enemy32_StepComeOutOfHiding(ActorF2 *o);
void Scissortail_StepCallOut(ActorF2 *o);
void Caterpillar_StepStunned(ActorF2 *o);
void Thanatos_StepStand(ActorF2 *o);
void Licker_SetStepTimers(ActorF2 *o);

typedef struct BiteSizes {
    f32 v[8];
} BiteSizes __attribute__((aligned(16)));

extern BiteSizes D_00717D70;

void Actor_PlayMotionOnAllTracks();
void func_0056A330(ActorF2 *a, u8 act, u8 step);
void *create_callback_task();
void func_0054CF20();
void request_spatial_actor_sound_bank12();
void Enemy12_StepHoldAndBite(ActorF2 *o);

#endif
#endif
