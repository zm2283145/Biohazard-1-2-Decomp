/* FILE 2 ONLY | include > enemy_type_41_wander_and_stalk_f2.h */
#ifndef ENEMY_TYPE_41_WANDER_AND_STALK_F2_H
#define ENEMY_TYPE_41_WANDER_AND_STALK_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "enemy_brain_steps_f2.h"

/* An enemy, as far as how long it has chased. */
typedef struct {
    u8 unk0[0xD62];
    s16 frames;         /* 0xD62 */
    u8 unkD64[2];
    s16 unkD66;
} ChaseFrames;

/* An enemy, as far as how long its target has been far from it and near it. */
typedef struct {
    u8 unk0[0xD62];
    s16 unkD62;
    s16 unkD64;
    s16 unkD66;
} StalkFrames;

extern ActorF2 *D_0024B2EC;
extern f32 D_0024B2E4;
extern f32 D_0024B2E0;
extern EnemyRowShort D_0071A0C2[];
extern s16 D_0024A5A0[4];
extern f32 D_0024B2BC;
extern f32 D_0024B2B8;
extern f32 D_0024B2B4;
extern u8 gFrameStep;
extern SpeedRow gEnemySpeeds[];
extern s16 D_0071A0B6[8];
extern s16 D_24A5D8[4];
extern ActorF2 *D_0024B2C4;
extern f32 D_0024B2DC;
extern EnemyRowShort D_0071A0BC[];

f32 Math_SafeSqrt(f32 x);
s32 Enemy41_PickCloseAttack();
void func_00702220();
void func_00701F10(Thing *, s32, u8, f32, f32);
void func_00701FE0();
void func_00708360(Thing *, s32, u8, f32, f32);
s32 Thing_IsInView();
s32 Thing_PickTarget();
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 Player_OwnsActorRoom();
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 c, s32 d, f32 range);
void Enemy_ResetShapesAndDecide();
s8 func_00708A50();
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
s16 Enemy_TurnTowardPosF2();
s32 func_00705AA0();
s32 func_00701F00();
s8 Actor_IsLineBlocked();
s32 Enemy_NoticeBrainTargetB(ActorF2 *a, s32 x, f32 y);
void Thanatos_PickAttackSecondCopy();
void func_007086A0();
u16 random_number();
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
u8 func_006FFCC0();
s32 func_006FFC20();
u8 func_00705B40();

void Enemy41_StepWander(ActorF2 *o);
void Enemy41_StepWanderB(ActorF2 *o);
void Enemy41_StepStalk(ActorF2 *o);
void Enemy41_StepStalkB(ActorF2 *o);

#endif
