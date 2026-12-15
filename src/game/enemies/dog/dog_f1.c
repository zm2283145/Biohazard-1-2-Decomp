/* FILE 1 ONLY | game > enemies > dog > dog_f1.c */
/* Cerberus, the zombie dog (type 2). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"

/* The dog's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xC0];
    Vec3 vel;                /* 0xC0: how far it moved this frame */
    u8 padCC[0xB99 - 0xCC];
    u8 unkB99;               /* 0xB99: part of the key of the place it comes back at */
    u8 padB9A[0xCE8 - 0xB9A];
    s8 unkCE8;               /* 0xCE8 */
    u8 padCE9[0xCFC - 0xCE9];
    s8 unkCFC;               /* 0xCFC */
    u8 padCFD[0xD0C - 0xCFD];
    f32 unkD0C[3];           /* 0xD0C */
} Dog;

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

extern u8 D_0023BF7C; /* frames per game frame */
extern void *D_0023AC98[];
extern void *D_0023AC9C[];
extern Vec4f *D_0023ACA0[];
extern u8 D_00386310[]; /* per enemy set: a timer (0xFF: off) */
extern SpeedRow D_006F4DC0[];
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(Thing *t);
void Char_FindFloor(Thing *t, f32 *p, s32 want);
void choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(Thing *t);
s8 classify_floor_ahead(Thing *t);
void clear_actor_upper_body_turn_interpolation_offsets_candidate(Thing *t);
void clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(Thing *t);
s32 Coll_IsBlockedOnGrid0(f32 *from, f32 *to, s32 mask, s32 flags, s32 *hit);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
u16 random_number(s32 n);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_340310(s16 x, s16 y, s16 z, f32 *m);
s16 func_00346C50(f32 *from, f32 *to);
s32 get_first_room_owner(u16 slot);
void initialize_actor_primary_four_motion_or_current_action_variant_candidate(Thing *t);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void *memset(void *p, s32 c, u32 n);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
s16 S16_ClampAbs(s16 v, s16 limit);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(Thing *t, s32 act, s32 step);
void select_health_and_runtime_slot_flag_terminal_transition_candidate(Thing *t);
void select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(Thing *t, s32 a);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(Thing *t, s32 motion, f32 start);
s32 test_filtered_segment_along_selected_actor_displacement_length_candidate(Thing *t, f32 length);
s8 test_floor_drops_toward_target(Thing *t);
s32 Thing_IsPlayerHidden(Thing *t, s8 player);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

/* match: the identity wrapper keeps the compiler's operand order of the vertical and depth position adds. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* Action 0. Sets a new dog up and starts the action its set asks for: hidden or asleep (action 5), down (action 4, step
   1) or up and about (action 1). */
void initialize_actor_6055e0(Thing *t) {
    Dog *dog = (Dog *)t;

    func_340310(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    t->visible = 1;
    t->shadow = 1;
    t->unkF0 = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unk1A8 = D_0023AC98[0];
    t->unk1D8 = D_0023AC9C[0];
    t->unkC70 = *D_0023ACA0[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unkC94 |= 0x201;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 4;
    t->unk552 = 0x11;
    dog->unkCE8 = 0;
    dog->unkCFC = 0;
    clear_actor_upper_body_turn_interpolation_offsets_candidate(t);
    memset(t->unkBE8, 0, 4);
    memset(t->unkC, 0, 8);
    if (t->unkC2B != 0) {
        t->act[0] = 5;
        t->act[1] = t->unkC2B - 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
    } else if (D_0071A030[t->set].unk45 & 3) {
        t->act[0] = 4;
        t->act[1] = 1;
        t->act[2] = 5;
        t->act[3] = 0;
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        clear_and_seed_actor_state_countdowns_then_choose_action_variant_candidate(t);
    }
    t->unkC36 = 1;
    initialize_actor_primary_four_motion_or_current_action_variant_candidate(t);
}

/* Action 1, step 4. Runs at its target, turning a little each frame. Picks its next action when the timer runs out,
   when the target is close, ahead and not hidden, or when it is more than 800 away. */
void tick_approach_target(Thing *t) {
    Thing *target = t->target;
    s32 frames;

    if (target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 6, 0.0f);
            activate_actor_animation_track_banks(t);
            break;
        case 1:
            frames = t->unkE - 1;
            t->unkE = frames;
            if ((s16)frames < 0) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else if (!(Thing_IsPlayerHidden(t, target->kind) & 0xFF) && t->unkBD8 < 0x2000 && t->unkBD8 > -0x2000 &&
                       t->unkBD4 < 300.0f) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else if (!(t->unkBD4 <= 800.0f)) {
                choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
            } else {
                t->rot[1] += S16_ClampAbs(t->unkBD8, 0x5B);
            }
            tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
            break;
        }
        select_target_or_fixed_upper_body_turn_and_interpolation_count_candidate(t, 1);
    }
}

