/* FILE 2 ONLY | include > held_and_dragged_f2.h */
#ifndef HELD_AND_DRAGGED_F2_H
#define HELD_AND_DRAGGED_F2_H

#include "motion_ref.h"
#include "object.h"

/* The character's motions, three for each motion group: held, dying, let go. */
extern MotRef gHeldAndDraggedMotions[6];

/* Where the character is held, and where it dies, from the enemy. */
extern Vec3 gHeldAndDraggedSpot;
extern Vec3 gHeldAndDraggedDeathSpot;

void request_random_actor_sound_variant(DrawObjFull *o);

#endif
