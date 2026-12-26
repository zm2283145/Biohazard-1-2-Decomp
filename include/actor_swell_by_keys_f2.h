/* FILE 2 ONLY | include > actor_swell_by_keys_f2.h */
#ifndef ACTOR_SWELL_BY_KEYS_F2_H
#define ACTOR_SWELL_BY_KEYS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"

/* A key: how big at which frame. */
typedef struct {
    f32 value;
    s32 frame;
} SizeKey;

extern u8 gOptionsHalfRate[];
extern SizeKey *D_00717378[];    /* one table for each direction */
extern f32 D_002491DC;
extern f32 D_002492A4;

s32 Task_Free();

void Task_SwellActorByKeys(ActorF2 *t);

#endif
