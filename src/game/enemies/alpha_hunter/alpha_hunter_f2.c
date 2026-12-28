/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): File 2's own steps of its move, turn, hurt, down and hidden actions and
   its reset step. t->act[0] is its action, t->act[1] the step and t->act[2] where in the step it is. Actions: 1 move,
   2 turn, 3 hurt, 4 down, 5 hidden, 7 entrance, 10 reset. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "savedtarget.h"
#include "actor_f2.h"
#include "item.h"
#include "talkcond.h"

extern EnemySet gEnemySets[];
extern u8 gEnemySetTimer[];
extern f32 gEnemySpeeds[][3];

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void activate_actor_animation_track_banks(ActorD *a);
s16 AlphaHunter_GetTurnToTarget(ActorD *a, void *target);
s32 Enemy_TurnYawLimited(ActorD *a, s16 err, s32 step);
void AlphaHunter_ChangeMotionF2();
void AlphaHunter_ChangeMotionNoBlendF2();
void AlphaHunter_ChangeAction(ActorD *a, s32 act, s32 step);
void AlphaHunter_ChooseNextAction(ActorD *a);
void AlphaHunter_EaseAimBack(ActorD *a);
void func_005F1A50(ActorD *a, s32 x, s32 y);
void Enemy_UpdateRouteGoal(ActorD *a, s32 mode, s8 slot);
void Enemy_TurnTowardPoint(ActorD *a, f32 *pos, s16 step);
void AlphaHunter_StartIdleOrRoam(ActorD *a);
void AlphaHunter_StartChase(ActorD *a);
s32 Thing_PickTarget(ActorD *a, s32 range);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
void AlphaHunter_AimBodyAtTarget();
s32 func_005F1230(ActorD *a);
void func_003404F0(f32 *out, f32 *a, f32 *b);
extern u8 D_0071A06E[];
extern u8 gEnemySetsStartDelay[];
extern void (*jtbl_0071CEE0[])(ActorD *a);
extern void (*jtbl_0071CF00[])(ActorD *a);
extern void (*jtbl_0071CF70[])(ActorD *a);
extern void (*jtbl_249B48[2])(ActorD *a);
s32 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 action);
extern u8 gFrameStep;
void AlphaHunter_SendHiddenState(ActorD *a, s32 flag);

void Enemy_StartMotionLayers(ActorD *a, s16 motion, f32 start, f32 blend);

void AlphaHunter_AppearAfterDelay();
void AlphaHunter_HideF2(ActorD *a);
void AlphaHunter_RiseAndDropIn();
void AlphaHunter_WaitForEventFlag();
void AlphaHunter_WaitForSetThenIdle(ActorD *a);
void func_005EE6E0();

/* Hidden. */
void (*gAlphaHunterHiddenStepsF2[7])(ActorD *a) = {
    (void (*)(ActorD *a))AlphaHunter_HideF2, (void (*)(ActorD *a))AlphaHunter_HideF2,
    (void (*)(ActorD *a))AlphaHunter_AppearAfterDelay, (void (*)(ActorD *a))AlphaHunter_WaitForEventFlag,
    (void (*)(ActorD *a))AlphaHunter_RiseAndDropIn, (void (*)(ActorD *a))func_005EE6E0,
    (void (*)(ActorD *a))AlphaHunter_WaitForSetThenIdle,
};

/* Roaming step handler: step 0 starts motion 1 and picks a route goal. Step 1 keeps the goal fresh and turns toward the
   route point, picks the next idle or roam action when its timer runs out, and arms a reaction delay once it
   has a target. Step 2 waits out that delay and then starts the chase or goes back to step 1.
   File 2 only. */
void AlphaHunter_Roam(ActorD *a) {
    s16 left;
    s16 wait;

    a->unkBBC.byte[1] = 0;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        AlphaHunter_ChangeMotionF2(a, 1);
        activate_actor_animation_track_banks(a);
        Enemy_UpdateRouteGoal(a, 0, a->unkBB5);
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            AlphaHunter_StartIdleOrRoam(a);
        } else {
            Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
            Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
            if (Thing_PickTarget(a, 0xFA) != 0) {
                a->act[2]++;
                a->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(a->unkCA2);
            }
        }
        tick_actor_animation_tracks_candidate(a, gEnemySpeeds[a->unkBB8.byte[1]][0]);
        break;
    case 2:
        wait = a->timer0 - 1;
        a->timer0 = wait;
        if (wait <= 0) {
            if (Thing_PickTarget(a, 0xFA) != 0) {
                AlphaHunter_StartChase(a);
            } else {
                a->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate(a, gEnemySpeeds[a->unkBB8.byte[1]][0]);
        break;
    }
}

