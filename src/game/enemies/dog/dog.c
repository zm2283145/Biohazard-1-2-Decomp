/* BOTH GAMES | game > enemies > dog > dog.c */
/* Cerberus, the zombie dog (enemy type 2): the steps of its actions and the functions that start them.
 *
 * act[0] is its action, act[1] the step and act[2] where in the step it is. Which function runs each step in this file
 * (File 2 numbers some steps differently and has its own versions of most of them):
 *
 *   action 1, moving     Dog_RunMoveAction
 *                          step 0 Dog_MoveStep0, 2 Dog_MoveStep2, 3 Dog_MoveStep3, 6 Dog_MoveStep6, 7 Dog_MoveStep7,
 *                          8 Dog_MoveStep8, 10 Dog_WatchTargetStep, 11 Dog_WatchTargetLoopStep, 13 and 14 empty
 *                          (step 4 Dog_ChaseStep is in dog_f1.c)
 *   action 2, attacking  Dog_Attack: step 1 Dog_LungeAndGrabStep
 *   action 3, hurt       step 1 Dog_ThrowBackStep, 2 Dog_RecoilStep, 3 Dog_FallDownStep
 *   action 4, down       step 2 Dog_GetUpStep, 3 Dog_DownStep3, 4 Dog_DownStep4, 5 Dog_FadeAwayStep
 *   action 5, hidden     waits until its enemy set may start (Dog_RunHiddenAction, in dog_action_dispatchers.c)
 *
 * The functions that start an action are Dog_PickIdleStep, Dog_StartMoveStep3, Dog_ChooseAfterHit and
 * Dog_StartStepTimers. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "effect.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "talkcond.h"
#include "zone.h"
#include "task.h"
#include "dog.h"
#include "enemy_update.h"

extern void (*D_006DA8C0[])(Thing *t); /* the steps of action 1 */
extern Vec3 gEnemySpeedsColumn1[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
s32 Thing_PickTarget(Thing *t, s32 a);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void activate_actor_animation_track_banks(Thing *t);
void Dog_StartAction(Thing *t, s32 act, s32 step);
void Dog_StartDown(Thing *t);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 p);
void Dog_StartStepTimers(Thing *t);
extern u8 gFrameStep;
extern EnemySet gEnemySets[];
extern u8 gEnemySetTimer[]; /* per enemy set: a timer (0xFF: off) */
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

#ifndef VERSION_F2
void Dog_ChaseStep();
void Dog_CircleTargetStep();
void Dog_EmptyMoveStep13(void);
void Dog_EmptyMoveStep14(void);
void Dog_GlideToSentPose();
void Dog_MoveStep0();
void Dog_MoveStep1();
void Dog_MoveStep2(Enemy *t);
void Dog_MoveStep3(Enemy *t);
void Dog_MoveStep6(Enemy *t);
void Dog_MoveStep7();
void Dog_MoveStep8(Enemy *t);
void Dog_TurnToTargetStep();
void Dog_WatchTargetLoopStep(Enemy *t);
void Dog_WatchTargetStep(Enemy *t);
#endif

#ifndef VERSION_F2
/* Movement. */
void (*D_006DA8C0[16])(Enemy *t) = {
    (void (*)(Enemy *t))Dog_MoveStep0, (void (*)(Enemy *t))Dog_MoveStep1, (void (*)(Enemy *t))Dog_MoveStep2,
    (void (*)(Enemy *t))Dog_MoveStep3, (void (*)(Enemy *t))Dog_ChaseStep, (void (*)(Enemy *t))Dog_RushTargetStep,
    (void (*)(Enemy *t))Dog_MoveStep6, (void (*)(Enemy *t))Dog_MoveStep7, (void (*)(Enemy *t))Dog_MoveStep8,
    (void (*)(Enemy *t))Dog_CircleTargetStep, (void (*)(Enemy *t))Dog_WatchTargetStep,
    (void (*)(Enemy *t))Dog_WatchTargetLoopStep, (void (*)(Enemy *t))Dog_TurnToTargetStep,
    (void (*)(Enemy *t))Dog_EmptyMoveStep13, (void (*)(Enemy *t))Dog_EmptyMoveStep14,
    (void (*)(Enemy *t))Dog_GlideToSentPose,
};
#endif

