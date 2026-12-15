/* GAME.BIN: how the 6C actor pursues its target and follows the edges of a surface. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

#ifdef VERSION_F2
#define D_00239CD0 D_2492C0
#endif

extern f32 D_00239CD0;

typedef struct {
    u8 pad0[0xC0];
    f32 delta[3];
    u8 padCC[VER(0xD00, 0xD18) - 0xCC];
    f32 refVec[3];
    Vec3 contact;
    f32 alignQuat[4];
    f32 lowerHeight;
    f32 upperHeight;
    u8 padD30[0xC];
    f32 velocity;
    f32 acceleration;
    s16 bounceTimer;
    s16 savedMotion;
    u8 padD48[0x10];
    s16 wobbleTimer;
} WallView;

s16 S16_ClampAbs(s16 v, s16 limit);
s16 calculate_actor_6c_target_heading(Thing *t, f32 *target);
f32 flvecCalcLength(f32 *v);
void func_003405D0(f32 *out, const f32 *v, f32 scale);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* Scale the lookahead by the actor's size and limit each turn to its current turn rate. */
void steer_actor_6c_from_vertical_bounds_or_normal_flagged_surface_candidate(Thing *t) {
    WallView *v = (WallView *)t;
    s32 kind;
    Vec3 target;
    Vec3 hit;
    Vec3 normal;
    Vec3 from;
    Vec3 to;
    f32 length;
    f32 reach;
    f32 offset = 20.0f;
    s16 turn = 0;

    length = flvecCalcLength(v->delta);
    if (length <= 0.0f) {
        return;
    }
    reach = 2.0f * (74.0f * t->scale[2]);
    func_003405D0(&target.x, v->delta, reach / length);
    func_003404F0(&target.x, &target.x, t->pos);

    from.x = t->pos[0] - v->refVec[0] * offset;
    from.y = t->pos[1];
    from.z = t->pos[2] - v->refVec[2] * offset;
    to.x = target.x - v->refVec[0] * offset;
    to.y = target.y;
    to.z = target.z - v->refVec[2] * offset;
    if (D_00239CD0 + target.y < v->lowerHeight) {
        target = *(Vec3 *)t->pos;
        target.y -= reach;
        turn = 1;
    } else if (!(target.y <= v->upperHeight)) {
        target = *(Vec3 *)t->pos;
        target.y += reach;
        turn = 1;
    } else if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                   t->pos, &target.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) && (u8)kind != 2 &&
               (kind & 0x100000)) {
        func_003405D0(&target.x, &normal.x, -reach);
        func_003404F0(&target.x, &target.x, t->pos);
        turn = 1;
    } else if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                   &to.x, &from.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) && (u8)kind != 2 &&
               (kind & 0x100000)) {
        func_003405D0(&target.x, &normal.x, reach);
        func_003404F0(&target.x, &target.x, t->pos);
        turn = 1;
    }
    if (turn) {
        t->rot[1] += S16_ClampAbs(calculate_actor_6c_target_heading(t, &target.x) - t->rot[1], t->unkBDC);
    }
}

void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(Thing *t);
void flQuatCnv(f32 *q, f32 *m);
s32 func_00346C50(const f32 *from, const f32 *to);

extern f32 D_00239E30;
extern f32 D_00239E18;

void func_006050D0(DrawObjFull *o);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
f32 flArcSin(f32 x);

static inline void save_surface_turn(Thing *t) {
    WallView *v = (WallView *)t;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    v->savedMotion = t->unk520;
    t->act[3] = t->act[1];
    t->act[1] = 7;
}

static inline void start_surface_turn(Thing *t, s32 step) {
    save_surface_turn(t);
    t->act[2] = step;
}

/* Follow the surface around a corner, or return to the last supported position. */
void resolve_actor_6c_aligned_surface_edges_or_restore_previous_position_candidate(Thing *t) {
    WallView *v = (WallView *)t;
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
    f32 radius = 74.0f;
    f32 inset = 20.0f;
    s16 angle;
    u8 side;

    length = flvecCalcLength(v->delta);
    if (length <= 0.0f) {
        return;
    }
    end = *(Vec3 *)v->delta;
    func_003405D0(&step.x, &end.x, 73.0f / length);
    end.x += step.x + (t->pos[0] + v->refVec[0]);
    end.y += step.y + (t->pos[1] + v->refVec[1]);
    end.z += step.z + (t->pos[2] + v->refVec[2]);
    if (end.y < v->lowerHeight) {
        start_surface_turn(t, 2);
        t->rot[1] = func_00346C50(&origin.x, v->refVec);
        t->pos[1] = v->lowerHeight + radius;
        consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(t);
        t->unkC36 = 7;
        return;
    }
    if (!(end.y <= v->upperHeight)) {
        start_surface_turn(t, 3);
        t->rot[1] = func_00346C50(v->refVec, &origin.x);
        t->pos[1] = v->upperHeight - radius;
        consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(t);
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
            &start.x, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind)) {
        if ((u8)kind != 2 && (kind & 0x100000)) {
            start_surface_turn(t, 0);
            side = 2;
            goto align;
        }
    }
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            &end.x, &innerEnd.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind)) {
        if ((u8)kind != 2 && (kind & 0x100000)) {
            side = 1;
            goto align;
        }
    }
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            &innerEnd.x, &innerStart.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind)) {
        if ((u8)kind != 2 && (kind & 0x100000)) {
            start_surface_turn(t, 1);
            side = 3;
            goto align;
        }
    }
    *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
    func_006050D0((DrawObjFull *)t);
    save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 0);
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
    consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(t);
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

