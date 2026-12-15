/* GAME.BIN: the 6EDEC0 actor update and the 6C and 6D actors' movement on and between surfaces. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

#ifdef VERSION_F2
#define func_006BBBD0 func_006CBA10
#define D_006FD178 D_0073E0E8
#endif

typedef struct {
    s16 v[4];
} Rot4;

extern u8 D_0023BF7C;
extern f32 D_006F4DC8[][3];
extern Vec3 D_006FD178;
extern void (*D_006FFED0[])(Thing *);
extern u8 D_006FFEE8[];

void Thing_UpdateTargetRelation(Thing *t, void *target);
void decrement_actor_c2e_timer(Thing *t);
s32 func_006BBC80(Thing *t, s32 a);
void func_006BBBD0(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 code);
void build_rotated_actor_displacement_candidate_0062CA30(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void func_00577870(Thing *t, void *defs, void *ks);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 id, s32 bank);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);

/* Save the previous pose, handle a hit, then run the current action and update the joints. */
void tick_actor_6edec0_snapshot_response_primary_dispatch_and_joint_slots_candidate(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    Thing_UpdateTargetRelation(t, t->target);
    decrement_actor_c2e_timer(t);
    if (t->unk13F && func_006BBC80(t, 0)) {
        func_006BBBD0(t);
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
    }
    t->unkC29 = t->unkBA3;
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC94 &= ~8;
    D_006FFED0[t->act[0]](t);
    t->unk54A |= 0x25;
    t->unkBA5 = 1;
    if (!t->unkC82) {
        build_rotated_actor_displacement_candidate_0062CA30(t);
    }
    enqueue_work_pointer_with_tags2_7(t);
    func_00577870(t, D_006FFEE8, t->unkD1C);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* Shared movement and surface orientation. The height limits and saved motion belong to 6D. */
typedef struct {
    u8 pad0[0xC];
    s16 turnTimer;
    u8 padE[0xA8 - 0xE];
    f32 velocity[3];
    u8 padB4[0xC0 - 0xB4];
    f32 delta[3];
    u8 padCC[4];
    f32 gravity;
    u8 padD4[4];
    f32 local[3];
    f32 world[3];
    u8 padF0[VER(0xBBC, 0xBD4) - 0xF0];
    f32 chaseDistance;
    u8 padBC0[VER(0xC40, 0xC5C) - VER(0xBC0, 0xBD8)];
    f32 dropHeight;
    u8 padC44[VER(0xD00, 0xD18) - VER(0xC44, 0xC60)];
    f32 refVec[3];
    Vec3 contact;
    f32 alignQuat[4];
    f32 upperHeight;
    f32 surfaceOfs;
    s16 savedMotion;
} SurfaceView;

extern f32 D_00239D7C;
extern f32 D_00239E14;
extern f32 D_00239E58;

void func_003405D0(f32 *out, const f32 *v, f32 scale);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void flvecNormalize(f32 *v);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void derive_actor_6d_ballistic_timer(Thing *t, f32 height, f32 speed);
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(Thing *t, f32 *v);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);

/* Play motions 4 through 6 as the actor drops, turns and lands. */
void advance_actor_6d_descriptor_four_fall_to_lower_height_candidate(Thing *t) {
    SurfaceView *v = (SurfaceView *)t;
    f32 height;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 4, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->unkBA5 = 1;
            height = t->pos[1] - (166.0f + v->surfaceOfs);
            v->dropHeight = height;
            if (height == 0.0f) {
                v->dropHeight = D_00239E14;
            }
            derive_actor_6d_ballistic_timer(t, v->dropHeight, -10.0f);
            t->unkE *= D_0023BF7C;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 5, 0.0f);
        }
        break;
    case 2:
        t->unkBA5 = 1;
        v->velocity[1] -= v->gravity;
        t->pos[1] += v->velocity[1];
        if (tick_actor_animation_tracks_candidate(t, 20.0f / t->unkE) > 0 ||
            t->pos[1] < 166.0f + v->surfaceOfs) {
            t->act[2]++;
            t->unkBA5 = 0;
            t->unkBA3 = 0;
            reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(t, v->refVec);
            t->pos[1] = v->surfaceOfs;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 6, 0.0f);
            t->unkC36 = 7;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
            } else {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 5);
            }
        }
        break;
    }
}

