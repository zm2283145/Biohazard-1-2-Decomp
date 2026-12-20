/* FILE 2 ONLY | game > enemies > caterpillar > action_data_f2.c */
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
