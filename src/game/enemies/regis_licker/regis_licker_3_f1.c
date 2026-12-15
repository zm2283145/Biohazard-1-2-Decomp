/* FILE 1 ONLY | game > enemies > regis licker > regis_licker_3_f1.c */
/* GAME.BIN: character action states: the long-running states of a character (an action and its step in act[0..3]) and
   the record-event writers that pass a changed byte on to the other players. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
void finish_related_actor_reaction_by_health_candidate(DrawObjFull *o);
void initialize_related_actor_transition_counter_or_random_variant_candidate(Thing *o);
void select_related_actor_motion_or_tick_when_already_selected_candidate(DrawObjFull *o, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */

/* Starts the related actor's motion 0xE, then finishes its reaction by its health when the animation ends. */
void related_actor_motion_e(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(o, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            finish_related_actor_reaction_by_health_candidate(o);
        }
        break;
    }
}

/* Starts the related actor's motion 0xF, then finishes its reaction by its health when the animation ends. */
void related_actor_motion_f(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(o, 0xF, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            finish_related_actor_reaction_by_health_candidate(o);
        }
        break;
    }
}

/* Saves the related actor's action and moves it to action 2 or to action 1, substate 0, as its wait says. */
void reset_related_actor_action(Thing *o) {
    o->unkBE8[0] = o->act[0];
    o->unkBE8[1] = o->act[1];
    o->act[2] = 0;
    o->act[3] = 0;
    if (FIELD(o, s16, 0xC) != 0) {
        o->act[0] = 2;
        o->act[1] = 3;
    } else {
        o->act[0] = 1;
        o->unkBA0 = 0;
        o->act[1] = 0;
        initialize_related_actor_transition_counter_or_random_variant_candidate(o);
    }
    o->unkC36 = 1;
}
