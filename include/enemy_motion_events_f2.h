#ifdef UPSTREAM_F2_PORT
/* FILE 2 ONLY | include > enemy_motion_events_f2.h */
#ifndef ENEMY_MOTION_EVENTS_F2_H
#define ENEMY_MOTION_EVENTS_F2_H

/* The per-kind events run with the enemy and its animation speed. */
#include "motionm.h"
#include "thing.h"

typedef struct CharActor CharActor;
typedef void (*EnemyMotionEvent)(Thing *t, f32 speed);

void func_00625FE0(MotionActor *t, f32 speed);
void func_00664A90(Thing *t, f32 speed);
void func_00625620(MotionActor *t, f32 speed);
void dispatch_motion66_audio_with_520_duplicate_marker_candidate(Thing *t, f32 speed);
void request_sound_crossings_for_fourteen_primary_clip_ids_candidate(MotionActor *t, f32 speed);
void func_006AC260(MotionActor *t, f32 speed);
void dispatch_actor_6d_motion_primary_track_sound_crossings_candidate(MotionActor *t, f32 speed);
void func_00557F30(MotionActor *t, f32 speed);
void func_005DAAA0(Thing *t, f32 speed);
void func_00601050(MotionActor *t, f32 speed);
void func_0065BE00(MotionActor *t, f32 speed);
void dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate(MotionActor *t, f32 speed);
void dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate(MotionActor *t, f32 speed);
void func_005E05A0(MotionActor *t, f32 speed);
void GammaHunter_PlayMotionEvents(Thing *t, f32 speed);
void func_0065B730(MotionActor *t, f32 speed);
void dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate(MotionActor *t, f32 speed);
void Enemy32_PlayMotionEvents(MotionActor *t, f32 speed);
void MotionEvents_00697BA0(MotionActor *t, f32 speed);
void Enemy_PlayWaitMotionSounds(Thing *t, f32 speed);
void func_0057A850(Thing *t, f32 speed);
void func_00631000(MotionActor *t, f32 speed);
void Enemy41_PlayMotionEvents(MotionActor *t, f32 speed);
void MotionEvents_006C5480(Thing *t, f32 speed);
void MotionEvents_007102B0(CharActor *t, f32 speed);
void Enemy45_PlayMotionEvents(Thing *t, f32 speed);
void func_006F08A0(Thing *t, f32 speed);
void func_006F2810(MotionActor *t, f32 speed);
void func_005EA8B0(Thing *t, f32 speed);
void dispatch_actor_6edec0_motion_timed_sounds_and_collision_events_candidate(Thing *t, f32 speed);
void func_0065C450(MotionActor *t, f32 speed);

#endif

#else
#ifndef ENEMY_MOTION_EVENTS_F2_H
#define ENEMY_MOTION_EVENTS_F2_H

/* The per-kind events run with the enemy and its animation speed. */
#include "motionm.h"
#include "thing.h"

typedef struct CharActor CharActor;
typedef void (*EnemyMotionEvent)(Thing *t, f32 speed);

void func_00625FE0(MotionActor *t, f32 speed);
void Zombie_PlayMotionEvents(Thing *t, f32 speed);
void func_00625620(MotionActor *t, f32 speed);
void dispatch_motion66_audio_with_520_duplicate_marker_candidate(Thing *t, f32 speed);
void request_sound_crossings_for_fourteen_primary_clip_ids_candidate(MotionActor *t, f32 speed);
void func_006AC260(MotionActor *t, f32 speed);
void dispatch_actor_6d_motion_primary_track_sound_crossings_candidate(MotionActor *t, f32 speed);
void func_00557F30(MotionActor *t, f32 speed);
void func_005DAAA0(Thing *t, f32 speed);
void func_00601050(MotionActor *t, f32 speed);
void func_0065BE00(MotionActor *t, f32 speed);
void dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate(MotionActor *t, f32 speed);
void dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate(MotionActor *t, f32 speed);
void func_005E05A0(MotionActor *t, f32 speed);
void GammaHunter_PlayMotionEvents(Thing *t, f32 speed);
void func_0065B730(MotionActor *t, f32 speed);
void dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate(MotionActor *t, f32 speed);
void Enemy32_PlayMotionEvents(MotionActor *t, f32 speed);
void MotionEvents_00697BA0(MotionActor *t, f32 speed);
void Enemy_PlayWaitMotionSounds(Thing *t, f32 speed);
void func_0057A850(Thing *t, f32 speed);
void func_00631000(MotionActor *t, f32 speed);
void Enemy41_PlayMotionEvents(MotionActor *t, f32 speed);
void MotionEvents_006C5480(Thing *t, f32 speed);
void MotionEvents_007102B0(CharActor *t, f32 speed);
void func_005DFD50(Thing *t, f32 speed);
void func_006F08A0(Thing *t, f32 speed);
void func_006F2810(MotionActor *t, f32 speed);
void func_005EA8B0(Thing *t, f32 speed);
void dispatch_actor_6edec0_motion_timed_sounds_and_collision_events_candidate(Thing *t, f32 speed);
void func_0065C450(MotionActor *t, f32 speed);

#endif

#endif
