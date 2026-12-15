/* FILE 1 ONLY | game > enemies > zombie > zombie_11_f1.c */
/* Zombie (type 1). Its actions are listed at the top of zombie.c. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"

typedef struct {
    u8 pad0[0xAD0];
    u8 link;
} LinkView;

typedef struct {
    u16 v[3];
} List3;

typedef struct {
    u16 v[2];
} List2;

/* A halfword of each enemy set. */
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;

typedef struct {
    u8 pad0[0xD5C];
    s16 *cursor;
    s16 op;
    s16 arg0;
    s16 arg1;
    s16 arg2;
    s16 arg3;
} StreamView;

typedef struct {
    u8 pad0[0xC44];
    Vec3 nav;
} NavView;

typedef struct {
    u8 state;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;

extern List3 D_0023AE48;
extern List3 D_0023AE50;
extern List2 D_0023AE58;
extern List2 D_0023AE5C;
extern EnemySet D_0071A030[];
extern Row60S D_0071A06E[];     /* 0x3E of each enemy set */
extern s16 D_006E56E0[];
extern s16 D_006E5330[];
extern s8 D_006E5230[];
extern u8 D_0023BF7C;
extern f32 D_006F4DC0[][3];
extern Vec3 D_006E5480;
extern Vec3 D_006E54E0;
extern f32 D_00239E18;
extern u8 D_00386310[];
extern f32 D_006F4DC8[][3];
extern f32 D_00239E78;
extern void (*D_006E4AB0[])(Thing *t);
extern void (*D_006E5440[])(Thing *t, DrawObjFull *p);
extern void (*D_006E54A0[])(Thing *t, DrawObjFull *p);
extern void (*D_006E5580[])(Thing *t);
extern void (*D_006E54F0[])(Thing *t);
extern u8 D_0048AEB0[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *bank, u8 *out, u8 *unused);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act,
                                                                                                  s32 step);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void advance_actor_route_and_publish_randomized_interaction_transition_candidate(Thing *t, u8 a, u8 b);
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, void *list);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
s32 func_00346C50(f32 *from, f32 *to);
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, Thing *o, s32 kind);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void select_actor_action_one_variant_from_session_mode_zero_candidate(Thing *t);
void emit_type_one_visual_effect(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
/* match: the original leaves a second pointer in a1 when it calls flvecRotY, so this file declares it with one more
   argument and keeps its own declarations of the maths functions instead of including vu0.h. */
void flvecRotY(f32 angle, f32 *dst, f32 *src);
void func_00679370(Thing *t, s32 motion, s8 mode);
void decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(Thing *t);
s32 Thing_TakeCandidateTarget(Thing *t);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 step);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 first);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void step_actor_five_units_toward_horizontal(Thing *t, f32 *goal, f32 threshold);
void func_003404F0(f32 *out, f32 *a, f32 *b);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s32 error, s32 step);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 n);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
u16 random_number(s32 n);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);

/* match: reads the divisor first, as the original does */
static inline s16 S16Val(s16 v) {
    return v;
}

/* Kind 1: reads the next command of its program (0xD5C) and the command's one to four values. */
void func_00665240(StreamView *v) {
    v->op = *v->cursor++;
    switch (v->op) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 7:
        v->arg0 = *v->cursor++;
        return;
    case 6:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        return;
    case 5:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        v->arg2 = *v->cursor++;
        return;
    case 1:
        v->arg0 = *v->cursor++;
        v->arg1 = *v->cursor++;
        v->arg2 = *v->cursor++;
        v->arg3 = *v->cursor++;
    default:
        return;
    }
}

/* Action 1, step 2, sub-step 1: plays motion 0xB and goes back to idling when its wait, counted in loops of the
   motion, runs out or it is off the slope (unkD45 0); when it has a target (flag 0x800) it goes on to sub-step 2 with
   a short wait. */
