// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > vec_blends_with_speed_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 goes from one point to another. */

#include "common.h"
#include "vec_blends_with_speed_f2.h"

/* Finds the point between two that is reached at a time, slow at both ends.
   File 2 only. */
void interpolate_position_smooth(Vec3 *out, Vec3 *from, Vec3 *to, f32 x, f32 y);
#if 0
void interpolate_position_smooth(Vec3 *out, Vec3 *from, Vec3 *to, f32 x, f32 y) {
    Vec3 d;
    f32 t;
    f32 k;

    if (y == 0.0f) {
        t = 1.0f;
    } else {
        t = x / y;
    }
    k = plFCVFcurveInterpolateHermite(t, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    ((f32 *)&d)[0] = ((f32 *)to)[0] - ((f32 *)from)[0];
    ((f32 *)&d)[1] = ((f32 *)to)[1] - ((f32 *)from)[1];
    ((f32 *)&d)[2] = ((f32 *)to)[2] - ((f32 *)from)[2];
    k *= flAbs(flvecCalcLength((f32 *)&d));
    flvecNormalize((f32 *)&d);
    ((f32 *)&d)[0] *= k;
    ((f32 *)&d)[1] *= k;
    ((f32 *)&d)[2] *= k;
    ((f32 *)out)[0] = ((f32 *)from)[0] + ((f32 *)&d)[0];
    ((f32 *)out)[1] = ((f32 *)from)[1] + ((f32 *)&d)[1];
    ((f32 *)out)[2] = ((f32 *)from)[2] + ((f32 *)&d)[2];
}
#endif

/* Finds the point between two that is reached at a time, faster and faster.
   File 2 only. */
void Vec3_BlendSpeedingUp(Vec3 *out, Vec3 *from, Vec3 *to, f32 x, f32 y) {
    Vec3 d;
    f32 t;
    f32 k;

    if (y == 0.0f) {
        t = 1.0f;
    } else {
        t = x / y;
    }
    k = plFCVFcurveInterpolateHermite(t, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 3.0f);
    ((f32 *)&d)[0] = ((f32 *)to)[0] - ((f32 *)from)[0];
    ((f32 *)&d)[1] = ((f32 *)to)[1] - ((f32 *)from)[1];
    ((f32 *)&d)[2] = ((f32 *)to)[2] - ((f32 *)from)[2];
    k *= flAbs(flvecCalcLength((f32 *)&d));
    flvecNormalize((f32 *)&d);
    ((f32 *)&d)[0] *= k;
    ((f32 *)&d)[1] *= k;
    ((f32 *)&d)[2] *= k;
    ((f32 *)out)[0] = ((f32 *)from)[0] + ((f32 *)&d)[0];
    ((f32 *)out)[1] = ((f32 *)from)[1] + ((f32 *)&d)[1];
    ((f32 *)out)[2] = ((f32 *)from)[2] + ((f32 *)&d)[2];
}
