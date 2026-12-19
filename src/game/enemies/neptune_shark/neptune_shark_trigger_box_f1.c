/* FILE 1 ONLY | game > enemies > neptune shark > neptune_shark_trigger_box_f1.c */
/* Mutant shark Neptune (type 26), File 1: looking for a player in its trigger box and keeping it at its depth. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

extern DrawObjFull gPlayers[];
extern DrawObjFull *D_0023BFAC;
extern u32 D_00306500[];

s32 test_actor_action_code_byte54f_is_21(DrawObjFull *o);

/* Looks for a player in the shark's trigger box (not in action 21 to 24); the first one found becomes its target.
   Returns 1 when there is one, else whether a room bit is set.
   File 1 only. */
s32 Neptune_FindPlayerInTriggerBox(Thing *t) {
    s16 i;
    DrawObjFull *o;

    for (i = 0; i < 4; i++) {
        o = &gPlayers[i];
        if (test_actor_action_code_byte54f_is_21(o) == 0 && !(o->pos[2] < 5700.0f) && o->pos[2] <= 7800.0f &&
            !(o->pos[0] <= 1000.0f) && o->pos[0] < 1200.0f) {
            t->targetIndex = i;
            D_0023BFAC = o;
            t->target = o;
            return 1;
        }
    }
    return (D_00306500[0] & 0x20) != 0;
}

/* Puts the shark at a fixed depth (-1280) when its floor handling is in the state Neptune_Update sets every frame.
   File 1 only. */
void Neptune_ForceDepth(Thing *t) {
    if (t->noFloor == 0x63) {
        t->pos[1] = -1280.0f;
    }
}
