/* BOTH GAMES | game > not sorted yet > hide_actor.c */
/* Hiding an enemy: one function. It stays here because nothing found shows which enemies use it. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"

/* Hides the actor and its shadow, clears four of its bytes and takes its health.
   Both games. */
void Enemy_HideAndZeroHealth(Thing *t) {
    t->visible = 0;
    t->shadow = 0;
    t->params[0] = 0;
    t->params[3] = 0;
    t->params[2] = 0;
    t->params[1] = 0;
    t->hp = 0;
}
