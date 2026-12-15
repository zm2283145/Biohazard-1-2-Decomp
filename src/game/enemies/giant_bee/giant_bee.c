/* BOTH GAMES | game > enemies > giant bee > giant_bee.c */
/* Giant bee (type 6). */

#include "common.h"
#include "thing.h"
#include "ver.h"
#include "object.h"
#include "vu0.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void activate_actor_animation_track_banks(Thing *t);
void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void save_actor_6c_state(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void choose_actor_6c_path_action(Thing *t);
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);

s32 build_up_alignment_quaternion_for_one_or_two_modes_candidate(u8 *a, u8 *b, s8 mode);

typedef struct {
    u8 pad0[4];
    Vec4f *src; /* 0x04 */
} PoseSource;

extern PoseSource *D_006F4C98[];
extern f32 D_006F4DC0[][3];

void steer_actor_6c_from_vertical_bounds_or_normal_flagged_surface_candidate(Thing *t);

extern f32 D_006FC1EC[];

s16 func_346C50(f32 *from, f32 *to);
void func_006998C0(Thing *t, s8 mode, s8 idx);
void add_actor_6c_yaw_delta_clamped_ccd_outside_deadband_candidate(Thing *t, s16 a);
void advance_actor_6c_horizontal_heading_parameter_toward_target_candidate(Thing *t, s16 a, f32 *to);
void save_actor_6c_state_and_dispatch_variant_contact_action_candidate(Thing *t);
extern f32 D_006FC1E8[];
extern void (*D_0023B050[2])(Thing *t);
extern void (*D_0023B068[2])(Thing *t);

extern EnemySet D_0071A030[];
extern void (*D_006FC180[])(Thing *);
extern void (*jtbl_006FC1B0[])(Thing *);
extern void (*D_0023B070[2])(Thing *);

u16 random_number(s32 n);
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Thing *t);

#ifdef VERSION_F2
extern void (*jtbl_006FC180[])(Thing *);
#endif

void func_006050D0(Thing *t);
extern u8 D_0023BF7C;
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 a, f32 b);

#ifdef VERSION_F2
void func_0057CB50(Thing *t, s16 motion, f32 a, f32 b);
#endif

extern Vec3 D_006FC280;
extern Vec3 D_006FC290;
s32 func_00346C50(f32 *a, f32 *b);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
void func_00340410(f32 *out, f32 *a, f32 *b);
void flQuatMul(f32 *a, f32 *b, f32 *out);

/* What the heading functions read of an actor: its position, how it clings (0 to the floor) and the surface's
   direction. */
typedef struct {
    u8 pad00[0x38];
    f32 pos[3]; /* 0x038 */
    u8 pad44[VER(0xBA3, 0xBBB) - 0x44];
    u8 alignMode; /* 0xBA3 */
    u8 padBA4[VER(0xD00, 0xD18) - VER(0xBA4, 0xBBC)];
    f32 dir[4]; /* 0xD00 */
} AlignView;

/* Plays motion 0 a number of times. On seeing a target it waits a little and picks how to go for it, or starts over
   when the target is gone. */
void wait_actor_6c_motion_zero_cycles(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (--t->unkE < 0) {
                save_actor_6c_state(t);
            }
        } else {
            if (Thing_PickTarget(t, 0xFA) != 0) {
                t->act[2]++;
                FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
            }
        }
        break;
    case 2:
        if (--FIELD(t, s16, 0xC) < 0) {
            if (Thing_PickTarget(t, 0xFA) != 0) {
                choose_actor_6c_path_action(t);
            } else {
                t->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Moves the actor in motion 1, steering it off floors, ceilings and walls, until its wait ends or a target appears. */
void walk_actor_6c_until_timer_route_policy(Thing *t) {
    u8 profile;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE <= 0) {
            save_actor_6c_state(t);
        } else if (Thing_PickTarget(t, 0xFA) != 0) {
            choose_actor_6c_path_action(t);
        } else {
            steer_actor_6c_from_vertical_bounds_or_normal_flagged_surface_candidate(t);
        }
        profile = t->unkBA1;
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1][0]);
        break;
    }
}

/* Plays motion 2 and, from frame 48, moves the actor to action 1, substate 4. */
void play_actor_6c_motion_two_to_frame_48(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 48.0f)) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
        }
        break;
    }
}

/* Plays motion 3, then turns the actor around and sends it to action 1, substate 4 when the animation ends. */
void play_actor_6c_mode_three_motion(Thing *t) {
    t->unk54A |= 1;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 3;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 3, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->rot[1] = t->rot[1] + 0x8000;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 48.0f);
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
        }
        break;
    }
}

