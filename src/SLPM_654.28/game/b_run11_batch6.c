/* GAME.BIN (File 1 only): actor motion ticks that walk toward a stored destination, and a float key table evaluator (run 11) */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad[0xC44];
    f32 x;
    f32 y;
    f32 z;
} DestView;

typedef struct {
    u8 pad[0xD6C];
    f32 x;
    f32 y;
    f32 z;
} RegionView;

typedef struct {
    u8 pad[0xD48];
    f32 x;
    f32 y;
    f32 z;
} GoalView;

typedef struct {
    f32 v;
    s32 t;
} KeyPair;

extern f32 D_00239D80;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 step);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
f32 func_00341860(f32 x);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
s16 func_00346C50(const f32 *a, const f32 *b);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void step_actor_five_units_toward_horizontal(Thing *t, f32 *goal, f32 threshold);

/* Ticks the animation, then (unless the vertical/state admission and the height transition apply) turns toward the stored
   destination; within 50 units it routes to the category handler, else the direction byte 1 or -1 enters state 1 step
   0xF or 0x10. */
void approach_program_destination(Thing *t) {
    f32 dx;
    f32 dz;
    s8 d;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), t->unkBDA);
        dx = ((DestView *)t)->x - t->pos[0];
        dz = ((DestView *)t)->z - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        d = t->unkD45;
        if (d == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0xF);
        } else if (d == -1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x10);
        }
    }
}

/* Like approach_program_destination, but probes ahead of the actor first and enters
   state 1 step 0x12 when the probe reports a hit. */
void func_006680F0(Thing *t) {
    f32 dx;
    f32 dz;
    f32 dist;
    f32 hit[3];
    f32 normal[3];
    f32 off[3];

    tick_actor_animation_tracks_candidate(t, D_00239D80);
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), t->unkBDA);
        dx = ((DestView *)t)->x - t->pos[0];
        dz = ((DestView *)t)->z - t->pos[2];
        dist = func_00341860(dx * dx + dz * dz);
        off[0] = 0.0f;
        off[1] = 110.0f;
        off[2] = 100.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off, t->rot[1], hit, normal) == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x12);
            return;
        }
        if (dist <= 50.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* The same walk as approach_program_destination, run while the animation is not in
   its second state or the admission tests fail. */
void func_00668D70(Thing *t) {
    f32 dx;
    f32 dz;

    if (tick_actor_animation_tracks_candidate(t, 1.0f) != 2 || test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 ||
        select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), t->unkBDA);
        dx = ((DestView *)t)->x - t->pos[0];
        dz = ((DestView *)t)->z - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* Turns toward the region's heading, starting motion 0x69 when the turn completes, and moves five units toward the stored
   destination until it is within five units of it. */
void align_to_region_heading(Thing *t) {
    f32 dx;
    f32 dz;
    s16 yaw;

    FIELD(t, s8, 0xC82) = 1;
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s16, 0x10) - t->rot[1], 0x100) != 0) {
        t->act[2]++;
        func_00678E60(t, 0x69, 0);
        activate_actor_animation_track_banks(t);
    }
    dx = ((RegionView *)t)->x - t->pos[0];
    dz = ((RegionView *)t)->z - t->pos[2];
    if (!(func_00341860(dx * dx + dz * dz) <= 5.0f)) {
        yaw = func_00346C50(t->pos, (f32 *)((u8 *)t + 0xD6C));
        t->pos[0] = t->pos[0] + 5.0f * func_003400C0(yaw);
        t->pos[2] = t->pos[2] + 5.0f * func_00340100(yaw);
    }
}

/* While the paired actor (0x24) has bit 29 set, probes ahead and walks toward the goal while the probe state is 2;
   otherwise starts motion 0x59. Without a partner it takes the category route. */
void tick_paired_probe_until_state_differs(Thing *t) {
    f32 hit[3];
    f32 normal[3];
    f32 off[3];
    Thing *other;

    other = *(Thing **)((u8 *)t + 0x24);
    FIELD(t, s8, 0xC82) = 1;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (other == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (!(FIELD(other, s32, 0xBA0) & 0x20000000)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    off[0] = 0.0f;
    off[1] = 110.0f;
    off[2] = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, off, t->rot[1], hit, normal) != 2) {
        t->act[2]++;
        t->parts[33] |= 1;
        func_00678E60(t, 0x59, 0);
        return;
    }
    step_actor_five_units_toward_horizontal(t, (f32 *)((u8 *)t + 0xC44), 10.0f);
}

/* Turns toward the stored yaw and moves five units toward the stored point until it is within five units, then ticks the
   animation. */
