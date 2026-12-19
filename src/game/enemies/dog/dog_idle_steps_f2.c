// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > dog > dog_idle_steps_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: its idle steps (waiting in place, and searching for a target). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "dog.h"
#include "enemy_update.h"
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
void Dog_PickIdleStepF2();

/* File 2: waits in place in one of two idle motions (2 or 3; 2 for kind 0x41). Each time the motion ends it counts
   down and then picks its next action, earlier when its target is more than a quarter turn to either side.
   File 2 only. */
void Dog_IdleWaitStepF2(Thing *t) {
    s16 facing;
    s32 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->kind == 0x41) {
            Dog_ChangeMotion(t, 2, 0.0f);
        } else {
            Dog_ChangeMotion(t, (t->act[3] & 1) + 2, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            left = t->timer1 - 1;
            t->timer1 = left;
            if ((s16)left <= 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else {
                facing = t->targetAngle;
                if (facing >= 0x4001 || facing < -0x4000) {
                    choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
                }
            }
        }
        break;
    }
    select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 1);
}

/* File 2: idles looking for a target. While its motion plays it tries each frame to pick one within 250 units and
   then chooses its action by the target's distance; when the motion ends it counts down and picks another idle step.
   File 2 only. */
void Dog_SearchIdleStepF2(Thing *t) {
    s32 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, t->act[3], 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            left = t->timer1 - 1;
            t->timer1 = left;
            if ((s16)left <= 0) {
                Dog_PickIdleStepF2(t);
            }
        } else if (Thing_PickTarget(t, 250) != 0) {
            Dog_ChooseByDistance(t);
        }
        break;
    case 10:
        t->act[2]++;
        Dog_ChangeMotion(t, 0xE, 0.0f);
        break;
    case 11:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
    select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 0);
}
