/* FILE 1 ONLY | game > enemies > g mutant > motion_data_f1.c */
/* The side of the hit selects one of two seven-word motion sequences. */
#include "g_mutant_actions.h"

u16 D_006E0650[14] = {
    17, 10, 19, 10, 21, 10, 0x7FFF,
    18, 10, 20, 10, 22, 10, 0x7FFF,
};

/* Death motions and their blend times, also selected by side. */
u16 D_006E0680[4] = { 15, 7, 19, 7 };
u16 D_006E0688[4] = { 16, 7, 20, 7 };

/* Motion bank of each layer, by variation. */
u8 D_006E0690[3][5] = {
    { 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 0, 1, 1, 1, 1 },
};
