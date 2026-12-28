/* BOTH GAMES | game > enemies > licker > licker_steps_2.c */
/* Licker (type 0), File 1: the steps of walking a route, resting, pouncing, holding its target, being knocked off a
   surface,
   coming back from hiding and dropping in, then how it picks a response to its target and builds its pose each frame.
   Which function runs each step is listed in licker.c. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "enemy_knock.h"
#include "licker_leap.h"
#ifdef VERSION_F1
#include "licker_edge_f1.h"
#endif

#ifdef VERSION_F2
/* File 2's own versions of these. */
#define request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810 \
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40
#define transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0 \
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950
#endif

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
    u8 pad1EC[VER(0xB99, 0xB99) - VER(0x1EC, 0x1EC)];
    u8 unkB99;               /* 0xB99: part of the key of the place it comes back at */
    u8 padB9A[VER(0xD00, 0xD18) - VER(0xB9A, 0xB9A)];
    f32 normal[3];           /* 0xD00 (File 2: 0xD18): the normal of the surface it holds on to */
    u8 padD0C[0xD18 - 0xD0C];
    f32 tilt[4];             /* 0xD18: the quaternion that turns it to that surface */
    u8 padD28[0xD2C - 0xD28];
    f32 floorY;              /* 0xD2C: the height of the floor below it */
    s16 unkD30;              /* 0xD30: the motion it had when it started to change surface */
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

extern f32 D_00239E14;
extern f32 kTwoPi; /* 2 pi */
extern u8 gFrameStep; /* frames per game frame */
extern u8 gEnemySetTimer[]; /* per enemy set: a timer (0xFF: off) */
extern u32 gEventFlags[]; /* the event flags */
extern SpeedRow gEnemySpeeds[];
extern EnemySet gEnemySets[];

void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s32 mode);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void func_00340310(s16 x, s16 y, s16 z, f32 *m);
s32 func_00346C50(f32 *a, f32 *b);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void Char_BounceHeadingOffWall(Thing *t, f32 *v);
void Licker_ReactToTarget(Thing *t);
void Licker_StartFall(Thing *t, f32 height, f32 speed);
s8 Licker_SteerOffSurface(Thing *t);

extern f32 D_00239CF0;
extern f32 D_00239E80;
extern Vec3 D_006DBCD8;
extern Vec3 D_006DBD80;
extern Vec3 D_006DBD90;
extern f32 gEnemySpeedsColumn2[][3];
void activate_actor_animation_track_banks(Thing *t);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
void *create_callback_task(void *owner, void *fn);
u16 random_number(s32 n);
void PointToPoint(f32 *out, f32 *a, f32 *b);
s16 func_346C50(f32 *from, f32 *to);
void Licker_SetStepTimers(Thing *t);
s32 get_first_room_owner(u16 room);
s16 Licker_GetFacingAngle(Thing *t);
s32 Licker_PickResponseAction(Thing *t);
void flQuatMul(f32 *a, f32 *b, f32 *out);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion,
                                                                                     f32 start);
s16 S16_ClampAbs(s16 v, s16 limit);
void Licker_ChooseCloseAttack(Thing *t);
void Licker_PickIdleStep(Thing *t);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);
s32 start_room23_mask_action(Thing *t);
void Task_CopyMatricesScaledByFrame(void *task);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 Thing_TakeCandidateTarget(Thing *t);
void Licker_LeaveRestingPoseStep(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);

#ifndef VERSION_F2
u8 D_006DBCB0[36] = {
    0, 0x70, 0x27, 0x46, 0, 0x80, 0, 0x44, 0, 0xD4, 4, 0x46, 0, 0x28, 0x26, 0x46, 0, 0x80, 0, 0x44, 0, 0x48, 0x11,
    0x46, 0, 0xC0, 0x15, 0x46, 0, 0x80, 0, 0x44, 0, 0x48, 0x11, 0x46,
};

Vec3 D_006DBD80 = { 0.0f, 1.0f, 0.0f };

Vec3 D_006DBD90 = { 0.0f, -1.0f, 0.0f };
#endif

#ifndef VERSION_F2
Vec3 D_006DBCD8 __attribute__((aligned(8))) = { 0.0f, 0.0f, -38.0f };
#endif

