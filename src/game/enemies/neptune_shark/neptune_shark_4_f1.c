/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_4_f1.c */
/* GAME.BIN (File 1 only): picking a target among the players. */

#include "common.h"
#include "thing.h"
#include "object.h"

extern DrawObjFull D_00476DD0[];
extern void *D_0023BFAC;

s32 test_actor_action_code_byte54f_is_21(DrawObjFull *o);

/* Finds the first of the four players that is in action state 0x21 and makes it the actor's target; returns 1 when
   found. */
s32 func_0069ABF0(Thing *t) {
    s16 i;
    DrawObjFull *o;

    for (i = 0; i < 4; i++) {
        o = &D_00476DD0[i];
        if (test_actor_action_code_byte54f_is_21(o) != 0) {
            t->unkC26 = i;
            D_0023BFAC = o;
            t->target = o;
            return 1;
        }
    }
    return 0;
}
