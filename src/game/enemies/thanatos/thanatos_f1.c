/* FILE 1 ONLY | game > enemies > thanatos > thanatos_f1.c */
/* Thanatos Tyrant (type 43).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] the sub-step, where in the step it is (0xFF:
 * start, and tell the others). The functions of its actions are in D_00707AB0, in order: func_006BEE60 (setting up),
 * func_006BF7B0 (walking its route), func_006C0D50, func_006C3BD0 (hurt), tick_actor_6f18a0_primary_four (sliding to a
 * saved place), func_006C09B0 (waiting), func_006C1530, func_006C23B0, func_006C2B20 (heading for the next room),
 * func_006C3480 (coming into a room) and func_006BF790 (hidden). */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"

/* The next point of its route. */
typedef struct {
    u8 pad0[0xC44];
    Vec3 goal;              /* 0xC44 */
} GoalView;

/* The door it is heading for, and where to stand for it. */
typedef struct {
    u8 pad0[0xABC];
    Vec3 saved;             /* 0xABC */
    s32 savedYaw;           /* 0xAC8 */
    s32 padACC;
    u8 link;                /* 0xAD0: the door's switch */
} LinkView;

extern void (*D_0023B298[2])(Thing *t);
extern void (*D_0023B2A0[2])(Thing *t);
extern void (*jtbl_00707B38[])(Thing *t);
extern void (*jtbl_00707AE0[])(Thing *t);
extern u8 D_0023BF7C;
extern s16 D_0023B2F8[4];
extern u8 D_0023BFF8;
extern f32 D_0023BFEC;
extern f32 D_0023BFE8;
extern f32 D_0023BFE4;
extern s16 D_00707EA6[];
extern s16 D_0023C000;
extern void *D_0023BFF4;
extern DrawObjFull D_00476DD0[];
extern u32 D_0048AD90[];
extern s16 D_0070950A[];
extern s16 D_0023B2F0[4];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 resolve_interaction_pose_through_two_id_banks_candidate(s32 id, Thing *t, Vec3 *pos, s32 *yaw, s32 z);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void func_006C4640(Thing *t);
u32 func_006C21E0(Thing *t);
void or_primary_animation_track_flags_82(Thing *t);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 func_006C4850(u16 scenario, f32 *pos);
u8 flGetHierarchySI(f32 *pos, s32 idx);
void Nav_GetNodePos(f32 *out, u8 node);
u8 Nav_RandomNeighbour(f32 *out, f32 *pos, s8 from, s32 a);
void func_006C4410(Thing *t);
s32 func_006C4EE0(Thing *t);
s16 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, void *pos, s32 a, u16 view,
                                                                                 s8 frames);
s8 resolve_next_route_edge_pose(Thing *t, u8 *id, s32 *yaw, Vec3 *pos);
u8 resolve_actor_route_goal_with_trace(Thing *t, Vec3 *goal, Vec3 *from, f32 *pos);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
s32 func_006C0950(Thing *t);
void func_006C4730(Thing *t);
void func_006050D0(Thing *t);
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 id, Thing *t);
void EvFlag_PutAsOurs(s32 flag, s32 v);
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(f32 a, s32 b, s32 c, s16 d);
int is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void func_003404F0(f32 *out, f32 *a, f32 *b);

/* match: the divisor is read first. */
static inline s16 S16Val(s16 v) {
    return v;
}

/* Action 0, setting up: runs the function of its current step. */
void func_006BEE60(Thing *t) {
    D_0023B298[t->act[1]](t);
}

/* Action 10: hides it and takes it out of play. */
void func_006BF790(Thing *t) {
    t->visible = 0;
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
}

/* Action 1, walking its route: runs the function of its current step. */
void func_006BF7B0(Thing *t) {
    jtbl_00707AE0[t->act[1]](t);
}

