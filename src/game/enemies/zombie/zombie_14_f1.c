/* FILE 1 ONLY | game > enemies > zombie > zombie_14_f1.c */
/* Zombie (type 1). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "zombie_home.h"

typedef struct {
    f32 speed;
    f32 mult;
    f32 pad;
} ThingSpeed;

extern ThingSpeed D_006F4DC0[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);

extern u8 D_0071A075[];
extern u8 D_00386310[];
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60S D_0071A04E[];
extern u8 D_0023BF7C;
void func_006050D0(Thing *t);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 a);
u16 random_number(s32 n);
extern u8 D_0023BF7C;

typedef struct {
    u8 pad[0xC44];
    f32 x;
    f32 y;
    f32 z;
} DestView;

typedef struct {
    u8 pad[0xD6C];
    f32 x;
    f32 y;
    f32 z;
} RegionView;

typedef struct {
    u8 pad[0xD48];
    f32 x;
    f32 y;
    f32 z;
} GoalView;

extern f32 D_00239D80;
f32 func_00341860(f32 x);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
s16 func_00346C50(const f32 *a, const f32 *b);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void step_actor_five_units_toward_horizontal(Thing *t, f32 *goal, f32 threshold);
void Thing_RotateVector(Thing *t, f32 *in, f32 *out, s32 flip);
void emit_type_one_visual_effect_from_world_position_and_euler_halves_candidate(f32 *pos, s16 *angles);

extern f32 D_00239E18;

extern Vec3 D_006E5428;
extern Vec3 D_006E5490;

void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void func_00340560(Vec3 *out, Vec3 *to, Vec3 *from);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);

extern Vec3 D_006E5508;

extern Vec3 D_006E5598;

void refresh_actor_control_and_store_explicit_substate_candidate(Thing *t, u8 motion);

extern Vec3 D_006E5470;
extern Vec3 D_006E54D0;

typedef struct {
    u8 pad[0xC];
    s16 count;
} CountView;

extern Vec3 D_006E5460;
extern Vec3 D_006E54C0;

s32 Thing_GetTargetAngle(Thing *t, DrawObjFull *other);
extern Vec3 D_006E5568;
typedef struct {
    s32 v;
    u8 pad[0x5C];
} I60;
extern I60 D_0071A040[];
extern I60 D_0071A048[];

typedef struct {
    u8 pad0[0x10];
    s16 publishTimer;
    u8 pad12[0x115 - 0x12];
    u8 unk115;
    u8 pad116[0xAB8 - 0x116];
    u8 unkAB8;
    u8 unkAB9;
    u8 padABA[0xAC8 - 0xABA];
    s32 heading;
    u8 padACC[0xB98 - 0xACC];
    u8 slot;
    u8 padB99[0xC82 - 0xB99];
    s8 unkC82;
    u8 padC83[0xD48 - 0xC83];
    f32 anchor[3];
} PoseActor;

typedef struct {
    u8 pad[0x60];
} PlayerRow;

extern PlayerRow D_0071A054[];
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);

typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60B;

/* One point of an actor's route: where it is. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad[2];
} StepRow;

extern Row60B D_0071A069[];
extern StepRow *D_0023AD68[2];
s32 Thing_Notices(f32 range, Thing *t, Thing *target, s32 flags, u8 kind);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
extern u16 D_003065AA[];
extern EnemySet D_0071A030[];
extern s8 D_006E57D0[];
extern s8 D_006E57E0[];
void EvFlag_PutAsOurs(s32 id, s32 on);

/* Chases the target while the entry animation plays; leaves the chase when the target is near and ahead, flag 0x800
   is clear or the actor comes to a slope, else starts the next motion when the animation ends. */
void tick_chase_entry(Thing *t) {
    s16 err;
    s16 lim;
    s8 r;
    u8 idx;

    idx = t->unkBA1;
    r = tick_actor_animation_tracks_candidate(t, t->unkC40 * D_006F4DC0[idx].mult);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)t->unkC44, t->unkBDA);
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        lim = (u32)t->unkC8C >> 1;
        err = t->unkBD8;
        if (err >= -lim && err <= lim && t->unkBD4 < 100.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        if (!(t->unkC94 & 0x800)) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        if (t->unkD45 == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 7);
            return;
        }
        if (t->unkD45 == -1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 8);
            return;
        }
        if (r == 1) {
            t->act[2]++;
            func_00678E60(t, FIELD(t, s16, 0xD62), 0);
            activate_actor_animation_track_banks(t);
        }
    }
}

