/* FILE 1 ONLY | game > enemies > giant bee > giant_bee_f1.c */
/* Giant bee (type 6).
 *
 * t->unkBA3 says what it holds on to: 0 the floor, 1 a wall, 2 the ceiling, 3 nothing (it flies). Its actions are in
 * D_006FC210: 1 moving (steps in D_006FC130), 2 attacking, 3 hurt (steps in jtbl_006FC180), 4 down or dead (steps in
 * jtbl_006FC1B0), 5 hidden until its enemy set may start (steps in D_006FC1C0). */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "gamedecl.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD00];
    f32 normal[3];           /* 0xD00: the wall's normal */
    f32 point[3];            /* 0xD0C: the point on the wall */
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to the surface it holds on to */
    f32 floorY;              /* 0xD28: the height of the floor below it */
} GiantBee;

extern f32 D_00239E5C;
extern u8 D_0023BF7C; /* frames per game frame */
extern void (*D_006FC130[])(Thing *); /* the steps of action 1 */
extern void (*D_006FC1C0[])(Thing *); /* the steps of action 5 */
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(Thing *t);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void choose_actor_6c_path_action(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate(Thing *t, f32 *normal, f32 *point);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, u8 b);
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t);
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(Thing *t, f32 *v);
void save_actor_6c_state(Thing *t);
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

/* Action 1. Looks at the players and the enemies and runs the step. */
void evaluate_actor_6c_primary_one_policy(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x18);
    D_006FC130[t->act[1]](t);
}

/* Action 1, step 12. Lets itself down, 10 a frame, until its wait is over and it sees a target. Then plays motion 0x17
   and goes for the target, or picks an idle action when that is gone. */
void func_00694B70(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->pos[1] -= 10.0f;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            if (Thing_PickTarget(t, 250)) {
                t->act[2]++;
                select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x17, 0.0f);
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 250)) {
                choose_actor_6c_path_action(t);
            } else {
                save_actor_6c_state(t);
            }
        }
        break;
    }
}

/* Action 3, step 7. Is hit on a wall: lets go of it (motion 0x11), drops to the floor and lands (motion 0x13), then
   goes to action 4: step 1 alive, else step 0, or step 2 when its set says so (byte 0x44 is 1). */
void func_00696270(Thing *t) {
    GiantBee *bee = (GiantBee *)t;

    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 3;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x11, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x10, 18.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(D_00239E5C + bee->floorY < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = D_00239E5C + bee->floorY;
            t->unkBA3 = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
        }
        if (!(bee->floorY < t->pos[1])) {
            t->pos[1] = bee->floorY;
        }
        break;
    case 3:
        t->unkBA5 = 0;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 1);
                break;
            }
            if (D_0071A030[t->set].unk43[1] == 1) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 2);
                break;
            }
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 0);
        }
        break;
    }
}

/* Action 3, step 8. Is hit on the ceiling: lets go (motion 4), turns over, drops to the floor and lands (motion 0x13),
   then goes to action 4 as after step 7. */
void func_00696450(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 4, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->unkBA5 = 1;
            t->unkBA3 = 3;
            reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(t, ((GiantBee *)t)->normal);
            t->unkD0 = -5.0f;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x10, 18.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->pos[1] <= t->unk170) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            t->unkBA3 = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 1);
                break;
            }
            if (D_0071A030[t->set].unk43[1] == 1) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 2);
                break;
            }
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 0);
        }
        break;
    }
}

/* Action 3, step 9. Dies on the floor: plays motions 0x12, 0x13 and 0x16, then goes to action 4, step 0, or step 2 when
   its set says so (byte 0x44 is 1). */
void func_00696620(Thing *t) {
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    t->unkC94 |= 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x12, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x16, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (D_0071A030[t->set].unk43[1] == 1) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 2);
                break;
            }
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 0);
        }
        break;
    }
}

/* Action 4, step 1. Gets up with motion 0x15, then picks an idle action. */
void play_actor_6c_motion_15(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x15, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_6c_state(t);
        }
        break;
    }
}

/* Action 5. Runs the step and marks the enemy with flag 0x100. */
void dispatch_actor_6c_secondary_restore(Thing *t) {
    D_006FC1C0[t->act[1]](t);
    t->unkC94 |= 0x100;
}

/* Action 5, steps 0 and 1. Hides the enemy and takes it out of play. */
void hide_actor_6c_and_set_restore_flags(Thing *t) {
    t->visible = 0;
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC94 |= 0x8;
}

