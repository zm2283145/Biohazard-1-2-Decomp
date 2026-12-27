/* BOTH GAMES | game > enemies > g mutant > motion_data.c */
/* Each stagger motion is followed by its blend time. 0x7FFF ends the sequence. */
#include "g_mutant_actions.h"

/* Initial timer for each joint. */
s8 D_006E06D0[50] = {
    1, 13, 9, 2, 10, 8, 6, 12, 3, 7, 4, 11, 9, 5, 19, 15, 14, 18, 1, 8, 1, 13,
    /* no reader found for the rest: the same timers again, without the first two and the middle ones */
    9, 2, 10, 8, 6, 12, 3, 7, 4, 11, 9, 5, 19, 15, 14, 18, 1, 8, 1, 13, 9, 2, 10, 15, 14, 18, 1, 8,
};

/* The low two random bits select a row. The first 0xFF ends the pattern. */
u8 D_006E0710[4][6] = {
    { 2, 5, 3, 0, 0xFF, 0xFF },
    { 2, 5, 3, 0, 0xFF, 0xFF },
    { 2, 5, 3, 0, 0xFF, 0xFF },
    { 2, 5, 3, 0, 0xFF, 0xFF },
};