/* File 2's copy of AlphaHunter_StandAndAim: stands and aims at its target, and picks its next action when its timer
   runs out.
   File 2 only. */
void AlphaHunter_StandAndAimF2(ActorD *a) {
    s16 left;
    s16 wait;

    a->unkBBC.byte[1] = 0;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        AlphaHunter_ChangeMotionF2(a, 0);
        activate_actor_animation_track_banks(a);
        AlphaHunter_AimBodyAtTarget(a, 0);
        break;
    case 1:
        if (a->timer0 != 0) {
            wait = a->timer0 - 1;
            a->timer0 = wait;
            if (wait <= 0) {
                a->timer0 = 0;
            }
        } else if (func_005F1230(a) != 0) {
            AlphaHunter_AimBodyAtTarget(a, 0);
            return;
        }
        tick_actor_animation_tracks_candidate(a, 1.0f);
        AlphaHunter_AimBodyAtTarget(a, 1);
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            AlphaHunter_ChooseNextAction(a);
        }
        break;
    }
}

/* Glides the actor to a stored point over 20 steps with a motion, then restores the action bytes saved in the actor.
   File 2 only. */
void AlphaHunter_GlideToSentPose(ActorD *a) {
    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkCD4 = 20;
        a->unkCC8[0] /= a->unkCD4;
        a->unkCC8[1] /= a->unkCD4;
        a->unkCC8[2] /= a->unkCD4;
        a->unkCD8 /= a->unkCD4;
        if (a->unkCE2 != 0) {
            AlphaHunter_ChangeMotionF2(a, 3);
            activate_actor_animation_track_banks(a);
        } else {
            AlphaHunter_ChangeMotionF2(a, 1);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        func_003404F0(a->pos, a->unkCC8, a->pos);
        a->rot[1] += a->unkCD8;
        if (--a->unkCD4 <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)((SavedTargetThing *)a)->savedPos;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA;
            a->act[1] = a->unkCDB;
            a->act[2] = a->unkCDC;
            a->act[3] = a->unkCDD;
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}

/* Action 2 (turn), File 2: sets the unknown state byte to 1 (unknowns.tsv) and runs the current step.
   File 2 only. */
void AlphaHunter_RunTurnActionF2(ActorD *a) {
    a->unkC4A = 1;
    jtbl_0071CEE0[a->act[1]](a);
}

/* Turn-and-play action: step 0 picks the heading to the target and starts motion 0x12, step 1 turns toward it between
   frames 6 and 15, step 2 waits for the animation and starts action 1 step 2.
   File 2 only. */
void AlphaHunter_TurnAroundStep0F2(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s16 bearing = AlphaHunter_GetTurnToTarget(a, a->target);

            a->timer2 = bearing + a->rot[1];
        } else {
            a->timer2 = a->unkBF4 + a->rot[1];
        }
        AlphaHunter_ChangeMotionF2(a, 0x12);
        a->contactFlags &= 0xFE;
        break;
    case 1:
        if (a->unk1E4 >= 6.0f) {
            if (a->unk1E4 <= 15.0f) {
                if (Enemy_TurnYawLimited(a, a->timer2 - a->rot[1], 0xC00) != 0) {
                    a->act[2]++;
                }
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            AlphaHunter_ChangeAction(a, 1, 2);
        }
        break;
    }
}

/* Step handler that turns during motion 0x13: step 0 picks the heading (measured to the target when a mode byte of it
   is 2, otherwise from the stored bearing) and starts the motion, step 1 turns the actor between frames 8 and 22, and
   step 2 waits for the motion to end and goes to action 1, step 2.
   File 2 only. */
void AlphaHunter_TurnAroundStep1(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s32 diff = AlphaHunter_GetTurnToTarget(a, a->target);

            a->timer2 = diff + a->rot[1];
        } else {
            a->timer2 = a->unkBF4 + a->rot[1];
        }
        AlphaHunter_ChangeMotionF2(a, 0x13);
        a->contactFlags &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 8.0f)) {
            if (dist <= 22.0f &&
                Enemy_TurnYawLimited(a, a->timer2 - a->rot[1], 0xC00) != 0) {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            AlphaHunter_ChangeAction(a, 1, 2);
        }
        return;
    }
}

