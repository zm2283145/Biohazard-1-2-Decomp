#ifndef CROW_ROAM_F1_H
#define CROW_ROAM_F1_H

#include "crow.h"

f32 Math_SafeSqrt(f32 x);
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
/* match: empty parameter list preserves C89 s16-to-int argument promotion while agreeing with definition. */
s16 S16_ClampAbs();
void Crow_RoamFlyStep(Thing *t);

#endif
