/* BOTH GAMES | game > player > movement > step_check_chains.c */
/* How a player character decides what to do next, part 2: the check chains of the other steps of action 1.

   See the opener of action_checks.c for how a chain works. This file holds the chains of steps 9 and up and a few
   one-check steps. Which function runs each step of the step table (File 1 numbers; File 2 has the same entries):
     9            backing away                    Char_ChooseActionBackingAway (File 2: _f2)
     0xA, 0xB     turning while backing away      Char_ChooseActionTurningBackingAway
     0xC          not settled (motion 0x2004)     Char_ChooseActionStep0C
     0xD, 0xE     its turns                       Char_ChooseActionSteps0D0E
     0xF, 0x10    not settled                     Char_ChooseActionSteps0F1034 (also 0x34)
     0x19         nothing                         Char_CheckNothingInStep19
     0x1A, 0x1D   confirm presses                 Char_CheckStep1AConfirm, Char_CheckStep1DConfirm
     0x24         waiting for the server (item)   wait_for_item_action_confirmation
     0x2C         ends on any button              Char_CheckStep2CInterrupt
     0x32         the stop after step 0xC         Char_ChooseActionStopping
     0x36         waiting for the server          Char_WaitForServerAnswer (File 1 and File 2 files)
     0x39         zones and idle                  Char_CheckZonesInStep39
     0x3A         obstacles                       Char_CheckObstacleInStep3A
     0x3E to 0x40 ended by a button               Char_CheckStepEndButton
     0x4B, 0x4C   set 1, turning on the spot      Char_ChooseActionReadyTurningOnSpot
     0x4D         set 1, walking                  Char_ChooseActionReadyWalking
     0x4E, 0x4F   set 1, turning while walking    Char_ChooseActionReadyTurningWalking
     0x50         set 1, running                  Char_ChooseActionReadyRunning
     0x51, 0x52   set 1, turning while running    Char_ChooseActionReadyTurningRunning
     0x53         set 1, backing away             Char_ChooseActionReadyBackingAway
     0x54, 0x55   set 1, turning backing away     Char_ChooseActionReadyTurnBackAway

   Steps 0x4A (standing in set 1), 0x5A and the others are in the unfinished list. Set 1 is the second set of
   walking steps in gWalkStepSets; what stance it is (all its steps are reached from step 0x59, an aim button
   pressed) is not settled. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "relation.h"
#include "room.h"
#include "camera.h"
#include "shot.h"
#include "player_movement.h"





/* Step table entry 9 (backing away). For a player, in order: confirm while busy, the condition change (for
   everyone), obstacles, zones and idle, aiming, the quick turn, turning and the release of back
   (Char_CheckBackAwayRelease). Returns 1 once one starts. File 2 has its own copy because its shared copy is not
   the one it links.
   File 1 only. */
s32 Char_ChooseActionBackingAway(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAwayRelease(o)) {
        return 1;
    }
    return 0;
}

/* Step table entries 10 and 11 (turning while backing away): the checks of backing away, with the release of back
   before turning and the resume of backing away (Char_ResumeBackAway) last. Returns 1 once one starts.
   Both games. */
s32 Char_ChooseActionTurningBackingAway(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAwayRelease(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_ResumeBackAway(o)) {
        return 1;
    }
    return 0;
}

/* Step table entry 12 (what the step is is not settled; it plays motion 0x2004): confirm while busy, the condition
   change (for everyone), an empty check, obstacles, zones and idle, the end of the step (Char_CheckStep0CEnd) and
   turning.
   File 1 only. */
s32 Char_ChooseActionStep0C(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckStep0CEnd(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    return 0;
}

/* Step table entries 13 and 14 (turns of step 0xC): the checks of step 0xC, then back to it while forward is held
   (Char_ResumeStep0C).
   File 1 only. */
s32 Char_ChooseActionSteps0D0E(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckConfirmWhileBusy(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckStep0CEnd(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_ResumeStep0C(o)) {
        return 1;
    }
    return 0;
}

/* Step table entry 0x19: its only check is an empty one, so this always returns 0.
   File 1 only. */
s32 Char_CheckNothingInStep19(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckNothingAfterZonesA(o)) {
        return 1;
    }
    return 0;
}

/* Step table entry 0x1A, from sub-step 0x15 on: confirm (0x20) pressed starts step 0x1B. At sub-step 0x15 the
   action button check runs first. What the step is is not settled.
   Both games. */
/* match: case 0x21 falls into default. */
s32 Char_CheckStep1AConfirm(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0x15:
        if (o->type == 0 && check_action_button_for_local_player(o)) {
            return 1;
        }
    case 0x20:
    case 0x21:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            Char_StartAction(o, 1, 0x1B);
            return 1;
        }
    default:
        return 0;
    }
}

