/* FILE 1 ONLY | game > enemies > licker > licker_f1.c */
/* Licker (type 0).
 *
 * t->unkBA3 says what it holds on to: 0 the floor, 1 a wall, 2 the ceiling. Its actions are in D_006DBBA0: 1 moving
 * (steps in D_006DBBC0), 2 attacking (steps in jtbl_006DBC20), 3 hurt (steps in jtbl_006DBC30), 4 down or
 * dead (steps in jtbl_006DBC50), 5 hidden until its enemy set may start (steps in jtbl_006DBC80). */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "vu0.h"

/* The licker's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xA8];
    f32 fall[3];             /* 0xA8: its speed while it falls */
    u8 padB4[0xD8 - 0xB4];
    f32 move[3];             /* 0xD8: how far to move it this frame, as it is turned */
    f32 push[3];             /* 0xE4: the same, in the room's directions */
    u8 padF0[0x115 - 0xF0];
    u8 unk115;               /* 0x115 (flags) */
    u8 pad116[0x1E8 - 0x116];
    f32 unk1E8;              /* 0x1E8: the length of its motion */
    u8 pad1EC[0xB99 - 0x1EC];
    u8 unkB99;               /* 0xB99: part of the key of the place it comes back at */
    u8 padB9A[0xD00 - 0xB9A];
    f32 normal[3];           /* 0xD00: the normal of the surface it holds on to */
    u8 padD0C[0xD18 - 0xD0C];
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to that surface */
    u8 padD28[0xD2C - 0xD28];
    f32 floorY;              /* 0xD2C: the height of the floor below it */
    u8 padD30[0xD32 - 0xD30];
    s8 unkD32;               /* 0xD32: 0 from frame 18 of its hold on its target until it lets go */
} Licker;

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

/* A scene relocation record: where an enemy comes back. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;

/* The bones of a model that object.h and model.h do not name yet. */
typedef struct {
    u8 unk0[0x860];
    Mat44 *unk860;
    u8 unk864[0x870 - 0x864];
    Mat44 *unk870;
    u8 unk874[0x890 - 0x874];
    Mat44 *unk890;
} ModelBones;

extern f32 D_00239CF0;
extern f32 D_00239E14;
extern f32 D_00239E18; /* 2 pi */
extern f32 D_00239E80;
extern u8 D_0023BF7C; /* frames per game frame */
extern u8 D_00386310[]; /* per enemy set: a timer (0xFF: off) */
extern u32 D_0048AD90[]; /* the event flags */
extern Vec3 D_006DBCD8;
extern Vec3 D_006DBD80;
extern Vec3 D_006DBD90;
extern SpeedRow D_006F4DC0[];
extern f32 D_006F4DC8[][3];
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s32 mode);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void *create_callback_task(void *owner, void *fn);
u16 random_number(s32 n);
void func_340310(s16 x, s16 y, s16 z, f32 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_00340410(f32 *out, f32 *a, f32 *b);
s16 func_346C50(f32 *from, f32 *to);
s32 func_00346C50(f32 *a, f32 *b);
void func_005F0900(Thing *t);
s32 get_first_room_owner(u16 room);
s16 get_oriented_heading(Thing *t);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
s32 pick_response_action(Thing *t);
void flQuatMul(f32 *a, f32 *b, f32 *out);
void reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(Thing *t, f32 *v);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion,
                                                                                     f32 start);
s16 S16_ClampAbs(s16 v, s16 limit);
void select_actor_61c3e0_close_target_action_by_surface_and_vertical_gap_candidate(Thing *t);
void select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(Thing *t);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
void set_ballistic_timer(Thing *t, f32 height, f32 speed);
s32 start_room23_mask_action(Thing *t);
s8 steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(Thing *t);
void task_copy_anchor_matrices_and_apply_motion_window_scale_for_f7_candidate(void *task);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 Thing_TakeCandidateTarget(Thing *t);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);

/* match: passing the table word through a parameter keeps the compiler's operand order of the bit test. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Action 1, step 1. Walks along the route points (motion 6), steering clear of edges and walls, until its wait is over
   or it sees a target. */
void tick_cached_path_walk(Thing *t) {
    s32 frames;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        if (t->unkBE8[0] != 1 || t->unkBE8[1] != 1) {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, t->unkB9D);
        } else {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->unkB9D);
        }
        break;
    case 1:
        frames = t->unkE - 1;
        t->unkE = frames;
        if ((s16)frames < 0) {
            select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t);
        } else {
            if (Thing_PickTarget(t, 250) != 0) {
                select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(t);
            }
            if (steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(t) == 0) {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->unkB9D);
                t->rot[1] += S16_ClampAbs(func_346C50(t->pos, (f32 *)t->unkC44) - t->rot[1], t->unkBDA);
            }
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        break;
    case 10:
    case 11:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Action 1, step 19. Rests, for as long as the event flag numbered in unkC38 is up. When its wait is over it goes to
   step 20 one time in 2. */
