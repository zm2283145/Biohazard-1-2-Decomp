/* BOTH GAMES | game > enemies > zombie > zombie_2.c */
/* Zombie (type 1). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "script.h"
#include "options.h"
#include "job.h"
#include "savedtarget.h"

extern u8 D_0023BF7C;

typedef struct {
    s16 v;
    u8 pad[6];
} Rec8;

extern Rec8 D_006E5380[];
extern Rec8 D_006E5382[];
extern Rec8 D_006E5384[];

void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
u8 func_00679430(void);
void activate_actor_animation_track_banks(Thing *t);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);

extern EnemySet D_0071A030[];

/* The actor's walk to a destination: its position, the next point on the way and the destination. */
typedef struct {
    u8 pad0[0x38];
    Vec3 pos;
    u8 pad1[VER(0xC44, 0xC60) - 0x44];
    Vec3 next;
    u8 pad2[VER(0xC9B, 0xCB7) - VER(0xC50, 0xC6C)];
    s8 node;
    u8 pad3[VER(0xD6C, 0xD84) - VER(0xC9C, 0xCB8)];
    Vec3 goal;
} DestView;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);

typedef struct {
    f32 speed;
    f32 pad[2];
} ThingSpeed;

extern ThingSpeed D_006F4DC0[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
s16 S16_ClampAbs(s16 v, s16 lim);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
    Thing *t, s32 act, s32 step);

typedef struct {
    u8 pad0[0xA];
    u8 step;
} StepView;

typedef struct {
    u8 pad0[0xC];
    s16 timer;
} TimerView;
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
extern void (*jtbl_006E5690[])(Thing *t);

extern u8 D_00386310[];
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
void rotate_local_forty_unit_x_offset(Thing *t);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
extern f32 D_006F4DC8[][3];
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
extern u32 D_0048AD90[];
extern Vec3 D_006E5548;
void EvFlag_PutAsOurs(s32 id, s32 on);

f32 Coll_GetFloorHeight(f32 *p, u8 *kind, s32 want);

extern void (*jtbl_006E4AF0[])(Thing *);
void bind_cached_target(Thing *t, u8 target);
void route_actor_target_gate_to_controlled_reset_or_category_idle_candidate(Thing *t);
void func_00679370(Thing *t, s32 motion, s8 mode);
void decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(Thing *t);

void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);

typedef struct {
    u16 v[2];
} IdList2;

extern IdList2 D_0023AE40;

s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, u16 *list);