/* Chase tick that loops its motion: steers to the goal; near the goal and facing it, or on a state change, hands over
   to the category handler; otherwise picks the turning state from the direction flag and times the cycle out. */
void tick_chase_loop_timeout(Thing *t) {
    s16 err;
    s16 lim;
    s8 r;
    u8 idx;

    idx = FIELD(t, u8, 0xBA1);
    r = tick_actor_animation_tracks_candidate(t, FIELD(t, f32, 0xC40) * D_006F4DC0[idx].mult);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), FIELD(t, s16, 0xBDA));
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        lim = FIELD(t, u32, 0xC8C) >> 1;
        err = FIELD(t, s16, 0xBD8);
        if (err >= -lim && err <= lim && FIELD(t, f32, 0xBD4) < 100.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        if (!(FIELD(t, s32, 0xC94) & 0x800)) {
            if (FIELD(t, s16, 0xD62) != 5) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 5);
                return;
            }
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
            return;
        }
        if (FIELD(t, s8, 0xD45) == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 7);
            return;
        }
        if (FIELD(t, s8, 0xD45) == -1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 8);
            return;
        }
        if (r == 1) {
            if (--t->unkE <= 0) {
                route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            }
        }
    }
}

/* Ticks the animation, then (unless the vertical/state admission and the height transition apply) turns toward the stored
   destination; within 50 units it routes to the category handler, else the direction byte 1 or -1 enters state 1 step
   0xF or 0x10. */
void approach_program_destination(Thing *t) {
    f32 dx;
    f32 dz;
    s8 d;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), t->unkBDA);
        dx = ((DestView *)t)->x - t->pos[0];
        dz = ((DestView *)t)->z - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        d = t->unkD45;
        if (d == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0xF);
        } else if (d == -1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x10);
        }
    }
}

/* Like approach_program_destination, but probes ahead of the actor first and enters
   state 1 step 0x12 when the probe reports a hit. */
void func_006680F0(Thing *t) {
    f32 dx;
    f32 dz;
    f32 dist;
    f32 hit[3];
    f32 normal[3];
    f32 off[3];

    tick_actor_animation_tracks_candidate(t, D_00239D80);
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), t->unkBDA);
        dx = ((DestView *)t)->x - t->pos[0];
        dz = ((DestView *)t)->z - t->pos[2];
        dist = func_00341860(dx * dx + dz * dz);
        off[0] = 0.0f;
        off[1] = 110.0f;
        off[2] = 100.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off, t->rot[1], hit, normal) == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x12);
            return;
        }
        if (dist <= 50.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* The same walk as approach_program_destination, run while the animation is not in
   its second state or the admission tests fail. */
void func_00668D70(Thing *t) {
    f32 dx;
    f32 dz;

    if (tick_actor_animation_tracks_candidate(t, 1.0f) != 2 || test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 ||
        select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), t->unkBDA);
        dx = ((DestView *)t)->x - t->pos[0];
        dz = ((DestView *)t)->z - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* Turns toward the region's heading, starting motion 0x69 when the turn completes, and moves five units toward the stored
   destination until it is within five units of it. */
void align_to_region_heading(Thing *t) {
    f32 dx;
    f32 dz;
    s16 yaw;

    FIELD(t, s8, 0xC82) = 1;
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s16, 0x10) - t->rot[1], 0x100) != 0) {
        t->act[2]++;
        func_00678E60(t, 0x69, 0);
        activate_actor_animation_track_banks(t);
    }
    dx = ((RegionView *)t)->x - t->pos[0];
    dz = ((RegionView *)t)->z - t->pos[2];
    if (!(func_00341860(dx * dx + dz * dz) <= 5.0f)) {
        yaw = func_00346C50(t->pos, (f32 *)((u8 *)t + 0xD6C));
        t->pos[0] = t->pos[0] + 5.0f * func_003400C0(yaw);
        t->pos[2] = t->pos[2] + 5.0f * func_00340100(yaw);
    }
}

