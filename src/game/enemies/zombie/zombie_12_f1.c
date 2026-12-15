/* FILE 1 ONLY | game > enemies > zombie > zombie_12_f1.c */
/* Zombie (type 1). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "item.h"
#include "options.h"
#include "game.h"

typedef struct {
    f32 speed;
    u8 pad[8];
} ThingSpeed;

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0x3];
    s16 timer;
    s16 mark;
} WalkView;

extern ThingSpeed D_006F4DC0[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s32 func_00679460(Thing *t, s32 a);
void func_00678E60(Thing *t, s32 motion, s8 mode);

extern u8 D_0071A054[];
extern u8 D_0071A06E[];
extern s16 D_006E56E0[];

s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
void activate_actor_animation_track_banks(Thing *t);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 first);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 a);

extern u8 D_0071A069[];

void func_00679370(Thing *t, s32 motion, s8 mode);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(Thing *t);

extern u8 D_0023BF7C;

void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s16 func_00346C50(const f32 *a, const f32 *b);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);

typedef struct {
    u8 pad0[0xC44];
    f32 goal[3];
} GoalView;

/* The actor's walk to a destination: its position, the next point on the way and the destination. */
typedef struct {
    u8 pad0[0x38];
    Vec3 pos;
    u8 pad1[0xC44 - 0x44];
    Vec3 next;
    u8 pad2[0xC9B - 0xC50];
    s8 node;
    u8 pad3[0xD6C - 0xC9C];
    Vec3 goal;
} DestView;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);

typedef struct {
    u8 pad0[0xC44];
    Vec3 goal;
    u8 padC50[0xD6C - 0xC50];
    Vec3 home;
} HomeView;

extern u8 D_0071A05E[];
extern u8 D_0071A071[];
s32 Thing_TakeCandidateTarget(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
s32 test_actor_nonpositive_health_and_roster_status_one_candidate(Thing *t);
void sample_two_actor_joint_surface_heights_and_approach_incline_angles_candidate(Thing *t, s32 a);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);

/* A rectangle on the room's xz plane (inclusive on all four sides). */
typedef struct {
    s16 x0;
    s16 z0;
    s16 x1;
    s16 z1;
} XzRect;

/* The part of an actor that selects its rectangle: a list number (negative for none) and the index in that list. */
typedef struct {
    u8 pad0[0xBA7];
    u8 rectIndex; /* 0xBA7 */
    u8 padBA8[0xD79 - 0xBA8];
    s8 rectList;  /* 0xD79 */
} ActorRectRef;

extern XzRect *D_006E5040[];

typedef struct {
    u8 pad[0xB98];
    u8 route;
} RouteView;
extern u8 D_0071A030[];
void *lookup_record_route_sequence_for_type_bank_and_selector_candidate(void *rec);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(void *rec, void *seq);
void sample_first_route_point_with_unrestricted_following_node_candidate(Vec3 *out, s32 node, s32 scen);
s32 write_actor_roster_status_selected_scenario_flag_candidate(s32 a, s32 b);
void update_actor_record_position_from_resolved_interaction_descriptor_candidate(Thing *t, void *b, s32 c, s16 d);

/* Turns the actor toward its route goal while it walks; routes it on when its wait ends and may start another
   motion. */
void tick_route_walk_goal_turn_timer(Thing *t) {
    WalkView *v = (WalkView *)t;
    s32 r;

    if (--t->unkE < 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
    } else {
        refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->unkB9D);
        turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)t->unkC44, t->unkBDA);
        if (t->unkC94 & 0x800) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
        } else {
            if (t->unkD45 == 1) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 2);
            } else if (t->unkD45 == -1) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 3);
            } else if (t->unkE == v->mark) {
                r = func_00679460(t, 1);
                if (r != 0) {
                    t->act[2] = 3;
                    func_00678E60(t, r + 5, 0);
                }
            }
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Turns the actor toward its route goal while it walks and routes it on when its wait ends or it comes to a slope. */
void tick_patrol_loop_with_every_pass_timeout(Thing *t) {
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->unkB9D);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)t->unkC44, t->unkBDA);
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        return;
    }
    if (t->unkC94 & 0x800) {
        t->act[2]++;
        return;
    }
    if (t->unkD45 == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 2);
    } else if (t->unkD45 == -1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 3);
    }
}

/* Turns the actor toward its route goal while the patrol animation plays, then routes it on when it ends. */
void tick_patrol_recheck_clip_and_return(Thing *t) {
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->unkB9D);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)t->unkC44, t->unkBDA);
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
            return;
        }
        t->act[2] = 2;
        return;
    }
    if (t->unkD45 == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 2);
    } else if (t->unkD45 == -1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 3);
    }
}

