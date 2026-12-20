/* FILE 1 ONLY | game > enemies > giant moth > pit_f1.c */
/* Moth_SwoopAcrossPit tests three groups of four points and selects
   one of two possible destinations after reaching a point. */
#include "giant_moth.h"

MothPoint2D D_006D8BA0[12] = {
    { 1950.0f, 2030.0f }, { 1950.0f, 2240.0f }, { 1578.0f, 3050.0f }, { 1708.0f, 2935.0f },
    { 2008.0f, 3528.0f }, { 2121.0f, 3415.0f }, { 2541.0f, 3581.0f }, { 2417.0f, 3457.0f },
    { 3084.0f, 3086.0f }, { 2947.0f, 2952.0f }, { 2650.0f, 2030.0f }, { 2650.0f, 2240.0f },
};

u8 D_006D8C00[12][2] = {
    { 10, 11 }, { 10, 11 }, { 4, 5 }, { 4, 5 },
    {  2,  3 }, {  2,  3 }, { 8, 9 }, { 8, 9 },
    {  6,  7 }, {  6,  7 }, { 0, 1 }, { 0, 1 },
};

/* Moth_StayOutsideWalls tests these three vertical quads in room 0x18.
   Each pair of XYZ points runs from the top of a wall to the bottom. */
QuadSet D_006D8C60 = { {
    {
        2210.0f, -980.0f, 2460.0f, 2210.0f, -1400.0f, 2460.0f,
        2390.0f, -980.0f, 2460.0f, 2390.0f, -1400.0f, 2460.0f,
    },
    {
        2106.0f, -980.0f, 3102.0f, 2106.0f, -1400.0f, 3102.0f,
        1996.0f, -980.0f, 2992.0f, 1996.0f, -1400.0f, 2992.0f,
    },
    {
        2606.0f, -980.0f, 2992.0f, 2606.0f, -1400.0f, 2992.0f,
        2486.0f, -980.0f, 3102.0f, 2486.0f, -1400.0f, 3102.0f,
    },
} };
