/* BOTH GAMES | game > enemies > scissortail > scissortail_2.c */
/* Scissortail (type 36). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "effect.h"
#include "zone.h"
#include "options.h"
#include "task.h"
#include "enemy.h"
#include "camera.h"

extern void (*D_006DE5E0[])(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
s32 Thing_PickTarget(Thing *t, s32 a);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 refresh_scene1_room12_forward_proxy_selection_and_latched_scenario_bit_admission(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(Thing *t, s32 motion);
void select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(Thing *t);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *t);
void run_phase_a_motion6_then_clear_phase_after_positive_completion(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 bank, s32 a);
extern f32 D_006F4DC8[][3];
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
extern u8 D_0071A05A[];
extern void (*jtbl_006DE630[])(Thing *t);
extern void (*jtbl_006DE640[])(Thing *t);
extern void (*jtbl_006DE660[])(Thing *t);
extern void (*jtbl_006DE680[])(Thing *t);
void choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);

void func_006050D0(Thing *t);

s32 admit_room_owned_actor_record_flag_then_select_related_target_by_score(Thing *t);
s32 attach_primary5_state0_actor_to_forward_surface_and_cache_hit_pose(Thing *t);
void func_006290E0(Thing *t, s32 act, s32 step);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s32 mode);
void *memset(void *p, s32 c, u32 n);
extern u8 D_0023BF7C;
s16 func_00603480(void);
s16 sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(Thing *t, u8 p);
void select_variant_for_step(Thing *t);

/* The direction an actor leans on its support. */
typedef struct {
    u8 pad0[VER(0xD00, 0xD18)];
    f32 lean[3];
} LeanView;

void func_3404F0(f32 *out, f32 *a, f32 *b);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from,
                                                                                           const f32 *to, f32 *hit,
                                                                                           f32 *normal, s32 mask, s32 b,
                                                                                           s32 *kind);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
void request_actor_sound_on_primary_animation_frame_crossing_candidate(s32 frame, Thing *t, s32 sound, s32 range,
    f32 speed);

/* Updates the actor's contact, looks for a target in phases 4 to 8, shows it on its first frame, and runs the
   handler for its current phase. */
void dispatch_actor_655d40_substates(Thing *t) {
    if (t->unkC37 == 0) {
        func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x19);
        if (t->act[1] >= 4 && t->act[1] < 9) {
            Thing_PickTarget(t, 0xFA);
        }
        refresh_scene1_room12_forward_proxy_selection_and_latched_scenario_bit_admission(t);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_006DE5E0[t->act[1]](t);
}

/* Starts motion 7, then picks the actor's base state when the animation ends, or reacts to a target. */
void run_actor_motion7(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 7);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
        } else if (Thing_PickTarget(t, 0xFA) != 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        }
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

/* On the first step shows the actor at full colour, then runs the handler for its sub-action from jtbl_006DE630. */
void dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE630[t->act[1]](t);
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* While the actor has a target, plays attack motion 0x12 with its contact descriptor, then picks its response. */
void play_target_motion_then_respond(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            t->parts[33] &= 0xFE;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x12);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x17, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1][0]) > 0) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            }
            break;
        }
    }
}

/* Sets bit 0x10 of the actor's set record, on the first step shows it at full colour, then runs the reaction handler
   for its sub-action. */
void mark_actor_record_status_bit10_dispatch_reaction_table_and_run_internal_variant_motion(Thing *t) {
    D_0071A075[t->set * 0x60] |= 0x10;
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE640[t->act[1]](t);
}

/* Plays a reaction motion (0x1C + act[3]), then picks the next action by health. */
void func_00626CF0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, t->act[3] + 0x1C);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_postreaction_state_from_health_and_secondary_or_stochastic_recovery_policy(t);
        }
        break;
    }
}

/* On the first step shows the actor at full colour and clears its alignment mode (0xBA3), then runs the recovery
   handler for its sub-action. */
void dispatch_recovery_table712580_and_run_internal_motion25_hold_or_completion_path(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->unkBA3 = 0;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE660[t->act[1]](t);
}

/* Sets the actor's 0x301 flags, on the first step restores its full colour, then runs the handler for its sub-action
   from jtbl_006DE680. */