/* Plays motion 5 holding the pose, then saves its state and builds the alignment quaternion when the motion ends. */
void play_actor_6c_alternate_shape_motion_then_enter_alignment_one_candidate(Thing *t) {
    t->unkBA3 = 3;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 5, 0.0f);
        t->unkC70 = *D_006F4C98[0]->src;
        t->unk1AC = t->unkC70;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkBA3 = 1;
            t->unkC82 = 1;
            t->unkBE8[0] = t->act[0];
            t->unkBE8[1] = t->act[1];
            t->act[0] = 1;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0, 0.0f);
            activate_actor_animation_track_banks(t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate((u8 *)t + VER(0xD18, 0xD30), (u8 *)t + VER(0xD00, 0xD18), t->unkBA3);
            t->unkC36 = 7;
            return;
        }
        t->unkC70 = *D_006F4C98[0]->src;
        t->unk1AC = t->unkC70;
        break;
    }
}

/* Plays motion 1 while turning the actor 0x100 units a frame to one side, then saves its state when its wait ends. */
void rotate_actor_6c_yaw_by_signed_100(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, s16, 0xC) != 0) {
            t->unk9A = 0x100;
        } else {
            t->unk9A = -0x100;
        }
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_actor_6c_state(t);
        }
        break;
    }
}

/* Holds motion 2 from frame 48; when the wait is over and a target is in reach, waits 10 frames per unit of byte 0xBB1
   and goes to the next action. */
void wait_actor_6c_policy(Thing *t) {
    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 48.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->unkE = 0;
            if (Thing_PickTarget(t, 0xFA) != 0) {
                t->act[2]++;
                t->unkE = t->unkBAC[5] * 0xA;
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_actor_6c_state(t);
        }
        break;
    }
}

/* Plays motion 0, counts down the actor's wait and chooses its path action when a target appears. */
void play_actor_6c_motion_zero(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0 && Thing_PickTarget(t, 0xFA) != 0) {
            choose_actor_6c_path_action(t);
        }
        break;
    }
}

/* Flies the actor up or down 8 units a frame in motion 8 to 150 units above the height D_006FC1EC, plays motion 0x17
   and saves its state. */
void func_00694C90(Thing *t) {
    f32 a;
    f32 b;

    t->unk54A |= 5;
    t->unkBA5 = 1;
    t->unkBA3 = 3;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (!(200.0f + t->pos[1] < D_006FC1EC[0])) {
            t->unkD0 = -8.0f;
        } else {
            t->unkD0 = 8.0f;
        }
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 8, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->pos[1] = t->pos[1] + t->unkD0;
        if (t->unkD0 < 0.0f) {
            a = t->pos[1];
            b = 150.0f + D_006FC1EC[0];
        } else {
            a = 150.0f + D_006FC1EC[0];
            b = t->pos[1];
        }
        if (a <= b) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x17, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_6c_state(t);
        }
        break;
    }
}

/* Hovers in motion 2 around the point D_006FC1E8: turns toward it, moves 5 units a frame up or down to stay 200 to 250
   above its height and, when the wait runs out, starts the contact action. */
void func_00694E10(Thing *t) {
    s16 yaw;

    t->unkBA5 = 1;
    t->unkBA3 = 3;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unk9A = *(s16 *)t->unkC;
        func_006998C0(t, 0, t->unk4);
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 48.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        Thing_PickTarget(t, 0xFA);
        yaw = func_346C50(t->pos, D_006FC1E8);
        add_actor_6c_yaw_delta_clamped_ccd_outside_deadband_candidate(t, yaw - t->rot[1]);
        advance_actor_6c_horizontal_heading_parameter_toward_target_candidate(t, yaw - t->unk9A, D_006FC1E8);
        if (250.0f + D_006FC1EC[0] < t->pos[1]) {
            t->pos[1] -= 5.0f;
        } else if (!(200.0f + D_006FC1EC[0] <= t->pos[1])) {
            t->pos[1] += 5.0f;
        }
        if (--t->unkE <= 0) {
            save_actor_6c_state_and_dispatch_variant_contact_action_candidate(t);
        }
        break;
    }
}

/* Runs the handler for the actor's current substate. */
void func_00695640(Thing *t) {
    D_0023B050[t->act[1]](t);
}

/* Sets bit 4 of byte 0x45 of the actor's enemy set and runs the handler for its current substate. */
void mark_actor_6c_record_reaction_bit(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
#ifdef VERSION_F2
    jtbl_006FC180[t->act[1]](t);
#else
    D_006FC180[t->act[1]](t);
#endif
}

/* Plays motions 0x12 and 0x13 one after the other, then moves the actor on. */
void func_00695D10(Thing *t) {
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
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 3, 6);
        }
        break;
    }
}

/* Plays motions 0x12 and 0x13 one after the other, then moves the actor to action 3, substate 6. */
void play_actor_6c_motions_12_13(Thing *t) {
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
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 3, 6);
        }
        break;
    }
}

/* Plays motion 0xE, keeps the actor from sinking below the floor height, and moves it to action 1, substate 4 when
   the animation ends. */
