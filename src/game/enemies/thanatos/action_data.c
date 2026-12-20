/* BOTH GAMES | game > enemies > thanatos > action_data.c */
/* The two motion lists select entries from different banks. The first
   indexes D_00707E90, the second the six-byte motions below. */
#include "enemy_motion.h"

u16 D_00707B48[] = { 1, 17, 18, 7, 0xFFFF };
u16 D_00707B58[] = { 1, 3, 25, 23, 10, 17, 0xFFFF };

/* Rotate the local Z step, replace its Y component, then set the two
   movement parameters at 0xD0 and 0xD4. */
f32 D_00707B70 = 22.0f;
f32 D_00707B74 = 32.0f;
f32 D_00707B78 = -2.0f;
f32 D_00707B7C = 0.25f;

/* Animation bank for each of the five layers, by variation. */
u8 D_00707B88[3][5] = {
    { 0, 0, 0, 0, 0 },
    { 1, 0, 0, 0, 0 },
    { 0, 1, 1, 1, 1 },
};

/* Thanatos_PickCalmAction chooses a four-byte row with the low four
   bits of the random number. */
u8 D_00707BA0[16][4] = {
    { 1 }, { 1 }, { 1 }, { 1 },
    { 1 }, { 1 }, { 1 }, { 1 },
    { 1 }, { 1 }, { 1 }, { 1 },
    { 5 }, { 5, 2 }, { 5, 2 }, { 5, 2 },
};

/* Thanatos_PickSpottedAction copies the last byte separately. */
u8 D_00707BE0[16][4] = {
    { 6 }, { 6 }, { 6 }, { 6 },
    { 6 }, { 6 }, { 6 }, { 6 },
    { 6 }, { 6 }, { 6 }, { 6 },
    { 6 }, { 5, 0, 0, 1 }, { 5, 0, 0, 1 }, { 5, 1, 0, 1 },
};

/* Thanatos_PickAttack also stores the last byte separately. */
u8 D_00707C20[16][4] = {
    { 2 }, { 2 }, { 2 }, { 2 },
    { 2 }, { 2 }, { 2, 1 }, { 2, 1 },
    { 2, 1 }, { 2, 3 }, { 2, 3 }, { 2, 3 },
    { 2, 3 }, { 2, 3 }, { 2, 2 }, { 5, 0, 0, 1 },
};

/* Headings for navigation nodes 18 through 25. The lookup starts 18
   shorts before this array and uses the node number as the index. */
s16 D_00707C60[] = {
    0, 0, -0x8000, 0, -0x8000, -0x4000, 0, 0x4000,
};

/* The motion ID is the final short. D_00709540, D_0070956A and
   D_0070958E name that field in rows 10, 17 and 23. */
ThingMotion6 D_00709500[29] = {
    { 0, 0, 110 }, { 0, 0, 101 }, { 0, 0, 100 }, { 0, 0, 210 },
    { 0, 0, 211 }, { 0, 0, 202 }, { 0, 0, 112 }, { 0, 0, 120 },
    { 0, 0, 121 }, { 0, 0, 122 }, { 0, 0, 204 }, { 0, 0, 402 },
    { 0, 0, 400 }, { 0, 0, 401 }, { 0, 0, 404 }, { 0, 0, 403 },
    { 0, 0, 405 }, { 0, 0, 310 }, { 0, 0, 311 }, { 0, 0, 102 },
    { 0, 0, 312 }, { 0, 0, 205 }, { 0, 0, 409 }, { 0, 0, 321 },
    { 0, 0, 330 }, { 1, 0, 320 }, { 2, 0, 203 }, { 0, 0, 407 },
    { 0, 0, 408 },
};