#ifdef VERSION_F2
Vec3 D_006DBCD8 __attribute__((aligned(8))) = { 0.0f, 0.0f, -38.0f };
#endif

/* match: passing the table word through a parameter keeps the compiler's operand order of the bit test.
   File 1 only. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

extern u8 D_006DBCB0[];
extern Vec3 D_006DB674[];
/* match: the original reads each goal's depth through its own symbol, D_006DB674[i].z. */
extern f32 D_006DB67C[][3];
s8 Nav_NextPoint(f32 *out, f32 *to, f32 *from);
f32 Math_SafeSqrt(f32 x);

void Licker_SnapToSurface(Thing *t);
void Licker_RestoreStepMotion(Thing *t, s8 kind);

/* Action 1, step 15 (File 2: step 12). Moves to another surface: plays the transition motion (14 or 15 after motion
   10 or 11, else 8; 16, 17 or 9 from step 1), then goes back to the step it came from, held to the new surface (step 4
   snaps to it; step 5 swaps floor and wall; step 6 swaps wall and ceiling). It cannot be hit meanwhile.
   Both games. */
void Licker_ChangeSurfaceStep(Thing *t) {
    t->noFloor = 1;
    t->moveFlags |= 5;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->unkC82 = 1;
        if (t->motion == 10) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xE, 0.0f);
        } else if (t->motion == 11) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xF, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 8, 0.0f);
        }
        break;
    case 1:
        t->act[2] = 4;
        t->unkC82 = 1;
        if (t->motion == 10) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x10, 0.0f);
        } else if (t->motion == 11) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x11, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 9, 0.0f);
        }
        break;
    case 2:
        t->act[2] = 5;
        t->unkC82 = 1;
        ((Licker *)t)->unkD30 = t->motion;
        if (t->motion == 10) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xE, 0.0f);
        } else if (t->motion == 11) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xF, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 8, 0.0f);
        }
        break;
    case 3:
        t->act[2] = 6;
        t->unkC82 = 1;
        if (t->motion == 10) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xE, 0.0f);
        } else if (t->motion == 11) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xF, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 8, 0.0f);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            Licker_RestoreStepMotion(t, t->act[1]);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(((Licker *)t)->tilt, ((Licker *)t)->normal,
                                                                          (s8)t->posture);
            Licker_SnapToSurface(t);
            t->tellOthers = 7;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 0;
            } else {
                t->posture = 1;
            }
            Licker_RestoreStepMotion(t, t->act[1]);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(((Licker *)t)->tilt, ((Licker *)t)->normal,
                                                                          (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            Licker_RestoreStepMotion(t, t->act[1]);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(((Licker *)t)->tilt, ((Licker *)t)->normal,
                                                                          (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

#ifdef VERSION_F1
/* Action 1, step 18. Walks its route (motion 7) toward the goal point numbered by act[3], turning toward each node
   and keeping to the goal point itself once the route runs out. Within 200 units (300 after 120 frames) it turns to
   face the goal and, once facing it, rests there (step 19). It picks an idle step when that event flag is down.
   File 1 only. */
void Licker_WalkToGoalStep(Thing *t) {
    f32 dist;
    f32 dx;
    f32 dz;
    s16 d;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 7, 0.0f);
        activate_actor_animation_track_banks(t);
        t->pickup = t->act[3];
        t->node = 0xFF;
        t->nextNode = Nav_NextPoint(t->goalPos, (f32 *)(D_006DBCB0 + (t->pickup - 0x85) * 12), t->pos);
        if (t->nextNode != 0xFF) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        }
        t->timer1 = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
        dx = D_006DB674[t->pickup].x - t->pos[0];
        dz = D_006DB67C[t->pickup][0] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if (dist < 200.0f || (dist < 300.0f && t->timer1 > 0x78)) {
            d = (s16)func_00346C50(t->pos, (f32 *)(D_006DBCB0 + (t->pickup - 0x85) * 12)) - t->rot[1];
            if (d < 0x800 && d > -0x800) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0x13);
                t->act[3] = t->pickup;
            } else {
                t->rot[1] += S16_ClampAbs(d, t->turnSpeed2);
            }
            break;
        }
        if (t->nextNode != 0xFF && t->node != t->nextNode) {
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 50.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(t->goalPos, (f32 *)(D_006DBCB0 + (t->pickup - 0x85) * 12), t->pos);
                if (t->nextNode != 0xFF) {
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
                }
            }
        } else {
            *(Vec3 *)t->goalPos = D_006DB674[t->pickup];
            t->timer1++;
        }
        t->rot[1] += S16_ClampAbs((s16)func_00346C50(t->pos, t->goalPos) - t->rot[1], t->turnSpeed2);
        if (!BitSet(gEventFlags[t->pickup >> 5], t->pickup & 0x1F)) {
            Licker_PickIdleStep(t);
        }
        break;
    case 10:
    case 11:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 1, step 19. Rests in its crouch (motion 4, or 5 on the ceiling) while the event flag it was given is up;
   when its wait is over it goes to step 20 one time in 2.
   File 1 only. */
