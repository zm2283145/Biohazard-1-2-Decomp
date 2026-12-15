/* FILE 1 ONLY | game > enemies > zombie > zombie_f1.c */
/* Zombie (type 1). Its actions are listed at the top of zombie.c. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"

/* The delay a zombie waits before its next step. */
typedef struct {
    u8 pad0[0xD5C];
    s32 delay; /* 0xD5C */
} StepPlanView;

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;

typedef struct {
    u8 unk0[6];
    s16 unk6;
    s16 unk8;
} Rec0A;

/* The parts of a zombie that its chase changes. */
typedef struct {
    u8 pad0[0xC40];
    f32 rate;           /* 0xC40: how fast its motion plays */
    f32 next[3];        /* 0xC44: the next point of its route */
    u8 pad1[0xD62 - 0xC50];
    s16 motion;         /* 0xD62: the motion it chases with */
} MotionView;

extern void (*D_006E4CF0[])(Thing *t);
extern void (*jtbl_006E4A10[])(Thing *);
extern void (*jtbl_006E51E8[])(Thing *);
extern void (*jtbl_006E5600[])(Thing *);
extern void (*jtbl_006E5620[])(Thing *);
extern void (*D_0023AD60[2])(Thing *);
extern u8 *D_0023AD58[2];
extern s32 D_006E5160[];
extern s32 D_006E5180[];
extern u8 D_0023BF7C;
extern EnemySet D_0071A030[];
extern ThingSpeed D_006F4DC0[];
extern u32 D_0048AD90[];
extern void (*jtbl_006E5210[])(Thing *t);
extern void (*jtbl_006E5220[])(Thing *t);
extern void (*jtbl_006E5270[])(Thing *t);
extern void (*jtbl_006E5300[])(Thing *t);
extern void (*jtbl_006E53C0[])(Thing *t);
extern void (*jtbl_006E53D0[])(Thing *t);
extern void (*jtbl_006E5558[])(Thing *t);
extern void (*jtbl_006E55B0[])(Thing *t);
extern void (*jtbl_006E55E0[])(Thing *t);
extern void (*jtbl_006E4B20[])(Thing *t);
extern void (*jtbl_006E56D0[])(Thing *t);
extern void (*jtbl_006E4C60[])(Thing *t);
extern Rec0A *D_0023AD68[2];
extern f32 D_006F4DC4[];
extern s8 D_006E5230[];
extern f32 D_00239E78;
extern void (*D_0023AD80[2])(Thing *t);
extern void (*D_0023AD88[2])(Thing *t);
extern void (*D_0023ADA0[2])(Thing *t);
extern void (*D_0023ADA8[2])(Thing *t);
extern void (*D_0023ADC0[2])(Thing *t);
extern void (*D_0023ADE0[2])(Thing *t);
extern void (*D_0023ADF8[2])(Thing *t);
extern void (*D_0023AE00[2])(Thing *t);
extern void (*D_0023AE28[2])(Thing *t);
extern void (*jtbl_006E5700[])(Thing *t);
extern void (*D_0023AE30[2])(Thing *t);
extern void (*jtbl_006E5720[])(Thing *t);
extern f32 D_00239E70;

void func_00604750(Thing *t, f32 c, s32 a, f32 d, u8 b);
s32 Thing_PickTarget(Thing *t, s32 range);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679370(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void func_006050D0(Thing *t);
s8 func_00679430(Thing *t);
void func_006651B0(Thing *t);
void func_00665240(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act,
                                                                                                  s32 step);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);
void func_00679490(Thing *t);
void func_00679510(Thing *t);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);
s32 return_first_matching_type_c_proxy_payload_only_when_admission_callback_returns_one(s32 type, f32 *pos);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 restart);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s32 step);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
void select_actor_height_and_related_flag_action_transition_candidate(Thing *t);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
void step_actor_five_units_toward_horizontal(Thing *t, f32 *goal, f32 threshold);