/* Starts the actor's motion (re-picking it unless its last substate was 6) and a one-second wait. */
void func_006666F0(Thing *t) {
    t->act[2]++;
    if (t->unkBE8[1] != 6) {
        FIELD(t, u8, VER(0xC38, 0xC56)) = func_00679430();
    }
    func_00678E60(t, FIELD(t, u8, VER(0xC38, 0xC56)), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
    FIELD(t, s16, 0xC) = 0x3C / D_0023BF7C;
}

/* Moves the actor to action 2, substate 5 when its target is close, otherwise turns it toward the target. */
void face_target_or_enter_state_two_five(Thing *t) {
    Thing *target = t->target;

    if (t->unkBD4 < 150.0f && (t->unkC94 & 0x800) && target != NULL && FIELD(target, u8, VER(0x54F, 0x54B)) != 0x90) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 5);
    } else {
        t->rot[1] += S16_ClampAbs(t->unkBD8, t->unkBDA);
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Moves to the next phase, sets the wait to its enemy set's seconds and plays the motion its last action byte names. */
void func_00666FB0(Thing *t) {
    t->act[2]++;
    t->unkE = (s16)D_0071A030[t->set].unk41 * 0x3C / D_0023BF7C;
    func_00678E60(t, t->act[3], 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Ticks the actor's animation and counts down its wait, then routes it on; moves it to its next step when it has a
   target within 300 units. */
void tick_timed_motion_until_expiry(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        return;
    }
    if ((t->unkC94 & 0x800) && t->target != NULL && t->unkBD4 <= 300.0f) {
        t->act[2]++;
        FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
    }
}

/* Moves to the next phase, sets a wait of 30 frames per unit of byte 0xBB1 and starts a motion at a random frame. */
void func_006671B0(Thing *t) {
    t->act[2]++;
    t->unkBA3 = 6;
    t->unkE = t->unkBAC[5] * 0x1E;
    func_00679280(t, VER(0x61, 0x2F), 0, (f32)(random_number(1) % 70));
    activate_actor_animation_track_banks(t);
}

/* Checks whether the path to the actor's goal is blocked, picks its next point and starts its motion. */
void func_00667980(Thing *t) {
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
    func_00678E60(t, VER(8, 3), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 1;
}

/* Moves to the next phase, takes its goal from the row of D_006E5380 its byte 0xBA7 names and starts a motion. */
void func_00668A40(Thing *t) {
    t->act[2]++;
    FIELD(t, f32, VER(0xD6C, 0xD84)) = D_006E5380[t->unkBA7].v;
    FIELD(t, f32, VER(0xD70, 0xD88)) = D_006E5382[t->unkBA7].v;
    FIELD(t, f32, VER(0xD74, 0xD8C)) = D_006E5384[t->unkBA7].v;
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

/* Heads for the current route goal, turns the actor toward it and steps its animation. */
void tick_continuous_route_walk_goal_turn(Thing *t) {
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, (s8)t->unkB9D);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), t->unkBDA);
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Shows the actor where its enemy set places it and starts motion 0. */
void func_00669250(Thing *t) {
    t->act[2]++;
    t->visible = 1;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
    t->pos[0] = D_0071A030[t->set].pos[0];
    t->pos[1] = D_0071A030[t->set].pos[1];
    t->pos[2] = D_0071A030[t->set].pos[2];
}

/* Ticks the actor's animation and counts down its wait; at zero, moves it on when it has a target within 230
   units. */
void tick_restored_pose_wait_timer(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        t->unkE = 0;
        if ((t->unkC94 & 0x800) && t->target != NULL && t->unkBD4 <= 230.0f) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 7);
        }
    }
}

/* Moves to the next phase and starts motion 0x33 (0x13 in File 2). */
void func_006693C0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, VER(0x33, 0x13), 0);
    activate_actor_animation_track_banks(t);
}

/* Ticks the actor's animation and counts down its wait at each loop, then moves it on when the wait runs out. */
void tick_motion_33_cycles_until_expiry(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else if (t->unkC94 & 0x800) {
        t->act[2]++;
        FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
    }
}

/* Counts down the actor's wait and, when it ends, sends the actor to its authority state or back to the previous
   step. */
void wait_motion_33_nonpositive_recheck_timer(Thing *t) {
    if (--FIELD(t, s16, 0xC) <= 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Moves to the next phase, starts a motion and heads for the current route goal. */
void func_00669530(Thing *t) {
    t->act[2]++;
    func_00678E60(t, VER(0xA, 6), 0);
    activate_actor_animation_track_banks(t);
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, (s8)t->unkB9D);
}

/* Ticks the actor's animation while turning it toward its route goal at a slow rate, then routes it on when its
   wait ends. */
void tick_slow_turn_route_recheck_and_route(Thing *t) {
    TimerView *v = (TimerView *)t;

    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, (s8)t->unkB9D);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), 0x40);
    if (--v->timer <= 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
            return;
        }
        t->act[2] = 1;
    }
}

/* Makes the route node nearest the actor's target its goal and starts motion 0, or routes the actor on when it has no
   target. */
void func_00669960(Thing *t) {
    Thing *target = t->target;

    t->act[2]++;
    if (target == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    t->unk9A = FIELD(t, s16, 0xC);
    Nav_GetNodePos(&FIELD(t, u8, VER(0xC44, 0xC60)), flGetHierarchySI(target->pos, 8));
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* When the actor's animation reaches its end, hands the actor on to its next action. */
void tick_motion_59_until_positive_result(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

/* Starts the actor's idle motion, then moves it to action 2, substate 6 once its flag is set. */
void initialize_idle_clip(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->unkC94 & 0x800) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 6);
        }
        break;
    }
}

