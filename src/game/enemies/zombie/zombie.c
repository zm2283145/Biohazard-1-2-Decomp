/* BOTH GAMES | game > enemies > zombie > zombie.c */
/* Zombie (type 1).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] the sub-step, where in the step it is. File
 * 1's tables of their functions, which the comments go by:
 *
 *   D_006E49E0      the actions: 0 setting up, 1 moving, 2 grabbing, 3 hurt, 4 down or getting up, 5 waiting for
 *                   its enemy set to start, 7 at doors, 10 coming back into the room (6, 8, 9 and 11 only play
 *                   motion 0x64)
 *   D_006E4CF0      action 1, by the kind of zombie (t->unk4); most then use jtbl_006E4A10
 *   jtbl_006E4A10   the steps of action 1
 *   D_006E4AB0      the steps of action 2
 *   jtbl_006E4AF0   the steps of action 3
 *   jtbl_006E4B20   the steps of action 4
 *   D_006E4B60      the steps of action 5
 *   jtbl_006E4C40   the steps of action 7
 *   jtbl_006E4C60   the steps of action 10 */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "gamedecl.h"

#define BIT(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    s16 v[4];
} Rot4;

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;

extern void (*D_006E49E0[])(Thing *t);
extern u8 D_006E4C78[];
extern EnemySet D_0071A030[];
extern s8 *D_0023AD30[2];
extern f32 D_00239E7C;          /* -9.8 */
extern void *D_006E0450[6];
extern void *D_006DFD48[3];
extern Vec4f **D_006F4C84[];
extern u8 D_006E4CA0[];
extern u8 D_006E4CC0[];
extern void (*D_006E4B60[])(Thing *t);
extern u32 D_0048AD90[];        /* the event flags */
extern Vec3f D_006E5670;        /* a step forward */
extern u8 D_0023BF7C;           /* frames per game frame */
extern void (*jtbl_006E4A10[])(Thing *);
extern ThingSpeed D_006F4DC0[];
extern void (*jtbl_006E5200[])(Thing *t);
extern void (*jtbl_006E5310[])(Thing *t);
extern void (*jtbl_006E5340[])(Thing *t);
extern void (*jtbl_006E5360[])(Thing *t);
extern void (*jtbl_006E53E8[])(Thing *t);
extern void (*jtbl_006E53F8[])(Thing *t);
extern void (*jtbl_006E5518[])(Thing *t);
extern void (*jtbl_006E5530[])(Thing *t);
extern void (*jtbl_006E55C8[])(Thing *t);
extern void (*jtbl_006E4C40[])(Thing *t);
extern void (*D_0023AD70[2])(Thing *t);
extern void (*D_0023AD78[2])(Thing *t);
extern void (*D_0023AD90[2])(Thing *t);
extern void (*jtbl_006E5320[])(Thing *t);
extern void (*D_0023AD98[2])(Thing *t);
extern void (*D_0023ADB0[2])(Thing *t);
extern void (*D_0023ADB8[2])(Thing *t);
extern void (*D_0023ADC8[2])(Thing *t);
extern void (*D_0023ADD0[2])(Thing *t);
extern void (*D_0023ADD8[2])(Thing *t);
extern void (*jtbl_006E5410[])(Thing *t);
extern void (*D_0023ADE8[2])(Thing *t);
extern void (*D_0023ADF0[2])(Thing *t);
extern void (*D_0023AE08[2])(Thing *t);
extern void (*D_0023AE10[2])(Thing *t);
extern void (*D_0023AE20[2])(Thing *t);

void sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(void *pos, s32 a, s32 b, s32 c, s32 d);
void Thing_UpdateTargetRelation(Thing *t, void *target);
s32 func_00678750(Thing *t, s32 n);
void func_006782F0(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);
void Coll_GetFloorHeight(f32 *p, u8 *kind, s32 want);
void Enemy_Wither(Thing *t);
void Zone_CheckFloorSwitches(Thing *t);
void build_rotated_actor_displacement_candidate_0062CA30(Thing *t);
void func_00577870(Thing *t, void *defs, void *ks);
void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(Thing *t, u8 arg, void *p);
void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 mode);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 n);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s32 n);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void create_three_model_works(Thing *t, s32 n);
void choose_actor_category_six_control(Thing *t);
void *memset(void *p, s32 c, u32 n);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act,
                                                                                                  s32 step);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void decrement_actor_c2e_timer(Thing *t);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void func_00664570(Thing *t);
