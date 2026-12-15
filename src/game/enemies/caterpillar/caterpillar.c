/* BOTH GAMES | game > enemies > caterpillar > caterpillar.c */
/* The giant caterpillar (enemy type 10).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] where in the step it is (0xFF:
 * just begun, the other players are still to be told). In File 1 (D_006D7470) this file holds:
 *
 *   action 1  select_targeted_category_nine_behavior, with step 0 service_category_nine_idle_motion and step 1
 *             service_category_nine_ce7_selected
 *   action 2  func_005A27C0
 *   action 5  func_005A28E0
 *
 * File 2 has its own versions of most of them, in src. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"

extern void (*D_006D7490[])(Thing *t);
extern u8 D_0023BF7C;
extern s16 D_0023A8D8[4];
extern s16 D_006D6434[];
s32 Thing_PickTarget(Thing *t, s32 a);
void func_005A3390(Thing *t);
/* match: one more (unused) integer parameter than the callee's definition, so the call leaves a2 = 0 as the original
   does */
void func_005A3160(Thing *t, s32 motion, s32 unused, f32 start, f32 blend);

extern u8 D_0023BE68;
extern u8 D_006D74B0[];
extern u8 D_006D74C0[];
extern u8 D_006D74C1[];
extern u8 D_006D74C3[];
extern u8 D_006D7500[];
extern u8 D_006D7501[];
extern u8 D_006D7503[];
s32 force_category_nine_idle_state_when_room_authority_is_denied(Thing *t);
extern u8 D_006D74A0[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_005A3200(Thing *t);
s32 tick_animation_and_report_timer_expiry(Thing *t);

void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, s32 a, s32 b);

extern s16 D_006D644C[];
extern void *D_0023BE64;
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
void func_005A3470(Thing *t);
s32 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, void *pos, s32 a, u16 view,
    s8 frames);
extern void (*jtbl_23A8C8)(Thing *t);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s32 is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);

void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);

/* Returns v. match: rotate_local_cD8_displacement uses it for the order it loads its operands in. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* Action 1: starts one of the moves it makes at a target when it finds one, else runs the step. */
void select_targeted_category_nine_behavior(Thing *t) {
    if (t->unkCE6 == 0 && Thing_PickTarget(t, 0xFA) != 0) {
        func_005A3390(t);
    } else {
        D_006D7490[t->act[1]](t);
    }
}

