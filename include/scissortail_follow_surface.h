/* BOTH GAMES | include > scissortail_follow_surface.h */
#ifndef SCISSORTAIL_FOLLOW_SURFACE_H
#define SCISSORTAIL_FOLLOW_SURFACE_H

#include "common.h"
#include "thing.h"

extern f32 D_00239E30;

s32 probe_sideways_and_turn(Thing *t, s16 yaw, s8 side);
s32 Scissortail_CanStepSideways(
    Thing *t, s16 yaw, s8 side, f32 *normal);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);

#ifdef VERSION_F2
extern u8 D_0071A069[][0x60];   /* per set: whether its scissortail stays off the walls */
#endif

#endif