/* When the actor's animation reaches its end, hands the actor on to its next action. */
void finish_destination_motion(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

/* Checks whether the path to the actor's goal is blocked, picks its next point and starts one of two walking
   motions. */
void func_00667B90(Thing *t) {
    DestView *v = (DestView *)t;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++;
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    if (t->unkC37 != 0) {
        func_00678E60(t, 0xC, 0);
    } else {
        func_00678E60(t, 0xB, 0);
    }
    activate_actor_animation_track_banks(t);
}

/* Checks whether the path to the actor's goal is blocked, picks its next point and starts one of two other walking
   motions. */
void func_00667D90(Thing *t) {
    DestView *v = (DestView *)t;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++;
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    if (t->unkC37 != 0) {
        func_00678E60(t, 0xE, 0);
    } else {
        func_00678E60(t, 0xD, 0);
    }
    activate_actor_animation_track_banks(t);
}

/* Plays motion 0x58 and, unless it ends its second state with a target the actor can act on, probes ahead: without a
   hit it starts motion 0x59, with one it walks five units toward the stored goal until it is within 40 units of it. */
void tick_motion_58_probe_state_and_move_five_units_toward_goal(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    f32 off[3];
    f32 dx;
    f32 dz;
    s16 yaw;

    if (tick_actor_animation_tracks_candidate(t, 1.0f) != 2 ||
        test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 ||
        select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        off[0] = 0.0f;
        off[1] = 110.0f;
        off[2] = 150.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off, t->rot[1], hit, normal) != 1) {
            t->act[2]++;
            t->parts[33] |= 1;
            func_00678E60(t, 0x59, 0);
            activate_actor_animation_track_banks(t);
        } else {
            dx = ((GoalView *)t)->goal[0] - t->pos[0];
            dz = ((GoalView *)t)->goal[2] - t->pos[2];
            if (!(func_00341860(dx * dx + dz * dz) < 40.0f)) {
                yaw = func_00346C50(t->pos, ((GoalView *)t)->goal);
                t->pos[0] += 5.0f * func_003400C0(yaw);
                t->pos[2] += 5.0f * func_00340100(yaw);
            }
        }
    }
}

/* When the actor's animation reaches its end, hands the actor on to its next action. */
void finish_probe_interaction_motion(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

/* Sets the actor's home as its goal, steps the animation and turns toward it, ending when the actor is there. */
void tick_direct_home_destination(Thing *t) {
    HomeView *v = (HomeView *)t;
    f32 dx;
    f32 dz;

    v->goal = v->home;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, &v->goal.x, t->unkBDA);
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        dx = v->goal.x - t->pos[0];
        dz = v->goal.z - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    }
}

/* When motion 0x36's animation reaches its end, hands the actor on to its next action. */
void complete_region_motion_36(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

/* Plays motion 0x33 and waits for the target to be near, then counts down a wait and moves the actor to action 4. */
void hold_motion_33(Thing *t) {
    f32 reach;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0x33, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (t->unkC94 & 0x800) {
            reach = 100.0f * (f32)(u32)t->unkBAC[5];
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (t->unkBD4 <= reach) {
                t->act[2]++;
                t->unkE = (t->unkBAC[6] * 0x3C) / D_0023BF7C;
                clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 3);
        }
        break;
    }
}

/* Plays motion 0x32 and waits for the target to be near, then counts down a wait and moves the actor to action 4. */
void hold_motion_32_until_scaled_target(Thing *t) {
    f32 reach;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0x32, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (t->unkC94 & 0x800) {
            reach = 100.0f * (f32)(u32)t->unkBAC[5];
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (t->unkBD4 <= reach) {
                t->act[2]++;
                t->unkE = (t->unkBAC[6] * 0x3C) / D_0023BF7C;
                clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 1);
        }
        break;
    }
}

/* Moves to the next sub-step and sets a one-second wait scaled by the frame rate. */
void initialize_first_paired_bank_wait_timer(Thing *t) {
    t->act[2]++;
    FIELD(t, s16, 0x10) = 60 / D_0023BF7C;
}

/* Ticks the actor's reaction and moves it to action 1, substate 6 when it ends, or takes a candidate target. */
void tick_reaction_until_default_related(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 6);
        return;
    }
    if (t->unkB1E == 1) {
        if (Thing_TakeCandidateTarget(t) != 0) {
            request_spatial_actor_sound_bank12(t, 0xE, 0);
            if (FIELD(t, u8, 0xB1F) == 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0);
                return;
            }
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 1);
        }
    } else if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s16, 0x10) - t->rot[1], 0x800) != 0) {
        t->act[2]++;
    }
}

