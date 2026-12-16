/* BOTH GAMES | game > enemies > giant spider > giant_spider.c */
/* Giant spider (type 7). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "script.h"
#include "vu0.h"
#include "giant_spider.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

typedef struct {
    f32 speed;
    u8 pad[8];
} Speed12;

extern Speed12 D_006F4DC8[];
extern Vec3 D_006FD158;
extern Vec3 D_006FD168;
extern u8 D_0023BF7C;
void activate_actor_animation_track_banks(Thing *t);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, s32 a, s32 b);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);
void choose_actor_6d_random_primary_one_substate_candidate(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);

/* The slide of an actor to a saved pose: where it ends, the step of each of its 20 frames and what to go back to. */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    Vec3 savedPos;  /* 0xCA4 */
    f32 step[3];    /* 0xCB0 */
    s16 count;      /* 0xCBC */
    s16 savedYaw;   /* 0xCBE */
    s16 yawStep;    /* 0xCC0 */
    u8 savedAct[4]; /* 0xCC2 */
    s16 savedC;     /* 0xCC6 */
    s16 savedE;     /* 0xCC8 */
    u8 alt;         /* 0xCCA */
} SlideView;
extern void (*jtbl_006FD110[])(Thing *t);

u16 random_number(s32 n);
void init_action_wait_timers(Thing *t);

s16 func_00603480(s32 a);
void randomize_actor_6d_phase_b(Thing *t);
extern Vec3 D_006FD210;
extern Vec3 D_006FD220;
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

/* Plays the idle motion, counts down the actor's wait and reacts when a target appears. */
void advance_actor_6cf0c0_idle_wait(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->unkE <= 0) {
                choose_actor_6d_random_primary_one_substate_candidate(t);
            }
        } else {
            if (t->unk12 == 0 && Thing_PickTarget(t, 0xFA) != 0) {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
            }
        }
        break;
    }
}

/* Plays a turning motion and turns the actor a fixed step each frame, then chooses its next state when the wait
   ends. */
void advance_actor_6cf0c0_random_direction(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            t->unk9A = D_0023BF7C * -0xCC;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 7, 0.0f);
        } else {
            t->unk9A = D_0023BF7C * 0xCC;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 8, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (--t->unkE < 0) {
            choose_actor_6d_random_primary_one_substate_candidate(t);
        } else if (t->unk12 == 0 && Thing_PickTarget(t, 0xFA) != 0) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Slides the actor to its saved position and heading in 20 frames while it plays motion 1, then goes back to its saved
   action. */
void interpolate_actor_6d_to_cached_pose(Thing *t) {
    SlideView *p = (SlideView *)t;

    t->unk54A = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        p->count = 0x14;
        p->step[0] /= (f32)p->count;
        p->step[1] /= (f32)p->count;
        p->step[2] /= (f32)p->count;
        p->yawStep /= p->count;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, p->step, t->pos);
        t->rot[1] += p->yawStep;
        if (--p->count <= 0) {
            *(Vec3 *)t->pos = p->savedPos;
            t->rot[1] = p->savedYaw;
            t->act[0] = p->savedAct[0];
            t->act[1] = p->savedAct[1];
            t->act[2] = p->savedAct[2];
            t->act[3] = p->savedAct[3];
            FIELD(t, s16, 0xC) = p->savedC;
            t->unkE = p->savedE;
        }
        break;
    }
}

/* Runs the handler for the actor's current substate. */
void dispatch_actor_6d_primary_two(Thing *t) {
    jtbl_006FD110[t->act[1]](t);
}

/* While the actor has a target, plays motion 9, then chooses its next peer interaction; at frame 16 spawns an
   effect from the model. */
void func_0069DEA0(Thing *t) {
    Vec3 v;

    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 9, 0.0f);
            t->parts[33] &= 0xFE;
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1].speed) > 0) {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
                t->unk12 = 0x12C / D_0023BF7C;
            }
            if (t->layers[0].unk0 == 16.0f) {
                v = D_006FD158;
                flvecApplyMat33_2(&v.x, t->mtx);
                func_003404F0(&v.x, &v.x, (f32 *)(FIELD(t->model, s32, 0x860) + 0x30));
                func_005524F0(t, t->mtx, &v.x, t->rot, VER(0xC, 7), 0);
            }
            break;
        }
    }
}

/* While the actor has a target, plays motion 0xB, then chooses its next peer interaction; at frame 30 spawns an
   effect from the model. */
