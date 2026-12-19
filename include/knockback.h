#ifndef KNOCKBACK_H
#define KNOCKBACK_H

/* How an enemy is pushed back when it is hit: the slots that run the push and the table that sets it up. */

#include "common.h"
#include "thing.h"

/* A knockback: a push (vx, vz) dying away by (dx, dz) each frame. */
typedef struct {
    s16 vx;             /* 0x00 */
    s16 vz;             /* 0x02 */
    u8 unk4[4];
    s16 dx;             /* 0x08 */
    s16 dz;             /* 0x0A */
    u8 unkC[4];
    u8 state;           /* 0x10: 0 off, 1 waiting (timer), 2 start, 3 running */
    u8 arg;             /* 0x11 */
    u8 timer;           /* 0x12 */
    u8 pad13;
} Knock;                /* 0x14 */

/* A knockback's strength (along x and z) and how many frames it lasts. */
typedef struct {
    s16 x;
    s16 z;
    s16 frames;
} KnockDef;

extern u8 D_006FFEE8[];     /* the knockback table of the severed arms */
void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks);

#endif
