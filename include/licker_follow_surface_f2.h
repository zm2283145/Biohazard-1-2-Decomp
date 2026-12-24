/* FILE 2 ONLY | include > licker_follow_surface_f2.h */
#ifndef LICKER_FOLLOW_SURFACE_F2_H
#define LICKER_FOLLOW_SURFACE_F2_H

/* The licker going round the edges of the surface it clings to. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy_ai.h"

#include "common.h"
#include "thing.h"

#ifdef VERSION_F2
#define LICKER_CHANGE_ACTION transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, u8 act, u8 step);
#else
#define LICKER_CHANGE_ACTION Licker_ChangeAction
void Licker_ChangeAction(Thing *t, s32 act, s32 step);
#endif
s16 func_00346C50(const f32 *a, const f32 *b);
void Licker_SnapToSurface(Thing *t);

#endif