void tick_motion_b_until_timer_flag(Thing *t) {
    u8 profile = t->unkBA1;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) == 2) {
        if (--t->unkE < 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else {
        if (t->unkC94 & 0x800) {
            t->act[2]++;
            *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
            return;
        }
        if (t->unkD45 == 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    }
}

/* Action 1, step 3, sub-step 1: plays motion 0xD and goes back to idling when its wait, counted in loops of the
   motion, runs out or it is off the slope (unkD45 0); when it has a target (flag 0x800) it goes on to sub-step 2 with
   a short wait. */
void tick_motion_d_until_timer_flag(Thing *t) {
    u8 profile = t->unkBA1;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) == 2) {
        if (--t->unkE < 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else {
        if (t->unkC94 & 0x800) {
            t->act[2]++;
            *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
            return;
        }
        if (t->unkD45 == 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    }
}

/* Action 1, step 7, sub-step 0: starts motion 0xC when it moves fast (unkC37), else 0xB. */
void func_00666850(Thing *t) {
    t->act[2]++;
    if (t->unkC37 != 0) {
        func_00678E60(t, 0xC, 0);
    } else {
        func_00678E60(t, 0xB, 0);
    }
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 7, sub-step 1: turns towards its target as it goes, half as fast unless unkC37 is set, until its
   wait runs out or unkD45 is no longer 1; then it picks what to do next. */
void tick_positive_turn_clip_apply_bounded(Thing *t) {
    u8 profile = t->unkBA1;
    s32 step;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) == 2) {
        if (--t->unkE < 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    } else {
        if (t->unkC37 != 0) {
            step = t->unkBDA;
        } else {
            step = t->unkBDA / 2;
        }
        t->rot[1] += S16_ClampAbs(t->unkBD8, step);
        if (t->unkD45 != 1) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* Action 1, step 8, sub-step 0: starts motion 0xE when it moves fast (unkC37), else 0xD. */
void func_006669C0(Thing *t) {
    t->act[2]++;
    if (t->unkC37 != 0) {
        func_00678E60(t, 0xE, 0);
    } else {
        func_00678E60(t, 0xD, 0);
    }
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 8, sub-step 1: turns towards its target as it goes, half as fast unless unkC37 is set, until its
   wait runs out or unkD45 is no longer -1; then it picks what to do next. */
void tick_negative_turn_clip_apply_bounded(Thing *t) {
    u8 profile = t->unkBA1;
    s32 step;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[profile][0]) == 2) {
        if (--t->unkE < 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    } else {
        if (t->unkC37 != 0) {
            step = t->unkBDA;
        } else {
            step = t->unkBDA / 2;
        }
        t->rot[1] += S16_ClampAbs(t->unkBD8, step);
        if (t->unkD45 != -1) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* Action 1, step 0xA, sub-step 1: turns to the next point of its route while its first motion plays, then starts the
   one picked for it (0xD62); on a slope (unkD45) it starts step 2 or 3 instead. */
void tick_patrol_entry_then_motion_result(Thing *t) {
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->unkB9D);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)t->unkC44, t->unkBDA);
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2]++;
        func_00678E60(t, FIELD(t, s16, 0xD62), 0);
        activate_actor_animation_track_banks(t);
        return;
    }
    if (t->unkD45 == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 2);
    } else if (t->unkD45 == -1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 3);
    }
}

/* Action 1, step 0xD, sub-step 0: starts the chase: for its target, or for a route point when a wall blocks the way.
   It starts in motion 5 when it has to turn a quarter or more, else in motion 8. */
