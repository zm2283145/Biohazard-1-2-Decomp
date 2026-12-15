/* BOTH GAMES | game > enemies > common > common_2.c */
/* What enemies do on certain frames of their motions: sounds, splashes and effects. The first function picks the enemy
   type's own list; the others are the things such a list can ask for. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct {
    f32 m[16];
} ThingMat;

extern f32 D_006F4D80[];        /* (a point in the thing's space) */
extern s8 D_0023A828[8];        /* x offsets the hit marks take in turn */
void request_651350_clip_sounds(Thing *t, f32 speed);
void request_auxiliary_actor_animation_sound_schedule_by_primary_motion(Thing *t, f32 speed);
void request_6509a0_clip_sounds(Thing *t, f32 speed);
void dispatch_motion66_audio_with_520_duplicate_marker_candidate(Thing *t, f32 speed);
void request_sound_crossings_for_fourteen_primary_clip_ids_candidate(Thing *t, f32 speed);
void func_006999A0(Thing *t, f32 speed);
void dispatch_actor_6d_motion_primary_track_sound_crossings_candidate(Thing *t, f32 speed);
void request_60f710_clip_sounds(Thing *t, f32 speed);
void request_related_actor_animation_crossing_sounds_for_six_motion_ids_candidate(Thing *t, f32 speed);
void request_sound_crossings_for_primary_clip67d440_family_candidate(Thing *t, f32 speed);
void dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate(Thing *t, f32 speed);
void dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate(Thing *t, f32 speed);
void dispatch_actor_key_1f2_frame_crossing_sound_and_collision_schedules_candidate(Thing *t, f32 speed);
void func_005E8620(Thing *t, f32 speed);
void dispatch_actor_6ce_motion_sound_surface_and_event_crossings_candidate(Thing *t, f32 speed);
void dispatch_thirty_seven_motion_audio_schedules_and_periodic_event11_candidate(Thing *t, f32 speed);
void dispatch_actor_67ce70_primary_motion_sound_variant_and_collision_crossings_candidate(Thing *t, f32 speed);
void dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate(Thing *t, f32 speed);
void request_actor_65dcb0_primary_motion_sound_crossing_schedules_candidate(Thing *t, f32 speed);
void route_variant_e_motion_specific_callback_parameters_candidate(Thing *t, f32 speed);
void MotionEvents_006C5480(Thing *t, f32 speed);
void func_005EA8B0(Thing *t, f32 speed);
void dispatch_actor_6edec0_motion_timed_sounds_and_collision_events_candidate(Thing *t, f32 speed);

/* Whether a step of speed takes the motion of a layer past frame. */
s32 animation_event_crosses_frame_candidate_00543460(Thing *t, s32 layer, f32 frame, f32 speed);

void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, s32 a, s32 b);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
void select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(Thing *t, u8 a);
void spawn_surface_effect89(u8 *at);
void spawn_surface81_effect_at_query_height_with_optional_scale_candidate(u8 *at, f32 *size, s32 a);
void spawn_node_surface_effect(Thing *t, s32 part, s32 a, f32 *size, s32 b, s32 c);
void func_00578FA0(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed);
s32 test_actor_sound_selector_not_one(Thing *t);

/* NOT USED BY FILE 2: its own is in game/enemies/common/common_f2.c. */
/* Does what the enemy's type has for the frames its motion passes in this step of speed; nothing while it is hidden.
   */
