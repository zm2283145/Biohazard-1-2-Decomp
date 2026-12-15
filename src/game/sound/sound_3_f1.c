/* FILE 1 ONLY | game > sound > sound_3_f1.c */
/* GAME.BIN: changing an enemy's motion, with the blend time that suits the change. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

/* Things done on frames of a thing's motions (animation_event_crosses_frame_candidate_00543460: whether this step of speed passes
   frame of layer 0). */
s32 animation_event_crosses_frame_candidate_00543460(Thing *t, s32 layer, f32 frame, f32 speed);

void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
void request_actor_surface_sound(Thing *t, s8 kind);
/* Starts motion from frame start: blend -5 (action 1 step 11) or 5 (action 1) per game frame,
   none otherwise. */
#ifdef NON_MATCHING   /* 7 words: the original also loads 5 for a last act[0] test that does nothing */
#pragma opt_propagation off
#pragma opt_propagation reset
#endif

/* A footstep on frame: its sound effect by kind (unless def 9), then step sound 9 (kind 4), 4
   (kind 2) or 2-3 at random. */
void crossing_gated_surface_audio_and_bank_one_variant_candidate(s32 frame, Thing *t, s32 kind, f32 speed) {
    s32 sound;

    if (animation_event_crosses_frame_candidate_00543460(t, 0, frame, speed)) {
        if (t->def != 9) {
            if (kind == 4) {
                request_actor_surface_sound(t, 2);
            } else {
                request_actor_surface_sound(t, kind);
            }
        }
        if (kind == 4) {
            sound = 9;
        } else if (kind == 2) {
            sound = 4;
        } else {
            sound = (random_number(1) & 1) + 2;
        }
        request_spatial_actor_sound_bank12(t, sound, 0);
    }
}