void func_00667370(Thing *t) {
    Vec3 from;
    Vec3 to;
    s32 hit;
    Thing *p;
    s32 d;
    s16 diff;
    s32 col;
    s32 row;

    p = t->target;
    t->act[2]++;
    t->unkC40 = 1.5f;
    from = *(Vec3 *)t->pos;
    to = *(Vec3 *)p->pos;
    from.y += 20.0f;
    to.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) {
        t->unkC39 = 1;
        t->unkC9B = Nav_NextPoint(&((NavView *)t)->nav, (Vec3 *)p->pos, (Vec3 *)t->pos);
        d = func_00346C50(t->pos, (f32 *)t->unkC44);
    } else {
        t->unkC39 = 0;
        d = t->unkBD8 + t->rot[1] + D_006E5330[*(s16 *)t->unkC];
    }
    *(s16 *)t->unk10 = d;
    diff = *(s16 *)t->unk10 - t->rot[1];
    if (diff >= 0x4000 || diff < -0x3FFF) {
        func_00678E60(t, 5, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
    } else {
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 1;
    }
    col = (t->unkE >> 8) & 7;
    row = t->unkBA7;
    *(s16 *)t->unkC = D_006E5230[col + row * 8];
    t->unkE = (u8)t->unkE;
}

/* Action 1, step 0xD, sub-step 4: chases, slowing to normal speed, and attacks its target when it can; picks what to
   do next when its wait runs out or it comes onto a slope (unkD45). */