/* Motion 10 keeps playing during the fall. Settle on the floor when it finishes. */
void advance_actor_6d_descriptor_ten_response_with_vertical_settle_candidate(Thing *t) {
    SurfaceView *v = (SurfaceView *)t;
    f32 floor = t->unk170;

    if (!t->target) {
        return;
    }
    t->unk54A |= 8;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 10, 0.0f);
        t->parts[0x21] &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x51, 1);
        break;
    case 2:
        v->velocity[1] -= v->gravity;
        t->pos[1] += v->velocity[1];
        if (t->pos[1] < floor) {
            t->act[2] = 1;
        }
        /* fall through */
    case 1:
        floor = t->unk170;
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1][0]) > 0) {
            t->unkBA5 = 0;
            t->pos[1] = floor;
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
            t->unk12 = 300 / D_0023BF7C;
        }
        if (t->unk174 != 0xFF) {
            if (t->pos[1] < floor) {
                t->unkBA5 = 0;
            }
            if (t->act[2] == 1 && t->pos[1] > floor + 50.0f) {
                t->act[2]++;
                v->velocity[1] = 0.0f;
                v->gravity = D_0023BF7C;
            }
        }
        break;
    }
}

static inline void prepare_drop(Thing *t) {
    SurfaceView *v = (SurfaceView *)t;
    f32 height;

    t->act[2]++;
    t->unkBA5 = 1;
    height = t->pos[1] - (D_00239E58 + v->surfaceOfs);
    v->dropHeight = height;
    if (height == 0.0f) {
        v->dropHeight = D_00239E14;
    }
    t->unkBA3 = 0;
    reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(t, v->refVec);
}

/* The two drops start differently, but both run the falling motion until the timer expires. */
static inline void tick_drop(Thing *t, s32 landingMotion) {
    SurfaceView *v = (SurfaceView *)t;

    t->unkBA5 = 1;
    v->velocity[1] -= v->gravity;
    t->pos[1] += v->velocity[1];
    if (--t->unkE < 0) {
        t->act[2]++;
        t->unkBA5 = 0;
        t->pos[1] = v->surfaceOfs;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, landingMotion, 0.0f);
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

static inline void finish_drop(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        if (t->hp > 0) {
            save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 1);
        } else {
            save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 2);
        }
    }
}

/* Turn away from the surface during motion 25, then keep the current vertical speed. */
void func_0069E560(Thing *t) {
    SurfaceView *v = (SurfaceView *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 25, 0.0f);
        v->turnTimer = 20 / D_0023BF7C;
        func_003405D0(v->velocity, v->refVec, 5.0f * D_0023BF7C);
        v->velocity[1] = 0.0f;
        v->gravity = D_0023BF7C;
        break;
    case 1:
        v->velocity[1] -= v->gravity;
        func_003404F0(t->pos, t->pos, v->velocity);
        if (--v->turnTimer > 0) {
            v->refVec[1] -= D_00239D7C;
            flvecNormalize(v->refVec);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, v->refVec, 1);
        } else if (v->turnTimer == 0) {
            v->velocity[0] = v->velocity[2] = 0.0f;
            v->refVec[1] = -2.0f;
            flvecNormalize(v->refVec);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, v->refVec, 1);
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            prepare_drop(t);
            derive_actor_6d_ballistic_timer(t, v->dropHeight, v->velocity[1]);
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 26, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_drop(t, 27);
        break;
    case 3:
        finish_drop(t);
        break;
    }
}

/* Motion 22 starts the same drop with a fixed downward speed. */
void func_0069E870(Thing *t) {
    SurfaceView *v = (SurfaceView *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            prepare_drop(t);
            derive_actor_6d_ballistic_timer(t, v->dropHeight, -10.0f);
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 23, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_drop(t, 24);
        break;
    case 3:
        finish_drop(t);
        break;
    }
}