/* Action 1, step 0. Idles until its timer runs out, then picks what to do next. */
void service_category_nine_idle_motion(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x3D;
    case 0:
        t->act[2] = 1;
        if (D_006D6434[0] != (u16)t->layers[0].frame) {
            func_005A3160(t, 0, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n <= 0) {
            func_005A3200(t);
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Action 1, step 1. Plays the motions in row 0xCE7 of D_006D74A0 one after the other (0xFF ends them), then picks what
   to do next. */
void service_category_nine_ce7_selected(Thing *t) {
    s32 m;
    u8 *row;

    switch (t->act[2]) {
    case 0xFF:
        t->unkE = 90 / D_0023BF7C;
        t->unkC36 = 0x3D;
        func_005A3160(t, D_006D74A0[FIELD(t, u8, 0xCE7) * 4], 0, 0.0f, 10.0f);
        t->act[2] = 1;
        break;
    default:
        if (tick_animation_and_report_timer_expiry(t)) {
            row = D_006D74A0 + FIELD(t, u8, 0xCE7) * 4;
            m = row[t->act[2]];
            t->act[2]++;
            if (m == 0xFF) {
                func_005A3200(t);
            } else {
                func_005A3160(t, m, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Sets its timer to one of four lengths at random and starts the idle motion unless that is playing already. */
void func_005A2730(Thing *t) {
    u16 r = random_number(1);

    t->unkE = D_0023A8D8[r & 3];
    t->unkE /= D_0023BF7C;
    if (D_006D6434[0] != (u16)t->layers[0].frame) {
        func_005A3160(t, 0, 0, 0.0f, 10.0f);
    }
}

/* Action 2. Plays motion 5, makes an effect at its bone 4 on frame 70, and picks what to do next when the motion
   ends. */
void func_005A27C0(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 0;
        t->unkC36 = 0x41;
    case 0:
        t->act[2]++;
        func_005A3160(t, 5, 0, 0.0f, 10.0f);
        return;
    case 1:
        if (!(t->layers[0].unk0 < 70.0f)) {
            t->act[2]++;
            func_005524F0(t, t->mtx, (f32 *)(*(u8 **)((u8 *)t->model + 0x830) + 0x30), t->rot, 10, 0);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_005A3200(t);
            return;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Action 5: runs the step (jtbl_23A8C8). */
void func_005A28E0(Thing *t) {
    (&jtbl_23A8C8)[t->act[1]](t);
}

/* A step of action 5. Goes for its target with motion 4, turning toward its route point. Picks what to do next when
   its count for the target falls under 250, and starts a move from the second table when the target is in reach
   (200). */
void func_005A2900(Thing *t) {
    s32 r;

    Thing_PickTarget(t, 0xFA);
    if (t->unkBF8[0][t->unkC26] < 0xFA) {
        func_005A3200(t);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x40;
    case 0:
        t->act[2] = 1;
        if (D_006D644C[0] != (u16)t->layers[0].frame) {
            func_005A3160(t, 4, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, D_0023BE64, 0x2AA8, 0, 200.0f)) {
            func_005A3470(t);
            return;
        }
        break;
    }
    if (t->unkC83 != 0) {
        r = periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, t->unkC44, t->unkBDC,
            0xE38, 0);
        t->rot[1] = t->rot[1] + r;
    } else {
        r = periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, t->unkC44, t->unkBDA,
            0x6AA4, t->unkC84);
        t->rot[1] = t->rot[1] + r;
    }
}

/* Starts a step of action 1 picked at random from D_006D74B0, with a random timer; step 1 also gets one of two chains
   of motions. An enemy that another machine runs idles instead. */
void func_005A32B0(Thing *t) {
    if (force_category_nine_idle_state_when_room_authority_is_denied(t) == 0) {
        D_0023BE68 = (u16)random_number(1) & 0xF;
        t->act[0] = 1;
        t->act[1] = D_006D74B0[D_0023BE68];
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unkE = D_0023A8D8[(u16)random_number(1) & 3];
        t->unkE /= D_0023BF7C;
        if (t->act[1] == 1) {
            FIELD(t, u8, 0xCE7) = (u16)random_number(1) % 2;
        }
    }
}

/* Starts an action picked at random from D_006D74C0, with a random timer. An enemy that another machine runs idles
   instead. */
void func_005A3390(Thing *t) {
    if (force_category_nine_idle_state_when_room_authority_is_denied(t) == 0) {
        D_0023BE68 = (u16)random_number(1) & 0xF;
        t->act[0] = D_006D74C0[D_0023BE68 * 4];
        t->act[1] = D_006D74C1[D_0023BE68 * 4];
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unkCE6 = D_006D74C3[D_0023BE68 * 4];
        t->unkE = D_0023A8D8[(u16)random_number(1) & 3];
        t->unkE /= D_0023BF7C;
    }
}

/* As func_005A3390, from the table for a target close by (D_006D7500). */
void func_005A3470(Thing *t) {
    if (force_category_nine_idle_state_when_room_authority_is_denied(t) == 0) {
        D_0023BE68 = (u16)random_number(1) & 0xF;
        t->act[0] = D_006D7500[D_0023BE68 * 4];
        t->act[1] = D_006D7501[D_0023BE68 * 4];
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unkCE6 = D_006D7503[D_0023BE68 * 4];
        t->unkE = D_0023A8D8[(u16)random_number(1) & 3];
        t->unkE /= D_0023BF7C;
    }
}

/* Puts an enemy that another machine runs in action 1, step 0; returns 1 when it did. */
s32 force_category_nine_idle_state_when_room_authority_is_denied(Thing *t) {
    if (!(u8)test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
        ENTER_ACTION_ONE(t, 0);
        return 1;
    }
    return 0;
}

/* Moves the enemy by the displacement at 0xCD8, turned by its angles with the heading taken from 0xCE4. */
void rotate_local_cD8_displacement(DrawObjFull *o) {
    Mat44 m;
    f32 v[3];

    flmatInit((f32 *)&m);
    func_00340310(o->unk90, FIELD(o, s16, 0xCE4), o->unk94, &m);
    flvecApplyMat33(v, (f32 *)((u8 *)o + 0xCD8), (f32 *)&m);
    o->unk38[0] += v[0];
    /* match: IdF32 loads the y and z displacement before the position; a plain += loads the position first. */
    o->unk38[1] += IdF32(v[1]);
    o->unk38[2] += IdF32(v[2]);
}

/* Passes the enemy's event (0xC36) on to the others in an online session. */
void forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_005A37B0(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    }
}

/* Whether the action kept at 0xCC2 (the one last sent to the other players) is 1 or 5. */
s32 test_cached_primary_state_is_one_or_five_candidate(void *o) {
    if (FIELD(o, u8, VER(0xCC2, 0xCDA)) == 1) {
        return 1;
    }
    return FIELD(o, u8, VER(0xCC2, 0xCDA)) == 5;
}

/* Starts action 7 from its first step. */
void enter_actor_primary_seven_cached_pose_interpolation_with_cleared_subphases_candidate(DrawObjFull *o) {
    o->act[0] = 7;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
}