void dispatch_twenty_three_active_entity_category_callbacks_candidate(Thing *t, f32 speed) {
    if (t->visible != 0) {
        switch (t->kind) {
        case 0x0:
            request_651350_clip_sounds(t, speed);
            break;
        case 0x1:
            request_auxiliary_actor_animation_sound_schedule_by_primary_motion(t, speed);
            break;
        case 0x2:
            request_6509a0_clip_sounds(t, speed);
            break;
        case 0x4:
            dispatch_motion66_audio_with_520_duplicate_marker_candidate(t, speed);
            break;
        case 0x5:
            request_sound_crossings_for_fourteen_primary_clip_ids_candidate(t, speed);
            break;
        case 0x6:
            func_006999A0(t, speed);
            break;
        case 0x7:
            dispatch_actor_6d_motion_primary_track_sound_crossings_candidate(t, speed);
            break;
        case 0x9:
            request_60f710_clip_sounds(t, speed);
            break;
        case 0xA:
            request_related_actor_animation_crossing_sounds_for_six_motion_ids_candidate(t, speed);
            break;
        case 0x12:
            request_sound_crossings_for_primary_clip67d440_family_candidate(t, speed);
            break;
        case 0x13:
            dispatch_motion66_68_6e_6f_c8_c9_ca_d2_d3_d4_crossing_events_candidate(t, speed);
            break;
        case 0x14:
            dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate(t, speed);
            break;
        case 0x16:
            dispatch_actor_key_1f2_frame_crossing_sound_and_collision_schedules_candidate(t, speed);
            break;
        case 0x17:
            func_005E8620(t, speed);
            break;
        case 0x1A:
            dispatch_actor_6ce_motion_sound_surface_and_event_crossings_candidate(t, speed);
            break;
        case 0x1B:
            dispatch_thirty_seven_motion_audio_schedules_and_periodic_event11_candidate(t, speed);
            break;
        case 0x1D:
            dispatch_actor_67ce70_primary_motion_sound_variant_and_collision_crossings_candidate(t, speed);
            break;
        case 0x1E:
            dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate(t, speed);
            break;
        case 0x24:
            request_actor_65dcb0_primary_motion_sound_crossing_schedules_candidate(t, speed);
            break;
        case 0x29:
            route_variant_e_motion_specific_callback_parameters_candidate(t, speed);
            break;
        case 0x2B:
            MotionEvents_006C5480(t, speed);
            break;
        case 0x37:
            func_005EA8B0(t, speed);
            break;
        case 0x3B:
            dispatch_actor_6edec0_motion_timed_sounds_and_collision_events_candidate(t, speed);
            break;
        }
    }
}

/* Plays sound, or one of the range sounds from it on at random, when the motion passes frame. */
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, Thing *t, s32 sound, s32 range,
    f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(t, 0, frame, speed)) {
        if (range > 1) {
            sound += (random_number(1) & 0xFFFF) % range;
        }
        request_spatial_actor_sound_bank12(t, sound, 0);
    }
}

/* File 2's version of the next function also says whether the sound played. */
#ifdef VERSION_F2
#define PLAYED_T s32
#define PLAYED(v) return v
#else
#define PLAYED_T void
#define PLAYED(v)
#endif

/* Plays sound or a variation of it when the motion passes frame: vary 1 takes turns between two by the frame count,
   more picks one of vary at random. */
PLAYED_T crossing_gated_actor_audio_variant_with_global_parity_or_rng_candidate(s32 frame, Thing *t, s32 sound,
    s32 vary, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(t, 0, frame, speed)) {
        switch (vary) {
        case 1:
            sound += D_0048BF60.unk18 & 1;
            break;
        case 0:
            break;
        default:
            sound += random_number(1) % vary;
            break;
        }
        request_spatial_actor_sound_bank12(t, sound, 0);
        PLAYED(1);
    }
    PLAYED(0);
}