void tick_idle_wander(Thing *t) {
    f32 start;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBE8[1] == 0x14) {
            start = 22.0f;
        } else {
            start = 0.0f;
        }
        switch (t->unkBA3) {
        case 0:
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 4, start);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 5, start);
            break;
        }
        activate_actor_animation_track_banks(t);
        t->unkC38 = t->act[3];
        return;
    case 1:
        if (--t->unkE < 0) {
            if (D_0048BF60.unk1D == get_first_room_owner(t->scenario) && (random_number(1) & 1)) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0x14);
                t->act[3] = t->unkC38;
            } else {
                t->unkE = 180 / D_0023BF7C;
            }
            if (!BitSet(D_0048AD90[t->unkC38 >> 5], t->unkC38 & 0x1F)) {
                select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t);
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    case 10:
        t->act[2] = 0;
        break;
    }
}

/* match: built as -O4,s; the lower level keeps the Mat44 address in another place */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* Action 2, step 2. Attacks with motion 0x1C, stretched or shortened to reach its target's height. When it gets hold of
   a player or NPC it goes to step 3, otherwise it rests (action 1, step 13). */
void tick_scaled_height_action(Thing *t) {
    Licker *licker = (Licker *)t;
    DrawObjFull *target = t->target;
    f32 factor;
    f32 height;
    Mat44 *bone;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x1C, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unkC40 = (50.0f + (t->pos[1] - 69.0f - ((ModelBones *)target->model)->unk870->m[3][1])) / 95.0f;
        licker->unk115 &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 7, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1][0]) > 0) {
            licker->unk115 |= 1;
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0xD);
            t->act[2] = 2;
        } else if (t->unkB1E == 1 && Thing_TakeCandidateTarget(t) != 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 2, 3);
        }
        if (t->unkC40 != 1.0f) {
            bone = ((ModelBones *)t->model)->unk890;
            height = t->layers[0].unk0;
            if (height <= 36.0f) {
                factor = 1.0f + (t->unkC40 - 1.0f) / 36.0f * height;
            } else {
                factor = t->unkC40 - (t->unkC40 - 1.0f) / 36.0f * (height - 36.0f);
            }
            flmatScaleFactor33(bone + 1, 1.0f, 1.0f, factor);
        }
        break;
    case 12:
    case 13:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

/* Action 2, step 3. Holds its target: plays motion 0x1D four times at most, stretched to the height between the two,
   until the target is free. Then it lets go with motion 0x1E and rests, or falls (action 3, step 4) when it has no
   health. */
void tick_linked_scaled_action(Thing *t) {
    Licker *licker = (Licker *)t;
    DrawObjFull *target = t->target;
    Vec3 off = D_006DBCD8;
    void *task;
    f32 factor;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x1D, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unkE = 4;
        flvecRotY(&off.x, D_00239E18 * (f32)(get_oriented_heading(t) & 0xFFFF) / 65536.0f);
        t->pos[0] = target->unk38[0] + off.x;
        t->pos[2] = target->unk38[2] + off.z;
        licker->unkD32 = 1;
        break;
    case 1:
        if (t->unkB1E == 4 || target->unk54F != 0xB0) {
            t->act[2]++;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x1E, 0.0f);
        } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->unkE <= 0) {
                t->act[2]++;
                target->unkB1C[2] = 0x63;
                request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x1E, 0.0f);
            }
        }
        if (t->layers[0].unk0 == 18.0f) {
            task = create_callback_task(t, task_copy_anchor_matrices_and_apply_motion_window_scale_for_f7_candidate);
            if (task != NULL) {
                licker->unkD32 = 0;
                ((u8 *)task)[3] = 0x24;
            }
        }
        t->unkC40 =
            (((ModelBones *)t->model)->unk860->m[3][1] - ((ModelBones *)target->model)->unk870->m[3][1]) / 50.0f /
            t->scale[1];
        flmatScaleFactor33(((ModelBones *)t->model)->unk890 + 1, 1.0f, 1.0f, t->unkC40);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0xD);
                t->act[2] = 2;
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 3, 4);
            }
        }
        if (10.0f == t->layers[0].unk0) {
            licker->unkD32 = 1;
        }
        factor = t->unkC40 - (t->unkC40 - 1.0f) / licker->unk1E8 * t->layers[0].unk0;
        factor /= t->scale[2];
        flmatScaleFactor33(((ModelBones *)t->model)->unk890 + 1, 1.0f, 1.0f, factor);
        break;
    case 12:
        t->act[2] = 0;
        break;
    }
}
#pragma pop

