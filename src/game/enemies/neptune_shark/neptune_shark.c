/* BOTH GAMES | game > enemies > neptune shark > neptune_shark.c */
/* GAME.BIN: small tests and steps of the enemies and two jobs. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"
#include "savedtarget.h"

s32 func_0069A7B0(Thing *t);
void set_start_position(Thing *t);

/* Hides the actor until its counter at 0xCE4 has run out and func_0069A7B0 allows it, then puts it at its start
   position in action 2. */
void tick_wait_for_gate(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x1C;
    case 0:
        t->act[2] = 1;
        t->visible = 0;
        t->unk54A = 7;
        break;
    case 1:
        if (FIELD(t, s16, VER(0xCE4, 0xD00)) == 0 && func_0069A7B0(t) != 0) {
            set_start_position(t);
            t->act[0] = 2;
            t->act[1] = 0;
            t->act[2] = 0xFF;
            t->act[3] = 0;
        }
        break;
    }
}
