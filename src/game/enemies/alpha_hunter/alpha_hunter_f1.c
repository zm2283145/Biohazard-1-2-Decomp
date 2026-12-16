/* FILE 1 ONLY | game > enemies > alpha hunter > alpha_hunter_f1.c */
/* The alpha hunter, MA-124 (enemy type 22).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] where in the step it is. This file holds:
 *
 *   action 1, moving     step 1 tick_roam_along_route, 3 tick_approach_by_distance, 4 tick_close_approach,
 *                        6 tick_forward_hop
 *   action 2, attacking  step 1 tick_turn_around, 3 tick_turn_around_yaw_offset, 5 tick_turn_around_response
 *   action 3, hurt       step 2 tick_hit_recovery
 *   action 4, down       step 4 tick_fade_out_and_relocate
 *   action 10, arriving  step 2 tick_alpha_activation, 3 tick_wait_for_scene_bit
 *
 * The tables of steps are D_006DAE50 (action 1) and those after it. How it chooses a step and changes its motion is in
 * src/game/enemies/alpha_hunter/alpha_hunter_2.c. */

#include "common.h"
#include "thing.h"
#include "enemy.h"

/* The speeds of a walk. */
typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

/* Where an enemy comes back after it died. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 yaw;
    s32 pos[3];
} RelocRecord;

/* A pose source: two pointers to four floats that are copied into the thing. */
typedef struct {
    Vec4f *pose0;
    Vec4f *pose;
} PoseSource;

extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_00239E3C;          /* the pull of gravity on a hop */
extern u8 D_00386310[];         /* per enemy set: a timer (0xFF: off) */
extern u32 D_0048AD90[];        /* the scene's flags */
extern u8 D_0048AEB0[];         /* per room: its variant */
extern PoseSource *D_006F4CD8[];
extern SpeedRow D_006F4DC0[];
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(Thing *t);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void func_005AF150(Thing *t);
void func_005E3A90(Thing *t);
void func_005E3AF0(Thing *t, s32 aim);
s32 AlphaHunter_TryStartAttack(Thing *t);
void func_006050D0(Thing *t);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(Thing *t, s32 a);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void save_actor_60f710_state_transition_and_select_event_code_candidate(Thing *t, s32 a, s32 b);
s8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(Thing *t);
void set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(Thing *t);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(Thing *t, s32 motion);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 Thing_TurnBy(Thing *t, s16 diff, s16 step);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
void turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(Thing *t, f32 *to, s32 limit);
void turn_actor_toward_xyz_via_signed_heading_error_and_bounded_step_candidate(Thing *t, f32 *to, s16 step);

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
f32 func_003400C0(s32 angle);
f32 func_00340100(s32 angle);
void func_003404F0(f32 *out, f32 *a, f32 *b);

/* Whether flag `bit` of a word is set. match: passing the table word through a parameter keeps the compiler's operand
   order of the bit test. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Action 1, step 1. Walks along its route until its timer ends, then chooses to idle or roam again. When it notices
   someone it waits out a reaction time, and goes for them if they are still there. */
void tick_roam_along_route(Thing *t) {
    s32 frames;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 1);
        activate_actor_animation_track_banks(t);
        refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, t->unkB9D);
        break;
    case 1:
        frames = t->unkE - 1;
        t->unkE = frames;
        if ((s16)frames <= 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
        } else {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->unkB9D);
            turn_actor_toward_xyz_via_signed_heading_error_and_bounded_step_candidate(t, (f32 *)t->unkC44, t->unkBDA);
            if (Thing_PickTarget(t, 0xFA) != 0) {
                t->act[2]++;
                *(s16 *)t->unkC = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
            }
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        break;
    case 2:
        frames = *(s16 *)t->unkC - 1;
        *(s16 *)t->unkC = frames;
        if ((s16)frames <= 0) {
            if (Thing_PickTarget(t, 0xFA) != 0) {
                set_actor_60f710_primary_one_secondary_three_and_reseed_candidate(t);
            } else {
                t->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        break;
    }
}

