// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > dog > dog_9_f2.c */
/* File 2 action states of the opponent characters (two-step states: step 0 starts the motion, step 1 waits for it). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);
void select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(Thing *t, s32 a);
void func_005DDF60(Thing *t);
void func_005DE040(Thing *t);

/* Waits in place in a turn-in-place motion; when it ends the character counts down, then picks its next action (earlier
   when its target leaves the front arc). */
void Thing_RunIdleWait(Thing *t) {
    s16 facing;
    s32 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->kind == 0x41) {
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 2, 0.0f);
        } else {
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, (t->act[3] & 1) + 2, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            left = t->unkE - 1;
            t->unkE = left;
            if ((s16)left <= 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else {
                facing = t->unkBD8;
                if (facing >= 0x4001 || facing < -0x4000) {
                    choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
                }
            }
        }
        break;
    }
    select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 1);
}

/* Idles looking for a target: each frame it tries to pick one within 250 and starts the chase state when it finds one;
   counts the idle motion down otherwise. */
void Thing_RunSearchIdle(Thing *t) {
    s32 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, t->act[3], 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            left = t->unkE - 1;
            t->unkE = left;
            if ((s16)left <= 0) {
                func_005DDF60(t);
            }
        } else if (Thing_PickTarget(t, 0xFA) != 0) {
            func_005DE040(t);
        }
        break;
    case 10:
        t->act[2]++;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0xE, 0.0f);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
    select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 0);
}
