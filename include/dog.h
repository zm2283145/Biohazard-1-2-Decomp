#ifndef DOG_H
#define DOG_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* The dog's steps that other files of the dog call (the dog's prototypes with one type for every caller). */

/* from dog.c */
void Dog_ChooseAfterHit(Thing *t);
void Dog_PickIdleStep(Thing *t);
void Dog_StartMoveStep3(Thing *t);
void Dog_PickStepVariant(Thing *t);

/* from dog_f1.c */
s32 Dog_IsPathBlocked(Thing *t, f32 length);
void Dog_MoveByMotionStep(Thing *t);

/* from dog_motion_and_actions.c */
void Dog_StraightenUpperBody(Thing *t);
void Dog_StartSetupMotion(Thing *t);

/* from dog_update_f1.c */
s8 Dog_ClassifyFloorAhead(Thing *t);
s8 Dog_IsDropAheadTowardTarget(Thing *t);

/* from dog_update_f2.c */
void Dog_ChooseByDistance(Thing *t);

#endif
