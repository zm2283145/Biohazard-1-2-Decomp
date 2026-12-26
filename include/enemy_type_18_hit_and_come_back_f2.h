/* FILE 2 ONLY | include > enemy_type_18_hit_and_come_back_f2.h */
#ifndef ENEMY_TYPE_18_HIT_AND_COME_BACK_F2_H
#define ENEMY_TYPE_18_HIT_AND_COME_BACK_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "enemy_type_16_and_18_steps_f2.h"

typedef struct TintQ {
    f32 v[4];
} TintQ __attribute__((aligned(16)));

extern u8 gFrameStep;
extern f32 D_0024928C;
extern f32 D_00249258;
extern TintQ D_007200E0;
extern EnemyRowByte gEnemySetsStartDelay[];
extern f32 D_0024929C;
extern Vec3 D_00720228;
extern EnemyRowByte gEnemySetsDead[];
extern EnemyRowByte D_0071A05A[];
extern u8 D_249CF0[2];

void Actor_ChangeMotion(ActorF2 *a, s32 motion, f32 start);
void hand_actor_over_to_target();
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint();
void func_003404F0();
s32 Enemy18_FallAndLand();
s16 func_00346C50();
s16 S16_ClampAbs(s16 v, s16 lim);
s8 Enemy_GoToNearestItem();
void or_primary_animation_track_flags_82();
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void attach_contact_descriptor_from_three_banks_to_owner_packet();
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *, u8, f32, f32);
void request_spatial_actor_sound_bank12();
s32 Enemy_HasTouchedCharacter();
void func_00653F50();
void Effect_StartScaledAndTinted(s32 id, Mat44 *m, f32 *ofs, s16 life, f32 scale, f32 *tint);
s32 Enemy_ApplyHitDamage();
void Knockback_StartRandomPair();
s32 get_first_room_owner();
void Enemy_UpdatePlayerInterest(Thing *, f32, s32, f32, s32);
void Enemy_ChangeShape(ActorF2 *o, u8 shape);
u8 *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate();
void Enemy_ForgetTargets();
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step);
s32 Enemy18_PlaceOnTarget();
s8 func_0065A490();
u8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate();
void func_0065A050(Thing *, f32, f32);

u8 Enemy18_TakeHitSecondKind(ActorF2 *o, ActorF2 *by);
void Enemy18_StepJumpToNearItem(ActorF2 *o);
void Enemy18_StepFallOutInTurn(ActorF2 *o);
void Enemy18_StepComeBackIn(ActorF2 *o);
void Enemy18_StepClingToTarget(ActorF2 *o);

#endif
