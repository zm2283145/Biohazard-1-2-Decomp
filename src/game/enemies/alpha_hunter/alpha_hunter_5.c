/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_5.c */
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
extern EnemySet D_0071A030[];
s32 probe_along_yaw_offset(Thing *t, f32 *a, f32 *b, s32 yaw, f32 reach);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(Thing *t, s32 motion);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(Thing *t);
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, DrawObjFull *player);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(Thing *t, s32 a);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);
s32 Thing_PickTarget(); /* match: no prototype, as tick_spin_in_place leaves the range out */
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);

/* Comes in through a door: placed at the door's spot and heading, it plays motion 1 for 30 frames, then idles or
   roams. */
void tick_door_pose(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(
            2, (u8)(D_0071A030[t->set].unk23[1] - 0x10), (DrawObjFull *)t);
        t->rot[1] = FIELD(t, s32, 0xAC8);
        *(Vec3 *)t->pos = FIELD(t, Vec3, 0xABC);
        t->unkE = 0x1E;
        request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 1);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
        }
        break;
    }
}

/* Staggers back or forward from a hit (motion 0xB or 0xA), noting whether a wall is within 150 that way, then picks
   the next action. */
void tick_recoil(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    s32 motion;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, u8, VER(0xB1F, 0xB37)) != 0) {
            motion = 0xB;
            if (probe_along_yaw_offset(t, hit, normal, 0, 150.0f)) {
                FIELD(t, s16, 0x10) = 1;
            } else {
                FIELD(t, s16, 0x10) = 0;
            }
        } else {
            motion = 0xA;
            if (probe_along_yaw_offset(t, hit, normal, -0x8000, 150.0f)) {
                FIELD(t, s16, 0x10) = 2;
            } else {
                FIELD(t, s16, 0x10) = 0;
            }
        }
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, motion);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
            } else {
                choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
            }
        }
        break;
    }
}
