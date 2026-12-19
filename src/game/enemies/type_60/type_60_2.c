/* BOTH GAMES | game > enemies > type 60 > type_60_2.c */
/* Enemy type 60, not identified. */

#include "common.h"
#include "thing.h"

void Enemy60_SetStepTimers(Thing *t);

/* Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36
   1).
   Both games. */
void Enemy60_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Enemy60_SetStepTimers(t);
    t->tellOthers = 1;
}