void Licker_RestWhileFlagStep(Thing *t) {
    f32 start;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->prevAct[1] == 0x14) {
            start = 22.0f;
        } else {
            start = 0.0f;
        }
        switch (t->posture) {
        case 0:
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 4, start);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 5, start);
            break;
        }
        activate_actor_animation_track_banks(t);
        t->pickup = t->act[3];
        return;
    case 1:
        if (--t->timer1 < 0) {
            if (gGame.playerNo == get_first_room_owner(t->scenario) && (random_number(1) & 1)) {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0x14);
                t->act[3] = t->pickup;
            } else {
                t->timer1 = 180 / gFrameStep;
            }
            if (!BitSet(gEventFlags[t->pickup >> 5], t->pickup & 0x1F)) {
                Licker_PickIdleStep(t);
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    case 10:
        t->act[2] = 0;
        break;
    }
}
#endif

/* match: built as -O4,s; the lower level keeps the Mat44 address in another place */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on


/* Action 2, step 3. Holds its target: plays motion 0x1D four times at most, stretched to the height between the
   two, until the target is free. Then it lets go with motion 0x1E and rests, or falls (action 3, step 4) when it
   has no health.
   File 2 sets enemy flag 0x2000 while the hold runs, also hands the frame task the byte at 0xBC4, and goes back to action 1 with timer 0xA.
   Both games. */
void Licker_HoldTargetStep(Thing *t) {
    Licker *licker = (Licker *)t;
    DrawObjFull *target = t->target;
    Vec3 off = D_006DBCD8;
    void *task;
    f32 factor;

    if (target == NULL) {
        return;
    }
#ifdef VERSION_F2
    if (t->act[2] < 3) {
        FIELD(t, u32, 0xCB0) |= 0x2000; /* File 2 flags the hold */
    }
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x1D, 0.0f);
        activate_actor_animation_track_banks(t);
        t->timer1 = 4;
        flvecRotY(&off.x, kTwoPi * (f32)(Licker_GetFacingAngle(t) & 0xFFFF) / 65536.0f);
        t->pos[0] = target->pos[0] + off.x;
        t->pos[2] = target->pos[2] + off.z;
        licker->unkD32 = 1;
        break;
    case 1:
        if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2]++;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x1E, 0.0f);
        } else if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                t->act[2]++;
                target->unkB1C[2] = 0x63;
                request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x1E, 0.0f);
            }
        }
        if (t->layers[0].frame == 18.0f) {
            task = create_callback_task(t, Task_CopyMatricesScaledByFrame);
            if (task != NULL) {
                licker->unkD32 = 0;
                ((u8 *)task)[3] = 0x24;
#ifdef VERSION_F2
                ((u8 *)task)[4] = *((u8 *)t + 0xBC4); /* File 2 also hands the task this byte */
#endif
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
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, VER(0xD, 0xA));
                t->act[2] = 2;
            } else {
                transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 3, 4);
            }
        }
        if (10.0f == t->layers[0].frame) {
            licker->unkD32 = 1;
        }
        factor = t->unkC40 - (t->unkC40 - 1.0f) / licker->unk1E8 * t->layers[0].frame;
        factor /= t->scale[2];
        flmatScaleFactor33(((ModelBones *)t->model)->unk890 + 1, 1.0f, 1.0f, factor);
        break;
    case 12:
        t->act[2] = 0;
        break;
    }
}

#pragma pop

