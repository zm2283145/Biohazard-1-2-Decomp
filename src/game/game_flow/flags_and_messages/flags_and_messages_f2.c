/* FILE 2 ONLY | game > game flow > flags and messages > flags_and_messages_f2.c */
/* GAME.BIN, File 2 only: small functions of File 2's own code (no File 1 twin): empty ones, ones that return a
   constant, ones that only pass their arguments on to another function, and one getter. */

#include "common.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
void finish_actor_interaction_and_clear_room_flags_candidate(DrawObjFull *o);

/* Ends the actor's interaction. */
void func_005438E0(DrawObjFull *o) {
    finish_actor_interaction_and_clear_room_flags_candidate(o);
}
