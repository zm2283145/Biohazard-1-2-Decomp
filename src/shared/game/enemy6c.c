/* GAME.BIN: class 6C commands, ground strike and landing. */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u16 D_003065AA[];
extern f32 D_00239E18;
extern Vec3 D_006FC240;
extern u8 D_0071A074[];

void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void flvecRotY(f32 *v, f32 angle);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
s32 test_entity_reference_descriptor_resolves_to_object_candidate(Thing *t);
s32 trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate(Thing *t, Vec3 *a, Vec3 *b, s32 c, f32 d);
void ensure_actor_6c_motion_without_blend(Thing *t, s32 m, f32 d);
void select_actor_6c_primary_one_variant_default_four_or_e_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 a, s32 b);

#ifdef VERSION_F2
#define D_0048AD94 D_0048FFF4
#endif

extern u32 D_0048AD94[];

typedef struct {
    u8 pad0[VER(0xFB7, 0xFD3)];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFCC - 0xFB9];
    s8 pending;
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase;
    u8 padFD3;
    s16 request;
#ifdef VERSION_F2
    s16 extra;
    u8 padFF4[0x1167 - 0xFF4];
#else
    u8 padFD6[0x1155 - 0xFD6];
#endif
    s8 flag1155;
} CommandView;

static inline void request_6c_command(Thing *t, CommandView *v) {
    v->request = 0x64D;
#ifdef VERSION_F2
    v->extra = 0;
#endif
    v->flag1155 = 1;
    v->pending = 1;
    v->mode = 0xFF;
    if (!(FIELD(t, u32, VER(0xBA0, 0xBB8)) & VER(0x80000, 0x8000000))) {
        if (v->mode != 8) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->sub = 0;
        }
        v->mode = 8;
        t->visible = 1;
    }
}

/* Repeat the request until the scenario flag advances actor 0x79 to phase 2. */
void initialize_actor_6c_command_phase(Thing *t) {
    CommandView *v = (CommandView *)t;
    u8 phase = v->phase;

    switch (phase) {
    case 0:
        request_6c_command(t, v);
        v->phase++;
        break;
    case 1:
        if (D_003065AA[0] != 1 && FIELD(t, u16, VER(0xBB4, 0xBC8)) == 0x79 && (D_0048AD94[0] & 0x100)) {
            v->phase = phase + 1;
        }
        if (!v->pending) {
            request_6c_command(t, v);
        }
        break;
    case 2:
        break;
    }
}

/* Scenario 35 accepts only two actor IDs. */
void admit_actor_6c_command_sequence(Thing *t) {
    u16 scenario;
    u16 id;

    scenario = D_003065AA[0];
    switch (scenario) {
    case 1:
        initialize_actor_6c_command_phase(t);
        break;
    case 2:
        initialize_actor_6c_command_phase(t);
        break;
    case 28:
        initialize_actor_6c_command_phase(t);
        break;
    case 35:
        id = FIELD(t, u16, VER(0xBB4, 0xBC8));
        if (id == 0x84 || id == 0x26) {
            initialize_actor_6c_command_phase(t);
        }
        break;
    }
}

/* Rise toward the target, strike along the new heading, then turn around after landing. */
void func_00695660(Thing *t) {
    Vec3 hit;
    Vec3 normal;
    Vec3 v;
    Thing *target = t->target;

    t->unkBA3 = 3;
    t->unkBA5 = 1;
    if (target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            t->unkE = 0xF;
            t->unkD0 = 2.0f;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 8, 0.0f);
            activate_actor_animation_track_banks(t);
            break;
        case 1:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            t->pos[1] += t->unkD0;
            t->rot[1] += S16_ClampAbs(t->unkBD8, 0x800);
            if (--t->unkE <= 0) {
                t->act[2]++;
                select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xB, 0.0f);
                activate_actor_animation_track_banks(t);
            }
            break;
        case 2:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            if (!(t->layers[0].unk0 < 24.0f)) {
                t->act[2]++;
                v = D_006FC240;
                flvecRotY(&v.x, D_00239E18 * (f32)(s32)FIELD(t, u16, 0x92) / 65536.0f);
                *(Vec3 *)&t->unkCC = v;
                t->unkE = 0xA;
                FIELD(t, u8, 0x115) &= 0xFE;
                attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x6D, 1);
            }
            break;
        case 3:
            tick_actor_animation_tracks_candidate(t, 1.0f);
            func_003404F0((Vec3 *)t->pos, (Vec3 *)t->pos, (Vec3 *)&t->unkCC);
            if (t->unk174 != 0xFF) {
                if (!(t->unk170 < t->pos[1])) {
                    t->pos[1] = t->unk170;
                }
            }
            if (test_entity_reference_descriptor_resolves_to_object_candidate(t)) {
                t->act[2]++;
                FIELD(t, u8, 0x115) |= 1;
                request_spatial_actor_sound_bank12(t, 8, 0);
                select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xC, 0.0f);
            } else if (--t->unkE <= 0 ||
                    trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate(t, &hit, &normal, 0, 50.0f)) {
                t->act[2]++;
                FIELD(t, u8, 0x115) |= 1;
                select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xC, 0.0f);
            }
            break;
        case 4:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                t->rot[1] += (s16)0x8000;
                ensure_actor_6c_motion_without_blend(t, 2, 48.0f);
                select_actor_6c_primary_one_variant_default_four_or_e_candidate(t);
            }
            break;
        }
    }
}

