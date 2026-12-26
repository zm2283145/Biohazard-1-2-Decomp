/* BOTH GAMES | include > job_spawn_effect_list_then_sound_decls.h */
#ifndef JOB_SPAWN_EFFECT_LIST_THEN_SOUND_DECLS_H
#define JOB_SPAWN_EFFECT_LIST_THEN_SOUND_DECLS_H

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"
#include "job.h"
#include "vu0.h"
#include "model.h"
#include "actor_step.h"
#include "crow_actions.h"
#include "effect_parts.h"
#include "gamedecl.h"
#include "actor_motion_step.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "game_items_inventory_decls.h"
#include "game_not_sorted_yet_types.h"
#include "batch_gameplay_step.h"
#include "prompt_wait_step.h"
#include "alpha_hunter_actions.h"
#include "game_player_decls.h"
#include "char_motion_and_held_item_f1_decls.h"

void spawn_yaw_effect5c_then_selector5_directional_burst_candidate();
#ifdef VERSION_F2
extern Vec3 D_0074E090[];void Effect_StartTurnedDelayed(Vec3 *ofs, s32 life, f32 scale);
#endif

#endif