void decelerate_motion_and_admit_action(Thing *t) {

    t->unkC40 -= D_00239E78;
    if (t->unkC40 <= 1.0f) {
        t->unkC40 = 1.0f;
    }
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 ||
        select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        if (tick_actor_animation_tracks_candidate(t, t->unkC40) == 2) {
            if (--t->unkE <= 0) {
                route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            }
        } else if (t->unkD45 != 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* Action 1, step 0x16, sub-step 2: when its motion ends, starts motion 0xA. */
void advance_region_sequence_motion_69(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2]++;
        func_00678E60(t, 0xA, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 1, step 0x16, sub-step 3: plays its motion as many times as it has to, then starts motion 0x36. */
void count_region_sequence_motion_cycles(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->unkE <= 0) {
            t->act[2]++;
            func_00678E60(t, 0x36, 0);
            activate_actor_animation_track_banks(t);
        }
    }
}

/* Action 1, step 0x1C, sub-step 0: starts motion 0x33. */
void func_00669840(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x33, 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x1D, sub-step 2: steps to its route point and starts motion 0x58 when motion 0x57 ends; picks what
   to do next when its target is gone or loses status 0x20000000. */
void tick_motion_57_then_select_motion_58(Thing *t) {
    DrawObjFull *p = t->target;

    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        /* @bug: keeps bit 0 and clears the rest; the same step elsewhere (advance_motion_57_to_58) clears bit 0. */
        t->parts[33] &= 1;
        func_00678E60(t, 0x58, 0);
        activate_actor_animation_track_banks(t);
    }
    if (p == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (!(p->unkBA0 & 0x20000000)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    step_actor_five_units_toward_horizontal(t, (f32 *)t->unkC44, 10.0f);
}

/* Action 1, step 0x24, sub-step 0: starts motion 0x33. */
void func_0066A6F0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x33, 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x25: slides to a saved place over 20 frames (position and heading in equal parts), in motion 5, or
   8 when it is far, then goes back to the saved action, step and timers. */
void interpolate_saved_xyz_and_yaw(Thing *t) {
    u8 step;
    s16 n;

    t->unk54A = 5;
    t->unkC82 = 1;
    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        t->unkCBC = 20;
        t->unkCB0[0] /= (f32)t->unkCBC;
        t->unkCB0[1] /= (f32)t->unkCBC;
        t->unkCB0[2] /= (f32)t->unkCBC;
        t->unkCC0 /= S16Val(t->unkCBC);
        if (((SavedTargetThing *)t)->farBand != 0) {
            func_00678E60(t, 8, 0);
            activate_actor_animation_track_banks(t);
        } else {
            func_00678E60(t, 5, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->unkCB0, t->pos);
        t->rot[1] += t->unkCC0;
        n = t->unkCBC - 1;
        t->unkCBC = n;
        if (n <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->unkCA4;
            t->rot[1] = t->unkCBE;
            t->act[0] = t->unkCC2[0];
            t->act[1] = t->unkCC2[1];
            t->act[2] = t->unkCC2[2];
            t->act[3] = t->unkCC2[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->unkE = t->unkCC8;
        }
        break;
    }
}

/* Action 2, the grab: runs the function of its current step, which needs a target except for step 11. */
void dispatch_paired_action_secondary_state(Thing *t) {
    void *target;
    s32 state;

    state = t->act[1];
    target = t->target;
    if (state == 0xB || target != NULL) {
        D_006E4AB0[(u8)state](t);
    }
}

/* Action 2, step 0: holds its target: runs the function of its current sub-step, or picks another action when the
   target leaves motion 0xB0, being held, during sub-steps 2 to 5. */
void dispatch_first_paired_motion_bank(Thing *t) {
    DrawObjFull *p = t->target;
    u8 phase;

    t->unk54A = 0x2C;
    if (p->unk54F != 0xB0) {
        phase = t->act[2];
        if (phase > 1 && phase < 6) {
            select_actor_action_one_variant_from_session_mode_zero_candidate(t);
            return;
        }
    }
    D_006E5440[t->act[2]](t, p);
}

/* Action 2, step 0, sub-step 4: when its motion ends, starts motion 0x5F, four times over. */
void advance_first_paired_transition_clip(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, 0x5F, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 2, step 0, sub-step 6: plays its motion to the end; at its mark (0x10) it loses 500 health, but keeps at
   least 1, and shows contact effect 0. */
void finish_first_paired_clip(Thing *t) {
    t->unk54A &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (*(s16 *)t->unk10 != 0 && !(t->layers[0].unk0 < (f32)*(s16 *)t->unk10)) {
        *(s16 *)t->unk10 = 0;
        t->hp -= 0x1F4;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        emit_type_one_visual_effect(t);
    }
}

/* Action 2, step 0, sub-step 7: stays at a fixed place (D_006E5480) beside its target and, when its motion ends, goes
   on to sub-step 6 with motion 0x52. */
void maintain_first_paired_exit_offset(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E5480;

    flvecRotY(D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->unk38[0] + off.x;
    t->pos[2] = other->unk38[2] + off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2] = 6;
        func_00678E60(t, 0x52, 0);
    }
}

/* Action 2, step 1: holds its target the other way: runs the function of its current sub-step, or picks another
   action when the target leaves motion 0xB0, being held, during sub-steps 2 to 5. */
void dispatch_second_paired_motion_bank(Thing *t) {
    DrawObjFull *p = t->target;
    u8 phase;

    t->unk54A = 0x2C;
    if (p->unk54F != 0xB0) {
        phase = t->act[2];
        if (phase > 1 && phase < 6) {
            select_actor_action_one_variant_from_session_mode_zero_candidate(t);
            return;
        }
    }
    D_006E54A0[t->act[2]](t, p);
}

/* Action 2, step 1, sub-step 0: sets a wait of one second. */
void initialize_second_paired_bank_wait_timer(Thing *t) {
    t->act[2]++;
    *(s16 *)t->unk10 = 0x3C / D_0023BF7C;
}

/* Action 2, step 1, sub-step 4: when its motion ends, starts motion 0x5F, four times over. */
void advance_second_paired_transition_clip(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, 0x5F, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 2, step 1, sub-step 6: plays its motion to the end; at its mark (0x10) it loses 500 health, but keeps at
   least 1, and shows contact effect 0. */
void finish_second_paired_clip(Thing *t) {
    t->unk54A &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (*(s16 *)t->unk10 != 0 && !(t->layers[0].unk0 < (f32)*(s16 *)t->unk10)) {
        *(s16 *)t->unk10 = 0;
        t->hp -= 0x1F4;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        emit_type_one_visual_effect(t);
    }
}

/* Action 2, step 1, sub-step 7: stays at a fixed place (D_006E54E0) beside its target and, when its motion ends, goes
   on to sub-step 6 with motion 0x52. */
void maintain_second_paired_exit_offset(Thing *t) {
    DrawObjFull *other = t->target;
    Vec3 off = D_006E54E0;

    flvecRotY(D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f, &off.x, &off.x);
    t->pos[0] = other->unk38[0] + off.x;
    t->pos[2] = other->unk38[2] + off.z;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2] = 6;
        func_00678E60(t, 0x52, 0);
    }
}

/* Action 2, step 2: runs the function of its current sub-step, or starts action 1, step 0x1C when the target leaves
   motion 0xB0, being held, during sub-steps 2 to 4. */
void dispatch_third_paired_bank(Thing *t) {
    DrawObjFull *p = t->target;
    u8 step;

    t->unk54A = 0x2C;
    if (p->unk54F != 0xB0) {
        step = t->act[2];
        if (step > 1 && step <= 4) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x1C);
            return;
        }
    }
    D_006E54F0[t->act[2]](t);
}

/* Action 2, step 2, sub-step 0: sets a wait of one second. */
void initialize_third_paired_bank_wait_timer(Thing *t) {
    t->act[2]++;
    *(s16 *)t->unk10 = 0x3C / D_0023BF7C;
}

/* Action 2, step 2, sub-step 2: when its motion ends, starts motion 0x63, four times over. */
void advance_third_paired_clip(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, 0x63, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 2, step 2, sub-steps 4 and 5: clears flag 0x20 and, when its motion ends, starts action 1, step 0x24. */
void clear_control_bit20_and_tick(Thing *t) {
    t->unk54A &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x24);
    }
}

