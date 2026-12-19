/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_50_f2.c */
/* File 2 code that has no folder of its own yet: one step of the tentacle tip (it waits, then chooses its next action). */
#include "common.h"
#include "thing.h"
#include "vu0.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(Thing *t, s32 motion, f32 start);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);

/* Starts motion 0, counts down the tentacle tip's wait and then chooses its next action or turn toward its target.
   File 2 only. */
void func_005B5380(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1: {
        s16 n = t->timer1 - 1;

        t->timer1 = n;
        if (n < 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
    }
}
