/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter.c */
/* Gamma hunter (type 23), both games: idle, attack and swipe steps, the flinch by side, picking a random variant
 * and setting step timers.
 *
 * Its actions are 1 moving, 2 attacking, 3 hurt and 4 down. One function runs each action and calls the step in act[1]
 * from a table (the steps marked "not decompiled" have no C yet):
 *   Action 1 (GammaHunter_Move): 2 TurnInPlaceStep, 3 IdleStep, 5 SideStepTurnStep; 0, 1, 4, 6, 7 and 8 are not
 *     decompiled.
 *   Action 2 (GammaHunter_Attack): 0 BehindAttackStep, 3 GrabAttackStep, 5 GrabAttackOtherStep, 7 SwipeStep; 1, 2, 4
 *     and 6 are not decompiled.
 *   Action 3 (GammaHunter_Hurt): 0 Flinch, 1 FlinchBySide; 2 and 3 are not decompiled.
 *   Action 4 (GammaHunter_Down): 0 LieDownStep, 1 GetUpTurnedStep, 2 CollapseStep, 3 LieDownAgainStep, 4 GetUpStep,
 *     5 DieStep, 6 LieDownLastStep, 7 GetUpLastStep, 8 DieInWaterStep.
 * Actions 3 and 4 and their first steps are here. File 2 checks HP before dispatching either action;
 * File 1 checks it in the individual steps. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"

extern u8 gFrameStep;

#ifndef VERSION_F2
void GammaHunter_CollapseStep();
void GammaHunter_DieInWaterStep();
void GammaHunter_DieStep();
void GammaHunter_LieDownAgainStep();
void GammaHunter_LieDownLastStep();
#endif
void GammaHunter_BehindAttackStep(Enemy *t);
void GammaHunter_FinishFall();
void GammaHunter_Flinch(Enemy *t);
void GammaHunter_FlinchBySide(Enemy *t);
void GammaHunter_GetUpLastStep();
void GammaHunter_GetUpStep();
void GammaHunter_GetUpTurnedStep();
void GammaHunter_GrabAttackOtherStep();
void GammaHunter_GrabAttackStep();
void GammaHunter_GrabSwallowFront();
void GammaHunter_GrabSwallowJump();
void GammaHunter_KnockbackFlyStep();
void GammaHunter_LieDownStep(Enemy *t);
void GammaHunter_LungeFromWaterStep();
void GammaHunter_StepSwallowPull();
void GammaHunter_SwipeStep(Enemy *t);
#ifdef VERSION_F2
extern unsigned char GammaHunter_StepFallAndLie[];
extern unsigned char GammaHunter_StepDieBackward[];
void GammaHunter_StepDieForward();
void func_005817F0();
void func_00581BA0();
#endif

/* Attacks. */
void (*jtbl_006D6280[8])(Enemy *t) = {
    (void (*)(Enemy *t))GammaHunter_BehindAttackStep, (void (*)(Enemy *t))GammaHunter_LungeFromWaterStep,
    (void (*)(Enemy *t))GammaHunter_StepSwallowPull, (void (*)(Enemy *t))GammaHunter_GrabAttackStep,
    (void (*)(Enemy *t))GammaHunter_GrabSwallowFront, (void (*)(Enemy *t))GammaHunter_GrabAttackOtherStep,
    (void (*)(Enemy *t))GammaHunter_GrabSwallowJump, (void (*)(Enemy *t))GammaHunter_SwipeStep,
};

/* After a hit. */
void (*jtbl_006D62A0[4])(Enemy *t) = {
    (void (*)(Enemy *t))GammaHunter_Flinch, (void (*)(Enemy *t))GammaHunter_FlinchBySide,
    (void (*)(Enemy *t))GammaHunter_FinishFall, (void (*)(Enemy *t))GammaHunter_KnockbackFlyStep,
};

#ifdef VERSION_F2
/* Down. */
void (*jtbl_006D62B0[9])(Enemy *t) = {
    (void (*)(Enemy *t))GammaHunter_LieDownStep, (void (*)(Enemy *t))GammaHunter_GetUpTurnedStep,
    (void (*)(Enemy *t))GammaHunter_StepFallAndLie, (void (*)(Enemy *t))func_005817F0, (void (*)(Enemy *t))GammaHunter_GetUpStep,
    (void (*)(Enemy *t))GammaHunter_StepDieForward, (void (*)(Enemy *t))func_00581BA0,
    (void (*)(Enemy *t))GammaHunter_GetUpLastStep, (void (*)(Enemy *t))GammaHunter_StepDieBackward,
};
#else
void (*jtbl_006D62B0[9])(Enemy *t) = {
    (void (*)(Enemy *t))GammaHunter_LieDownStep, (void (*)(Enemy *t))GammaHunter_GetUpTurnedStep,
    (void (*)(Enemy *t))GammaHunter_CollapseStep, (void (*)(Enemy *t))GammaHunter_LieDownAgainStep,
    (void (*)(Enemy *t))GammaHunter_GetUpStep, (void (*)(Enemy *t))GammaHunter_DieStep,
    (void (*)(Enemy *t))GammaHunter_LieDownLastStep, (void (*)(Enemy *t))GammaHunter_GetUpLastStep,
    (void (*)(Enemy *t))GammaHunter_DieInWaterStep,
};
#endif

/* Action 1, step 3: idles (with the treading-water motion when it is in water) and, when the motion ends, chooses
   its next action toward its target.
   Both games. */
