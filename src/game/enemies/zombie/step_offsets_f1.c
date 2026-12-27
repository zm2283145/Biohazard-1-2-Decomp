/* FILE 1 ONLY | game > enemies > zombie > step_offsets_f1.c */
/* The positions relative to the victim while reaching, holding and following. */
#include "common.h"

/* Grab A */
Vec3 D_006E5428 __attribute__((aligned(8))) = { 0.0f, 0.0f, -70.0f };

/* Grab C and the step back before dying. */
Vec3 D_006E5508 __attribute__((aligned(8))) = { -16.0f, 0.0f, -88.0f };
Vec3 D_006E5598 __attribute__((aligned(8))) = { 0.0f, 0.0f, -4.0f };

/* The enemy set's wait index selects the initial delay and the door delay. */
s16 D_006E5650[16] = {
    60, 55, 50, 45, 70, 70, 75, 80,
    60, 90, 90, 120, 120, 150, 150, 180,
};
