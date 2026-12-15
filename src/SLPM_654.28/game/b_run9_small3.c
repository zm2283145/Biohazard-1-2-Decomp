/* GAME.BIN (File 1 only): hidden-actor and landing sequences from 0x66F7D0 to 0x696620, run 9 */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_0023BF7C;
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;
extern Row60 D_0071A071[];
extern Row60 D_0071A05E[];
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a, s16 secs, s32 set);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
extern u8 D_0071A074[];
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 a, s32 b);

/* Hidden-actor wait (act[2] 0 to 4): waits for its record row and the row's seconds, then plays motions 0x56 and
   0x24 with the hidden flag cleared and enters state 4/0xC. */
void func_006705B0(Thing *t) {
    s16 secs;
    u8 set;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            set = t->set;
            secs = D_0071A071[set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1, secs, set);
        }
        break;
    case 2:
        t->unkC94 &= ~8;
        if (--t->unkE <= 0) {
            t->act[2]++;
            func_00678E60(t, 0x56, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 3:
        t->unkC94 &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            func_00678E60(t, 0x24, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 4:
        t->unkC94 &= ~8;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
        }
        break;
    }
}

/* Like the motion 0 version but starting with motion 1; it ends by routing the actor to its category's control
   handler. */
void hide_motion_one_until_triggered_delay(Thing *t) {
    s16 secs;
    u8 set;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        func_00678E60(t, 1, 0);
        break;
    case 1:
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            t->visible = 1;
            set = t->set;
            secs = D_0071A071[set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1, secs, set);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->unkE = FIELD(t, u8, 0xBB1) * 0xA;
            func_00678E60(t, 8, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
        break;
    }
}

/* Hides the actor until its record row is set and the row's seconds pass, then plays motion 0xA for four cycles and
   enters state 4/0xC. */
void hide_until_roster_trigger_delay(Thing *t) {
    s16 secs;
    u8 set;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            set = t->set;
            secs = D_0071A071[set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1, secs, set);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->unkE = 4;
            t->visible = 1;
            func_00678E60(t, 0xA, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (--t->unkE <= 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
            }
        }
        break;
    }
}

/* Keeps the actor hidden until its record row is set and the row's seconds pass, then shows it and routes to the
   initial authority bank. */
void force_hidden_actor_until_triggered_delay(Thing *t) {
    s16 secs;
    u8 set;

    t->visible = 0;
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            set = t->set;
            secs = D_0071A071[set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0, secs, set);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->visible = 1;
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
        break;
    }
}

/* Hidden-actor wait with motion 0 (act[2] 0 to 3): hides the actor until its record row is set, waits the row's
   seconds, shows it playing motion 8 for byte +0xBB1 times 10 frames, then saves the state and routes to the
   initial authority bank. */
void hide_motion_zero_until_trigger_delay(Thing *t) {
    s16 secs;
    u8 set;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unkBA3 = 0;
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            set = t->set;
            secs = D_0071A071[set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1, secs, set);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->unkE = FIELD(t, u8, 0xBB1) * 0xA;
            func_00678E60(t, 8, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
        break;
    }
}

/* Four-step motion sequence (act[2] 0 to 3): plays motions 0x12, 0x13 and 0x16 in turn, then saves the state and
   re-enters state 4 by the slot flag. */
void func_00696620(Thing *t) {
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    t->unkC94 |= 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x12, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x16, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (D_0071A074[t->set * 0x60] == 1) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 2);
                break;
            }
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 0);
        }
        break;
    }
}