void play_actor_6c_motion_e_with_floor_clamp(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xE, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
        }
        if (!(FIELD(t, f32, VER(0xD28, 0xD40)) <= t->pos[1])) {
            t->pos[1] = FIELD(t, f32, VER(0xD28, 0xD40));
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
        }
        break;
    }
}

/* Plays motion 0x15, then returns the actor to its state when the animation ends. */
void play_actor_6c_motion_15_and_return(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
        }
        break;
    }
}

/* Sets the actor's flags, puts 0xFF in its byte 0x32 and runs the handler for its current substate. */
void dispatch_actor_6c_fade_secondary(Thing *t) {
    t->unk54A |= 4;
    t->unk32 = 0xFF;
    t->unkC94 |= VER(1, 0x201);
    jtbl_006FC1B0[t->act[1]](t);
}

/* Fades the actor out: holds motion 0x14 for 20 frames, then lowers its colour by 8 a frame and hides it. */
void func_00696AA0(Thing *t) {
    u8 level;

    t->unk54A = 4;
    t->unkC94 |= 0x209;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x14;
        func_006050D0(t);
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x14, 0.0f);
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
            t->color[0] = 0xFF;
        } else {
            t->color[0] -= 8;
        }
        level = t->color[0];
        t->color[2] = level;
        t->color[1] = level;
        t->color[3] = level;
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    case 5:
        t->act[2] = 3;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x14, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Hides the actor until byte 0x2E of its enemy set is set, then moves it to action 1, substate 9 with the set's seconds
   to wait. */
void func_00696F70(Thing *t) {
    s16 secs;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->visible = 0;
        t->unkBA3 = 3;
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[0] = 1;
            t->act[1] = 9;
            t->act[2] = 0;
            t->act[3] = 0;
            secs = D_0071A030[t->set].unk41;
            t->unkE = secs * 0x3C / D_0023BF7C;
            FIELD(t, s8, VER(0xC2B, 0xC48)) = 0;
            Nav_GetNodePos((u8 *)t + VER(0xC44, 0xC60), flGetHierarchySI(t->pos, -1));
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
        }
        break;
    }
}

/* Runs the handler for the actor's current substate. */
void func_00697360(Thing *t) {
    D_0023B068[t->act[1]](t);
}

/* Shows the actor in white, 400 units above the height at D_006FC1EC, and puts it in action 1, substate 0xD. */
void func_00697380(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->visible = 1;
    t->unkBA3 = 3;
    t->color[1] = 0xFF;
    t->color[2] = 0xFF;
    t->color[0] = 0xFF;
    t->color[3] = 0xFF;
    t->pos[1] = 400.0f + D_006FC1EC[0];
    t->act[0] = 1;
    t->act[1] = 0xD;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* Saves the actor's action and substate, resets the rest and runs the handler for its variant. */
void save_actor_6c_state(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    D_0023B070[t->unk4](t);
}

/* Picks the actor's next mode (at random unless it came from certain states), puts it in action 1 and sets its
   timers. */
void func_00697430(Thing *t) {
    if (t->unkBA3 == 1 || t->unkBA3 == 2) {
        t->unkBA0 = 0;
    } else if (random_number(1) & 1) {
        t->unkBA0 = 0;
    } else if (random_number(1) & 3) {
        t->unkBA0 = 1;
    } else {
        t->unkBA0 = 8;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
    t->unkC36 = 1;
}

/* Puts the actor in action 1, substate 0xE and resets its timers. */
void choose_actor_6c_primary_one_secondary_e(Thing *t) {
    t->unkBA0 = 0xE;
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(t);
    t->unkC36 = 1;
}

/* Starts the given motion without a blend when it is not playing already, then ticks the animation. */
void ensure_actor_6c_motion_without_blend(Thing *t, s32 motion, f32 start) {
    if (t->unk520 != motion) {
#ifdef VERSION_F2
        func_0057CB50(t, motion, start, 0.0f);
#else
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, 0.0f);
#endif
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Returns the heading from the actor to a point: in the world on the floor (mode 0), else in the frame turned by the
   rotation from the actor's surface to the floor (mode 1) or from there by way of a second axis (mode 2). */
s16 calculate_actor_6c_target_heading(AlignView *v, f32 *target) {
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_006FC280;
    Vec3 a = D_006FC290;
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    switch (v->alignMode) {
    case 0:
        r = func_00346C50(v->pos, target);
        break;
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(v->dir, &b.x, q0);
        flQuatCnv(q0, m);
        func_00340410(&rel.x, target, v->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    case 2:
        build_direction_pair_quaternion_from_normalized_sum_candidate(&a.x, v->dir, q2);
        build_direction_pair_quaternion_from_normalized_sum_candidate(v->dir, &b.x, q1);
        flQuatMul(q2, q1, q0);
        flQuatCnv(q0, m);
        func_00340410(&rel.x, target, v->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    }
    return r;
}