#ifdef VERSION_F1
extern u16 D_003065AA[];
extern u16 D_003065AC[];
#endif

void select_actor_6d_descriptor_one_for_modes_one_or_four_candidate(Thing *t, s8 mode);
void snap_actor_6d_to_support_trace_plus_alignment_vector_candidate_006A0CC0(Thing *t);

static inline void restore_surface_action(Thing *t) {
    t->unkC82 = 1;
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[1] = t->act[3];
    t->act[2] = 1;
    t->act[3] = 0;
#ifdef VERSION_F1
    if (D_003065AA[0] == 0x29 && D_003065AC[0] == 0x25) {
        t->unkE &= 0xF;
    }
#endif
    select_actor_6d_descriptor_one_for_modes_one_or_four_candidate(t, (s8)t->act[1]);
}

/* Resume the saved action once the actor has turned onto the new surface. */
#ifdef VERSION_F2
void func_006ADC00(Thing *t) {
#else
void advance_actor_6d_surface_transition_motion_and_restore_substate_candidate(Thing *t) {
#endif
    SurfaceView *v = (SurfaceView *)t;

    t->unkBA5 = 1;
    t->unk54A |= 0xD;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->unkC82 = 1;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 2, 0.0f);
        break;
    case 1:
        t->act[2] = 4;
        t->unkC82 = 1;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 3, 0.0f);
        break;
    case 2:
        t->act[2] = 5;
        t->unkC82 = 1;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 2, 0.0f);
        break;
    case 3:
        t->act[2] = 6;
        t->unkC82 = 1;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 2, 0.0f);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            restore_surface_action(t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, v->refVec, (s8)t->unkBA3);
            snap_actor_6d_to_support_trace_plus_alignment_vector_candidate_006A0CC0(t);
            t->unkC36 = 7;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            restore_surface_action(t);
            if (t->unkBA3 == 1) {
                t->unkBA3 = 0;
            } else {
                t->unkBA3 = 1;
            }
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, v->refVec, (s8)t->unkBA3);
            t->unkC36 = 7;
        }
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            restore_surface_action(t);
            if (t->unkBA3 == 1) {
                t->unkBA3 = 2;
            } else {
                t->unkBA3 = 1;
            }
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, v->refVec, (s8)t->unkBA3);
            t->unkC36 = 7;
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