/* Action 3, step 3. Is thrown off its wall: leaps away from it, tilts over while it flies, then falls to the floor and
   goes down (action 4). */
#ifdef NON_MATCHING /* 192 instructions, not 191: the original loads 5.0 before it counts act[2] up */
void tick_surface_leap(Thing *t) {
    Licker *licker = (Licker *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x24, 0.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 8.0f)) {
            t->act[2]++;
            *(s16 *)t->unkC = 16 / D_0023BF7C;
            func_003405D0(licker->fall, licker->normal, 5.0f * (f32)(u32)D_0023BF7C);
            licker->fall[1] = 0.0f;
            t->unkD0 = (f32)(u32)D_0023BF7C;
        }
        break;
    case 2:
        licker->fall[1] -= t->unkD0;
        func_003404F0(t->pos, t->pos, licker->fall);
        if (--*(s16 *)t->unkC > 0) {
            licker->normal[1] -= D_00239CF0;
            flvecNormalize(licker->normal);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(licker->tilt, licker->normal, 1);
        } else if (*(s16 *)t->unkC == 0) {
            licker->fall[2] = 0;
            licker->fall[0] = 0;
            licker->normal[1] = -2.0f;
            flvecNormalize(licker->normal);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(licker->tilt, licker->normal, 1);
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->unkBA5 = 1;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x25, 0.0f);
            activate_actor_animation_track_banks(t);
            t->unkC40 = t->pos[1] - (D_00239E80 + licker->floorY);
            if (t->unkC40 == 0.0f) {
                t->unkC40 = D_00239E14;
            }
            t->unkBA3 = 0;
            reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(t, licker->normal);
            set_ballistic_timer(t, t->unkC40, -10.0f);
        }
        break;
    case 3:
        t->unkBA5 = 1;
        licker->fall[1] -= t->unkD0;
        t->pos[1] += licker->fall[1];
        if (--t->unkE < 0 || t->pos[1] <= D_00239E80 + licker->floorY) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 0);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
#endif

/* Action 5, step 1. Stays hidden after it died, with its health back, until its set's timer has run out. Then it comes
   back: at the room's place for it (step 3), or 400 above the floor it died on (step 2). */
void tick_hidden_relocate(Thing *t) {
    Licker *licker = (Licker *)t;
    RelocRecord *record;
    s8 step;

    t->unk54A |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->color[3] = t->color[0] = t->color[1] = t->color[2] = 0xFF;
        t->hp = t->maxHp;
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        break;
    case 1:
        if (D_00386310[t->set] == 0xFF) {
            record = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(
                t->scenario, licker->unkB99, t->unkBAC[9]);
            if (record != NULL) {
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 5, 3);
            } else {
                t->pos[1] = 400.0f + licker->floorY;
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 5, 2);
            }
            step = t->act[1] + 1;
            t->unkC2B = step;
            D_0071A030[t->set].unk2A = step;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}

/* Action 5, step 2. Drops from the ceiling, its motion stretched to the length of the fall, lands and goes to action
   1. */
void tick_height_drop(Thing *t) {
    Licker *licker = (Licker *)t;
    f32 height;

    t->unk54A |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->unkBA3 = 2;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x13, 0.0f);
        height = t->pos[1] - licker->floorY;
        t->unkC40 = height;
        if (height == 0.0f) {
            t->unkC40 = D_00239E14;
        }
        set_ballistic_timer(t, t->unkC40, 0.0f);
        t->unkE *= D_0023BF7C;
        break;
    case 1:
        t->unkBA5 = 1;
        licker->fall[1] -= t->unkD0;
        t->pos[1] += licker->fall[1];
        if (tick_actor_animation_tracks_candidate(t, 20.0f / (f32)t->unkE) > 0) {
            t->act[2]++;
            t->unkBA3 = 0;
            reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate(t, licker->normal);
            t->pos[1] = licker->floorY;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x14, 0.0f);
        }
        if (t->pos[1] < licker->floorY) {
            t->pos[1] = licker->floorY;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC2B = 0;
            D_0071A030[t->set].unk2A = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0);
        }
        break;
    }
}

/* Picks the next action by how it should answer its target: it keeps its distance, goes for it, or attacks when close.
   From the ceiling it sees 300 far and all round, else 600 and only ahead. Returns the answer, -1 when it stays in step
   8, or 0 without a target. */
