/* FILE 2 ONLY | include > gamma_hunter_water_checks_f2.h */
#ifndef GAMMA_HUNTER_WATER_CHECKS_F2_H
#define GAMMA_HUNTER_WATER_CHECKS_F2_H

#include "common.h"
#include "actor_f2.h"

extern u8 gFrameStep;

void GammaHunter_StartAction();
s8 test_actor_and_related_flag176_bit_zero_candidate();
s32 Coll_IsBlockedOnGrid0();
u16 random_number(s32 n);
f32 flAbs(f32 x);

s32 GammaHunter_TryStepByWater(ActorF2 *o);

#endif
