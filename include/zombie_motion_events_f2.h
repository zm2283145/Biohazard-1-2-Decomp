/* FILE 2 ONLY | include > zombie_motion_events_f2.h */
#ifndef ZOMBIE_MOTION_EVENTS_F2_H
#define ZOMBIE_MOTION_EVENTS_F2_H

/* Zombie. The sounds and shots that go with the frames of its motions. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "model.h"

s32 Thing_PickTarget(Thing *t, s32 a);
void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
void Enemy_SelectDoorModelAtFrame(s32 frame, Thing *t, f32 speed);
void crossing_gated_descriptor_update_excluding_actions3_and4_candidate(s32 frame, Thing *t, s32 sound, f32 speed);
void Enemy_FireShotAtFrame(s32 frame, Thing *t, f32 speed);
void Enemy_PlaySoundAtPointAtFrame(s32 frame, Thing *t, f32 *pos, s32 sound, s32 range, f32 speed);
void func_00666F60(s32 frame, Thing *t, f32 speed);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void Effect_SpawnInZone(f32 *pos);
void Shot_Create(DrawObjFull *o, f32 *mtx, f32 *pos, s16 *rot, s32 kind, s32 sub);

#include "enemy_ai.h"

/* Where bone i of t's model is (its world translation). */

#endif
