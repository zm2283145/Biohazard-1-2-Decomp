/* FILE 2 ONLY | game > enemies > alpha hunter > action_data_f2.c */
/* Frame checks, local offsets and appearance delay for the Alpha Hunter. */
#include "common.h"

/* The two attacks each check which frames the motion crossed this tick.
   The halfword at 0x10 selects the pair. */
f32 D_0071CF30[2][2] = { { 38.0f, 52.0f }, { 44.0f, 60.0f } };
f32 D_0071CF40[2][2] = { { 38.0f, 52.0f }, { 44.0f, 60.0f } };

/* The hidden and appearance steps copy just XYZ before rotating these. */
Vec3 D_0071CF90 = { 0.0f, 0.0f, 10.0f };
Vec3 D_0071CFA0 = { 0.0f, 0.0f, -25.0f };
Vec3 D_0071CFB0 = { 0.0f, 0.0f, 4.0f };

/* AlphaHunter_AppearStep uses the low three bits of the set's start delay. */
s16 D_0071CFD0[8] = { 30, 32, 32, 33, 34, 36, 36, 37 };
