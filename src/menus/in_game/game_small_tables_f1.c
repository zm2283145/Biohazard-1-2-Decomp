/* FILE 1 ONLY | menus > in game > game_small_tables_f1.c */
/* GAME.BIN: small tables, points and strings of the gameplay program. */
#include "common.h"

extern char D_006DE910[];
extern char D_006DFC80[];
extern char D_006DFCD0[];
extern char D_006E02D0[];
extern char D_006E0310[];
extern char D_006E0350[];
extern char D_006E0390[];

/* Used by integrate_slider_velocity, start_sliding. */
Vec3 D_006D5F38 = { 500.0f, 400.0f, 150.0f };

s16 D_006D6510[24] = {
    500, 0, 0, 1000, 1700, 2000, 500, 1000, 2200, 3000, 500, 0, 0, 0, 0, 2000, 0, 0, 0, 0, 0, 0, 0, 0,
};

f32 D_006D77C8[2] = {
    0.0f, 50.0f,
};

f32 D_006DA9C0[4] = {
    0.0f, 0.0f, 0.0f, 50.0f,
};

/* Used by func_005DDFB0. */
s32 D_006DAE00[4] = {
    8, 5, 9, 6,
};

/* Used by AlphaHunter_RiseAndDropIn. */
Vec3 D_006DAF18 = { 0.0f, 0.0f, 10.0f };

f32 D_006DCFB0[4] = {
    0.0f, 0.0f, 0.0f, 200.0f,
};

/* Used by Scissortail_Init. */
void *D_006DE968[1] = {
    D_006DE910,
};

/* Used by Zombie_Init. */
void *D_006DFD48[2] = {
    D_006DFC80, D_006DFCD0,
};

/* Used by Zombie_Init. */
void *D_006E0450[2] = {
    D_006E02D0, D_006E0310,
};

/* Used by Zombie_Init. */
void *D_006E0458[1] = {
    D_006E0350,
};

/* Used by Zombie_Init. */
void *D_006E045C[1] = {
    D_006E0390,
};

s16 D_006E5640[8] = {
    0, 1, 2, 3, 4, 3, 2, 1,
};

f32 D_006E7820[5] = {
    0.0f, 0.0f, 0.0f, 40.0f, 150.0f,
};

f32 D_006F4D90[10] = {
    145.0f, 30.0f, -8.0f, 0.3f, 0.0f, -8.0f, 0.3f, 0.0f, -8.0f, 0.3f,
};

f32 D_006FC0D0[4] = {
    0.0f, 0.0f, 0.0f, 18.0f,
};

f32 D_00707B80 = 325.0f;

/* Used by func_006CCD20, func_006CCDA0, func_006CCDE0 and others. */
u8 D_00708478[9] = {
    1, 0, 0, 0, 2, 0, 0, 0, 3,
};

char D_0070A8B8[] = "RESULTPOINT";

char D_0070A8C8[] = "EMPTY";