/* While the paired actor (0x24) has bit 29 set, probes ahead and walks toward the goal while the probe state is 2;
   otherwise starts motion 0x59. Without a partner it takes the category route. */
void tick_paired_probe_until_state_differs(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    f32 off[3];
    Thing *other;

    other = *(Thing **)((u8 *)t + 0x24);
    FIELD(t, s8, 0xC82) = 1;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (other == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (!(FIELD(other, s32, 0xBA0) & 0x20000000)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    off[0] = 0.0f;
    off[1] = 110.0f;
    off[2] = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off, t->rot[1], hit, normal) != 2) {
        t->act[2]++;
        t->parts[33] |= 1;
        func_00678E60(t, 0x59, 0);
        return;
    }
    step_actor_five_units_toward_horizontal(t, (f32 *)((u8 *)t + 0xC44), 10.0f);
}

/* Waits for the partner to reach state 0xB0, then starts motion 0x3E at a spot beside it; times out after the
   actor's wait. */
void wait_partner_b0(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off;

    if (other->unk54F == 0xB0) {
        t->act[2]++;
        func_00678E60(t, 0x3E, 0);
        off = D_006E5428;
        flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&off, (Vec3 *)other->unk38, &off);
        func_00340560((Vec3 *)&t->unkCC, &off, (Vec3 *)t->pos);
        FIELD(t, s16, 0xC) = 5;
        other->unkB1C[2] = 0x62;
        FIELD(t, s8, 0xCEF) = 0;
        return;
    }
    if (--FIELD(t, s16, 0x10) <= 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Moves the actor a fifth of its offset each call for five calls while its first motion plays, then starts the
   next motion. */
void align_first_paired_bank_over_five_calls(Thing *t) {
    CountView *v = (CountView *)t;

    if (v->count > 0) {
        v->count--;
        t->pos[0] += t->unkCC / 5.0f;
        t->pos[2] += t->unkD4 / 5.0f;
    }
    t->unkC82 = 0;
    if (t->unkB1E == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x40, 0);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        FIELD(t, s16, 0x10) = 0;
        func_00678E60(t, 0x5E, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Keeps the actor beside its partner at a close offset and plays the motions that go with the link state. */
void maintain_first_paired_close_offset(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E5460;
    u8 link;

    flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = other->unk38[0] + off.x;
    t->pos[2] = other->unk38[2] + off.z;
    link = t->unkB1E;
    if (link == 5) {
        t->act[2] = 6;
        FIELD(t, s16, 0x10) = 0x8A;
        func_00678E60(t, 0x41, 0);
    } else if (link == 3) {
        t->act[2]++;
        func_00678E60(t, 0x4C, 0);
        t->rot[1] += (s16)Thing_GetTargetAngle(t, other);
    } else if (link == 4 || link == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x40, 0);
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->unkE < 0) {
            t->act[2] = 6;
            func_00678E60(t, 0x40, 0);
            other->unkB1C[2] = 0x63;
        } else {
            if (t->unkE & 1) {
                func_00678E60(t, 0x5D, 0);
            } else {
                func_00678E60(t, 0x5E, 0);
            }
            activate_actor_animation_track_banks(t);
        }
    }
}

/* Keeps the actor beside its partner at a far offset and plays the motions that go with the link state. */
void maintain_first_paired_far_offset(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E5470;
    u8 link;

    flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = other->unk38[0] + off.x;
    t->pos[2] = other->unk38[2] + off.z;
    link = t->unkB1E;
    if (link == 5) {
        t->act[2] = 6;
        FIELD(t, s16, 0x10) = 0x6A;
        func_00678E60(t, 0x4F, 0);
    } else if (link == 4) {
        t->act[2] = 6;
        func_00678E60(t, 0x4E, 0);
    } else if (link == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x52, 0);
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->unkE < 0) {
            t->act[2] = 7;
            other->unkB1C[2] = 2;
            func_00678E60(t, 0x50, 0);
        } else {
            if (t->unkE & 1) {
                func_00678E60(t, 0x5F, 0);
            } else {
                func_00678E60(t, 0x60, 0);
            }
            activate_actor_animation_track_banks(t);
        }
    }
}

/* Waits for the partner to reach state 0xB0, then starts motion 0x42 at a spot beside it; times out after the
   actor's wait. */
