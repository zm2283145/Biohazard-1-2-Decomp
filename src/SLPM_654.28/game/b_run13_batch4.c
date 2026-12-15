/* GAME.BIN (File 1 only): the state choosers and steps of the 0x676000 to 0x678000 actor group. */

#include "common.h"
#include "thing.h"
#include "object.h"

typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60B;

/* The route step table of an actor that walks between marked points: the point it heads for. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad[2];
} StepRow;

/* The counters and routing bytes of a roster actor. */
typedef struct {
    u8 pad0[0xBAF];
    u8 unkBAF; /* 0xBAF */
    u8 padBB0[0xD58 - 0xBB0];
    s8 unkD58; /* 0xD58 */
    u8 padD59[0xD5B - 0xD59];
    s8 unkD5B; /* 0xD5B */
} RouteView;

typedef struct {
    u8 pad0[0xD58];
    s8 steps; /* 0xD58 */
} StepsView;

typedef struct {
    u8 pad0[0xC];
    s16 wait; /* 0x0C */
    u8 padE[0x16C - 0xE];
    u8 unk16C; /* 0x16C */
} V69D250;

typedef struct {
    f32 speed;
    f32 col1;
    f32 unk8;
} SpeedRow;

extern Row60B D_0071A069[];
extern StepRow *D_0023AD68[2];

extern SpeedRow D_006F4DC0[];
extern u8 D_0023BF7C;
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);
void choose_actor_6d_random_primary_one_substate_candidate(Thing *t);
s32 steer_actor_6d_away_from_projected_alignment_surface_candidate(Thing *t);
s32 test_forward_trace_clear(Thing *t);
extern u8 D_0023BF7C;
extern u8 D_003065D5[16];
extern s32 D_00306620[16];
extern u16 D_003065E6[16];
extern u8 D_0048C00C[];
extern char D_0070D9E0[];
extern char D_0070DA10[];
void func_003478F0(void);
s32 gfx_decode_image_dispatch(char *name, void *buf, s32 flags, s32 size);
s32 func_006A5A30(void);
s32 setup_image_packet_buffers(s32 a, s32 buf, s32 count, u16 tbp);
s32 setup_file_image_packet_buffers(s32 a, s32 buf, s32 b, s32 tbp);
extern u8 D_00720AA0[];
void *memset(void *p, s32 c, u32 n);
f32 func_00341860(f32 x);
s32 Thing_Notices(f32 range, Thing *t, Thing *target, s32 flags, u8 kind);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
extern u16 D_003065AA[];

/* Plays motion 8 (timed, or skipped when the three room flags are all 1) and then motion 0x68 on a hidden roster actor, then hands it to state 4, step 0xC. */
void advance_actor_timed_motion8_then68_sequence_with_room_specific_skip_candidate(Thing *t) {
    StepsView *v = (StepsView *)t;
    s16 wait;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        if (D_003065AA[0] == 1 && D_003065AA[1] == 1 && D_003065AA[2] == 1) {
            t->act[2] = 2;
            func_00679370(t, 8, 0);
        } else {
            t->unkE = 180 / D_0023BF7C;
            func_00679370(t, 8, 0);
            activate_actor_animation_track_banks(t);
        }
        if (t->unk4 == 1) {
            v->steps = 0;
            D_0071A069[t->set].v = 0;
        }
        t->unkC37 = 0;
        reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        wait = t->unkE - 1;
        t->unkE = wait;
        if (wait <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 0x68, 0);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
        }
        break;
    }
}

/* Plays motions 0x36, 8 and 0x68 in turn on a hidden roster actor and then hands it to state 4, step 0xC. */
void play_motion_chain_36_8_68(Thing *t) {
    StepsView *v = (StepsView *)t;

    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        func_00679370(t, 0x36, 0);
        if (t->unk4 == 1) {
            v->steps = 0;
            D_0071A069[t->set].v = 0;
        }
        t->unkC37 = 0;
        reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 8, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            func_00678E60(t, 0x68, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 0xC);
        }
        break;
    }
}

/* Category four control: when the admission test and a sight check pass it enters state 2, otherwise it picks a state from how far the target is. */
void choose_category_four_state(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;
    f32 dist;

    if (target != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0 &&
            Thing_Notices(150.0f, t, target, 0x10000, t->unkD55) != 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0xC);
            return;
        }
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        dist = func_00341860(dx * dx + dz * dz);
        if (target != NULL && t->unkBF8[(u8)t->unkC25][t->unkC26] >= 0xFA0) {
            if (!(dist <= 150.0f)) {
                t->act[0] = 1;
                t->act[1] = 4;
            } else {
                t->act[0] = 1;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
        publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
    }
}

