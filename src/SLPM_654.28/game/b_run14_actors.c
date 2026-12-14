/* GAME.BIN (File 1 only): actor tick of the 0x66E5F0 group. */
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

void tick_recover_to_state_4_3(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A = 4;
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    D_0071A075[t->set * 0x60] &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
        func_006050D0(t);
        if (t->act[3] != 0) {
            func_00678E60(t, 0x33, 0);
        } else {
            func_00679370(t, 0x33, 0);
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
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 3);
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
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 3);
                tick_actor_animation_tracks_candidate(t, 0.0f);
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
                t->act[1] = 3;
                t->act[2] = 0;
                func_006782F0(t);
                publish_actor_category_dependent_c36_event_selector_candidate(t, 3);
            }
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 5:
        t->act[2] = 3;
        func_00678E60(t, 0x33, 0);
        t->unkBA3 = 1;
        break;
    case 6:
        t->act[2] = 1;
        t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
        FIELD(t, s16, 0xC) = (func_001ADEF0(1) % 120 + 0x3C) / D_0023BF7C;
        func_00678E60(t, 0x33, 0);
        t->unkBA3 = 1;
        break;
    }
}

void func_003404F0(f32 *out, f32 *a, f32 *b);
void spawn_scaled_effect_by_table(f32 scale, f32 *pos, s32 a);
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);
u8 resolve_resource_byte_id_table32(u8 model);

/* The contact descriptor, flag and resource bytes of the actor in action 0x6D75D0's first variant. */
typedef struct {
    u8 pad0[0x115];
    u8 unk115;  /* 0x115 */
    u8 pad116[0xBAD - 0x116];
    u8 contact; /* 0xBAD */
    u8 padBAE[0xBB0 - 0xBAE];
    u8 res[2];  /* 0xBB0 */
    u8 padBB2[0xBB5 - 0xBB2];
    u8 flag;    /* 0xBB5 */
} ResponseView;

extern u8 D_006E0751[];
extern u8 D_0030659C[16];
extern Vec3 D_006FE4B8;
extern u32 D_0048AD90[];
extern u8 D_00470930[];

/* First variant of the 0x6D75D0 actor: on entry spawns its death effect and light, arms the timer of its contact
   descriptor, sets the event flag and takes the two resource slots; then counts down and returns to state 3. Every
   frame it marks the two slots' state bytes. */
void tick_variant_one_response(Thing *t) {
    ResponseView *v = (ResponseView *)t;
    Vec3 pos;
    s16 half;
    u8 id;
    u32 *word;
    s32 bit;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        t->visible = 0;
        pos = D_006FE4B8;
        func_003404F0((f32 *)&pos, (f32 *)&pos, t->pos);
        spawn_scaled_effect_by_table(2.0f, (f32 *)&pos, 1);
        construct_dual_pool_white_transient_light_from_point_surface_query_candidate((f32 *)&pos);
        if (v->contact > 0) {
            v->unk115 &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, v->contact, 1);
            t->unkE = D_006E0751[v->contact << 5];
            if (D_0030659C[0] != 0) {
                half = t->unkE;
                t->unkE = half / 2;
            }
        } else {
            t->unkE = 0;
        }
        id = v->flag;
        if (id != 0) {
            word = &D_0048AD90[id >> 5];
            bit = 1 << (id & 0x1F);
            if (!(*word & bit)) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        v->res[0] = resolve_resource_byte_id_table32(0);
        v->res[1] = resolve_resource_byte_id_table32(1);
        break;
    case 1:
        if (--t->unkE < 0) {
            t->act[0] = 3;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
            v->unk115 |= 1;
        }
        break;
    }
    if (v->res[0] != 0xFF) {
        D_00470930[v->res[0]] = 0;
    }
    if (v->res[1] != 0xFF) {
        D_00470930[v->res[1]] = 1;
    }
}

typedef struct {
    f32 speed;
    f32 mult;
    f32 pad;
} ThingSpeed;

extern ThingSpeed D_006F4DC0[];

void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);

/* Chase tick that loops its motion: steers to the goal; near the goal and facing it, or on a state change, hands over
   to the category handler; otherwise picks the turning state from the direction flag and times the cycle out. */