f32 flvecInnerProduct(const f32 *a, const f32 *b);

static inline void turn_onto_wall(Thing *t, const Vec3 *hit, const Vec3 *normal, const Vec3 *origin) {
    WallView *v = (WallView *)t;
    s32 reverse;
    f32 radius = 74.0f;

    save_surface_turn(t);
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
    t->pos[0] = hit->x + normal->x * radius;
    t->pos[1] = hit->y + normal->y * radius;
    t->pos[2] = hit->z + normal->z * radius;
    consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(t);
    if (reverse) {
        t->rot[1] += 0x8000;
    }
    t->unkC36 = 7;
    v->contact = *hit;
    *(Vec3 *)v->refVec = *normal;
}

/* Probe one unit inside the actor's radius before committing to the turn. */
void enter_actor_6c_primary_seven_on_forward_surface_contact_candidate(Thing *t) {
    WallView *v = (WallView *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    f32 length;

    length = flvecCalcLength(v->delta);
    if (length <= 0.0f) {
        return;
    }
    func_003405D0(&step.x, v->delta, 73.0f / length);
    func_003404F0(&end.x, &step.x, t->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            t->pos, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) && (u8)kind != 2 && (kind & 0x100000)) {
        turn_onto_wall(t, &hit, &normal, &origin);
    }
}

typedef struct {
    Vec3 offsets[4];
} WallProbes;

extern WallProbes D_006FC250;
f32 flvecCalcDistance(const f32 *a, const f32 *b);

/* Trace along both horizontal axes. Return the turn to the nearest wall and its contact if requested. */
s32 find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate(Thing *t, Vec3 *normal, Vec3 *point) {
    s32 kind;
    Vec3 face;
    Vec3 nearest;
    WallProbes probes = D_006FC250;
    Vec3 origin = {0}; /* Both games clear this vector before the loop and never read it. */
    Vec3 hits[4];
    f32 shortest = 10000;
    f32 distance;
    s8 i;
    s8 closest = -1;
    s32 turn = 0;

    for (i = 0; i < 4; i++) {
        Vec3 *hit;

        func_003404F0(&probes.offsets[i].x, &probes.offsets[i].x, t->pos);
        hit = &hits[i];
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                t->pos, &probes.offsets[i].x, &hit->x, &face.x, 0x20FFFF, 0, &kind) &&
            (u8)kind != 2 && (kind & 0x100000)) {
            distance = flvecCalcDistance(t->pos, &hit->x);
            if (distance < shortest) {
                closest = i;
                shortest = distance;
                nearest = face;
            }
        }
    }
    if (closest >= 0) {
        Vec3 *hit = &hits[closest];

        turn = (s16)((s16)func_00346C50(t->pos, &hit->x) - t->rot[1]);
        if (normal) {
            *normal = nearest;
        }
        if (point) {
            *point = *hit;
        }
    }
    return turn;
}

extern f32 D_00239E60;
extern f32 D_00239E64;

void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate(
    Thing *t, Vec3 *normal, Vec3 *point, s16 pitch, f32 length);

static inline void descend_to_floor(Thing *t, WallView *v) {
    if ((t->pos[1] -= 5.0f) <= v->lowerHeight) {
        t->pos[1] = v->lowerHeight;
    }
}

/* Move forward while descending. Start the landing motion near the floor or turn onto a wall. */
void descend_actor_6c_with_forward_root_motion_until_ground_or_surface_candidate(Thing *t) {
    WallView *v = (WallView *)t;
    Vec3 origin = {0};

    t->unkBA3 = 3;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkCC = 0.0f;
        t->unkD0 = -5.0f;
        t->unkD4 = 5.0f;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 48.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->unk4E4[2] = t->unkD4;
        descend_to_floor(t, v);
        if (t->pos[1] <= D_00239E64 + v->lowerHeight) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 4, 0.0f);
            activate_actor_animation_track_banks(t);
        } else if (trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate(
                       t, (Vec3 *)v->refVec, &v->contact, 0, D_00239E60)) {
            t->rot[1] = func_00346C50(v->refVec, &origin.x);
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 6);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->unkBA3 = 0;
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 0);
        }
        if (t->layers[0].unk0 < 18.0f) {
            t->unk4E4[2] = t->unkD4;
        }
        descend_to_floor(t, v);
        break;
    }
}

