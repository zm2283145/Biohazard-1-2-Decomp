/* FILE 1 ONLY | game > enemies > zombie > step_offsets_f1.c */
/* The positions relative to the victim while reaching, holding and following. */
#include "common.h"

/* MAIN's D_0023AD30 points here. A negative entry suppresses the
   scripted zombie's event in that scenario. */
s8 D_006E4C90[] = {
    -1, 2, 5, -1, -1, 11, -1, -1,
    -1, -1, -1, 13, -1, 14, -1, -1,
};

/* Zombie_Init starts a downed zombie in its lying motion. */
u8 D_006E4CA0[] = {
    50, 50, 51, 51, 44, 44, 45, 45,
    52, 52, 50, 50, 50, 50, 50, 50, 50,
};

/* Otherwise a nonzero entrance step picks its initial motion here. */
u8 D_006E4CC0[] = {
     0,  0,  0, 87, 51, 50, 56, 58,
    59, 98,  0, 87, 50, 50,  0,  0,
     0,  0, 10,  0,  0,  0,  0,  0,
     0,  0, 98,  0,  0, 10,  0,  0,
     0, 54,
};

/* Grab A */
Vec3 D_006E5428 __attribute__((aligned(8))) = { 0.0f, 0.0f, -70.0f };
Vec3 D_006E5460 = { 0.0f, 0.0f, -35.0f };
Vec3 D_006E5470 = { 0.0f, 0.0f, -14.0f };
Vec3 D_006E5480 = { 0.0f, 0.0f, -14.0f };

/* Grab B */
Vec3 D_006E5490 = { 0.0f, 0.0f, -85.0f };
Vec3 D_006E54C0 = { 0.0f, 0.0f, -35.0f };
Vec3 D_006E54D0 = { 0.0f, 0.0f, -14.0f };
Vec3 D_006E54E0 = { 0.0f, 0.0f, -14.0f };

/* Grab C and the step back before dying. */
Vec3 D_006E5508 __attribute__((aligned(8))) = { -16.0f, 0.0f, -88.0f };
Vec3 D_006E5598 __attribute__((aligned(8))) = { 0.0f, 0.0f, -4.0f };

/* The enemy set's wait index selects the initial delay and the door delay. */
s16 D_006E5650[16] = {
    60, 55, 50, 45, 70, 70, 75, 80,
    60, 90, 90, 120, 120, 150, 150, 180,
};

s16 D_006E56E0[16] = {
    80, 75, 85, 70, 90, 65, 95, 60,
    60, 90, 90, 120, 120, 150, 150, 180,
};

/* Zombie_PatrolStart selects a group of eight motion choices, then
   uses the actor's timer at 0xC as the index within that group. */
u16 D_006E5280[64] = {
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
    5, 8, 102, 5, 5, 8, 102, 8,
};
