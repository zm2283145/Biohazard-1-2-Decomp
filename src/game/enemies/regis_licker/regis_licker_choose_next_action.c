/* BOTH GAMES | game > enemies > regis licker > regis_licker_choose_next_action.c */
/* GAME.BIN: character action states: the long-running states of a character (an action and its step in act[0..3]) and
   the record-event writers that pass a changed byte on to the other players. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "regis_licker.h"

#ifdef VERSION_F2
void RegisLicker_ChooseAttackOrMove(Thing *t);   /* File 2 calls this where File 1 resets */
#else
void reset_related_actor_action(Thing *o);
#endif

/* Chooses the Regis Licker's next action from its damage threshold counter, target height, facing angle and range.
   File 2 tests other bits of the target's flags, as Licker_ChooseCloseAttack does.
   Both games. */
void RegisLicker_ChooseNextAction(Thing *t) {
    DrawObjFull *target = t->target;

    if (target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    t->contactFlags |= 1;
    if (t->unkBF8[(u8)t->unkC25][t->targetIndex] < 250) {
        VER_LABEL(reset_related_actor_action, RegisLicker_ChooseAttackOrMove)(t);
        return;
    }
    if (t->timer0 != 0) {
        t->act[0] = 2;
        t->act[1] = 3;
    } else if ((target->unkBA0 & VER(0x02000000, 0x8DC8)) ||
               ((RegisBones *)t->model)->headBone->world[3][1] < target->unk38[1]) {
        t->act[0] = 1;
        t->act[1] = 0;
    } else if (t->targetAngle < 0x2000 && t->targetAngle > -0x2000) {
        if (t->targetDist <= 100.0f) {
            t->act[0] = 2;
            t->act[1] = 1;
        } else if (t->targetDist <= 400.0f) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
    } else {
        t->act[0] = 1;
        t->act[1] = 1;
    }
    RegisLicker_SetStepTimers(t);
    t->tellOthers = 1;
}
