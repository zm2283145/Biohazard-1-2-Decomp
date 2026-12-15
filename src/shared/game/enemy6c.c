/* GAME.BIN: class 6C commands, ground strike and landing. */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u16 D_003065AA[];
extern f32 D_00239E18;
extern Vec3 D_006FC240;
extern u8 D_0071A074[];

void initialize_actor_6c_command_phase(Thing *t);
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
