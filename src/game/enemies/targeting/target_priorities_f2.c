/* FILE 2 ONLY | game > enemies > targeting > target_priorities_f2.c */
/* Enemy interest decays by 2500 divided by the selected value, plus one. */
#include "common.h"

u32 D_006FB4C0[8] = { 2, 20, 40, 60, 66, 88, 132, 2500 };
