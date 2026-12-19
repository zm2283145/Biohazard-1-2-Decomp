/* FILE 1 ONLY | game > player > movement > step_check_chains_f1.c */
/* How a player character decides what to do next, File 1 only: the wait for the server's answer (step 0x36, a draft)
   and the release of back while backing away. File 2's versions are in step_check_chains_f2.c; the other chains
   are in step_check_chains.c and action_checks.c. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "walk_step_sets.h"
#include "player_movement.h"


/* Step table entry 0x36: takes the server's answer (serverAnswer, for request requestId). Yes moves the sub-step
   on, no or a timeout (timer0 counting down) returns to step 0 with motion 0x2050. Returns 1 when the action
   changed. Draft: 3 words differ (80 against 82): the original keeps the final return 0 as its own block after return 1
   (an extra jump and a nop in the branch delay slot); the compile fills the delay slot and drops the block, so it is
   2 words shorter.
   File 1 only. */
#ifdef NON_MATCHING
s32 Char_WaitForServerAnswer(DrawObjFull *o) {
    s16 left;

    if (!is_session_submode_1_or_2()) {
        return 0;
    }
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
    if (o->act[2] != 3 && o->act[2] != 2) {
        return 0;
    }
    if (o->act[3] == 1) {
        o->act[2] = 4;
        serialize_actor_state_message_candidate(o, 1);
        return 1;
    }
    left = o->timer0 - 1;
    o->timer0 = left;
    if (left == 0 || o->act[3] == 2) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        Char_StartActionSub(o, 1, 0, 1);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return 1;
    } else {
        return 0;
    }
}
#endif

/* Back is let go while backing away: turns left (8) or right (4) with the entry of the floor's step set when a
   turn button is held, otherwise ends the move (sub-step 1 set to 0xFF). Returns 1 when it acted, 0 while back is
   held.
   File 1 only. */
s32 Char_CheckBackAwayRelease(DrawObjFull *o) {
    u8 row;

    if (!(o->ctrl.cur & CTRL_BACK)) {
        if (!Char_StepAlwaysOne()) {
            return 0;
        }
        switch (o->motionKind) {
        case 3:
        case 1:
        case 2:
        case 4:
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
        if (o->ctrl.cur & CTRL_LEFT) {
            Char_StartAction(o, 1, gWalkStepSets[row].s[1]);
            return 1;
        }
        if (o->ctrl.cur & CTRL_RIGHT) {
            Char_StartAction(o, 1, gWalkStepSets[row].s[2]);
            return 1;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}
