/* BOTH GAMES | game > enemies > zombie > zombie_7.c */
/* GAME.BIN: an actor's fade-out. */

#include "common.h"
#include "thing.h"

#ifdef VERSION_F2
#define reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880 \
    reset_actor_four_target_selection_bytes_to_ff_candidate_00688060
#endif
void reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Lowers the actor's colour by 8 a frame while its animation stands still; at 0 hides it, clears its list of targets
   and moves to the next phase. */
void func_0066F290(Thing *t) {
    u8 level = t->color[0];

    if (level < 8) {
        t->color[0] = 0;
        t->act[2]++;
        t->visible = 0;
        reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(t);
    } else {
        t->color[0] = level - 8;
    }
    level = t->color[0];
    t->color[2] = level;
    t->color[1] = level;
    t->color[3] = level;
    tick_actor_animation_tracks_candidate(t, 0.0f);
}
