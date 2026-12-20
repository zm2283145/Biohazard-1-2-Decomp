/* BOTH GAMES | game > enemies > dog > action_offsets.c */
/* Two attack offsets and the four delays selected by the low two bits of the set parameter. */
#include "common.h"

Vec3 D_006DA978 __attribute__((aligned(8))) = { 0.0f, 0.0f, -130.0f };
Vec3 D_006DA988 __attribute__((aligned(8))) = { 0.0f, 0.0f, -170.0f };
f32 D_006DA9A0[4] = { 150.0f, 100.0f, 200.0f, 300.0f };

#ifdef VERSION_F1
Vec3 D_006DA9B0 = { 0.0f, 0.0f, 60.0f };
#endif
