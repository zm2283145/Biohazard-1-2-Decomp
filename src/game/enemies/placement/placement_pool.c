// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > placement > placement_pool.c */
/* The pool the room's enemies come from: 50 enemies, a table of pointers to them and the list of those in use. */
/* The pool the room's enemies come from: 50 things, a table of pointers to them and the list of those in use. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

extern Thing gEnemyPool[50];
extern Thing *D_00386AD0[50];
extern Thing *D_0023BDF0;
extern Thing *gEnemyList;       /* the enemies in use */

void *memset(void *p, s32 c, u32 n);

/* NOT USED BY FILE 2: its own is in game/enemies/placement/placement_frame_f2.c. */
/* Empties the enemy pool: clears the 50 enemies, lists them all as free and leaves none in use.
   File 1 only. */
void func_00687E90(void) {
    u8 i;

    memset(gEnemyPool, 0, sizeof(gEnemyPool));
    D_0023BDF0 = NULL;
    D_0023BDEC = 50;
    gEnemyList = NULL;
    for (i = 0; i < 50; i++) {
        D_00386AD0[i] = &gEnemyPool[i];
    }
}
