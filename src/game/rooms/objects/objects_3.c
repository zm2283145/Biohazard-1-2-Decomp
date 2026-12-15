// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > rooms > objects > objects_3.c */
/* GAME.BIN: the game's object pools. Most are an array of objects, a table of pointers to them and
   three counters (in use, free, and a third) that start empty. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
extern u8 D_00395EA0[0x930];
extern s8 D_0023BF50;

/* Clears a table of records and resets its two counters. */
void func_0067B520(void) {
    memset(D_00395EA0, 0, sizeof(D_00395EA0));
    D_0023BF50 = 0;
    D_0023BF4C = 0;
}