/* Action 3, step 5. Falls over an edge in the target's direction, if there is one: rolls down along the floor (motion
   0x24) until the floor ahead is level or a wall stops it, then comes to rest (motion 0x25) and goes to action 4. */
void tick_ledge_recoil(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (test_floor_drops_toward_target(t) == 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
            break;
        }
        if (t->unk520 == 0x23) {
            t->rot[1] += 0x4000;
        }
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x24, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->unkBA5 = 1;
        Char_FindFloor(t, t->pos, 0xFF);
        t->pos[1] = t->unk170;
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1 &&
            (classify_floor_ahead(t) == 0 ||
             test_filtered_segment_along_selected_actor_displacement_length_candidate(t, 60.0f) != 0)) {
            t->act[2]++;
            t->unkC82 = 1;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x25, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
        }
        break;
    }
}

/* Action 5, step 4. Rests, with motions 0x14 and 0x15 in turn, until its set may start. The machine that runs the room
   then has it get up (motion 0x12) and go to action 1. */
void tick_alternating_motion(Thing *t) {
    f32 blend;
    s32 frames;

    t->unk54A |= 5;
    t->unkBA5 = 1;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 2;
        t->visible = 1;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x14, 0.0f);
        activate_actor_animation_track_banks(t);
        t->unk12 = random_number(1) & 3;
        t->act[3] = 0;
        break;
    case 1:
        t->act[2]++;
        t->act[3] ^= 1;
        if (t->act[3] != 0) {
            blend = 0.0f;
            t->unkE = 1;
        } else {
            blend = 30.0f;
            t->unkE = random_number(1) & 3;
        }
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, t->act[3] + 0x14, blend);
        activate_actor_animation_track_banks(t);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            frames = t->unkE - 1;
            t->unkE = frames;
            if ((s16)frames <= 0) {
                t->act[2]--;
            }
        }
        if (D_0048BF60.unk1D == get_first_room_owner(t->scenario) && t->act[3] == 0 && D_0071A030[t->set].unk2E != 0) {
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x12, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC2B = 0;
            D_0071A030[t->set].unk2A = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, 0);
        }
        break;
    }
}

/* Action 5, step 5. Stays hidden after it died, with its health back, until its set's timer has run out. Then it comes
   back: at the room's place for it, resting (action 5, step 3), or where it was, in action 1. */
void tick_hidden_restore_spawn(Thing *t) {
    Dog *dog = (Dog *)t;
    RelocRecord *record;
    s8 step;

    t->unk54A |= 5;
    t->unkBA5 = 1;
    t->unkC82 = 1;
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
                t->scenario, dog->unkB99, t->unkBAC[9]);
            if (record != NULL) {
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 5, 3);
            } else {
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 1, 0);
            }
            if (t->act[0] == 5) {
                step = t->act[1] + 1;
                t->unkC2B = step;
                D_0071A030[t->set].unk2A = step;
            } else {
                t->unkC2B = 0;
                D_0071A030[t->set].unk2A = 0;
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}

