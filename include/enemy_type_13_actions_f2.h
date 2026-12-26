/* FILE 2 ONLY | include > enemy_type_13_actions_f2.h */
#ifndef ENEMY_TYPE_13_ACTIONS_F2_H
#define ENEMY_TYPE_13_ACTIONS_F2_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "actor_f2.h"
#include "item.h"
#include "actord.h"
#include "vu0.h"
#include "enums/floor_kind.h"

extern void (*jtbl_249720[1])();
extern void (*jtbl_00717C38[])();

void Actor_StartMotionIfNew();
void func_005625B0();
s8 tick_actor_animation_tracks_candidate(DrawObjFull *, f32);
u16 random_number(s32 n);

void Enemy13_RunIdleAction(ActorF2 *t);
void Enemy13_Idle(ActorF2 *t);
void Enemy13_RunHurtAction(ActorF2 *t);
void Enemy13_PlayHurtMotion(ActorF2 *t);

#endif