void advance_actor_6d_descriptor_eleven(Thing *t) {
    Vec3 v;

    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xB, 0.0f);
            t->parts[33] &= 0xFE;
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, D_006F4DC8[t->unkBA1].speed) > 0) {
                choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
                t->unk12 = 0x12C / D_0023BF7C;
            }
            if (t->layers[0].unk0 == 30.0f) {
                v = D_006FD168;
                flvecApplyMat33_2(&v.x, t->mtx);
                func_003404F0(&v.x, &v.x, (f32 *)(FIELD(t->model, s32, 0x860) + 0x30));
                func_005524F0(t, t->mtx, &v.x, t->rot, VER(0xC, 7), 0);
            }
            break;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/giant_spider/giant_spider_f2.c. */
/* Saves the actor's state and puts it in action 1 with a random substate: 0 to 2, but only 0 or 1 when it was in
   substate 2. */
void choose_actor_6d_random_primary_one_substate_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 2) {
        t->unkBA0 = random_number(1) & 1;
    } else {
        t->unkBA0 = random_number(1) % 3;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    init_action_wait_timers(t);
    t->unkC36 = 7;
}

/* NOT USED BY FILE 2: its own is in game/enemies/giant_spider/giant_spider_f2.c. */
/* In action 1, substate 2, sets the actor's phase byte to a random 0 or 1. */
void randomize_actor_6d_phase_b(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        default:
            return;
        case 2:
            t->act[3] = random_number(1) & 1;
            break;
        }
    }
}

/* Clears the action timers of a 6D actor and arms the wait of state 1 (a random time by its step), then rolls the
   second phase. */
void init_action_wait_timers(Thing *t) {
    t->unkE = 0;
    FIELD(t, s16, 0xC) = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480(1);
            break;
        case 4:
            t->unkE = (random_number(1) % 180 + 0x78) / D_0023BF7C;
            break;
        case 2:
        case 3:
            t->unkE = (random_number(1) % 60 + 0x3C) / D_0023BF7C;
            break;
        case 1:
        case 5:
            t->unkE = (random_number(1) % 120 + 0x3C) / D_0023BF7C;
            break;
        }
        break;
    }
    randomize_actor_6d_phase_b(t);
}

/* The same for the other kind of enemy, with its own two axes. */
s16 compute_actor_6d_target_heading(AlignView *v, f32 *target) {
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_006FD210;
    Vec3 a = D_006FD220;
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

#ifdef VERSION_F1
/* Resolves hit damage on the giant spider, releases an active grab, plays sound 6, updates the enemy-set status, and
   picks the reaction or knockdown. */
s32 Spider_TakeHit(Thing *t) {
    DrawObjFull *attacker;
    s8 death;

    attacker = Thing_GetHeldObject(t);
    t->partner = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        ((Thing *)attacker)->grabAnswer = 6;
    }
    t->hitWhere = (((Thing_GetPlayerAngle(t, attacker->kind) + 0x4000) & 0xFFFFU) >> 15);
    D_006F74F0[t->hitKind](t, 7);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate(attacker);
    }
    death = apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, attacker, 1000);
    if (death == 1) {
        D_0071A075[t->set * 0x60] = 1;
    } else if (death == 2) {
        D_0071A075[t->set * 0x60] = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == 2) {
        t->contactFlags |= 1;
        if (t->act[1] == 1) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else if (death != 0) {
            select_actor_6d_classified_response_state_from_alignment_and_health_candidate(t);
        } else {
            select_actor_6d_unclassified_response_state_with_health_fallback_candidate(t);
        }
    } else if (t->act[0] == 3) {
        if (death != 0 && t->act[1] == 0) {
            select_actor_6d_classified_response_state_from_alignment_and_health_candidate(t);
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(
                D_0023B0E0, (Knock *)((SpiderKnocks *)t)->hitSlots);
            return 2;
        }
    } else if (t->act[0] == 4) {
        if (death == 1 && (t->act[1] == 0 || t->act[1] == 3)) {
            t->act[0] = 4;
            t->act[1] += 2;
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(
                D_0023B0E0, (Knock *)((SpiderKnocks *)t)->hitSlots);
            return 2;
        }
    } else if (t->act[1] == 7) {
        initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(
            D_0023B0E0, (Knock *)((SpiderKnocks *)t)->hitSlots);
        return 2;
    } else if (t->act[1] == 6) {
        initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(
            D_0023B0E0, (Knock *)((SpiderKnocks *)t)->hitSlots);
        return 2;
    } else if (death != 0) {
        select_actor_6d_classified_response_state_from_alignment_and_health_candidate(t);
    } else {
        select_actor_6d_unclassified_response_state_with_health_fallback_candidate(t);
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#endif