void dispatch_surface_reentry_table7125a0_and_run_internal_motion29_attachment_sequence(Thing *t) {
    t->unk54A |= 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x301;
    if (t->act[2] == 0) {
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    jtbl_006DE680[t->act[1]](t);
}

/* Waits in motion 0x29 until the actor has a target and a surface ahead to attach to, then plays motion 0xA, tells the
   other consoles and moves to action 1, sub-action 2. */
void func_00627B10(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 1;
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x29);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(t) &&
            (s8)attach_primary5_state0_actor_to_forward_surface_and_cache_hit_pose(t)) {
            t->act[2]++;
            func_006050D0(t);
            t->unkC36 = 7;
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 2:
        t->act[2]++;
        t->unkC82 = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0xA);
        t->unkC2B = 0;
        D_0071A05A[t->set * 0x60] = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC82 = 1;
            func_006290E0(t, 1, 2);
            t->act[2] = 1;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
            activate_actor_animation_track_banks(t);
            t->unkBA3 = 1;
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(
                (f32 *)((u8 *)t + 0xD18), (f32 *)((u8 *)t + 0xD00), (s8)t->unkBA3);
            memset(t->unk4E4, 0, 0xC);
        }
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
        break;
    }
}

/* Sets the timers an enemy starts its action and step with: actions 1 and 2 by step, action 4 steps 0 and 3 (-1 when
   dead) and action 5 step 6 by the difficulty; then picks the motion variant. */
void func_00629340(Thing *t) {
    t->unkE = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 2:
        case 4:
        case 6:
        case 10:
        case 11:
            t->unkE = (random_number(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 3:
        case 5:
        case 7:
        case 8:
            t->unkE = (random_number(1) % 0x3C + 0x3C) / D_0023BF7C;
            break;
        case 9:
            t->unkE = (random_number(1) % 0x1E + 0x1E) / D_0023BF7C;
            break;
        case 17:
            t->unkE = (random_number(1) % 0xB4 + 0x78) / D_0023BF7C;
            break;
        case 18:
            t->unkE = (random_number(1) % 0x12C + 0x12C) / D_0023BF7C;
            break;
        }
        break;
    case 2:
        if (t->act[1] == 1 || t->act[1] == 2) {
            t->unkE = (random_number(1) % 0x5A) / D_0023BF7C;
        }
        break;
    case 4:
        if (t->act[1] == 0 || t->act[1] == 3) {
            if (t->hp > 0) {
                t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(
                    t, t->unkC2A);
            } else {
                t->unkE = -1;
            }
        }
        break;
    case 5:
        if (t->act[1] == 6) {
            t->unkE = sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(
                t, t->unkC2A);
        }
        break;
    }
    select_variant_for_step(t);
}

/* Puts an actor on the surface under it: traces from its position along its support direction (100 units sideways, 1
   up or down) and, when the hit surface is solid, moves the actor to the hit plus its support direction and makes
   that its previous position too. */
void snap_actor_to_support(DrawObjFull *o) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    LeanView *v = (LeanView *)o;
    f32 end[3];

    end[0] = o->unk38[0] - 100.0f * v->lean[0];
    end[1] = o->unk38[1] - v->lean[1];
    end[2] = o->unk38[2] - 100.0f * v->lean[2];
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            o->unk38, end, hit, normal, -1, 0, &kind) != 0) {
        if ((kind & 1) && (kind & 0x100000)) {
            func_3404F0(o->unk38, hit, v->lean);
            *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
        }
    }
}

/* Starts action 1, step 0x13 without saving where it starts. */
void set_actor_primary_one_secondary13_and_clear_nested_phases(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x13);
}

/* Plays the sounds of the 65dcb0 actor's primary motions as their listed frames pass. */
void request_actor_65dcb0_primary_motion_sound_crossing_schedules_candidate(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0x65:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x46, t, 8, 2, speed);
        break;
    case 0x8C:
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x24, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x7A, t, 0, 2, speed);
        break;
    case 0x8D:
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x28, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x36, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        break;
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9C:
    case 0x9D:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x18, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x5A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x66, t, 0, 2, speed);
        break;
    case 0x94:
    case 0x95:
    case 0x9E:
    case 0x9F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2A, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x34, t, 0, 2, speed);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x12, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x30, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x3C, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x50, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x6E, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x84, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x98, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xAA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xBA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xCE, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xDA, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xE8, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xFC, t, 0, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x118, t, 0, 2, speed);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x1E, t, 0x10, 0, speed);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x48, t, 0x10, 0, speed);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 0xA, 0, speed);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 4, 0, speed);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(2, t, 7, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x10, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x20, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x2E, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x40, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x62, t, 8, 2, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA0, t, 8, 2, speed);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0, t, 0xE, 0, speed);
        break;
    case 0x160:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(4, t, 2, 0, speed);
        break;
    case 0x163:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x14, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x4A, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x64, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0x78, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xA4, t, 0xC, 0, speed);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(0xB4, t, 0xC, 0, speed);
        break;
    }
}
