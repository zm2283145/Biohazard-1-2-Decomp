/* BOTH GAMES | game > enemies > regis licker > regis_licker_2.c */
/* Regis Licker (type 20). */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"

extern u8 D_0023BF7C;           /* frames per game frame (1, or 2 at 30 fps) */

void initialize_related_actor_transition_counter_or_random_variant_candidate(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);   /* > 0: the motion has ended */
void activate_actor_animation_track_banks(Thing *t);
void choose_related_actor_followup_from_counter_and_target_geometry_candidate(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* Starts action act at step step, keeping the old pair in unkBE8, and tells the others (unkC36 1). */
void set_related_actor_action_and_initialize_transition_candidate(Thing *t, s32 act, s32 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    initialize_related_actor_transition_counter_or_random_variant_candidate(t);
    t->unkC36 = 1;
}

/* NOT USED BY FILE 2: its own is in game/enemies/regis_licker/regis_licker_2_f2.c. */
/* Starts motion from frame start, blending by -16 into motion 6 and by 10 in action 1; the same motion just runs on. */
void select_related_actor_motion_or_tick_when_already_selected_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (motion == 6) {
            blend = -16.0f;
        } else if (t->act[0] == 1) {
            blend = 10.0f;
        }
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* After an action starts: 60 frames' wait (unkE) when action 1 step 0 follows action 2 step 0; a
   random sub-step (0 to 2) for action 3 step 0. */
void initialize_related_actor_transition_counter_or_random_variant_candidate(Thing *t) {
    t->unkE = 0;
    if (t->act[0] == 1 && t->act[1] == 0 && t->unkBE8[0] == 2 && t->unkBE8[1] == 0) {
        t->unkE = 60 / D_0023BF7C;
    }
    if (t->act[0] == 3 && t->act[1] == 0) {
        t->act[3] = random_number(1) % 3;
    }
}

/* After a hit: with no health left it starts dying (action 4, step 0), otherwise it picks what to do next. */
void finish_related_actor_reaction_by_health_candidate(Thing *t) {
    if (t->hp <= 0) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        set_related_actor_action_and_initialize_transition_candidate(t, 4, 0);
    } else {
        choose_related_actor_followup_from_counter_and_target_geometry_candidate(t);
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/regis_licker/regis_licker_2_f2.c. */
/* Starts motion 0x11 (in action 4, lying dead) or 0 at once. */
void initialize_related_actor_default_or_action_four_motion_candidate(Thing *t) {
    if (t->act[0] == 4) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x11, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}
