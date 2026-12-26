/* FILE 2 ONLY | include > type_45_come_through_door_f2.h */
#ifndef TYPE_45_COME_THROUGH_DOOR_F2_H
#define TYPE_45_COME_THROUGH_DOOR_F2_H

#include "common.h"
#include "vu0.h"
#include "alpha_hunter_door_f2.h"

extern Vec3 D_0071CD40;    /* how far behind the door it stands */

void Enemy45_GoOnWithMotion();
void Enemy45_SetStep();

void Enemy45_ComeThroughDoor(Thing *t);

#endif
