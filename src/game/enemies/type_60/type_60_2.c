/* BOTH GAMES | game > enemies > type 60 > type_60_2.c */
/* Enemy type 60, not identified. */

#include "common.h"
#include "thing.h"

void func_006CCC80(Thing *t);

/* Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36
   1). */
void func_006CCC10(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006CCC80(t);
    t->unkC36 = 1;
}
