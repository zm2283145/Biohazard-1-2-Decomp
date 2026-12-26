// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > licker > licker_hidden_and_react_f2.c */
#define UPSTREAM_F2_PORT 1
#include "common.h"
/* Licker (type 0), File 2: waiting hidden for its enemy set's signal, picking an idle step and reacting to a target. */
/* Licker (type 0). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"
#include "enemy_ai.h"

extern EnemySet gEnemySets[];
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

extern u8 gFrameStep;

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *o, s32 motion, f32 start);

/* Action 5, step 4. Stays hidden until its enemy set is released, then shows (motion 6) for a number of seconds set
   by the room, tells the others and hides again.
   File 2 only. */
void Licker_HiddenSignalStep(Thing *t) {
    s32 left;

    t->moveFlags |= 5;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        t->posture = 0;
        break;
    case 1:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++;
            t->visible = 1;
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 6, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            t->timer1 = t->params[5] * 60 / gFrameStep;
        }
        break;
    case 2:
        left = t->timer1 - 1;
        t->timer1 = left;
        if ((s16)left < 0) {
            t->act[2]++;
            FIELD(t, u8, 0xC48) = 6;
            gEnemySets[t->set].hiddenStep = 6;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 3:
        t->visible = 0;
        break;
    }
}

/* Starts an idle step of action 1: from the plain idle it picks at random one of four idle steps (0 to 3), then
   sets the step's timers and tells the others.
   File 2 only. */
void Licker_PickIdleStep(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        switch (random_number(1) & 7) {
        case 0:
        case 1:
        case 2:
            t->act[1] = 1;
            break;
        case 3:
            t->act[1] = 2;
            break;
        case 4:
        case 5:
            t->act[1] = 3;
            break;
        default:
            t->act[1] = 0;
            break;
        }
    } else {
        t->act[1] = 0;
    }
    if (t->motion == 4 || t->motion == 5) {
        t->act[2] = 10;
    }
    Licker_SetStepTimers(t);
    t->tellOthers = 7;
}

/* The licker picks its next action toward its target, idling when the target interests it too little and turning to
   face it first when it is well to the side.
   File 2 only. */
void Licker_ReactToTarget(Thing *t) {
    s8 pick;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->interest[t->targetIsNpc][t->targetIndex] < 250) {
        Licker_PickIdleStep(t);
        return;
    }
    pick = Licker_PickResponseAction(t);
    if (pick < 0) {
        return;
    }
    if (t->act[0] == 1 && (pick == 1 || pick == 3) && (t->targetAngle < -0x800 || t->targetAngle > 0x800)) {
        t->act[3] = t->act[1];
        t->act[1] = 4;
    }
    if (t->act[0] == 1 && t->act[1] != 2 && t->act[1] != 10 && (t->motion == 4 || t->motion == 5)) {
        t->act[2] = 10;
    } else if (t->act[0] == 2 && (t->act[1] == 1 || t->act[1] == 2) && t->motion != 4 && t->motion != 5) {
        t->act[2] = 12;
    }
    Licker_SetStepTimers(t);
    t->tellOthers = 7;
}
