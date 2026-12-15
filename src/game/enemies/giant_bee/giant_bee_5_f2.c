/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_5_f2.c */
/* Giant bee (type 6). */

#include "common.h"
#include "thing.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD40];
    f32 floorY;              /* 0xD40: the height of the floor below it */
    u8 padD44[0xD54 - 0xD44];
    f32 bobSpeed;            /* 0xD54 */
    f32 bobAccel;            /* 0xD58 */
    s16 bobTimer;            /* 0xD5C */
} GiantBee;

extern f32 D_00239E18; /* 2 pi */
extern s16 D_0023B080[4];
extern f32 D_0023B088[2];
extern Vec3 D_006FC1F8;

/* match: the original leaves a second pointer in a1 when it calls flvecRotY, so this file declares it with one more
   argument and keeps its own declarations of the maths functions instead of including vu0.h. */
void flvecRotY(f32 angle, f32 *dst, f32 *src);
f32 func_00341860(f32 x); /* square root */
s16 S16_ClampAbs(s16 v, s16 limit);

/* Returns v; only there for the order in which the caller loads it. */
static inline f32 F32Val(f32 v) {
    return v;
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
