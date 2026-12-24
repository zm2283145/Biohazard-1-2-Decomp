// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_choose_action_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): File 2's own version of choosing its next action, with
   the tests it uses. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "alpha_hunter.h"
s32 Enemy_IsRunByThisMachine(Thing *t);
s32 func_005F1230(Thing *t);
void AlphaHunter_SetStepTimers(Thing *t);

/* Picks the next action when the character has a target: an idle or roaming step while its score for the target is
   below 250, else a new target step.
   File 2 only. */
void AlphaHunter_ChooseNextAction(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (Enemy_IsRunByThisMachine(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        AlphaHunter_SetStepTimers(t);
        return;
    }
    if ((u8)t->unkC25 == 2) {
        if (t->interest[(u8)t->unkC25][0] < 0xFA) {
            AlphaHunter_StartIdleOrRoam(t);
            return;
        }
    } else {
        if (t->interest[(u8)t->unkC25][t->targetIndex] < 0xFA) {
            AlphaHunter_StartIdleOrRoam(t);
            return;
        }
    }
    if (func_005F1230(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 3;
        AlphaHunter_SetStepTimers(t);
        t->tellOthers = 1;
    }
}