/* Action 1 of the dog, moving: looks at the players and the enemies, picks a target in steps 4 to 12, shows the dog on
   the first frame of a step and runs the step (File 2 numbers the steps differently).
   File 1 only. */
void Dog_RunMoveAction(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x11);
    if (t->act[1] >= 4 && t->act[1] < 13) {
        Thing_PickTarget(t, 250);
    }
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_006DA8C0[t->act[1]](t);
    if (t->act[1] >= 0 && t->act[1] < 4) {
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, &t->unkC37);
    }
}

/* Action 1, step 2: plays motion 0x12, then goes on to the step in the action's fourth number.
   File 1 only. */
void Dog_MoveStep2(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, 0x12, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Dog_StartAction(t, 1, t->act[3]);
        }
        break;
    }
}

/* Action 1, step 3: plays motion 4, then picks the next action.
   Both games. */
void Dog_MoveStep3(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, 4, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Dog_ChooseNextAction(t);
        }
        break;
    }
}

/* Action 1, step 6: plays motion 0xD, then goes on to the step in the action's fourth number.
   Both games. */
void Dog_MoveStep6(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, VER(0xD, 0xB), 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn1[t->speedRow].x) > 0) {
            Dog_StartAction(t, 1, t->act[3]);
        }
        break;
    }
}

/* Action 1, step 8: with a target, plays motion 0xB, then picks the next action.
   File 1 only. */
void Dog_MoveStep8(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            Dog_ChangeMotion(t, 0xB, 0.0f);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                Dog_ChooseNextAction(t);
            }
            break;
        }
    }
}

/* Action 1, step 10: watches its target with motion 2. Picks the next action when the motion has ended as often as its
   timer says, or when it ends with the target more than a quarter turn to the side.
   File 1 only. */
void Dog_WatchTargetStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, 2, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            s16 n = t->timer1 - 1;

            t->timer1 = n;
            if (n <= 0) {
                Dog_ChooseNextAction(t);
            } else if (t->targetAngle > 0x4000 || t->targetAngle < -0x4000) {
                Dog_ChooseNextAction(t);
            }
        }
        break;
    }
    Dog_UpdateHeadTrack(t, 1);
}

/* Action 1, step 11: the same as step 10 with motion 3, which loops.
   File 1 only. */
void Dog_WatchTargetLoopStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, 3, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            s16 n = t->timer1 - 1;

            t->timer1 = n;
            if (n <= 0) {
                Dog_ChooseNextAction(t);
            } else if (t->targetAngle > 0x4000 || t->targetAngle < -0x4000) {
                Dog_ChooseNextAction(t);
            }
        }
        break;
    }
    Dog_UpdateHeadTrack(t, 1);
}

/* Action 1, step 13: does nothing.
   File 1 only. */
void Dog_EmptyMoveStep13(void) {
}

/* Action 1, step 14: does nothing.
   File 1 only. */
void Dog_EmptyMoveStep14(void) {
}

/* Action 2, step 1: lunges at its target with motion 0x16 and, when it gets hold of a player or NPC, goes to step 2;
   otherwise it plays motion 0x17 and picks the next action.
   File 1 only. */
void Dog_LungeAndGrabStep(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            Dog_ChangeMotion(t, 0x16, 0.0f);
            t->contactFlags &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x12, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                t->act[2]++;
                t->contactFlags |= 1;
            } else if (t->grabAnswer == 1) {
                if (Thing_TakeCandidateTarget(t)) {
                    Dog_StartAction(t, 2, 2);
                }
            }
            break;
        case 2:
            t->act[2]++;
            Dog_ChangeMotion(t, 0x17, 0.0f);
            break;
        case 3:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                Dog_ChooseNextAction(t);
            }
            break;
        }
    }
}

