/* FILE 1 ONLY | game > enemies > zombie > zombie_19_f1.c */
/* Zombie (type 1). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"

f32 func_00341860(f32 x);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);

typedef struct {
    u8 pad0[0x38];
    f32 x;
    f32 y;
    f32 z;
    u8 pad44[0xBDA - 0x44];
    s16 turnStep;
    u8 padBDC[0xC44 - 0xBDC];
    f32 goal[3];
    u8 padC50[0xD45 - 0xC50];
    s8 exitDir;
} DestView;

s16 func_00346C50(const f32 *from, const f32 *to);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

typedef struct {
    f32 v[3];
} V3;

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0x38 - 0xB];
    V3 pos;
    u8 pad44[0xC37 - 0x44];
    u8 flag;
    u8 padC38[0xC44 - 0xC38];
    V3 route;
    u8 padC50[0xC9A - 0xC50];
    u8 prevNode;
    u8 node;
    u8 padC9C[0xD6C - 0xC9C];
    V3 dest;
} RouteView;

/* Starts walking to the destination: the route point is the destination itself when the straight line is clear, else the next navigation point. */
void func_00667F80(Thing *t);

extern u8 D_0071A075[];
extern u8 D_00386310[];
typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;
extern Row60S D_0071A04E[];
extern u8 D_0023BF7C;
void func_006050D0(Thing *t);
void func_00679370(Thing *t, s32 motion, s8 mode);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 a);
u16 random_number(s32 n);
extern f32 D_00239E18;
extern u8 D_0071A054[];
extern Row60S D_0071A06E[];
extern s16 D_006E56E0[];
void create_three_model_works(Thing *t, s32 a);
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 id, Thing *t);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(Thing *t, s32 id);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 model);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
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

/* Steps the animation and turns the actor toward its destination in the positive direction until it faces it. */
void tick_positive_destination_turn(Thing *t) {
    DestView *v = (DestView *)t;
    f32 dx;
    f32 dz;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(t, v->goal, v->turnStep);
        dx = v->goal[0] - v->x;
        dz = v->goal[2] - v->z;
        if (func_00341860(dx * dx + dz * dz) <= 50.0f || v->exitDir != 1) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* Steps the animation and turns the actor toward its destination in the negative direction until it faces it. */
void tick_negative_destination_turn(Thing *t) {
    DestView *v = (DestView *)t;
    f32 dx;
    f32 dz;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(t, v->goal, v->turnStep);
        dx = v->goal[0] - v->x;
        dz = v->goal[2] - v->z;
        if (func_00341860(dx * dx + dz * dz) <= 50.0f || v->exitDir != -1) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

void func_00667F80(Thing *t) {
    RouteView *v = (RouteView *)t;
    s32 blocked;
    V3 hit;
    V3 normal;
    V3 off;
    V3 from;
    V3 to;
    f32 dx;
    f32 dz;
    s16 ang;

    v->step++;
    from = v->pos;
    to = v->dest;
    from.v[1] += 20.0f;
    to.v[1] += 20.0f;
    dx = to.v[0] - from.v[0];
    dz = to.v[2] - from.v[2];
    off.v[2] = func_00341860(dx * dx + dz * dz);
    off.v[0] = 0.0f;
    off.v[1] = 20.0f;
    ang = func_00346C50(from.v, to.v);
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off.v, ang, hit.v, normal.v) == 1 ||
        Coll_IsBlockedOnGrid0(from.v, to.v, 0x20FFFF, 0, &blocked) != 1) {
        v->route = v->dest;
    } else {
        v->prevNode = v->node;
        v->node = Nav_NextPoint(v->route.v, v->dest.v, v->pos.v);
    }
    func_00678E60(t, 8, 0);
    activate_actor_animation_track_banks(t);
    v->flag = 1;
}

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
            FIELD(t, s16, 0xC) = (random_number(1) % 120 + 0x3C) / D_0023BF7C;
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
        FIELD(t, s16, 0xC) = (random_number(1) % 120 + 0x3C) / D_0023BF7C;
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
    off.x = (f32)(random_number(1) % 60 - 0x1E);
    off.z = 0.0f;
    off.y = 0.0f;
    flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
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
        off.x = (f32)(random_number(1) % 60 - 0x1E);
        off.z = 0.0f;
        off.y = 0.0f;
        flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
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