/* Action 2, step 4, sub-step 0: starts motion 0x3D, ready to grab whoever it touches. */
void func_0066C070(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0x3D, 0);
    t->unkB1E = 0;
    t->parts[33] &= 0xFE;
    t->unkC94 &= ~0x20;
}

/* Action 2, step 4, sub-step 1: grabs whoever it touches (step 0, or 1 by byte 0xB1F) with sound 0xE, or picks
   another action when its motion ends. */
void tick_profile_reaction_then_route(Thing *t) {
    u8 profile = t->unkBA1;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[profile][0]) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (t->unkB1E == 1 && Thing_TakeCandidateTarget(t) != 0) {
        request_spatial_actor_sound_bank12(t, 0xE, 0);
        if (t->unkB1F == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0);
            return;
        }
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 1);
    }
}

/* Action 2, step 5, sub-step 1: grabs whoever it touches (step 2) with sound 0xE, or picks what to do next when its
   motion ends. */
void tick_motion_47_then_authority_route(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (t->unkB1E == 1 && Thing_TakeCandidateTarget(t) != 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 2);
        request_spatial_actor_sound_bank12(t, 0xE, 0);
    }
}

/* Action 2, step 6, sub-step 1: when its motion ends, turns it half round and starts motion 0x72. */
void tick_half_turn_entry_then_reverse_yaw(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += (s16)0x8000;
        func_00679370(t, 0x72, 0);
    }
}

/* Action 2, step 6, sub-step 2: from frame 12 of motion 0x72, starts motion 0x3D. */
void tick_motion_72_until_frame_twelve(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->layers[0].unk0 >= 12.0f) {
        t->act[2]++;
        func_00678E60(t, 0x3D, 0);
    }
}

/* Action 2, step 6, sub-step 4: grabs whoever it touches (step 0, or 1 by byte 0xB1F) with sound 0xE, or picks
   another action when its motion ends. */
void finish_half_turn_reaction(Thing *t) {
    u8 profile = t->unkBA1;

    if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[profile][0]) > 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(t);
        return;
    }
    if (t->unkB1E == 1 && Thing_TakeCandidateTarget(t) != 0) {
        request_spatial_actor_sound_bank12(t, 0xE, 0);
        if (t->unkB1F == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0);
            return;
        }
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 1);
    }
}