/* Action 3, step 3. Is knocked off the wall or ceiling it holds on to: plays motion 0x24, is pushed away from the
   surface, falls and lands. Written as GiantSpider_JumpOffSurfaceStep: the fall starts at the speed it was pushed off
   with.
   Both games. */
void Licker_KnockedOffSurfaceStep(Thing *t) {
    Licker *licker = (Licker *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x24, 0.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 8.0f)) {
            t->act[2]++;
            *(s16 *)t->unkC = 16 / gFrameStep;
            Vec3_Scale(licker->fall, licker->normal, 5.0f * gFrameStep);
            licker->fall[1] = 0.0f;
            t->unkD0 = gFrameStep;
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
            t->noFloor = 1;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x25, 0.0f);
            activate_actor_animation_track_banks(t);
            t->unkC40 = t->pos[1] - (D_00239E80 + licker->floorY);
            if (t->unkC40 == 0.0f) {
                t->unkC40 = D_00239E14;
            }
            t->posture = 0;
            Char_BounceHeadingOffWall(t, licker->normal);
            Licker_StartFall(t, t->unkC40, licker->fall[1]);
        }
        break;
    case 3:
        t->noFloor = 1;
        licker->fall[1] -= t->unkD0;
        t->pos[1] += licker->fall[1];
        if (--t->timer1 < 0 || t->pos[1] <= D_00239E80 + licker->floorY) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 4, 0);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}


#ifdef VERSION_F1
/* Action 5, step 1. Stays hidden after it died, with its health back, until its set's timer has run out. Then it
   comes back: at the room's place for it (step 3) or 400 above the floor it died on (step 2).
   File 1 only. */
void Licker_ReturnFromHidingStep(Thing *t) {
    Licker *licker = (Licker *)t;
    RelocRecord *record;
    s8 step;

    t->moveFlags |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->color[3] = t->color[0] = t->color[1] = t->color[2] = 0xFF;
        t->hp = t->maxHp;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        refresh_actor_control_and_snapshot_current_substate_candidate(t);
        break;
    case 1:
        if (gEnemySetTimer[t->set] == 0xFF) {
            record = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(
                t->scenario, licker->unkB99, t->params[9]);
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
            gEnemySets[t->set].hiddenStep = step;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}

/* Action 5, step 2. Drops in from the ceiling, its motion stretched to the length of the fall, lands and goes to
   action 1.
   File 1 only. */
void Licker_DropInStep(Thing *t) {
    Licker *licker = (Licker *)t;
    f32 height;

    t->moveFlags |= 5;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->posture = 2;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0x13, 0.0f);
        height = t->pos[1] - licker->floorY;
        t->unkC40 = height;
        if (height == 0.0f) {
            t->unkC40 = D_00239E14;
        }
        Licker_StartFall(t, t->unkC40, 0.0f);
        t->timer1 *= gFrameStep;
        break;
    case 1:
        t->noFloor = 1;
        licker->fall[1] -= t->unkD0;
        t->pos[1] += licker->fall[1];
        if (tick_actor_animation_tracks_candidate(t, 20.0f / (f32)t->timer1) > 0) {
            t->act[2]++;
            t->posture = 0;
            Char_BounceHeadingOffWall(t, licker->normal);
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
            gEnemySets[t->set].hiddenStep = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0);
        }
        break;
    }
}

#endif

/* The licker picks how to answer its target (keep its distance, go for it, or attack when close), seeing 300 units
   all round from the ceiling and 600 units straight ahead elsewhere; it returns -1 when it stays in step 8.
   File 2 has no answer for code 2, and its step numbers are lower (9, 0xA, 0xB, 0xD).
   Both games. */
