/* FILE 1 ONLY | game > enemies > giant bee > giant_bee_3_f1.c */
/* Giant bee (type 6). */

#include "common.h"
#include "thing.h"
#include "vu0.h"

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD00];
    f32 normal[3];           /* 0xD00: the wall's normal */
    u8 padD0C[0xD18 - 0xD0C];
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to the surface it holds on to */
    f32 floorY;              /* 0xD28: the height of the floor below it */
    u8 padD2C[0xD30 - 0xD2C];
    Vec3 swoop;              /* 0xD30: its movement while it swoops */
    u8 padD3C[0xD58 - 0xD3C];
    s16 swoopTimer;          /* 0xD58 */
} GiantBee;

extern f32 D_00239E18; /* 2 pi */

void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(Thing *t);

/* Builds its tilt from the surface it holds on to and moves it for this frame. While it changes surface (action 1, step
   7) its matrix takes its new place first. */
void refresh_actor_6c_alignment_quaternion_and_commit_movement_candidate(Thing *t) {
    GiantBee *bee = (GiantBee *)t;

    if (t->act[0] == 1 && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, t->unkBA3);
    consume_actor_6c_alignment_local_world_deltas_and_commit_matrix_candidate(t);
}

/* Swoops: moves it along its heading by an offset that swings up and down every 12 frames and speeds up to 40 a frame,
   but not through the floor below it. */
void integrate_actor_6c_rotated_oscillating_local_displacement_candidate(Thing *t) {
    GiantBee *bee = (GiantBee *)t;
    Vec3 d;

    bee->swoop.y += t->unkD0;
    if (--bee->swoopTimer <= 0) {
        bee->swoopTimer = 12;
        t->unkD0 = -t->unkD0;
    }
    bee->swoop.z += t->unkD4;
    if (!(bee->swoop.z < 40.0f)) {
        bee->swoop.z = 40.0f;
    }
    d = bee->swoop;
    flvecRotY(&d.x, D_00239E18 * (f32)(s32)(u16)t->unk9A / 65536.0f);
    t->pos[0] += d.x;
    t->pos[1] += d.y;
    t->pos[2] += d.z;
    if (t->unk174 != 0xFF && t->pos[1] < bee->floorY) {
        t->pos[1] = bee->floorY;
    }
}