/* Ticks the actor's animation and counts down its wait, then moves the actor on. */
void tick_motion_33_until_countdown(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        } else {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    }
}

/* Waits while the enemy and its target are linked: link byte 4 or 7 ends it at the cost of 10 health (1 is always
   left); when the wait runs out the enemy ends it and puts 0x63 in the target's link byte. */
void apply_signal_dependent_small_health(Thing *t) {
    Thing *partner = t->target;
    u8 link = t->unkB1E;

    if (link == 7) {
        t->act[2] = 5;
        t->hp -= 0xA;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        func_00678E60(t, VER(0x4B, 0x27), 0);
        return;
    }
    if (link == 4) {
        t->act[2] = 5;
        t->hp -= 0xA;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        func_00678E60(t, VER(0x4A, 0x26), 0);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->unkE < 0) {
            t->act[2] = 5;
            partner->unkB1E = 0x63;
            func_00678E60(t, VER(0x4B, 0x27), 0);
        }
    }
}

/* Moves to the next phase, clears the actor's stop bit, starts a motion and saves its facing. */
void func_0066BF20(Thing *t) {
    t->act[2]++;
    t->parts[33] &= 0xFE;
    func_00678E60(t, VER(0x3C, 0x19), 0);
    FIELD(t, s16, 0x10) = t->unkBD8 + t->rot[1];
    t->unkC94 &= ~0x20;
}

/* Turns the actor toward the heading at 0x10 in steps of 0x800 and, when it is there, moves to the next phase. */
void turn_to_saved_target_yaw_by_step_800(Thing *t) {
    t->unkC82 = 1;
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s16, 0x10) - t->rot[1], 0x800) != 0) {
        t->act[2]++;
    }
}

/* Steps the animation at a rate set by the actor's profile and, at its end, selects the next action. */
void tick_profile_third_rate_motion(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1][0]) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Starts one of two turning motions by whether the target lies behind the actor. */
void func_0066C2C0(Thing *t) {
    s16 yaw;

    FIELD(t, s16, 0x10) = t->unkBD8 + t->rot[1];
    yaw = t->unkBD8;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        func_00678E60(t, VER(0x71, 0x40), 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, VER(0x3D, 0x1C), 0);
    }
    t->unkB1E = 0;
    t->parts[33] &= 0xFE;
    t->unkC37 = 1;
    t->unkC94 &= ~0x20;
}

/* Starts an actor's approach to its enemy set's place: arms a six second timer, raises its event flag if it is still
   down and sets the speeds that bring it to the set's position, shifted by a fixed offset turned to its heading, in 16
   steps. */
void start_spawn_row_approach(Thing *t) {
    Vec3 offset;
    s32 id;
    s32 bit;
    u32 word;
    f32 dx;
    f32 dz;

    t->unk32 = 0xFF;
    t->act[2]++;
    FIELD(t, s16, 0x10) = 0x168 / D_0023BF7C;
    id = t->unkBAC[3];
    bit = 1 << (id & 0x1F);
    word = D_0048AD90[id >> 5];
    if (!(word & bit)) {
        EvFlag_PutAsOurs(id, 1);
    }
    offset = D_006E5548;
    flvecRotY(&offset.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
    dx = offset.x + D_0071A030[t->set].pos[0];
    dz = offset.z + D_0071A030[t->set].pos[2];
    dx -= t->pos[0];
    dz -= t->pos[2];
    t->unkCC = dx / 16.0f;
    t->unkD4 = dz / 16.0f;
    func_00678E60(t, VER(0x6A, 0x39), 0);
}

/* Starts a fall: moves to the next phase with a downward speed of 12, plays its motion from frame 50 and makes the
   contact effect. */
void func_0066D3C0(Thing *t) {
    t->act[2]++;
    t->unkD0 = -12.0f;
    func_00679280(t, VER(0x24, 0x35), 0, 50.0f);
    t->parts[33] &= 0xFE;
    attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x53, 1);
}

/* Moves the actor down with its animation held, 4.5 faster each frame up to 300; on the floor it moves to the next
   phase. */
