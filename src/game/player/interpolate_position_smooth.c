// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > interpolate_position_smooth.c */
/* Hermite-eased straight-line 3D position interpolation. */

#include "common.h"
#include "vu0.h"

f32 plFCVFcurveInterpolateHermite(f32 t, f32 x0, f32 y0, f32 m0, f32 x1, f32 y1, f32 m1);

/* Moves a point from `from` toward `to` along the straight line by elapsed / total of the distance, eased by a
   Hermite curve.
   Both games. */
#pragma opt_propagation off
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total) {
    f32 delta[3];
    f32 progress;
    f32 dist;
    f32 *dy;
    f32 *dz;
    f32 *fy;
    f32 *fz;

    if (total == 0.0f) {
        progress = 1.0f;
    } else {
        progress = elapsed / total;
    }
    progress = plFCVFcurveInterpolateHermite(progress, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    dy = &delta[1];
    dz = &delta[2];
    fy = &from[1];
    fz = &from[2];
    delta[0] = to[0] - from[0];
    *dy = to[1] - from[1];
    *dz = to[2] - from[2];
    dist = progress * flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= dist;
    *dy *= dist;
    *dz *= dist;
    out[0] = from[0] + delta[0];
    out[1] = *fy + *dy;
    out[2] = *fz + *dz;
}
