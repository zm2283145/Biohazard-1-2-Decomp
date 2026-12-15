/* GAME.BIN: how the 6C actor turns and follows the edges of a surface. */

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
    u8 padD30[0x16];
    s16 savedMotion;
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

static inline void start_surface_turn(Thing *t, s32 step) {
    WallView *v = (WallView *)t;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    v->savedMotion = t->unk520;
    t->act[3] = t->act[1];
    t->act[1] = 7;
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
