/* GAME.BIN (File 1 only): glued actor bodies from 0x66E160 to 0x6C2B40, run 9 */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

extern u8 D_0071A075[];
extern u8 D_00386310[];
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60S D_0071A04E[];
extern u8 D_0023BF7C;
void func_006050D0(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);
void activate_actor_animation_track_banks(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 a);
u16 func_001ADEF0(s32 n);
extern f32 D_00239E18;
extern u8 D_0071A054[];
extern Row60S D_0071A06E[];
extern s16 D_006E56E0[];
void create_three_model_works(Thing *t, s32 a);
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 id, Thing *t);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 id);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 model);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
void flvecRotY(f32 angle, f32 *v);
typedef struct {
    u8 pad0[0xAB8];
    u8 active;
    u8 kind;
    u8 padABA;
    u8 arg;
    Vec3 saved;
    s32 savedYaw;
} SavedView;
void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Zone_Trigger(f32 r, f32 *pos, Thing *t, s32 kind);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(s32 id, u8 *bank, u8 *out, u8 *unused);
s32 resolve_interaction_pose_through_two_id_banks_candidate(s32 id, Thing *t, Vec3 *pos, s32 *yaw, s32 z);
extern s16 D_006FC5D4[];
extern s32 D_0048BF78[];
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s32 a);
void set_actor_6ce_descriptor_after_track_count_scan_candidate(f32 f, Thing *t, s32 a, s32 b, s32 c);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
void reset_actor_6ce_route_shape(Thing *t);
typedef struct {
    u8 pad0[0xCE4];
    s16 wait;
} TimerView;
extern s16 D_0023B2F8[4];
extern u8 D_0023BFF8;
extern f32 D_0023BFEC;
extern f32 D_0023BFE8;
extern f32 D_0023BFE4;
s32 Thing_PickTarget(Thing *t, s32 range);
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void func_006C4640(Thing *t);
u32 func_006C21E0(Thing *t);
void or_primary_animation_track_flags_82(Thing *t);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 func_006C4850(u16 scenario, f32 *pos);
u8 flGetHierarchySI(f32 *pos, s32 idx);
void Nav_GetNodePos(f32 *out, u8 node);
u8 Nav_RandomNeighbour(f32 *out, f32 *pos, s8 from, s32 a);
void func_006C4410(Thing *t);
s32 func_006C4EE0(Thing *t);
f32 func_00341860(f32 v);
s16 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, void *pos, s32 a, u16 view, s8 frames);
typedef struct {
    u8 pad0[0x115];
    u8 flags;
    u8 pad116[0xC44 - 0x116];
    Vec3 goal;
} GoalFlagsView;
extern s16 D_00707EA6[];
extern s16 D_0023C000;
extern void *D_0023BFF4;
extern DrawObjFull D_00476DD0[];
s8 resolve_next_route_edge_pose(Thing *t, u8 *id, s32 *yaw, Vec3 *pos);
u8 resolve_actor_route_goal_with_trace(Thing *t, Vec3 *goal, Vec3 *from, f32 *pos);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
s32 func_006C0950(Thing *t);
void func_006C4730(Thing *t, s32 a, s32 b);
typedef struct {
    u8 pad0[0xABC];
    Vec3 saved;
    s32 savedYaw;
    s32 padACC;
    u8 link;
} LinkView;
typedef struct {
    u8 pad0[0xC44];
    Vec3 goal;
} GoalView;

/* Actor tick (act[2] = 0 to 6): starts the motion, counts its timers down (re-entering state 4 once the room owner
   allows it) and, at step 3, refills hp and restores the saved state. */
