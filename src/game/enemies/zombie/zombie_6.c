/* BOTH GAMES | game > enemies > zombie > zombie_6.c */
/* GAME.BIN: small functions of the actors, the script ops and the sounds: a few stores, one test or one call. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Holds the animation still while the actor's timer runs, then moves to the next phase. */
void func_0066F250(Thing *t) {
    if (--t->unkE <= 0) {
        t->act[2]++;
    }
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
}