s32 Licker_PickResponseAction(Thing *t) {
    s32 code;
    s32 r;
    s32 range;
    f32 far;

    if (t->target == NULL) {
        return 0;
    }
    if (t->posture == 2) {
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
#ifdef VERSION_F1 /* File 2 has no answer for code 2 */
    case 2:
        t->act[0] = 1;
        t->act[1] = (random_number(1) & 1) + 9;
        break;
#endif
    case 3:
        r = random_number(1) & 0xF;
        if (r < 4) {
            t->act[0] = 1;
            t->act[1] = VER(0xC, 9);
        } else if (r < 6) {
            t->act[0] = 1;
            if (t->posture == 2) {
                t->act[1] = VER(0xE, 0xB);
            } else {
                t->act[1] = VER(0xC, 9);
            }
        } else if (r < 8 && t->prevAct[0] != 2) {
            Licker_ChooseCloseAttack(t);
        } else {
            t->act[0] = 1;
            t->act[1] = VER(0xD, 0xA);
        }
        break;
    case 4:
        Licker_ChooseCloseAttack(t);
        break;
    default:
        t->act[0] = 1;
        if (t->unkC27 == 6 && t->posture != 2) {
            t->act[1] = VER(0x10, 0xD);
        } else if (t->unkC27 == 4) {
            if (t->act[1] == 8) {
                return -1;
            }
            t->act[1] = 8;
        } else {
            t->act[1] = VER(0xD, 0xA);
        }
        break;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return code;
}

#ifdef VERSION_F1

/* The licker picks its next action toward its target unless scenario 2 sends it elsewhere first, idling when the
   target interests it too little and turning to face it first when it is well to the side.
   File 1 only. */
void Licker_ReactToTarget(Thing *t) {
    s8 pick;

    if (start_room23_mask_action(t) != 0) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->interest[(u8)t->unkC25][t->targetIndex] < 250) {
        Licker_PickIdleStep(t);
        return;
    }
    pick = Licker_PickResponseAction(t);
    if (pick < 0) {
        return;
    }
    if (t->act[0] == 1 && (pick == 1 || pick == 3) && (t->targetAngle < -0x800 || t->targetAngle > 0x800)) {
        t->act[3] = t->act[1];
        t->act[1] = 4;
    }
    if (t->act[0] == 1 && t->act[1] != 2 && t->act[1] != 13 && (t->motion == 4 || t->motion == 5)) {
        t->act[2] = 10;
    } else if (t->act[0] == 2 && (t->act[1] == 1 || t->act[1] == 2) && t->motion != 4 && t->motion != 5) {
        t->act[2] = 12;
    }
    Licker_SetStepTimers(t);
    t->tellOthers = 7;
}

/* Builds the licker's matrix from its rotation (and the tilt of the wall or ceiling it holds), moves it by its own
   movement and the outside push stored for this frame, and clears both. In one room of scenario 2 it keeps a
   ceiling licker below a set limit.
   File 1 only. */
void Licker_BuildMatrixAndMove(Thing *t) {
    Licker *licker = (Licker *)t;
    f32 move[3];
    f32 rot[16];
    f32 limit;
    f32 *mtx = t->mtx;

    flmatInit(mtx);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], mtx);
    if (t->posture != 0) {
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
    if (gOptions.scenario == 2 && gOptions.room == 0x1B && t->posture == 2) {
        limit = (f32)0x2D78;
        if (!(t->pos[2] <= limit)) {
            t->pos[2] = limit;
        }
    }
    mtx[12] = t->pos[0];
    mtx[13] = t->pos[1];
    mtx[14] = t->pos[2];
}

/* Probes ahead along the licker's velocity vector; when a climbable wall blocks the segment, aligns its heading and
   position to the wall normal and enters surface-change step 0xF.
   File 1 only. */
