/* FILE 1 ONLY | game > enemies > knockback_pairs_f1.c */
/* Enemy_RunKnockbacks uses one definition per slot. Each gives the push
   along x and z and the number of frames over which it decays. */
#include "enemy_knock.h"

KnockDef D_006D62D8[2] __attribute__((aligned(8))) = {
    { 4000, 2000, 6 },
    { -4000, -2000, 6 },
};

KnockDef D_006D64E0[2] = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_006D6FC8[2] __attribute__((aligned(8))) = {
    { 3000, 1875, 6 },
    { -4000, -1875, 6 },
};

KnockDef D_006D7F78[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_006DAD40[2] = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_006DBC98[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_006DE6A8[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_006E4C78[2] __attribute__((aligned(8))) = {
    { 3000, 1875, 6 },
    { -4000, -1875, 6 },
};

KnockDef D_006FC1D8[2] __attribute__((aligned(8))) = {
    { 6000, 3750, 6 },
    { -6000, -3750, 6 },
};

KnockDef D_006FD148[2] __attribute__((aligned(8))) = {
    { 2000, 1000, 6 },
    { -2000, -1000, 6 },
};
