/* GAME.BIN (File 1 only): small functions of the actors, jobs and the lights (fourth pass) */

#include "common.h"
#include "thing.h"
#include "job.h"

extern u8 D_0023BF7C;
extern s16 D_0023B2F0[4];

void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s16 S16_ClampAbs(s16 v, s16 lim);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);
u16 func_001ADEF0(s32 n);
s32 test_forward_trace_clear(Thing *t);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
s32 steer_actor_6d_away_from_projected_alignment_surface_candidate(Thing *t);
typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;
extern ThingSpeed D_006F4DC0[];

/* Starts motion 0 on its first phase and, once its countdown ends, picks the actor's next interaction state. */
void advance_actor_6cf0c0_descriptor_zero(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Starts motion 0 on its first phase; then chases its target, stopping when the countdown ends or it is close
   enough, and turns toward the target by at most 360 units per frame. */
void advance_actor_6cf0c0_target_locomotion_and_limited_yaw_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        return;
    case 1:
        if (--t->unkE < 0) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        } else if (t->unkBD4 < t->unkBBC) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        } else if (test_forward_trace_clear(t)) {
            save_actor_6d_state_and_initialize_requested_action_candidate(t, 1, 6);
        } else if (!(s8)steer_actor_6d_away_from_projected_alignment_surface_candidate(t)) {
            t->rot[1] += S16_ClampAbs(t->unkBD8, 0x16C);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        break;
    }
}

/* Puts the actor in action 5 with a random wait unless the player owns the room's authority; returns 1 when it
   did. */
s32 func_006C45B0(Thing *t) {
    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkE = D_0023B2F0[func_001ADEF0(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
        return 1;
    }
    return 0;
}

/* Turns the actor toward its peer at a fixed speed until the bearing is nearly ahead or its timer ends. */
void turn_actor_6cf0c0_toward_peer_until_bearing_or_timer_threshold_candidate(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBD8 < 0) {
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 7, 0.0f);
        } else {
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 8, 0.0f);
        }
        t->unk9A = D_0023BF7C * 0xCC;
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0 || (t->unkBD8 < 0x800 && t->unkBD8 > -0x800)) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->unkBD8, t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
