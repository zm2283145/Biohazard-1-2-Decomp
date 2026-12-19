/* FILE 2 ONLY | game > player > movement > step_check_chains_f2.c */
/* How a player character decides what to do next, File 2's own copies of the chains in step_check_chains.c.

   Where File 2's chain matches the shared one only with its own struct layout, the copy is here: backing away
   (step 9, with the suffix _f2 because the shared copy is linked too), the zones check of steps 0x16 and 0x39,
   the interrupt of step 0x2C, the wait for the server's answer (step 0x36), set 1's backing away (steps 0x53 to
   0x55) and the release of back. Each does what its File 1 twin does; see step_check_chains.c for the map of
   steps. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
#include "player_movement.h"


/* Step table entry 9 (backing away). For a player, in order: confirm while busy, the condition change (for
   everyone), obstacles, zones and idle, aiming, the quick turn, turning and the release of back
   (Char_CheckBackAwayRelease). Returns 1 once one starts. File 2 has its own copy because its shared copy is not
   the one it links.
   File 2 only. */
s32 Char_ChooseActionBackingAway_f2(DrawObjFull *o) {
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

/* Step table entry 0x16 (File 2's own copy): for a player, runs Char_CheckZonesAndIdle. Returns 1 when that
   started an action.
   File 2 only. */
s32 Char_CheckZonesInStep16(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Step table entry 0x39: for a player, runs Char_CheckZonesAndIdle. Returns 1 when that started an action.
   File 2 only. */
s32 Char_CheckZonesInStep39_f2(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Step table entry 0x2C, File 2's own copy: as in File 1, but it also sets motion 0x2050 going, tells the others
   (message 1) and runs the action at once. Returns 1 when it did.
   File 2 only. */
s32 Char_CheckStep2CInterrupt_f2(DrawObjFull *o) {
    switch (o->act[3]) {
    case 1:
        if (o->moveSum[2] - o->rootMove[2] <= 0.0f && (o->ctrl.cur & 0xF3F)) {
            o->motionPassed |= 0x20;
            o->motionKind = 0;
            o->unk548 &= ~1;
            Char_StartActionSub(o, 1, 0, 1);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            serialize_actor_state_message_candidate(o, 1);
            Char_RunAction(o);
            return 1;
        }
    }
    return 0;
}

/* Step table entry 0x53 (backing away in set 1): obstacles, zones and idle; an aim button (0x440) pressed starts
   step 0x59, run with back held (the quick turn) step 0x5A; turning; with back let go step 0x4A. Returns 1 once
   one starts.
   File 2 only. */
s32 Char_ChooseActionReadyBackingAway_f2(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->status & 0x28) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if ((o->ctrl.pressed & CTRL_RUN) && (o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x5A);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1) != 0) {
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
   File 2 only. */
s32 Char_ChooseActionReadyTurnBackAway_f2(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (!(o->status & 0x28) && (o->ctrl.pressed & CTRL_AIM_ANY)) {
        Char_StartAction(o, 1, 0x59);
        return 1;
    }
    if (!(o->ctrl.cur & CTRL_BACK)) {
        Char_StartAction(o, 1, 0x4A);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1) != 0) {
        return 1;
    }
    if (o->ctrl.cur & CTRL_BACK) {
        Char_StartActionSub(o, 1, 0x53, 1);
        return 1;
    }
    return 0;
}

/* Step table entry 0x36: takes the server's answer (serverAnswer, for request requestId). Yes moves the sub-step
   on, no or a timeout (timer0 counting down) returns to step 0 with motion 0x2050. Returns 1 when the action
   changed.
   File 2 only. */
s32 Char_WaitForServerAnswer(DrawObjFull *o) {
    switch (o->serverAnswer) {
    case 1:
        o->act[3] = 1;
        break;
    case 2:
        o->act[3] = 2;
        break;
    }
    o->serverAnswer = 0;
    if (o->serverAnswerTo != o->requestId) {
        o->act[3] = 0;
    }
    switch (o->act[2]) {
    case 1:
    case 2:
        if (o->act[3] == 1) {
            o->act[2] = 3;
            serialize_actor_state_message_candidate(o, 1);
            return 1;
        }
        if (o->timer0 != 0) {
            o->timer0--;
        }
        if (o->timer0 == 0 || o->act[3] == 2) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            Char_StartActionSub(o, 1, 0, 1);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Back is let go while backing away: turns left (8) or right (4) with the entry of the floor's step set when a
   turn button is held, otherwise ends the move (sub-step 1 set to 0xFF). Returns 1 when it acted, 0 while back is
   held.
   File 2 only. */
s32 Char_CheckBackAwayRelease(DrawObjFull *o) {
    s32 flags = o->ctrl.cur;
    u8 row;

    if (!(flags & 2)) {
        switch (o->motionKind) {
        case 3:
        case 1:
        case 2:
            row = 0;
            break;
        case 0x2E:
        case 0x2F:
            row = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            row = 1;
            break;
        default:
            row = 0;
            break;
        }
        if (flags & 8) {
            Char_StartAction(o, 1, gWalkStepSets[row].s[1]);
            return 1;
        }
        if (flags & 4) {
            Char_StartAction(o, 1, gWalkStepSets[row].s[2]);
            return 1;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}