/* The same turning handler with motion 0x14, turning between frames 154 and 172.
   File 2 only. */
void AlphaHunter_TurnAroundStep2F2(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s32 diff = AlphaHunter_GetTurnToTarget(a, a->target);

            a->timer2 = diff + a->rot[1];
        } else {
            a->timer2 = a->unkBF4 + a->rot[1];
        }
        AlphaHunter_ChangeMotionF2(a, 0x14);
        a->contactFlags &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 154.0f)) {
            if (dist <= 172.0f &&
                Enemy_TurnYawLimited(a, a->timer2 - a->rot[1], 0xC00) != 0) {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            AlphaHunter_ChangeAction(a, 1, 2);
        }
        return;
    }
}

/* The same turning handler with motion 0x15, turning between frames 28 and 68; at the end it starts motion 0, turns the
   actor by another 0x5000 and picks its next action.
   File 2 only. */
void AlphaHunter_TurnAroundStep3(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s32 diff = AlphaHunter_GetTurnToTarget(a, a->target);

            a->timer2 = diff + a->rot[1];
        } else {
            a->timer2 = a->unkBF4 + a->rot[1];
        }
        AlphaHunter_ChangeMotionF2(a, 0x15);
        a->contactFlags &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 28.0f)) {
            if (dist <= 68.0f &&
                Enemy_TurnYawLimited(a, a->timer2 - a->rot[1], 0xC00) != 0) {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            AlphaHunter_ChangeMotionNoBlendF2(a, 0);
            a->rot[1] += 0x5000;
            AlphaHunter_ChooseNextAction(a);
        }
        return;
    }
}

/* The same turning handler with motion 0x1F, turning between frames 20 and 36.
   File 2 only. */
void AlphaHunter_TurnAroundStep5(ActorD *a) {
    f32 dist;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkC42 == 2) {
            s32 diff = AlphaHunter_GetTurnToTarget(a, a->target);

            a->timer2 = diff + a->rot[1];
        } else {
            a->timer2 = a->unkBF4 + a->rot[1];
        }
        AlphaHunter_ChangeMotionF2(a, 0x1F);
        a->contactFlags &= 0xFE;
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 20.0f)) {
            if (dist <= 36.0f &&
                Enemy_TurnYawLimited(a, a->timer2 - a->rot[1], 0xC00) != 0) {
                a->act[2]++;
            }
        }
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            AlphaHunter_ChangeAction(a, 1, 2);
        }
        return;
    }
}

/* Marks its enemy set as hit, clears the state byte and runs the current step.
   File 2 only. */
void AlphaHunter_RunHurtActionF2(ActorD *a) {
    gEnemySets[a->unkBB0].dead |= 0x10;
    a->unkC4A = 0;
    jtbl_0071CF00[a->act[1]](a);
}

/* Plays motion 9 when a flag is set, else one of motions 6 to 8 at random; when it ends, picks the next action, or
   idles or roams when it has no target.
   File 2 only. */
void AlphaHunter_FlinchF2(ActorD *a) {
    s32 motion;

    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        if (a->unkB37 != 0) {
            motion = 9;
        } else {
            motion = random_number(1) % 3 + 6;
        }
        AlphaHunter_ChangeMotionF2(a, motion);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (Thing_PickTarget(a, 0xFA) != 0) {
                AlphaHunter_ChooseNextAction(a);
            } else {
                AlphaHunter_StartIdleOrRoam(a);
            }
        }
        break;
    }
}

/* Step handler: step 0 starts motion 0x1D; step 1 does a per-frame check after frame 100 while its aiming is on and
   starts motion 0x22 when the animation ends; step 2 plays it out and goes to action 4, step 4 when its set is set to
   keep it dead and step 2 otherwise.
   File 2 only. */
void AlphaHunter_KnockedDownF2(ActorD *a) {
    a->unkCB0 |= 0x201;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        AlphaHunter_ChangeMotionF2(a, 0x1D);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2]++;
            AlphaHunter_ChangeMotionF2(a, 0x22);
            break;
        }
        if (a->floorKind == 1 && !(a->unk1E4 <= 100.0f)) {
            func_005F1A50(a, 1, 0);
        }
        break;
    case 2:
        a->moveFlags = 4;
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            if (gEnemySets[a->unkBB0].unk43[1] == 1) {
                AlphaHunter_ChangeAction(a, 4, 4);
                break;
            }
            AlphaHunter_ChangeAction(a, 4, 2);
        }
        break;
    }
}

