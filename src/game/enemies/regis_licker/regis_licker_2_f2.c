/* FILE 2 ONLY | game > enemies > regis licker > regis_licker_2_f2.c */
/* Regis Licker (type 20). */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"

void activate_actor_animation_track_banks(Thing *o);
void select_related_actor_motion_or_tick_when_already_selected_candidate(Thing *o, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(Thing *o, f32 speed);

void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);

/* Plays motion 0x14 to its end, then stays in motion 0x11. */
void func_00584F80(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x14, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(t, 0x11, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Starts the given motion on the related actor with a blend that fits its action, or ticks its animation when the
   motion is already playing. */
void select_related_actor_motion_or_tick_when_already_selected_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (motion == 6) {
            blend = -16.0f;
        } else if (t->act[0] == 1) {
            blend = 10.0f;
        }
        func_0057CC60(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Starts motion 0x11 when the actor is in action 4, otherwise motion 0. */
void initialize_related_actor_default_or_action_four_motion_candidate(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0x11, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    } else {
        func_0057CC60(t, 0, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}
