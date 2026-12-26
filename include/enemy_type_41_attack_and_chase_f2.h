/* FILE 2 ONLY | include > enemy_type_41_attack_and_chase_f2.h */
#ifndef ENEMY_TYPE_41_ATTACK_AND_CHASE_F2_H
#define ENEMY_TYPE_41_ATTACK_AND_CHASE_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "row_views_f2.h"
#include "enemy_set_route_steps_f2.h"

/* An enemy, as far as how long it has chased. */
typedef struct {
    u8 unk0[0xD62];
    s16 frames;         /* 0xD62 */
    u8 unkD64[2];
    s16 unkD66;
} ChasingEnemy;

/* An enemy, as far as the push of its leap. */
typedef struct {
    u8 unk0[0xD5C];
    f32 push;
} LeapingEnemy;

extern SpeedRow gEnemySpeeds[];
extern SpeedRow gEnemySpeedsColumn1[];
extern u8 gFrameStep;
extern s16 D_0071A140[8], D_0071A110[8], D_0071A0B6[8], D_24A5D8[4];
extern ActorF2 *D_0024B2EC, *D_0024B2C4;
extern f32 D_0024B2E4, D_0024B2E0, D_0024B2DC, D_0024B2BC, D_0024B2B8, D_0024B2B4;
extern SpeedRow gEnemySpeedsColumn2[];
extern u8 D_24A5C0[8], D_24A588[8];
extern s16 D_007501E0[];
extern s16 D_007501D0[];
extern s16 D_0074FFF0[];
extern s16 D_0074FFE0[];
extern f32 D_002492C4;
extern EnemyRowByte D_0071A052[];
extern ActorF2 *D_0024B2C4;
extern u8 D_0024B2AC, D_0024B2B0;
extern u32 gEventFlags[];
extern void (*D_0074FF30[])(ActorF2 *);

f32 Math_SafeSqrt(f32 x);
void func_00708360(Thing *, s32, u8, f32, f32);
void func_00701F10(Thing *, s32, u8, f32, f32);
void request_spatial_actor_sound_bank12();
s32 Enemy_IsRunByThisMachine();
s32 Thing_IsInView();
s32 Thing_PickTarget();
void clear_active_byte_zero_for_both_actor_animation_track_banks();
s8 tick_actor_animation_tracks_candidate(DrawObjFull *, f32);
s32 Player_OwnsActorRoom();
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *, void *, s32, s32, f32);
void Enemy_ResetShapesAndDecide();
s8 func_00708A50();
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
s16 Enemy_TurnTowardPosF2(Thing *t, void *goal, s16 step, u16 view, s8 frames);
s32 func_00705AA0();
void attach_contact_descriptor_from_three_banks_to_owner_packet();
s32 func_00701F00();
s32 Enemy41_PickCloseAttack();
void func_00701FE0();
s8 Actor_IsLineBlocked();
void func_00705530();
void func_006FF600();
s32 Enemy_AttackIsActive();
s32 Motion_IsInHitWindow(ActorF2 *a);
f32 Thing_GetPlayerDistance();
void Enemy_UpdatePlayerInterest(Thing *, f32, s32, f32, s32);
void Enemy_SpawnEffect80OnBody();
s32 Enemy41_TakeHit();
void Enemy_DecayKnockDown();
void send_once_actor_event_from_four_scenario_tables_candidate();
void Actor_MoveByMotionStep();
void Char_RotatedDisplacement();
void *memset();
void Enemy41_TurnHeadToTarget();
void enqueue_work_pointer_with_tags2_7();
void Npc_ApplyBoneAngles();
void conditionally_encode_actor_action_and_flush_changed_record_candidate();

void Enemy41_Update(ActorF2 *o);
void Enemy41_StepChase(ActorF2 *o);
void Enemy41_StepChaseB(ActorF2 *o);
void Enemy41_StepAttack(ActorF2 *o);
void Enemy41_StepAttackB(ActorF2 *o);

#endif
