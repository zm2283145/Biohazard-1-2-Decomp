/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_4.c */
/* GAME.BIN: action states of several enemy kinds, a motion layer's step and a fading effect. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"

/* File 2 names these callees by its own addresses. */
#ifdef VERSION_F2
#define select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390 \
    select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#define AlphaHunter_ChangeMotionNoBlend \
    AlphaHunter_ChangeMotionNoBlendF2
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 \
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#define AlphaHunter_ChangeMotion \
    AlphaHunter_ChangeMotionF2
#endif
extern u8 gFrameStep;
extern f32 gEnemySpeeds[][3];
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 a);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);

/* Variant F walking (motion 1) towards its target; picks the next action when the timer ends or the target is within
   100.
   Both games. */
void tick_variant_f_turn(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unk9A = gFrameStep * 0x16C;
        break;
    case 1:
        if (--t->timer1 < 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
        } else {
            if (t->targetDist < 100.0f) {
                choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, t->unk9A);
            }
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}

/* As tick_variant_f_turn, with motion 2 and its speed.
   Both games. */
void tick_variant_f_turn_2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unk9A = gFrameStep * 0x16C;
        break;
    case 1:
        if (--t->timer1 < 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
        } else {
            if (t->targetDist < 100.0f) {
                choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, t->unk9A);
            }
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow][1]);
        break;
    }
}

/* Variant F turning on the spot (motion 3 or 4 by the side) until it nearly faces its target or the timer ends, then
   the action step kept in act[3].
   Both games. */
void tick_variant_f_turn_3(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->targetAngle < 0) {
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 3, 0.0f);
        } else {
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 4, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        t->unk9A = gFrameStep * 0x16C;
        break;
    case 1:
        if (--t->timer1 < 0 || (t->targetAngle < 0x800 && t->targetAngle > -0x800)) {
            set_variant_f_action_state_and_initialize_counters_candidate(t, 1, t->act[3]);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
