/* BOTH GAMES | game > enemies > leechman > leechman.c */
/* Leechman (type 27). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "leechman.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "zonerec.h"
#include "effect.h"
#include "relation.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"

extern u8 gFrameStep;
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
void remove_type3200_and_route_operation_four_candidate(u8 a);
extern void (*jtbl_23A890)(Thing *t);

extern s8 D_006FC010[];

/* Action 1, step 5. Chases its target along route nodes until the wait ends, the target is within 100, or room 0x20's
   door triggers.
   File 1 only. */
void Leechman_ChaseTarget(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;
    DrawObjFull *target = t->target;

    if (target == NULL) {
        return;
    }
    l->chaseTime++;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (target->status & 2) {
            Leechman_PlayMotion(t, 3, 0.0f);
        } else {
            Leechman_PlayMotion(t, 2, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (t->prevAct[0] != 1 || t->prevAct[1] != 5) {
            Enemy_UpdateChaseGoal(t, 0);
        } else {
            Enemy_UpdateChaseGoal(t, 1);
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            Leechman_ChooseAction(t);
        } else if (t->targetDist < 100.0f) {
            Leechman_ChooseAction(t);
        } else if (Leechman_IsFacingDoor((DrawObjFull *)t) != 0) {
            Leechman_StartAction(t, 1, 13);
        } else if (!(t->motionTracks[0].frame <= t->motionTracks[0].unk8)) {
            t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
            Enemy_UpdateChaseGoal(t, 1);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
}

/* Action 1, step 8. Runs along route nodes toward the nearest floor item until within 100 or its minute runs out.
   File 1 only. */
void Leechman_ChaseItem(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;
    f32 dx;
    f32 dz;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 3, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->pickup = ItemObj_FindNearestPickup(t->pos, &l->itemPos.x);
        if (t->pickup == 0) {
            Leechman_ChooseIdleStep(t);
            return;
        }
        l->itemPos = gRoomItems[t->pickup].posVec;
        if (l->timedItem != t->pickup) {
            t->timer2 = 3600 / gFrameStep;
            l->timedItem = t->pickup;
        }
        t->node = 0xFF;
        t->nextNode = Nav_NextPoint(t->goalPos, &l->itemPos.x, t->pos);
        if (t->nextNode != 0xFF) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        }
        break;
    case 1:
        if (--t->timer2 < 0) {
            remove_type3200_and_route_operation_four_candidate(t->pickup);
            Leechman_ChooseIdleStep(t);
            return;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        dx = l->itemPos.x - t->pos[0];
        dz = l->itemPos.z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) < 100.0f) {
            Leechman_StartAction(t, 1, 9);
            return;
        }
        if (Leechman_IsFacingDoor((DrawObjFull *)t) != 0) {
            Leechman_StartAction(t, 1, 13);
            return;
        }
        if (t->nextNode != 0xFF && t->node != t->nextNode) {
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 50.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(t->goalPos, &l->itemPos.x, t->pos);
                if (t->nextNode != 0xFF) {
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
                }
            }
        } else {
            t->goalPosVec = l->itemPos;
        }
        t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
        break;
    }
}

/* Action 1, step 9. Turns toward the nearest floor item in motion 35, then holds motion 36 for 40 seconds.
   File 1 only. */
void Leechman_ReachItem(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 35, 0.0f);
        t->pickup = ItemObj_FindNearestPickup(t->pos, &l->itemPos.x);
        l->itemPos = gRoomItems[t->pickup].posVec;
        if (is_session_offline() == 1) {
            t->weight = 100;
        }
        break;
    case 1:
        t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, &l->itemPos.x) - t->rot[1], t->turnSpeed);
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        t->rot[1] = func_00346C50(t->pos, &l->itemPos.x);
        Leechman_PlayMotion(t, 36, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->timer1 = 2400 / gFrameStep;
        break;
    case 3:
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 1, 10);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Action 1, step 11. Walks along route nodes to the nearest room point and enters step 12 within 10 units.
   File 1 only. */
void Leechman_WalkToPoint(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;
    f32 dx;
    f32 dz;
    f32 dist;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Leechman_PlayMotion(t, 2, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        Leechman_FindNearestRoomPoint((DrawObjFull *)t, &l->pointPos.x);
        t->node = 0xFF;
        t->nextNode = Nav_NextPoint(t->goalPos, &l->pointPos.x, t->pos);
        if (t->nextNode != 0xFF) {
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
        }
        l->chaseTime = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        dx = l->pointPos.x - t->pos[0];
        dz = l->pointPos.z - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if (dist < 10.0f) {
            t->moveFlags |= 1;
            Leechman_StartAction(t, 1, 12);
            return;
        }
        if (t->nextNode != 0xFF && t->node != t->nextNode) {
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 50.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(t->goalPos, &l->pointPos.x, t->pos);
                if (t->nextNode != 0xFF) {
                    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x38);
                }
            }
        } else {
            t->goalPosVec = l->pointPos;
            if (dist < 40.0f) {
                t->moveFlags |= 1;
            }
        }
        t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
        break;
    }
}

/* Action 2, step 0. Swings with motion 12 or 13 by targetAngle, turning through frame 28, and sets timer0 when done.
   File 1 only. */
void Leechman_SwipeTarget(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->contactFlags &= ~1;
        if (t->targetAngle < 0) {
            Leechman_PlayMotion(t, 12, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x4A, 1);
        } else {
            Leechman_PlayMotion(t, 13, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x4B, 1);
        }
        break;
    case 1:
        if (t->motionTracks[0].frame <= 28.0f) {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed);
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1;
            Leechman_ChooseAction(t);
            t->timer0 = 150 / gFrameStep;
        }
        if (Enemy_HasTouchedCharacter(t) != 0) {
            if (t->motion == 12) {
                t->unkC37 |= 8;
            } else {
                t->unkC37 |= 0x10;
            }
        } else if (t->motionTracks[0].frame == 44.0f) {
            if (t->motion == 12) {
                t->unkC37 |= 2;
            } else {
                t->unkC37 |= 4;
            }
        }
        break;
    }
}

/* Action 5, step 1. Waits hidden above EnemySet.place, then enters with motion 5 and idles.
   File 1 only. */
void Leechman_EnterAtPlace(Thing *t) {
    LeechmanGrab *l = (LeechmanGrab *)t;
    ReenterDelays delays;

    t->moveFlags |= 0xC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->unkC82 = 1;
        t->moveFlags |= 3;
        t->timer1 = 60 / gFrameStep;
        if (D_006FC010[t->room] > 0) {
            Leechman_GetSpawnPoint(
                t->pos, (u8)t->room, gEnemySets[t->set].place);
            t->pos[1] += 221.0f;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x35);
        } else {
            t->act[2] = 0xFF;
        }
        l->wait = 3600 / gFrameStep;
        if (l->unkD33 == 0) {
            Leechman_SpawnLeechEffects(t);
        }
        break;
    case 1:
        t->unkC82 = 1;
        t->moveFlags |= 3;
        if (--t->timer1 < 0) {
            delays = D_0023A8A0;
            t->act[2]++;
            t->timer1 = delays.frames[Room_StartPairCurveOnce(
                (s8)t->room, gEnemySets[t->set].place)];
        }
        break;
    case 2:
        t->unkC82 = 1;
        t->moveFlags |= 3;
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->visible = 1;
            Leechman_PlayMotion(t, 5, 0.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            Leechman_ChooseIdleStep(t);
        }
        break;
    }
}