void tick_chase_loop_timeout(Thing *t) {
    s16 err;
    s16 lim;
    s8 r;
    u8 idx;

    idx = FIELD(t, u8, 0xBA1);
    r = tick_actor_animation_tracks_candidate(t, FIELD(t, f32, 0xC40) * D_006F4DC0[idx].mult);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), FIELD(t, s16, 0xBDA));
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        lim = FIELD(t, u32, 0xC8C) >> 1;
        err = FIELD(t, s16, 0xBD8);
        if (err >= -lim && err <= lim && FIELD(t, f32, 0xBD4) < 100.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        if (!(FIELD(t, s32, 0xC94) & 0x800)) {
            if (FIELD(t, s16, 0xD62) != 5) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 5);
                return;
            }
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
            return;
        }
        if (FIELD(t, s8, 0xD45) == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 7);
            return;
        }
        if (FIELD(t, s8, 0xD45) == -1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 8);
            return;
        }
        if (r == 1) {
            if (--t->unkE <= 0) {
                route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            }
        }
    }
}

extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0023BF7C;
/* match: declared without a prototype, as the original callers see it (the arguments are plain ints). */
s32 find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate();
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s32 mode);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

/* The character, mode and position vectors of the 0x697080 actor. */
typedef struct {
    u8 pad0[0xB98];
    u8 character; /* 0xB98 */
    u8 padB99[0xBA3 - 0xB99];
    s8 mode; /* 0xBA3 */
    u8 padBA4;
    s8 unkBA5; /* 0xBA5 */
    u8 padBA6[0xC2B - 0xBA6];
    s8 unkC2B; /* 0xC2B */
    u8 padC2C[0xC94 - 0xC2C];
    s32 flags; /* 0xC94 */
    u8 padC98[0xD00 - 0xC98];
    f32 a[3]; /* 0xD00 */
    f32 b[3]; /* 0xD0C */
    f32 q[4]; /* 0xD18 */
} SurfaceView;

/* Entry state of the 0x697080 actor: when its character's roster slot is on, waits out the roster delay and either
   starts the surface alignment (a flagged surface was found nearby) or goes back to its first state. */
void start_surface_alignment(Thing *t) {
    SurfaceView *v = (SurfaceView *)t;
    s16 delay;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    v->flags |= 0x201;
    v->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        v->mode = 1;
        if (D_0071A05E[v->character * 0x60] != 0) {
            t->visible = 1;
            delay = D_0071A071[v->character * 0x60];
            t->unkE = delay * 0x3C / D_0023BF7C;
            if (find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate(t, v->a, v->b, delay) != 0) {
                t->act[0] = 1;
                t->act[1] = 0xA;
                t->act[2] = 0;
                t->act[3] = 0;
                build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->q, v->a, v->mode);
                func_003404F0(t->pos, v->b, v->a);
            } else {
                t->act[0] = 1;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->mode = 0;
            }
            v->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}

#ifdef NON_MATCHING /* twin of start_surface_alignment: the original fills the delay slots of the beqz after the find call and of the first test with the next instruction (DELAY-SLOT, 2 words short of the original) */
/* The 0x6971D0 actor: waits for its roster slot, then for the roster delay, and then either starts the surface
   alignment or goes back to its first state. */
void enter_surface_alignment_wait(Thing *t) {
    SurfaceView *v = (SurfaceView *)t;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    v->unkBA5 = 1;
    v->flags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        v->mode = 1;
        t->visible = 0;
    case 1:
        if (D_0071A05E[v->character * 0x60] != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A071[v->character * 0x60] * 0x3C / D_0023BF7C;
            return;
        }
        return;
    case 2:
        if (--t->unkE <= 0) {
            t->visible = 1;
            if (find_actor_6c_nearest_horizontal_flagged_surface_heading_delta_candidate(t, v->a, v->b) != 0) {
                t->act[0] = 1;
                t->act[1] = 0xC;
                t->act[2] = 0;
                t->act[3] = 0;
                build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->q, v->a, v->mode);
                func_003404F0(t->pos, v->b, v->a);
            } else {
                t->act[0] = 1;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                v->mode = 0;
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            v->unkC2B = 0;
        }
        break;
    }
}
#endif