void func_0066E160(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    D_0071A075[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 2;
        func_006050D0(t);
        if (t->act[3] != 0) {
            func_00678E60(t, 0x32, 0);
        } else {
            func_00679370(t, 0x32, 0);
        }
        activate_actor_animation_track_banks(t);
        if (t->hp <= 0) {
            t->act[2] = 3;
        }
        break;
    case 1:
        if (t->unkE >= 0) {
            t->unkE--;
        }
        if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) && t->unkE < 0) {
            D_0071A075[t->set * 0x60] = 0;
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 1);
        } else {
            if (--FIELD(t, s16, 0xC) < 0) {
                t->act[2] = 2;
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        return;
    case 2:
        if (t->unkE >= 0) {
            t->unkE--;
        }
        if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
            if (t->unkE < 0) {
                D_0071A075[t->set * 0x60] = 0;
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 1);
                break;
            }
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2] = 1;
            FIELD(t, s16, 0xC) = (func_001ADEF0(1) % 120 + 0x3C) / D_0023BF7C;
        }
        break;
    case 3:
        if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
            if (D_00386310[t->set] == 0xFF) {
                D_0071A075[t->set * 0x60] = 0;
                t->hp = D_0071A04E[t->set].v;
                t->unkBE8[0] = t->act[0];
                t->unkBE8[1] = t->act[1];
                t->act[0] = 4;
                t->act[1] = 1;
                t->act[2] = 0;
                func_006782F0(t);
                publish_actor_category_dependent_c36_event_selector_candidate(t, 3);
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 5:
        t->act[2] = 3;
        func_00678E60(t, 0x32, 0);
        t->unkBA3 = 2;
        break;
    case 6:
        t->act[2] = 1;
        t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
        FIELD(t, s16, 0xC) = (func_001ADEF0(1) % 120 + 0x3C) / D_0023BF7C;
        func_00678E60(t, 0x32, 0);
        t->unkBA3 = 2;
        break;
    }
}

/* Start of a scene-interaction actor: places it at its saved position (plus a random sideways offset), then picks
   its action step (act[2]) from the pending request kind at +0xAB9. */
void func_00675020(Thing *t) {
    SavedView *v = (SavedView *)t;
    Vec3 off;
    s32 id;

    t->visible = 1;
    t->shadow = 0;
    if (D_0071A075[t->set * 0x60] & 8) {
        create_three_model_works(t, 3);
    }
    v->active = 0;
    v->kind = 0;
    id = D_0071A054[t->set * 0x60];
    dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, id, t);
    t->rot[1] = v->savedYaw;
    *(Vec3 *)t->pos = v->saved;
    off.x = (f32)(func_001ADEF0(1) % 60 - 0x1E);
    off.z = 0.0f;
    off.y = 0.0f;
    flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x);
    t->pos[0] += off.x;
    t->pos[2] += off.z;
    FIELD(t, Vec3, 0xD48) = *(Vec3 *)t->pos;
    if (v->active != 0) {
        switch (v->kind) {
        default:
            return;
        case 0:
            break;
        case 7:
            t->act[2] = 1;
            t->shadow = 1;
            FIELD(t, u8, 0xD7A) = 1;
            t->unkE = D_006E56E0[D_0071A06E[t->set].v];
            func_00678E60(t, 8, 0);
            activate_actor_animation_track_banks(t);
            choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, id);
            break;
        case 0x1A:
        case 0x29:
            switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(id)) {
            case 1:
            case 6:
                t->act[2] = 1;
                t->shadow = 1;
                FIELD(t, u8, 0xD7A) = 1;
                t->unkE = D_006E56E0[D_0071A06E[t->set].v];
                func_00678E60(t, 8, 0);
                activate_actor_animation_track_banks(t);
                choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, id);
                break;
            case 5:
                t->act[2] = 2;
                func_00678E60(t, 0, 0);
                activate_actor_animation_track_banks(t);
                break;
            case 4:
                t->act[2] = 3;
                FIELD(t, u8, 0xD7A) = 1;
                t->unkE = 0x1E;
                select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, v->arg);
                func_00678E60(t, 0, 0);
                activate_actor_animation_track_banks(t);
                break;
            default:
                t->act[2] = 4;
                func_00678E60(t, 0x57, 0);
                break;
            }
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            t->act[2] = 4;
            func_00678E60(t, 0x57, 0);
            break;
        }
    }
}

