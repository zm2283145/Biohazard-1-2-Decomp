/* BOTH GAMES | game > enemies > queen leech > action_data.c */
/* Where the death effects land and how the queen leech picks its next move. */
#include "enemy_ai.h"

EffectOffset D_006FB8E0[8] = {
    { 30, -170}, {-25, -150}, { 40, -130}, {-28, -160},
    {-42, -180}, { 37, -175}, {-30, -190}, { 28, -245},
};

/* QueenLeech_ChooseStep selects a pair of rows by motion, then uses the
   second row of that pair when a player is within reach. */
u8 D_006FB900[4][8] = {
    {0, 0, 0, 0, 4, 4, 4, 4},
    {3, 3, 3, 3, 3, 3, 3, 3},
    {4, 4, 4, 4, 4, 4, 4, 4},
    {4, 4, 4, 4, 4, 4, 4, 0},
};

/* QueenLeech_PickRandomAction uses the first two bytes as action and step.
   Repeated entries give the three attack steps their relative chances. */
u8 D_006FB920[16][4] = {
    {2, 0}, {2, 0}, {2, 0}, {2, 0},
    {2, 0}, {2, 0}, {2, 0}, {2, 1},
    {2, 1}, {2, 1}, {2, 1}, {2, 1},
    {2, 1}, {2, 2}, {2, 2}, {1, 0, 0, 1},
};
