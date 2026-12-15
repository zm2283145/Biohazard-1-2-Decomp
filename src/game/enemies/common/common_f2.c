/* FILE 2 ONLY | game > enemies > common > common_f2.c */
/* What enemies share: distances, picking a target, getting up again. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"

extern void (*D_00718320[])(Thing *, f32);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Runs the callback for a visible object's kind, if the kind has one. */
void dispatch_twenty_three_active_entity_category_callbacks_candidate(Thing *t, f32 speed) {
    void (*f)(Thing *, f32);

    if (t->visible != 0) {
        f = D_00718320[t->kind];
        if (f != NULL) {
            f(t, speed);
        }
    }
}

/* Starts motion 0x64 on all tracks in its first phase and steps the animation in its second. */
void initialize_descriptor64_then_tick_animation_in_two_phases_candidate(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, 0x64, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