/* Step table entry 0x1D: at sub-step 0x14, confirm (0x20) pressed starts step 0x1E. What the step is is not
   settled. Returns 1 when it started.
   Both games. */
/* match: a one-case switch for the original's branch over the return */
s32 Char_CheckStep1DConfirm(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0x14:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            Char_StartAction(o, 1, 0x1E);
            return 1;
        }
        break;
    }
    return 0;
}

/* Step table entry 0x39: for a player, runs Char_CheckZonesAndIdle. Returns 1 when that started an action.
   File 1 only. */
s32 Char_CheckZonesInStep39(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Turns the character's heading (rot[1]) by 0x800 a frame while a turn button is held (8 one way, 4 the other),
   and snaps it to the stick's heading once it is within 0x800 of it. Always returns 0.
   Both games. */
s32 turn_actor_yaw_to_stick_heading(DrawObjFull *o) {
    if (o->ctrl.cur & CTRL_LEFT) {
        o->rot[1] -= 0x800;
    }
    if (o->ctrl.cur & CTRL_RIGHT) {
        o->rot[1] += 0x800;
    }
    if (flAbs((f32)(o->stickHeading - o->rot[1])) < 2048.0f) {
        o->rot[1] = o->stickHeading;
    }
    return 0;
}

/* Step table entry 0x2C: in sub-step 2 equal to 1, when the motion has covered the move left (moveSum against
   rootMove) and any direction or button (0xF3F) is held, ends the step: marks motion 0x20 as passed, starts action
   1 at step 0 and runs it at once. Returns 1 when it did.
   File 1 only. */
s32 Char_CheckStep2CInterrupt(DrawObjFull *o) {
    switch (o->act[3]) {
    case 1:
        if (o->moveSum[2] - o->rootMove[2] <= 0.0f && (o->ctrl.cur & 0xF3F)) {
            o->motionPassed |= 0x20;
            Char_StartAction(o, 1, 0);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Step table entry 0x32 (the stop after a run that Char_CheckStep0CEnd ends): obstacles, the action button, zones
   and idle, two empty checks, aiming, the quick turn, an empty check, run, walk, back away and turning. Returns 1
   once one starts.
   Both games; File 2 first needs motion 0x200B and a move of 6 and skips the two empty checks.
   Both games. */
s32 Char_ChooseActionStopping(DrawObjFull *o) {
#ifdef VERSION_F2
    /* File 2 checks only while motion 0x200B plays and once it has moved 6 or more. */
    if (o->motion != 0x200B) {
        return 0;
    }
    if (o->unk1E4 < 6.0f) {
        return 0;
    }
#endif
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
#ifndef VERSION_F2
    if (o->type == 0 && Char_CheckNothingAfterZonesA(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingAfterZonesB(o)) {
        return 1;
    }
#endif
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckNothingBeforeRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    return 0;
}

/* Step table entries 0xF, 0x10 and 0x34, for players only: the action button, zones and idle, then the lift-floor
   zone transitions (Char_StepLiftZones). Returns 1 when one started an action.
   Both games. */
s32 Char_ChooseActionSteps0F1034(DrawObjFull *o) {
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_StepLiftZones(o)) {
        return 1;
    }
    return 0;
}

/* Step table entries 0x3E to 0x40: when button 0x10 is pressed, sets sub-step 2 to 0xFF to end the step and tells
   the others (message 1). Returns 1 when it did. A weak guess: what these steps are is not settled.
   Both games. */
s32 Char_CheckStepEndButton(DrawObjFull *o) {
    if (o->ctrl.pressed & CTRL_RUN) {
        o->act[3] = 0xFF;
        serialize_actor_state_message_candidate(o, 1);
        return 1;
    }
    return 0;
}

/* Step table entries 0x4B and 0x4C, the turn on the spot of step set 1 (set 1 runs from step 0x4A to 0x55; what
   stance it is is not settled, called 'ready' here as a weak guess). In order: an empty check, obstacles, the
   action button, zones and idle, an aim button (0x440) pressed starts step 0x59, run, walk, back away, a turn
   button pressed, and with both turn buttons let go step 0x4A. Returns 1 once one starts.
   Both games; File 2 skips the aim button while status bit 3 or 5 is set.
   Both games. */
s32 Char_ChooseActionReadyTurningOnSpot(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (VER(1, !(o->status & 0x28)) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurnPressed(o, 1)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_TURN)) {
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    return 0;
}

/* Step table entry 0x4D (walking in set 1): an empty check, obstacles, the action button, zones and idle, an aim
   button (0x440) pressed starts step 0x59, run, back away, turning; with forward let go it starts a turn (if the
   status flag is set) or step 0x4A. Returns 1 once one starts.
   Both games; File 2 skips the aim button while status bit 3 or 5 is set.
   Both games. */
s32 Char_ChooseActionReadyWalking(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (VER(1, !(o->status & 0x28)) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(o, 1)) {
            return 1;
        }
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    return 0;
}

/* Step table entries 0x4E and 0x4F (turning while walking in set 1): the checks of step 0x4D with forward let go
   before turning, then step 0x4D again at sub-step 1 while forward is held. Returns 1 once one starts.
   Both games; File 2 skips the aim button while status bit 3 or 5 is set.
   Both games. */
s32 Char_ChooseActionReadyTurningWalking(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (VER(1, !(o->status & 0x28)) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(o, 1)) {
            return 1;
        }
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartActionSub(o, 1, 0x4D, 1);
        return 1;
    }
    return 0;
}

/* Step table entry 0x50 (running in set 1): an empty check, obstacles, the action button, zones and idle, an aim
   button (0x440) pressed starts step 0x59, back away, turning; with forward let go a turn or step 0x4A, with run
   let go step 0x4D. Returns 1 once one starts.
   Both games; File 2 skips the aim button while status bit 3 or 5 is set.
   Both games. */
s32 Char_ChooseActionReadyRunning(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (VER(1, !(o->status & 0x28)) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    f = o->ctrl.cur;
    if (!(f & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(o, 1)) {
            return 1;
        }
        Char_StartAction(o, 1, 0x4A);
        return 1;
    } else if (!(f & CTRL_RUN)) {
        Char_StartAction(o, 1, 0x4D);
        return 1;
    }
    return 0;
}

/* Step table entries 0x51 and 0x52 (turning while running in set 1): the checks of step 0x50 with the turn after
   them, then step 0x50 again at sub-step 1 while forward is held. Returns 1 once one starts.
   Both games; File 2 skips the aim button while status bit 3 or 5 is set.
   Both games. */
s32 Char_ChooseActionReadyTurningRunning(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckNothingAfterCondition(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && check_action_button_for_local_player(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (VER(1, !(o->status & 0x28)) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    f = o->ctrl.cur;
    if (!(f & CTRL_FORWARD)) {
        if (resume_turn_step_from_held_button(o, 1)) {
            return 1;
        }
        Char_StartAction(o, 1, 0x4A);
        return 1;
    } else if (!(f & CTRL_RUN)) {
        Char_StartAction(o, 1, 0x4D);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartActionSub(o, 1, 0x50, 1);
        return 1;
    }
    return 0;
}

/* Step table entry 0x53 (backing away in set 1): obstacles, zones and idle; an aim button (0x440) pressed starts
   step 0x59, run with back held (the quick turn) step 0x5A; turning; with back let go step 0x4A. Returns 1 once
   one starts.
   File 1 only. */
s32 Char_ChooseActionReadyBackingAway(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    f = o->ctrl.pressed;
    if (f & CTRL_AIM_ANY) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if ((f & CTRL_RUN) && (o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x5A);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    return 0;
}

/* Step table entries 0x54 and 0x55 (turning while backing away in set 1): obstacles, zones and idle; an aim button
   (0x440) pressed starts step 0x59, with back let go step 0x4A; turning; with back held step 0x53 again at sub-
   step 1. Returns 1 once one starts.
   File 1 only. */
s32 Char_ChooseActionReadyTurnBackAway(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->ctrl.pressed & CTRL_AIM_ANY) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_BACK) {
        Char_StartActionSub(o, 1, 0x53, 1);
        return 1;
    }
    return 0;
}

/* Step table entry 0x3A: in sub-step 2 equal to 2, treats the confirm button as pressed and, for a player, runs
   Char_CheckObstacle. Returns 1 when that started an action.
   Both games. */
s32 Char_CheckObstacleInStep3A(DrawObjFull *o) {
    if (o->act[3] == 2) {
        o->ctrl.pressed |= CTRL_CONFIRM;
        if (o->type == 0 && Char_CheckObstacle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Clears a character's joint action request (unkC64, unkC65) and records who asked (unkC66). Online, a player
   first tells the others (message 8) that `who` has linked to it.
   Both games. */
/* match: a one-case switch for the `type == 0` test. */
void Char_ClearJointRequest(DrawObjFull *o, DrawObjFull *who) {
    if (is_session_submode_1_or_2() == 1 && o->type != 1) {
        switch (o->type) {
        case 0:
            o->unkC64 = 2;
            o->unkC65 = 2;
            o->unkC66 = Char_GetNetId(who);
            serialize_actor_state_message_candidate(o, 8);
            break;
        }
    }
    o->unkC64 = 0;
    o->unkC65 = 0;
    o->unkC66 = Char_GetNetId(who);
}

/* Touches the zones around the character and takes a zone action if there is one (Char_DoZoneAction), telling the
   others (message 3). Returns 1 when an action started.
   Both games. */
s32 Char_TouchZonesAndAct(DrawObjFull *o) {
    Char_TouchZones(o, 0, 0);
    if (Char_DoZoneAction(o, 0)) {
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    return 0;
}

/* With back held, goes on backing away: action 1, step 9 at sub-step 1. Returns 1 when it did.
   Both games. */
s32 Char_ResumeBackAway(DrawObjFull *o) {
    if (o->ctrl.cur & CTRL_BACK) {
        Char_StartActionSub(o, 1, 0x9, 1);
        return 1;
    }
    return 0;
}

/* With forward held, goes on with step 0xC at sub-step 1. Returns 1 when it did.
   File 1 only. */
s32 Char_ResumeStep0C(DrawObjFull *o) {
    if (o->ctrl.cur & CTRL_FORWARD) {
        Char_StartActionSub(o, 1, 0xC, 1);
        return 1;
    }
    return 0;
}

/* Step table entry 0x24, an item action that waits for the server: puts the item in hand away once it was used,
   asks the server for the new one (sub-step 1 0 sends the request) and keeps asking until it answers: yes starts
   step 0x25, no or 1200 frames without an answer go back to asking. Returns 1 when zones or idle take over (own
   player).
   File 1 only. */
s32 wait_for_item_action_confirmation(DrawObjFull *o) {
    u8 held;

    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    turn_actor_yaw_to_stick_heading(o);
    /* match: the item is copied inside the test; reading the member twice compiles to other bytes */
    if ((held = o->handItem) && held == o->useItem) {
        o->itemEvents |= 0x40;
        ItemSlot_PutAway(o->handItem);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->serverAnswer = 0;
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->useItem);
        break;
    case 0xA:
        if (o->ctrl.pressed & CTRL_RUN) {
            o->act[2] = 0x14;
            o->timer3 = 0x4B0;
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->useItem);
        }
    case 0x14:
        if (is_session_submode_1_or_2() != 1) {
            break;
        }
        if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
            o->serverAnswer = 0;
        }
        switch (o->serverAnswer) {
        case 1:
            remove_item_object_for_actor(o, 0, o->useItem);
            Char_StartAction(o, 1, 0x25);
            serialize_actor_state_message_candidate(o, 1);
            break;
        case 2:
            o->act[2] = 0xA;
            break;
        default:
            if (o->timer3 != 0) {
                o->timer3 -= 1;
            }
            if (o->timer3 == 0) {
                o->act[2] = 0xA;
            }
            break;
        }
        o->serverAnswer = 0;
        break;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/movement/action_checks_f2.c. */
/* With a status flag set (File 1 0x2000, File 2 0x800000), a held turn button (8 or 4) starts the turn on the spot
   of step set `dir` at sub-step 1. Returns 1 when it did.
   File 2 has its own copy of this function in the *_f2.c files of this folder.
   File 1 only. */
s32 resume_turn_step_from_held_button(DrawObjFull *o, u8 dir) {
    u32 f;

    if (!(o->status & 0x2000)) {
        return 0;
    }
    f = o->ctrl.cur;
    if (f & CTRL_LEFT) {
        Char_StartActionSub(o, 1, gWalkStepSets[dir].s[1], 1);
        return 1;
    }
    if (f & CTRL_RIGHT) {
        Char_StartActionSub(o, 1, gWalkStepSets[dir].s[2], 1);
        return 1;
    }
    return 0;
}

/* Ends step 0xC. Forward let go: in danger or on a kind 1 floor sub-step 1 is set to 0xFF, otherwise step 0x32
   starts. Forward held but run let go: step 0x32 starts. Returns 1 when it did.
   File 1 only. */
s32 Char_CheckStep0CEnd(DrawObjFull *o) {
    u32 f = o->ctrl.cur;

    if (!(f & CTRL_FORWARD)) {
        if (o->condition >= 2) {
            o->act[2] = 0xFF;
            return 1;
        }
        if (o->floorKind == 1) {
            o->act[2] = 0xFF;
            return 1;
        }
        Char_StartAction(o, 1, 0x32);
        return 1;
    }
    if (!(f & CTRL_RUN)) {
        Char_StartAction(o, 1, 0x32);
        return 1;
    }
    return 0;
}

/* Steps 0xF, 0x10 and 0x34 on lift floors: checks forward and back against Zone_CheckLiftFloor to move between steps
   0xF, 0x10, 0x34, 0x35 and 0x63 or run a touched zone action. Returns 1 when step 0xF or 0x10 switches directly from
   held directions.
   Both games. */
s32 Char_StepLiftZones(DrawObjFull *o) {
    u32 f;

    switch (o->act[1]) {
    case 0x34:
        if (o->ctrl.cur & CTRL_FORWARD) {
            switch (Zone_CheckLiftFloor(0, o)) {
            case 0:
                Char_StartAction(o, 1, 0x34);
                break;
            case 1:
                Char_StartAction(o, 1, 0xF);
                break;
            case 2:
                Char_StartAction(o, 1, 0x35);
                break;
            case 3:
                Char_StartAction(o, 1, 0x63);
                break;
            }
        }
        if (o->ctrl.cur & CTRL_BACK) {
            switch (Zone_CheckLiftFloor(1, o)) {
            case 0:
                Char_StartAction(o, 1, 0x34);
                break;
            case 1:
                Char_StartAction(o, 1, 0x10);
                break;
            case 2:
                Char_TouchZonesAndAct(o);
                break;
            }
        }
        break;
    case 0xF:
        if (o->act[2] == 3) {
            f = o->ctrl.cur;
            if (f & CTRL_BACK) {
                Char_StartAction(o, 1, 0x10);
                return 1;
            }
            if (!(f & CTRL_FORWARD)) {
                Char_StartAction(o, 1, 0x34);
                return 1;
            }
            switch (Zone_CheckLiftFloor(0, o)) {
            case 0:
                Char_StartAction(o, 1, 0x34);
                break;
            case 2:
                Char_StartAction(o, 1, 0x35);
                break;
            case 3:
                Char_StartAction(o, 1, 0x63);
                break;
            }
        }
        break;
    case 0x10:
        if (o->act[2] == 3) {
            f = o->ctrl.cur;
            if (f & CTRL_FORWARD) {
                Char_StartAction(o, 1, 0xF);
                return 1;
            }
            if (!(f & CTRL_BACK)) {
                Char_StartAction(o, 1, 0x34);
                return 1;
            }
            switch (Zone_CheckLiftFloor(1, o)) {
            case 0:
                Char_StartAction(o, 1, 0x34);
                break;
            case 2:
                Char_TouchZonesAndAct(o);
                break;
            }
        }
        break;
    }
    return 0;
}
