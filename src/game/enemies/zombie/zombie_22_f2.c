/* FILE 2 ONLY | game > enemies > zombie > zombie_22_f2.c */
/* Zombie (type 1). */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "vu0.h"
#include "object.h"

/* The halfword at 0x3E of an enemy set (the 0x60 byte rows of gEnemySets). */
typedef struct {
    s16 val; /* 0x00 */
    u8 pad2[0x5E];
} HalfRow;

extern HalfRow D_0071A06E[];
extern s16 D_00726CF0[];
extern u8 gFrameStep;
void Enemy_UpdateRouteGoal();
void Enemy_TurnTowardPoint(ActorF2 *a, f32 *pos, s16 step);
void Zombie_SetMotionBlend();
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
void Zombie_StartWander(ActorF2 *a);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(ActorF2 *a, u8 first);
void Enemy_SaveStateAndEndAction(ActorF2 *a);
void Enemy_EndAction(ActorF2 *a);
s32 func_0057E600(ActorF2 *a);
void Enemy_EnterState(ActorF2 *a, s32 state,
                                                                                                  s32 x);
void request_spatial_actor_sound_bank12(ActorF2 *a, s32 sound, s32 x);

extern EnemySet gEnemySets[];
void Zombie_SetMotion();
void Enemy_ClearAndSendEvent(ActorF2 *a, s32 x);
void reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(ActorF2 *a);

/* Step of a walk: steers the actor toward its route goal (0xC60) and starts the motion stored at 0xD7A when the current
   one ends.
   File 2 only. */
void Zombie_PatrolSetOff(ActorF2 *a) {
    Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        a->act[2]++;
        Zombie_SetMotionBlend(a, a->unkD7A, 0);
        activate_actor_animation_track_banks(a);
    }
}

/* Step of a walk: steers toward the route goal (0xC60) and counts the timer at 0xE down. The end of the timer saves the
   state and starts the next action; flag 0x800 at 0xCB0 moves to the next step.
   File 2 only. */
void Zombie_PatrolLoop(ActorF2 *a) {
    s16 left;

    Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
    tick_actor_animation_tracks_candidate(a, 1.0f);
    left = a->timer1 - 1;
    a->timer1 = left;
    if (left <= 0) {
        Enemy_SaveStateAndEndAction(a);
        return;
    }
    if (a->enemyFlags & 0x800) {
        a->act[2]++;
    }
}

/* The same walk step for a motion that closes the walk: when it ends, flag 0x800 at 0xCB0 starts the alternate control
   route, otherwise it goes back to step 2.
   File 2 only. */
void Zombie_PatrolFinish(ActorF2 *a) {
    Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        if (a->enemyFlags & 0x800) {
            Zombie_StartWander(a);
            return;
        }
        a->act[2] = 2;
    }
}

/* Plays the action out and picks the next one when the motion ends. Before that, a hit answer of 1 (byte 0xB36) that
   func_0057E600 accepts enters state 2 step 2 with sound 0xE.
   File 2 only. */
void Zombie_ReachGrabTry(ActorF2 *a) {
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        Enemy_EndAction(a);
        return;
    }
    if (a->unkB36 == 1 && func_0057E600(a) != 0) {
        Enemy_EnterState(a, 2, 2);
        a->enemyFlags |= 0x2000;
        request_spatial_actor_sound_bank12(a, 0xE, 0);
    }
}

/* Starts motion 3 with a timer of 120 ticks (over gFrameStep) and picks the scene program for the door at 0xAD0.
   File 2 only. */
void Zombie_OpenDoorWalkStart(ActorF2 *a) {
    a->moveFlags = 0xF;
    a->noHitTimer = 0xFF;
    a->enemyFlags |= 0x201;
    a->act[2]++;
    a->unkD92 = 1;
    a->timer1 = 0x78 / gFrameStep;
    Zombie_SetMotionBlend(a, 3, 0);
    activate_actor_animation_track_banks(a);
    choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate(a, a->doorId);
}

/* Starts motion 3 with a timer from D_00726CF0, chosen by the halfword at 0x3E of its set.
   File 2 only. */
void Zombie_DoorWalkStart(ActorF2 *a) {
    a->act[2]++;
    a->castsShadow = 1;
    a->unkD92 = 1;
    a->timer1 = D_00726CF0[D_0071A06E[a->unkBB0].val];
    Zombie_SetMotionBlend(a, 3, 0);
    activate_actor_animation_track_banks(a);
}

/* Action handler of a hidden enemy: step 0 copies its set's byte 0x43 to 0x24 and byte 0x41 (modulo 8) to the halfword
   at 0x3E and starts a 10 frame wait, step 1 counts it down and then switches to action 7 step 4.
   File 2 only. */
void Zombie_ReturnToRoomStart(ActorF2 *a) {
    s16 left;

    a->moveFlags = 5;
    a->noFloor = 1;
    a->noHitTimer = 0xFF;
    a->enemyFlags |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        ((ActorAltF2 *)a)->unkBBB = 0;
        a->visible = 0;
        gEnemySets[a->unkBB0].unk23[1] = gEnemySets[a->unkBB0].unk43[0];
        D_0071A06E[a->unkBB0].val = gEnemySets[a->unkBB0].startDelay % 8;
        a->timer1 = 10;
        Zombie_SetMotion(a, 0, 0);
        activate_actor_animation_track_banks(a);
        Enemy_ClearAndSendEvent(a, 1);
        reset_actor_four_target_selection_bytes_to_ff_candidate_00688060(a);
        break;
    case 1:
        a->visible = 0;
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            a->act[0] = 7;
            a->act[1] = 4;
            a->act[2] = 0;
            a->act[3] = 0;
        }
        break;
    }
}

/* 1 when the actor is in action 3 and the count at 0x140 is above the action's step (0 or 1 only), otherwise 0.
   File 2 only. */
s32 Zombie_IsStrongerHit(ActorF2 *a) {
    u8 n;

    if (a->act[0] != 3) {
        return 0;
    }
    switch (a->act[1]) {
    case 0:
        n = 0;
        break;
    case 1:
        n = 1;
        break;
    default:
        return 0;
    }
    if (a->hitStrength > n) {
        return 1;
    }
    return 0;
}