void Licker_StepOntoWallAhead(LickerLeapView *t) {
    s32 kind;
    Vec3 hit;
    Vec3 nrm;
    Vec3 end;
    Vec3 step;
    Vec3 zero = { 0 };
    s32 flip;
    f32 len;
    f32 d;

    len = flvecCalcLength(t->e.vel);
    if (len <= 0.0f) {
        return;
    }
    if (t->e.motion == 0xA || t->e.motion == 0xB) {
        Vec3_Scale(&step.x, t->e.vel, 60.0f / len);
    } else {
        Vec3_Scale(&step.x, t->e.vel, 100.0f / len);
    }
    func_003404F0(&end.x, &step.x, t->e.pos);
    if (Grid_ShortenSegment(t->e.pos, &end.x, &hit.x, &nrm.x, -1, 0, &kind) == 0) {
        return;
    }
    if (!(kind & 1)) {
        return;
    }
    if (!(kind & 0x100000)) {
        return;
    }
    t->e.prevAct[0] = t->e.act[0];
    t->e.prevAct[1] = t->e.act[1];
    t->savedMotion = t->e.motion;
    t->e.act[3] = t->e.act[1];
    t->e.act[1] = 0xF;
    flip = 0;
    if (t->e.posture == 0) {
        t->e.act[2] = 2;
    } else {
        t->e.act[2] = 3;
    }
    if (t->e.posture == 2) {
        if (flvecInnerProduct(t->normal, &nrm.x) == 0.0f) {
            if (t->e.motion == 0xA) {
                t->e.rot[1] = (s16)func_00346C50(&nrm.x, &zero.x) + 0x4000;
            } else if (t->e.motion == 0xB) {
                t->e.rot[1] = (s16)func_00346C50(&nrm.x, &zero.x) - 0x4000;
            } else {
                t->e.rot[1] = func_00346C50(&nrm.x, &zero.x);
            }
            flip = 1;
        } else {
            if (t->e.motion == 0xA) {
                t->e.rot[1] = (s16)func_00346C50(&zero.x, &nrm.x) + 0x4000;
            } else if (t->e.motion == 0xB) {
                t->e.rot[1] = (s16)func_00346C50(&zero.x, &nrm.x) - 0x4000;
            } else {
                t->e.rot[1] = func_00346C50(&zero.x, &nrm.x);
            }
        }
    } else {
        if (t->e.motion == 0xA) {
            t->e.rot[1] = (s16)func_00346C50(&nrm.x, &zero.x) + 0x4000;
        } else if (t->e.motion == 0xB) {
            t->e.rot[1] = (s16)func_00346C50(&nrm.x, &zero.x) - 0x4000;
        } else {
            t->e.rot[1] = func_00346C50(&nrm.x, &zero.x);
        }
    }
    if (t->e.motion == 0xA || t->e.motion == 0xB) {
        d = 51.0f;
    } else {
        d = 101.0f;
    }
    t->e.moveFlags |= 1;
    t->e.pos[0] = hit.x + nrm.x * d;
    t->e.pos[1] = hit.y + nrm.y * d;
    t->e.pos[2] = hit.z + nrm.z * d;
    Licker_BuildMatrixAndMove((Thing *)t);
    if (flip != 0) {
        t->e.rot[1] += -0x8000;
    }
    t->e.tellOthers = 7;
    t->wallHit = hit;
    *(Vec3 *)t->normal = nrm;
}

/* Goes back to the motion of the given step after the licker has changed to another surface.
   File 1 only. */
