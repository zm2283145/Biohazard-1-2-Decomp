/* FILE 2 ONLY | game > enemies > knockback_pairs_f2.c */
#include "common.h"
/* Enemy_RunKnockbacks uses one definition per slot. Each gives the push
   along x and z and the number of frames over which it decays. */
#include "enemy_knock.h"

KnockDef D_0071CE58[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_0073CCA8[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};