void flmatInit(f32 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void flmatCopy(f32 *dst, const f32 *src);
void flQuatCnv(f32 *q, f32 *m);
void flmatMul33_2(f32 *a, const f32 *b);
void flmatMakeScale(f32 x, f32 y, f32 z, f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);

static inline void surface_rotation(Thing *t, f32 *m, f32 *q) {
    SurfaceView *v = (SurfaceView *)t;

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    flQuatCnv(v->alignQuat, q);
    flmatMul33_2(m, q);
}

/* The Y and Z steps load the position before the displacement. */
static inline f32 move_axis(f32 position, const f32 *delta) {
    return position + *delta;
}

static inline void apply_root_motion(Thing *t, f32 *m, f32 *scale) {
    SurfaceView *v = (SurfaceView *)t;

    if (!(t->unk54A & 8)) {
        flmatMakeScale(t->scale[0], 1.0f, t->scale[2], scale);
        flmatMul33_2(m, scale);
    }
    t->unk54A &= ~8;
    flvecApplyMat33(v->delta, t->unk4E4, m);
    v->delta[0] *= t->unkF0;
    v->delta[1] *= t->unkF0;
    v->delta[2] *= t->unkF0;
    t->pos[0] += v->delta[0];
    t->pos[1] = move_axis(t->pos[1], &v->delta[1]);
    t->pos[2] = move_axis(t->pos[2], &v->delta[2]);
}

/* Keep the current alignment during the two turns. Mode 3 only uses yaw. */
void transform_actor_6c_root_motion_by_alignment_and_apply_position_candidate(Thing *t) {
    f32 m[16];
    f32 scale[16];
    f32 q[16];
    s32 mode = t->unkBA3;

    if (!mode) {
        flmatInit(m);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    } else if (t->act[0] == 1 && (t->act[1] == 7 || t->act[1] == 6)) {
        flmatCopy(m, t->mtx);
    } else if (mode == 1) {
        surface_rotation(t, m, q);
    } else if (mode == 2) {
        surface_rotation(t, m, q);
    } else {
        flmatInit(m);
        func_00340310(0, t->rot[1], 0, m);
    }
    apply_root_motion(t, m, scale);
}

/* Use the current matrix during action 1/7. Otherwise rotate the motion into the surface frame. */
#ifdef VERSION_F2
void func_006AFCB0(Thing *t) {
#else
void apply_actor_6d_alignment_scaled_animation_root_to_position_candidate(Thing *t) {
#endif
    f32 m[16];
    f32 q[16];
    f32 scale[16];
    s32 mode = t->unkBA3;

    if (!mode) {
        flmatInit(m);
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    } else if (t->act[0] == 1 && t->act[1] == 7) {
        flmatCopy(m, t->mtx);
    } else if (mode == 1) {
        surface_rotation(t, m, q);
    } else if (mode == 2) {
        surface_rotation(t, m, q);
    }
    apply_root_motion(t, m, scale);
}

static inline void apply_surface_deltas(Thing *t, f32 *m, f32 *w) {
    SurfaceView *d = (SurfaceView *)t;

    flvecApplyMat33(w, d->local, m);
    t->pos[0] = t->pos[0] + (w[0] + d->world[0]);
    t->pos[1] = t->pos[1] + (w[1] + d->world[1]);
    t->pos[2] = t->pos[2] + (w[2] + d->world[2]);
    d->local[2] = 0.0f;
    d->local[1] = 0.0f;
    d->local[0] = 0.0f;
    d->world[2] = 0.0f;
    d->world[1] = 0.0f;
    d->world[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s32 rx, s32 ry, s32 rz, f32 *m);

/* Mode 3 uses its own rotation and ignores the surface quaternion. */
void consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    SurfaceView *d = (SurfaceView *)t;

    flmatInit(m);
    if (t->unkBA3 == 3) {
        build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(t->rot[0], t->rot[1], t->rot[2], m);
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
        if (t->unkBA3 != 0) {
            flQuatCnv(d->alignQuat, q);
            flmatMul33_2(m, q);
        }
    }
    apply_surface_deltas(t, m, w);
}

/* Apply the local and world deltas once, then update the matrix with the new position. */
void consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    SurfaceView *d = (SurfaceView *)t;

#ifdef VERSION_F2
    if (t->unk4) {
        return;
    }
#endif

    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
    if (t->unkBA3 != 0) {
        flQuatCnv(d->alignQuat, q);
        flmatMul33_2(m, q);
    }
    apply_surface_deltas(t, m, w);
}

f32 flvecCalcLength(f32 *v);
f32 flvecInnerProduct(const f32 *a, const f32 *b);
s32 func_00346C50(const f32 *from, const f32 *to);
s16 compute_actor_6d_target_heading(Thing *t, f32 *target);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

static inline void turn_onto_surface(Thing *t, const Vec3 *hit, const Vec3 *normal, const Vec3 *origin) {
    SurfaceView *v = (SurfaceView *)t;
    s32 reverse;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    v->savedMotion = t->unk520;
    t->act[3] = t->act[1];
    t->act[1] = 7;
    reverse = 0;
    if (!t->unkBA3) {
        t->act[2] = 2;
    } else {
        t->act[2] = 3;
    }
    if (t->unkBA3 == 2) {
        if (flvecInnerProduct(v->refVec, &normal->x) == 0.0f) {
            t->rot[1] = func_00346C50(&normal->x, &origin->x);
            reverse = 1;
        } else {
            t->rot[1] = func_00346C50(&origin->x, &normal->x);
        }
    } else {
        t->rot[1] = func_00346C50(&normal->x, &origin->x);
    }
    t->unk54A |= 1;
    t->pos[0] = hit->x + 131.0f * normal->x;
    t->pos[1] = hit->y + 131.0f * normal->y;
    t->pos[2] = hit->z + 131.0f * normal->z;
    consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90(t);
    if (reverse) {
        t->rot[1] += 0x8000;
    }
    t->unkC36 = 7;
    v->contact = *hit;
    *(Vec3 *)v->refVec = *normal;
}

/* Check for a surface straight ahead. Save the current action and motion before turning onto it. */
void try_actor_6d_forward_surface_alignment_transition_candidate(Thing *t) {
    SurfaceView *v = (SurfaceView *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    f32 length;
    s16 angle;

#ifdef VERSION_F2
    if (!t->unk4) {
#else
    if (!t->unkC39) {
#endif
        length = flvecCalcLength(v->delta);
        if (length > 0.0f) {
            func_003405D0(&step.x, v->delta, 130.0f / length);
            func_003404F0(&end.x, &step.x, t->pos);
            if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                    t->pos, &end.x, &hit.x, &normal.x, -1, 0, &kind)) {
                angle = compute_actor_6d_target_heading(t, &hit.x) - t->rot[1];
                if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
                    turn_onto_surface(t, &hit, &normal, &origin);
                }
            }
        }
    }
}

