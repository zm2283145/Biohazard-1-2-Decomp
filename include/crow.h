#ifndef CROW_H
#define CROW_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* The crow's steps that other files of the crow call. */

/* from crow.c */
void Crow_MoveByMotionStep(Thing *t);
void Crow_StartStepTimers(Thing *t);

/* from crow_motion_and_next_step.c */
void Crow_SetMotion(Thing *t, s32 motion, f32 start);
void Crow_ChooseNextMoveStep(Thing *t);
void Crow_TakeOffOrChooseNextStep(Thing *t);
void Crow_StartAction(Thing *t, s32 act, s32 step);

#endif