/* Start of a linked scene-interaction actor: like func_00675020 but first resolves the linked endpoint (bank and
   id) and, for bank 0, triggers a zone 60 units ahead of the pose. */
void func_00675D40(Thing *t) {
    SavedView *v = (SavedView *)t;
    u8 bank;
    u8 unused1;
    u8 unused2;
    Vec3 pt;
    Vec3 rot;
    Vec3 off;
    s32 id;

    t->visible = 1;
    t->shadow = 0;
    id = D_0071A054[t->set * 0x60];
    if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(id, &bank, &unused1, &unused2)) {
        if (bank != 0) {
            dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, id, t);
            t->rot[1] = v->savedYaw;
            *(Vec3 *)t->pos = v->saved;
        } else {
            if (resolve_interaction_pose_through_two_id_banks_candidate(id, t, &v->saved, &v->savedYaw, 0) == 0) {
                return;
            }
            t->rot[1] = v->savedYaw;
            *(Vec3 *)t->pos = v->saved;
            pt.x = 0.0f;
            pt.y = 0.0f;
            pt.z = 60.0f;
            Thing_RotateVector(t, &pt.x, &rot.x);
            pt.x = t->pos[0] + rot.x;
            pt.y = t->pos[1] + rot.y;
            pt.z = t->pos[2] + rot.z;
            v->active = 0;
            v->kind = 0;
            Zone_Trigger(50.0f, &pt.x, t, 4);
        }
        off.x = (f32)(func_001ADEF0(1) % 60 - 0x1E);
        off.z = 0.0f;
        off.y = 0.0f;
        flvecRotY(D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f, &off.x);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        FIELD(t, Vec3, 0xD48) = *(Vec3 *)t->pos;
        if (v->active != 0) {
            switch (v->kind) {
            default:
                return;
            case 0:
                break;
            case 7:
                t->act[2] = 1;
                t->shadow = 1;
                FIELD(t, u8, 0xD7A) = 1;
                t->unkE = D_006E56E0[D_0071A06E[t->set].v];
                func_00678E60(t, 8, 0);
                activate_actor_animation_track_banks(t);
                choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, id);
                break;
            case 0x1A:
            case 0x29:
                switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(id)) {
                case 1:
                case 6:
                    t->act[2] = 1;
                    t->shadow = 1;
                    FIELD(t, u8, 0xD7A) = 1;
                    t->unkE = D_006E56E0[D_0071A06E[t->set].v];
                    func_00678E60(t, 8, 0);
                    activate_actor_animation_track_banks(t);
                    choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(t, id);
                    break;
                case 5:
                    t->act[2] = 2;
                    func_00678E60(t, 0, 0);
                    activate_actor_animation_track_banks(t);
                    break;
                case 4:
                    t->act[2] = 3;
                    FIELD(t, u8, 0xD7A) = 1;
                    t->unkE = 0x1E;
                    select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, v->arg);
                    func_00678E60(t, 0, 0);
                    activate_actor_animation_track_banks(t);
                    break;
                default:
                    t->act[2] = 4;
                    func_00678E60(t, 0x57, 0);
                    break;
                }
                break;
            case 1:
            case 3:
            case 2:
            case 4:
            case 5:
            case 6:
            case 0x27:
            case 0x28:
                t->act[2] = 4;
                func_00678E60(t, 0x57, 0);
                break;
            }
        }
    }
}

/* Actor 6CE rise-and-drop sequence: act[2] steps the main motion (rise, hold, turn around, fall) while act[3] runs
   a second, shorter vertical step in parallel. */
