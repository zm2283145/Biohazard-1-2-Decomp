/* FILE 1 ONLY | game > enemies > common > action_dispatch_f1.c */
/* GAME.BIN: the enemies' action handlers (those of several enemy kinds): the
   dispatchers that jump through a table by the action or sub-action, and the handlers that tick one sub-action. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
extern void (*jtbl_006D5FE0[])(Thing *t);

/* Keeps the sliding model's last position and runs the handler for its action.
   File 1 only. */
void dispatch_sliding_model_controller_and_two_stage_initialization_candidate(Thing *t) {
    t->moveFlags = 0x13;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    t->noHitTimer = 0xFF;
    jtbl_006D5FE0[t->act[0]](t);
}