void Enemy_ApplyPushes(Thing *t);
s32 Enemy_IsSecondForm(Thing *t);

/* A point of route node a towards c, with no node after it asked for (-1). */
void sample_first_route_point_with_unrestricted_following_node_candidate(void *pos, s32 a, s32 c) {
    sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, a, -1, c, 0);
}

/* The zombie's frame: keeps its old position and angles, looks at its target, answers a hit, notes whether it stands
   on a floor of kind 0x81, runs the function of its current action (D_006E49E0), moves it and tells the others what
   it did. When its set's room isn't the one we see, it starts action 5, step 0x11 (hidden). */
void tick_actor_696300_pose_contact_state(Thing *t) {
    f32 p[3];
    u8 kind;

    *(Vec3f *)t->prevPos = *(Vec3f *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->unk13F != 0 && func_00678750(t, 0) != 0) {
        func_006782F0(t);
        if (t->unkB9C == 0) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unk4 == 6 ? 0x2D : 0x2A);
        }
    }
    *(Vec3f *)p = *(Vec3f *)t->pos;
    p[1] += 200.0f;
    Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        t->unkD7D = 1;
    } else {
        t->unkD7D = 0;
    }
    Enemy_Wither(t);
    t->unkC29 = t->unkBA3;
    if (t->hp <= 0 || ((t->unkB9B & 1) && t->unkBAC[2] != 0)) {
        t->unkC94 |= 1;
        if (t->hp > 0) {
            t->unkC94 &= ~0x200;
        } else {
            t->unkC94 |= 0x200;
        }
    } else {
        t->unkC94 &= ~1;
        t->unkC94 &= ~0x200;
    }
    t->unkC94 &= ~0x908;
    if (t->unk4 == 6) {
        t->unkC94 |= 0x10;
    }
    D_006E49E0[t->act[0]](t);
    if (t->visible == 1) {
        Zone_CheckFloorSwitches(t);
    }
    if (t->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006E4C78, t->unkD1C);
    Enemy_ApplyPushes(t);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    func_00664570(t);
    if (t->act[0] != 0 && (t->act[0] != 5 || t->act[1] != 0x11) && D_00306590.unk1C != D_0071A030[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 0x11;
        t->act[2] = 0;
        t->act[3] = 0;
    }
}

/* Tells the others about the zombie once: with message 2 for kinds 0 and 8 with byte 0xBA7 set, 1 for kind 1 in the
   rooms D_0023AD30 lists (elsewhere nothing), else 0. */
void func_00664570(Thing *t) {
    if ((t->unk4 == 0 || t->unk4 == 8) && t->unkBA7 != 0) {
        send_once_actor_event_from_four_scenario_tables_candidate(t, 2);
        return;
    }
    if (t->unk4 == 1) {
        if (D_0023AD30[t->unkBAC[3]][t->scenario] >= 0) {
            send_once_actor_event_from_four_scenario_tables_candidate(t, 1);
        }
    } else {
        send_once_actor_event_from_four_scenario_tables_candidate(t, 0);
    }
}

/* Sets the zombie up when it appears: its gravity, shadow and collision sphere by its variant, then its first action.
   That is lying down or waiting as its enemy set says, hidden when its room isn't the one we see, and otherwise
   idling. */