void func_0069ACD0(Thing *t) {
    TimerView *tv = (TimerView *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        FIELD(t, s8, 0xC36) = 0x41;
    case 0:
        t->act[2] = 1;
        t->act[3] = 0;
        t->visible = 1;
        construct_actor_attached_type32_effect_unless_definition_excludes_candidate(t, 1);
        t->pos[1] = -1380.0f;
        if (D_006FC5D4[0] != FIELD(t, u16, 0x1F2)) {
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 0, 0xA, 0);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->pos[0] <= 500.0f)) {
            t->act[2]++;
            t->unk32 = 0xFF;
            t->act[3] = 2;
            t->pos[1] = -1280.0f;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 5, 0xA, 0);
        }
        break;
    case 2:
        t->unk32 = 0xFF;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, (D_0048BF78[0] & 1) + 2, 0xA, 0);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] ^= 0x8000;
            set_actor_6ce_descriptor_after_track_count_scan_candidate(0.0f, t, 0, 0, 0);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->pos[0] -= 1.0f;
        if (t->pos[0] < 250.0f) {
            t->act[2]++;
            FIELD(t, f32, 0xCDC) = -6.0f;
            t->unkD0 = 0.0f;
        }
        break;
    case 5:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->pos[1] += FIELD(t, f32, 0xCDC);
        FIELD(t, f32, 0xC4) += t->unkD0;
        if (t->pos[1] <= -1380.0f) {
            reset_actor_6ce_route_shape(t);
            tv->wait = 0x78 / D_0023BF7C;
            tv->wait += (s16)(func_001ADEF0(1) & 0x3F);
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        t->act[3]++;
        FIELD(t, f32, 0xCDC) = 10.0f;
        t->unkD0 = 0.0f;
        break;
    case 1:
        t->pos[1] += FIELD(t, f32, 0xCDC);
        FIELD(t, f32, 0xC4) += t->unkD0;
        if (!(t->pos[1] < -1280.0f)) {
            t->act[3]++;
            t->pos[1] = -1280.0f;
        }
        break;
    }
}

/* Wandering actor tick (act[2] = 0xFF, 0 to 3): follows route nodes toward a goal and turns toward it; hands over
   to state 1/4 or 5 when it arrives or its follow check fires. */
