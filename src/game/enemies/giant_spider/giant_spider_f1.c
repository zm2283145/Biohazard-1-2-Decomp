/* FILE 1 ONLY | game > enemies > giant spider > giant_spider_f1.c */
/* Giant spider (type 7).
 *
 * t->unkBA3 says what it holds on to: 0 the floor, 1 a wall, 2 the ceiling. Its actions are in D_006FD0C0: 1 moving
 * (steps in D_006FD0E0), 2 attacking, 3 hurt (steps in jtbl_006FD120), 4 down or dead (steps in
 * jtbl_006FD130). */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "giant_spider.h"

/* The spider's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xAC];
    f32 fallSpeed;           /* 0xAC */
    u8 padB0[0xC0 - 0xB0];
    f32 vel[3];              /* 0xC0: how far it moved this frame */
    u8 padCC[0xD8 - 0xCC];
    f32 move[3];             /* 0xD8: how far to move it this frame, as it is turned */
    f32 push[3];             /* 0xE4: the same, in the room's directions */
    u8 padF0[0x16C - 0xF0];
    u8 unk16C;               /* 0x16C */
    u8 pad16D[0xD00 - 0x16D];
    f32 normal[3];           /* 0xD00: the wall's normal */
    u8 padD0C[0xD18 - 0xD0C];
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to the surface it holds on to */
} GiantSpider;

typedef struct {
    f32 speed;
    f32 unk4;
    f32 unk8;
} SpeedRow;

extern u8 D_0023BF7C; /* frames per game frame */
extern u8 D_00386310[]; /* per enemy set: a timer (0xFF: off) */
extern SpeedRow D_006F4DC0[];
extern void (*D_006FD0E0[])(Thing *t); /* the steps of action 1 */
extern void (*jtbl_006FD120[])(Thing *); /* the steps of action 3 */
extern void (*const jtbl_006FD130[6])(Thing *t); /* the steps of action 4 */
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(Thing *t);
void choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(Thing *t);
void choose_actor_6d_random_primary_one_substate_candidate(Thing *t);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 get_first_room_owner(u16 room);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void save_actor_6d_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void select_actor_6d_classified_response_state_from_alignment_and_health_candidate(Thing *t);
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void steer_actor_6d_away_from_projected_alignment_surface_candidate(Thing *t);
s32 test_forward_trace_clear(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

/* Action 1. Looks at the players and the enemies, picks a target in steps 3 to 6 and runs the step. */
void dispatch_actor_6cf0c0_primary_one_route(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 3);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        Thing_PickTarget(t, 250);
    }
    D_006FD0E0[t->act[1]](t);
}

/* Action 1, step 1. Walks about, steering clear of walls, until its wait is over (then it picks a new step), it sees a
   target, or a wall close by makes it turn (step 2) or jump down (step 6). */
void func_0069D250(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 1, 0.0f);
        activate_actor_animation_track_banks(t);
        *(s16 *)t->unkC = 10 / D_0023BF7C;
        break;
    case 1:
        if (--t->unkE < 0) {
            choose_actor_6d_random_primary_one_substate_candidate(t);
        } else if (t->unk12 == 0 && Thing_PickTarget(t, 250) != 0) {
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        } else if (t->unkBA3 == 0 && --*(s16 *)t->unkC < 0 && ((GiantSpider *)t)->unk16C != 0) {
            save_actor_6d_state_and_initialize_requested_action_candidate(t, 1, 2);
        } else if (test_forward_trace_clear(t) != 0) {
            save_actor_6d_state_and_initialize_requested_action_candidate(t, 1, 6);
        } else {
            steer_actor_6d_away_from_projected_alignment_surface_candidate(t);
        }
        tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
        break;
    }
}

/* Action 3. Marks its set as hit and runs the step. */
void dispatch_actor_6d_primary_three(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    jtbl_006FD120[t->act[1]](t);
}

/* Action 3, step 0. Flinches from a hit (motion 0xD). Then without health it goes down; with it, it attacks (action 2,
   step 1) one time in 3 when it stands on the floor, the target is ahead, and our machine runs its room, or picks its
   next action. */
void func_0069E430(Thing *t) {
    s16 turn;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0xD, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                select_actor_6d_classified_response_state_from_alignment_and_health_candidate(t);
                break;
            }
            if (D_0048BF60.unk1D == get_first_room_owner(t->scenario)) {
                if (t->unkBA3 == 0) {
                    turn = t->unkBD8;
                    if (turn < 0x2000 && turn > -0x2000 && random_number(1) % 3 == 0) {
                        save_actor_6d_state_and_initialize_requested_action_candidate(t, 2, 1);
                        break;
                    }
                }
            }
            choose_actor_6d_peer_interaction_state_from_alignment_policy_candidate(t);
        }
        break;
    }
}

/* Action 4. Lets go of what it held on to and runs the step. */
void dispatch_actor_6d_primary_four_and_descriptor_fifteen_response_candidate(Thing *t) {
    if (t->act[2] == 0) {
        t->unkBA3 = 0;
    }
    jtbl_006FD130[t->act[1]](t);
}

