/* FILE 1 ONLY | game > enemies > common > action_dispatch_f1.c */
/* GAME.BIN: the enemies' action handlers (the 0x5FA, 0x6055E0, 0x60BD20, 0x60F710 and 0x61C3E0 groups among them): the
   dispatchers that jump through a table by the action or sub-action, and the handlers that tick one sub-action. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
extern void (*jtbl_006D5FE0[])(Thing *t);

/* Keeps the sliding model's last position and runs the handler for its action. */
void dispatch_sliding_model_controller_and_two_stage_initialization_candidate(Thing *t) {
    t->unk54A = 0x13;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->unk32 = 0xFF;
    jtbl_006D5FE0[t->act[0]](t);
}