/* When the animation reaches its end, sets bit 0 of the actor's part byte 33 and picks its next action for the session
   mode. */
void finish_motion_6d_set_stop_bit(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->parts[33] |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* When the animation (run at 1.5 speed) reaches its end, sets bit 0 of the actor's part byte 33 and restores its start
   state. */
void tick_motion_73_at_one_and_half(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
    }
}

/* When the animation (run at 1.5 speed) reaches its end, sets bit 0 of the actor's part byte 33 and picks its next
   action for the session mode. */
void finish_motion_73_at_one(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.5f) > 0) {
        t->parts[33] |= 1;
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Starts motion 0x29, then sends the actor to action 4 by its health when the animation ends. */
void start_recovery_motion_29(Thing *t) {

    t->unkC94 |= 0x201;
    D_0071A075[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00679280(t, 0x29, 0, 16.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (test_actor_nonpositive_health_and_roster_status_one_candidate(t) != 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xB);
                break;
            }
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 2);
            break;
        }
        if (t->unkD45 != 0 && !(t->layers[0].unk0 <= 100.0f)) {
            sample_two_actor_joint_surface_heights_and_approach_incline_angles_candidate(t, 1);
        }
        break;
    }
}

/* Plays motion 0x21 or 0x22 by the byte at 0xB1F, then motion 0x29, and sends the actor to action 4 by its health. */
void play_directional_reaction(Thing *t) {

    t->unkC94 |= 0x201;
    D_0071A075[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, u8, 0xB1F) == 0) {
            func_00678E60(t, 0x21, 0);
            break;
        }
        func_00678E60(t, 0x22, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 0x29, 0);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (test_actor_nonpositive_health_and_roster_status_one_candidate(t) != 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xB);
                break;
            }
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 2);
            break;
        }
        if (t->unkD45 != 0 && !(t->layers[0].unk0 <= 100.0f)) {
            sample_two_actor_joint_surface_heights_and_approach_incline_angles_candidate(t, 1);
        }
        break;
    }
}

/* Calls route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260 with its
   arguments. */
void func_0066F650(Thing *t) {
    route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
}

/* Plays motion 0x33, waits for the actor's record to be active and then for its timer, then moves the actor to
   action 1, substate 0x22. */
void func_00673970(Thing *t) {
    s16 delay;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00679370(t, 0x33, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (D_0071A05E[t->set * 0x60] != 0) {
            t->act[2]++;
            delay = D_0071A071[t->set * 0x60];
            t->unkE = (delay * 0x3C) / D_0023BF7C;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            t->act[0] = 1;
            t->act[1] = 0x22;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Plays motion 0x32, waits for the actor's record to be active and then for its timer, then moves the actor to
   action 1, substate 0x23. */
void func_00673AC0(Thing *t) {
    s16 delay;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00679370(t, 0x32, 0);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (D_0071A05E[t->set * 0x60] != 0) {
            t->act[2]++;
            delay = D_0071A071[t->set * 0x60];
            t->unkE = (delay * 0x3C) / D_0023BF7C;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            t->act[0] = 1;
            t->act[1] = 0x23;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Ticks the actor's animation and, by the state of its interaction slot, starts a waiting or a result motion. */
void tick_motion_zero_and_reenter_bound_wait(Thing *t) {
    t->unk54A = 5;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(FIELD(t, u8, 0xAD0))) {
    case 0:
    case 5:
        break;
    case 1:
    case 6:
        t->act[2] = 3;
        FIELD(t, s8, 0xD7A) = 1;
        t->unkE = 0x78 / D_0023BF7C;
        t->unk32 = 0xFF;
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 2:
    case 3:
    case 4:
        t->act[2] = 6;
        func_00678E60(t, 0x57, 0);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Moves the actor to a waiting or result step by the state of its interaction slot. */
void route_actor_interaction_status(Thing *t) {

    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[t->set * 0x60])) {
    case 1:
    case 6:
        t->act[2] = 1;
        t->shadow = 1;
        FIELD(t, s8, 0xD7A) = 1;
        t->unkE = D_006E56E0[*(s16 *)(D_0071A06E + t->set * 0x60)];
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, D_0071A054[t->set * 0x60]);
        break;
    case 4:
        t->act[2] = 3;
        FIELD(t, s8, 0xD7A) = 1;
        t->unkE = 0x1E;
        select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, FIELD(t, u8, 0xABB));
        break;
    case 5:
        break;
    }
}

/* Steps the animation and counts a wait down; when it ends, moves to step 1 and starts motion 8. */
void advance_actor_wait(Thing *t) {

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        t->act[2] = 1;
        t->shadow = 1;
        t->unkE = D_006E56E0[*(s16 *)(D_0071A06E + t->set * 0x60)];
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, D_0071A054[t->set * 0x60]);
    }
}