/* Step handler: step 0 sets its posture to 2, switches off its set's timer in gEnemySetTimer and starts motion 0xF,
   then 0x10 over it; step 1 returns to action 1 when the animation ends. While its aiming is on it also runs
   AlphaHunter_EaseAimBack after frame 56.
   File 2 only. */
void AlphaHunter_GetUpPosture2F2(ActorD *a) {
    a->unkCB0 |= 1;
    a->moveFlags = 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 2;
        gEnemySetTimer[a->unkBB0] = 0xFF;
        a->unkC4C = 0;
        if (a->timer0 == 0) {
            AlphaHunter_ChangeMotionF2(a, 0xF);
        } else {
            AlphaHunter_ChangeMotionNoBlendF2(a, 0xF);
        }
        AlphaHunter_ChangeMotionF2(a, 0x10);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkBB8.byte[3] = 0;
            AlphaHunter_ChangeAction(a, 1, 0);
            break;
        }
        if (a->floorKind == 1 && !(a->unk1E4 <= 56.0f)) {
            AlphaHunter_EaseAimBack(a);
        }
        break;
    }
}

/* Lying step with posture 1: step 0 plays motion 0xE; step 1 holds it until the enemy set's timer reads 0xFF, then
   refills its health from the set's maximum and goes to action 4, step 3; step 3 plays motion 0xE again.
   File 2 only. */
void AlphaHunter_LieDownPosture1F2(ActorD *a) {
    a->unkCB0 |= 1;
    a->moveFlags = 4;
    if (a->hp <= 0) {
        a->noHitTimer = 0xFF;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 1;
        if (a->timer0 == 0) {
            AlphaHunter_ChangeMotionF2(a, 0xE);
        } else {
            AlphaHunter_ChangeMotionNoBlendF2(a, 0xE);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 0.0f);
        if (gEnemySetTimer[a->unkBB0] == 0xFF) {
            gEnemySets[a->unkBB0].dead = 0;
            a->hp = gEnemySets[a->unkBB0].maxHp;
            gEnemySets[a->unkBB0].hp = gEnemySets[a->unkBB0].maxHp;
            AlphaHunter_ChangeAction(a, 4, 3);
        }
        break;
    case 3:
        a->act[2] = 1;
        AlphaHunter_ChangeMotionF2(a, 0xE);
        a->unkBB8.byte[3] = 1;
        func_005F1A50(a, 1, 1);
        a->floorKind = 1;
        break;
    }
}

/* The same step handler with posture 1 and motions 0xE and 0x11.
   File 2 only. */
void AlphaHunter_GetUpPosture1F2(ActorD *a) {
    a->unkCB0 |= 1;
    a->moveFlags = 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 1;
        gEnemySetTimer[a->unkBB0] = 0xFF;
        a->unkC4C = 0;
        if (a->timer0 == 0) {
            AlphaHunter_ChangeMotionF2(a, 0xE);
        } else {
            AlphaHunter_ChangeMotionNoBlendF2(a, 0xE);
        }
        AlphaHunter_ChangeMotionF2(a, 0x11);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkBB8.byte[3] = 0;
            AlphaHunter_ChangeAction(a, 1, 0);
            break;
        }
        if (a->floorKind == 1 && !(a->unk1E4 <= 56.0f)) {
            AlphaHunter_EaseAimBack(a);
        }
        break;
    }
}

/* Clears the state byte and runs the current step.
   File 2 only. */
void AlphaHunter_RunHiddenActionF2(ActorD *a) {
    a->unkC4A = 0;
    jtbl_0071CF70[a->act[1]](a);
}

/* Hides the actor and sets its flags.
   File 2 only. */
void AlphaHunter_HideF2(ActorD *a) {
    a->visible = 0;
    a->moveFlags = 0x1F;
    a->noHitTimer = 0xFF;
    a->unkBBC.byte[1] = 1;
    a->unkCB0 |= 0x201;
    a->unkCB0 |= 8;
}

/* Waiting action with four steps: starts motion 0x20, waits for the flag of its enemy set, counts down the set's delay
   in seconds, then plays out the animation and chooses an idle or roam state.
   File 2 only. */
