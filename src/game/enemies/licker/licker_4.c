/* BOTH GAMES | game > enemies > licker > licker_4.c */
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
extern EnemySet D_0071A030[];
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(Thing *t, s32 motion);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(Thing *t, s32 a);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t, s32 a);
void select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(Thing *t);
s32 Thing_PickTarget(); /* match: no prototype, as tick_spin_in_place leaves the range out */
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(Thing *t, s32 motion, f32 start);
s16 S16_ClampAbs(s16 v, s16 lim);

/* Stands with motion 6 for 300 frames, then clears its enemy set's state byte, tells the others and starts action 1. */
void tick_wait_then_reset(Thing *t) {
    t->unk54A |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unkE = 300 / D_0023BF7C;
        break;
    case 1:
        if (--t->unkE < 0) {
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
            D_0071A030[t->set].unk2A = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Walks (motion 0xA or 0xB) and turns towards its target until the timer ends. */
void tick_motion_select_turn(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xA, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xB, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->unkBD8, t->unkBDA);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1][0]);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Turns its back on the target (motion 0xC or 0xD), then goes on to step 0xB when the timer ends or it faces away. */
void tick_turn_to_target(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xD, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xC, 0.0f);
        }
        t->unk9A = D_0023BF7C * 585;
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0 || t->unkBD8 > 0x7000 || t->unkBD8 < -0x7000) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0xB);
        } else {
            t->rot[1] += S16_ClampAbs((s16)(u16)(t->unkBD8 + 0x8000), t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Turns on the spot to the side act[3] gives until the timer ends, then idles, unless a target comes within 250. */
void tick_spin_in_place(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            t->unk9A = D_0023BF7C * 585;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xC, 0.0f);
        } else {
            t->unk9A = D_0023BF7C * -585;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xD, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (--t->unkE < 0) {
            select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t, 0xFA);
        } else {
            if (Thing_PickTarget(t)) {
                select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(t);
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_f2.c. */
/* Fades a dead enemy out over a second, then sets its enemy set's state byte to 2, tells the others and enters
   action 5 step 1. */
void fade_out_hidden_actor(Thing *t) {
    s16 frames;
    u8 level;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        frames = 60 / D_0023BF7C;
        FIELD(t, s16, 0xC) = frames;
        t->unkE = frames;
        break;
    case 1:
        if (--t->unkE <= 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 5, 1);
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 2;
            D_0071A030[t->set].unk2A = 2;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        } else {
            level = t->unkE * 255 / FIELD(t, s16, 0xC);
            t->color[3] = t->color[0] = t->color[1] = t->color[2] = level;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 0.0f);
}

/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_15_f2.c. */
/* Stays hidden until its enemy set's signal byte is set, shows motion 6 for a number of seconds, tells the others
   and hides again. */
void tick_hidden_signal(Thing *t) {
    t->unk54A |= 5;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unkBA3 = 0;
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->visible = 1;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 6, 0.0f);
            activate_actor_animation_track_banks(t);
            t->unkE = t->unkBAC[5] * 60 / D_0023BF7C;
        }
        break;
    case 2:
        if (--t->unkE < 0) {
            t->act[2]++;
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 6;
            D_0071A030[t->set].unk2A = 6;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    }
}
