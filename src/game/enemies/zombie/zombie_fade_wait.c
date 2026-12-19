/* BOTH GAMES | game > enemies > zombie > zombie_fade_wait.c */
/* Zombie (type 1), both games: the wait during a fade-out. Zombie_FadeWait holds its motion still while its timer
   runs; Zombie_FadeOut (zombie_fade_out.c) does the fading. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Holds its motion still while the zombie's timer runs, then goes on to the next sub-step.
   Both games. */
void Zombie_FadeWait(Thing *t) {
    if (--t->timer1 <= 0) {
        t->act[2]++;
    }
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
}
