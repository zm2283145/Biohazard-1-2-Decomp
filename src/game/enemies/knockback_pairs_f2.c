/* FILE 2 ONLY | game > enemies > knockback_pairs_f2.c */
#include "common.h"
/* Enemy_RunKnockbacks uses one definition per slot. Each gives the push
   along x and z and the number of frames over which it decays. */
#include "enemy_knock.h"

KnockDef D_00717D58[2] __attribute__((aligned(8))) = {
    { 4000, 3750, 6 },
    { -4000, -3750, 6 },
};

KnockDef D_00717E78[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_007184D8[2] __attribute__((aligned(8))) = {
    { 4000, 2000, 6 },
    { -4000, -2000, 6 },
};

KnockDef D_00718718[2] __attribute__((aligned(8))) = {
    { 2000, 1500, 6 },
    { -2000, -1500, 6 },
};

KnockDef D_0071CB80[2] = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_0071CE58[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_0071D938[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_007267B8[2] __attribute__((aligned(8))) = {
    { 3000, 1875, 6 },
    { -4000, -1875, 6 },
};

KnockDef D_0073CCA8[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_0073E0B8[2] __attribute__((aligned(8))) = {
    { 2000, 1000, 6 },
    { -2000, -1000, 6 },
};
