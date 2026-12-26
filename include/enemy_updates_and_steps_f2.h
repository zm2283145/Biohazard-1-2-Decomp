/* FILE 2 ONLY | include > enemy_updates_and_steps_f2.h */
#ifndef ENEMY_UPDATES_AND_STEPS_F2_H
#define ENEMY_UPDATES_AND_STEPS_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "actord.h"
#include "row_views_f2.h"
#include "effect.h"

/* A turn: three angles and a spare. */
typedef struct {
    s16 x;              /* 0x00 */
    s16 y;              /* 0x02 */
    s16 z;              /* 0x04 */
    s16 w;              /* 0x06 */
} Turn4;

/* The least and the most of a turn. */
typedef struct {
    s16 lo;
    s16 hi;
} TurnLimit;

/* The limits of the turn on either side. */
typedef struct {
    TurnLimit of[2];
} TurnLimits;

/* An enemy, as far as how long until it breathes again. */
typedef struct {
    u8 unk0[0xD62];
    s16 breath;
} BreathWait;

/* The frame at which the motion of enemy types 11 and 14 starts, by variant. */
typedef struct {
    u8 byVariant[5];
} StartFrames;

/* The eight motions that enemy types 11 and 14 mix in. */
typedef struct {
    u8 any[8];
} IdleMotions __attribute__((aligned(8)));

/* The motion of enemy types 11 and 14, by variant. */
typedef struct {
    u8 byVariant[4];
} MainMotions __attribute__((aligned(4)));

extern StartFrames D_00249C78
    __attribute__((aligned(4)));    /* copied a word at a time */
extern IdleMotions D_00249C80;
extern MainMotions D_00249C88;
extern u8 gFrameStep;
extern f32 D_0024928C;
extern u32 gEventFlags[];
extern ActorF2 *gCaterpillarTarget;
extern EnemyRowByte gEnemySetsReleased[];
extern EnemyRowByte D_0071A052[];
extern EnemyRowByte gEnemySetsStartDelay[];
extern Vec3 D_0074E958;
extern f32 D_002492E0;
extern DrawObjFull *D_0024B264;
extern ActorF2 *gCaterpillarAttacker;
extern TurnLimits D_002497B0;    /* for each of the two spots */
extern u8 D_0024B250;
extern void (*D_0074C830[])(ActorF2 *o);
extern Vec3 D_0071CE68;    /* how fast it jumps */
extern f32 D_002492E4;

void request_spatial_actor_sound_bank12();
void clear_active_byte_zero_for_both_actor_animation_track_banks();
u16 random_number(s32 n);
void func_003404F0();
void EvFlag_PutAsOurs(s32 id, s32 on);
void Enemy_PlayOrContinueMotion();
s16 func_00346C50();
f32 Math_SafeSqrt(f32 x);
void Char_StartMotionIfNew(DrawObjFull *, s32, f32);
void Enemy16_ChooseStep();
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void Enemy_DecayKnockDown();
void Char_RotatedDisplacement();
void enqueue_work_pointer_with_tags2_7();
void send_once_actor_event_from_four_scenario_tables_candidate();
void activate_actor_animation_track_banks();
void Enemy_SwitchAction(ActorF2 *a, u8 act, u8 step);
void Caterpillar_SetMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s16 Enemy_TurnTowardPosF2();
s32 Caterpillar_IsPlayerNearAfterFrame(ActorF2 *o, f32 frame);
void AlphaHunter_SetMotion(ActorD *, s32, f32);
void Player_CountHit();
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Enemy_SwitchTargetToAttacker();
void attach_contact_descriptor_from_three_banks_to_owner_packet();
s32 Enemy_TakeCachedTarget();
void Caterpillar_ChooseNextF2();
void initialize_animation_channel(DrawObjFull *, s32, s32, s32, f32);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, u16 layer, f32 speed, s32 which);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *, u16, f32, f32);

void Enemy11_Update(ActorF2 *o);
void Thanatos_Update(ActorF2 *o);
void Enemy48_StepSpinAndDrift(ActorF2 *o);
void Enemy16_StepLungeToBank(ActorF2 *o);
void Enemy18_SetStepTimer(ActorF2 *o);
void AlphaHunter_StepJumpIn(ActorF2 *o);
void Caterpillar_StepRise(ActorF2 *o);

#endif