void AlphaHunter_WaitForSetThenIdle(ActorD *a) {
    s16 steps;

    a->moveFlags = 5;
    a->unkBBC.byte[1] = 1;
    a->noHitTimer = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        a->unkC9E = 1;
        AlphaHunter_ChangeMotionF2(a, 0x20);
        break;
    case 1:
        a->unkC9E = 1;
        if (gEnemySets[a->unkBB0].released != 0) {
            a->act[2]++;
            steps = gEnemySets[a->unkBB0].startDelay;
            a->timer1 = steps * 60 / gFrameStep;
            AlphaHunter_SendHiddenState(a, 1);
        }
        tick_actor_animation_tracks_candidate(a, 0.0f);
        break;
    case 2:
        a->unkC9E = 1;
        if (--a->timer1 <= 0) {
            a->act[2]++;
        }
        tick_actor_animation_tracks_candidate(a, 0.0f);
        break;
    case 3:
        a->unkCB0 &= ~8;
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkBBC.byte[1] = 0;
            AlphaHunter_StartIdleOrRoam(a);
        }
        break;
    }
}

/* Action 10 (reset): clears the actor's state byte (what it records is unknown, see unknowns.tsv) and runs the current
   step.
   File 2 only. */
void AlphaHunter_RunResetActionF2(ActorD *a) {
    a->unkC4A = 0;
    jtbl_249B48[a->act[1]](a);
}

/* One-shot entry state: hides the actor, copies three bytes of its enemy set into its own fields, restarts its motion,
   looks up its route node and switches to action 7 step 3.
   File 2 only. */
void AlphaHunter_ResetStep(ActorD *a) {
    s32 off;

    a->moveFlags = 5;
    a->unkBBC.byte[1] = 1;
    a->noHitTimer = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 0;
        a->visible = 0;
        gEnemySets[a->unkBB0].unk23[1] = gEnemySets[a->unkBB0].unk43[0];
        /* match: the members of gEnemySets (unk3B[3], unk41) give one different instruction here. */
        off = a->unkBB0 * 0x60;
        *(s16 *)&D_0071A06E[off] = gEnemySetsStartDelay[off] % 8;
        AlphaHunter_ChangeMotionNoBlendF2(a, 0);
        activate_actor_animation_track_banks(a);
        a->unkC48 = 0;
        Nav_GetNodePos((u8 *)a->unkC60, flGetHierarchySI(a->pos, -1));
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x1E);
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->act[0] = 7;
        a->act[1] = 3;
        a->act[2] = 0;
        a->act[3] = 0;
        break;
    }
}

/* Starts motion `motion` with a 10 frame blend (none when going from action 5 step 5 to motion 4) unless it is already
   the actor's motion, in which case it only advances the animation tracks.
   File 2 only. */
void AlphaHunter_SetMotion(ActorD *a, s32 motion, f32 start) {
    f32 blend = 10.0f;

    if (a->motion != motion) {
        if (a->act[0] == 5 && a->act[1] == 5 && motion == 4) {
            blend = 0.0f;
        }
        Enemy_StartMotionLayers(a, motion, start, blend);
        return;
    }
    tick_actor_animation_tracks_candidate(a, 1.0f);
}

#include "thing.h"

typedef struct {
    Vec4f *pose0;
    Vec4f *pose;
} HunterPoseSource;

typedef struct {
    u8 pad0[0x90];
} HunterWorkBytes;

void AlphaHunter_InitF2(Thing *t);
void AlphaHunter_SetStepTimers(Thing *t);
extern void *D_0023AB1C[];
extern void *D_0023AB20[];
extern HunterPoseSource *D_006F4CD8[];
extern HunterWorkBytes *D_0023BEC0;
extern u8 D_0071A052[];
extern u8 D_249B38[8];
extern u8 D_249B40[8];
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void *memset(void *p, s32 c, u32 n);

/* Sets the alpha hunter up in File 2: as File 1's AlphaHunter_Init, but it starts off the floor and settles on it only
   when it starts idling, sets two more bytes of its work block (3 at 0x71, 0xC at 0x83), and a hidden hunter skips
   its root motion.
   File 2 only. */