void hold_animation_and_accelerate_actor(Thing *t) {
    u8 kind;
    f32 floor;
    f32 y;
    f32 vy;

    tick_actor_animation_tracks_candidate(t, 0.0f);
    floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
    vy = t->unkD0;
    y = t->pos[1] + vy;
    t->pos[1] = y;
    if (y <= floor) {
        t->act[2]++;
        t->pos[1] = floor;
        t->parts[33] |= 1;
    }
    vy = t->unkD0 - 4.5f;
    t->unkD0 = vy;
    if (vy <= -300.0f) {
        t->unkD0 = -300.0f;
    }
}

/* Clears the falling flag and steps the animation; at its end enters the next state. */
void clear_falling_flag_and_tick_recovery(Thing *t) {
    t->unkBA5 = 0;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 3);
    }
}

/* Sets bit 4 of byte 0x45 of the actor's enemy set and runs the handler for its current substate. */
void mark_roster_reaction_flag(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    jtbl_006E4AF0[t->act[1]](t);
}

/* Binds the actor's cached target and plays the motion its parameter names, then routes the actor on when the
   animation ends. */
void func_0066D890(Thing *t) {
    if (t->act[3] & 0x10) {
        D_0071A030[t->set].unk45 &= 0xEF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        bind_cached_target(t, t->unkC24);
        func_00678E60(t, (t->act[3] & 0xF) + VER(0x13, 7), t->act[3] >> 4);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_target_gate_to_controlled_reset_or_category_idle_candidate(t);
        }
        break;
    }
}

/* Binds the actor's cached target and plays motion 0x21 or 0x22 (0xB or 0xC in File 2) by byte 0xB1F,
   then routes the actor on. */
void initialize_directional_reaction_21_or_22(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        bind_cached_target(t, t->unkC24);
        if (FIELD(t, u8, VER(0xB1F, 0xB37)) == 0) {
            func_00678E60(t, VER(0x21, 0xB), 0);
            break;
        }
        func_00678E60(t, VER(0x22, 0xC), 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_target_gate_to_controlled_reset_or_category_idle_candidate(t);
        }
        break;
    }
}

/* Sets the actor's recovery flags, plays motion 0x25 (0x3E in File 2), then enters action 4,
   substate 8. */
void force_recovery_flags_play_motion_25(Thing *t) {
    t->unk54A = 0x24;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0071A030[t->set].unk45 &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] |= 1;
        func_00678E60(t, VER(0x25, 0x3E), 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 8);
        }
        break;
    }
}

/* Plays motion 0x4B (0x27 in File 2) from frame 46, then enters action 4, substate 9. */
void start_motion_4b_at_frame_forty_six(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A = 4;
    D_0071A030[t->set].unk45 &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00679280(t, VER(0x4B, 0x27), 0, 46.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 9);
        }
        break;
    }
}

/* Plays motion 0x37 (0x15 in File 2) and clears the actor's owner mark, then returns it to action 1, substate 0 when
   the animation ends. */
void play_motion_37_then_clear_pose_mode(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 2;
        func_00679370(t, VER(0x37, 0x15), 0);
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
            break;
        }
        if (t->unkD45 != 0 && !(t->layers[0].unk0 <= VER(50.0f, 90.0f))) {
            decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(t);
        }
        break;
    }
}

/* Starts motion 0x52 (0x2E in File 2), clears the actor's owner mark, then returns it to action 1, substate 0 when
   the animation ends. */
void play_motion_52_clear_owner_binding(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, VER(0x52, 0x2E), 0);
        D_00386310[t->set] = 0xFF;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        }
        break;
    }
}

/* Starts motion 0x38 (0x16 in File 2), clears the actor's owner mark, then returns it to action 1, substate 0 when
   the animation ends. */
void play_motion_38_in_pose_mode_zero(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        func_00678E60(t, VER(0x38, 0x16), 0);
        D_00386310[t->set] = 0xFF;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        }
        break;
    }
}

/* Starts motion 0x3A (0x17 in File 2) plus byte 0xBB1, clears its owner mark, then returns it to action 1, substate 0
   when the animation ends. */
