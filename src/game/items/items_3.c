// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > items > items_3.c */
/* GAME.BIN: the game's object pools. Most are an array of objects, a table of pointers to them and
   three counters (in use, free, and a third) that start empty. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
typedef struct {
    u8 unk0[0x250];
} Obj250;
extern Obj250 D_003C51B0[0x40];
extern Obj250 *D_00386950[0x40];
extern s32 D_0023BDB4;
extern s32 gLastItemObj;

/* Clears a pool of 64 records and lists each one in its free table, last first.
   Both games. */
void func_00560880(void) {
    s32 i;

    memset(D_003C51B0, 0, sizeof(D_003C51B0));
    D_0023BDB4 = 0;
    D_0023BDB0 = 0x40;
    gLastItemObj = 0;
    for (i = 63; i >= 0; i--) {
        D_00386950[i] = &D_003C51B0[i];
    }
}