/* Category five control: picks the next state from how far the target is, unless the admission tests take over. */
void choose_category_five_state(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;
    f32 dist;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 ||
        select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        dist = func_00341860(dx * dx + dz * dz);
        if (target != NULL && t->unkBF8[(u8)t->unkC25][t->unkC26] >= 0xFA0) {
            if (!(dist <= 150.0f)) {
                t->act[0] = 1;
                t->act[1] = 4;
            } else {
                t->act[0] = 1;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
        publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
    }
}

/* Picks the next state from the distance to the target (state 0x19 when the actor has little left to lose). */
void choose_state_by_target_distance(Thing *t) {
    Thing *target = t->target;
    f32 dx;
    f32 dz;

    if (target == NULL) {
        return;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 0xFA0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x19);
        return;
    }
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 ||
        select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        if (!(func_00341860(dx * dx + dz * dz) <= 150.0f)) {
            t->act[0] = 1;
            t->act[1] = 0x1B;
        } else {
            t->act[0] = 1;
            t->act[1] = 0x1C;
        }
        func_006782F0(t);
        publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
    }
}

/* Picks the next state for an actor on a marked route: head for the next route point when it is far, else by target distance. */
void func_00677880(Thing *t) {
    RouteView *v = (RouteView *)t;
    Thing *target = t->target;
    StepRow *row;
    f32 dx;
    f32 dz;
    f32 dist;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 ||
        select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        if (v->unkD5B != 0) {
            /* match: the row address is table + index * 10 with the table first; &D[a][b] adds them the other way. */
            row = (StepRow *)((s32)D_0023AD68[v->unkD58] + v->unkBAF * 10);
            dx = row->x - t->pos[0];
            dz = row->z - t->pos[2];
            if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
                t->act[0] = 1;
                t->act[1] = 0x16;
            } else {
                t->act[0] = 1;
                t->act[1] = 0x15;
            }
        } else {
            dx = target->pos[0] - t->pos[0];
            dz = target->pos[2] - t->pos[2];
            dist = func_00341860(dx * dx + dz * dz);
            if (target != NULL && t->unkBF8[(u8)t->unkC25][t->unkC26] >= 0xFA0) {
                if (!(dist <= 150.0f)) {
                    t->act[0] = 1;
                    t->act[1] = 4;
                } else {
                    t->act[0] = 1;
                    t->act[1] = 6;
                }
            } else {
                t->act[0] = 1;
                t->act[1] = 0xA;
            }
        }
        func_006782F0(t);
        publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
    }
}

/* Standing state of the 0x6D actor: starts motion 1 and a wait, then each frame picks a new substate when its timer
   runs out, a peer interaction when a target is in range, a turn when the wait ends, or steers off a blocked line. */
void func_0069D250(Thing *t) {
    V69D250 *v = (V69D250 *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        v->wait = 0xA / D_0023BF7C;
        break;
    case 1:
        if (--t->unkE < 0) {
            choose_actor_6d_random_primary_one_substate_candidate(t);
        } else if (t->unk12 == 0 && Thing_PickTarget(t, 0xFA) != 0) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        } else if (t->unkBA3 == 0 && --v->wait < 0 && v->unk16C != 0) {
            save_actor_6d_state_and_initialize_requested_action_candidate(t, 1, 2);
        } else if (test_forward_trace_clear(t) != 0) {
            save_actor_6d_state_and_initialize_requested_action_candidate(t, 1, 6);
        } else {
            steer_actor_6d_away_from_projected_alignment_surface_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        break;
    }
}

/* Loads the map screen's two background images and their palettes once (into the buffer past the map file), then
   builds the files screen's textures. */
s32 func_006A5BA0(void) {
    s32 buf;

    func_003478F0();
    if (D_003065D5[0] != 1) {
        return 0;
    }
    if (D_00306620[0] == 0) {
        return 0;
    }
    buf = (D_00306620[0] + 0x3F) / 64 * 64;
    memset(&D_00720AA0, 0, 0xD4);
    if (D_0048C00C[0] == 0) {
        gfx_decode_image_dispatch(D_0070D9E0, (void *)buf, 1, 0);
    }
    buf = setup_image_packet_buffers(0, buf, 0x28, D_003065E6[0]);
    if (D_0048C00C[0] == 0) {
        gfx_decode_image_dispatch(D_0070DA10, (void *)buf, 1, 0);
    }
    setup_file_image_packet_buffers(0, buf, 1, D_003065E6[0] + 0x600);
    D_0048C00C[0] = 1;
    return func_006A5A30();
}
