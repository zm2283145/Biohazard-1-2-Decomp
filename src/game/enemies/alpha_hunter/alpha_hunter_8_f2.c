/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_8_f2.c */
/* GAME.BIN, File 2 only: functions that File 1 has once, and File 2 has again at other
   addresses under its own names (same code, other data addresses and offsets). */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
void func_0057CB50(void *t, s16 motion, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Starts the motion without blending, or steps the animation when the actor is already in it. */
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(DrawObjFull *o, s32 motion) {
    if (o->unk520 != motion) {
        func_0057CB50(o, motion, 0.0f, 0.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}
