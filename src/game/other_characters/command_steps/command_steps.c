/* BOTH GAMES | game > other characters > command steps > command_steps.c */
/* GAME.BIN: small functions of the actors, the script ops and the sounds: a few stores, one test or one call. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

/* Puts the NPC in action 0 and command state 1 and clears its script bytes. */
void initialize_command_state_one_without_activation_or_phase_reset_candidate(Npc *n) {
    n->unkFD0[3] = 0;
    n->unkFD0[2] = 0;
    n->unkFD0[1] = 0;
    n->unkFD0[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->unkFB8[0] = 0;
    n->unkFB7 = 0;
    n->unkFCF = 1;
}
