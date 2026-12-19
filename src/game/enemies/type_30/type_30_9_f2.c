/* FILE 2 ONLY | game > enemies > type 30 > type_30_9_f2.c */
#include "common.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);

/* Starts the given motion with a blend that fits the actor's action, or ticks its animation when the motion is
   already playing.
   File 2 only. */
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1) {
            if (cur != 7 && cur != 0xC && cur != 0xF) {
                blend = 10.0f;
            }
        } else if (t->act[0] == 2) {
            if (cur == 8) {
                blend = 10.0f;
            }
        }
        func_0057CC60(t, motion, 0.0f, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}