void func_006BF7D0(Thing *t) {
    GoalFlagsView *g = (GoalFlagsView *)t;
    f32 speed;
    s8 from;

    g->flags |= 1;
    if (FIELD(t, u8, 0xD65) == 0 && Thing_PickTarget(t, 0xFA)) {
        func_006C4640(t);
        if (t->act[0] == 1) {
            if (t->act[1] == 0) {
                speed = (f32)func_006C21E0(t);
                if (speed) {
                    t->act[1] = 1;
                    g->flags = 0;
                    or_primary_animation_track_flags_82(t);
                    func_006C4300(t, 4, 0, speed, 10.0f);
                    return;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC9B = flGetHierarchySI(t->pos, func_006C4850(t->scenario, t->pos));
        Nav_GetNodePos(&g->goal.x, t->unkC9B);
        if (t->unkC9B == 0xFF) {
            func_006C4410(t);
            return;
        }
        if (FIELD(t, u16, 0x1F2) != 0xC8) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        if (Thing_IsInView(t, &g->goal.x, 0x7FF8) == 0) {
            t->act[2] = 2;
            func_006C4300(t, 7, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        t->unkE = D_0023B2F8[func_001ADEF0(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
        t->unkC36 = 0x3B;
        return;
    case 0:
        t->act[2]++;
        if (FIELD(t, u16, 0x1F2) != 0x6E) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 1:
        D_0023BFEC = g->goal.x - t->pos[0];
        D_0023BFE8 = g->goal.z - t->pos[2];
        D_0023BFE4 = func_00341860(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        if (D_0023BFE4 <= 100.0f) {
            D_0023BFF8 = func_001ADEF0(1) & 0xF;
            if (D_0023BFF8 > 0xD) {
                t->act[0] = 5;
                t->act[1] = D_0023BFF8 & 1;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                tick_actor_animation_tracks_candidate(t, 1.0f);
                return;
            }
            from = t->unkC9A;
            t->unkC9A = t->unkC9B;
            t->unkC9B = Nav_RandomNeighbour(&g->goal.x, t->pos, from, 0);
            if (t->unkC9B == 0xFF) {
                func_006C4410(t);
                return;
            }
            t->unkC36 = 0x44;
            t->act[2] = 1;
            t->unkE = D_0023B2F8[func_001ADEF0(1) & 3];
            t->unkE = t->unkE / D_0023BF7C;
        }
        if (t->unkC83 != 0) {
            t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal, t->unkBDC, 0xE38, 0);
        } else {
            t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal, t->unkBDA, 0x6AA4, t->unkC84);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (func_006C4EE0(t) != 0) {
            t->act[0] = 1;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = 4 / D_0023BF7C;
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--FIELD(t, s16, 0xC) <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
        }
        return;
    }
    if (--t->unkE <= 0) {
        func_006C4410(t);
    }
}

/* Interaction-point follower tick (steps act[2] = 0xFF, 0 to 3): picks the nearest player in range, walks toward
   its goal and turns toward it, then re-plans when it is within 100 units. */
void func_006C2B40(Thing *t) {
    LinkView *v = (LinkView *)t;
    GoalView *g = (GoalView *)t;
    s32 n;

    switch (t->act[2]) {
    case 0xFF:
        if (resolve_next_route_edge_pose(t, &v->link, &v->savedYaw, &v->saved) == 0) {
            func_006C4410(t);
            return;
        }
        t->unkC36 = 0x47;
        /* the original shares the start block below between steps 0xFF and 0 */
        goto start;
    case 0:
        if (resolve_interaction_pose_through_two_id_banks_candidate(v->link, t, &v->saved, &v->savedYaw, 0) == 0) {
            return;
        }
        start:
        t->act[2] = 1;
        t->unkD68 = 0;
        g->goal = v->saved;
        t->unkE = 0x258 / D_0023BF7C;
        t->unkC9A = t->unkC9B;
        t->unkC9B = resolve_actor_route_goal_with_trace(t, &g->goal, &v->saved, t->pos);
        if (Thing_IsInView(t, (f32 *)&g->goal, 0x7FF8) == 0) {
            t->act[2] = 2;
            func_006C4300(t, 7, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        if (D_00707EA6[0] != FIELD(t, u16, 0x1F2)) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        for (D_0023C000 = 0; D_0023C000 < 4; D_0023C000++) {
            if (gate_related_actor_admission_by_room_owner_authority_candidate(t, &D_00476DD0[D_0023C000], 0x4718, 0, 170.0f)) {
                n = D_0023C000;
                D_0023BFF4 = &D_00476DD0[n];
                t->target = D_0023BFF4;
                t->unkC26 = n;
                func_006C4730(t, n * 0xF, n);
                return;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = 4 / D_0023BF7C;
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--FIELD(t, s16, 0xC) <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
        }
        return;
    }
    D_0023BFEC = g->goal.x - t->pos[0];
    D_0023BFE8 = g->goal.z - t->pos[2];
    D_0023BFE4 = func_00341860(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
    if (D_0023BFE4 <= 100.0f) {
        if (func_006C0950(t) != 0) {
            t->act[0] = 8;
            t->act[1] = 1;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        t->unkC9A = t->unkC9B;
        t->unkC9B = resolve_actor_route_goal_with_trace(t, &g->goal, &v->saved, t->pos);
        t->unkE = 0x258 / D_0023BF7C;
    }
    if (t->unkC83 != 0) {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal, t->unkBDC, 0xE38, 0);
    } else {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal, t->unkBDA, 0x6AA4, t->unkC84);
    }
}
