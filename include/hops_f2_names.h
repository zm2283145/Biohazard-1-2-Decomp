/* BOTH GAMES | include > hops_f2_names.h */
#ifndef HOPS_F2_NAMES_H
#define HOPS_F2_NAMES_H

/* What File 2 names differently in hops.c, or has only there. */

#include "common.h"

void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
u8 Enemy_TurnYawLimited(Actor *t, s16 turn, s16 step);
#endif
