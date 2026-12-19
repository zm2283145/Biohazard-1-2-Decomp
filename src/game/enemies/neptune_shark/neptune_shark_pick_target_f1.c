/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_pick_target_f1.c */
/* Mutant shark Neptune (type 26), File 1: making a player that is in action 21 its target. */

#include "common.h"
#include "thing.h"
#include "object.h"

extern DrawObjFull gPlayers[];
extern void *D_0023BFAC;

s32 test_actor_action_code_byte54f_is_21(DrawObjFull *o);

/* Makes the first of the four players that is in action 21 the shark's target; returns 1 when there is one.
   File 1 only. */
s32 Neptune_TargetPlayerInAction21(Thing *t) {
    s16 i;
    DrawObjFull *o;

    for (i = 0; i < 4; i++) {
        o = &gPlayers[i];
        if (test_actor_action_code_byte54f_is_21(o) != 0) {
            t->targetIndex = i;
            D_0023BFAC = o;
            t->target = o;
            return 1;
        }
    }
    return 0;
}