/* Action 1, step 0: wanders from node to node of the room's route map, turning to the next one when it is within 100.
   Goes for a target as soon as it has one; now and then stops to wait (action 5), and starts step 4 when func_006C4EE0
   says so. Sub-steps 2 and 3 turn it half round when the first node is behind it. */
void func_006BF7D0(Thing *t) {
    GoalView *g = (GoalView *)t;
    f32 speed;
    s8 from;

    t->parts[33] |= 1;
    if (t->unkD65 == 0 && Thing_PickTarget(t, 0xFA)) {
        func_006C4640(t);
        if (t->act[0] == 1) {
            if (t->act[1] == 0) {
                speed = (f32)func_006C21E0(t);
                if (speed) {
                    t->act[1] = 1;
                    t->parts[33] = 0;
                    or_primary_animation_track_flags_82(t);
                    func_006C4300(t, 4, 0, speed, 10.0f);
                    return;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC9B = flGetHierarchySI(t->pos, func_006C4850(t->scenario, t->pos));
        Nav_GetNodePos(&g->goal.x, t->unkC9B);
        if (t->unkC9B == 0xFF) {
            func_006C4410(t);
            return;
        }
        if ((u16)t->layers[0].frame != 0xC8) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        if (Thing_IsInView(t, &g->goal.x, 0x7FF8) == 0) {
            t->act[2] = 2;
            func_006C4300(t, 7, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        t->unkE = D_0023B2F8[random_number(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
        t->unkC36 = 0x3B;
        return;
    case 0:
        t->act[2]++;
        if ((u16)t->layers[0].frame != 0x6E) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 1:
        D_0023BFEC = g->goal.x - t->pos[0];
        D_0023BFE8 = g->goal.z - t->pos[2];
        D_0023BFE4 = func_00341860(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        if (D_0023BFE4 <= 100.0f) {
            D_0023BFF8 = random_number(1) & 0xF;
            if (D_0023BFF8 > 0xD) {
                t->act[0] = 5;
                t->act[1] = D_0023BFF8 & 1;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                tick_actor_animation_tracks_candidate(t, 1.0f);
                return;
            }
            from = t->unkC9A;
            t->unkC9A = t->unkC9B;
            t->unkC9B = Nav_RandomNeighbour(&g->goal.x, t->pos, from, 0);
            if (t->unkC9B == 0xFF) {
                func_006C4410(t);
                return;
            }
            t->unkC36 = 0x44;
            t->act[2] = 1;
            t->unkE = D_0023B2F8[random_number(1) & 3];
            t->unkE = t->unkE / D_0023BF7C;
        }
        if (t->unkC83 != 0) {
            t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
                t->unkBDC, 0xE38, 0);
        } else {
            t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
                t->unkBDA, 0x6AA4, t->unkC84);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (func_006C4EE0(t) != 0) {
            t->act[0] = 1;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = 4 / D_0023BF7C;
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--FIELD(t, s16, 0xC) <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
        }
        return;
    }
    if (--t->unkE <= 0) {
        func_006C4410(t);
    }
}

/* Whether attack kind (1 to 3) still reaches its target: returns kind, or 0 when the target is further than 300, 150 or
   200. An enemy that doesn't know the target well (under 250) always gets kind back. */
s32 filter_kind_by_distance(Thing *t, s32 kind) {
    if (t->unkBF8[0][t->unkC26] < 250) {
        return kind;
    }
    switch ((u8)kind) {
    case 1:
        if (t->unkBD4 <= 300.0f) {
            return 1;
        }
        break;
    case 2:
        if (t->unkBD4 <= 150.0f) {
            return 2;
        }
        break;
    case 3:
        if (t->unkBD4 <= 200.0f) {
            return 3;
        }
        break;
    }
    return 0;
}

/* Action 8, heading for the next room: runs the function of its current step. */
void func_006C2B20(Thing *t) {
    D_0023B2A0[t->act[1]](t);
}

/* Action 8, step 0: walks to the door to the next room, from route point to route point, and starts step 1 when it gets
   there. The first player it notices within 170 becomes its target instead. */
void func_006C2B40(Thing *t) {
    LinkView *v = (LinkView *)t;
    GoalView *g = (GoalView *)t;

    switch (t->act[2]) {
    case 0xFF:
        if (resolve_next_route_edge_pose(t, &v->link, &v->savedYaw, &v->saved) == 0) {
            func_006C4410(t);
            return;
        }
        t->unkC36 = 0x47;
        goto start;   /* match: sub-steps 0xFF and 0 share one copy of the block below */
    case 0:
        if (resolve_interaction_pose_through_two_id_banks_candidate(v->link, t, &v->saved, &v->savedYaw, 0) == 0) {
            return;
        }
    start:
        t->act[2] = 1;
        t->unkD68 = 0;
        g->goal = v->saved;
        t->unkE = 600 / D_0023BF7C;
        t->unkC9A = t->unkC9B;
        t->unkC9B = resolve_actor_route_goal_with_trace(t, &g->goal, &v->saved, t->pos);
        if (Thing_IsInView(t, (f32 *)&g->goal, 0x7FF8) == 0) {
            t->act[2] = 2;
            func_006C4300(t, 7, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        if (D_00707EA6[0] != (u16)t->layers[0].frame) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        for (D_0023C000 = 0; D_0023C000 < 4; D_0023C000++) {
            if (gate_related_actor_admission_by_room_owner_authority_candidate(t, &D_00476DD0[D_0023C000], 0x4718, 0,
                                                                               170.0f)) {
                D_0023BFF4 = &D_00476DD0[D_0023C000];
                t->target = D_0023BFF4;
                t->unkC26 = D_0023C000;
                func_006C4730(t);
                return;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = 4 / D_0023BF7C;
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--FIELD(t, s16, 0xC) <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
        }
        return;
    }
    D_0023BFEC = g->goal.x - t->pos[0];
    D_0023BFE8 = g->goal.z - t->pos[2];
    D_0023BFE4 = func_00341860(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
    if (D_0023BFE4 <= 100.0f) {
        if (func_006C0950(t) != 0) {
            t->act[0] = 8;
            t->act[1] = 1;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        t->unkC9A = t->unkC9B;
        t->unkC9B = resolve_actor_route_goal_with_trace(t, &g->goal, &v->saved, t->pos);
        t->unkE = 600 / D_0023BF7C;
    }
    if (t->unkC83 != 0) {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
                                                                                                  t->unkBDC, 0xE38, 0);
    } else {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
            t->unkBDA, 0x6AA4, t->unkC84);
    }
}

/* Action 9, coming into a room: takes it out of play and runs the function of its current step. */
void func_006C3480(Thing *t) {
    t->unk54A = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    jtbl_00707B38[t->act[1]](t);
}

/* Puts it where it comes into the room: in rooms 0x51, 0x53, 0x56 and 0x5B at a fixed place and heading, returning 1 in
   0x53 and 0x5B while event flag 0x3E or 0x6C is not set yet, else 0; in any other room at door id, returning 2. */
s32 func_006C3770(Thing *t, u8 id) {
    switch (t->scenario) {
    case 0x51:
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 9168.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x53:
        if (D_0048AD90[1] & 0x40000000) {
            t->pos[0] = 6945.0f;
            t->pos[1] = 0.0f;
            t->pos[2] = 8954.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 8918.0f;
        t->rot[1] = 0;
        return 1;
    case 0x56:
        t->pos[0] = 8429.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 8156.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x5B:
        if (D_0048AD90[3] & 0x1000) {
            t->pos[0] = 8429.0f;
            t->pos[1] = 400.0f;
            t->pos[2] = 8043.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 8428.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 7985.0f;
        t->rot[1] = 0;
        return 1;
    default:
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (u8)(id - 0x10), t);
        return 2;
    }
}

/* Action 9, step 1: comes into room 0x53 or 0x5B. From frame 26 of the motion it sets the room's event flag (0x3E or
   0x6C) and shakes the camera; after the motion and two seconds more it picks its next action, having forgotten
   everyone. */
void func_006C3940(Thing *t) {
    switch (t->act[2]) {
    case 0:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].unk0 < 26.0f)) {
            t->act[2]++;
            switch (t->scenario) {
            case 0x53:
                EvFlag_PutAsOurs(0x3E, 1);
                queue_camera_mode_five_task_parameters_and_clear_phase_candidate(2.0f, 0, 0, 30 / D_0023BF7C);
                break;
            case 0x5B:
                EvFlag_PutAsOurs(0x6C, 1);
                queue_camera_mode_five_task_parameters_and_clear_phase_candidate(2.0f, 0, 0, 30 / D_0023BF7C);
                break;
            }
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            t->act[2]++;
            FIELD(t, s16, 0xC) = 120 / D_0023BF7C;
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--FIELD(t, s16, 0xC) <= 0) {
            func_006C4410(t);
            func_006050D0(t);
        }
        break;
    }
}

/* Between frames 240 and 770 of the motion D_0070950A[0], turns it a quarter turn and clears the turn of bone 1. */
void adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate(Thing *t) {
    if (D_0070950A[0] == (u16)t->layers[0].frame) {
        if (!(t->layers[0].unk0 < 240.0f) && t->layers[0].unk0 <= 770.0f) {
            t->rot[1] += 0x4000;
            flmatInit33(((FlBone **)t->model->unk820)[1]->local[0]);
            return;
        }
    }
}

/* Online, tells the others about this frame's event (unkC36). */
void forward_actor_6f18a0_one(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    }
}

/* When another player's console runs this enemy, makes it wait (action 5) for a random time and returns 1; else returns
   0. */
s32 func_006C45B0(Thing *t) {
    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->unkE = D_0023B2F0[random_number(1) & 3];
        t->unkE = t->unkE / D_0023BF7C;
        return 1;
    }
    return 0;
}

/* Whether bit 0x40 of byte 0x143 is set. */
s32 func_006C4DA0(Thing *t) {
    return (t->parts2[3] & 0x40) != 0;
}

/* Whether the saved action (0xCC2) is 1, 5 or 6. */
/* match: both arms test the same actions, as the original has two copies. */
s32 test_actor_6f18a0_target_class_is_one(Thing *t) {
    u8 act = t->unkCC2[0];

    if (act == 1) {
        return 1;
    }
    if (t->def != 0) {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    } else {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    }
    return 0;
}

/* Action 4: slides to a saved place over 20 frames (position and heading in equal parts), walking when it is near and
   in motion 4 when it is far, then goes back to the saved action, step and timers. */
void tick_actor_6f18a0_primary_four(Thing *t) {
    u8 step;
    s16 n;

    t->unk54A = 5;
    t->unkC82 = 1;
    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        t->unkCBC = 20;
        t->unkCB0[0] /= (f32)t->unkCBC;
        t->unkCB0[1] /= (f32)t->unkCBC;
        t->unkCB0[2] /= (f32)t->unkCBC;
        t->unkCC0 /= S16Val(t->unkCBC);
        if (((SavedTargetThing *)t)->farBand != 0) {
            func_006C4300(t, 4, 0, 0.0f, 10.0f);
            activate_actor_animation_track_banks(t);
        } else {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->unkCB0, t->pos);
        t->rot[1] += t->unkCC0;
        n = t->unkCBC - 1;
        t->unkCBC = n;
        if (n <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->unkCA4;
            t->rot[1] = t->unkCBE;
            t->act[0] = t->unkCC2[0];
            t->act[1] = t->unkCC2[1];
            t->act[2] = t->unkCC2[2];
            t->act[3] = t->unkCC2[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->unkE = t->unkCC8;
        }
        break;
    }
}
