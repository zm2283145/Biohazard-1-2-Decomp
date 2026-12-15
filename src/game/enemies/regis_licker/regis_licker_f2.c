/* FILE 2 ONLY | game > enemies > regis licker > regis_licker_f2.c */
/* Regis Licker (type 20). */

#include "common.h"
#include "object.h"
#include "job.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void select_related_actor_motion_or_tick_when_already_selected_candidate(DrawObjFull *o, s32 motion, f32 start);
void finish_related_actor_reaction_by_health_candidate(DrawObjFull *o);

void initialize_related_actor_transition_counter_or_random_variant_candidate(Thing *t);

/* Starts the related actor's motion 0xE, then finishes its reaction by its health when the animation ends. */
void func_00584D10(DrawObjFull *o) {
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
void func_00584D90(DrawObjFull *o) {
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

/* Saves the actor's action, then moves it to action 2 or to action 1 by its timer and starts its counters. */
void func_00585050(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (FIELD(t, s16, 0xC) != 0) {
        t->act[0] = 2;
        t->act[1] = 3;
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        initialize_related_actor_transition_counter_or_random_variant_candidate(t);
    }
    t->unkC36 = 1;
}