s16 S16_ClampAbs(s16 v, s16 limit);

/* Look ahead along the surface and turn away from a height limit or a blocking face. */
s32 steer_actor_6d_away_from_projected_alignment_surface_candidate(Thing *t) {
    SurfaceView *v = (SurfaceView *)t;
    s32 kind;
    Vec3 target;
    Vec3 hit;
    Vec3 normal;
    Vec3 from;
    Vec3 to;
    f32 length;
    f32 reach = 262.0f;
    f32 offset = 20.0f;
    s16 turn = 0;

#ifdef VERSION_F2
    if (t->unk4) {
#else
    if (t->unkC39) {
#endif
        return 0;
    }
    length = flvecCalcLength(v->delta);
    if (length <= 0.0f) {
        return 0;
    }
    func_003405D0(&target.x, v->delta, reach / length);
    func_003404F0(&target.x, &target.x, t->pos);

    from.x = t->pos[0] - v->refVec[0] * offset;
    from.y = t->pos[1];
    from.z = t->pos[2] - v->refVec[2] * offset;
    to.x = target.x - v->refVec[0] * offset;
    to.y = target.y;
    to.z = target.z - v->refVec[2] * offset;
    if (t->unkBA3 == 1 && target.y < v->surfaceOfs) {
        target = *(Vec3 *)t->pos;
        target.y -= reach;
        turn = 1;
    } else if (t->unkBA3 == 1 && !(target.y <= v->upperHeight)) {
        target = *(Vec3 *)t->pos;
        target.y += reach;
        turn = 1;
    } else if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                   t->pos, &target.x, &hit.x, &normal.x, -1, 0, &kind) && (kind & 1) && (kind & 0x100000)) {
        func_003405D0(&target.x, &normal.x, -reach);
        func_003404F0(&target.x, &target.x, t->pos);
        turn = 1;
    } else if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                   &to.x, &from.x, &hit.x, &normal.x, -1, 0, &kind) && (kind & 1) && (kind & 0x100000)) {
        func_003405D0(&target.x, &normal.x, reach);
        func_003404F0(&target.x, &target.x, t->pos);
        turn = 1;
    }
    if (turn) {
        t->rot[1] += S16_ClampAbs(compute_actor_6d_target_heading(t, &target.x) - t->rot[1], 0x800);
    }
    return (s8)turn;
}

s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
void choose_actor_6d_random_primary_one_substate_candidate(Thing *t);
void init_action_wait_timers(Thing *t);
void flvecApplyMat33_2(f32 *v, f32 *m);
u16 func_001ADEF0(s32 n);

