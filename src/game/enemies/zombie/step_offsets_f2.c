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

/* The same initial wait choices as File 1's D_006E5650. */
s16 D_00726D80[16] = {
    60, 55, 50, 45, 70, 70, 75, 80,
    60, 90, 90, 120, 120, 150, 150, 180,
};

/* The movement step through motion frame 74. The timer indexes the
   local Z offset before the actor's yaw is applied. */
f32 D_00726D10[8] = { 2.0f, 2.4f, 2.9f, 3.1f, 2.3f, 2.7f, 3.2f, 2.6f };

/* Zombie_PatrolStart selects a group of eight motion choices, then
   uses the actor's timer at 0xC as the index within that group. */
u16 D_007268C0[64] = {
    2, 3, 4, 2, 2, 3, 4, 3,
    2, 3, 4, 2, 2, 3, 4, 3,
    2, 3, 4, 2, 2, 3, 4, 3,
    2, 3, 4, 2, 2, 3, 4, 3,
    2, 3, 4, 2, 2, 3, 4, 3,
    2, 3, 4, 2, 2, 3, 4, 3,
    2, 3, 4, 2, 2, 3, 4, 3,
    2, 3, 4, 2, 2, 3, 4, 3,
};