void Licker_RestoreStepMotion(Thing *t, s8 kind) {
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
        if (t->motion == 14 || t->motion == 16) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xA, 0.0f);
        } else if (t->motion == 15 || t->motion == 17) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 0xB, 0.0f);
        }
        break;
    default:
        switch (t->posture) {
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

/* Returns the heading from the licker to a point, as seen on the surface it holds on to.
   File 1 only. */
s16 Licker_GetHeadingToPoint(Thing *t, f32 *target) {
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

    switch (t->posture) {
    case 0:
        r = func_00346C50(t->pos, target);
        break;
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(licker->normal, &b.x, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    case 2:
        build_direction_pair_quaternion_from_normalized_sum_candidate(&a.x, licker->normal, q2);
        build_direction_pair_quaternion_from_normalized_sum_candidate(licker->normal, &b.x, q1);
        flQuatMul(q2, q1, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    }
    return r;
}
#endif


/* The licker's knockback pairs, defined in enemy_choices_f1.c. */
extern u8 D_0023AC30[8];
extern void (*gHitEffects[])(Thing *, s32);
void *Enemy_FindAttacker(Thing *t);
s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);
void request_spatial_actor_sound_bank12();

#ifdef VERSION_F1
/* Takes a hit, as Dog_TakeHit: frees a player it holds, applies the damage and marks its set dead, then picks the
   reaction. While holding a target (action 2, step 3) it lets go early on or is knocked back; on a wall or ceiling it
   is knocked off (action 3, step posture + 2) when the hit hurts; otherwise it flinches by the hit's strength or is
   knocked back. Returns 0 when it let go, 2 for a knockback, else 1.
   File 1 only. */
s32 Licker_TakeHit(Thing *t) {
    Thing *hit;
    s8 res;
    u8 act0;

    hit = Enemy_FindAttacker(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    gHitEffects[t->hitKind](t, 0);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)hit);
    }
    res = Enemy_ApplyHitDamage(t, hit, 1000);
    if (res == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (res == 2) {
        gEnemySets[t->set].dead = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    act0 = t->act[0];
    if (act0 == 2) {
        t->contactFlags |= 1;
        if (t->act[1] == 3) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            Knockback_StartRandomPair(D_0023AC30, (Knock *)t->unkCD8);
            return 2;
        }
        if (t->posture != 0 && res != 0) {
            t->act[0] = 3;
            t->act[1] = t->posture + 2;
        } else {
            t->act[0] = 3;
            switch (t->hitStrength) {
            case 0:
                t->act[1] = 0;
                break;
            case 1:
                t->act[1] = 1;
                break;
            case 2:
                t->act[1] = t->posture + 2;
                break;
            }
        }
    } else if (act0 == 3) {
        if (t->posture != 0 && (t->act[1] == 0 || t->act[1] == 1) && res != 0) {
            t->act[0] = 3;
            t->act[1] = t->posture + 2;
        } else if (t->act[1] == 4) {
            t->act[0] = 3;
            t->act[1] = 5;
        } else {
            Knockback_StartRandomPair(D_0023AC30, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (act0 == 4) {
        if (res == 1 && (t->act[1] == 1 || t->act[1] == 5)) {
            t->act[0] = 3;
            t->act[1] = t->posture + 2;
        } else {
            Knockback_StartRandomPair(D_0023AC30, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (t->act[1] == 0xF) {
        Knockback_StartRandomPair(D_0023AC30, (Knock *)t->unkCD8);
        return 2;
    } else if (t->posture != 0 && res != 0) {
        t->act[0] = 3;
        t->act[1] = t->posture + 2;
    } else if (t->act[1] == 0xE) {
        t->act[0] = 3;
        t->act[1] = 5;
    } else {
        t->act[0] = 3;
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = t->posture + 2;
            break;
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}

/* Probes the floor and ceiling height bounds and three segment steps ahead of a clinging licker, wrapping onto the
   adjoining surface at step 15 or snapping back to its previous spot when support ends.
   File 1 only. */
void Licker_FollowSurfaceEdge(Thing *t) {
    LickerEdgeView *v = (LickerEdgeView *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 innerEnd;
    Vec3 start;
    Vec3 innerStart;
    Vec3 step;
    LickerEdgeVec3 origin = { 0.0f, 0.0f, 0.0f };
    f32 matrix[16];
    f32 q[4];
    f32 length;
    f32 radius;
    f32 inset = 20.0f;
    s16 angle;
    u8 side;

    length = flvecCalcLength(&v->vel.x);
    if (length <= 0.0f) {
        return;
    }
    *(LickerEdgeVec3 *)&end = v->vel;
    if (v->motion == 10 || v->motion == 11) {
        Vec3_Scale(&step.x, &end.x, 60.0f / length);
        radius = 51.0f;
    } else {
        Vec3_Scale(&step.x, &end.x, 100.0f / length);
        radius = 101.0f;
    }
    end.x += step.x + (t->pos[0] + v->refVec.x);
    end.y += step.y + (t->pos[1] + v->refVec.y);
    end.z += step.z + (t->pos[2] + v->refVec.z);
    if (end.y < v->lowerHeight) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        v->savedMotion = v->motion;
        t->act[3] = t->act[1];
        t->act[1] = 15;
        t->act[2] = 2;
        if (v->motion == 10) {
            t->rot[1] = (s16)func_00346C50(&origin.x, &v->refVec.x) + 0x4000;
        } else if (v->motion == 11) {
            t->rot[1] = (s16)func_00346C50(&origin.x, &v->refVec.x) - 0x4000;
        } else {
            t->rot[1] = func_00346C50(&origin.x, &v->refVec.x);
        }
        t->pos[1] = v->lowerHeight + radius;
        Licker_BuildMatrixAndMove(t);
        t->tellOthers = 7;
        return;
    }
    if (!(end.y <= v->upperHeight)) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        v->savedMotion = v->motion;
        t->act[3] = t->act[1];
        t->act[1] = 15;
        t->act[2] = 3;
        if (v->motion == 10) {
            t->rot[1] = (s16)func_00346C50(&v->refVec.x, &origin.x) + 0x4000;
        } else if (v->motion == 11) {
            t->rot[1] = (s16)func_00346C50(&v->refVec.x, &origin.x) - 0x4000;
        } else {
            t->rot[1] = func_00346C50(&v->refVec.x, &origin.x);
        }
        t->pos[1] = v->upperHeight - radius;
        Licker_BuildMatrixAndMove(t);
        t->tellOthers = 7;
        return;
    }
    innerEnd.x = end.x - v->refVec.x * inset;
    innerEnd.y = end.y - v->refVec.y * inset;
    innerEnd.z = end.z - v->refVec.z * inset;
    func_003404F0(&start.x, t->prevPos, &v->refVec.x);
    innerStart.x = start.x - v->refVec.x * inset;
    innerStart.y = start.y - v->refVec.y * inset;
    innerStart.z = start.z - v->refVec.z * inset;
    if (Grid_ShortenSegment(&start.x, &end.x, &hit.x, &normal.x, -1, 0, &kind)) {
        if ((kind & 1) && (kind & 0x100000)) {
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            v->savedMotion = v->motion;
            t->act[3] = t->act[1];
            t->act[1] = 15;
            t->act[2] = 0;
            side = 2;
            goto align;
        }
    }
    if (Grid_ShortenSegment(&end.x, &innerEnd.x, &hit.x, &normal.x, -1, 0, &kind)) {
        if ((kind & 1) && (kind & 0x100000)) {
            side = 1;
            goto align;
        }
    }
    if (Grid_ShortenSegment(&innerEnd.x, &innerStart.x, &hit.x, &normal.x, -1, 0, &kind)) {
        if ((kind & 1) && (kind & 0x100000)) {
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            v->savedMotion = v->motion;
            t->act[3] = t->act[1];
            t->act[1] = 15;
            t->act[2] = 1;
            side = 3;
            goto align;
        }
    }
    *(LickerEdgeVec3 *)t->pos = *(LickerEdgeVec3 *)t->prevPos;
    Enemy_ForgetTargets(t);
    Licker_SnapToSurface(t);
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0);
    return;

align:
    if (side == 1) {
        Vec3_Sub(&v->contact.x, &hit.x, &step.x);
        v->refVec = *(LickerEdgeVec3 *)&normal;
        build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, &v->refVec.x, (s8)t->posture);
        return;
    }
    if (side == 2) {
        if (v->motion == 10) {
            t->rot[1] = (s16)func_00346C50(&normal.x, &origin.x) + 0x4000;
        } else if (v->motion == 11) {
            t->rot[1] = (s16)func_00346C50(&normal.x, &origin.x) - 0x4000;
        } else {
            t->rot[1] = func_00346C50(&normal.x, &origin.x);
        }
        t->pos[0] = hit.x + normal.x * radius;
        t->pos[1] = hit.y + normal.y * radius;
        t->pos[2] = hit.z + normal.z * radius;
    } else if (side == 3) {
        if (v->motion == 10) {
            t->rot[1] = (s16)func_00346C50(&origin.x, &normal.x) + 0x4000;
        } else if (v->motion == 11) {
            t->rot[1] = (s16)func_00346C50(&origin.x, &normal.x) - 0x4000;
        } else {
            t->rot[1] = func_00346C50(&origin.x, &normal.x);
        }
        t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
        t->pos[1] = hit.y - (innerEnd.y - end.y) - normal.y * radius;
        t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
    }
    Licker_BuildMatrixAndMove(t);
    build_direction_pair_quaternion_from_normalized_sum_candidate(&v->refVec.x, &normal.x, q);
    flQuatCnv(q, matrix);
    if (matrix[8] == 1.0f) {
        matrix[8] = D_00239E30;
    }
    angle = (s16)(0.5f + 65536.0f * flArcSin(matrix[8]) / kTwoPi);
    t->rot[1] += (s16)(angle & 0xFFFF);
    v->contact = *(LickerEdgeVec3 *)&hit;
    v->refVec = *(LickerEdgeVec3 *)&normal;
    t->tellOthers = 7;
}
#endif
