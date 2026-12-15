/* FILE 1 ONLY | game > enemies > giant bee > giant_bee_6_f1.c */
/* Giant bee (type 6). */

#include "common.h"
#include "thing.h"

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
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to the surface it holds on to */
    f32 floorY;              /* 0xD28: the height of the floor below it */
    u8 padD2C[0xD3C - 0xD2C];
    f32 bobSpeed;            /* 0xD3C */
    f32 bobAccel;            /* 0xD40 */
    s16 bobTimer;            /* 0xD44 */
} GiantBee;

extern f32 D_00239E18; /* 2 pi */
extern s16 D_0023B080[4];
extern f32 D_0023B088[2];
extern Vec3 D_006FC1F8;

void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s32 rx, s32 ry, s32 rz, f32 *m);
void flmatInit(void *lpmat);
void flmatMul33_2(void *lpsrc1andres, const void *lpsrc2);
void flQuatCnv(const f32 *quat, void *lpmat);
void flvecApplyMat33(void *vertex_out, const void *vertex_in, const void *lpmat);
/* match: the original leaves a second pointer in a1 when it calls flvecRotY, so this file declares it with one more
   argument and keeps its own declarations of the maths functions instead of including vu0.h. */
void flvecRotY(f32 angle, f32 *dst, f32 *src);
void func_00340210(s32 x, s32 y, s32 z, f32 *m);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);
f32 func_00341860(f32 x); /* square root */
s16 S16_ClampAbs(s16 v, s16 limit);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* Returns v; only there for the order in which the caller loads it. */
static inline f32 F32Val(f32 v) {
    return v;
}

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

/* Flies on level, in the direction unk9A, and turns that by at most 0x3D7 toward the target unless the target is near
   or almost ahead. */
void advance_actor_6c_horizontal_heading_parameter_toward_target_candidate(Thing *t, s16 ang, Vec3 *target) {
    Vec3 off;
    f32 dx = target->x - t->pos[0];
    f32 dz = target->z - t->pos[2];
    f32 dist = func_00341860(dx * dx + dz * dz);
    f32 lim = t->unkBAC[0] * 10;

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

/* Bobs up and down: mode 0 starts it from row idx of D_0023B088 and D_0023B080, any other mode moves it one frame on.
   It never sinks through the floor below it, and turns round when its timer ends. */
void func_006998C0(Thing *t, s8 mode, s8 idx) {
    f32 vel;
    GiantBee *bee = (GiantBee *)t;

    if (mode == 0) {
        bee->bobSpeed = 0.0f;
        bee->bobAccel = D_0023B088[idx];
        bee->bobTimer = D_0023B080[idx] / 2;
        return;
    }
    /* match: F32Val makes the load of bobAccel come first; a plain sum loads bobSpeed first. */
    vel = bee->bobSpeed + F32Val(bee->bobAccel);
    bee->bobSpeed = vel;
    t->pos[1] += vel;
    if (t->unk174 != 0xFF) {
        if (t->pos[1] < bee->floorY) {
            t->pos[1] = bee->floorY;
        }
    }
    if (--bee->bobTimer <= 0) {
        bee->bobTimer = D_0023B080[idx];
        bee->bobAccel = -bee->bobAccel;
    }
}