void wait_partner_b0_then_prepare_motion_42(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off;

    if (other->unk54F == 0xB0) {
        t->act[2]++;
        func_00678E60(t, 0x42, 0);
        off = D_006E5490;
        flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&off, (Vec3 *)other->unk38, &off);
        func_00340560((Vec3 *)&t->unkCC, &off, (Vec3 *)t->pos);
        FIELD(t, s16, 0xC) = 5;
        other->unkB1C[2] = 0x62;
        FIELD(t, s8, 0xCEF) = 0;
        return;
    }
    if (--FIELD(t, s16, 0x10) <= 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
    }
}

/* Moves the actor a fifth of its offset each call for five calls while its second motion plays, then starts motion
   0x65. */
void align_second_paired_bank_then_motion_65(Thing *t) {
    CountView *v = (CountView *)t;

    if (v->count > 0) {
        v->count--;
        t->pos[0] += t->unkCC / 5.0f;
        t->pos[2] += t->unkD4 / 5.0f;
    }
    if (t->unkB1E == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x44, 0);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        FIELD(t, s16, 0x10) = 0;
        func_00678E60(t, 0x65, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Keeps the actor beside its partner at a second close offset and plays the motions that go with the link state. */
void maintain_second_paired_close_offset(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E54C0;
    u8 link;

    flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = other->unk38[0] + off.x;
    t->pos[2] = other->unk38[2] + off.z;
    link = t->unkB1E;
    if (link == 5) {
        t->act[2] = 6;
        FIELD(t, s16, 0x10) = 0x66;
        func_00678E60(t, 0x45, 0);
    } else if (link == 3) {
        t->act[2]++;
        func_00678E60(t, 0x53, 0);
        t->rot[1] += (s16)Thing_GetTargetAngle(t, other);
    } else if (link == 4 || link == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x44, 0);
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        if (--t->unkE < 0) {
            t->act[2] = 6;
            other->unkB1C[2] = 0x63;
            func_00678E60(t, 0x44, 0);
        } else if (t->unkE & 1) {
            func_00678E60(t, 0x64, 0);
        } else {
            func_00678E60(t, 0x65, 0);
        }
    }
}

/* Keeps the actor beside its partner at a second far offset and plays the motions that go with the link state. */
void maintain_second_paired_far_offset(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E54D0;
    u8 link;

    flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = other->unk38[0] + off.x;
    t->pos[2] = other->unk38[2] + off.z;
    link = t->unkB1E;
    if (link == 5) {
        t->act[2] = 6;
        FIELD(t, s16, 0x10) = 0x6C;
        func_00678E60(t, 0x4F, 0);
    } else if (link == 4) {
        t->act[2] = 6;
        func_00678E60(t, 0x4E, 0);
    } else if (link == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x52, 0);
    } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->unkE < 0) {
            t->act[2] = 7;
            other->unkB1C[2] = 2;
            func_00678E60(t, 0x50, 0);
        } else {
            if (t->unkE & 1) {
                func_00678E60(t, 0x5F, 0);
            } else {
                func_00678E60(t, 0x60, 0);
            }
            activate_actor_animation_track_banks(t);
        }
    }
}

/* Emits a type 1 visual effect at the translation of model node 0x15 (0xE when bit 0 of 0xB9B is set), moved ten units
   forward along the actor's heading and facing opposite to it. */
void emit_type_one_visual_effect(Thing *t) {
    f32 pos[3];
    f32 rotated[3];
    f32 fwd[3];
    s16 euler[3];
    Mat44 m;
    s32 flip;
    u8 node;
    s16 yaw;

    flip = t->unkB9B & 1;
    node = flip != 0 ? 0xE : 0x15;
    m = **(Mat44 **)((node << 2) + (s32)FIELD(t, u8 *, 0x34) + 0x820);
    pos[0] = m.m[3][0];
    pos[1] = m.m[3][1];
    pos[2] = m.m[3][2];
    fwd[2] = 10.0f;
    fwd[0] = 0.0f;
    fwd[1] = 0.0f;
    Thing_RotateVector(t, fwd, rotated, flip);
    pos[0] += rotated[0];
    pos[1] += rotated[1];
    pos[2] += rotated[2];
    euler[0] = 0;
    yaw = t->rot[1] - 0x8000;
    euler[2] = 0;
    euler[1] = yaw;
    emit_type_one_visual_effect_from_world_position_and_euler_halves_candidate(pos, euler);
}

