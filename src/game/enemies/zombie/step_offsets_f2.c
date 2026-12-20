/* FILE 2 ONLY | game > enemies > zombie > step_offsets_f2.c */
/* Position offsets of the three grabs and the step back. */
#include "common.h"

Vec3 D_00726A48 __attribute__((aligned(8))) = { 0.0f, 0.0f, -35.0f };
Vec3 D_00726A90 = { 0.0f, 0.0f, -14.0f };
Vec3 D_00726AA0 = { 0.0f, 0.0f, -35.0f };
Vec3 D_00726AD0 = { 0.0f, 0.0f, -14.0f };
Vec3 D_00726AE0 = { 0.0f, 0.0f, -14.0f };
Vec3 D_00726B08 __attribute__((aligned(8))) = { -16.0f, 0.0f, -88.0f };
Vec3 D_00726B98 __attribute__((aligned(8))) = { 0.0f, 0.0f, -4.0f };

/* The enemy set's wait index selects the door delay. */
s16 D_00726CF0[16] = {
    80, 75, 85, 70, 90, 65, 95, 60,
    60, 90, 90, 120, 120, 150, 150, 180,
};
