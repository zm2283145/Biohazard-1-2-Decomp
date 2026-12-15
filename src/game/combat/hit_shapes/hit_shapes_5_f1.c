/* FILE 1 ONLY | game > combat > hit shapes > hit_shapes_5_f1.c */
/* GAME.BIN: clearing the actor contact registry, and starting characters on doors and fixed poses. */

#include "common.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
extern u8 D_00386610[0x40];

void *memset(void *p, s32 c, u32 n);

/* Clears the auxiliary collision boundary record. */
void clear_auxiliary_collision_boundary_bytes(void) {
    memset(D_00386610, 0, sizeof(D_00386610));
}
