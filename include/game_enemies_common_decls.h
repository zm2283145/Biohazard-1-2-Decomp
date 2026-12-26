/* BOTH GAMES | include > game_enemies_common_decls.h */
#ifndef GAME_ENEMIES_COMMON_DECLS_H
#define GAME_ENEMIES_COMMON_DECLS_H

#include "common.h"
#include "npc.h"
#include "thing.h"
#include "actor_f2.h"

s8 Enemy_GoToNearestItem(ActorF2 *a);
void Enemy_WakeHiddenEnemy(ActorF2 *a);
void crossing_gated_descriptor_update_excluding_actions3_and4_candidate(s32 frame, Thing *t, s32 sound, f32 speed);

extern Npc gNpcPool[];                /* the NPCs */
extern u16 D_3844F4[][200];
extern void (*D_00718320[])(Thing *, f32);
extern s8 D_0023A828[8];        /* x offsets the hit marks take in turn */
void Zombie_PlayMotionEvents(Thing *t, f32 speed);
void GiantBee_PlayMotionEvents(Thing *t, f32 speed);
void Caterpillar_PlayMotionEvents(Thing *t, f32 speed);
void AlphaHunter_PlayMotionEvents(Thing *t, f32 speed);
void GammaHunter_PlayMotionEvents(Thing *t, f32 speed);
void Neptune_PlayMotionEvents(Thing *t, f32 speed);
void Leechman_PlayMotionEvents(Thing *t, f32 speed);
void GMutant_PlayMotionEvents(Thing *t, f32 speed);
extern void (*D_0023B018[2])(Thing *t);
void Enemy_FireShotAtFrame(s32 frame, Thing *t, f32 speed);
void Enemy_PlaySoundAtPointAtFrame(s32 frame, Thing *t, f32 *pos, s32 sound, s32 range, f32 speed);

#endif
