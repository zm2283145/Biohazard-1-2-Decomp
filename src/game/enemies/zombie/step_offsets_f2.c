/* FILE 2 ONLY | game > enemies > zombie > step_offsets_f2.c */
/* Position offsets of the three grabs and the step back. */
#include "common.h"

/* The local offset used while the zombie moves toward a route point. */
f32 D_007267C8[3] = { 0.0f, 0.0f, 5.0f };

/* Initial motion when the zombie starts down. */
u8 D_007267D8[] = { 18, 18, 19, 19, 46, 22, 23, 18, 0, 19, 18, 18, 20 };

Vec3 D_00726A48 __attribute__((aligned(8))) = { 0.0f, 0.0f, -35.0f };
Vec3 D_00726B08 __attribute__((aligned(8))) = { -16.0f, 0.0f, -88.0f };
Vec3 D_00726B98 __attribute__((aligned(8))) = { 0.0f, 0.0f, -4.0f };

/* Frames crossed during the motion. Alignment 2 uses the first row. */
f32 D_00726C00[2][3] = {
    { 36.0f, 50.0f, 64.0f },
    { 38.0f, 54.0f, 68.0f },
};

/* The enemy set's wait index selects the door delay. */
s16 D_00726CF0[16] = {
    80, 75, 85, 70, 90, 65, 95, 60,
    60, 90, 90, 120, 120, 150, 150, 180,
};