void GammaHunter_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, 3, 0.0f);
        } else {
            GammaHunter_PlayMotion(t, 0, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}

/* Action 2: runs the attack step the gamma hunter is in.
   Both games. */
void GammaHunter_Attack(Thing *t) {
    jtbl_006D6280[t->act[1]](t);
}

/* While it has a target, turns to the target's back and attacks with one motion, reaching as far as the target is
   tall (at most 2.5 times); then goes back to action 1, step 3.
   Both games. */
void GammaHunter_BehindAttackStep(Thing *t) {
    Thing *p = t->target;
    f32 d;

    if (p != NULL) {
        t->noFloor = 1;
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            t->parts[33] &= 0xFE;
            t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)p->kind);
            GammaHunter_PlayMotion(t, 0xF, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, VER(0x4D, 0x4E), 1);
            d = (*(f32 *)(*(u8 **)((u8 *)p->model + 0x844) + 0x34) - t->pos[1]) / 200.0f;
            /* match: the first store at 0xC40 (0xC5C in File 2) as an integer address keeps the second from sharing its
               base. */
            *(f32 *)((s32)t + VER(0xC40, 0xC5C)) = d;
            if (d > 2.5f) {
                FIELD(t, f32, VER(0xC40, 0xC5C)) = 2.5f;
            }
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
                GammaHunter_StartAction(t, 1, 3);
            }
            break;
        }
    }
}

/* Action 2, step 7: swipes at the target with one attack motion and its hit sound, then goes back to action 1, step
   3.
   Both games. */
void GammaHunter_SwipeStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->contactFlags &= 0xFE;
        GammaHunter_PlayMotion(t, 0x10, 0.0f);
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x6A, 1);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        break;
    }
}

/* Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (meaning not known) and runs the hurt step it is
   in.
   Both games. */
void GammaHunter_Hurt(Thing *t) {
#ifdef VERSION_F2
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
#endif
    gEnemySetsDead[t->set * 0x60] |= 0x10;
    jtbl_006D62A0[t->act[1]](t);
}

/* Action 3, step 0: flinches with one of two motions (a different pair in water), then chooses its next action.
   Both games. */
void GammaHunter_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, (t->act[3] & 1) + 0x1F, 0.0f);
        } else {
            GammaHunter_PlayMotion(t, (t->act[3] & 1) + 0x1D, 0.0f);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}

/* Action 4, being down: runs the step the downed gamma hunter is in.
   Both games. */
void GammaHunter_Down(Thing *t) {
#ifdef VERSION_F2
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
#endif
    jtbl_006D62B0[t->act[1]](t);
}

/* Action 4, step 0: lies on the ground until its wait ends and then gets up (action 4, step 1).
   In File 1 a negative starting timer makes it wait for the enemy set to restart instead.
   Both games. */
void GammaHunter_LieDownStep(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
#ifdef VERSION_F1
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0x25 || t->motion == 0x2A) {
            t->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        Enemy_ForgetTargets(t);
#ifdef VERSION_F1
        if (t->timer1 < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
#endif
        break;
    case 1:
        if (--t->timer1 < 0) {
            GammaHunter_StartAction(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
#ifdef VERSION_F1
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            GammaHunter_StartAction(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
#endif
    case 5:
        t->act[2] = VER(2, 1);
        GammaHunter_PlayMotion(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
    GammaHunter_AlignToFloor(t, 0);
}

/* Action 3, step 1: flinches with one of four motions, chosen by whether it is in water and by the side the hit
   came from, then chooses its next action.
   Both games. */
void GammaHunter_FlinchBySide(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            if (t->hitWhere == 0) {
                GammaHunter_PlayMotion(t, 0x23, 0.0f);
            } else {
                GammaHunter_PlayMotion(t, 0x24, 0.0f);
            }
        } else {
            if (t->hitWhere == 0) {
                GammaHunter_PlayMotion(t, 0x21, 0.0f);
            } else {
                GammaHunter_PlayMotion(t, 0x22, 0.0f);
            }
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/gamma_hunter/gamma_hunter_f2.c. */
/* Picks at random which of its two motion variants a step will use (in action 1 steps 0, 2, 6 and 7, and action 3
   step 0).
   File 1 only. */
void GammaHunter_RollVariant(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            t->act[3] = random_number(1) & 1;
            break;
        case 6:
        case 7:
            t->act[3] = random_number(1) & 1;
            break;
        case 2:
            t->act[3] = random_number(1) & 1;
            break;
        }
    } else if (t->act[0] == 3) {
        if (t->act[1] == 0) {
            t->act[3] = random_number(1) & 1;
        }
    }
}

/* Sets the timer a step starts with (the idle waits of action 1, how long it lies down in action 4, scaled by
   difficulty) and rolls its motion variant.
   Both games. */
/* match: a one-sided case list in the original's compare order (2 and 5 last); the unkE store of the countdown
   families matches without tricks. */
void GammaHunter_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = (random_number(1) & 1) + 1;
            break;
        case 1:
            t->timer1 = (random_number(1) % 0x12C + 0x12C) / gFrameStep;
            break;
        case 4:
            t->timer1 = (random_number(1) % 0xB4 + 0x78) / gFrameStep;
            break;
        case 2:
        case 5:
            t->timer1 = (random_number(1) % 0x78 + 0x3C) / gFrameStep;
            break;
        }
        break;
    case 4:
        if (t->act[1] == 0 || t->act[1] == 3 || t->act[1] == 6) {
            if (t->hp > 0) {
                t->timer1 = Enemy_ScaleDifficultyWait(
                    t, t->unkC2A);
            } else {
                t->timer1 = -1;
            }
        }
        break;
    }
    GammaHunter_RollVariant(t);
}