/* Action 1, step 3. Closes in on its target, with motion 1 from more than 200 away and motion 2 nearer; it does not
   change between them in the first half second. Goes to step 0 when it loses the target and to step 4 when the timer
   runs out. */
void tick_approach_by_distance(Thing *t) {
    s32 frames;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
        *(s16 *)t->unk10 = 30 / D_0023BF7C;
        if (t->unkBD4 <= 200.0f) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 2);
            *(s16 *)t->pad098 = 1;
        } else {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 1);
            *(s16 *)t->pad098 = 0;
        }
        activate_actor_animation_track_banks(t);
        func_005E3A90(t);
        break;
    case 1:
        if (*(s16 *)t->unkC != 0) {
            frames = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = frames;
            if ((s16)frames <= 0) {
                *(s16 *)t->unkC = 0;
            }
        } else if (AlphaHunter_TryStartAttack(t) != 0) {
            func_005E3A90(t);
            break;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
        turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(t, (f32 *)t->unkC44, 0x200);
        func_005E3AF0(t, 1);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC38);
        if (*(s16 *)t->unk10 == 0) {
            if (*(s16 *)t->pad098 != 0) {
                if (!(t->unkBD4 <= 200.0f)) {
                    switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 1);
                    activate_actor_animation_track_banks(t);
                    *(s16 *)t->pad098 = 0;
                }
            } else if (t->unkBD4 <= 200.0f) {
                switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 2);
                activate_actor_animation_track_banks(t);
                *(s16 *)t->pad098 = 1;
            }
        } else {
            frames = *(s16 *)t->unk10 - 1;
            *(s16 *)t->unk10 = frames;
            if ((s16)frames <= 0) {
                *(s16 *)t->unk10 = 0;
            }
        }
        if (!(Thing_PickTarget(t, 0xFA) & 0xFF)) {
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 1, 0);
            break;
        }
        frames = t->unkE - 1;
        t->unkE = frames;
        if ((s16)frames <= 0) {
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 1, 4);
        }
        break;
    }
}

/* Action 1, step 4. Closes in on its target with motion 3, with a half turn first when the target is within 200 and
   almost behind it. Goes to step 0 when it loses the target and to step 3 when the timer runs out. */
void tick_close_approach(Thing *t) {
    s32 frames;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 3);
        activate_actor_animation_track_banks(t);
        func_005E3A90(t);
        break;
    case 1:
        if (*(s16 *)t->unkC != 0) {
            frames = *(s16 *)t->unkC - 1;
            *(s16 *)t->unkC = frames;
            if ((s16)frames <= 0) {
                *(s16 *)t->unkC = 0;
            }
        } else if (AlphaHunter_TryStartAttack(t) != 0) {
            func_005E3A90(t);
            break;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
        turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(t, (f32 *)t->unkC44, 0x200);
        func_005E3AF0(t, 1);
        if (!(Thing_PickTarget(t, 0xFA) & 0xFF)) {
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 1, 0);
            break;
        }
        frames = t->unkE - 1;
        t->unkE = frames;
        if ((s16)frames <= 0) {
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 1, 3);
            break;
        }
        if (t->unkBD4 <= 200.0f && (t->unkBD8 >= 0x6000 || t->unkBD8 < -0x5FFF)) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1C);
            func_005E3A90(t);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 1;
            t->rot[1] = t->rot[1] - 0x8000;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 3);
            activate_actor_animation_track_banks(t);
            func_005E3A90(t);
        }
        break;
    }
}

/* Action 1, step 6. A hop: plays the take-off, leaves the ground on frame 18 at 20 a frame along its heading and 32
   up, falls until it lands, plays the landing and chooses what to do next. */
