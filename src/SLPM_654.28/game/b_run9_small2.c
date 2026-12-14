/* GAME.BIN (File 1 only): actor ticks and helpers from 0x656D70 to 0x6D1360, run 9 */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern f32 D_0023BF20;
u8 Nav_NeighbourToward(u8 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
void func_00658760(Thing *t, s32 motion, s8 mode, f32 a, f32 b);
void select_actor_state_one_pattern_with_health_weighted_rejection(Thing *t);
void func_00658520(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern u8 D_0071A075[];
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
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(void);
extern u8 D_0023BF7C;
typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;
extern Row60 D_0071A05E[];
extern Row60 D_0071A071[];
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a, s16 secs, s32 set);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
extern u8 D_0071A074[];
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 a, s32 b);
extern f32 D_00239E5C;
typedef struct {
    u8 pad0[0xD28];
    f32 floor;
} FloorView;
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(Thing *t, f32 *v);
extern u32 D_0048AD90[];
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 id, Thing *t);
void EvFlag_PutAsOurs(s32 flag, s32 v);
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(f32 a, s32 b, s32 c, s16 d);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);
extern s16 D_0070951C[];
extern Thing *D_0023C028;
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void func_006D36F0(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006D3980(Thing *t);

/* Idle tick with route-node steering: at act[2] 0xFF it takes the node neighbour toward its target; at 1 it plays
   the animation and hands over to the state-one pattern chooser or to func_00658520. */
void func_00656D70(Thing *t) {
    u8 *target = t->target;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC9B = Nav_NeighbourToward(target + 0x38, t->pos, t->unkC9A, 0, t->unkB9D, t->rot[1]);
        t->unkC36 = 0x41;
    case 0:
        t->act[2] = 1;
        t->parts[33] = 0;
        func_00658760(t, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            t->parts[33] |= 1;
            if (t->act[0] == 1) {
                select_actor_state_one_pattern_with_health_weighted_rejection(t);
            } else {
                func_00658520(t);
            }
        }
        break;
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
            reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880();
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

/* Wait step (act[2] 0 to 2): keeps the actor hidden until its record row is set, waits the row's number of seconds,
   then enters state 2/0xB. */
void func_00673430(Thing *t) {
    s16 secs;
    u8 set;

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
            set = t->set;
            secs = D_0071A071[set].v;
            t->unkE = secs * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1, secs, set);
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

/* Landing sequence (act[2] 0 to 3), like func_00696450 but with a floor offset from D_00239E5C: jumps, lands on the
   floor height at +0xD28, then re-enters state 4 by hp and slot flag. */
void func_00696270(Thing *t) {
    FloorView *fv = (FloorView *)t;

    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 3;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x11, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x10, 18.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(D_00239E5C + fv->floor < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = D_00239E5C + fv->floor;
            t->unkBA3 = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
        }
        if (!(fv->floor < t->pos[1])) {
            t->pos[1] = fv->floor;
            return;
        }
        break;
    case 3:
        t->unkBA5 = 0;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 1);
                break;
            }
            if (D_0071A074[t->set * 0x60] == 1) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 2);
                break;
            }
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 0);
        }
        break;
    }
}

/* Landing sequence (act[2] 0 to 3): starts a jump motion, reflects the yaw, lands on the floor height at +0x170,
   then saves the state and re-enters state 4 by hp and slot flag. */
void func_00696450(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 4, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->unkBA5 = 1;
            t->unkBA3 = 3;
            reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(t, (f32 *)&FIELD(t, f32, 0xD00));
            t->unkD0 = -5.0f;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x10, 18.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->pos[1] <= t->unk170) {
            t->act[2]++;
            t->pos[1] = t->unk170;
            t->unkBA3 = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 1);
                break;
            }
            if (D_0071A074[t->set * 0x60] == 1) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 2);
                break;
            }
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 0);
        }
        break;
    }
}

/* Puts the actor at the fixed position and heading of scenarios 0x51, 0x53, 0x56 and 0x5B (two of them by an event
   flag word) and returns 0 or 1; any other scenario dispatches the interaction update and returns 2. */
s32 func_006C3770(Thing *t, u8 id) {
    switch (t->scenario) {
    case 0x51:
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 9168.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x53:
        if (D_0048AD90[1] & 0x40000000) {
            t->pos[0] = 6945.0f;
            t->pos[1] = 0.0f;
            t->pos[2] = 8954.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 8918.0f;
        t->rot[1] = 0;
        return 1;
    case 0x56:
        t->pos[0] = 8429.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 8156.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x5B:
        if (D_0048AD90[3] & 0x1000) {
            t->pos[0] = 8429.0f;
            t->pos[1] = 400.0f;
            t->pos[2] = 8043.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 8428.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 7985.0f;
        t->rot[1] = 0;
        return 1;
    default:
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (u8)(id - 0x10), t);
        return 2;
    }
}

/* Timed event tick (act[2] 0 to 2): after motion frame 26 it sets the scenario's event flag (0x53: 0x3E, 0x5B:
   0x6C) and queues a camera task, then waits and calls func_006C4410 and func_006050D0. */
void func_006C3940(Thing *t) {
    switch (t->act[2]) {
    case 0:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 26.0f)) {
            t->act[2]++;
            switch (t->scenario) {
            case 0x53:
                EvFlag_PutAsOurs(0x3E, 1);
                queue_camera_mode_five_task_parameters_and_clear_phase_candidate(2.0f, 0, 0, 0x1E / D_0023BF7C);
                break;
            case 0x5B:
                EvFlag_PutAsOurs(0x6C, 1);
                queue_camera_mode_five_task_parameters_and_clear_phase_candidate(2.0f, 0, 0, 0x1E / D_0023BF7C);
                break;
            }
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (FIELD(t, s8, 0x1F1) & 0x40) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = 0x78 / D_0023BF7C;
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--FIELD(t, s16, 0xC) <= 0) {
            func_006C4410(t);
            func_006050D0(t);
        }
        break;
    }
}

/* Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x19/0x1A by the current frame and act[1], waits for the
   animation and the view check, then hands over to func_006D3980. */
void func_006D1360(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 2;
        if (D_0070951C[0] != FIELD(t, u16, 0x1F2)) {
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            func_006D36F0(t, 5, 0, 0.0f, 5.0f);
            t->parts[33] |= 1;
        }
        t->unkC36 = 0x3C;
        break;
    case 0:
        t->act[2] = 2;
        if (D_0070951C[0] != FIELD(t, u16, 0x1F2)) {
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
            break;
        }
        t->act[2] = 1;
        func_006D36F0(t, 5, 0, 0.0f, 5.0f);
        t->parts[33] |= 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            func_006D36F0(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (Thing_IsInView(t, D_0023C028->pos, 0x1554)) {
            t->act[2] = 2;
            FIELD(t, s16, 0xC) = -1;
        }
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            func_006D3980(t);
        }
        break;
    }
}