/* Waits for the partner to reach state 0xB0, then starts motion 0x48 and snaps the actor to a spot beside it;
   times out after the actor's wait. */
void wait_partner_b0_then_snap_rotated_offset(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E5508;

    if (other->unk54F == 0xB0) {
        t->act[2]++;
        func_00678E60(t, 0x48, 0);
        flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = other->unk38[0] + off.x;
        t->pos[2] = other->unk38[2] + off.z;
        other->unkB1C[2] = 0x62;
        FIELD(t, s8, 0xCEF) = 0;
        return;
    }
    if (--FIELD(t, s16, 0x10) <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x19);
    }
}

/* Waits for the partner to reach state 0xB0, then starts motion 0x6F at a spot beside it; times out to action 2,
   substate 7. */
void func_0066CB30(Thing *t) {
    Vec3 v;
    Thing *p;
    s16 n;

    p = t->target;
    if (FIELD(p, u8, 0x54F) == 0xB0) {
        t->act[2]++;
        func_00678E60(t, 0x6F, 0);
        v = D_006E5568;
        flvecRotY(&v.x, D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f);
        t->pos[0] = v.x + D_0071A040[t->set].v;
        t->pos[2] = v.z + D_0071A048[t->set].v;
        FIELD(p, s8, 0xB1E) = 0x62;
        return;
    }
    n = FIELD(t, s16, 0x10) - 1;
    FIELD(t, s16, 0x10) = n;
    if (n <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 7);
    }
}

/* Moves the actor four units back along its facing while its animation plays and finishes the step when it ends. */
void step_back_four_units_then_finish(Thing *t) {
    Vec3 off;

    t->unkC82 = 0;
    t->unk32 = 0xFF;
    off = D_006E5598;
    flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] += off.x;
    t->pos[2] += off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        refresh_actor_control_and_store_explicit_substate_candidate(t, 8);
        D_0071A075[t->set * 0x60] = 1;
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 8);
    }
}

void tick_recover_to_state_4_3(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    D_0071A075[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_006050D0(t);
        if (t->act[3] != 0) {
            func_00678E60(t, 0x33, 0);
        } else {
            func_00679370(t, 0x33, 0);
        }
        activate_actor_animation_track_banks(t);
        if (t->hp <= 0) {
            t->act[2] = 3;
        }
        break;
    case 1:
        if (t->unkE >= 0) {
            t->unkE--;
        }
        if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) && t->unkE < 0) {
            D_0071A075[t->set * 0x60] = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 3);
        } else {
            if (--FIELD(t, s16, 0xC) < 0) {
                t->act[2] = 2;
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        return;
    case 2:
        if (t->unkE >= 0) {
            t->unkE--;
        }
        if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
            if (t->unkE < 0) {
                D_0071A075[t->set * 0x60] = 0;
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 3);
                tick_actor_animation_tracks_candidate(t, 0.0f);
                break;
            }
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2] = 1;
            FIELD(t, s16, 0xC) = (random_number(1) % 120 + 0x3C) / D_0023BF7C;
        }
        break;
    case 3:
        if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
            if (D_00386310[t->set] == 0xFF) {
                D_0071A075[t->set * 0x60] = 0;
                t->hp = D_0071A04E[t->set].v;
                t->unkBE8[0] = t->act[0];
                t->unkBE8[1] = t->act[1];
                t->act[0] = 4;
                t->act[1] = 3;
                t->act[2] = 0;
                func_006782F0(t);
                publish_actor_category_dependent_c36_event_selector_candidate(t, 3);
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 5:
        t->act[2] = 3;
        func_00678E60(t, 0x33, 0);
        t->unkBA3 = 1;
        break;
    case 6:
        t->act[2] = 1;
        t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
        FIELD(t, s16, 0xC) = (random_number(1) % 120 + 0x3C) / D_0023BF7C;
        func_00678E60(t, 0x33, 0);
        t->unkBA3 = 1;
        break;
    }
}