/* Moves the dog by its motion's movement this frame, turned and scaled as the dog is. */
void accumulate_root_translation(Thing *t) {
    Dog *dog = (Dog *)t;
    f32 rot[16];
    f32 scale[16];

    flmatInit(rot);
    if (t->act[0] == 3 && t->act[1] == 5) {
        func_340310(0, t->rot[1], 0, rot);
    } else {
        func_340310(t->rot[0], t->rot[1], t->rot[2], rot);
    }
    if (t->act[0] == 5 && t->act[1] == 3) {
        flmatMakeScale(scale, t->unkC40, 1.0f, t->unkC40);
        flmatMul33_2(rot, scale);
    } else if (!(t->unk54A & 8)) {
        flmatMakeScale(scale, t->scale[0], 1.0f, t->scale[2]);
        flmatMul33_2(rot, scale);
    }
    t->unk54A &= ~8;
    flvecApplyMat33(&dog->vel.x, t->unk4E4, rot);
    dog->vel.x *= t->unkF0;
    dog->vel.y *= t->unkF0;
    dog->vel.z *= t->unkF0;
    t->pos[0] += dog->vel.x;
    t->pos[1] = IdF32(t->pos[1] + dog->vel.y);
    t->pos[2] = IdF32(t->pos[2] + dog->vel.z);
}

/* Whether a wall is within length of the dog in the direction it moves. */
s32 test_filtered_segment_along_selected_actor_displacement_length_candidate(Thing *t, f32 length) {
    Dog *dog = (Dog *)t;
    Vec3 end;
    Vec3 dir;
    s32 hit;
    f32 len;

    if (length == 0.0f) {
        return 0;
    }
    if (t->act[0] == 2 && t->act[1] == 0 && t->act[2] == 5) {
        dir.x = dog->unkD0C[0];
        dir.y = 0.0f;
        dir.z = dog->unkD0C[2];
    } else if (t->act[0] == 3 && t->act[1] == 5 && t->act[2] == 1) {
        dir.x = dog->vel.x;
        dir.y = 0.0f;
        dir.z = dog->vel.z;
    } else {
        dir = dog->vel;
    }
    len = flvecCalcLength(&dir.x);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(&dir.x, &dir.x, length / len);
    func_003404F0(&end.x, &dir.x, t->pos);
    return Coll_IsBlockedOnGrid0(t->pos, &end.x, 0x20FFFF, 0, &hit) != 0;
}

/* Looks 120 ahead for a wall. When there is one, returns for how many frames to turn and gives the turn per frame, away
   from the wall; returns 0 when the way is clear. */
s16 count_obstacle_turn_steps(Thing *t, s16 *turnStep) {
    Dog *dog = (Dog *)t;
    s16 steps = 0;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    s16 diff;
    s16 wallAngle;
    s16 speed;
    f32 len;

    len = flvecCalcLength(&dog->vel.x);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(&step.x, &dog->vel.x, 120.0f / len);
    func_003404F0(&end.x, &step.x, t->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            t->pos, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) != 0) {
        wallAngle = func_00346C50(&normal.x, &origin.x);
        diff = func_00346C50(t->pos, &hit.x) - wallAngle;
        speed = D_0023BF7C * 0x50;
        if (diff < 0) {
            steps = (diff + 0x4000) / speed + 10;
            *turnStep = -speed;
        } else {
            steps = (0x4000 - diff) / speed + 10;
            *turnStep = speed;
        }
    }
    return steps;
}

/* Looks 150 ahead for a wall. When there is one and the target is in front of the dog, starts a turn away from the wall
   (motion 0xA or 9, its length in unk12) and returns 2; with the target behind it returns 1. Returns 0 when the way is
   clear. */
s32 start_wall_turn_motion(Thing *t, s16 *turnStep) {
    Dog *dog = (Dog *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    s16 wallAngle;
    s16 diff;
    s16 speed;
    f32 len;

    len = flvecCalcLength(&dog->vel.x);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(&step.x, &dog->vel.x, 150.0f / len);
    func_003404F0(&end.x, &step.x, t->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            t->pos, &end.x, &hit.x, &normal.x, 0x20FFFF, 0, &kind) != 0) {
        if (t->unkBD8 < 0x4000 && t->unkBD8 > -0x4000) {
            wallAngle = func_00346C50(&normal.x, &origin.x);
            diff = func_00346C50(t->pos, &hit.x) - wallAngle;
            speed = D_0023BF7C * 0x139;
            if (diff < 0) {
                switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0xA, 0.0f);
                t->unk12 = (diff + 0x4000) / speed + 10;
                *turnStep = -speed;
            } else {
                switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 9, 0.0f);
                t->unk12 = (0x4000 - diff) / speed + 10;
                *turnStep = speed;
            }
            activate_actor_animation_track_banks(t);
            return 2;
        }
        return 1;
    }
    return 0;
}
