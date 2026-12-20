/* BOTH GAMES | engine > starting up > g_mutant_motions.c */
/* Both games keep the G-Mutant's motion choices and health steps in MAIN. */
#include "g_mutant_health.h"

/* Flinch and stagger each select one of two sequences by side. */
u8 D_0023ACD8[8] = {  9, 10, 11, 10,  9, 11,  9, 10 };
u8 D_0023ACE0[8] = { 12, 13, 14, 13, 12, 14, 12, 13 };
u8 D_0023ACE8[8] = { 28, 27, 28, 26, 28, 28, 27, 26 };
u8 D_0023ACF0[8] = { 31, 30, 31, 29, 31, 31, 30, 29 };

/* With less health left, the pattern is more likely to keep step 5 or 6. */
HpStep D_0023AD10[4] = {
    { 20, 60 },
    { 20, 40 },
    { 30, 35 },
    { 30, 25 },
};
