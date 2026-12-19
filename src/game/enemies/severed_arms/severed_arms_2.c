/* BOTH GAMES | game > enemies > severed arms > severed_arms_2.c */
/* Pair of severed arms (type 59). */

#include "common.h"
#include "thing.h"

void func_006BBBD0(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/severed_arms/severed_arms_2_f2.c. */
/* Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36
   1).
   File 1 only. */
void func_006BBB60(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006BBBD0(t);
    t->tellOthers = 1;
}

/* Starts action 4, step 0.
   Both games. */
void enter_actor_6edec0_primary_four_clear_secondary_and_phase_candidate(Thing *t) {
    t->act[0] = 4;
    t->act[1] = 0;
    t->act[2] = 0;
}

/* NOT USED BY FILE 2: its own is in game/enemies/severed_arms/severed_arms_f2.c. */
/* Starts action 3 after a hit, at step 0 when the hit was of kind 0 to 2 (byte 0x140); then it returns 1. Otherwise the
   step stays as it was.
   File 1 only. */
s32 enter_actor_6edec0_primary_three_and_classify_byte140_candidate(Thing *t) {
    s32 r = 0;

    t->act[0] = 3;
    switch (t->parts2[0]) {
    case 0:
    case 1:
    case 2:
        t->act[1] = 0;
        r = 1;
        break;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return r;
}
