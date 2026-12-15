/* BOTH GAMES | game > not sorted yet > hide_actor.c */
/* GAME.BIN: small functions of the room objects, the actors and the item message window: a few stores, one test or
   one call. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"

/* Hides the actor and its shadow, clears four of its bytes and takes its health. */
void initialize_actor_6d75d0_variant_three(Thing *t) {
    t->visible = 0;
    t->shadow = 0;
    t->unkBAC[0] = 0;
    t->unkBAC[3] = 0;
    t->unkBAC[2] = 0;
    t->unkBAC[1] = 0;
    t->hp = 0;
}
