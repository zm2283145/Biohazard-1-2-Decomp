/* BOTH GAMES | game > enemies > scissortail > scissortail_6.c */
/* Scissortail (type 36). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "enemy.h"
#include "effect.h"

/* The target's direction relative to the actor's heading (Thing.unkBD8), which object.h names differently. */
typedef struct {
    u8 pad0[VER(0xBD8, 0xBF4)];
    s16 targetDir;
} TargetView;

void activate_actor_animation_track_banks(DrawObjFull *o);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(DrawObjFull *o);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(DrawObjFull *o, s32 motion);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void Scissortail_SetAction();
void flinch_when_wounded(DrawObjFull *o);
void choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy(DrawObjFull *o);

/* The members of the base actor's states that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 unkC2B;
} BaseView;

extern u8 gFrameStep;
extern EnemySet gEnemySets[];

s32 Thing_PickTarget(DrawObjFull *o, s32 range);
void Enemy_ForgetTargets();
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(DrawObjFull *o);

/* Plays motion 3 plus its last action byte until its wait ends or the target is more than a quarter turn off its
   heading, then picks a new response to the target.
   Both games. */
void tick_variant_motion_hold(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, o->act[3] + 3);
        activate_actor_animation_track_banks(o);
        if (o->act[3] != 0) {
            o->act[2] = 2;
        }
        break;
    case 1:
        if (--o->timer1 < 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        } else if (((TargetView *)o)->targetDir > 0x4000 || ((TargetView *)o)->targetDir < -0x4000) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        }
        break;
    case 5:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 3);
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
        }
        break;
    case 10:
        o->act[2] = 0;
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_32_f2.c. */
/* Plays motion 0x20 to its end, then recovers by the health left.
   File 1 only. */
void play_reaction_motion20_until_completion_then_select_health_dependent_recovery(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x20);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy(o);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Plays motion 0x21 to its end, then starts action 4, step 0.
   File 1 only. */
void play_reaction_then_enter_action_4(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x21);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            Scissortail_SetAction(o, 4, 0);
        }
        break;
    }
}

/* Plays motion 8 for three seconds with full health restored, then picks the next action by whether a target is
   near.
   File 1 only. */
void tick_motion_08_short(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 8);
        activate_actor_animation_track_banks(o);
        o->timer1 = 180 / gFrameStep;
        o->hp = o->maxHp;
        Enemy_ForgetTargets(o);
        break;
    case 1:
        if (--o->timer1 < 0) {
            if (Thing_PickTarget(o, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(o);
            } else {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(o);
            }
            v->unkC2B = 0;
            gEnemySets[o->character].hiddenStep = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* After a reaction: a dead actor starts action 4, step 2, one in step 1 goes back to action 1, step 0, any other may
   flinch.
   File 1 only. */
void choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy(DrawObjFull *o) {
    if (o->hp <= 0) {
        Scissortail_SetAction(o, 4, 2);
    } else if (o->act[1] == 1) {
        Scissortail_SetAction(o, 1, 0);
    } else {
        flinch_when_wounded(o);
    }
}
