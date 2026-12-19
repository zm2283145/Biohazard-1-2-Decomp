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
extern u8 gRoomGrid[0x930];
extern s8 gRoomObjectsActive;

/* Clears a table of records and resets its two counters.
   Both games. */
void func_0067B520(void) {
    memset(gRoomGrid, 0, sizeof(gRoomGrid));
    gRoomObjectsActive = 0;
    gRoomObjectsPlaced = 0;
}