/* Turns toward the stored yaw and moves five units toward the stored point until it is within five units, then ticks the
   animation. */
void func_00673CA0(Thing *t) {
    f32 dx;
    f32 dz;
    s16 yaw;

    FIELD(t, s16, 0x54A) = 4;
    FIELD(t, s8, 0xC82) = 1;
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s32, 0xAC8) - t->rot[1], 0x80) != 0) {
        t->act[2]++;
    }
    dx = ((GoalView *)t)->x - t->pos[0];
    dz = ((GoalView *)t)->z - t->pos[2];
    if (!(func_00341860(dx * dx + dz * dz) <= 5.0f)) {
        yaw = func_00346C50(t->pos, (f32 *)((u8 *)t + 0xD48));
        t->pos[0] = t->pos[0] + 5.0f * func_003400C0(yaw);
        t->pos[2] = t->pos[2] + 5.0f * func_00340100(yaw);
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Holds the interaction pose, republishes the record every 60 frames and moves on when the interaction ends. */
void tick_interaction_pose_hold(Thing *t) {
    PoseActor *actor = (PoseActor *)t;
    s32 status;
    s16 left;

    actor->unkC82 = 1;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    actor->unkAB8 = 0;
    actor->unkAB9 = 0;
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, *(u8 *)&D_0071A054[actor->slot], t);
    t->rot[1] = actor->heading;
    *(Vec3 *)t->pos = *(Vec3 *)actor->anchor;
    if (actor->publishTimer >= 0x3D) {
        actor->publishTimer = 0x3C;
    }
    left = actor->publishTimer - 1;
    actor->publishTimer = left;
    if (left <= 0) {
        actor->publishTimer = 0x3C;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x22);
    }
    status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(
        *(u8 *)&D_0071A054[actor->slot]);
    if (status == 1 || status == 6 || status == 5) {
        t->act[2]++;
        actor->unk115 |= 1;
        func_00678E60(t, 0x59, 0);
        return;
    }
    if (actor->unkAB8 != 0) {
        switch (actor->unkAB9) {
        case 7:
            t->act[2]++;
            actor->unk115 |= 1;
            func_00678E60(t, 0x59, 0);
            break;
        }
    }
}

/* Shows the actor, plays motions 0x36, 8 and 0x68 in turn and moves it to action 4, sub-action 0xC. */
void play_motion_chain_36_8_68(Thing *t) {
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
        func_00679370(t, 0x36, 0);
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A069[t->set].v = 0;
        }
        t->unkC37 = 0;
        reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 8, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 0x68, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
        }
        break;
    }
}

/* Shows the actor in motion 8 for 180 frames' time and then puts it back in its start state; when the first three
   scenario halfwords are all 1 it plays motions 8 and 0x68 to their ends instead and moves to action 4, sub-action
   0xC. */
void advance_actor_timed_motion8_then68_sequence_with_room_specific_skip_candidate(Thing *t) {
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
        if (D_003065AA[0] == 1 && D_003065AA[1] == 1 && D_003065AA[2] == 1) {
            t->act[2] = 2;
            func_00679370(t, 8, 0);
        } else {
            t->unkE = 180 / D_0023BF7C;
            func_00679370(t, 8, 0);
            activate_actor_animation_track_banks(t);
        }
        if (t->unk4 == 1) {
            t->unkD58 = 0;
            D_0071A069[t->set].v = 0;
        }
        t->unkC37 = 0;
        reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 0x68, 0);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
        }
        break;
    }
}

/* Picks the next action 1 sub-action of an actor on a marked route: 0x15 to head for its route point or 0x16 within 50
   units of it; off the route, by the target's metric and distance. */
