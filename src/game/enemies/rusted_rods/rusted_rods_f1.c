/* FILE 1 ONLY | game > enemies > rusted rods > rusted_rods_f1.c */
/* Cluster of rusted steel rods (type 56). */

#include "common.h"

/* The rods as this function sees them. */
typedef struct LandingFx {
    u8 pad0[0x38];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0xCE4 - 0x44];
    s16 timer;          /* 0xCE4 */
    u8 padCE6[2];
    u8 step;            /* 0xCE8 */
} LandingFx;

void Thing_RotateVector(void *t, f32 *v, f32 *out);
void spawn_surface81_effect_at_query_height_with_optional_scale_candidate(f32 *at, f32 *size, s32 a);

/* In step 1 counts the timer down; when it runs out, starts the effect for floor kind 0x81 120 units ahead of the rods
   and goes on to step 2. */
void func_0055F130(LandingFx *t) {
    f32 off[3];
    f32 out[3];
    f32 at[3];
    f32 size[3];

    switch (t->step) {
    case 0:
        return;
    case 1:
        if (--t->timer <= 0) {
            *(Vec3 *)at = *(Vec3 *)t->pos;
            off[0] = 0;
            off[1] = 0;
            off[2] = 120.0f;
            Thing_RotateVector(t, off, out);
            at[0] += out[0];
            at[2] += out[2];
            at[1] = -800.0f;
            size[0] = 1.0f;
            size[1] = 1.0f;
            size[2] = 1.0f;
            t->step++;
            spawn_surface81_effect_at_query_height_with_optional_scale_candidate(at, size, 6);
        }
        return;
    case 2:
        break;
    }
}