/* Action 2, step 8: runs the function of its current sub-step, or starts step 7 when the target leaves motion 0xB0,
   being held, during sub-steps 2 to 4. */
void dispatch_roster_paired_bank(Thing *t) {
    DrawObjFull *p = t->target;
    u8 step;

    t->unk54A = 0x2C;
    t->unkC82 = 1;
    if (p->unk54F != 0xB0) {
        step = t->act[2];
        if (step > 1 && step <= 4) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 7);
            return;
        }
    }
    D_006E5580[t->act[2]](t);
}

/* Action 2, step 8, sub-step 0: sets a wait of one second. */
void initialize_roster_paired_wait_timer(Thing *t) {
    t->act[2]++;
    *(s16 *)t->unk10 = 0x3C / D_0023BF7C;
}

/* Action 2, step 8, sub-step 4: when its motion ends, sets its target's answer byte (0xB1E) to 2 and hides (action 5,
   step 0x11), telling the others. */
void finish_roster_paired_transition(Thing *t) {
    DrawObjFull *p = t->target;

    t->unkC82 = 0;
    t->unk32 = 0xFF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        p->unkB1C[2] = 2;
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 5, 0x11);
        t->unkC2B = 0x11;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    }
}

/* Action 2, step 9, sub-step 1: when motion 0x71 ends, turns it half round and starts motion 0x72. */
void finish_motion_71_reverse_yaw(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += (s16)0x8000;
        func_00679370(t, 0x72, 0);
    }
}

/* Action 2, step 9, sub-step 2: from frame 12 of motion 0x72, starts motion 0x6D. */
void tick_motion_72_to_frame_twelve(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->layers[0].unk0 >= 12.0f) {
        t->act[2]++;
        func_00678E60(t, 0x6D, 0);
    }
}

/* Action 2, step 9, sub-step 3: turns to the heading it noted (0x10). */
void tick_motion_6d_and_turn_to_saved_yaw(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, (s16)(*(s16 *)t->unk10 - t->rot[1]),
                                                                   0x800) != 0) {
        t->act[2]++;
    }
}

/* Action 2, step 0xC, sub-step 1: when motion 0x71 ends, turns it half round and starts motion 0x72. */
void finish_motion_71_reverse_yaw_and_select(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->rot[1] += (s16)0x8000;
        func_00679370(t, 0x72, 0);
    }
}

/* Action 2, step 0xC, sub-step 2: from frame 12 of motion 0x72, starts motion 0x73. */
void tick_motion_72(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->layers[0].unk0 >= 12.0f) {
        t->act[2]++;
        func_00678E60(t, 0x73, 0);
    }
}

/* Action 2, step 0xC, sub-step 3: turns to the heading it noted (0x10) while its motion plays at 1.5 times its
   speed. */
void tick_motion_73_at_one_and_half_and_turn(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.5f);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, (s16)(*(s16 *)t->unk10 - t->rot[1]),
                                                                   0x800) != 0) {
        t->act[2]++;
    }
}

/* Action 3, step 5: plays motion 0x1B, then picks what to do next. */
void force_control_override_play_motion_1b(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] |= 1;
        func_00678E60(t, 0x1B, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
        break;
    }
}

/* Action 4, step 3: gets up in motion 0x36, without blending, and idles (action 1, step 0); on a slope the pushes on
   it fade from frame 50. */
void play_motion_36_with_initial_held_tick(Thing *t) {

    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00679370(t, 0x36, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].unk0 <= 50.0f)) {
            decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(t);
        }
        break;
    }
}

/* Action 4, steps 0xA and 0xB, sub-step 3: hidden until D_00386310 has no entry for its set; then, if the room has a
   respawn point for it (number 0xBB5), it goes there with full health and starts action 10 at the step that point
   asks for. */
