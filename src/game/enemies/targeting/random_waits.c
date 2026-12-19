/* BOTH GAMES | game > enemies > targeting > random_waits.c */
/* Waits in 60ths of a second. Each column has the same chance of being picked,
   so repeated values make those waits more likely. */
#include "common.h"

/* The enemy's waitRow chooses which eight waits to draw from. */
s16 D_006F7840[8][8] = {
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 1, 2, 2, 3, 3, 3, 4, 4 },
    { 8, 8, 10, 10, 14, 14, 16, 20 },
};

/* Enemy_GetRandomLongWait and Enemy_RandomWaitFrames use the same choices for every enemy. */
s16 D_006F78C0[8] = { 60, 90, 120, 180, 240, 300, 360, 420 };
s16 D_006F78D0[8] = { 2, 2, 3, 3, 4, 4, 5, 6 };
