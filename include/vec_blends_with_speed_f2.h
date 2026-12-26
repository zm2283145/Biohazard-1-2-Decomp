#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > vec_blends_with_speed_f2.h */
#ifndef VEC_BLENDS_WITH_SPEED_F2_H
#define VEC_BLENDS_WITH_SPEED_F2_H

#include "common.h"
#include "vu0.h"



f32 flAbs(f32);
f32 plFCVFcurveInterpolateHermite(f32, f32, f32, f32, f32, f32, f32);

void interpolate_position_smooth(Vec3 *out, Vec3 *from, Vec3 *to, f32 x, f32 y);
void Vec3_BlendSpeedingUp(Vec3 *out, Vec3 *from, Vec3 *to, f32 x, f32 y);

#endif
#endif