void lookup_room_relocation(Thing *t) {
    RelocRecord *r;

    t->unk54A |= 1;
    t->visible = 0;
    if (D_00386310[t->set] == 0xFF) {
        r = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(t->scenario, D_0048AEB0[t->scenario],
                                                                               t->unkBAC[9]);
        if (r != NULL) {
            D_0071A030[t->set].unk45 = 0;
            D_0071A030[t->set].unk43[0] = r->unk1;
            t->pos[0] = r->pos[0];
            t->pos[1] = r->pos[1];
            t->pos[2] = r->pos[2];
            t->rot[1] = r->yaw;
            t->hp = t->maxHp;
            t->unkD7B = 0;
            t->unkBA5 = 1;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 0xA,
                                                                                                         r->state);
        }
    }
}

/* Action 4, step 0xC: gets up in motion 0x36, blending into it, and idles (action 1, step 0); on a slope the pushes
   on it fade from frame 50. */
void play_motion_36_with_zero_start_blend(Thing *t) {

    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_00678E60(t, 0x36, 0);
        tick_actor_animation_tracks_candidate(t, 0.0f);
        D_00386310[t->set] = 0xFF;
        t->unkC2E = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        } else if (t->unkD45 != 0 && !(t->layers[0].unk0 <= 50.0f)) {
            decay_two_actor_incline_response_halves_toward_zero_by_sign_mode_candidate(t);
        }
        break;
    }
}

/* Action 5, step 0x1A: hidden until its enemy set may start (byte 0x2E); then it lies in motion 0x61, from a random
   frame, for that set's seconds (byte 0x41) and goes on lying (action 1, step 0xC). */
void wait_hidden_for_trigger(Thing *t) {
    s16 secs;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 6;
        t->visible = 0;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            secs = D_0071A030[t->set].unk41;
            t->unkE = secs * 0x3C / D_0023BF7C;
            func_00679280(t, 0x61, 0, (f32)(random_number(1) % 70));
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
            t->act[0] = 1;
            t->act[1] = 0xC;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* Action 7, step 0, sub-step 3: after a wait, goes through the door (switch 0xAD0) into the next room; a switch of
   kind 0 makes it pick what to do next instead, and without a switch it starts step 2. */
void func_006741A0(Thing *t) {
    LinkView *v = (LinkView *)t;
    u8 bank;
    u8 id;
    u8 unused;

    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(v->link, &bank, &id, &unused) == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 2);
            return;
        }
        if (bank == 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        advance_actor_route_and_publish_randomized_interaction_transition_candidate(t, id, v->link);
    }
}

/* Action 7, step 0, sub-step 5: after a wait, starts motion 8 and sets the door (switch 0xAD0) going. */
void expire_interaction_flag_delay(Thing *t) {

    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        t->act[2] = 3;
        t->unkE = 0x3C;
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, FIELD(t, u8, 0xAD0));
    }
}

/* Action 7, step 1, sub-step 2: looks 60 ahead for a zone of kind 1: for one of type 7 it starts motion 0xC, 0xE or
   8, by the slope (unkD45), for two seconds; for another it picks what to do next. */
void probe_forward_class_one(Thing *t) {
    f32 v[3];
    f32 r[3];
    s8 dir;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 60.0f;
    Thing_RotateVector(t, v, r);
    v[0] = t->pos[0] + r[0];
    v[1] = t->pos[1] + r[1];
    v[2] = t->pos[2] + r[2];
    Zone_Trigger(50.0f, v, t, 1);
    if (FIELD(t, u8, 0xAB8) != 0) {
        switch (FIELD(t, u8, 0xAB9)) {
        case 7:
            t->act[2]++;
            dir = t->unkD45;
            if (dir == 1) {
                t->act[3] = 1;
                func_00678E60(t, 0xC, 0);
            } else if (dir == -1) {
                t->act[3] = 2;
                func_00678E60(t, 0xE, 0);
            } else {
                t->act[3] = 0;
                func_00678E60(t, 8, 0);
            }
            activate_actor_animation_track_banks(t);
            t->unkE = 0x78 / D_0023BF7C;
            FIELD(t, s8, 0xD7A) = 1;
            t->unk32 = 0xFF;
            break;
        default:
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            break;
        }
    }
}

