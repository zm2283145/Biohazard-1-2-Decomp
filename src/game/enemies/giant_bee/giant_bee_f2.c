/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_f2.c */
/* Giant bee (type 6).
 *
 * t->unkBA3 says what it holds on to: 0 the floor, 1 a wall, 2 the ceiling, 3 nothing (it flies). Its actions are in
 * D_0073CCE0: 1 moving (steps in D_0073CC00), 2 attacking, 3 hurt (steps in jtbl_006FC180), 4 down or dead (steps in
 * jtbl_006FC1B0), 5 hidden until its enemy set may start (steps in D_0073CC90). */

#include "common.h"
#include "thing.h"
#include "enemy.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD18];
    f32 normal[3];           /* 0xD18: the wall's normal */
    f32 point[3];            /* 0xD24: the point on the wall */
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
    u8 padD40[0xD60 - 0xD40];
    f32 floor81Y;            /* 0xD60: the height of the kind 0x81 floor below it */
} GiantBee;

extern u8 D_0023BF7C; /* frames per game frame */
extern EnemySet D_0071A030[];
extern void (*D_0073CC90[])(Thing *t); /* the steps of action 5 */

void activate_actor_animation_track_banks(Thing *t);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void choose_actor_6c_path_action(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(Thing *t);
s32 find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate(Thing *t, f32 *normal, f32 *point);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
void save_actor_6c_state(Thing *t);
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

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

/* Remembers the height of the kind 0x81 floor below a falling bee, and in unkC whether there is one. */
void func_006A8960(Thing *t) {
    u8 kind;
    Vec3 pos;

    *(s16 *)t->unkC = 0;
    pos = *(Vec3 *)t->pos;
    pos.y += 500.0f;
    ((GiantBee *)t)->floor81Y = Coll_GetFloorHeight(&pos.x, &kind, 0x81);
    if (kind == 0x81) {
        *(s16 *)t->unkC = 1;
    }
}

/* Plays sound 0xD once when the bee reaches the floor func_006A8960 found. */
void func_006A89E0(Thing *t) {
    if (*(s16 *)t->unkC != 0 && t->pos[1] <= ((GiantBee *)t)->floor81Y) {
        request_spatial_actor_sound_bank12(t, 0xD, 0);
        *(s16 *)t->unkC = 0;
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
void func_006A94F0(Thing *t) {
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
void func_006A97D0(Thing *t) {
    D_0073CC90[t->act[1]](t);
    t->unkC94 |= 0x100;
}

/* Action 5, steps 0 and 1. Hides the enemy and takes it out of play. */
void func_006A9820(Thing *t) {
    t->visible = 0;
    t->unk54A = 0x1F;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
}

/* Action 5, step 4. Hidden until its set may start and the set's wait is over. Then it appears on the nearest wall and
   goes to action 1, step 12, or to step 0 when there is no wall. */
void func_006A9AC0(Thing *t) {
    GiantBee *bee = (GiantBee *)t;
    s16 left;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        t->visible = 0;
    case 1:
        t->visible = 0;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
        }
        break;
    case 2:
        t->visible = 0;
        left = t->unkE - 1;
        t->unkE = left;
        if (left <= 0) {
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
            FIELD(t, u8, 0xC48) = 0;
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

/* Does nothing: what is left of it only reads t->act[2]. */
/* match: volatile keeps the unused load; an empty switch or if on the step compiles to nothing. */
static void variant_e_transition_field_reads(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

/* Builds its tilt from the surface it holds on to and moves it for this frame. While it changes surface (action 1, step
   7) its matrix takes its new place first. */
void func_006ABD90(Thing *t) {
    GiantBee *bee = (GiantBee *)t;

    if (t->act[0] == 1 && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, t->unkBA3);
    consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(t);
}
