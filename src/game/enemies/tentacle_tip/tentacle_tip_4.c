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
#define request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0 \
    request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 \
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#define switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0 \
    switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30
#endif
extern u8 D_0023BF7C;
extern f32 D_006F4DC0[][3];
void set_variant_f_action_state_and_initialize_counters_candidate(Thing *t, s32 act, s32 step);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(Thing *t, s32 motion);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(Thing *t, s32 a);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);
void choose_variant_f_target_action_or_turn_from_relationship_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);

/* Variant F walking (motion 1) towards its target; picks the next action when the timer ends or the target is within
   100. */
void tick_variant_f_turn(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unk9A = D_0023BF7C * 0x16C;
        break;
    case 1:
        if (--t->unkE < 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
        } else {
            if (t->unkBD4 < 100.0f) {
                choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->unkBD8, t->unk9A);
            }
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1][0]);
        break;
    }
}

/* As tick_variant_f_turn, with motion 2 and its speed. */
void tick_variant_f_turn_2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unk9A = D_0023BF7C * 0x16C;
        break;
    case 1:
        if (--t->unkE < 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
        } else {
            if (t->unkBD4 < 100.0f) {
                choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->unkBD8, t->unk9A);
            }
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1][1]);
        break;
    }
}

/* Variant F turning on the spot (motion 3 or 4 by the side) until it nearly faces its target or the timer ends, then
   the action step kept in act[3]. */
void tick_variant_f_turn_3(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBD8 < 0) {
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 3, 0.0f);
        } else {
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 4, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        t->unk9A = D_0023BF7C * 0x16C;
        break;
    case 1:
        if (--t->unkE < 0 || (t->unkBD8 < 0x800 && t->unkBD8 > -0x800)) {
            set_variant_f_action_state_and_initialize_counters_candidate(t, 1, t->act[3]);
        } else {
            t->rot[1] += S16_ClampAbs(t->unkBD8, t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
