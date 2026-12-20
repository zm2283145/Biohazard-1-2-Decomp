/* FILE 2 ONLY | engine > starting up > enemy_choices_f2.c */
/* File 2 enemy motion choices kept in MAIN. */
#include "alpha_hunter_actions.h"
#include "enemy_ai.h"

/* Each knockback table gives four pairs for Knockback_StartRandomPair. */
u8 D_00249AF0[8] = { 16, 0xFF, 16, 0xFF, 16, 17, 16, 17 };
u8 D_0023AB30[8] = { 3, 0xFF, 12, 0xFF, 3, 4, 3, 7 };
u8 D_00249B28[8] = { 10, 0xFF, 10, 0xFF, 10, 12, 10, 16 };
u8 D_00249B30[8] = { 13, 0xFF, 13, 0xFF, 13, 14, 13, 18 };

/* Four choices for pick_random_step. */
s8 D_00249B20[4] = { 1, 2, 3, 3 };

/* Alpha Hunter's initial motions when downed or waiting for its set,
   then the four attack choices. */
u8 D_00249B38[] = { 15, 15, 14, 14, 15 };
u8 D_00249B40[] = { 0, 0, 0, 0, 0, 0, 32 };
HunterStepSet D_00249B50 = { { 0, 1, 5, 5 } };

/* G-Mutant knockback choices, route delays and scale slot by group. */
u8 D_00249D30[8] = { 25, 0xFF, 25, 0xFF, 25, 0xFF, 25, 0xFF };
s16 D_00249D38[4] = { 240, 360, 480, 600 };
u8 D_00249D40[] = { 4, 5, 7, 10 };

/* Zombie knockback pairs. */
u8 D_00249D58[8] = { 10, 0xFF, 10, 0xFF, 10, 12, 10, 16 };

/* Motion choices end at 0xFFFF. The final two lists are the flinches. */
u16 D_00249DF0[] = { 100, 101, 0xFFFF };
u16 D_0023AE40[] = { 111, 0xFFFF };
u16 D_00249E00[] = { 301, 311, 0xFFFF };
u16 D_00249E08[] = { 302, 310, 0xFFFF };

/* Zombie_WalkToRoutePoint picks one of four walking motions. */
RouteMotions D_00249DD8 = { { 2, 3, 4, 5 } };
