/* FILE 2 ONLY | game > enemies > caterpillar > action_data_f2.c */
#include "common.h"
/* The slot's argument selects the push along X and Z and its duration. */
#include "enemy_knock.h"

KnockDef D_0073C680[34] = {
    /* 0 to 11 */
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 2000, 2000, 5 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    /* 12 to 19 */
    { -2000, -937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { -2000, -937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    /* 20 to 33 */
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 }, { 1500, 937, 6 },
    { 1500, 937, 6 }, { 1500, 937, 6 },
};

/* Room entry copies the pair into params[0] and params[1].
   The first byte is also the next node. Rooms 28 and above use 0xFF for both. */
u8 D_0073C750[28][2] = {
    /* Rooms 0 to 7 */
    { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF },
    { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF },
    /* Rooms 8 to 15 */
    { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF },
    { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF },
    /* Rooms 16 to 23 */
    { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 2, 9 },
    { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0xFF, 0xFF }, { 0, 8 },
    /* Rooms 24 to 27 */
    { 15, 10 }, { 0, 10 }, { 8, 3 }, { 3, 8 },
};

/* Each entry selects a motion in D_0073C520 until the sentinel. */
u16 D_0073C910[] = { 7, 8, 9, 27, 23, 24, 25, 26, 15, 0xFFFF };

/* Caterpillar_SetMotion selects five layer banks at a time. */
u8 D_0073C928[] = {
    0, 0, 0, 0, 0,
    1, 0, 0, 0, 0,
    0, 1, 1, 1, 1,
};

/* Local Z offsets rotated by Thing_RotateVector when checking the floor. */
f32 D_0073C938 = 100.0f;
f32 D_0073C93C = 100.0f;
f32 D_0073C940 = 100.0f;
