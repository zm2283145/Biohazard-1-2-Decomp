#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > licker_take_hit_f2.h */
#ifndef LICKER_TAKE_HIT_F2_H
#define LICKER_TAKE_HIT_F2_H

#include "common.h"
#include "enums/actor_type.h"
#include "enemy_hit_answers_f2.h"

typedef struct {
    s32 v[2];
} KnockPair;

extern u8 gEnemySetTimer[];
extern KnockPair D_249C20;



u8 Licker_TakeHitF2(ActorF2 *o);

#endif
#endif
