/* BOTH GAMES | game > enemies > zombie > zombie_5.c */
/* GAME.BIN: an actor's motion sounds, a short wait and a walk along a route. */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

typedef struct {
    f32 speed;
    u8 pad[8];
} Speed12;
extern Speed12 D_006F4DC0[];
void activate_actor_animation_track_banks(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void route_actor_target_gate_to_controlled_reset_or_category_idle_candidate(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s32 step);

/* Plays motion 0x33 (0x13 in File 2) for ten updates, then routes the actor on. */
void play_motion_33_for_ten_service_updates(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0xA;
        func_00678E60(t, VER(0x33, 0x13), 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            route_actor_target_gate_to_controlled_reset_or_category_idle_candidate(t);
        }
        break;
    }
}

/* Walks the actor toward its route goal until its wait ends, then routes it on; with flag 0x800 set it moves to the
   next phase. */
void tick_slow_turn_route(Thing *t) {
    if (--t->unkE <= 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
    } else {
        refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, (s8)t->unkB9D);
        turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), 0x40);
        if (t->unkC94 & 0x800) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}
