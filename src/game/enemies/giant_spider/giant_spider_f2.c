/* FILE 2 ONLY | game > enemies > giant spider > giant_spider_f2.c */
/* Giant spider (type 7).
 *
 * t->unkBA3 says what it holds on to: 0 the floor, 1 a wall, 2 the ceiling. Its actions are in D_0073E030: 1 moving
 * (steps in D_0073E050), 2 attacking, 3 hurt (steps in jtbl_0073E090), 4 down or dead (steps in
 * jtbl_0073E0A0). */

#include "common.h"
#include "thing.h"
#include "enemy.h"

/* The spider's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xAC];
    f32 fallSpeed;           /* 0xAC */
    u8 padB0[0xD18 - 0xB0];
    f32 normal[3];           /* 0xD18: the wall's normal */
    u8 padD24[0xD30 - 0xD24];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
} GiantSpider;

extern u8 D_0023BF7C; /* frames per game frame */
extern EnemySet D_0071A030[];
extern void (*D_0073E050[])(Thing *t); /* the steps of action 1 */
extern void (*jtbl_0073E090[])(Thing *t); /* the steps of action 3 */
extern void (*jtbl_0073E0A0[])(Thing *t); /* the steps of action 4 */

void activate_actor_animation_track_banks(Thing *t);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);
void consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90(Thing *t);
u16 random_number(s32 n);
void func_003404F0(f32 *out, f32 *a, f32 *b);
f32 func_00341860(f32 x); /* square root */
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void init_action_wait_timers(Thing *t);
s16 S16_ClampAbs(s16 v, s16 limit);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

/* Action 1. Looks at the players and the enemies, picks a target in steps 3 to 6 and runs the step. */
void dispatch_actor_6cf0c0_primary_one(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 3);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        Thing_PickTarget(t, 250);
    }
    D_0073E050[t->act[1]](t);
}

/* Action 1, step 3. Stands still (motion 0) until its wait is over, then picks its next action. */
void f2_func_006AD690(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 5. Turns on the spot to its target, at most 0xCC a game frame, until it almost faces it or its wait is
   over. */
void turn_actor_6cf0c0_toward_peer_until_bearing_or_timer_threshold_candidate(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBD8 < 0) {
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 7, 0.0f);
        } else {
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 8, 0.0f);
        }
        t->unk9A = D_0023BF7C * 0xCC;
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (--t->unkE < 0 || (t->unkBD8 < 0x800 && t->unkBD8 > -0x800)) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->unkBD8, t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 3. Marks its set as hit and runs the step. Without health its byte at 0x32 is 0xFF. */
void func_006AE560(Thing *t) {
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    D_0071A030[t->set].unk45 |= 0x10;
    jtbl_0073E090[t->act[1]](t);
}

/* Action 4. Lets go of what it held on to and runs the step. Without health its byte at 0x32 is 0xFF. */
void func_006AEBE0(Thing *t) {
    if (t->hp <= 0) {
        t->unk32 = 0xFF;
    }
    if (t->act[2] == 0) {
        t->unkBA3 = 0;
    }
    jtbl_0073E0A0[t->act[1]](t);
}

/* Action 4, step 0. Goes down with motion 0xF, then lies there (step 1) or is dead (step 2). */
void func_006AEC20(Thing *t) {
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xF, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 1);
            } else {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 2);
            }
        }
        break;
    }
}

/* Action 4, step 1. Gets up with motion 0x11, then picks its next action. */
void func_006AECE0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x11, 0.0f);
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 0);
            } else {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
            }
        }
        break;
    }
}

/* Action 4, step 4. Gets up with motion 0x10, then picks its next action. */
void func_006AEFA0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x10, 0.0f);
        t->unkC2E = 0;
        D_0071A030[t->set].unk45 = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                save_actor_6d_state_and_initialize_requested_action_candidate(t, 4, 0);
            } else {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
            }
        }
        break;
    }
}

/* Starts action 1 at a random step: 0 to 2, or 0 or 1 after step 2. */
void choose_actor_6d_random_primary_one_substate_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 2) {
        t->act[1] = random_number(1) & 1;
    } else {
        t->act[1] = random_number(1) % 3;
    }
    init_action_wait_timers(t);
    t->unkC36 = 7;
}

/* Picks the side to turn to (act[3]) in action 1, step 2. */
void randomize_actor_6d_phase_b(Thing *t) {
    if (t->act[0] == 1) {
        /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
        switch (t->act[1]) {
        case 2:
            t->act[3] = (u16)random_number(1) & 1;
            break;
        }
    }
}

/* Keeps it on its wall: looks 100 units into the wall and moves it onto the point hit, when that has bits 0 and 20 of
   its kind set. Only on a wall. */
void snap_actor_6d_to_support_trace_plus_alignment_vector_candidate_006A0CC0(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    GiantSpider *spider = (GiantSpider *)t;

    if (t->unkBA3 == 1) {
        to[0] = t->pos[0] - 100.0f * spider->normal[0];
        to[1] = t->pos[1] - spider->normal[1]; /* @bug: not scaled by 100 as x and z are */
        to[2] = t->pos[2] - 100.0f * spider->normal[2];
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                t->pos, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
            func_003404F0(t->pos, hit, spider->normal);
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        }
    }
}

/* Starts a motion, blending into it over 5 frames in action 1 (except from 2, 3, 5, 0xC, 0x11 and 0x16). Leaving motion
   0xC, 0x11, 0x18 or 0x1B, which end facing the other way, turns it round. A motion that is playing already plays
   on. */
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (cur == 0x11) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x18) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x1B) {
            t->rot[1] += 0x8000;
        } else if (cur == 0xC) {
            t->rot[1] += 0x8000;
        }
        if (t->act[0] == 1 && cur != 2 && cur != 3 && cur != 0x11 && cur != 0x16 && cur != 5 && cur != 0xC) {
            blend = 5.0f * D_0023BF7C;
        }
        func_0057CC60(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Starts a jump: keeps its speed and gravity and sets unkE to how many frames it takes to come down h below. */
void derive_actor_6d_ballistic_timer(Thing *t, f32 h, f32 v) {
    f32 g;

    g = (f32)(u32)D_0023BF7C;
    ((GiantSpider *)t)->fallSpeed = v;
    t->unkD0 = g;
    t->unkE = (v + func_00341860(v * v + 2.0f * g * h)) / g;
    if (t->unkE == 0) {
        t->unkE = 1;
    }
}

/* Builds its tilt from the surface it holds on to and moves it for this frame. While it changes surface (action 1, step
   7) its matrix takes its new place first. */
void func_006B1770(Thing *t) {
    GiantSpider *spider = (GiantSpider *)t;

    if (t->act[0] == 1 && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(spider->tilt, spider->normal, t->unkBA3);
    consume_actor_6d_alignment_local_and_world_deltas_and_commit_matrix_candidate_0069FC90(t);
}