void func_00664600(Thing *t) {
    u8 k;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC37 = 0;
    t->unkC2E = 0;
    t->unkBA5 = 1;
    switch (t->def) {
    case 0x50:
        t->unkAA8 = D_00239E7C;
        break;
    case 0x51:
        t->unkAA8 = -7.5f;
        break;
    case 0x55:
        t->unkAA8 = -2.25f;
        break;
    }
    t->unkC94 |= 0x201;
    t->unkD45 = 0;
    t->unkC9A = 0xFF;
    t->unkC9B = 0xFF;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    if (Enemy_IsSecondForm(t)) {
        if (t->unk4 == 9) {
            if (is_idle() == 1) {
                t->unk1A8 = D_006E0450[5];
            } else {
                t->unk1A8 = D_006E0450[3];
            }
            t->unk1D8 = D_006DFD48[1];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][0];
        } else {
            t->unk1A8 = D_006E0450[1];
            t->unk1D8 = D_006DFD48[1];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][0];
        }
        t->unkB9B = 1;
        t->unkD55 = 0xE;
        t->unk552 = 0xE;
        t->unk551 = 8;
        t->pushA.arg = 3;
        t->pushB.arg = 8;
    } else {
        if (t->unk4 == 6) {
            t->unk1A8 = D_006E0450[0];
            t->unk1D8 = D_006DFD48[2];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][0];
        } else if (t->unk4 == 9) {
            if (is_idle() == 1) {
                t->unk1A8 = D_006E0450[4];
            } else {
                t->unk1A8 = D_006E0450[2];
            }
            t->unk1D8 = D_006DFD48[0];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][1];
        } else {
            t->unk1A8 = D_006E0450[0];
            t->unk1D8 = D_006DFD48[0];
            t->unk1BC = t->unk1AC = t->unkC70 = *D_006F4C84[0][0];
        }
        t->unkB9B = 0;
        t->unkD55 = 0x15;
        t->unk551 = 0xA;
        t->unk552 = 0x15;
        t->unkBA8 = 0x18;
        t->pushA.arg = 3;
        t->pushB.arg = 0xA;
    }
    t->unkD2C = 0;
    t->unkD40 = 0;
    memset(t->unkBE8, 0, 4);
    memset(t->unkC, 0, 8);
    construct_actor_attached_type32_effect_unless_definition_excludes_candidate(t, 3);
    if (D_00306590.unk1C != D_0071A030[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 0x11;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        func_00679370(t, 0, 0);
        return;
    }
    if (D_0071A030[t->set].unk45 & 3) {
        func_00678E60(t, D_006E4CA0[t->unkB9E], 0);
        if (D_0071A030[t->set].unk45 & 1) {
            t->act[2] = 5;
            t->hp = 0;
        } else {
            t->act[2] = 6;
        }
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[3] = 0;
        goto done;
    }
    if (t->unk4 == 0x63) {
        t->unk4 = 0;
        t->act[0] = 4;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
    } else if ((k = t->unkC2B) != 0) {
        func_00678E60(t, D_006E4CC0[k], 0);
        t->act[0] = 5;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        if ((u32)(t->unkC2B - 0xF) <= 1 || t->unkC2B == 0x11) {
            t->visible = 0;
        }
        return;
    } else {
        func_00678E60(t, 0, 0);
        if (D_0071A030[t->set].unk45 & 8) {
            create_three_model_works(t, 3);
        }
        t->unkBA3 = 0;
        if (t->unk4 == 6) {
            choose_actor_category_six_control(t);
            return;
        }
        if (t->unk4 == 9) {
            func_00678E60(t, 0x33, 0);
            t->act[0] = 1;
            t->act[1] = 0x19;
            t->act[2] = 0;
            t->act[3] = 0;
            t->unkBA3 = 1;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        }
    }
    func_006782F0(t);
done:
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Action 1 of kind 6 (in File 2 of most kinds): runs the function of its current step. */
void func_006657A0(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
}

/* Action 1 of kind 7 (in File 2 of kinds 3 and 4): runs the function of its current step and sets byte 0xBA5. */
void func_006657C0(Thing *t) {
    jtbl_006E4A10[t->act[1]](t);
    t->unkBA5 = 1;
}

/* Action 1, step 0, sub-step 1 (File 2: also steps 0x15 and 0x16): plays its motion and goes back to idling when its
   wait, counted in loops of the motion, runs out; when it has a target (flag 0x800) it goes on to sub-step 2 with a
   short wait. */
void func_00665910(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->unkE < 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else if (t->unkC94 & 0x800) {
        t->act[2]++;
        *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
    }
}

/* Action 1, step 0, sub-step 2 (File 2: also steps 0x15 and 0x16): waits a little; then it goes for its target when
   it still has one, else back to sub-step 1. */
void func_006659B0(Thing *t) {
    if (--*(s16 *)t->unkC < 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Action 1, step 1: runs the function of its current sub-step. */
void func_00665A20(Thing *t) {
    jtbl_006E5200[t->act[2]](t);
}

/* Action 1, step 1, sub-step 0: starts walking to the next point of its route and, when its wait is longer than 600
   frames, works out when this motion ends. */
void func_00665A40(Thing *t) {
    s32 rate;
    s16 timer;

    t->act[2]++;
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, (s8)t->unkB9D);
    rate = D_0023BF7C;
    timer = t->unkE;
    if (0x258 / rate < timer) {
        *(s16 *)t->unk10 = timer - (s16)(s32)(*(f32 *)t->layers[0].unk4 - t->layers[0].unk0) / rate - 1;
    } else {
        *(s16 *)t->unk10 = -1;
    }
    t->unkC37 = 0;
}

/* Action 1, step 1, sub-step 3: walks along its route, turning to the next point, until this motion ends; then the
   next walking motion starts and it goes back to sub-step 1. */
void tick_route_walk_alternate_clip(Thing *t) {
    t->unkE--;
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, (s8)t->unkB9D);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)t->unkC44, t->unkBDA);
    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed) > 0) {
        t->act[2] = 1;
        func_00678E60(t, VER(5, 2), 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 1, step 5: runs the function of its current sub-step. */
void dispatch_three_cycle_motion_five(Thing *t) {
    D_0023AD70[t->act[2]](t);
}

/* Action 1, step 5, sub-step 0: starts motion 5 (2 in File 2) at triple speed, three times over. */
void func_006665D0(Thing *t) {
    t->act[2]++;
    t->unkC40 = 3.0f;
    t->unkE = 3;
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 6: runs the function of its current sub-step. */
void dispatch_short_idle_hold(Thing *t) {
    D_0023AD78[t->act[2]](t);
}

/* Action 1, step 9: runs the function of its current sub-step. */
void dispatch_target_facing_motion_46(Thing *t) {
    D_0023AD90[t->act[2]](t);
}

/* Action 1, step 9, sub-step 0: starts motion 0x46 (0x22 in File 2) with mode byte 0xBA3 at 1. */
void func_00666B20(Thing *t) {
    t->act[2]++;
    func_00678E60(t, VER(0x46, 0x22), 0);
    activate_actor_animation_track_banks(t);
    t->unkBA3 = 1;
}

/* Action 1, step 0xB: runs the function of its current sub-step. */
void func_00666F90(Thing *t) {
    jtbl_006E5310[t->act[2]](t);
}

/* Action 1, step 0xB, sub-step 2: waits a little; then it goes for its target when it has one, else back to sub-step
   1. */
void tick_timed_motion_recheck_and_route(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--*(s16 *)t->unkC <= 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
}

/* Action 1, step 0xC: lies in motion 0x61: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of
   its current sub-step. */
void dispatch_motion_61_timed_action(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    jtbl_006E5320[t->act[2]](t);
}

/* Action 1, step 0xC, sub-step 1: lies there until its wait runs out, then gets up (action 4, step 4); when it has a
   target (flag 0x800) it goes on to the next sub-step with a short wait. */
void tick_motion_61_duration(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 4);
    } else if (t->unkC94 & 0x800) {
        t->act[2]++;
        *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
    }
}

/* Action 1, step 0xC, sub-step 2: after a short wait it gets up (action 4, step 4) when it still has a target, else
   goes back to sub-step 1. */
void tick_motion_61_recheck(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--*(s16 *)t->unkC < 0) {
        if (t->unkC94 & 0x800) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 4);
        } else {
            t->act[2] = 1;
        }
    }
}

