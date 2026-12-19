/* BOTH GAMES | game > other characters > command steps > command_steps.c */
/* GAME.BIN: small functions of the actors, the script ops and the sounds: a few stores, one test or one call. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

/* Puts the NPC in action 0 and command state 1 and clears its script bytes.
   Both games. */
void initialize_command_state_one_without_activation_or_phase_reset_candidate(Npc *n) {
    n->scriptStep[3] = 0;
    n->scriptStep[2] = 0;
    n->scriptStep[1] = 0;
    n->scriptStep[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->wayStep[0] = 0;
    n->way = 0;
    n->state = 1;
}