/* Makes a splash or another floor effect under part of the enemy's model, by kind, when the motion passes frame. */
#ifdef NON_MATCHING   /* 51 words: registers; the original works part << 2 out again in each case */
void func_00578FA0(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed) {
    f32 size[3];
    u8 *b;

    if (animation_event_crosses_frame_candidate_00543460(t, 0, frame, speed)) {
        switch (kind) {
        case 0:
            spawn_surface_effect89(((u8 **)t->model->unk820)[part] + 0x30);
            break;
        case 1:
            size[0] = 3.0f;
            size[1] = 3.0f;
            size[2] = 3.0f;
            spawn_surface81_effect_at_query_height_with_optional_scale_candidate(((u8 **)t->model->unk820)[part] + 0x30, size, 0);
            break;
        case 2:
            size[0] = 3.0f;
            size[1] = 3.0f;
            size[2] = 3.0f;
            spawn_surface81_effect_at_query_height_with_optional_scale_candidate(((u8 **)t->model->unk820)[part] + 0x30, size, 1);
            break;
        case 3:
            size[0] = 3.0f;
            size[1] = 3.0f;
            size[2] = 3.0f;
            spawn_node_surface_effect(t, part, 0, size, 0, 1);
            break;
        case 4:
            size[0] = 2.0f;
            size[1] = 2.0f;
            size[2] = 2.0f;
            t->unkC37 &= 7;
            b = ((u8 **)t->model->unk820)[part];
            *(f32 *)(b + 0x30) = t->pos[0] + D_0023A828[t->unkC37];
            spawn_surface81_effect_at_query_height_with_optional_scale_candidate(b + 0x30, size, 1);
            t->unkC37++;
            t->unkC37 &= 7;
            break;
        }
    }
}
#endif

/* Plays one of two sounds when the motion passes frame: sound2 when test_actor_sound_selector_not_one says so, else
   sound. With alt, the one after it every other two frames. */
void crossing_gated_actor_audio_by_predicate_and_global_bit_candidate(s32 frame, Thing *t, s32 sound2, s32 sound,
                                                                      s32 alt, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(t, 0, frame, speed)) {
        sound = test_actor_sound_selector_not_one(t) == 0 ? sound : sound2;
        if (alt && (D_0048BF60.unk18 & 2)) {
            sound++;
        }
        request_spatial_actor_sound_bank12(t, sound, 0);
    }
}

/* Makes effect 0 (func_005524F0) at the point D_006F4D80 of the enemy's own space when the motion passes frame. */
void crossing_gated_spawn_from_actor_pose_and_fixed_local_offset_candidate(s32 frame, Thing *t, f32 speed) {
    f32 p[4];
    ThingMat m;

    if (animation_event_crosses_frame_candidate_00543460(t, 0, frame, speed)) {
        m = *(ThingMat *)t->mtx;
        flvecApplyMat33(p, D_006F4D80, m.m);
        p[0] += t->pos[0];
        p[1] += t->pos[1];
        p[2] += t->pos[2];
        func_005524F0(t, m.m, p, t->rot, 0, 0);
    }
}

/* When the motion passes frame: mode 2 sets bit 0 of the byte at 0x115; mode 0 clears that byte, attaches contact
   descriptor `sound` to the enemy and returns 1. Returns 0 otherwise. */
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(t, 0, frame, speed)) {
        switch (mode) {
        case 2:
            t->parts[33] |= 1;
            break;
        case 0:
            t->parts[33] = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, sound, 1);
            return 1;
        }
    }
    return 0;
}

/* Passes the byte at 0xABB to select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate when the
   motion passes frame. */
void crossing_gated_actor_action_from_saved_abb_byte_candidate(s32 frame, Thing *t, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(t, 0, frame, speed)) {
        select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate(t, FIELD(t, u8, 0xABB));
    }
}

/* Attaches contact descriptor `sound` to the enemy when the motion passes frame, unless it is hurt or down (action 3
   or 4). */
void crossing_gated_descriptor_update_excluding_actions3_and4_candidate(s32 frame, Thing *t, s32 sound, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(t, 0, frame, speed) && t->act[0] != 3 && t->act[0] != 4) {
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, sound, 1);
    }
}

/* Plays sound at pos, or one of the range sounds from it on at random, when the motion passes frame. */
void crossing_gated_position_audio_with_optional_random_range_candidate(s32 frame, Thing *t, f32 *pos, s32 sound,
    s32 range, f32 speed) {
    if (animation_event_crosses_frame_candidate_00543460(t, 0, frame, speed)) {
        if (range > 1) {
            sound += (random_number(1) & 0xFFFF) % range;
        }
        request_bank2_sound_remapped(pos, sound);
    }
}
