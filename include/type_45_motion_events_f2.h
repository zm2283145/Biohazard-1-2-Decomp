/* FILE 2 ONLY | include > type_45_motion_events_f2.h */
#ifndef TYPE_45_MOTION_EVENTS_F2_H
#define TYPE_45_MOTION_EVENTS_F2_H

#include "common.h"
#include "thing.h"
#include "enums/act_zombie.h"
#include "actord.h"
#include "object.h"
#include "enemy_motion_events_f2.h"
#include "motionm.h"



void Actor_PlayFootstepAtFrame(s32, ActorD *, s32, f32);

void Enemy45_PlayMotionEvents(Thing *t, f32 speed);

#endif