/* Action 1, step 0xD: runs the function of its current sub-step. */
void dispatch_target_heading_detour(Thing *t) {
    jtbl_006E5340[t->act[2]](t);
}

/* Action 1, step 0xD, sub-step 3: starts motion 5 (2 in File 2) at triple speed, three times over. */
void enter_three_cycle_motion_five(Thing *t) {
    t->act[2]++;
    t->unkC40 = 3.0f;
    t->unkE = 3;
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0xE: runs the function of its current sub-step. */
void dispatch_program_destination(Thing *t) {
    D_0023AD98[t->act[2]](t);
}

/* Action 1, step 0x11: runs the function of its current sub-step. */
void dispatch_destination_approach(Thing *t) {
    D_0023ADB0[t->act[2]](t);
}

/* Action 1, step 0x12: runs the function of its current sub-step. */
void dispatch_probe_interaction_alignment(Thing *t) {
    jtbl_006E5360[t->act[2]](t);
}

/* Action 1, step 0x12, sub-step 1: turns to the heading it has stored (0x9A), then starts motion 0x57 (0x32 in File
   2). */
void turn_to_probe_heading(Thing *t) {
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, t->unk9A - t->rot[1], 0x80) != 0) {
        t->act[2]++;
        func_00678E60(t, VER(0x57, 0x32), 0);
        activate_actor_animation_track_banks(t);
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Action 1, step 0x12, sub-step 2: when motion 0x57 (0x32 in File 2) ends, clears bit 0 of byte 0x115 and starts
   motion 0x58 (0x33). */
void advance_motion_57_to_58(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2]++;
        t->parts[33] &= 0xFE;
        func_00678E60(t, VER(0x58, 0x33), 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Action 1, step 0x14: runs the function of its current sub-step. */
void dispatch_return_to_variant_home(Thing *t) {
    D_0023ADB8[t->act[2]](t);
}

/* Action 1, step 0x17: runs the function of its current sub-step. */
void dispatch_continuous_route_walk(Thing *t) {
    D_0023ADC8[t->act[2]](t);
}

/* Action 1, step 0x17, sub-step 0: heads for the next point of its route and starts walking (motion 5, 2 in File
   2). */
void func_00669170(Thing *t) {
    t->act[2]++;
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, (s8)t->unkB9D);
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x18: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current
   sub-step. */
void dispatch_persisted_integer_position(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023ADD0[t->act[2]](t);
}

/* Action 1, step 0x19: runs the function of its current sub-step. */
void dispatch_motion_33_cycle_wait(Thing *t) {
    jtbl_006E53E8[t->act[2]](t);
}

/* Action 1, step 0x1A: runs the function of its current sub-step. */
void dispatch_slow_turn_route_walk(Thing *t) {
    jtbl_006E53F8[t->act[2]](t);
}

/* Action 1, step 0x1B: runs the function of its current sub-step. */
void dispatch_target_chase_motion_46(Thing *t) {
    D_0023ADD8[t->act[2]](t);
}

/* Action 1, step 0x1B, sub-step 0: starts motion 0x46 (0x22 in File 2) after its target. */
void func_00669710(Thing *t) {
    t->act[2]++;
    func_00678E60(t, VER(0x46, 0x22), 0);
    activate_actor_animation_track_banks(t);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
}

/* Action 1, step 0x1B, sub-step 1: goes after its target, turning to it; picks what to do next when it faces the
   target within 100, and starts step 0x19 when it has lost it. */
void tick_chase_goal_and_turn(Thing *t) {
    s16 err;
    s16 lim;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)t->unkC44, 0x40);
    lim = (u32)t->unkC8C >> 1;
    err = t->unkBD8;
    if (err >= -lim && err <= lim && t->unkBD4 < 100.0f) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (!(t->unkC94 & 0x800)) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x19);
    }
}

