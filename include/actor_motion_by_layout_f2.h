/* FILE 2 ONLY | include > actor_motion_by_layout_f2.h */
#ifndef ACTOR_MOTION_BY_LAYOUT_F2_H
#define ACTOR_MOTION_BY_LAYOUT_F2_H

/* What File 2's start and advance of an actor's motion uses. */

#include "common.h"
#include "enums/actor_type.h"
#include "actor_f2.h"
#include "row_views_f2.h"
#include "motion.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game_enemies_common_decls.h"
#include "actor_steps_f2.h"
#include "player_13_decls.h"
#include "enemy_motion_change_decls.h"
#include "motion_slots.h"

s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 track, f32 tick);
s8 tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary(DrawObjFull *o, f32 tick);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, MotionSet *ms, s32 motion, u16 layer, f32 start, f32 blend);
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out);
void bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta(DrawObjFull *o, u16 *set, s32 motion,
                                                                                   f32 start, f32 blend);

#endif
