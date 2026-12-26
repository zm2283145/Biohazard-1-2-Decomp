/* FILE 2 ONLY | game > rooms > model_keys_f2.c */
#include "common.h"
/* The room model tasks read these curves through pointers in MAIN. */
#include "room_model_keys.h"

/* Rotation in radians, through 0x24A56C. */
MoveKey D_0074FDE0[] = {
    { 0.0f, 0 }, { 0.131173f, 1 }, { 0.081621f, 6 },
    { 0.082333f, 18 }, { 2.735153f, 54 }, { 2.617994f, 60 },
    { 0.0f, -1 },
};

/* Vertical pulses in model space, through 0x24A5E8. */
MoveKey D_00750460[] = {
    { 0.0f, 0 }, { 0.0f, 12 }, { 0.5f, 13 },
    { 0.0f, 14 }, { 0.0f, 17 }, { 0.5f, 18 },
    { 0.0f, 19 }, { 0.0f, 22 }, { 0.5f, 23 },
    { 0.0f, 24 }, { 0.0f, 27 }, { 0.5f, 28 },
    { 0.0f, 29 }, { 0.0f, 100 }, { 0.5f, 101 },
    { 0.0f, 102 }, { 0.0f, 105 }, { 0.5f, 106 },
    { 0.0f, 107 }, { 0.0f, 120 }, { 0.0f, -1 },
};

/* The accompanying horizontal movement, through 0x24A5EC. */
MoveKey D_00750510[] = {
    { 0.0f, 0 }, { -5.055243f, 13 }, { -16.07456f, 23 },
    { -172.5776f, 111 }, { -170.0677f, 119 }, { -168.2348f, 120 },
    { 0.0f, -1 },
};