/* Action 1, step 0x1D: sets flags 1 and 4 and runs the function of its current sub-step. */
void dispatch_paired_target_alignment(Thing *t) {
    t->unk54A |= 5;
    jtbl_006E5410[t->act[2]](t);
}

/* Action 1, step 0x1E: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current
   sub-step. */
void dispatch_motion_33_target_hold(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023ADE8[t->act[2]](t);
}

/* Action 1, step 0x1E, sub-step 0: starts motion 0x33 (0x13 in File 2) with mode byte 0xBA3 at 1. */
void func_00669DD0(Thing *t) {
    t->act[2]++;
    t->unkBA3 = 1;
    func_00678E60(t, VER(0x33, 0x13), 0);
    activate_actor_animation_track_banks(t);
}

/* Action 1, step 0x1E, sub-step 1: stays still until a target is within 150 straight ahead, then grabs at it (action
   2, step 5). */
void hold_animation_and_enter_target_action(Thing *t) {
    s16 yaw;

    tick_actor_animation_tracks_candidate(t, 0.0f);
    if ((t->unkC94 & 0x800) && t->target != NULL && t->unkBD4 <= 150.0f) {
        yaw = t->unkBD8;
        if (yaw <= 0x1000 && yaw >= -0x1000) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 5);
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
    }
}

