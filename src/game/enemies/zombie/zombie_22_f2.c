/* FILE 2 ONLY | game > enemies > zombie > zombie_22_f2.c */
/* Zombie (type 1). */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "vu0.h"
#include "object.h"

/* The halfword at 0x3E of an enemy set (the 0x60 byte rows of D_0071A030). */
typedef struct {
    s16 val; /* 0x00 */
    u8 pad2[0x5E];
} HalfRow;

extern HalfRow D_0071A06E[];
extern s16 D_00726CF0[];
extern u8 D_24B1D0;
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(ActorF2 *a, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorF2 *a, f32 *pos, s16 step);
void func_00678E60(ActorF2 *a, s32 motion, s8 mode);
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(ActorF2 *a);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(ActorF2 *a, u8 first);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
s32 func_0057E600(ActorF2 *a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 state,
                                                                                                  s32 x);
void request_spatial_actor_sound_bank12(ActorF2 *a, s32 sound, s32 x);

extern EnemySet D_0071A030[];
void func_00679370(ActorF2 *a, s32 motion, s32 mode);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(ActorF2 *a, s32 x);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a);

/* Step of a walk: steers the actor toward its route goal (0xC60) and starts the motion stored at 0xD7A when the current
   one ends. */
void func_00676530(ActorF2 *a) {
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        a->act[2]++;
        func_00678E60(a, a->unkD7A, 0);
        activate_actor_animation_track_banks(a);
    }
}

/* Step of a walk: steers toward the route goal (0xC60) and counts the timer at 0xE down. The end of the timer saves the
   state and starts the next action; flag 0x800 at 0xCB0 moves to the next step. */
void func_006765C0(ActorF2 *a) {
    s16 left;

    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
    tick_actor_animation_tracks_candidate(a, 1.0f);
    left = a->unkE - 1;
    a->unkE = left;
    if (left <= 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        return;
    }
    if (a->unkCB0 & 0x800) {
        a->act[2]++;
    }
}

/* The same walk step for a motion that closes the walk: when it ends, flag 0x800 at 0xCB0 starts the alternate control
   route, otherwise it goes back to step 2. */
void func_00676660(ActorF2 *a) {
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(a, 1, a->unkBB5);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        if (a->unkCB0 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(a);
            return;
        }
        a->act[2] = 2;
    }
}

/* Plays the action out and picks the next one when the motion ends. Before that, a hit answer of 1 (byte 0xB36) that
   func_0057E600 accepts enters state 2 step 2 with sound 0xE. */
void func_0067ACD0(ActorF2 *a) {
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    if (a->unkB36 == 1 && func_0057E600(a) != 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 2, 2);
        a->unkCB0 |= 0x2000;
        request_spatial_actor_sound_bank12(a, 0xE, 0);
    }
}

/* Starts motion 3 with a timer of 120 ticks (over D_24B1D0) and picks the scene program for the door at 0xAD0. */
void func_00682D90(ActorF2 *a) {
    a->unk546 = 0xF;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->act[2]++;
    a->unkD92 = 1;
    a->unkE = 0x78 / D_24B1D0;
    func_00678E60(a, 3, 0);
    activate_actor_animation_track_banks(a);
    choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(a, a->unkAD0);
}

/* Starts motion 3 with a timer from D_00726CF0, chosen by the halfword at 0x3E of its set. */
void func_00683BF0(ActorF2 *a) {
    a->act[2]++;
    a->unk54F = 1;
    a->unkD92 = 1;
    a->unkE = D_00726CF0[D_0071A06E[a->unkBB0].val];
    func_00678E60(a, 3, 0);
    activate_actor_animation_track_banks(a);
}

/* Action handler of a hidden enemy: step 0 copies its set's byte 0x43 to 0x24 and byte 0x41 (modulo 8) to the halfword
   at 0x3E and starts a 10 frame wait, step 1 counts it down and then switches to action 7 step 4. */
void func_00684530(ActorF2 *a) {
    s16 left;

    a->unk546 = 5;
    a->unkBBD = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        ((ActorAltF2 *)a)->unkBBB = 0;
        a->visible = 0;
        D_0071A030[a->unkBB0].unk23[1] = D_0071A030[a->unkBB0].unk43[0];
        D_0071A06E[a->unkBB0].val = D_0071A030[a->unkBB0].unk41 % 8;
        a->unkE = 10;
        func_00679370(a, 0, 0);
        activate_actor_animation_track_banks(a);
        clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
        reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        break;
    case 1:
        a->visible = 0;
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            a->act[0] = 7;
            a->act[1] = 4;
            a->act[2] = 0;
            a->act[3] = 0;
        }
        break;
    }
}

/* 1 when the actor is in action 3 and the count at 0x140 is above the action's step (0 or 1 only), otherwise 0. */
s32 func_00687D20(ActorF2 *a) {
    u8 n;

    if (a->act[0] != 3) {
        return 0;
    }
    switch (a->act[1]) {
    case 0:
        n = 0;
        break;
    case 1:
        n = 1;
        break;
    default:
        return 0;
    }
    if (a->unk140 > n) {
        return 1;
    }
    return 0;
}