/* Action 7, step 3, sub-step 0: starts motion 0. */
void func_00674E50(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Action 7, step 3, sub-step 1: looks 60 ahead for a zone of kind 4: one of type 1 to 7 makes it start step 0; with
   none it picks what to do next. At the end of its motion it attacks its target when it can. */
void probe_forward_proxy_guard(Thing *t) {
    f32 v[3];
    f32 r[3];

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 60.0f;
    Thing_RotateVector(t, v, r);
    v[0] = t->pos[0] + r[0];
    v[1] = t->pos[1] + r[1];
    v[2] = t->pos[2] + r[2];
    Zone_Trigger(50.0f, v, t, 4);
    if (FIELD(t, u8, 0xAB8) != 0) {
        switch (FIELD(t, u8, 0xAB9)) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 0);
            break;
        }
    } else {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1 &&
        test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0) {
        select_actor_height_and_related_flag_action_transition_candidate(t);
    }
}

/* Action 7, steps 4 and 6, sub-step 7: waits for the switch of its enemy set (byte 0x24): in state 1 or 6 it shows
   its shadow and goes back to sub-step 1 with motion 8 and a wait from a table, in states 2 to 4 it goes on to
   sub-step 4 with motion 0x57. */
void advance_actor_animation(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A030[t->set].unk23[1])) {
    case 1:
    case 6:
        t->act[2] = 1;
        t->shadow = 1;
        FIELD(t, s8, 0xD7A) = 1;
        t->unkE = D_006E56E0[D_0071A06E[t->set].v];
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        return;
    case 2:
    case 3:
    case 4:
        t->act[2] = 4;
        func_00678E60(t, 0x57, 0);
    case 0:
    case 5:
    default:
        return;
    }
}

/* Kind 5, picking how to idle: step 1 when it is in its zone (0xD60), else step 0xA. */
void choose_actor_initial_substate(Thing *t) {
    if (FIELD(t, s16, 0xD60) != 0) {
        t->unkBA0 = 1;
    } else {
        t->unkBA0 = 0xA;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Picks the step of action 1 for going to its target: 7 or 8 on a slope (unkD45), else 4. */
void select_actor_substate(Thing *t) {
    s8 mode = t->unkD45;

    if (mode == 1) {
        t->act[1] = 7;
    } else if (mode == -1) {
        t->act[1] = 8;
    } else {
        t->act[1] = 4;
    }
}

/* Action 3, step 0: picks one of the motions for a hit at random, from one of two lists by where the hit landed
   (0xB1F). */
void func_00679490(Thing *t) {
    List3 a;
    List3 b;
    s32 r;

    if (t->unkB1F == 0) {
        a = D_0023AE48;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &a);
    } else {
        b = D_0023AE50;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &b);
    }
    if (r != 0) {
        r -= 0x12C;
    }
    t->act[1] = 0;
    t->act[3] = r;
}

/* Picks one of the motions for a hit that knocks it down, at random from one of two lists by where the hit landed
   (0xB1F): action 3 step 4, or action 1 step 0 when none will do. Sound 0xA unless byte 0x13E is set. */
void func_00679510(Thing *t) {
    List2 a;
    List2 b;
    s32 r;
    s32 d;
    s32 v;

    if (t->unkB1F == 0) {
        a = D_0023AE58;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &a);
    } else {
        b = D_0023AE5C;
        r = choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(t, &b);
    }
    switch (r) {
    case 0x140:
        d = 4;
        v = 0;
        break;
    case 0x141:
        d = 4;
        v = 1;
        break;
    default:
        t->act[0] = 1;
        d = 0;
        v = 0;
        break;
    }
    t->act[1] = d;
    t->act[3] = v;
    if (t->pad120[0x13E - 0x120] == 0) {
        request_spatial_actor_sound_bank12(t, 0xA, 0);
    }
}