s32 pick_response_action(Thing *t) {
    s32 code;
    s32 r;
    s32 range;
    f32 far;

    if (t->target == NULL) {
        return 0;
    }
    if (t->unkBA3 == 2) {
        far = 300.0f;
        range = 0x10000;
    } else {
        far = 600.0f;
        range = 0x2AA8;
    }
    code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, range, 0x10, far);
    switch (code) {
    case 1:
        t->act[0] = 1;
        t->act[1] = (random_number(1) & 1) + 5;
        break;
    case 2:
        t->act[0] = 1;
        t->act[1] = (random_number(1) & 1) + 9;
        break;
    case 3:
        r = random_number(1) & 0xF;
        if (r < 4) {
            t->act[0] = 1;
            t->act[1] = 0xC;
        } else if (r < 6) {
            t->act[0] = 1;
            if (t->unkBA3 == 2) {
                t->act[1] = 0xE;
            } else {
                t->act[1] = 0xC;
            }
        } else if (r < 8 && t->unkBE8[0] != 2) {
            select_actor_61c3e0_close_target_action_by_surface_and_vertical_gap_candidate(t);
        } else {
            t->act[0] = 1;
            t->act[1] = 0xD;
        }
        break;
    case 4:
        select_actor_61c3e0_close_target_action_by_surface_and_vertical_gap_candidate(t);
        break;
    default:
        t->act[0] = 1;
        if (t->unkC27 == 6 && t->unkBA3 != 2) {
            t->act[1] = 0x10;
        } else if (t->unkC27 == 4) {
            if (t->act[1] == 8) {
                return -1;
            }
            t->act[1] = 8;
        } else {
            t->act[1] = 0xD;
        }
        break;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return code;
}

/* Turns its matrix as the licker is turned (with the wall or ceiling it holds on to, when it does), moves it by its own
   and the outside movement stored for this frame, and clears both. On the ceiling of scenario 2's room 0x1B it stays
   below z 0x2D78. */
void commit_surface_pose(Thing *t) {
    Licker *licker = (Licker *)t;
    f32 move[3];
    f32 rot[16];
    f32 limit;
    f32 *mtx = t->mtx;

    flmatInit(mtx);
    func_340310(t->rot[0], t->rot[1], t->rot[2], mtx);
    if (t->unkBA3 != 0) {
        flQuatCnv(licker->tilt, rot);
        flmatMul33_2(mtx, rot);
    }
    flvecApplyMat33(move, licker->move, mtx);
    t->pos[0] += move[0] + licker->push[0];
    t->pos[1] += move[1] + licker->push[1];
    t->pos[2] += move[2] + licker->push[2];
    licker->move[2] = 0;
    licker->move[1] = 0;
    licker->move[0] = 0;
    licker->push[2] = 0.0f;
    licker->push[1] = 0.0f;
    licker->push[0] = 0.0f;
    if (D_00306590.scenario == 2 && D_00306590.unk1C == 0x1B && t->unkBA3 == 2) {
        limit = (f32)0x2D78;
        if (!(t->pos[2] <= limit)) {
            t->pos[2] = limit;
        }
    }
    mtx[12] = t->pos[0];
    mtx[13] = t->pos[1];
    mtx[14] = t->pos[2];
}

/* Goes back to the motion of a step (the argument) after a change to another surface. */
void restore_motion_after_surface_transition(Thing *t, s8 kind) {
    switch (kind) {
    case 1:
    case 5:
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 6, 0.0f);
        break;
    case 6:
    case 11:
    case 17:
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 7, 0.0f);
        break;
    case 7:
    case 9:
    case 12:
        if (t->unk520 == 14 || t->unk520 == 16) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xA, 0.0f);
        } else if (t->unk520 == 15 || t->unk520 == 17) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xB, 0.0f);
        }
        break;
    default:
        switch (t->unkBA3) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 1, 0.0f);
            break;
        }
        break;
    }
    activate_actor_animation_track_banks(t);
}

/* The heading from the licker to a point, as seen on the surface it holds on to. */
s16 heading_to_target_aligned_turned(Thing *t, f32 *target) {
    Licker *licker = (Licker *)t;
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_006DBD80;
    Vec3 a = D_006DBD90;
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    switch (t->unkBA3) {
    case 0:
        r = func_00346C50(t->pos, target);
        break;
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(licker->normal, &b.x, q0);
        flQuatCnv(q0, m);
        func_00340410(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    case 2:
        build_direction_pair_quaternion_from_normalized_sum_candidate(&a.x, licker->normal, q2);
        build_direction_pair_quaternion_from_normalized_sum_candidate(licker->normal, &b.x, q1);
        flQuatMul(q2, q1, q0);
        flQuatCnv(q0, m);
        func_00340410(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    }
    return r;
}
