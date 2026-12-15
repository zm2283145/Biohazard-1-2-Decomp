// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > game flow > game setup > game_setup_7.c */
/* GAME.BIN: the game's object pools. Most are an array of objects, a table of pointers to them and
   three counters (in use, free, and a third) that start empty. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
extern u8 D_003839B0[0x100];
extern u8 D_0035FFD0[0xB10];

/* NOT USED BY FILE 2: its own is in game/game_flow/game_setup/game_setup_f2.c. */
/* Clears the two cutscene transition tables and their counts. */
void clear_cutscene_transition_tables_and_counts_candidate(void) {
    D_0023BD78 = 0;
    D_0023BD7C = 0;
    memset(D_003839B0, 0, sizeof(D_003839B0));
    memset(D_0035FFD0, 0, sizeof(D_0035FFD0));
}
