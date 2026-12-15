/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_7_f2.c */
/* Giant bee (type 6). */

#include "common.h"
#include "thing.h"
#include "enemy.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD18];
    f32 normal[3];           /* 0xD18: the wall's normal */
    f32 point[3];            /* 0xD24: the point on the wall */
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
    f32 floorY;              /* 0xD40: the height of the floor below it */
} GiantBee;

extern u8 D_0023BF7C; /* frames per game frame */
extern f32 D_2492F8;
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(Thing *t);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
s32 find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate(Thing *t, f32 *normal, f32 *point);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_006A8960(Thing *t);
void func_006A89E0(Thing *t);
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(Thing *t, f32 *v);
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

/* Action 3, step 7. Is hit on a wall: lets go of it (motion 0x11), drops to the floor and lands (motion 0x13), then
   goes to action 4: step 1 alive, else step 0, or step 2 when its set says so (byte 0x44 is 1). */
void func_006A8AC0(Thing *t) {
    GiantBee *bee = (GiantBee *)t;
    f32 floor;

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
            func_006A8960(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(D_2492F8 + bee->floorY < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = D_2492F8 + bee->floorY;
            t->unkBA3 = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
        }
        floor = bee->floorY;
        if (!(floor < t->pos[1])) {
            t->pos[1] = floor;
        }
        func_006A89E0(t);
        break;
    case 3:
        t->unkBA5 = 0;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 1);
            } else if (D_0071A030[t->set].unk43[1] == 1) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 2);
            } else {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 0);
            }
        }
        break;
    }
}

/* Action 3, step 8. Is hit on the ceiling: lets go (motion 4), turns over, drops to the floor and lands (motion 0x13),
   then goes to action 4 as after step 7. */
void func_006A8CB0(Thing *t) {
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
            func_006A8960(t);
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
        func_006A89E0(t);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 1);
            } else if (D_0071A030[t->set].unk43[1] == 1) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 2);
            } else {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 0);
            }
        }
        break;
    }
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
            FIELD(t, u8, 0xC48) = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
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