/* Action 3, step 1: is thrown back by a hit with motion 0x1F, turned away from the attacker, then falls over (step 5)
   when it is tilted, else goes down.
   File 1 only. */
void Dog_ThrowBackStep(Thing *t) {
    Thing *attacker = t->attacker;

    if (attacker != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            Dog_ChangeMotion(t, 0x1F, 0.0f);
            t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)attacker->kind);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                if (t->rot[0] != 0) {
                    Dog_StartAction(t, 3, 5);
                } else {
                    Dog_StartDown(t);
                }
            }
            break;
        }
    }
}

/* Action 3, step 2: plays motion 0x20, then gets over the hit or goes down (File 2's copy is Dog_RecoilStepF2).
   File 1 only. */
void Dog_RecoilStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, 0x20, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Dog_ChooseAfterHit(t);
        }
        break;
    }
}

/* Action 3, step 3: plays motion 0x21, then falls over (step 5) when it is tilted, else goes down (File 2's copy is
   Dog_FallDownStepF2).
   File 1 only. */
void Dog_FallDownStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, 0x21, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->rot[0] != 0) {
                Dog_StartAction(t, 3, 5);
            } else {
                Dog_StartDown(t);
            }
        }
        break;
    }
}

/* Action 4, step 2: gets up with motion 0x28, with its full health back when it had none left, then goes to action 1:
   a turn when the target is well to the side, else step 10.
   File 1 only. */
void Dog_GetUpStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, 0x28, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->targetAngle > 0x1555 || t->targetAngle < -0x1555) {
                t->timer3 = 0;
                Dog_StartAction(t, 1, 0xC);
                t->act[3] = 0xA;
            } else {
                Dog_StartAction(t, 1, 0xA);
            }
        }
        break;
    }
}

/* Action 4, step 3: goes down with motion 0x29, then lies there (step 1) or is dead (step 5).
   File 1 only. */
