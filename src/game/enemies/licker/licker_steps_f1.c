/* FILE 1 ONLY | game > enemies > licker > licker_steps_f1.c */
/* Licker (type 0), File 1: the steps of walking a route, resting, pouncing, holding its target, being knocked off a
   surface,
   coming back from hiding and dropping in, then how it picks a response to its target and builds its pose each frame.
   Which function runs each step is listed in licker.c. */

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

extern f32 D_00239E14;
extern f32 kTwoPi; /* 2 pi */
extern u8 gFrameStep; /* frames per game frame */
extern u8 gEnemySetTimer[]; /* per enemy set: a timer (0xFF: off) */
extern u32 gEventFlags[]; /* the event flags */
extern SpeedRow gEnemySpeeds[];
extern EnemySet gEnemySets[];

void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s32 mode);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void func_340310(s16 x, s16 y, s16 z, f32 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);
s32 func_00346C50(f32 *a, f32 *b);
RelocRecord *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 a, u16 b, u16 slot);
void Char_BounceHeadingOffWall(Thing *t, f32 *v);
void Licker_ReactToTarget(Thing *t);
void Licker_StartFall(Thing *t, f32 height, f32 speed);
s8 steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(Thing *t);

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

/* match: passing the table word through a parameter keeps the compiler's operand order of the bit test.
   File 1 only. */
static inline s32 BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Action 1, step 1. Walks along the route points (motion 6), steering clear of edges and walls, until its wait is
   over or it sees a target.
   File 1 only. */
void Licker_WalkRouteStep(Thing *t) {
    s32 frames;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, 6, 0.0f);
        activate_actor_animation_track_banks(t);
        if (t->prevAct[0] != 1 || t->prevAct[1] != 1) {
            Enemy_UpdateRouteGoal(t, 0, t->unkB9D);
        } else {
            Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
        }
        break;
    case 1:
        frames = t->timer1 - 1;
        t->timer1 = frames;
        if ((s16)frames < 0) {
            Licker_PickIdleStep(t);
        } else {
            if (Thing_PickTarget(t, 250) != 0) {
                Licker_ReactToTarget(t);
            }
            if (steer_actor_61c3e0_away_from_surface_boundaries_or_segments_candidate(t) == 0) {
                Enemy_UpdateRouteGoal(t, 1, t->unkB9D);
                t->rot[1] += S16_ClampAbs(func_346C50(t->pos, (f32 *)t->unkC44) - t->rot[1], t->turnSpeed);
            }
        }
        tick_actor_animation_tracks_candidate(t, gEnemySpeeds[t->speedRow].speed);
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

/* match: built as -O4,s; the lower level keeps the Mat44 address in another place */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* Action 2, step 2. Pounces on its target with motion 0x1C, stretched or shortened to reach the target's height.
   When it gets hold of a player or partner it goes to step 3, otherwise it crouches (action 1, step 13).
   File 1 only. */
void Licker_PounceStep(Thing *t) {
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
        if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            licker->unk115 |= 1;
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 1, 0xD);
            t->act[2] = 2;
        } else if (t->grabAnswer == 1 && Thing_TakeCandidateTarget(t) != 0) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, 2, 3);
        }
        if (t->unkC40 != 1.0f) {
            bone = ((ModelBones *)t->model)->unk890;
            height = t->layers[0].frame;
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
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* Action 2, step 3. Holds its target: plays motion 0x1D four times at most, stretched to the height between the
   two, until the target is free. Then it lets go with motion 0x1E and rests, or falls (action 3, step 4) when it
   has no health.
   File 1 only. */
void Licker_HoldTargetStep(Thing *t) {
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
   surface, falls and lands.
   File 1 only. */
#ifdef NON_MATCHING /* 192 instructions, not 191: the original loads 5.0 before it counts act[2] up */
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
            Vec3_Scale(licker->fall, licker->normal, 5.0f * (f32)(u32)gFrameStep);
            licker->fall[1] = 0.0f;
            t->unkD0 = (f32)(u32)gFrameStep;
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
            Licker_StartFall(t, t->unkC40, -10.0f);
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
#endif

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

/* The licker picks how to answer its target (keep its distance, go for it, or attack when close), seeing 300 units
   all round from the ceiling and 600 units straight ahead elsewhere; it returns -1 when it stays in step 8.
   File 1 only. */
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
            if (t->posture == 2) {
                t->act[1] = 0xE;
            } else {
                t->act[1] = 0xC;
            }
        } else if (r < 8 && t->prevAct[0] != 2) {
            Licker_ChooseCloseAttack(t);
        } else {
            t->act[0] = 1;
            t->act[1] = 0xD;
        }
        break;
    case 4:
        Licker_ChooseCloseAttack(t);
        break;
    default:
        t->act[0] = 1;
        if (t->unkC27 == 6 && t->posture != 2) {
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
    func_340310(t->rot[0], t->rot[1], t->rot[2], mtx);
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
