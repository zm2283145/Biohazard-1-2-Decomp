/* FILE 2 ONLY | include > type_58_run_actions_f2.h */
#ifndef TYPE_58_RUN_ACTIONS_F2_H
#define TYPE_58_RUN_ACTIONS_F2_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "actor_f2.h"
#include "item.h"
#include "actord.h"
#include "vu0.h"
#include "enums/floor_kind.h"

extern void (*jtbl_0073F1B0[])();
extern void (*jtbl_0073F1D0[])();



void Enemy58_RunBreakAction(Thing *t);
void Enemy58_RunBrokenAction(Thing *t);
void Enemy58_HideOnceBroken(ActorF2 *t);

#endif