/* When the animation reaches its end, moves the actor to the next phase and starts motion 0. */
void advance_actor_completion_to_next_phase(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        func_00678E60(t, 0, 0);
    }
}

/* Plays motion 0xA four times with the actor shown, then puts it in action 4, substate 0xC. */
void advance_actor_four_motion_completions(Thing *t) {

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        t->unkE = 4;
        func_00679370(t, 0xA, 0);
        activate_actor_animation_track_banks(t);
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A069[t->set * 0x60] = 0;
        }
        reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (--t->unkE <= 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
            }
        }
        break;
    }
}

/* Sends the actor to action 1, substate 0x12 when a probe ahead of it hits something, otherwise picks a random
   mode by its slope. */
void choose_actor_probe(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    Vec3 off;
    s8 slope;

    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, &off.x, t->rot[1], hit, normal) == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x12);
        return;
    }
    if (random_number(1) & 1) {
        t->unkBA0 = 0;
    } else {
        slope = t->unkD45;
        if (slope == 1) {
            t->unkBA0 = 2;
        } else if (slope == -1) {
            t->unkBA0 = 3;
        } else {
            t->unkBA0 = 1;
        }
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Puts the actor in action 1, substate 0x17. */
void set_actor_primary_one_substate_seventeen(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0x17;
}

/* Picks the actor's first mode at random (or by its slope), puts it in action 1 and publishes the change. */
void choose_actor_random_incline_initial(Thing *t) {
    s8 slope;

    if (random_number(1) & 1) {
        t->unkBA0 = 0;
    } else {
        slope = t->unkD45;
        if (slope == 1) {
            t->unkBA0 = 2;
        } else if (slope == -1) {
            t->unkBA0 = 3;
        } else {
            t->unkBA0 = 1;
        }
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Sends the actor to action 1, substate 0x12 when a probe ahead of it hits something, otherwise picks a random
   mode by its slope. */
void choose_actor_probe_or_random_incline(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    Vec3 off;
    s8 slope;

    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, &off.x, t->rot[1], hit, normal) == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x12);
        return;
    }
    if (random_number(1) & 1) {
        t->unkBA0 = 0;
    } else {
        slope = t->unkD45;
        if (slope == 1) {
            t->unkBA0 = 2;
        } else if (slope == -1) {
            t->unkBA0 = 3;
        } else {
            t->unkBA0 = 0xA;
        }
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Puts the actor in action 1, substate 4. */
void enter_actor_primary_one_substate_four(Thing *t) {
    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 4);
}

/* Tells whether the thing stands inside the rectangle the actor selected from the room's rectangle lists; an actor with
   none selected accepts everything. */
s32 test_target_inside_zone_rect(ActorRectRef *a, Thing *t) {
    XzRect *r;
    f32 x0, z0, x1, z1;
    s32 list = a->rectList;

    if (list >= 0) {
        r = D_006E5040[(s8)list];
        /* match: the integer sum keeps the offset as the left operand of the addu; the cast re-extends the list byte */
        r = (XzRect *)((a->rectIndex << 3) + (u32)r);
        x0 = r->x0;
        z0 = r->z0;
        x1 = r->x1;
        z1 = r->z1;
        if (t->pos[0] < x0 || t->pos[0] > x1 || t->pos[2] < z0 || t->pos[2] > z1) {
            return 0;
        }
    }
    return 1;
}

/* Advances the actor's record route (marking its roster flag for type 1), samples the first route point for the
   node, publishes a random (0 to 7) interaction transition for the descriptor and enters state 7 step 2. */
void advance_actor_route_and_publish_randomized_interaction_transition_candidate(Thing *t, s8 node, void *desc) {
    RouteView *v = (RouteView *)t;
    Vec3 pt;
    void *seq;

    if (FIELD(t, u8, 4) == 1) {
        write_actor_roster_status_selected_scenario_flag_candidate(v->route, 1);
    }
    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(D_0071A030 + v->route * 0x60);
    if (seq != 0) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(D_0071A030 + v->route * 0x60, seq);
    }
    sample_first_route_point_with_unrestricted_following_node_candidate(&pt, node, FIELD(t, s8, 0x1E2));
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(t, desc, 0x23, random_number(1) & 7);
    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 2);
}