/* Pick the next action from the target's direction and distance on the current surface. */
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t) {
    DrawObjFull *target = t->target;
    SurfaceView *v = (SurfaceView *)t;
    s32 angle;

    if (target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250 || t->unk12 > 0) {
        choose_actor_6d_random_primary_one_substate_candidate(t);
        return;
    }
    /* Surface modes 0 through 2 each have their own reach. */
    switch (t->unkBA3) {
    case 0:
        angle = 0x3FFC;
        v->chaseDistance = 600.0f;
        break;
    case 1:
        angle = 0x3FFC;
        v->chaseDistance = 250.0f;
        break;
    case 2:
        angle = 0x10000;
        v->chaseDistance = 100.0f;
        break;
    }
    switch ((s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, angle, 3, v->chaseDistance)) {
    case 1:
        t->act[0] = 1;
        t->act[1] = 4;
        break;
    case 2:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
    case 3:
        if (t->unkBA3 == 0 && t->unkBD4 < 200.0f && (t->unkBD8 >= 0x4000 || t->unkBD8 <= -0x4000) &&
            !(target->unkBA0 & VER(0x2000000, 0x8DC8)) && t->unkBE8[0] != 2) {
            t->act[0] = 2;
            t->act[1] = 3;
        } else if (t->unkBD4 < v->chaseDistance) {
            t->act[0] = 1;
            t->act[1] = 3;
        } else if (t->unkBA3 == 2 && t->unkBD4 < 200.0f && !(func_001ADEF0(1) & 3)) {
            t->act[0] = 1;
            t->act[1] = 6;
        } else {
            t->act[0] = 1;
            t->act[1] = 4;
        }
        break;
    case 4:
        if (!(target->unkBA0 & VER(0x2000000, 0x8DC8))) {
            switch (t->unkBA3) {
            case 0:
                if (t->unkBD4 < 250.0f) {
                    t->act[0] = 2;
                    t->act[1] = 0;
                } else if (t->unkBD4 < 600.0f) {
                    t->act[0] = 2;
                    t->act[1] = 1;
                } else {
                    t->act[0] = 1;
                    t->act[1] = 4;
                }
                break;
            case 1:
                if (t->unkBD4 < 250.0f) {
                    Vec3 forward = D_006FD178;

                    flvecApplyMat33_2(&forward.x, t->mtx);
                    if (forward.y <= 0.5f) {
                        t->act[0] = 2;
                        t->act[1] = 0;
                    } else {
                        t->act[0] = 1;
                        t->act[1] = 3;
                    }
                } else {
                    t->act[0] = 1;
                    t->act[1] = 4;
                }
                break;
            case 2:
                if (t->unkBD4 < 100.0f) {
                    t->act[0] = 2;
                    t->act[1] = 2;
                } else {
                    t->act[0] = 1;
                    t->act[1] = 4;
                }
                break;
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 3;
        }
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
    }
    if (t->act[0] == 1 && (t->unkBD8 > 0x2000 || t->unkBD8 < -0x2000)) {
        t->act[3] = t->act[1];
        t->act[0] = 1;
        t->act[1] = 5;
    }
    init_action_wait_timers(t);
    t->unkC36 = 7;
}

extern f32 D_00239E30;
extern f32 D_00239E18;

void func_006050D0(DrawObjFull *o);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
f32 flArcSin(f32 x);

static inline void start_surface_turn(Thing *t, s32 step) {
    SurfaceView *v = (SurfaceView *)t;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    v->savedMotion = t->unk520;
    t->act[3] = t->act[1];
    t->act[1] = 7;
    t->act[2] = step;
}

/* Follow the surface around a corner, or return to the last supported position. */
void resolve_actor_6d_projected_surface_edges_and_alignment_modes_candidate(Thing *t) {
    SurfaceView *v = (SurfaceView *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 innerEnd;
    Vec3 start;
    Vec3 innerStart;
    Vec3 step;
    Vec3 origin = {0};
    f32 matrix[16];
    f32 q[4];
    f32 length;
    f32 radius = 131.0f;
    f32 inset = 20.0f;
    s16 angle;
    u8 side;

#ifdef VERSION_F2
    if (t->unk4) {
#else
    if (t->unkC39) {
#endif
        return;
    }
    length = flvecCalcLength(v->delta);
    if (length <= 0.0f) {
        return;
    }
    end = *(Vec3 *)v->delta;
    func_003405D0(&step.x, &end.x, 130.0f / length);
    end.x += step.x + (t->pos[0] + v->refVec[0]);
    end.y += step.y + (t->pos[1] + v->refVec[1]);
    end.z += step.z + (t->pos[2] + v->refVec[2]);
    if (end.y < v->surfaceOfs && !(t->pos[1] - end.y <= 125.0f)) {
        start_surface_turn(t, 2);
        t->rot[1] = func_00346C50(&origin.x, v->refVec);
        t->pos[1] = v->surfaceOfs + radius;
        consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90(t);
        t->unkC36 = 7;
        return;
    }
    if (!(end.y <= v->upperHeight) && !(end.y - t->pos[1] <= 125.0f)) {
        start_surface_turn(t, 3);
        t->rot[1] = func_00346C50(v->refVec, &origin.x);
        t->pos[1] = v->upperHeight - radius;
        consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90(t);
        t->unkC36 = 7;
        return;
    }
    innerEnd.x = end.x - v->refVec[0] * inset;
    innerEnd.y = end.y - v->refVec[1] * inset;
    innerEnd.z = end.z - v->refVec[2] * inset;
    func_003404F0(&start.x, t->prevPos, v->refVec);
    innerStart.x = start.x - v->refVec[0] * inset;
    innerStart.y = start.y - v->refVec[1] * inset;
    innerStart.z = start.z - v->refVec[2] * inset;

    /* Trace the front edge, then across the surface and back along its inner edge. */
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            &start.x, &end.x, &hit.x, &normal.x, -1, 0, &kind)) {
        angle = compute_actor_6d_target_heading(t, &hit.x) - t->rot[1];
        if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
            start_surface_turn(t, 0);
            side = 2;
            goto align;
        }
    }
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            &end.x, &innerEnd.x, &hit.x, &normal.x, -1, 0, &kind)) {
        angle = compute_actor_6d_target_heading(t, &hit.x) - t->rot[1];
        if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
            side = 1;
            goto align;
        }
    }
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            &innerEnd.x, &innerStart.x, &hit.x, &normal.x, -1, 0, &kind)) {
        angle = compute_actor_6d_target_heading(t, &hit.x) - t->rot[1];
        if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
            start_surface_turn(t, 1);
            side = 3;
            goto align;
        }
    }
    *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
    func_006050D0((DrawObjFull *)t);
    snap_actor_6d_to_support_trace_plus_alignment_vector_candidate_006A0CC0(t);
    save_actor_6d_state_and_initialize_requested_action_candidate(t, 1, 3);
    return;

align:
    if (side == 1) {
        func_00340560(&v->contact.x, &hit.x, &step.x);
        *(Vec3 *)v->refVec = normal;
        build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, v->refVec, (s8)t->unkBA3);
        return;
    }
    if (side == 2) {
        t->rot[1] = func_00346C50(&normal.x, &origin.x);
        t->pos[0] = hit.x + normal.x * radius;
        t->pos[1] = hit.y + normal.y * radius;
        t->pos[2] = hit.z + normal.z * radius;
    } else if (side == 3) {
        t->rot[1] = func_00346C50(&origin.x, &normal.x);
        t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
        t->pos[1] = hit.y - (innerEnd.y - end.y) - normal.y * radius;
        t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
    }
    consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90(t);
    build_direction_pair_quaternion_from_normalized_sum_candidate(v->refVec, &normal.x, q);
    flQuatCnv(q, matrix);
    if (matrix[8] == 1.0f) {
        matrix[8] = D_00239E30;
    }
    angle = (s16)(0.5f + 65536.0f * flArcSin(matrix[8]) / D_00239E18);
    t->rot[1] += (s16)(angle & 0xFFFF);
    v->contact = hit;
    *(Vec3 *)v->refVec = normal;
    t->unkC36 = 7;
}
