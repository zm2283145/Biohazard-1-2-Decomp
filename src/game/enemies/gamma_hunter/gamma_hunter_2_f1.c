/* FILE 1 ONLY | game > enemies > gamma hunter > gamma_hunter_2_f1.c */
/* GAME.BIN: enemies lying and getting up, the characters' action 5 (breaking free by mashing buttons), request jobs,
   control checks and item services. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"

extern u8 D_386310[];
extern EnemySet D_0071A030[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(Thing *t, s32 motion, f32 start);
void set_actor_family_primary_substate_and_reinitialize_phase_timer(Thing *t, s32 a, s32 b);
void choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void func_006050D0(Thing *t);
void func_0057E760(Thing *t, s32 a);

/* Gets up with motion 0x2E: a knocked-out enemy gets its full health back and its knock-down counter and set flags
   are cleared; at the end it chooses its next state. Past frame 80 func_0057E760 is told so with 2. */
void primary_four_state1_descriptor2e_restore_health_and_record_flags_candidate(Thing *t) {
    s32 r = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x2C) {
            t->rot[1] += -0x8000;
        }
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x2E, 0.0f);
        D_386310[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        } else if (!(t->layers[0].unk0 <= 80.0f)) {
            r = 2;
        }
        break;
    }
    func_0057E760(t, r);
}

/* Falls for good with motion 0x2D, health 0, then goes to action 4, step 0. */
void primary_four_state2_zero_health_and_descriptor2d_candidate(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        if (t->unk520 == 0x25 || t->unk520 == 0x2A) {
            t->rot[1] += -0x8000;
        }
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x2D, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 0);
        }
        break;
    }
    func_0057E760(t, 0);
}

/* Lies in motion 0x2F until its wait is over and then gets up (action 4, step 4). Without a wait it is out: health
   0, until its set's timer (D_00386310) is off. */
void primary_four_state3_descriptor2f_countdown_candidate(Thing *t) {
    s16 n;

    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x2F, 0.0f);
        activate_actor_animation_track_banks(t);
        func_006050D0(t);
        if (t->unkE < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 4);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (D_386310[t->set] == 0xFF) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 4);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x2F, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
    func_0057E760(t, 0);
}

/* Gets up with motion 0x31, the same way as from motion 0x2E. */
void primary_four_state4_descriptor31_restore_health_and_flags_candidate(Thing *t) {
    s32 r = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x31, 0.0f);
        D_386310[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        } else if (!(t->layers[0].unk0 <= 80.0f)) {
            r = 2;
        }
        break;
    }
    func_0057E760(t, r);
}

/* Lies in motion 0x32, the same way as in 0x2F, and then goes to action 4, step 7. */
void primary_four_state6_descriptor32_countdown_without_contact_posthelper_candidate(Thing *t) {
    s16 n;

    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unk520 == 0x28) {
            t->rot[1] += -0x8000;
        }
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x32, 0.0f);
        activate_actor_animation_track_banks(t);
        func_006050D0(t);
        if (t->unkE < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 7);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (D_386310[t->set] == 0xFF) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 7);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x32, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Gets up with motion 0x34, health and counters restored, then chooses its next state. */
void primary_four_state7_descriptor34_restore_health_and_flags_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x34, 0.0f);
        D_386310[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        }
        break;
    }
}
