/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_move_action.c */
/* The alpha hunter, MA-124 (enemy type 22): the function that runs action 1, its standing step, its timers and the
   cooldowns of its attacks. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "alpha_hunter.h"
#ifdef VERSION_F1
#include "alpha_hunter_door_f1.h"
#endif

extern u8 gFrameStep;               /* frames per game frame */
extern u8 *D_0023BEC0;              /* the hunter's work block */
extern void (*D_006DAE50[])(Thing *t);  /* the steps of action 1 */

void activate_actor_animation_track_banks(Thing *t);
s32 AlphaHunter_TryStartAttack(Thing *t);
s16 Enemy_RandomWaitFrames(void);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
f32 func_003400C0(s32 angle);
f32 func_00340100(s32 angle);
void func_003404F0(f32 *out, f32 *a, f32 *b);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

#ifndef VERSION_F2
void AlphaHunter_ApproachTarget();
void AlphaHunter_BackAwayStep();
void AlphaHunter_BackHop();
void AlphaHunter_ChaseTarget();
void AlphaHunter_GlideToSentPose();
void AlphaHunter_HopForward();
void AlphaHunter_Idle();
void AlphaHunter_PlayMotion6ThenChoose();
void AlphaHunter_Roam();
void AlphaHunter_RunAfterTarget();
void AlphaHunter_StandAndAim(Enemy *t);
void AlphaHunter_TurnInPlaceStep();
void AlphaHunter_WaitAndWatch();
#endif

#ifndef VERSION_F2
/* Movement. */
void (*D_006DAE50[13])(Enemy *t) = {
    (void (*)(Enemy *t))AlphaHunter_Idle, (void (*)(Enemy *t))AlphaHunter_Roam,
    (void (*)(Enemy *t))AlphaHunter_StandAndAim, (void (*)(Enemy *t))AlphaHunter_ChaseTarget,
    (void (*)(Enemy *t))AlphaHunter_ApproachTarget, (void (*)(Enemy *t))AlphaHunter_RunAfterTarget,
    (void (*)(Enemy *t))AlphaHunter_HopForward, (void (*)(Enemy *t))AlphaHunter_BackHop,
    (void (*)(Enemy *t))AlphaHunter_BackAwayStep, (void (*)(Enemy *t))AlphaHunter_PlayMotion6ThenChoose,
    (void (*)(Enemy *t))AlphaHunter_WaitAndWatch, (void (*)(Enemy *t))AlphaHunter_GlideToSentPose,
    (void (*)(Enemy *t))AlphaHunter_TurnInPlaceStep,
};
#endif

/* Action 1: looks for its target and runs the step.
   File 1 only. */
void AlphaHunter_RunMoveAction(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x18);
    D_006DAE50[t->act[1]](t);
}

/* Action 1, step 2. Stands and aims its body at the target until its timer runs out, then chooses what to do next. Once
   its wait is over, another move can start first.
   File 1 only. */
