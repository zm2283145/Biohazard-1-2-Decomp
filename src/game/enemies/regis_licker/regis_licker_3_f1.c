/* FILE 1 ONLY | game > enemies > regis licker > regis_licker_3_f1.c */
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
void select_related_actor_motion_or_tick_when_already_selected_candidate(DrawObjFull *o, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */

/* Starts the related actor's motion 0xE, then finishes its reaction by its health when the animation ends. */
void related_actor_motion_e(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(o, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            finish_related_actor_reaction_by_health_candidate((Thing *)o);
        }
        break;
    }
}

/* Starts the related actor's motion 0xF, then finishes its reaction by its health when the animation ends. */
void related_actor_motion_f(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_related_actor_motion_or_tick_when_already_selected_candidate(o, 0xF, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            finish_related_actor_reaction_by_health_candidate((Thing *)o);
        }
        break;
    }
}

/* Saves the related actor's action and moves it to action 2 or to action 1, substate 0, as its wait says. */
void reset_related_actor_action(Thing *o) {
    o->unkBE8[0] = o->act[0];
    o->unkBE8[1] = o->act[1];
    o->act[2] = 0;
    o->act[3] = 0;
    if (FIELD(o, s16, 0xC) != 0) {
        o->act[0] = 2;
        o->act[1] = 3;
    } else {
        o->act[0] = 1;
        o->unkBA0 = 0;
        o->act[1] = 0;
        initialize_related_actor_transition_counter_or_random_variant_candidate(o);
    }
    o->unkC36 = 1;
}

/* Chooses the Regis Licker's next action from its damage threshold counter, target height, facing angle and range. */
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
        reset_related_actor_action(t);
        return;
    }
    if (t->timer0 != 0) {
        t->act[0] = 2;
        t->act[1] = 3;
    } else if ((target->unkBA0 & 0x02000000) ||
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
    initialize_related_actor_transition_counter_or_random_variant_candidate(t);
    t->tellOthers = 1;
}
