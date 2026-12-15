/* FILE 1 ONLY | game > enemies > zombie > zombie_15_f1.c */
/* Zombie (type 1). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

s32 func_00346C50(const f32 *a, const f32 *b);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);

extern f32 D_006F4DC4[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 restart);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 step);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);

/* The wait at 0xC and the goal at 0xC44, which thing.h has as bytes. */
typedef struct {
    u8 pad0[0xC];
    s16 wait;
    u8 padE[0xC44 - 0xE];
    f32 goal[3];
} ChaseView;
extern u8 D_00386310[];
typedef struct {
    s32 v;
    u8 pad[0x5C];
} Row60W;
extern Row60W D_0071A040[];
extern Row60W D_0071A044[];
extern Row60W D_0071A048[];
void func_006050D0(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(Thing *t);
extern u8 D_0023BF7C;
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;
extern Row60 D_0071A05E[];
extern Row60 D_0071A071[];
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60 D_0071A054[];
extern Row60 D_0071A073[];
extern Row60S D_0071A06E[];
void activate_actor_animation_track_banks(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);

/* Moves the actor five units toward a goal on the ground plane, unless it is already within the threshold. */
void step_actor_five_units_toward_horizontal(Thing *t, f32 *goal, f32 threshold) {
    f32 dx;
    f32 dz;
    s16 angle;

    dx = goal[0] - t->pos[0];
    dz = goal[2] - t->pos[2];
    if (!(func_00341860(dx * dx + dz * dz) < threshold)) {
        angle = func_00346C50(t->pos, goal);
        t->pos[0] += 5.0f * func_003400C0(angle);
        t->pos[2] += 5.0f * func_00340100(angle);
    }
}

/* Chases the goal while turning toward it, then picks the action 1 sub-action that follows from the 0x800 flag and the
   actor's direction (0xD45), or hands the actor on when its wait ends. */
void tick_profile_rate_target_chase_and_select_direction_or_timeout_state(Thing *t) {
    ChaseView *v = (ChaseView *)t;

    tick_actor_animation_tracks_candidate(t, D_006F4DC4[t->unkBA1 * 3]);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, v->goal, t->unkBDA / 4);
    if (v->wait <= 0) {
        if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0 &&
            select_actor_height_and_related_flag_action_transition_candidate(t) != 0) {
            return;
        }
    } else {
        if (--v->wait <= 0) {
            v->wait = 0;
        }
    }
    if (!(t->unkC94 & 0x800)) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
    } else if (t->unkD45 == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 7);
    } else if (t->unkD45 == -1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 8);
    } else {
        if (--t->unkE <= 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* Reappearance tick (act[2] 0, 1, 5): parks the actor at its row's stored position, then, when the room owner
   allows and the slot is free, refills hp, shows it and enters state 1 with the saved action 0x18. */
void func_0066EE30(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    D_0071A075[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        t->visible = 0;
        func_006050D0(t);
        func_00678E60(t, 0, 0);
        t->pos[0] = D_0071A040[t->set].v;
        t->pos[1] = D_0071A044[t->set].v;
        t->pos[2] = D_0071A048[t->set].v;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
            if (D_00386310[t->set] == 0xFF) {
                D_0071A075[t->set * 0x60] = 0;
                t->hp = t->maxHp;
                t->visible = 1;
                t->unkC2E = 0;
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x18);
            }
        }
        break;
    case 5:
        t->act[2] = 1;
        t->visible = 0;
        break;
    }
}

/* Fade-out tick (act[2] 0 to 3 and 5): starts motion 0x33, counts 20 frames, then lowers the colour bytes by 8 per
   frame until zero and hides the actor. */
void func_0066EFE0(Thing *t) {
    u8 c;

    t->unk54A = 4;
    t->unkC94 |= 0x201;
    t->unk32 = 0xFF;
    t->unkC94 |= 8;
    D_0071A075[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x14;
        func_006050D0(t);
        func_00678E60(t, 0x33, 0);
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++;
            t->visible = 0;
            reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(t);
        } else {
            t->color[0] -= 8;
        }
        c = t->color[0];
        t->color[2] = c;
        t->color[1] = c;
        t->color[3] = c;
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    case 5:
        t->act[2] = 3;
        t->visible = 0;
        func_00678E60(t, 0x33, 0);
        break;
    }
}

/* Hidden-actor wait (act[2] 0 to 2): copies the record's row values, keeps the actor hidden until its row is set,
   waits the row's seconds, then saves the state and enters state 7/6. */
void func_0066F7D0(Thing *t) {
    s16 secs;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
        t->visible = 0;
        D_0071A054[t->set].v = D_0071A073[t->set].v;
        D_0071A06E[t->set].v = D_0071A071[t->set].v % 8;
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->visible = 0;
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            secs = D_0071A071[t->set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 6);
        }
        break;
    }
}

/* Hidden-actor wait (act[2] 0 to 4): waits for its record row and the row's seconds, then plays motions 0x56 and
   0x24 with the hidden flag cleared and enters state 4/0xC. */
void func_006705B0(Thing *t) {
    s16 secs;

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
            secs = D_0071A071[t->set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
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
            secs = D_0071A071[t->set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->unkE = t->unkBAC[5] * 0xA;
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

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            secs = D_0071A071[t->set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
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
            secs = D_0071A071[t->set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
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

/* Hides the actor until its record row is set and the row's seconds pass, then plays motion 0x36 and motion 0x68
   and enters state 4/0xC. */
void hide_for_triggered_delay_then_motion_36(Thing *t) {
    s16 secs;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            secs = D_0071A071[t->set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->visible = 1;
            func_00678E60(t, 0x36, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            func_00678E60(t, 0x68, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
        }
        break;
    }
}

/* Hidden-actor wait with motion 0 (act[2] 0 to 3): hides the actor until its record row is set, waits the row's
   seconds, shows it playing motion 8 for byte +0xBB1 times 10 frames, then saves the state and routes to the
   initial authority bank. */
void hide_motion_zero_until_trigger_delay(Thing *t) {
    s16 secs;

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
            secs = D_0071A071[t->set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->unkE = t->unkBAC[5] * 0xA;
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

/* Wait step (act[2] 0 to 2): keeps the actor hidden until its record row is set, waits the row's number of seconds,
   then enters state 2/0xB. */
void func_00673430(Thing *t) {
    s16 secs;

    t->unk54A = 0xD;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++;
    case 1:
        t->visible = 0;
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            secs = D_0071A071[t->set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            t->visible = 1;
            t->act[0] = 2;
            t->act[1] = 0xB;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
