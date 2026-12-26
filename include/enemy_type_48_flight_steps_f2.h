/* FILE 2 ONLY | include > enemy_type_48_flight_steps_f2.h */
#ifndef ENEMY_TYPE_48_FLIGHT_STEPS_F2_H
#define ENEMY_TYPE_48_FLIGHT_STEPS_F2_H

#include "common.h"
#include "partner_ai.h"
#include "object.h"
#include "actor_f2.h"

extern Vec3 D_0074E948;
extern Vec3 D_0074E958;
extern u32 gEventFlags[];

s8 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos();
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
void Enemy_PlayOrContinueMotion();
void activate_actor_animation_track_banks();
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Enemy_TurnTowardPoint();
void flvecRotY(void *v, f32 angle);
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
void Enemy_SwitchAction(ActorF2 *a, u8 act, u8 step);
s16 func_00346C50();
u16 random_number(s32 n);
void Enemy_ChooseStepNearPoint();
s8 Nav_NeighbourToward(f32 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);

void Enemy48_StepFlyToSpot(ActorF2 *o);
void Enemy48_StepFlyRoute(ActorF2 *o);

#endif
