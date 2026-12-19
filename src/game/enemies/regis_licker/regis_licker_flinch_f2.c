/* FILE 2 ONLY | game > enemies > regis licker > regis_licker_flinch_f2.c */
/* Regis Licker (type 20), File 2: two of its reaction steps and the choice between attacking and moving. */

#include "common.h"
#include "object.h"
#include "job.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void RegisLicker_StartMotion(DrawObjFull *o, s32 motion, f32 start);
void RegisLicker_AfterHitStep(DrawObjFull *o);

void RegisLicker_SetStepTimers(Thing *t);

/* Action 3, step 1. Plays reaction motion 0xE, then goes on by its health.
   File 2 only. */
void RegisLicker_FlinchSecondStep(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        RegisLicker_StartMotion(o, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            RegisLicker_AfterHitStep(o);
        }
        break;
    }
}

/* Action 3, step 2. Plays reaction motion 0xF, then goes on by its health.
   File 2 only. */
void RegisLicker_FlinchThirdStep(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        RegisLicker_StartMotion(o, 0xF, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            RegisLicker_AfterHitStep(o);
        }
        break;
    }
}

/* Picks action 2 (step 3) when its attack timer is set, else action 1; resets the step bytes first.
   File 2 only. */
void RegisLicker_ChooseAttackOrMove(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->timer0 != 0) {
        t->act[0] = 2;
        t->act[1] = 3;
    } else {
        t->act[0] = 1;
        t->act[1] = 0;
        RegisLicker_SetStepTimers(t);
    }
    t->tellOthers = 1;
}
