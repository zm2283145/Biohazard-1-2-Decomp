/* BOTH GAMES | game > enemies > dog > dog_2.c */
/* GAME.BIN: the enemies' action handlers (the 0x5FA, 0x6055E0, 0x60BD20, 0x60F710 and 0x61C3E0 groups among them): the
   dispatchers that jump through a table by the action or sub-action, and the handlers that tick one sub-action. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"

extern u8 D_0071A075[];
extern void (*jtbl_006DA910[])(Thing *t);
extern void (*jtbl_006DA930[])(Thing *t);
extern void (*jtbl_006DA950[])(Thing *t);

/* Action 3 of a 0x6055E0-group actor: sets bit 0x10 of its set record, on the first step shows it at full colour, then
   runs the handler for its sub-action. */
void dispatch_actor_primary_three_and_tick_merged_variant_recoil_candidate(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DA910[t->act[1]](t);
}

/* Action 4 of a 0x6055E0-group actor: on the first step shows it at full colour, then runs the handler for its
   sub-action. */
void dispatch_actor_primary_four_and_tick_merged_motion26_terminal_transition_candidate(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DA930[t->act[1]](t);
}

/* Action 5 of a 0x6055E0-group actor: sets its 0x301 flags, on the first step restores its full colour, then runs the
   handler for its sub-action. */
void dispatch_actor_primary_five_and_tick_merged_owned_activation_gate_candidate(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DA950[t->act[1]](t);
}
s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
s32 get_first_room_owner(u16 room);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];

void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(Thing *t, s32 act, s32 step);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void select_health_or_counter_reaction_transition_candidate(Thing *t);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(Thing *t);

/* Keeps the actor hidden until its set record is released (D_0071A05E), then, on the console that owns the room, tells
   the others and moves to action 5, sub-action 1. */
void func_005D72E0(Thing *t) {
    t->unk54A |= 5;
    t->unkBA5 = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        break;
    case 1:
        if (D_0048BF60.unk1D == get_first_room_owner(t->scenario)) {
            if (D_0071A05E[t->set * 0x60] != 0) {
                t->unkC2B = 2;
                D_0071A05A[t->set * 0x60] = 2;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 5, 1);
            }
        }
        break;
    }
}

/* Plays a reaction motion (0x1C + act[3]), then picks the next action by health. */
void func_005D64E0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, t->act[3] + 0x1C, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_or_counter_reaction_transition_candidate(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/dog/dog_f2.c. */
/* Plays motion 0x26 (0x22 in File 2), then picks the next action by health and the set record's flags. */
void play_motion_22_then_pick_follow_up(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, VER(0x26, 0x22), 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
        }
        break;
    }
}

extern u8 D_0023BF7C;
extern f32 D_006F4DC0[][3];
extern void (*jtbl_006DA900[])(Thing *t);

/* On the first step shows the actor at full colour, then runs the handler for its sub-action from jtbl_006DA900. */
void func_005D5BD0(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DA900[t->act[1]](t);
}

void choose_actor_6055e0_primary_one_idle_or_roam_by_rng_candidate(Thing *t);
void choose_actor_6055e0_close_target_transition_by_current_motion_candidate(Thing *t);
void select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(Thing *t, s32 a);

/* Idles in the motion in act[3] until its wait ends or a target comes into range; steps 5 and 6 play motion 0x10
   first. */
void tick_actor_6055e0_secondary_zero_wait_and_alternate_motion_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, t->act[3], 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (--t->unkE <= 0) {
                choose_actor_6055e0_primary_one_idle_or_roam_by_rng_candidate(t);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            choose_actor_6055e0_close_target_transition_by_current_motion_candidate(t);
        }
        break;
    case 5:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x10, 0.0f);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
    select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 0);
}

void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 limit);

/* Moves with motion 7 while turning toward the target, until the wait ends or the target is more than 500 units
   away. */
void tick_actor_6055e0_secondary_seven_short_range_target_motion_candidate(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 7, 0.0f);
            activate_actor_animation_track_banks(t);
            break;
        case 1:
            if (--t->unkE < 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else if (t->unkBD4 > 500.0f) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->unkBD8, 0x5B);
            }
            tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1][0]);
            break;
        }
    }
}

/* Plays motion 0x13, turning toward the target between frames 6 and 30, and from frame 34 moves to action 1 or 2 with
   the sub-action saved in act[3]. */
void tick_actor_6055e0_secondary_twelve_timed_turn_then_saved_variant_candidate(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x13, 0.0f);
            t->unk9A = t->unkBD8 / 0x17 * D_0023BF7C;
            break;
        case 1:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            if (t->layers[0].unk0 >= 34.0f) {
                if (FIELD(t, s16, 0xC) != 0) {
                    save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 2, t->act[3]);
                } else {
                    save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, t->act[3]);
                }
            } else if (t->layers[0].unk0 > 6.0f && t->layers[0].unk0 < 30.0f) {
                t->rot[1] += t->unk9A;
            }
            break;
        }
        select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 0);
    }
}
extern f32 D_006F4DC4[][3];

/* Plays motion 8 (7 in File 2) for as many seconds as byte 0xBAC, then releases the actor: tells the other consoles
   and picks its next action. */
void tick_actor_primary_five_secondary_one_timed_motion8_then_resume_actions_candidate(Thing *t) {
    t->unk54A |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, VER(8, 7), 0.0f);
        activate_actor_animation_track_banks(t);
        t->unkE = t->unkBAC[0] * 60 / D_0023BF7C;
        break;
    case 1:
        if (--t->unkE < 0) {
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
            D_0071A05A[t->set * 0x60] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC4[t->unkBA1][0]);
        break;
    }
}

/* Circles the target with motion 6, a quarter turn to the side given by act[3], until the wait ends or the target is
   more than 800 units away. */
void tick_actor_6055e0_secondary_nine_quarter_turn_target_orbit_candidate(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 6, 0.0f);
            activate_actor_animation_track_banks(t);
            if (t->act[3] != 0) {
                t->unk9A = 0x4000;
            } else {
                t->unk9A = -0x4000;
            }
            break;
        case 1:
            if (--t->unkE < 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else if (t->unkBD4 > 800.0f) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->unkBD8 + t->unk9A, 0x5B);
            }
            tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1][0]);
            break;
        }
        select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 1);
    }
}
