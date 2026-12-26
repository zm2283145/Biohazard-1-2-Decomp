/* FILE 2 ONLY | include > enemy_type_16_and_18_steps_f2.h */
#ifndef ENEMY_TYPE_16_AND_18_STEPS_F2_H
#define ENEMY_TYPE_16_AND_18_STEPS_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "job.h"
#include "npc.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"
#include "zone.h"
#include "clearbytes.h"
#include "game_player_types.h"

/* A room item, as far as where it is. */
typedef struct {
    Vec3 at;
    u8 unkC[0x30];
} ItemRoomSpot;

extern u8 gFrameStep;
extern SpeedRow gEnemySpeeds[];
extern ItemRoomSpot D_003967D8[];

void Actor_ChangeMotion(ActorF2 *a, s32 motion, f32 start);
void hand_actor_over_to_target();
s8 Nav_NextPoint();
s16 func_00346C50();
s16 S16_ClampAbs(s16 v, s16 lim);
f32 Math_SafeSqrt(f32 x);
void Char_StartMotionIfNew(DrawObjFull *, s32, f32);
void Enemy16_ChooseStep();
s8 test_actor_and_related_flag176_bit_zero_candidate();
void func_0058D5F0();
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void Enemy_ChangeAction(ActorF2 *a, u8 act, u8 step);

void Enemy16_StepBiteHeldTarget(ActorF2 *o);
void Enemy18_StepGoToItem(ActorF2 *o);

#endif