void play_motion_3a_plus_variant(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        func_00678E60(t, t->unkBAC[5] + VER(0x3A, 0x17), 0);
        D_00386310[t->set] = 0xFF;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        }
        break;
    }
}

/* Hides the actor in phase 2 and starts motion 0x32 (0x12 in File 2). */
void set_hidden_phase_two_and_tail_select_motion_32(Thing *t) {
    t->act[2] = 2;
    t->visible = 0;
    func_00678E60(t, VER(0x32, 0x12), 0);
}

/* The same in motion 0x33 (File 2: 0x13), going to action 4, substate 0xC. */
void hold_motion_33_until_roster_trigger(Thing *t) {
    s16 delay;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, VER(0x33, 0x13), 0);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            delay = D_0071A030[t->set].unk41;
            t->unkE = (delay * 0x3C) / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
        }
        break;
    }
}

/* Holds the actor still in motion 0x32 (File 2: 0x12) until its enemy set is triggered (byte 0x2E), waits
   the set's delay in seconds (byte 0x41) and goes to action 4, substate 1. */
void hold_motion_32_until_roster_trigger(Thing *t) {
    s16 delay;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 2;
        func_00678E60(t, VER(0x32, 0x12), 0);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            delay = D_0071A030[t->set].unk41;
            t->unkE = (delay * 0x3C) / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 1);
        }
        break;
    }
}

/* Holds motion 0x3A or 0x3B (0x17 or 0x18 in File 2), by byte 0xBB1, until byte 0x2E of the actor's enemy set is set,
   waits the set's seconds, then enters action 4, substate 6. */
void hold_variant_motion_3a_or_3b(Thing *t) {
    s16 delay;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBAC[5] == 0) {
            t->unkBA3 = 3;
            func_00678E60(t, VER(0x3A, 0x17), 0);
        } else {
            t->unkBA3 = 4;
            func_00678E60(t, VER(0x3B, 0x18), 0);
        }
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            delay = D_0071A030[t->set].unk41;
            t->unkE = (delay * 0x3C) / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 6);
        }
        break;
    }
}

/* The same in motion 0x32 (File 2: 0x12), going to action 1, substate 9; the trigger also passes event 0x32 on to
   the other players. */
void hold_motion_32(Thing *t) {
    s16 delay;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, VER(0x32, 0x12), 0);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            delay = D_0071A030[t->set].unk41;
            t->unkE = (delay * 0x3C) / D_0023BF7C;
            FIELD(t, s8, VER(0xC2B, 0xC48)) = 0xC;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 9);
        }
        break;
    }
}

/* Starts motion 0x33 (0x13 in File 2) and goes straight to action 1, substate 0x1E; its later phases wait for the enemy
   set's byte 0x2E, then for the set's seconds, and enter action 2, substate 5. */
void select_motion_33_then_directly_handoff(Thing *t) {
    s16 delay;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, VER(0x33, 0x13), 0);
        t->act[0] = 1;
        t->act[1] = 0x1E;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            delay = D_0071A030[t->set].unk41;
            t->unkE = (delay * 0x3C) / D_0023BF7C;
            FIELD(t, s8, VER(0xC2B, 0xC48)) = 0xC;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 5);
        }
        break;
    }
}

/* Sets the actor's flags, publishes its action record and puts it in action 1, substate 0xB. */
void publish_action_request(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
    t->act[0] = 1;
    t->act[1] = 0xB;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Shows the actor, starts motion 8 and then holds it. */
void show_motion_eight(Thing *t) {
    StepView *v = (StepView *)t;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (v->step) {
    case 0:
        v->step++;
        t->visible = 1;
        func_00678E60(t, VER(8, 3), 0);
        activate_actor_animation_track_banks(t);
        return;
    case 1:
        t->unkC82 = 1;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    }
}

/* Waiting step of an enemy that drops in: hides it until byte 0x2E of its enemy set is set, waits the set's seconds,
   then shows it in action 2, substate 0xA. */
void func_006732E0(Thing *t) {
    s16 delay;

    t->unk54A = 0xD;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00679280(t, VER(0x24, 0x35), 0, 50.0f);
    case 1:
        t->visible = 0;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            delay = D_0071A030[t->set].unk41;
            t->unkE = delay * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->visible = 1;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0xA);
        }
        break;
    }
}

