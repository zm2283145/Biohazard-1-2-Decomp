/* BOTH GAMES | game > enemies > zombie > chase_and_grab_data.c */
/* Chase motion numbers. Each row has eight choices, with the numbers changing between games. */
#include "zombie_home.h"

s8 D_006E5230[8 * 8] = {
#ifdef VERSION_F2
    3, 3, 3, 4, 3, 3, 3, 5,
    4, 4, 4, 3, 4, 4, 4, 5,
    5, 5, 5, 3, 5, 5, 5, 4,
    3, 4, 3, 5, 3, 4, 3, 5,
    2, 3, 4, 5, 2, 3, 4, 5,
    2, 3, 4, 5, 2, 3, 4, 5,
    2, 2, 2, 2, 2, 2, 2, 2,
    4, 4, 4, 4, 4, 4, 4, 4,
#else
    8, 8, 8, 102, 8, 8, 8, 103,
    102, 102, 102, 8, 102, 102, 102, 103,
    103, 103, 103, 8, 103, 103, 103, 102,
    8, 102, 8, 103, 8, 102, 8, 103,
    5, 8, 102, 103, 5, 8, 102, 103,
    5, 8, 102, 103, 5, 8, 102, 103,
    5, 5, 5, 5, 5, 5, 5, 5,
    102, 102, 102, 102, 102, 102, 102, 102,
#endif
};

/* Heading offsets when the zombie has a clear path to its target. */
s16 D_006E5330[8] = { 0, 0, 0, 0, 0x1000, 0x1000, -0x1000, -0x1000 };

/* Zombie_ReturnHomeStart takes the first three fields as its goal.
   The last field is the radius used for the distance check in the horizontal plane. */
ZombieHomeCircle D_006E5380[8] = {
    { 14523, 300, 3434, 300 },
    { 14350, 300, 3639, 200 },
    { 13581, 300, 3420, 200 },
    { 14048, 300, 3412, 200 },
    { 13803, 300, 3506, 300 },
    { 13601, 300, 3736, 200 },
    { 13769, 300, 3906, 300 },
    { 14602, 300, 3761, 300 },
};

/* Local offsets rotated by the zombie's heading for a grab at its starting point. */
Vec3 D_006E5548 = { 0.0f, 0.0f, 30.0f };
Vec3 D_006E5568 = { 0.0f, 0.0f, 42.0f };

/* Zombie_SetSideSpeedFromFacing rotates this vector to get the sideways movement. */
Vec3 D_006E56B8 = { 0.0f, 0.0f, 40.0f };
