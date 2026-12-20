/* BOTH GAMES | game > enemies > severed arms > severed_arms_4.c */
/* GAME.BIN: an enemy's short motion, another kind's motion start, and the room's default lights. */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 gFrameStep;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
/* File 2 has this function at 0x57CB50. */
#ifdef VERSION_F2
#define configure_all_animation_tracks_from_category_motion_descriptor_candidate Enemy_StartMotionLayers
#endif
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* Starts the given motion (with a blend unless the actor is in action 0) or ticks it when it is already playing.
   Both games. */
void SeveredArms_SetMotion(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)gFrameStep;

    if (t->motion != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, 0.0f, blend);
        return;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}
