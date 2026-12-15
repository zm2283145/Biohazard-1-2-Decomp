/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_2_f2.c */
/* Giant bee (type 6). */

#include "common.h"
#include "thing.h"
#include "vu0.h"

/* A vector that is copied as a whole, float by float. */
typedef struct {
    f32 v[3];
} V3F;

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD8];
    f32 move[3];             /* 0xD8: how far to move it this frame, as it is turned */
    f32 push[3];             /* 0xE4: the same, in the room's directions */
    u8 padF0[0xD18 - 0xF0];
    f32 normal[3];           /* 0xD18: the wall's normal */
    u8 padD24[0xD30 - 0xD24];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
    u8 padD40[0xD5E - 0xD40];
    u16 oldMotion;           /* 0xD5E: the motion it goes back to */
} GiantBee;

extern u8 D_0023BF7C; /* frames per game frame */
extern void (*D_0073CC00[])(Thing *t); /* the steps of action 1 */

void activate_actor_animation_track_banks(Thing *t);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s32 rx, s32 ry, s32 rz, f32 *m);
u16 random_number(s32 n);
void func_00340210(s32 x, s32 y, s32 z, f32 *m);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);
s16 func_00603480(void);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void variant_e_transition_field_reads(Thing *t);

/* Action 1. Looks at the players and the enemies and runs the step. */
void func_006A6050(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x18);
    D_0073CC00[t->act[1]](t);
}

/* Action 1, step 7. Changes to another surface: act[2] 0 to 3 start the motion, 4 to 6 wait for it to end and go back
   to the step in act[3] and the motion it had. After 5 it holds on to the floor when it was on a wall, else to a wall;
   after 6 to the ceiling when it was on a wall, else to a wall. */
void play_actor_6c_surface_transition_then_restore_saved_secondary_and_motion_candidate(Thing *t) {
    GiantBee *bee = (GiantBee *)t;

    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->unkC82 = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 9, 0.0f);
        break;
    case 1:
        t->act[2] = 4;
        t->unkC82 = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xA, 0.0f);
        break;
    case 2:
        t->act[2] = 5;
        t->unkC82 = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 9, 0.0f);
        break;
    case 3:
        t->act[2] = 6;
        t->unkC82 = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 9, 0.0f);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, bee->oldMotion, 0.0f);
            activate_actor_animation_track_banks(t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->unkBA3);
            t->unkC36 = 7;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->unkBA3 == 1) {
                t->unkBA3 = 0;
            } else {
                t->unkBA3 = 1;
            }
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, bee->oldMotion, 0.0f);
            activate_actor_animation_track_banks(t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->unkBA3);
            t->unkC36 = 7;
        }
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->unkBA3 == 1) {
                t->unkBA3 = 2;
            } else {
                t->unkBA3 = 1;
            }
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, bee->oldMotion, 0.0f);
            activate_actor_animation_track_banks(t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->unkBA3);
            t->unkC36 = 7;
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

/* Sets the wait (unkE) and the heading to keep (unkC) that a step of action 1 starts with. */
#ifdef NON_MATCHING /* 148 instructions, not 174: the step is compared in another order, and 15 and 16 share a block */
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
            t->unkE = (random_number(1) % 600 + 300) / D_0023BF7C;
            break;
        case 4:
            if (t->unkBE8[0] == 1 && (t->unkBE8[1] == 0xB || t->unkBE8[1] == 4 || t->unkBE8[1] == 0xF)) {
                *(s16 *)t->unkC = t->unk9A;
            } else {
                *(s16 *)t->unkC = t->rot[1];
            }
            t->unkE = 30;
            break;
        case 8:
            *(s16 *)t->unkC = random_number(1) & 1;
            t->unkE = (random_number(1) & 1) * 30 + 30;
            break;
        case 14:
            if (t->unkBE8[0] == 1 && t->unkBE8[1] == 0xF) {
                *(s16 *)t->unkC = t->unk9A;
            } else {
                *(s16 *)t->unkC = t->rot[1];
            }
            t->unkE = ((random_number(1) % 6 + 3) * 30) / D_0023BF7C;
            break;
        case 11:
            if (t->unkBE8[0] == 1 && t->unkBE8[1] == 4) {
                *(s16 *)t->unkC = t->unk9A;
            } else {
                *(s16 *)t->unkC = t->rot[1];
            }
            break;
        case 15:
        case 16:
            *(s16 *)t->unkC = t->unk9A;
            t->unkE = (random_number(1) % 3 + 1) * 10;
            break;
        }
    }
    variant_e_transition_field_reads(t);
}
#endif

/* Turns its matrix as the enemy is turned (with the wall or ceiling it holds on to, when it does), moves it by its own
   and the outside movement stored for this frame, and clears both. */
void consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    GiantBee *bee = (GiantBee *)t;

    flmatInit(m);
    if (t->unkBA3 == 3) {
        build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(t->rot[0], t->rot[1], t->rot[2], m);
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
        if (t->unkBA3 != 0) {
            flQuatCnv(bee->tilt, q);
            flmatMul33_2(m, q);
        }
    }
    flvecApplyMat33(w, bee->move, m);
    t->pos[0] = t->pos[0] + (w[0] + bee->push[0]);
    t->pos[1] = t->pos[1] + (w[1] + bee->push[1]);
    t->pos[2] = t->pos[2] + (w[2] + bee->push[2]);
    bee->move[2] = 0.0f;
    bee->move[1] = 0.0f;
    bee->move[0] = 0.0f;
    bee->push[2] = 0.0f;
    bee->push[1] = 0.0f;
    bee->push[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Looks for a wall within len of the enemy, at an angle to its heading. Returns 1 and its normal and the point hit when
   there is one. */
s32 trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate(Thing *t, Vec3 *normalOut,
                                                                               Vec3 *pointOut, s16 yawOffset, f32 len) {
    f32 m[16];
    s32 kind;
    V3F hit;
    V3F dir;
    Vec3 end;
    s16 pitch = t->rot[0];
    s16 yaw = t->rot[1] + yawOffset;

    dir.v[2] = len;
    dir.v[1] = 0.0f;
    dir.v[0] = 0.0f;
    flmatInit(m);
    func_00340210(pitch, yaw, 0, m);
    flvecApplyMat33(&end.x, dir.v, m);
    func_003404F0(&end.x, &end.x, t->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            t->pos, &end.x, hit.v, dir.v, 0x20FFFF, 0, &kind) != 0) {
        if ((kind & 0xFF) != 2 && (kind & 0x100000)) {
            *(V3F *)normalOut = dir;
            *(V3F *)pointOut = hit;
            return 1;
        }
    }
    return 0;
}
