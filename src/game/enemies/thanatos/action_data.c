/* BOTH GAMES | game > enemies > thanatos > action_data.c */
/* The two motion lists select entries from different banks. The first
   indexes D_00707E90, the second the six-byte motions below. */
#include "enemy_motion.h"

/* Headings for navigation nodes 18 through 25. The lookup starts 18
   shorts before this array and uses the node number as the index. */
s16 D_00707C60[] = {
    0, 0, -0x8000, 0, -0x8000, -0x4000, 0, 0x4000,
};

/* The motion ID is the final short. D_00709540, D_0070956A and
   D_0070958E name that field in rows 10, 17 and 23. */
ThingMotion6 D_00709500[36] = {
    { 0, 0, 110 }, { 0, 0, 101 }, { 0, 0, 100 }, { 0, 0, 210 },
    { 0, 0, 211 }, { 0, 0, 202 }, { 0, 0, 112 }, { 0, 0, 120 },
    { 0, 0, 121 }, { 0, 0, 122 }, { 0, 0, 204 }, { 0, 0, 402 },
    { 0, 0, 400 }, { 0, 0, 401 }, { 0, 0, 404 }, { 0, 0, 403 },
    { 0, 0, 405 }, { 0, 0, 310 }, { 0, 0, 311 }, { 0, 0, 102 },
    { 0, 0, 312 }, { 0, 0, 205 }, { 0, 0, 409 }, { 0, 0, 321 },
    { 0, 0, 330 }, { 1, 0, 320 }, { 2, 0, 203 }, { 0, 0, 407 },
    { 0, 0, 408 },
};
