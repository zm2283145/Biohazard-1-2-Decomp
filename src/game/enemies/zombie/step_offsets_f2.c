/* FILE 2 ONLY | game > enemies > zombie > step_offsets_f2.c */
/* Position offsets of the three grabs and the step back. */
#include "common.h"

/* The local offset used while the zombie moves toward a route point. */
f32 D_007267C8[3] = { 0.0f, 0.0f, 5.0f };

/* Initial motion when the zombie starts down. */
u8 D_007267D8[] = { 18, 18, 19, 19, 46, 22, 23, 18, 0, 19, 18, 18, 20 };

Vec3 D_00726A48 __attribute__((aligned(8))) = { 0.0f, 0.0f, -35.0f };
Vec3 D_00726A90 = { 0.0f, 0.0f, -14.0f };
Vec3 D_00726AA0 = { 0.0f, 0.0f, -35.0f };
Vec3 D_00726AD0 = { 0.0f, 0.0f, -14.0f };
Vec3 D_00726AE0 = { 0.0f, 0.0f, -14.0f };
Vec3 D_00726B08 __attribute__((aligned(8))) = { -16.0f, 0.0f, -88.0f };
Vec3 D_00726B98 __attribute__((aligned(8))) = { 0.0f, 0.0f, -4.0f };

/* Frames crossed during the motion. Alignment 2 uses the first row. */
f32 D_00726C00[2][3] = {
    { 36.0f, 50.0f, 64.0f },
    { 38.0f, 54.0f, 68.0f },
};

/* Rotate this offset by the zombie's heading before spawning the effect. */
Vec3 D_00726C78 = { 0.0f, 175.0f, 30.0f };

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
