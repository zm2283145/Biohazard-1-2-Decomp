/* FILE 2 ONLY | include > shot_may_hit_f2.h */
#ifndef SHOT_MAY_HIT_F2_H
#define SHOT_MAY_HIT_F2_H

#include "common.h"
#include "enemy_f2_steps.h"

/* A shot, as far as who fired it and whom it may hit. */
typedef struct {
    u8 unk0[8];
    ActorF2 *by;        /* 0x08 */
    u8 unkC[13];
    u8 who;             /* 0x19 */
} ShotWho;

extern u8 D_491366[];
extern u8 D_2496E4[8];    /* by type of character: its bit of the mask */

s32 Shot_MayHit(ShotWho *s, ActorF2 *o);

#endif
