/* FILE 2 ONLY | include > enemy_type_44_hold_and_hurt_f2.h */
#ifndef ENEMY_TYPE_44_HOLD_AND_HURT_F2_H
#define ENEMY_TYPE_44_HOLD_AND_HURT_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actor_f2.h"
#include "row_views_f2.h"
#include "game.h"
#include "parts_model_f2.h"

typedef s16 InterestRow[10];

/* A material, as far as its colours. */
typedef struct {
    f32 a;              /* 0x00 */
    f32 dif[3];         /* 0x04 */
    f32 unk10[5];
    f32 amb[3];         /* 0x24 */
    f32 q[7];           /* 0x30 */
} MaterialColours;

/* A model, as far as its material. */
typedef struct {
    u8 unk0[0x10];
    u16 material;
} ModelMaterial;

/* The two timers with which it fades. */
typedef struct {
    u8 unk0[0xD42];
    s16 a;              /* 0xD42 */
    s16 b;              /* 0xD44 */
} FadeTimers;

extern u8 gFrameStep;
extern FourFloats *D_0024A608[4];
extern void (*D_00750830[])(ActorF2 *);
extern EnemyRowByte gEnemySetsDead[];
extern Vec3 D_00750880, D_00750850;
extern f32 D_00249154;
extern EnemyRowByte D_00760670[];
extern u32 gEventFlags[];
extern MaterialColours gMaterials[];

s32 get_first_room_owner();
s8 Enemy44_AdvanceMotions(Thing *t, f32 speed);
void Enemy44_PickMotion();
s8 test_actor_and_related_flag176_bit_zero_candidate();
s32 Enemy_CheckDeathOrHit();
void func_0070DE40();
void request_spatial_actor_sound_bank12();
void conditionally_encode_actor_action_and_flush_changed_record_candidate();
void flvecApplyMat33_2(void *, const void *);
void func_003404F0();
void spawn_scaled_effect_by_table(f32 *, s32, f32);
f32 Enemy44_HurtFirstPart(ActorF2 *o, s16 n);
void Enemy44_StartGlowChange();
void Enemy44_StartTrackMotion(DrawObjFull *, s32, u16, f32);
u16 random_number();
s8 Enemy44_AnswerNearestPlayer();
void func_0070D990();
void Enemy_ChooseApproachStep();
s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *, DrawObjFull *, u32, s32, f32);
f32 flvecCalcDistance(const void *a, const void *b);
s16 Enemy44_GetTurnTo();
void Enemy44_SetStepTimer();
void EvFlag_PutAsOurs();

void Enemy44_StepHoldTarget(ActorF2 *o);
void Enemy44_RunHurtAction(ActorF2 *o);
void Enemy44_StepHurt(ActorF2 *o);
void Enemy44_ChooseStep(ActorF2 *o);
void Enemy44_StepDie(ActorF2 *o);

#endif
