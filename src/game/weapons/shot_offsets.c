/* BOTH GAMES | game > weapons > shot_offsets.c */
/* The shot starts at this local Z offset, rotated into the firing direction.
   Rows are weapon hold styles and columns are the eight characters. */
#include "common.h"

f32 D_006E6D30[13][8] = {
    [2] = { -35.0f, -40.0f, -30.0f, -30.0f, -55.0f, -40.0f, -30.0f, -40.0f },
    [3] = { -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f },
#ifdef VERSION_F2
    [7] = { -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f },
#endif
    [8] = { -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f },
#ifdef VERSION_F2
    [10] = { -36.0f, -36.0f, -36.0f, -36.0f, -36.0f, -38.0f, -38.0f, -38.0f },
#else
    [9] = { -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f, -30.0f },
#endif
    [11] = { 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f, 10.0f },
};