/* Action 4, step 0. Goes down with motion 0xF, then lies there (step 1) or is dead (step 2). */
void func_0069EA80(Thing *t) {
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

/* Action 4, step 1. Gets up with motion 0x11, then picks its next action. Its health is full again when it had none
   left. */
void advance_actor_6d_descriptor_seventeen(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x11, 0.0f);
        D_00386310[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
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

/* Action 4, step 2. Dies: plays motion 0x13, then stays in motion 0x15. From act[2] 5 it lies there at once. */
void advance_actor_6d_zero_health_descriptors(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x13, 0.0f);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        D_0071A030[t->set].unk45 = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x15, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Action 4, step 4. Gets up with motion 0x10, then picks its next action. Its health is full again when it had none
   left. */
void advance_actor_6d_descriptor_sixteen(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x10, 0.0f);
        D_00386310[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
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

/* Action 4, step 5. Dies: plays motion 0x12, then stays in motion 0x14. From act[2] 5 it lies there at once. */
void advance_actor_6d_zero_health_two_motion(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unk54A |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x12, 0.0f);
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        D_0071A030[t->set].unk45 = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x14, 0.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(t, 0x14, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Keeps it on its wall: looks 100 units into the wall and moves it onto the point hit, when that has bits 0 and 20 of
   its kind set. */
void snap_actor_6d_to_support_trace_plus_alignment_vector_candidate_006A0CC0(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    GiantSpider *spider = (GiantSpider *)t;

    to[0] = t->pos[0] - 100.0f * spider->normal[0];
    to[1] = t->pos[1] - spider->normal[1]; /* @bug: not scaled by 100 as x and z are */
    to[2] = t->pos[2] - 100.0f * spider->normal[2];
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            t->pos, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        func_003404F0(t->pos, hit, spider->normal);
        *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    }
}

/* Scenario 0x29 only: whether a spider on the ceiling that has no route point comes, within 130 units, to a surface
   with bit 0 of its kind set but not bit 20. */
s32 test_forward_trace_clear(Thing *t) {
    f32 normal[4];
    f32 end[4];
    f32 dir[4];
    f32 hit[3];
    s32 kind;
    GiantSpider *spider = (GiantSpider *)t;
    f32 len;

    if (D_00306590.scenario != 0x29) {
        return 0;
    }
    if (t->unkC39 != 0) {
        return 0;
    }
    if (t->unkBA3 != 2) {
        return 0;
    }
    len = flvecCalcLength(spider->vel);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(dir, spider->vel, 130.0f / len);
    func_003404F0(end, dir, t->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            t->pos, end, hit, normal, -1, 0, &kind) != 0) {
        if (kind & 1) {
            if (!(kind & 0x100000)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Starts the motion of a spider that has just been set up: 0x15 in action 4, step 2, 0x14 in its other steps, else
   0. */
void select_actor_6d_base_motion(Thing *t) {
    if (t->act[0] == 4) {
        if (t->act[1] == 2) {
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x15, 0.0f, 0.0f);
        } else {
            configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0x14, 0.0f, 0.0f);
        }
    } else {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, 0, 0.0f, 0.0f);
    }
    activate_actor_animation_track_banks(t);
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

/* Probes floor height at two points along the spider's heading while on the floor and sets its pitch from the slope. */
void Spider_TiltToFloor(Thing *t) {
    u8 kindA;
    u8 kindB;
    Vec3 ptB;
    Vec3 ptA;
    Vec3 flat;
    Vec3 probeB;
    Vec3 probeA;
    Vec3 offA = D_006FD1F0;
    Vec3 offB = D_006FD200;

    if ((t->noFloor != 1 || t->act[0] == 2) && t->posture == 0) {
        flvecRotY(&offA.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&probeA.x, &offA.x, t->pos);
        probeA.y = Coll_GetFloorHeight(&probeA.x, &kindA, 0xFF);
        flvecRotY(&offB.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&probeB.x, &offB.x, t->pos);
        probeB.y = Coll_GetFloorHeight(&probeB.x, &kindB, 0xFF);
        if (kindA == 0xFF || kindB == 0xFF) {
            return;
        }
        {
            f32 diff = flAbs(probeA.y - t->pos[1]);

            if (kindA == 1 || kindB == 1) {
                ptA = probeA;
                ptB = probeB;
            } else if (diff > 5.0f && diff < 99.0f) {
                ptA = probeA;
                ptB = probeB;
            } else {
                t->rot[0] = 0;
                return;
            }
            flat.x = ptA.x;
            flat.y = ptB.y;
            flat.z = ptA.z;
            {
                f32 horiz = flvecCalcDistance(&ptB.x, &flat.x);
                f32 hyp = flvecCalcDistance(&ptB.x, &ptA.x);
                f32 angle;

                if (hyp == 0.0f) {
                    hyp = D_00239CE4;
                }
                angle = flArcCos(horiz / hyp);
                if (ptB.y <= ptA.y) {
                    t->rot[0] = -(s16)((s16)(0.5f + 65536.0f * angle / D_00239E18) & 0xFFFF);
                } else {
                    t->rot[0] = (s16)(0.5f + 65536.0f * angle / D_00239E18);
                }
            }
        }
    }
}
