/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_motion_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): File 2's own copy of changing its motion without a blend, with the helper
   it calls. File 1 has the same code once, at other addresses. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
void Enemy_StartMotionLayers(void *t, s16 motion, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Starts the motion without blending, or steps the animation when the actor is already in it.
   File 2 only. */
void AlphaHunter_ChangeMotionNoBlendF2(DrawObjFull *o, s32 motion) {
    if (o->motion != motion) {
        Enemy_StartMotionLayers(o, motion, 0.0f, 0.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}