/* match: passing the flag word through a parameter keeps the compiler's operand order of the bit test. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Action 1, moving: keeps track of the players, looks for a target and runs the function for its kind. */
void func_00664D00(Thing *t) {
    if (t->unkB9C != 1) {
        func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, t->unkD55);
    }
    Thing_PickTarget(t, 0xFA0);
    D_006E4CF0[t->unk4](t);
}

/* Action 1 of kind 0: runs the function of its current step. */
void func_00664D70(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1 of kind 1: runs the function unkD58 picks, then that of its current step. */
void func_00664D90(Thing *t) {
    D_0023AD60[t->unkD58](t);
    jtbl_006E4A10[t->act[1]](t);
}

/* Kind 1: goes on to the next stage (unkD58) of its program for this room (the one for playing offline or online),
   skips as many of the program's commands as its enemy set says and runs the next one. */
void func_00664DF0(Thing *t) {
    StepPlanView *v = (StepPlanView *)t;
    u8 pattern;
    u8 count;
    s8 i;

    t->unkD58++;
    pattern = D_0023AD58[t->unkBAC[3]][t->scenario];
    if (is_idle() == 1) {
        v->delay = D_006E5180[pattern];
    } else {
        v->delay = D_006E5160[pattern];
    }
    count = D_0071A030[t->set].unk39;
    for (i = 0; i < count; i++) {
        func_00665240(t);
    }
    t->unkD7B = count - 1;
    func_006651B0(t);
}

/* Action 1 of kind 2: notes which of its zones it is in (unkD58) and whether that zone's event flag has been set
   (unkD5B, which stays set while it is in one), then runs the function of its current step. */
void latch_first_matching_region_event_then_dispatch_secondary_state(Thing *t) {
    s8 i;
    s32 *ev;

    for (i = 0; i < t->unkBAC[4]; i++) {
        ev = (s32 *)return_first_matching_type_c_proxy_payload_only_when_admission_callback_returns_one(i, t->pos);
        if (ev != NULL) {
            break;
        }
    }
    if (i >= t->unkBAC[4]) {
        t->unkD5B = 0;
    } else {
        t->unkD58 = i;
        if (t->unkD5B != 0 || BitSet(D_0048AD90[*ev >> 5], *ev & 0x1F)) {
            t->unkD5B = 1;
        } else {
            t->unkD5B = 0;
        }
    }
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1 of kind 3: runs the function of its current step and sets byte 0xBA5. */
void dispatch_secondary_state(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
    t->unkBA5 = 1;
}

/* Action 1 of kind 4: runs the function of its current step and sets byte 0xBA5. */
void dispatch_secondary_state_then_mark_actor(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
    t->unkBA5 = 1;
}

/* Action 1 of kind 5: notes whether it is in its zone (0xD60), then runs the function of its current step. */
void test_actor_region_membership(Thing *t) {
    if (return_first_matching_type_c_proxy_payload_only_when_admission_callback_returns_one(t->unkBAC[3],
                                                                                            t->pos) != 0) {
        FIELD(t, s16, 0xD60) = 1;
    } else {
        FIELD(t, s16, 0xD60) = 0;
    }
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1 of kind 8: runs the function of its current step. */
void func_00665810(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1 of kind 9: runs the function of its current step. */
void func_00665830(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1 of kind 10: runs the function of its current step. */
void func_00665850(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1, step 0: runs the function of its current sub-step. */
void func_00665870(Thing *t) {
    jtbl_006E51E8[t->act[2]](t);
}

/* Action 1, step 0, sub-step 0: starts an idling motion, a new one unless it comes from step 0 or 6. */
void func_00665890(Thing *t) {
    t->act[2]++;
    if (t->unkBE8[0] != 1 || (t->unkBE8[1] != 0 && t->unkBE8[1] != 6)) {
        t->unkC38 = func_00679430(t);
    }
    func_00678E60(t, t->unkC38, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Action 1, step 1, sub-step 2: walks on for a short wait, then goes for its target when it still has one, else back
   to sub-step 1. */
void wait_route_walk_recheck_timer(Thing *t) {
    if (--*(s16 *)t->unkC < 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Action 1, step 2: sets its flags to 8 and runs the function of its current sub-step. */
void dispatch_motion_b_wait_phases(Thing *t) {
    t->unk54A = 8;
    jtbl_006E5210[t->act[2]](t);
}

/* Action 1, step 2, sub-step 0: starts motion 0xB. */
void func_00665D90(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0xB, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Action 1, step 2, sub-step 2: goes on for a short wait, then goes for its target when it still has one, else back
   to sub-step 1. */
void wait_motion_b_recheck_timer(Thing *t) {
    if (--*(s16 *)t->unkC < 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Action 1, step 3: sets its flags to 8 and runs the function of its current sub-step. */
void dispatch_motion_d_wait_phases(Thing *t) {
    t->unk54A = 8;
    jtbl_006E5220[t->act[2]](t);
}

/* Action 1, step 3, sub-step 0: starts motion 0xD. */
void func_00665F70(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 0xD, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Action 1, step 3, sub-step 2: goes on for a short wait, then goes for its target when it still has one, else back
   to sub-step 1. */
void wait_motion_d_recheck_timer(Thing *t) {
    if (--*(s16 *)t->unkC < 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Action 1, step 4: the chase: runs the function of its current sub-step. */
void dispatch_chase_phases(Thing *t) {
    jtbl_006E5270[t->act[2]](t);
}

/* Action 1, step 4, sub-step 0: starts the chase with a motion picked from a table, or at once at speed 1.5 when it
   was chasing already. */
void func_00666140(Thing *t) {
    /* match: the chase's own fields go through a second pointer. */
    MotionView *m = (MotionView *)t;
    s8 v;
    u8 k;

    m->rate = 1.5f;
    if (t->unkBE8[0] == 1 && t->unkBE8[1] == 4) {
        t->act[2] = 2;
        k = t->unkBA1;
        tick_actor_animation_tracks_candidate(t, m->rate * D_006F4DC4[k * 3]);
        t->unkC9D = 0;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
        turn_actor_toward_world_position_with_bounded_step_candidate(t, m->next, t->unkBDA);
        return;
    }
    v = D_006E5230[t->unkBAC[0] * 8 + *(s16 *)t->unkC];
    m->motion = v;
    if (v == 5) {
        t->act[2] = 2;
        func_00678E60(t, m->motion, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
    } else {
        t->act[2]++;
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 1;
    }
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
}

/* Action 1, step 5, sub-step 1: chases, slowing to normal speed, and goes back to idling when its wait runs out or it
   comes onto a slope (unkD45). */
void decay_motion_rate_to_one_and_wait(Thing *t) {

    t->unkC40 -= D_00239E78;
    if (t->unkC40 <= 1.0f) {
        t->unkC40 = 1.0f;
    }
    if (tick_actor_animation_tracks_candidate(t, t->unkC40) == 2) {
        if (--t->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else if (t->unkD45 != 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
    }
}

/* Action 1, step 6, sub-step 1: waits; picks what to do next when the wait runs out, or attacks its target sooner, at
   the end of a loop of the motion, when it can. */
void tick_idle_hold_timers(Thing *t) {
    if (--*(s16 *)t->unkC <= 0) {
        *(s16 *)t->unkC = 0;
    }
    if (--t->unkE < 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    } else {
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2 && *(s16 *)t->unkC <= 0) {
            if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0) {
                select_actor_height_and_related_flag_action_transition_candidate(t);
            }
        }
    }
}

/* Action 1, step 7: sets its flags to 8 and runs the function of its current sub-step. */
void dispatch_positive_direction_turn(Thing *t) {
    t->unk54A = 8;
    D_0023AD80[t->act[2]](t);
}

/* Action 1, step 8: sets its flags to 8 and runs the function of its current sub-step. */
void dispatch_negative_direction_turn(Thing *t) {
    t->unk54A = 8;
    D_0023AD88[t->act[2]](t);
}

/* Action 1, step 0xA: runs the function of its current sub-step. */
void dispatch_patrol_entry_loop_and_recheck(Thing *t) {
    jtbl_006E5300[t->act[2]](t);
}

/* Action 1, step 0xD, sub-step 1: turns to the heading it has stored (0x10), three times as fast when unkC37 is set,
   then starts step 7 or 8 on a slope (unkD45) or goes on in motion 8. */
void align_to_stored_heading(Thing *t) {
    s16 step;

    t->unkC82 = 1;
    if (t->unkC37 != 0) {
        tick_actor_animation_tracks_candidate(t, D_00239E70);
        step = t->unkBDA * 3;
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
        step = t->unkBDA;
    }
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, *(s16 *)t->unk10 - t->rot[1], step) != 0) {
        t->act[2]++;
        if (t->unkD45 == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 7);
        } else if (t->unkD45 == -1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 8);
        } else if (t->unkC37 == 0) {
            func_00678E60(t, 8, 0);
        }
        t->unkC37 = 1;
    }
}

/* Action 1, step 0xF: sets its flags to 8 and runs the function of its current sub-step. */
void dispatch_positive_destination_turn(Thing *t) {
    t->unk54A = 8;
    D_0023ADA0[t->act[2]](t);
}

/* Action 1, step 0x10: sets its flags to 8 and runs the function of its current sub-step. */
void dispatch_negative_destination_turn(Thing *t) {
    t->unk54A = 8;
    D_0023ADA8[t->act[2]](t);
}

/* Action 1, step 0x13: the chase that stays near its home: runs the function of its current sub-step. */
void dispatch_home_limited_chase(Thing *t) {
    jtbl_006E53C0[t->act[2]](t);
}

/* Action 1, step 0x13, sub-step 0: starts the chase near its home with a motion picked from a table, or straight at
   its target at speed 1.5 when it was chasing already. */
void func_006685A0(Thing *t) {
    /* match: the chase's own fields go through a second pointer. */
    MotionView *m = (MotionView *)t;
    s8 v;
    u8 k;
    DrawObjFull *p;

    m->rate = 1.5f;
    if (t->unkBE8[0] == 1 && t->unkBE8[1] == 0x13) {
        t->act[2] = 2;
        k = t->unkBA1;
        tick_actor_animation_tracks_candidate(t, m->rate * D_006F4DC4[k * 3]);
        p = t->target;
        *(Vec3 *)m->next = *(Vec3 *)p->unk38;
        turn_actor_toward_world_position_with_bounded_step_candidate(t, m->next, t->unkBDA);
        return;
    }
    v = D_006E5230[t->unkBAC[0] * 8 + *(s16 *)t->unkC];
    m->motion = v;
    if (v == 5) {
        t->act[2] = 2;
        func_00678E60(t, m->motion, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
    } else {
        t->act[2]++;
        func_00678E60(t, 8, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 1;
    }
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
}

/* Action 1, step 0x15: runs the function of its current sub-step. */
void func_00668BC0(Thing *t) {
    D_0023ADC0[t->act[2]](t);
}

/* Action 1, step 0x16: sets its flags to 5 and byte 0x32 to 0xFF, then runs the function of its current sub-step. */
void func_00668E30(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    jtbl_006E53D0[t->act[2]](t);
}

/* Action 1, step 0x16, sub-step 0: takes the heading to turn to (0x10) and the wait for the stage it is in
   (unkD58) and starts walking in motion 5; without a stage it picks what to do next. */
void func_00668E60(Thing *t) {
    Rec0A *r;
    s8 slot;

    t->act[2]++;
    slot = t->unkD58;
    if (slot < 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    r = D_0023AD68[slot];
    *(s16 *)t->unk10 = r[t->unkBAC[3]].unk6;
    t->unkE = r[t->unkBAC[3]].unk8;
    func_00678E60(t, 5, 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x1C: runs the function of its current sub-step. */
void dispatch_motion_33_wait(Thing *t) {
    D_0023ADE0[t->act[2]](t);
}

/* Action 1, step 0x1C, sub-step 1: waits; picks what to do next when the wait runs out, or attacks its target sooner,
   at the end of a loop of the motion, when it can. */
void tick_dual_wait_timers(Thing *t) {
    if (--*(s16 *)t->unkC <= 0) {
        *(s16 *)t->unkC = 0;
    }
    if (--t->unkE <= 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    } else {
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2 && *(s16 *)t->unkC <= 0) {
            if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0) {
                select_actor_height_and_related_flag_action_transition_candidate(t);
            }
        }
    }
}

/* Action 1, step 0x1D, sub-step 1: steps to its route point and turns to the heading it has stored (0x9A), then
   starts motion 0x57; picks what to do next when its target is gone or loses status 0x20000000. */
void approach_paired_route_goal_and_turn(Thing *t) {
    DrawObjFull *p = t->target;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (p == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (!(p->unkBA0 & 0x20000000)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    step_actor_five_units_toward_horizontal(t, (f32 *)t->unkC44, 10.0f);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, (s16)(t->unk9A - t->rot[1]), 0x400) != 0) {
        t->act[2]++;
        func_00678E60(t, 0x57, 0);
    }
}

/* Action 1, step 0x24: runs the function of its current sub-step. */
void dispatch_motion_33_countdown(Thing *t) {
    D_0023ADF8[t->act[2]](t);
}

/* Action 2, step 4: runs the function of its current sub-step. */
void dispatch_motion_3d_reaction(Thing *t) {
    D_0023AE00[t->act[2]](t);
}

/* Action 2, step 7: sets its flags to 13 and runs the function of its current sub-step. */
void func_0066C600(Thing *t) {
    t->unk54A = 13;
    t->unkC82 = 1;
    jtbl_006E5558[t->act[2]](t);
}

/* Action 2, step 9: runs the function of its current sub-step. */
void dispatch_motion_6d_half_turn_exit(Thing *t) {
    jtbl_006E55B0[t->act[2]](t);
}

/* Action 2, step 9, sub-step 0: notes the heading to its target (0x10) and turns to it: in motion 0x71 when the
   target is well behind it, else in motion 0x6D, three sub-steps on. */
void func_0066D150(Thing *t) {
    s16 yaw;

    *(s16 *)t->unk10 = t->unkBD8 + t->rot[1];
    yaw = t->unkBD8;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        func_00678E60(t, 0x71, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x6D, 0);
    }
    t->parts[33] &= 0xFE;
    t->unkC94 &= ~0x20;
}

/* Action 2, step 0xC: runs the function of its current sub-step. */
void dispatch_motion_73_half_turn_exit(Thing *t) {
    jtbl_006E55E0[t->act[2]](t);
}

/* Action 2, step 0xC, sub-step 0: notes the heading to its target (0x10) and turns to it: in motion 0x71 when the
   target is well behind it, else in motion 0x73, three sub-steps on. */
void func_0066D610(Thing *t) {
    s16 yaw;

    *(s16 *)t->unk10 = t->unkBD8 + t->rot[1];
    yaw = t->unkBD8;
    if (yaw >= 0x5000 || yaw < -0x4FFF) {
        t->act[2]++;
        func_00678E60(t, 0x71, 0);
    } else {
        t->act[2] += 3;
        func_00678E60(t, 0x73, 0);
    }
    t->parts[33] &= 0xFE;
    t->unkC94 &= ~0x20;
}

/* Action 4, down or getting up: runs the function of its current step. */
void func_0066E140(Thing *t) {
    jtbl_006E4B20[t->act[1]](t);
}

/* Action 4, step 0xA: waits out of play for a new place, clearing bit 3 of byte 0x45 of its enemy set: runs the
   function of its current sub-step. */
void func_0066F170(Thing *t) {

    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    D_0071A030[t->set].unk45 &= 0xF7;
    jtbl_006E5600[t->act[2]](t);
}

/* Action 4, step 0xA, sub-steps 0 and 4: forgets everyone and lies in motion 0x32 for 20 frames. */
void func_0066F1E0(Thing *t) {
    t->act[2]++;
    t->unkE = 0x14;
    func_006050D0(t);
    if (t->act[3] != 0) {
        func_00678E60(t, 0x32, 0);
    } else {
        func_00679370(t, 0x32, 0);
    }
}

/* Action 4, step 0xB: as step 10, with motion 0x33: runs the function of its current sub-step. */
void dispatch_motion_33_hidden_relocation(Thing *t) {

    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    D_0071A030[t->set].unk45 &= 0xF7;
    jtbl_006E5620[t->act[2]](t);
}

/* Action 4, step 0xB, sub-steps 0 and 4: forgets everyone and lies in motion 0x33 for 20 frames. */
void func_0066F4A0(Thing *t) {
    t->act[2]++;
    t->unkE = 0x14;
    func_006050D0(t);
    if (t->act[3] != 0) {
        func_00678E60(t, 0x33, 0);
    } else {
        func_00679370(t, 0x33, 0);
    }
}

/* Action 5, step 0x1D: hidden until its enemy set may start (byte 0x2E) and that set's seconds (byte 0x41) are over;
   then it shows itself in motion 0xA for the seconds of byte 0xBB1 and starts idling. */
void func_00672B60(Thing *t) {
    s16 delay;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            delay = D_0071A030[t->set].unk41;
            t->unkE = delay * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->unkE = t->unkBAC[5] * 0x3C / D_0023BF7C;
            t->visible = 1;
            func_00678E60(t, 0xA, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
        break;
    }
}

/* Action 7, step 1: sets its flags to 8 and runs the function of its current sub-step. */
void dispatch_directional_interaction_bank(Thing *t) {
    t->unk54A = 8;
    jtbl_006E56D0[t->act[2]](t);
}

/* Action 7, step 1, sub-step 0: starts motion 4. */
void func_006748D0(Thing *t) {
    t->act[2]++;
    func_00678E60(t, 4, 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 1;
}

/* Action 7, step 3: runs the function of its current sub-step. */
void dispatch_proxy_guard_bank(Thing *t) {
    D_0023AE28[t->act[2]](t);
}

/* Action 7, step 4: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step. */
void dispatch_roster_interaction_bank(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    jtbl_006E5700[t->act[2]](t);
}

/* Action 7, step 5: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step. */
void dispatch_two_phase_actor_interaction(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023AE30[t->act[2]](t);
}

/* Action 7, step 6: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step. */
void dispatch_actor_eight_phase_interaction(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    jtbl_006E5720[t->act[2]](t);
}

/* Action 10, coming back into the room: runs the function of its current step. */
void dispatch_actor_primary_seven_response(Thing *t) {
    jtbl_006E4C60[t->act[1]](t);
}

/* Picks how to idle: step 0x12 when there is a door in state 1 ahead; otherwise, at random, step 0, or 0x20 with byte
   0xB9A set, and without it also step 1 on the flat or 2 and 3 on a slope (unkD45). */
void choose_start_state_after_probe(Thing *t) {
    f32 hit[4];
    f32 normal[4];
    f32 probe[4];
    s8 incline;

    probe[1] = 110.0f;
    probe[0] = 0.0f;
    probe[2] = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, probe, t->rot[1], hit, normal) == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x12);
        return;
    }
    if (t->unkB9A != 0) {
        if (random_number(1) & 1) {
            t->unkBA0 = 0;
        } else {
            t->unkBA0 = 0x20;
        }
    } else if (random_number(1) & 1) {
        incline = t->unkD45;
        if (incline == 1) {
            t->unkBA0 = 2;
        } else if (incline == -1) {
            t->unkBA0 = 3;
        } else {
            t->unkBA0 = 1;
        }
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Starts action 3 after a hit, at the step that suits its kind and how it was hit (byte 0x140); returns 1 for a hit
   of kind 2, which picks its mode byte 0xBA3 too. */
s32 enter_hit_response_state(Thing *t) {
    s32 handled = 0;

    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[1] = 5;
    } else if (t->unk4 == 9) {
        t->act[1] = 7;
    } else {
        switch (t->parts2[0]) {
        case 0:
            func_00679490(t);
            if (t->unk520 == 5 || t->unk520 == 8 || t->unk520 == 0x66 || t->unk520 == 0x67) {
                if (random_number(1) % 100 > 0x14) {
                    t->act[3] |= 0x10;
                }
            }
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            func_00679510(t);
            if (t->act[3] != 0) {
                t->unkBA3 = 1;
            } else {
                t->unkBA3 = 2;
            }
            handled = 1;
            break;
        }
    }
    return handled;
}