void func_00677880(Thing *t) {
    Thing *target = t->target;
    StepRow *row;
    f32 dx;
    f32 dz;
    f32 dist;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 ||
        select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        if (t->unkD5B != 0) {
            /* match: the row address is table + index * 10 with the table first; &D[a][b] adds them the other way. */
            row = (StepRow *)((s32)D_0023AD68[t->unkD58] + t->unkBAC[3] * 10);
            dx = row->x - t->pos[0];
            dz = row->z - t->pos[2];
            if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
                t->act[0] = 1;
                t->act[1] = 0x16;
            } else {
                t->act[0] = 1;
                t->act[1] = 0x15;
            }
        } else {
            dx = target->pos[0] - t->pos[0];
            dz = target->pos[2] - t->pos[2];
            dist = func_00341860(dx * dx + dz * dz);
            if (target != NULL && t->unkBF8[(u8)t->unkC25][t->unkC26] >= 0xFA0) {
                if (!(dist <= 150.0f)) {
                    t->act[0] = 1;
                    t->act[1] = 4;
                } else {
                    t->act[0] = 1;
                    t->act[1] = 6;
                }
            } else {
                t->act[0] = 1;
                t->act[1] = 0xA;
            }
        }
        func_006782F0(t);
        publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
    }
}

/* Category 4: moves to action 2, sub-action 0xC when the actor can act on its target and notices it within 150 units,
   otherwise picks an action 1 sub-action from the target's metric and distance. */
void choose_category_four_state(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;
    f32 dist;

    if (target != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0 &&
            Thing_Notices(150.0f, t, target, 0x10000, t->unkD55) != 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0xC);
            return;
        }
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        dist = func_00341860(dx * dx + dz * dz);
        if (target != NULL && t->unkBF8[(u8)t->unkC25][t->unkC26] >= 0xFA0) {
            if (!(dist <= 150.0f)) {
                t->act[0] = 1;
                t->act[1] = 4;
            } else {
                t->act[0] = 1;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
        publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
    }
}

/* Category 5: picks an action 1 sub-action from the target's metric and distance, unless the tests for acting on the
   target take over. */
void choose_category_five_state(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;
    f32 dist;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 ||
        select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        dist = func_00341860(dx * dx + dz * dz);
        if (target != NULL && t->unkBF8[(u8)t->unkC25][t->unkC26] >= 0xFA0) {
            if (!(dist <= 150.0f)) {
                t->act[0] = 1;
                t->act[1] = 4;
            } else {
                t->act[0] = 1;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
        publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
    }
}

/* Picks an action 1 sub-action: 0x19 when the target's metric is below 0xFA0, otherwise 0x1B or 0x1C by whether the
   target is more than 150 units away, unless the tests for acting on the target take over. */
void choose_state_by_target_distance(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;

    if (target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 0xFA0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x19);
        return;
    }
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 ||
        select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        if (!(func_00341860(dx * dx + dz * dz) <= 150.0f)) {
            t->act[0] = 1;
            t->act[1] = 0x1B;
        } else {
            t->act[0] = 1;
            t->act[1] = 0x1C;
        }
        func_006782F0(t);
        publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
    }
}

/* Looks up the roster record's scenario flag id (table D_006E57E0 by its sub-index and the D_006E57D0 slot) and
   sets it through EvFlag_PutAsOurs with on. */
void write_actor_roster_status_selected_scenario_flag_candidate(s32 idx, s32 on) {
    EnemySet *rec = &D_0071A030[idx & 0xFF];
    s8 k = D_006E57D0[rec->room];

    if (k >= 0) {
        /* match: the cast pair extends k again before the multiply */
        EvFlag_PutAsOurs(D_006E57E0[rec->unk29 + (s8)(s32)k * 4], on);
    }
}

/* Chooses lunge, return-to-home, or distance-based pursuit after a reset. */
// src: BEHAVIOUR (category 6 home-circle action choice)
void Zombie_ChooseHomeAction(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;
    f32 r;
    f32 dist;
    f32 targetDist;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0 &&
        Thing_Notices(150.0f, t, target, 0x10000, t->unkD55) != 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0xC);
        return;
    }
    dx = (f32)D_006E5380[t->unkBA7].x - t->pos[0];
    dz = (f32)D_006E5380[t->unkBA7].z - t->pos[2];
    r = (f32)D_006E5380[t->unkBA7].radius;
    dist = func_00341860(dx * dx + dz * dz);
    targetDist = t->unkBD4;
    if (!(r < dist)) {
        if (target != NULL && t->unkBF8[(u8)t->unkC25][t->unkC26] >= 4000) {
            if (targetDist > 150.0f) {
                t->act[0] = 1;
                t->act[1] = 0x13;
            } else {
                t->act[0] = 1;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
    } else {
        t->act[0] = 1;
        t->act[1] = 0x14;
    }
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}
