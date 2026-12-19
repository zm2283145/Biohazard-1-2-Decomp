/* BOTH GAMES | game > enemies > zombie > zombie_fade_out.c */
/* Zombie (type 1), both games: the fade-out. Zombie_FadeOut lowers the zombie's colour by 8 a frame; at zero it
   hides the zombie and restores its colour for the next time. */

#include "common.h"
#include "thing.h"

#ifdef VERSION_F2
#define Enemy_ResetColour \
    reset_actor_four_target_selection_bytes_to_ff_candidate_00688060
#endif
void Enemy_ResetColour(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Fades the zombie out: lowers its colour by 8 a frame while its motion stands still; at zero it hides the zombie,
   puts its colour back to opaque white and goes on to the next sub-step.
   Both games. */
void Zombie_FadeOut(Thing *t) {
    u8 level = t->color[0];

    if (level < 8) {
        t->color[0] = 0;
        t->act[2]++;
        t->visible = 0;
        Enemy_ResetColour(t);
    } else {
        t->color[0] = level - 8;
    }
    level = t->color[0];
    t->color[2] = level;
    t->color[1] = level;
    t->color[3] = level;
    tick_actor_animation_tracks_candidate(t, 0.0f);
}