/* Waiting step of an enemy that stands in view: plays motion 0 until byte 0x2E of its enemy set is set, waits the set's
   seconds, then enters action 1, substate 0x21. */
void func_00673800(Thing *t) {
    s16 delay;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            delay = D_0071A030[t->set].unk41;
            t->unkE = delay * 0x3C / D_0023BF7C;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
            t->act[0] = 1;
            t->act[1] = 0x21;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Runs the handler for the actor's current phase. */
void func_00673C30(Thing *t) {
    jtbl_006E5690[t->act[2]](t);
}

/* Moves to the next phase, sets a flag, starts a motion and clears a state byte. */
void func_00673C50(Thing *t) {
    t->act[2]++;
    t->unkC82 = 1;
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* When the actor's animation ends, starts motion 0x58 (0x33 in File 2) and sets the actor's sideways speed. */
void finish_motion_57_into_58(Thing *t) {
    t->unk54A = 5;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->parts[33] &= 0xFE;
        func_00678E60(t, VER(0x58, 0x33), 0);
        activate_actor_animation_track_banks(t);
        rotate_local_forty_unit_x_offset(t);
    }
}

/* Steps the animation and, when it ends, moves to the next phase and starts motion 0. */
void finish_motion_59_into_next_phase(Thing *t) {
    t->unk54A = 5;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        func_00678E60(t, 0, 0);
    }
}

/* Steps the animation and hides the actor when its countdown runs out. */
void advance_motion_and_hide_only(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->unkE > 0) {
        if (--t->unkE <= 0) {
            t->visible = 0;
        }
    }
}

/* Steps the animation and, when a countdown ends, enters the next state. */
void advance_actor_animation_and_wait_counter(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 1);
    }
}

/* Moves to the next phase, clears the actor's stop bit and starts motion 0x58. */
void enter_actor_interaction_motion58(Thing *t) {
    t->unkC82 = 1;
    t->act[2]++;
    t->parts[33] &= 0xFE;
    func_00678E60(t, VER(0x58, 0x33), 0);
    activate_actor_animation_track_banks(t);
    FIELD(t, s16, 0x10) = 0x3C;
}

/* Picks substate 0x19 or 0x1A at random, puts the actor in action 1 and publishes the change. */
void choose_actor_initial_substate_nineteen(Thing *t) {
    if (random_number(1) & 1) {
        t->unkBA0 = 0x19;
    } else {
        t->unkBA0 = 0x1A;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* In action 1, substate 0xD, phase 0, gives an actor with a target a random wait from 0 to 7. */
void randomize_actor_primary_one_substate_d_counter_when_related_and_phase_zero_candidate(Thing *t) {
    if (t->target != NULL && t->act[2] == 0 && t->act[0] == 1) {
        switch (t->act[1]) {
        case 0xD:
            FIELD(t, s16, 0xC) = random_number(1) & 7;
            break;
        }
    }
}

/* Picks a random value from a list and returns it reduced by 0x6E, or 0. */
s32 func_00679460(Thing *t) {
    IdList2 list = D_0023AE40;
    s32 r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, list.v);

    if (r != 0) {
        r -= 0x6E;
    }
    return r;
}

/* Tells whether an actor in action 3 is in substate 0 or 1 and the hit it has to answer (byte 0x140) is above that
   number. */
s32 test_hit_response_below_limit(Thing *t) {
    u8 v;

    if (t->act[0] != 3) {
        return 0;
    }
    switch (t->act[1]) {
    case 0:
        v = 0;
        break;
    case 1:
        v = 1;
        break;
    default:
        return 0;
    }
    if (t->parts2[0] > v) {
        return 1;
    }
    return 0;
}

/* Tells whether the actor is in action 4, substate 0, 2, 0xA or 0xB. */
s32 test_actor_primary_four_substates_zero(Thing *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 0) {
        return 1;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 0xA) {
        return 1;
    }
    return t->act[1] == 0xB;
}