/* Action 1, step 0x1F: runs the function of its current sub-step. */
void dispatch_motion_five_chase(Thing *t) {
    D_0023ADF0[t->act[2]](t);
}

/* Action 1, step 0x1F, sub-step 0: goes after its target in motion 5 (2 in File 2). */
void func_00669EE0(Thing *t) {
    t->act[2]++;
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
    t->unkC37 = 0;
}

/* Action 2, step 3: runs the function of its current sub-step. */
void dispatch_motion_3c_turn_sequence(Thing *t) {
    jtbl_006E5518[t->act[2]](t);
}

/* Action 2, step 5: runs the function of its current sub-step. */
void dispatch_motion_47_reaction(Thing *t) {
    D_0023AE08[t->act[2]](t);
}

/* Action 2, step 5, sub-step 0: starts motion 0x47 (0x23 in File 2) with mode byte 0xBA3 at 1, ready to grab whoever
   it touches. */
void func_0066C1B0(Thing *t) {
    t->act[2]++;
    t->unkBA3 = 1;
    func_00678E60(t, VER(0x47, 0x23), 0);
    t->unkB1E = 0;
    t->parts[33] &= 0xFE;
    t->unkC94 &= ~0x20;
}

/* Action 2, step 6: runs the function of its current sub-step. */
void dispatch_target_half_turn_reaction(Thing *t) {
    jtbl_006E5530[t->act[2]](t);
}

/* Action 2, step 0xA: sets its flags to 0x2C, byte 0xBA5 to 1 and byte 0x32 to 0xFF, then runs the function of its
   current sub-step. */
void dispatch_falling_motion_24(Thing *t) {
    t->unk54A = 0x2C;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    jtbl_006E55C8[t->act[2]](t);
}

/* Action 2, step 0xB: sets its flags to 0xD and byte 0x32 to 0xFF, then runs the function of its current sub-step. */
void dispatch_motion_73_finish(Thing *t) {
    t->unk54A = 0xD;
    t->unk32 = 0xFF;
    D_0023AE10[t->act[2]](t);
}

/* Action 2, step 0xB, sub-step 0: starts motion 0x73 (0x1B in File 2) without blending and clears bit 0 of byte
   0x115. */
void func_0066D550(Thing *t) {
    t->act[2]++;
    func_00679370(t, VER(0x73, 0x1B), 0);
    t->parts[33] &= 0xFE;
}

/* Action 5 of this and other enemies, waiting: runs the function of its current step, then sets flag 0x100. */
void dispatch_primary_five_secondary_state(Thing *t) {
    D_006E4B60[t->act[1]](t);
    t->unkC94 |= 0x100;
}

/* Action 5, step 6: stays still in motion 0x38 (0x16 in File 2) until its enemy set may start (byte 0x2E), then,
   after that set's seconds (byte 0x41), starts action 4, step 5. */
