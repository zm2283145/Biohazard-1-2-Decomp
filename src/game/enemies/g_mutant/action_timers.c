/* BOTH GAMES | game > enemies > g mutant > action_timers.c */
/* G-mutant's pattern choice and glide routines select a frame count from the first
   eight entries with random_number(1) & 7. Both releases repeat that set seven
   times and finish with a row of 0x7FFF. */
#include "common.h"

u16 D_0070BF30[64] = {
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    600, 540, 480, 420, 360, 300, 240, 180,
    0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
};
