/* FILE 2 ONLY | game > enemies > g mutant > motion_data_f2.c */
#include "common.h"
/* The side of the hit selects one of two seven-word motion sequences. */
#include "g_mutant_actions.h"

u16 D_007213B0[14] = {
    17, 10, 19, 10, 21, 10, 0x7FFF,
    18, 10, 20, 10, 22, 10, 0x7FFF,
};

/* Motion bank of each layer, by variation. */
u8 D_007213E0[3][5] = {
    { 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 0, 1, 1, 1, 1 },
};
