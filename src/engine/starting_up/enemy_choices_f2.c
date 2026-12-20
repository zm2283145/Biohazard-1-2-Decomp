/* FILE 2 ONLY | engine > starting up > enemy_choices_f2.c */
/* File 2 enemy motion choices kept in MAIN. */
#include "common.h"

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