void func_00673CA0(Thing *t) {
    f32 dx;
    f32 dz;
    s16 yaw;

    FIELD(t, s16, 0x54A) = 4;
    FIELD(t, s8, 0xC82) = 1;
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s32, 0xAC8) - t->rot[1], 0x80) != 0) {
        t->act[2]++;
    }
    dx = ((GoalView *)t)->x - t->pos[0];
    dz = ((GoalView *)t)->z - t->pos[2];
    if (!(func_00341860(dx * dx + dz * dz) <= 5.0f)) {
        yaw = func_00346C50(t->pos, (f32 *)((u8 *)t + 0xD48));
        t->pos[0] = t->pos[0] + 5.0f * func_003400C0(yaw);
        t->pos[2] = t->pos[2] + 5.0f * func_00340100(yaw);
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Linear interpolation over n (value, time) pairs at time t; past the last pair it returns the last value and sets *end. */
f32 evaluate_float_time_pairs_linear_and_mark_end_candidate(KeyPair *k, s32 t, s32 n, s32 *end) {
    s32 i;
    s32 j;
    KeyPair *p;
    KeyPair *q;
    f32 r;

    for (i = 0; i < n; i++) {
        if (k[i].t > t) {
            break;
        }
    }
    if (i == n) {
        *end = 1;
        return k[i - 1].v;
    }
    if (i == 0) {
        return k[0].v;
    }
    j = i - 1;
    q = &k[j];
    p = &k[i];
    r = (f32)(t - q->t) / (f32)(p->t - q->t);
    return q->v + r * (p->v - q->v);
}

typedef struct {
    u8 pad0[2];
    u8 type; /* 0x02 */
    u8 kind; /* 0x03 */
    u8 pad4[0xAB9 - 4];
    u8 resource; /* 0xAB9 */
    u8 padABA[0xB99 - 0xABA];
    u8 base; /* 0xB99 */
    u8 padB9A;
    u8 variant; /* 0xB9B */
} SlotActorView;

typedef struct {
    u8 pad0;
    u8 unk1; /* 0x01 */
    u8 pad2;
    u8 unk3; /* 0x03 */
    u8 unk4; /* 0x04 */
    u8 pad5;
    u8 model; /* 0x06 */
    u8 program; /* 0x07 */
    u8 cursor; /* 0x08 */
    u8 unk9; /* 0x09 */
    u8 unkA; /* 0x0A */
    u8 pad0B[0x20 - 0x0B];
    u8 pose[0x40]; /* 0x20 */
} SceneSlot;

typedef struct {
    u16 mask;
    u8 pad2[10];
} SlotMask;

extern SlotMask D_48AFB4[];
extern u8 D_470090[];
extern u8 *D_006ED840[];
extern u8 D_006ED780[];

s32 find_first_byte_id(s8 sel);
void bind_model_slot_to_external_pose_and_copy_current_pose(s8 model, void *pose);

/* Claims the scene slot of an actor's model and picks the interaction program the slot plays from its resource. */
void admit_actor_scene_slot_and_choose_interaction_matrix_program_candidate(SlotActorView *o, s8 model);
#ifdef NON_MATCHING   /* same 257 instructions, 69 words differ: the original keeps the actor in s0, the slot in s1 and the model in s2; this build uses s2, s0 and s1 */
void admit_actor_scene_slot_and_choose_interaction_matrix_program_candidate(SlotActorView *o, s8 model) {
    SceneSlot *slot;
    u8 *script;
    u16 scene;
    u8 id;

    id = find_first_byte_id(model);
    scene = *(u16 *)0x3065AC;
    if (D_48AFB4[scene].mask & (1 << id)) {
        return;
    }
    slot = (SceneSlot *)(D_470090 + id * 0x60 + 0x4730);
    if (o->type == 0) {
        if (*(u8 *)0x48BF7D != o->kind) {
            if (slot->unk4 != 0) {
                return;
            }
        }
    } else if (slot->unk4 != 0) {
        return;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, slot->pose);
    slot->model = model;
    slot->unk3 = 1;
    slot->unk4 = 1;
    switch (o->type) {
    case 0:
    case 1:
        switch (o->resource) {
        case 2: slot->program = 0; break;
        case 1: slot->program = 1; break;
        case 6: slot->program = 2; break;
        case 5: slot->program = 3; break;
        case 0x1A: slot->program = 4; break;
        case 0x29: slot->program = 0x16; break;
        case 0x1D: slot->program = 5; break;
        case 0x1E: slot->program = 6; break;
        case 0x20: slot->program = 7; break;
        case 0x1F: slot->program = 8; break;
        case 0x2E: slot->program = 0x23; break;
        case 0x2F: slot->program = 9; break;
        case 0x30: slot->program = 0x17; break;
        }
        script = D_006ED840[slot->program];
        slot->cursor = 0;
        slot->unkA = script[slot->cursor];
        slot->cursor++;
        slot->unk1 = D_006ED780[script[slot->cursor] * 2];
        if (o->variant != 2) {
            slot->unk9 = o->base + script[slot->cursor] * 4;
        } else {
            slot->unk9 = o->base + (script[slot->cursor] * 4 + 2);
        }
        break;
    case 2:
        switch (o->resource) {
        case 2: slot->program = 0xA; break;
        case 1: slot->program = 0xB; break;
        case 6: slot->program = 2; break;
        case 5: slot->program = 3; break;
        case 0x1A: slot->program = 4; break;
        case 0x29: slot->program = 0x16; break;
        case 0x1D: slot->program = 5; break;
        case 0x1E: slot->program = 6; break;
        case 0x20: slot->program = 7; break;
        case 0x1F: slot->program = 8; break;
        }
        script = D_006ED840[slot->program];
        slot->cursor = 0;
        slot->unkA = script[slot->cursor];
        slot->cursor++;
        slot->unk1 = D_006ED780[script[slot->cursor] * 2];
        slot->unk9 = script[slot->cursor] * 4;
        break;
    }
}
#endif