void AlphaHunter_InitF2(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 1;
    t->toldOthers = 0;
    t->enemyFlags |= 0x201;
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->shadowDef = D_0023AB1C[0];
    t->hitShape = D_0023AB20[0];
    t->unkC70 = *D_006F4CD8[0]->pose0;
    *(ThingVec4 *)t->sphere = t->unkC70;
    *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->lookBone = 0x18;
    t->unk551 = 0xD;
    AlphaHunter_ClearAim(t);
    D_0023BEC0->pad0[0x10] = 0;
    D_0023BEC0->pad0[0x24] = 0;
    D_0023BEC0->pad0[0x71] = 3;
    D_0023BEC0->pad0[0x83] = 0xC;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (gOptions.room != D_0071A052[t->set * 0x60]) {
        t->act[0] = 5;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        t->partShown[1] = 0;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        return;
    }
    if (gEnemySetsDead[t->set * 0x60] & 3) {
        AlphaHunter_ChangeMotionF2(t, D_249B38[t->unkB9E]);
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 3;
        t->act[3] = 0;
        t->hp = 0;
        t->partShown[1] = 0;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        return;
    }
    if (t->unkC2B != 0) {
        AlphaHunter_ChangeMotionF2(t, D_249B40[t->unkC2B & 0xFF]);
        t->act[0] = 5;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        if (t->unkC2B != 2) {
            t->partShown[1] = 0;
            t->unk_CA0 = -1;
            t->unk_CA1 = 0xFF;
        }
        t->unkC82 = 1;
        return;
    }
    AlphaHunter_ChangeMotionF2(t, 0);
    t->posture = 0;
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    t->partShown[1] = 0;
    t->unk_CA0 = -1;
    t->unk_CA1 = 0xFF;
    t->noFloor = 0;
    AlphaHunter_SetStepTimers(t);
    t->tellOthers = 1;
}

/* Lying step with posture 2: step 0 plays motion 0xF; step 1 holds it until the enemy set's timer reads 0xFF, then
   refills its health from the set's maximum and goes to action 4, step 1; step 3 plays motion 0xF again.
   File 2 only. */
void AlphaHunter_LieDownPosture2F2(ActorD *a) {
    a->unkCB0 |= 1;
    a->moveFlags = 4;
    if (a->hp <= 0) {
        a->noHitTimer = 0xFF;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 2;
        if (a->timer0 == 0) {
            AlphaHunter_ChangeMotionF2((Thing *)a, 0xF);
        } else {
            AlphaHunter_ChangeMotionNoBlendF2(a, 0xF);
        }
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 0.0f);
        if (gEnemySetTimer[a->unkBB0] == 0xFF) {
            gEnemySets[a->unkBB0].dead = 0;
            a->hp = gEnemySets[a->unkBB0].maxHp;
            gEnemySets[a->unkBB0].hp = gEnemySets[a->unkBB0].maxHp;
            AlphaHunter_ChangeAction(a, 4, 1);
        }
        break;
    case 3:
        a->act[2] = 1;
        AlphaHunter_ChangeMotionF2((Thing *)a, 0xF);
        a->unkBB8.byte[3] = 2;
        func_005F1A50(a, 0, 1);
        a->floorKind = 1;
        break;
    }
}

void func_005EBF50();
void AlphaHunter_StaggerFromHit();
void func_005EC680();
void AlphaHunter_HopFromHit();
void AlphaHunter_FallAfterHit();
void func_005ECEB0();
void func_005ED090();
void AlphaHunter_RecoilThenRecoverOrDie();
void AlphaHunter_ResumeChaseF2();
void (*jtbl_0071CEE0[6])() = {
    (void (*)())AlphaHunter_TurnAroundStep0F2,
    (void (*)())AlphaHunter_TurnAroundStep1,
    (void (*)())AlphaHunter_TurnAroundStep2F2,
    (void (*)())AlphaHunter_TurnAroundStep3,
    (void (*)())func_005EBF50,
    (void (*)())AlphaHunter_TurnAroundStep5,
};

void (*jtbl_0071CF00[10])() = {
    (void (*)())AlphaHunter_FlinchF2,
    (void (*)())AlphaHunter_StaggerFromHit,
    (void (*)())func_005EC680,
    (void (*)())AlphaHunter_HopFromHit,
    (void (*)())AlphaHunter_FallAfterHit,
    (void (*)())AlphaHunter_KnockedDownF2,
    (void (*)())func_005ECEB0,
    (void (*)())func_005ED090,
    (void (*)())AlphaHunter_RecoilThenRecoverOrDie,
    (void (*)())AlphaHunter_ResumeChaseF2,
};
