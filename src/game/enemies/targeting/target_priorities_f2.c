/* FILE 2 ONLY | game > enemies > targeting > target_priorities_f2.c */
/* Enemy interest decays by 2500 divided by the selected value, plus one. */
#include "common.h"

u32 D_0073C200[8] = { 2, 20, 40, 60, 66, 88, 132, 2500 };

/* Indexed by target choice and enemy set row. For choice 1, a leading 4
   switches to choice 2 and the four priorities follow that marker. */
u8 D_0073C220[3][8][5] = {
    {
        { 0, 1, 2, 3, 0xFF },
        { 3, 2, 1, 0, 0xFF },
        { 1, 3, 0, 2, 0xFF },
        { 2, 1, 3, 0, 0xFF },
        { 0, 1, 2, 3, 0xFF },
        { 3, 2, 1, 0, 0xFF },
        { 1, 3, 0, 2, 0xFF },
        { 2, 1, 3, 0, 0xFF },
    },
    {
        { 0, 1, 2, 3, 4 },
        { 3, 2, 1, 0, 4 },
        { 1, 3, 0, 2, 4 },
        { 2, 1, 3, 0, 4 },
        { 4, 0, 1, 2, 3 },
        { 4, 3, 2, 1, 0 },
        { 4, 1, 3, 0, 2 },
        { 4, 2, 1, 3, 0 },
    },
    {
        { 0, 1, 2, 3, 0xFF },
        { 3, 2, 1, 0, 0xFF },
        { 1, 3, 0, 2, 0xFF },
        { 2, 1, 3, 0, 0xFF },
        { 0, 1, 2, 3, 0xFF },
        { 3, 2, 1, 0, 0xFF },
        { 1, 3, 0, 2, 0xFF },
        { 2, 1, 3, 0, 0xFF },
    },
};
