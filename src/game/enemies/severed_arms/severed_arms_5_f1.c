/* FILE 1 ONLY | game > enemies > severed arms > severed_arms_5_f1.c */
/* GAME.BIN (File 1 only): paired motion bank wait timers and the interaction actor's begin and finish steps. */

#include "common.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Steps the interaction animation and, when it ends, puts the actor in action 3.
   File 1 only. */
void finish_actor_6edec0_interaction(Thing *t) {
    t->noHitTimer = 0xFF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        func_006BBB60(t, 3, 0);
    }
}