void Dog_DownStep3(Thing *t) {
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, 0x29, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* Action 4, step 4: goes down with motion 0x2A, then lies there (step 1) or is dead (step 5).
   File 1 only. */
void Dog_DownStep4(Thing *t) {
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Dog_ChangeMotion(t, 0x2A, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* Action 4, step 5: the dead dog fades out over a second, then goes to action 5, step 5, and tells the other players.
   File 1 only. */
void Dog_FadeAwayStep(Thing *t) {
    s16 frames;
    u8 level;

    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        frames = 60 / gFrameStep;
        *(s16 *)t->unkC = frames;
        t->timer1 = frames;
        t->hp = 0;
        break;
    case 1:
        if (--t->timer1 <= 0) {
            Dog_StartAction(t, 5, 5);
            FIELD(t, u8, VER(0xC2B, 0xC48)) = 6;
            gEnemySets[t->set].hiddenStep = 6;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        } else {
            level = t->timer1 * 255 / *(s16 *)t->unkC;
            t->color[3] = t->color[0] = t->color[1] = t->color[2] = level;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(t, 0.0f);
}

/* Starts action 1 by choosing a step: idling (step 0) 7 times in 10, else roaming (step 1). Coming from step 1 to step
   0 it starts at phase 5.
   File 1 only. */
void Dog_PickIdleStep(Thing *t) {
    u16 r;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    r = random_number(1);
    if ((u32)(r % 10) < 7) {
        t->nextStep = 0;
        if (t->act[1] == 1) {
            t->act[2] = 5;
        }
    } else {
        t->nextStep = 1;
    }
    t->act[1] = t->nextStep;
    Dog_StartStepTimers(t);
    t->tellOthers = 1;
}

/* Starts action 1 at step 3; coming from motion 0x11 it starts step 2 first, which goes on to step 3.
   File 1 only. */
void Dog_StartMoveStep3(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    t->act[1] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->motion == 0x11) {
        t->act[1] = 2;
        t->act[3] = 3;
    }
    Dog_StartStepTimers(t);
    t->tellOthers = 1;
}

/* Picks what follows a hit: with no health left, or its knock-down counter at 1000, the dog goes down; otherwise it
   goes to action 1, step 5.
   File 1 only. */
void Dog_ChooseAfterHit(Thing *t) {
    if (t->hp <= 0 || t->knockDown >= 1000) {
        if (t->hp < 0) {
            t->hp = 0;
        }
        if (t->act[1] == 2) {
            Dog_StartAction(t, 3, 3);
        } else if (t->act[1] == 0) {
            Dog_StartAction(t, 4, 3);
        }
    } else {
        Dog_StartAction(t, 1, 5);
    }
}

/* Picks the variant of the step: at random in action 1 step 0 (of 2) and action 3 step 0 (of 3), by the side the
   target is on in action 1 steps 9 and 13.
   File 1 only. */
void Dog_PickStepVariant(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            t->act[3] = random_number(1) & 1;
            break;
        case 9:
            if (t->targetAngle < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        case 0xD:
            if (t->targetAngle < 0) {
                t->act[3] = 1;
            } else {
                t->act[3] = 0;
            }
            break;
        }
    } else if (t->act[0] == 3) {
        if (t->act[1] == 0) {
            t->act[3] = random_number(1) % 3;
        }
    }
}

#ifdef VERSION_F2
void Dog_PickStepVariantF2(Thing *t);
#endif
/* Sets the timers that a step starts with, then picks its variant. Lying down (action 4, step 1) takes longer or
   shorter by the difficulty, and has no end for a dead dog.
   Both games. */
void Dog_StartStepTimers(Thing *t) {
#ifdef VERSION_F2
    /* File 2's steps: 1 for 120 to 299 frames, 3 and 4 for 120 to 599, 0 and 6 for 1 or 2; action 4 step 1 as
       File 1's, with the parameter at 0xC47. */
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
        case 6:
            t->timer1 = (u16)random_number(1) % 2U + 1;
            break;
        case 1:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        case 3:
        case 4:
            t->timer1 = (random_number(1) % 480 + 120) / gFrameStep;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 1) {
            if (t->hp > 0) {
                t->timer1 = Enemy_ScaleDifficultyWait(
                    t, FIELD(t, u8, 0xC47));
            } else {
                t->timer1 = -1;
            }
        }
        break;
    }
    Dog_PickStepVariantF2(t);
#else
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 1:
        case 7:
        case 9:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            break;
        case 12:
            t->timer1 = (random_number(1) % 180 + 120) / gFrameStep;
            *(s16 *)t->unkC = t->timer3;
            break;
        case 4:
        case 5:
            t->timer1 = (random_number(1) % 480 + 120) / gFrameStep;
            break;
        case 0:
        case 10:
        case 11:
            t->timer1 = random_number(1) % 3 + 1;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 1) {
            if (t->hp > 0) {
                t->timer1 = Enemy_ScaleDifficultyWait(
                    t, t->unkC2A);
            } else {
                t->timer1 = -1;
            }
        }
        break;
    }
    Dog_PickStepVariant(t);
#endif
}

/* Starts a jump: keeps its speed and gravity and sets its timer to the number of frames it takes to come down from the
   given height.
   Both games. */
void Dog_StartJumpTimer(Thing *t, f32 height, f32 speed) {
    f32 accel = (f32)(u32)gFrameStep;

    t->pushB.unk6 = speed;
    t->unkD0 = accel;
    t->timer1 = gFrameStep * (s16)(s32)((speed + Math_SafeSqrt(speed * speed + 2.0f * accel * height)) / accel);
    if (t->timer1 == 0) {
        t->timer1 = 1;
    }
}
