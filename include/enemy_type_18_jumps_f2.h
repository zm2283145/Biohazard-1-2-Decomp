/* FILE 2 ONLY | include > enemy_type_18_jumps_f2.h */
#ifndef ENEMY_TYPE_18_JUMPS_F2_H
#define ENEMY_TYPE_18_JUMPS_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "clearbytes.h"

extern u8 gFrameStep;
extern f32 D_0024928C;

void Actor_ChangeMotion(ActorF2 *a, s32 motion, f32 start);
void hand_actor_over_to_target();
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void func_003404F0();
void attach_contact_descriptor_from_three_banks_to_owner_packet();
u16 Enemy_GetBearingToPlayer();
void func_0065A050(Thing *, f32, f32);
s32 Enemy18_FallAndLand();
void Enemy_PickNextAction();
s32 Enemy_HasTouchedCharacter();
s32 Enemy18_ClaimTargetSide(ActorF2 *o);
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step);

void Enemy18_StepJump(ActorF2 *o);
void Enemy18_StepJumpAtTarget(ActorF2 *o);
void Enemy18_StepJumpDown(ActorF2 *o);

s16 S16_ClampAbs();
void Enemy18_StepJumpToSide(ActorF2 *o);

#endif