void tick_forward_hop(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 4);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 18.0f)) {
            t->act[2]++;
            t->unkCC = 20.0f * func_003400C0(t->rot[1]);
            t->unkD0 = 32.0f;
            t->unkD4 = 20.0f * func_00340100(t->rot[1]);
            t->unkBA5 = 1;
        }
        break;
    case 2:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++;
        }
        break;
    case 3:
        t->unkC70 = *D_006F4CD8[0]->pose;
        t->unk1AC = t->unkC70;
        t->unk1BC = t->unk1AC;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = floorY;
            t->unkBA5 = 0;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 5);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
        }
        break;
    }
}

/* Action 2, step 1. Turns to its target, with a half turn (motion 0x1C) first when the target is far behind, then
   plays motion 0x13 and chooses what to do next. */
void tick_turn_around(Thing *t) {

    switch (t->act[2]) {
    case 0:
        *(s16 *)t->unk10 = t->unkBD8 + t->rot[1];
        if (t->unkBD8 >= 0x5000 || t->unkBD8 < -0x4FFF) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1C);
        } else {
            t->act[2] += 2;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0);
        }
        t->parts[33] &= 0xFE;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] = t->rot[1] - 0x8000;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 0);
        }
        break;
    case 2:
        if (Thing_TurnBy(t, *(s16 *)t->unk10 - t->rot[1], 0x800) != 0) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x13);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
        }
        break;
    }
}

/* Action 2, step 3. As step 1, but plays motion 0x15, which leaves it turned 0x5000 further. */
void tick_turn_around_yaw_offset(Thing *t) {

    switch (t->act[2]) {
    case 0:
        *(s16 *)t->unk10 = t->unkBD8 + t->rot[1];
        if (t->unkBD8 >= 0x5000 || t->unkBD8 < -0x4FFF) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1C);
        } else {
            t->act[2] += 2;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0);
        }
        t->parts[33] &= 0xFE;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] = t->rot[1] - 0x8000;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 0);
        }
        break;
    case 2:
        if (Thing_TurnBy(t, *(s16 *)t->unk10 - t->rot[1], 0x800) != 0) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x15);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 0);
            t->rot[1] = t->rot[1] + 0x5000;
            choose_actor_60f710_next_target_action_or_secondary_three_candidate(t);
        }
        break;
    }
}

/* Action 2, step 5. As step 1, but plays motion 0x1F and then goes to action 1, step 2 (standing). */
void tick_turn_around_response(Thing *t) {

    switch (t->act[2]) {
    case 0:
        *(s16 *)t->unk10 = t->unkBD8 + t->rot[1];
        if (t->unkBD8 >= 0x5000 || t->unkBD8 < -0x4FFF) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1C);
        } else {
            t->act[2] += 2;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0);
        }
        t->parts[33] &= 0xFE;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->rot[1] = t->rot[1] - 0x8000;
            request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 0);
        }
        break;
    case 2:
        if (Thing_TurnBy(t, *(s16 *)t->unk10 - t->rot[1], 0x800) != 0) {
            t->act[2]++;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x1F);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            save_actor_60f710_state_transition_and_select_event_code_candidate(t, 1, 2);
        }
        break;
    }
}

/* Action 3, step 2. Plays motion 0xC, or 0xD when unkB1F is set, then goes to action 4: to step 1 or 3 while it
   lives; when dead to step 0 or 2, or to 4 when byte 0x44 of its set is 1. */
void tick_hit_recovery(Thing *t) {
    u8 direction;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        direction = t->unkB1F;
        *(s16 *)t->unk10 = direction;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t,
            (s16)direction != 0 ? 0xDU : 0xCU);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                if (*(s16 *)t->unk10 != 0) {
                    if (D_0071A030[t->set].unk43[1] == 1) {
                        save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 4);
                    } else {
                        save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 2);
                    }
                } else if (D_0071A030[t->set].unk43[1] == 1) {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 4);
                } else {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 0);
                }
            } else if (*(s16 *)t->unk10 != 0) {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 3);
            } else {
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 1);
            }
        }
        break;
    }
}

