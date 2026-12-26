/* FILE 2 ONLY | include > type_45_walk_to_door_f2.h */
#ifndef TYPE_45_WALK_TO_DOOR_F2_H
#define TYPE_45_WALK_TO_DOOR_F2_H

#include "common.h"
#include "object.h"
#include "actor_f2.h"

extern Vec3 D_0071CD50;

s8 tick_actor_animation_tracks_candidate(DrawObjFull *, f32);
void Enemy45_GoOnWithMotion();
void activate_actor_animation_track_banks();
u8 Enemy_TurnYawLimited();
void move_actor_by_rotated_offset(Actor *, f32, f32 *, f32 *);
void Thing_RotateVector();
void func_003404F0();
void Zone_Trigger(f32, f32 *, DrawObjFull *, s32);
s32 Zombie_IsDeadToRespawnF2();
void Enemy45_SetStep();
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);

void Enemy45_StepWalkUpToDoor(ActorF2 *o);

#endif
