// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > placement > placement_4.c */
/* The pool the room's enemies come from: 50 things, a table of pointers to them and the list of those in use. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

extern Thing D_003FFCA0[50];
extern Thing *D_00386AD0[50];
extern Thing *D_0023BDF0;
extern Thing *D_0023BDF4;       /* the enemies in use */

void *memset(void *p, s32 c, u32 n);

/* NOT USED BY FILE 2: its own is in game/enemies/placement/placement_f2.c. */
/* Empties the pool: clears the 50 things, lists them all as free and leaves none in use. */
void func_00687E90(void) {
    u8 i;

    memset(D_003FFCA0, 0, sizeof(D_003FFCA0));
    D_0023BDF0 = NULL;
    D_0023BDEC = 50;
    D_0023BDF4 = NULL;
    for (i = 0; i < 50; i++) {
        D_00386AD0[i] = &D_003FFCA0[i];
    }
}