/* Action 4, step 4. Dead: lies still, fades out and is hidden. Once its set's timer is off and there is a place for
   it to come back, it goes there with full health and starts action 10. */
void tick_fade_out_and_relocate(Thing *t) {
    RelocRecord *record;
    u8 level;
    s32 frames;

    t->unk54A = 4;
    t->unkC94 |= 0x209;
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x14;
        func_006050D0(t);
        if (t->unkBA3 == 1) {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0xE);
        } else {
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0xF);
        }
        break;
    case 1:
        frames = t->unkE - 1;
        t->unkE = frames;
        if ((s16)frames <= 0) {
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
        t->color[3] = t->color[1] = t->color[2] = level;
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 3:
        t->unk54A |= 1;
        t->visible = 0;
        if (D_00386310[t->set] == 0xFF) {
            record = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(t->scenario,
                D_0048AEB0[t->scenario], t->unkBAC[9]);
            if (record != NULL) {
                D_0071A030[t->set].unk45 = 0;
                D_0071A030[t->set].unk43[0] = record->unk1;
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
                t->hp = t->maxHp;
                t->unkBA5 = 1;
                save_actor_60f710_state_transition_and_select_event_code_candidate(t, 0xA, record->unk0);
            }
        }
        break;
    }
}

/* Action 10, step 2. Waits until its set starts and then as many seconds as the set says, plays motion 0x19 and then
   0x18 while its alpha (unkCA1) runs down from 0xFF, and chooses to idle or roam. */
void tick_alpha_activation(Thing *t) {
    s32 frames;

    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->unkBA3 = 0;
        t->unk199 = 0x64;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            t->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        tick_actor_animation_tracks_candidate(t, 0.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 0.0f);
        frames = t->unkE - 1;
        t->unkE = frames;
        if ((s16)frames <= 0) {
            t->act[2]++;
            t->unkE = 0x1E;
            t->unkCA0 = 1;
            t->unkCA1 = 0xFF;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x19);
            func_005AF150(t);
        }
        break;
    case 3:
        if (t->unkCA1 >= 3) {
            t->unkCA1 -= 3;
        } else {
            t->unkCA1 = 0;
        }
        frames = t->unkE - 1;
        t->unkE = frames;
        if ((s16)frames <= 0) {
            t->act[2]++;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2] = 5;
            t->parts[1] = 0;
            t->unkCA0 = -1;
            t->unkCA1 = 0xFF;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x18);
        }
        break;
    case 4:
        if (t->unkCA1 >= 0x3C) {
            t->unkCA1 -= 0x3C;
        } else {
            t->unkCA1 = 0;
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->parts[1] = 0;
            t->unkCA0 = -1;
            t->unkCA1 = 0xFF;
            switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(t, 0x18);
            t->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(t);
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
        }
        break;
    }
}

/* Action 10, step 3. Waits until its set starts, then until the scene flag in unkBAC[5] is set (0: none), then as
   many seconds as the set says, and chooses to idle or roam. */
void tick_wait_for_scene_bit(Thing *t) {
    u8 bit;
    s32 sbit;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(t, 0);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (D_0071A030[t->set].unk2E != 0) {
            t->unkE = (s16)D_0071A030[t->set].unk41 * 60 / D_0023BF7C;
            sbit = t->unkBAC[5];
            if (sbit == 0 || BitSet(D_0048AD90[(u8)sbit >> 5], (u8)sbit & 0x1F)) {
                t->act[2] = 3;
            } else {
                t->act[2]++;
            }
            t->unkC2B = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        bit = t->unkBAC[5];
        if (BitSet(D_0048AD90[bit >> 5], bit & 0x1F)) {
            t->act[2]++;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(t);
        }
        break;
    }
}