void AlphaHunter_StandAndAim(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        AlphaHunter_ChangeMotion(t, 0);
        activate_actor_animation_track_banks(t);
        AlphaHunter_AimBodyAtTarget(t, 0);
        break;
    case 1:
        if (*(s16 *)t->unkC != 0) {
            if (--*(s16 *)t->unkC <= 0) {
                *(s16 *)t->unkC = 0;
            }
        } else if (AlphaHunter_TryStartAttack(t)) {
            AlphaHunter_AimBodyAtTarget(t, 0);
            break;
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        AlphaHunter_AimBodyAtTarget(t, 1);
        if (--t->timer1 <= 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 3, step 9. Goes straight back to action 1, step 3.
   File 1 only. */
void AlphaHunter_ResumeChase(void *t) {
    AlphaHunter_StartChase(t);
}

/* Action 7, step 2. Does nothing.
   File 1 only. */
void AlphaHunter_EntranceStep2(void) {
}

/* Sets the timers a step starts with: steps 0 to 4 of action 1 last a while, and the last three also wait a
   second.
   File 1 only. */
void AlphaHunter_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
            t->timer1 = ((random_number(1) & 3) * 60 + 0x78) / gFrameStep;
            break;
        case 2:
            *(s16 *)t->unkC = 0x3C / gFrameStep;
            t->timer1 = ((random_number(1) & 3) * 60 + 0x3C) / gFrameStep;
            break;
        case 3:
            *(s16 *)t->unkC = 0x3C / gFrameStep;
            t->timer1 = 0x78 / gFrameStep;
            break;
        case 4:
            *(s16 *)t->unkC = 0x3C / gFrameStep;
            t->timer1 = 0x168 / gFrameStep;
            break;
        }
        break;
#ifdef VERSION_F2
    case 2:
        break;
    case 3:
        switch (t->act[1]) {
        case 7:
            if (t->hitWhere != 0) {
                t->timer1 = 0x2A;
            } else {
                t->timer1 = 0x24;
            }
            break;
        }
        break;
    case 4:
        switch (t->act[1]) {
        case 0:
        case 2:
        case 4:
            if (t->prevAct[0] != 4) {
                *(s16 *)t->unkC = 1;
            }
            break;
        case 1:
        case 3:
            if (t->prevAct[0] != 4) {
                *(s16 *)t->unkC = 1;
            }
            break;
        }
        break;
    case 5:
        break;
#else
    case 2:
    case 3:
    case 4:
    case 5:
        break;
#endif
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/alpha_hunter/alpha_hunter_steps_f2.c. */
/* Looks for a wall within reach of o, yawOffset to the side of its heading. When there is one, gives its normal and the
   point hit and returns 1.
   File 1 only. */
s32 AlphaHunter_ProbeForWall(DrawObjFull *o, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    s16 yaw;

    yaw = o->unk92 + yawOffset;
    to[0] = reach * func_003400C0(yaw);
    to[2] = reach * func_00340100(yaw);
    to[1] = 0;
    func_003404F0(to, to, o->pos);
    if (Grid_ShortenSegment(
            o->pos, to, hit, normal, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* Counts down the alpha hunter's two cooldowns.
   Both games. */
void AlphaHunter_CountDownCooldowns(void) {
    u16 i;

    for (i = 0; i < 2; i++) {
        s16 *c = (s16 *)(D_0023BEC0 + i * 2 + 0x5C);

        if (*c > 0) {
            *c = *c - 1;
        }
    }
}

/* Actions 6, 8 and 9. Do nothing.
   File 1 only. */
void AlphaHunter_UnusedAction(void) {
}

#ifdef VERSION_F1
/* Action 7, step 3: resolves the linked door or trigger-zone endpoint for the hunter's set, steps through the door
   sequence while reporting periodic updates, and enters idle or roam once inside.
   File 1 only. */
void AlphaHunter_StepLinkedDoor(Thing *t) {
    AlphaHunterDoorView *v = (AlphaHunterDoorView *)t;
    u8 bank;
    u8 outId;
    u8 unused;
    Vec3 pt;
    Vec3 rot;
    s32 id;
    s32 status;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 0;
    switch (t->act[2]) {
    case 0:
        v->active1 = 1;
        id = D_0071A054[t->set * 0x60];
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(id, &bank, &outId, &unused) == 0) {
            return;
        }
        if (bank != 0) {
            dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, id, (DrawObjFull *)t);
            t->rot[1] = v->doorYaw;
            *(AlphaHunterVec3 *)t->pos = v->doorPos;
        } else {
            if (resolve_interaction_pose_through_two_id_banks_candidate(
                    id, (DrawObjFull *)t, v->doorPos.v, &v->doorYaw, 0) == 0) {
                return;
            }
            t->rot[1] = v->doorYaw;
            *(AlphaHunterVec3 *)t->pos = v->doorPos;
            pt.x = 0.0f;
            pt.y = 0.0f;
            pt.z = 55.0f;
            Thing_RotateVector(t, &pt.x, &rot.x);
            pt.x = t->pos[0] + rot.x;
            pt.y = t->pos[1] + rot.y;
            pt.z = t->pos[2] + rot.z;
            v->doorActive = 0;
            v->doorKind = 0;
            Zone_Trigger(50.0f, &pt.x, (DrawObjFull *)t, 4);
        }
        if (v->doorActive != 0) {
            switch (v->doorKind) {
            default:
                return;
            case 0:
                break;
            case 7:
                t->act[2] = 1;
                t->timer1 = 30;
                AlphaHunter_ChangeMotionNoBlend(t, 1);
                activate_actor_animation_track_banks(t);
                break;
            case 0x1A:
            case 0x29:
                switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)id)) {
                case 1:
                case 6:
                    t->act[2] = 1;
                    t->timer1 = 30;
                    AlphaHunter_ChangeMotionNoBlend(t, 1);
                    activate_actor_animation_track_banks(t);
                    break;
                case 5:
                    t->act[2] = 2;
                    AlphaHunter_ChangeMotionNoBlend(t, 0);
                    activate_actor_animation_track_banks(t);
                    break;
                case 4:
                    t->act[2] = 3;
                    t->timer1 = 30;
                    Actor_StartDoorModelProgram(t, v->doorModel);
                    AlphaHunter_ChangeMotionNoBlend(t, 0);
                    activate_actor_animation_track_banks(t);
                    break;
                default:
                    t->act[2] = 4;
                    AlphaHunter_ChangeMotionNoBlend(t, 0x12);
                    activate_actor_animation_track_banks(t);
                    v->contactFlag &= ~1;
                    break;
                }
                break;
            case 1:
            case 3:
            case 2:
            case 4:
            case 5:
            case 6:
            case 0x27:
            case 0x28:
                t->act[2] = 4;
                t->timer2 = 3;
                AlphaHunter_ChangeMotionNoBlend(t, 0x12);
                activate_actor_animation_track_banks(t);
                v->contactFlag &= ~1;
                break;
            }
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    case 2:
        switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(D_0071A054[t->set * 0x60])) {
        case 1:
        case 6:
            t->act[2] = 1;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 1);
            activate_actor_animation_track_banks(t);
            break;
        case 4:
            t->act[2] = 3;
            t->timer1 = 30;
            Actor_StartDoorModelProgram(t, v->doorModel);
            AlphaHunter_ChangeMotion(t, 0);
            activate_actor_animation_track_banks(t);
            break;
        case 5:
            break;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2] = 1;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 1);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (--t->timer2 <= 0) {
                t->timer2 = 3;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x22);
            }
        }
        v->doorActive = 0;
        v->doorKind = 0;
        id = D_0071A054[t->set * 0x60];
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(1, id, (DrawObjFull *)t);
        t->rot[1] = v->doorYaw;
        *(AlphaHunterVec3 *)t->pos = v->doorPos;
        status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u8)id);
        if (status == 1 || status == 6) {
            t->act[2]++;
            v->contactFlag |= 1;
        } else if (v->doorActive != 0) {
            switch (v->doorKind) {
            case 7:
                t->act[2]++;
                v->contactFlag |= 1;
                break;
            }
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            t->act[2]++;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 6:
        if (--t->timer1 <= 0) {
            t->act[2] = 1;
            t->timer1 = 30;
            AlphaHunter_ChangeMotion(t, 1);
            activate_actor_animation_track_banks(t);
        }
        break;
    }
}
#endif