/* Action 5, step 3. Hidden until its set may start. Then it appears on the nearest wall and goes to action 1, step 10,
   with the set's wait in unkE, or to step 0 when there is no wall. */
void start_surface_alignment(Thing *t) {
    GiantBee *bee = (GiantBee *)t;
    s16 delay;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        t->unkBA3 = 1;
        if (D_0071A030[t->set].unk2E != 0) {
            t->visible = 1;
            delay = D_0071A030[t->set].unk41;
            t->unkE = delay * 60 / D_0023BF7C;
            if (find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate(t, bee->normal,
                                                                                        bee->point) != 0) {
                t->act[0] = 1;
                t->act[1] = 0xA;
                t->act[2] = 0;
                t->act[3] = 0;
                build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->unkBA3);
                func_003404F0(t->pos, bee->point, bee->normal);
            } else {
                t->act[0] = 1;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->unkBA3 = 0;
            }
            t->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}

/* Action 5, step 4. Hidden until its set may start and the set's wait is over. Then it appears on the nearest wall and
   goes to action 1, step 12, or to step 0 when there is no wall. */
void enter_surface_alignment_wait(Thing *t) {
    GiantBee *bee = (GiantBee *)t;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        t->visible = 0;
        /* fall through */
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->visible = 1;
            if (find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate(t, bee->normal,
                                                                                        bee->point) != 0) {
                t->act[0] = 1;
                t->act[1] = 0xC;
                t->act[2] = 0;
                t->act[3] = 0;
                build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->unkBA3);
                func_003404F0(t->pos, bee->point, bee->normal);
            } else {
                t->act[0] = 1;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                t->unkBA3 = 0;
            }
            t->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}

/* Starts the way to its target: action 1, step 3 from a wall, else step 2. It idles when the target holds its interest
   too little (unkBF8 under 250). */
void choose_actor_6c_path_action(Thing *t) {
    if (t->target != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250) {
            save_actor_6c_state(t);
            return;
        }
        if (t->unkBA3 == 1) {
            t->unkBA0 = 3;
        } else {
            t->unkBA0 = 2;
        }
        t->act[0] = 1;
        t->act[1] = t->unkBA0;
        t->act[2] = 0;
        t->act[3] = 0;
        initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
        t->unkC36 = 1;
    }
}

/* Picks the next action of a bee that stays near one point (unk4 is 1): attacks a target in reach, at random in one of
   two ways, unless that is a player in a state it leaves alone. Otherwise goes on with action 1, step 14, or 15 one
   time in 4. */
void select_actor_6c_variant_contact_action_after_peer_policy_gate_candidate(Thing *t) {
    DrawObjFull *target;
    s32 code;

    if (Thing_PickTarget(t, 250) == 0) {
        save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 0xE);
        return;
    }
    target = t->target;
    code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x10000, 0x18, 400.0f);
    switch (code) {
    case 4:
        if ((target->unkBA0 & 0x02000178) || target->act[0] == 5) {
            t->act[0] = 1;
            t->act[1] = 0xE;
        } else {
            t->act[0] = 2;
            if (random_number(1) & 1) {
                t->act[1] = 0;
            } else {
                t->act[1] = 1;
            }
        }
        break;
    case 1:
    case 2:
    case 3:
    default:
        if (random_number(1) & 3) {
            t->act[0] = 1;
            t->act[1] = 0xE;
        } else {
            t->act[0] = 1;
            t->act[1] = 0xF;
        }
        break;
    }
    initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
    t->unkC36 = 1;
}

/* Does nothing: what is left of it only reads t->act[2]. */
void variant_e_transition_field_reads(Thing *t) {
    if (t->target != NULL && t->act[0] == 1) {
        (void)*(volatile u8 *)&t->act[2];
    }
}

/* Starts action 3 at the step for a hit it survives, by what it holds on to and, on the floor or in the air, how hard
   the hit was (parts2[0], 0 to 2). */
void select_hit_reaction(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->unkBA3) {
    case 0:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = 2;
            break;
        }
        break;
    case 1:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 7;
            break;
        case 1:
            t->act[1] = 7;
            break;
        case 2:
            t->act[1] = 7;
            break;
        }
        break;
    case 2:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 8;
            break;
        case 1:
            t->act[1] = 8;
            break;
        case 2:
            t->act[1] = 8;
            break;
        }
        break;
    case 3:
        switch (t->parts2[0]) {
        case 0:
            t->act[1] = 3;
            break;
        case 1:
            t->act[1] = 4;
            break;
        case 2:
            t->act[1] = 5;
            break;
        }
        break;
    }
}
