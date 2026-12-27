/* BOTH GAMES | game > enemies > g mutant > motion_data.c */
/* Each stagger motion is followed by its blend time. 0x7FFF ends the sequence. */
#include "g_mutant_actions.h"

u16 D_006E0670[7] = { 23, 10, 24, 10, 25, 10, 0x7FFF };

/* GMutant_SwellJoint runs once for each of 22 joints. The first byte selects a
   group of entries in D_006DF170. The second indexes the model's joint matrices. */
typedef struct {
    u8 group;
    u8 joint;
} GMutantJoint;

GMutantJoint D_006E06A0[22] = {
    { 0, 56 }, { 0, 57 }, { 0, 58 }, { 0, 59 }, { 0, 60 }, { 0, 61 }, { 0, 62 },
    { 0, 63 }, { 0, 64 }, { 0, 65 }, { 0, 66 }, { 0, 67 }, { 0, 68 }, { 0, 69 },
    { 3, 79 }, { 3, 80 }, { 3, 81 }, { 3, 82 },
    { 6, 15 }, { 6, 16 }, { 6, 17 }, { 6, 18 },
};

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

/* The separate patterns for following the player. */
u8 D_006E0730[4][6] = {
    { 0, 2, 0, 2, 1, 0xFF },
    { 0, 2, 0, 2, 1, 0xFF },
    { 0, 2, 0, 2, 1, 0xFF },
    { 0, 2, 0, 2, 1, 0xFF },
};