extern f32 D_0023B088[2];
extern s16 D_0023B080[4];
extern Vec3 D_006FC1F8;
f32 func_00341860(f32 x);
void flvecRotY(f32 angle, f32 *dst, f32 *src);

/* Turn toward a distant target if the angle is large enough, then advance along the new heading. */
void advance_actor_6c_horizontal_heading_parameter_toward_target_candidate(Thing *t, s16 ang, Vec3 *target) {
    Vec3 off;
    f32 dx = target->x - t->pos[0];
    f32 dz = target->z - t->pos[2];
    f32 dist = func_00341860(dx * dx + dz * dz);
    f32 lim = (f32)(t->unkBAC[0] * 10);

    if (lim < 50.0f) {
        lim = 50.0f;
    }
    if (!(dist < lim) && (ang >= 0x38F || ang < -0x38E)) {
        t->unk9A += S16_ClampAbs(ang, 0x3D7);
    }
    off = D_006FC1F8;
    flvecRotY(D_00239E18 * (f32)(s32)(u16)t->unk9A / 65536.0f, &off.x, &D_006FC1F8.x);
    t->pos[0] += off.x;
    t->pos[2] += off.z;
}

/* As in File 1, load acceleration first while keeping velocity on the left of the addition. */
static inline f32 F32Val(f32 v) {
    return v;
}

/* Reverse acceleration when the timer expires. Start with half a period. */
void func_006998C0(Thing *t, s8 mode, s8 idx) {
    f32 vel;
    WallView *b = (WallView *)t;

    if (mode == 0) {
        b->velocity = 0.0f;
        b->acceleration = D_0023B088[idx];
        b->bounceTimer = D_0023B080[idx] / 2;
        return;
    }
    vel = b->velocity + F32Val(b->acceleration);
    b->velocity = vel;
    t->pos[1] += vel;
    if (t->unk174 != 0xFF) {
        if (t->pos[1] < b->lowerHeight) {
            t->pos[1] = b->lowerHeight;
        }
    }
    if (--b->bounceTimer <= 0) {
        b->bounceTimer = D_0023B080[idx];
        b->acceleration = -b->acceleration;
    }
}

void add_actor_6c_yaw_delta_clamped_ccd_outside_deadband_candidate(Thing *t, s16 angle);
s32 Thing_PickTarget(Thing *t, s32 range);
void save_actor_6c_state_and_dispatch_variant_contact_action_candidate(Thing *t);

static inline void adjust_pursuit_height(Thing *t, Thing *target) {
    WallView *v = (WallView *)t;

    if (t->unkBA7) {
        if (!(v->upperHeight - 100.0f <= t->pos[1])) {
            t->pos[1] += 10.0f;
        } else if (v->upperHeight - 20.0f < t->pos[1]) {
            t->pos[1] -= 10.0f;
        }
    } else if (t->unk174 != 0xFF) {
        f32 height = target == NULL ? v->lowerHeight : target->pos[1];

        if (!(150.0f + v->lowerHeight <= t->pos[1]) || !(200.0f + height < t->pos[1])) {
            t->pos[1] += 5.0f;
        } else if (250.0f + v->lowerHeight <= t->pos[1]) {
            t->pos[1] -= 5.0f;
        }
    } else if (target) {
        if (!(200.0f + target->pos[1] < t->pos[1])) {
            t->pos[1] += 5.0f;
        } else if (300.0f + target->pos[1] <= t->pos[1]) {
            t->pos[1] -= 5.0f;
        }
    }
}

/* Steer toward the target while bobbing between the floor and the ceiling. */
void pursue_actor_6c_related_target_with_alignment_oscillation_and_height_policy_candidate(Thing *t) {
    Thing *target = t->target;
    s16 turn;

    t->unkBA5 = 1;
    t->unkBA3 = 3;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unk9A = FIELD(t, s16, 0xC);
        func_006998C0(t, 0, (s8)t->unk4);
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 48.0f);
        activate_actor_animation_track_banks(t);
        if (t->unkBE8[0] != 1 || t->unkBE8[1] != 4) {
            FIELD(t, s16, 0x9C) = 0;
            ((WallView *)t)->wobbleTimer = 0;
        }
        /* fall through */
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        add_actor_6c_yaw_delta_clamped_ccd_outside_deadband_candidate(t, t->unkBD8);
        turn = (s16)func_00346C50(t->pos, target->pos) - t->unk9A;
        advance_actor_6c_horizontal_heading_parameter_toward_target_candidate(t, turn, (Vec3 *)target->pos);
        func_006998C0(t, 1, (s8)t->unk4);
        adjust_pursuit_height(t, target);
        if (!Thing_PickTarget(t, 250)) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 0x10);
        } else if (--t->unkE <= 0) {
            save_actor_6c_state_and_dispatch_variant_contact_action_candidate(t);
        }
        break;
    }
}