/* The slot flag picks the next action after the three landing motions. */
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

void save_actor_6c_state(Thing *t);
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t);

/* When the actor has a target, picks its next action from a route table: saves its state when the route entry is a
   plain one, otherwise moves it to action 1. */
void choose_actor_6c_path_action(Thing *t) {
    if (t->target != NULL) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 0xFA) {
            save_actor_6c_state(t);
            return;
        }
        if (t->unkBA3 == 1) {
            t->unkBA0 = 3;
        } else {
            t->unkBA0 = 2;
        }
        t->act[0] = 1;
        t->act[1] = t->unkBA0;
        t->act[2] = 0;
        t->act[3] = 0;
        initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
        t->unkC36 = 1;
    }
}

typedef struct {
    u8 pad0[VER(0xD28, 0xD40)];
    f32 floorY;
    f32 ceilingY;
    Vec3 localOfs;
    u8 padD3C[0xD58 - 0xD3C];
    s16 wobbleTimer;
} OffsetView;

/* Advances the local offset (sideways wobble that flips every 12 ticks, capped lift), turns it by the yaw and adds it to the position. */
void integrate_actor_6c_rotated_oscillating_local_displacement_candidate(Thing *t) {
    OffsetView *a = (OffsetView *)t;
    Vec3 d;

    a->localOfs.y += t->unkD0;
    if (--a->wobbleTimer <= 0) {
        a->wobbleTimer = 12;
        t->unkD0 = -t->unkD0;
    }
    a->localOfs.z += t->unkD4;
    if (!(a->localOfs.z < 40.0f)) {
        a->localOfs.z = 40.0f;
    }
    d = a->localOfs;
    flvecRotY(&d.x, D_00239E18 * (f32)(s32)(u16)t->unk9A / 65536.0f);
    t->pos[0] += d.x;
    t->pos[1] += d.y;
    t->pos[2] += d.z;
    if (t->unk174 != 0xFF && t->pos[1] < a->floorY) {
        t->pos[1] = a->floorY;
    }
}

u16 func_001ADEF0(s32 n);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);

#ifdef VERSION_F2
void func_006A9F50(Thing *t) {
#else
void select_actor_6c_contact_action_from_route_and_response_policy_candidate(Thing *t) {
#endif
    Thing *target = t->target;
    s8 response;

    if (t->unkBF8[(u8)t->unkC25][t->unkC26] < 250) {
        t->act[0] = 1;
        t->act[1] = 0x10;
    } else {
        response = select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x10000, 24, 400.0f);
        switch (response) {
        case 3:
        case 4:
            /* File 1 also checks the target's action. File 2 uses the flags alone. */
#ifdef VERSION_F2
            if (FIELD(target, u32, 0xBB8) & 0x8DC8) {
#else
            if ((FIELD(target, u32, 0xBA0) & 0x2000178) || target->act[0] == 5) {
#endif
                t->act[0] = 1;
                t->act[1] = 4;
            } else {
                t->act[0] = 2;
                if (func_001ADEF0(1) & 1) {
                    t->act[1] = 0;
                } else {
                    t->act[1] = 1;
                }
            }
            break;
        case 1:
        case 2:
        default:
            if (t->unkBE8[0] == 1 && t->unkBE8[1] == 4) {
                t->act[0] = 1;
                t->act[1] = 0xF;
            } else {
                t->act[0] = 1;
                t->act[1] = 4;
            }
            break;
        }
    }
    initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
    t->unkC36 = 1;
}

#ifdef VERSION_F2
#define D_00239E5C D_2492F8
void func_006A8960(Thing *t);
void func_006A89E0(Thing *t);
#endif

extern f32 D_00239E5C;

/* At frame 18, descend to the floor or take the short delay if no floor was found.
   File 2 also samples the floor for a landing sound. */
#ifdef VERSION_F2
void func_006A8750(Thing *t) {
#else
void run_actor_6c_six_phase_floor_descent_or_short_delay_reaction_candidate(Thing *t) {
#endif
    OffsetView *v = (OffsetView *)t;

    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x10, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 18.0f)) {
            if (t->unk174 == 0xFF) {
                t->act[2] = 4;
                t->unkE = 2;
            } else {
                t->act[2]++;
            }
#ifdef VERSION_F2
            func_006A8960(t);
#endif
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(D_00239E5C + v->floorY < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = D_00239E5C + v->floorY;
            t->unkBA3 = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
        }
#ifdef VERSION_F2
        func_006A89E0(t);
#else
        if (!(v->floorY < t->pos[1])) {
            t->pos[1] = v->floorY;
        }
#endif
        break;
    case 3:
        t->unkBA5 = 0;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 1);
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xE, 16.0f);
        }
#ifdef VERSION_F2
        func_006A89E0(t);
#endif
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
#ifdef VERSION_F2
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
#else
            save_actor_6c_state(t);
#endif
        }
        break;
    }
}
