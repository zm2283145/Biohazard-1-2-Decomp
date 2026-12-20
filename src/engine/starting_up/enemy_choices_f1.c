/* FILE 1 ONLY | engine > starting up > enemy_choices_f1.c */
/* File 1 enemy motion, targeting and crowd choices kept in MAIN. */
#include "alpha_hunter_actions.h"
#include "zombie_script_f1.h"

/* Alpha Hunter's four attack steps. */
HunterStepSet D_0023AB4C = { { 0, 1, 5, 5 } };

/* Target flags by bit index and the two slope heading thresholds. */
u8 D_0023AC78[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
u16 D_0023AC80[2] = { 0x3000, 0x5000 };

/* Two knockback tables and the distances used for the two step lengths. */
u8 D_0023AC30[8] = { 4, 0xFF, 4, 0xFF, 4, 5, 4, 10 };
u8 D_0023ACB0[8] = { 3, 0xFF, 3, 0xFF, 3, 5, 3, 15 };
f32 D_0023ACB8[2] = { 300.0f, 700.0f };

/* Paired actions use a frame delay, an attachment bone and a vertical offset. */
f32 D_0023AC8C = 10.0f;
s32 D_0023AC90 = 20;
f32 D_0023AC94 = -50.0f;

/* Char_StepFire waits this many frames between volleys. */
u16 D_0023ACC8 = 3;

/* G-Mutant knockback choices, route delays and scale slot by group. */
u8 D_0023ACF8[8] = { 25, 0xFF, 25, 0xFF, 25, 0xFF, 25, 0xFF };
s16 D_0023AD00[4] = { 240, 360, 480, 600 };
u8 D_0023AD08[] = { 4, 5, 7, 10 };

/* Group sizes for the three crowd placements and two low-detail groups. */
s8 D_0023AD20[3] = { 4, 4, 4 };
s8 D_0023AD24[2] = { 12, 12 };

/* Knockback pairs for Zombie_ReactToHit. */
u8 D_0023AD28[8] = { 10, 0xFF, 10, 0xFF, 10, 12, 10, 16 };

/* Zombie_SendEventOnce checks this list by scenario. */
s8 *D_0023AD30[] = { D_006E4C90 };