void hold_motion_38_until_roster_trigger(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 6;
        func_00678E60(t, VER(0x38, 0x16), 0);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 5);
        }
        break;
    }
}

/* Action 5, step 9: hidden until its enemy set may start (byte 0x2E); then it lies in motion 0x61, from a random
   frame, for that set's seconds (byte 0x41) and gets up (action 4, step 4). */
void func_00670410(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 6;
        t->visible = 0;
        func_00679280(t, 0x61, 0, (random_number(1) & 0xFFFF) % 70);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 4);
        }
        break;
    }
}

/* Action 5, step 0x11: stays hidden and out of play. */
void Enemy_StepHidden(Thing *t) {
    t->visible = 0;
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
}

/* An enemy waiting for event flag 0xBB1 (in its own time, 0xBB2 tenths of a second): it idles
   (motion 0x58 from a random frame) until the flag is set, then starts motion 0x25 or 0x10 (or,
   in step 2, walks out of view); with the flag already set it stays hidden. */
#ifdef NON_MATCHING   /* the event flag tests (the original masks the flag number first) */
/* Action 5, step 0x18: stands in motion 0x58, from a random frame and at its own speed (byte 0xBB2, in tenths), until
   its event flag (byte 0xBB1) is set; then it walks off in motion 0x25 or 0x10 and is hidden. With the flag set from
   the start it is hidden at once. */
void animate_random_start_flag_wait(Thing *t) {
    Vec3f d;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC82 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        if (t->unkBAC[5] != 0 && BIT(D_0048AD90, t->unkBAC[5])) {
            t->act[2] = 3;
            t->visible = 0;
            break;
        }
        t->act[2]++;
        if ((t->unkCC = (f32)(u32)t->unkBAC[6] / 10.0f) <= 0.0f) {
            t->unkCC = 1.0f;
        }
        t->unkD0 = t->unkCC / 2.5f;
        func_00679280(t, 0x58, 0, (random_number(1) & 0xFFFF) % 80);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, t->unkD0);
        if (t->unkBAC[5] != 0 && BIT(D_0048AD90, t->unkBAC[5])) {
            t->act[2]++;
            if (random_number(1) & 0xFFFF & 1) {
                func_00678E60(t, 0x25, 0);
            } else {
                func_00678E60(t, 0x10, 0);
            }
        }
        break;
    case 2:
        d = D_006E5670;
        flvecRotY(&d.x, D_00239E18 * (u16)t->rot[1] / 65536.0f);
        t->pos[0] += d.x;
        t->pos[2] += d.z;
        if (tick_actor_animation_tracks_candidate(t, t->unkCC) > 0) {
            t->act[2]++;
            t->visible = 0;
        }
        break;
    case 3:
        t->visible = 0;
        break;
    }
}
#endif

/* Action 7, at a door: runs the function of its current step. */
void func_00673C10(Thing *t) {
    jtbl_006E4C40[t->act[1]](t);
}

/* Action 7, step 2: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step. */
void dispatch_timed_motion_zero_hiding_bank(Thing *t) {
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    D_0023AE20[t->act[2]](t);
}

/* Action 7, step 2, sub-step 0: starts motion 0 and a wait of two seconds. */
void func_00674D70(Thing *t) {
    t->act[2]++;
    t->unkE = 0x78 / D_0023BF7C;
    func_00678E60(t, 0, 0);
    activate_actor_animation_track_banks(t);
}

/* Whether t's variant is marked (unk5) as a second form. */
s32 Enemy_IsSecondForm(Thing *t) {
    return D_00357500[t->kind].defs[t->def].unk5 == 1;
}

/* Applies t's two pushes; they last only one frame unless 0xD45 is set. */
void Enemy_ApplyPushes(Thing *t) {
    if (t->pushA.v != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(t, t->pushA.arg, &t->pushA);
    }
    if (t->pushB.v != 0) {
        compose_actor_model_node_basis_from_signed16_angle_triple_candidate(t, t->pushB.arg, &t->pushB);
    }
    if (t->unkD45 == 0) {
        t->pushA.v = 0;
        t->pushB.v = 0;
    }
}
