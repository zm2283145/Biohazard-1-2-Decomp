/* FILE 2 ONLY | game > enemies > dog > dog_10_f2.c */
/* Cerberus, the zombie dog (type 2). */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(Thing *t);

void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(Thing *t, s32 a, s32 b);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);

/* Starts motion 0x23, then takes the health-based exit when the animation ends. */
void func_005DD600(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unk520 = -1;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x23, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
        }
        break;
    }
}

/* Picks the enemy's next action: 3 or 4, substate 3, when its health is gone or its damage count unkC2E has reached
   1000; action 1, substate 4, with its target over 300 units away; otherwise its usual choice. */
void func_005DE500(Thing *t) {
    s16 hp = t->hp;

    if (hp <= 0 || t->unkC2E >= 1000) {
        if (hp < 0) {
            t->hp = 0;
        }
        if (t->act[1] == 2) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 3, 3);
        } else {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 4, 3);
        }
    } else {
        if (t->unkBD4 > 300.0f) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, 4);
        } else {
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
        }
    }
}
