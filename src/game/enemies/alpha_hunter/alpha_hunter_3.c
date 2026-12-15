/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_3.c */
/* GAME.BIN: the motion states of the enemy families (60bd20, 60f710, 6055e0 and 61c3e0) with their dispatchers, and
   the shot and 0x40-byte record pools. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
extern EnemySet D_0071A030[];
extern u8 D_00386310[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
s16 func_00603480(void);
#ifdef VERSION_F2
#define switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0 \
    switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30
#endif
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(Thing *t, s32 motion);
void activate_actor_animation_track_banks(Thing *t);
void tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(Thing *t);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
void turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(Thing *t, void *pos, s32 limit);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(Thing *t);
void Thing_TurnBy(Thing *t, s32 a, s32 limit);
void save_actor_60f710_state_transition_and_select_event_code_candidate(Thing *t, s32 act, s32 step);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(Thing *t);

/* Starts motion 0x18, then runs the actor's idle animation, its delayed reaction to a target and its effect timer. */
void tick_actor_60f710_secondary_ten_motion18(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x18);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(t);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &FIELD(t, u8, VER(0xC38, 0xC56)));
        break;
    }
}

/* Starts motion 2 while keeping the actor's chase goal on its target, and keeps it up each frame. */
void tick_actor_60f710_secondary_five_motion2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 2);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
        turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(t, t->unkC44, 0x200);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &FIELD(t, u8, VER(0xC38, 0xC56)));
        break;
    }
}

/* Starts motion 6, then chooses the actor's next target action when the animation ends. */
void tick_actor_60f710_secondary_nine_motion6(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 6);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
        }
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &FIELD(t, u8, VER(0xC38, 0xC56)));
        break;
    }
}

/* Starts motion 0x14, turns the actor toward its target for the first 128 frames of it, then chooses its next move
   when the animation ends. */
void tick_actor_60f710_primary_two_secondary(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x14);
        break;
    case 1:
        if (t->layers[0].unk0 <= 128.0f) {
            Thing_TurnBy(t, t->unkBD8, 0x200);
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_2_f2.c. */
/* Starts motion 0xA or 0xB, then sends the actor to a dying or recovery state by its health when the animation
   ends. */
void tick_actor_60f710_primary_three(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(
            t, FIELD(t, s16, 0x10) == 1 ? 0xA : 0xB);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp <= 0) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 0);
            } else {
                set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(t);
            }
        }
        break;
    }
}

/* Plays motions 0xF and 0x10 (the second replaces the first at once) with the counters cleared, then returns the
   actor to action 1, step 0. */
void tick_actor_60f710_primary_four_direction(Thing *t) {
    t->unkC94 |= 1;
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 2;
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0xF);
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x10);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 1, 0);
        }
        break;
    }
}

/* The same with motions 0xE and 0x11, with byte 0xBA3 at 1 instead of 2. */
void tick_actor_60f710_primary_four_motion(Thing *t) {
    t->unkC94 |= 1;
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0xE);
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x11);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 1, 0);
        }
        break;
    }
}

/* Starts motion 0x1D, then goes to action 4: step 4 when byte 0x44 of the actor's set is 1, else step 2. */
void tick_actor_60f710_primary_three_variant(Thing *t) {
    t->unkC94 |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1D);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (D_0071A030[t->set].unk43[1] == 1) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 4);
            } else {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 2);
            }
        }
        break;
    }
}

/* Puts the actor in action 3: step 3 when byte 0xBA5 is set, else the kind of hit (0x140). A hit of kind 2 also sets
   byte 0xBA3 by the side it came from, and returns 1. */
s32 select_actor_60f710_primary_three_soft(Thing *t) {
    s32 r;

    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    r = 0;
    if (t->unkBA5 != 0) {
        t->act[1] = 3;
    } else {
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = 2;
            if (FIELD(t, u8, VER(0xB1F, 0xB37)) == 0) {
                t->unkBA3 = 2;
            } else {
                t->unkBA3 = 1;
            }
            r = 1;
            break;
        }
    }
    return r;
}

/* Puts the actor in action 4 and picks its substate from its health and its saved state. */
void select_actor_60f710_primary_four_health(Thing *t) {
    t->act[0] = 4;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBA3 == 1) {
        if (t->hp <= 0) {
            if (D_0071A030[t->set].unk43[1] == 1) {
                t->act[1] = 4;
            } else {
                t->act[1] = 2;
            }
        } else {
            t->act[1] = 3;
        }
    } else {
        if (t->hp <= 0) {
            if (D_0071A030[t->set].unk43[1] == 1) {
                t->act[1] = 4;
            } else {
                t->act[1] = 0;
            }
        } else {
            t->act[1] = 1;
        }
    }
}

/* Sets a wait and starts one of two idle motions at random. */
void initialize_actor_60f710_idle_motion(Thing *t) {
    u16 r;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603480();
        r = random_number(1);
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, (r & 1) ? 0 : 0x18);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_60f710_idle_animation_and_delayed_target_reaction_candidate(t);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &FIELD(t, u8, VER(0xC38, 0xC56)));
        break;
    }
}
