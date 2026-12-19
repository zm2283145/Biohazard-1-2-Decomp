/* BOTH GAMES | game > combat > hit shapes > hit_shapes_2.c */
/* Hit shapes: the once-a-frame pass over the characters that can be hit, and the sphere against sphere test. */

#include "common.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "ver.h"
#include "actor_step.h"

/* Finds the entry contact point of segment (a, b) against the sphere at center of given radius; returns 1 on hit.
   Both games. */
s32 Hit_TestSegmentSphere(f32 radius, const f32 *a, const f32 *b, const f32 *center, f32 *out) {
    f32 dirA[4];
    f32 dirB[4];
    f32 proj[4];
    f32 d;

    if (flvecCalcDistance((f32 *)center, (f32 *)a) < radius) {
        out[0] = a[0];
        out[1] = a[1];
        out[2] = a[2];
        return 1;
    }
    PointToPoint(dirA, center, a);
    PointToPoint(dirB, center, b);
    find_nearest_point_on_line_3d(a, b, center, proj);
    if (flvecInnerProduct(dirA, dirB) < 0.0f) {
        d = flvecCalcDistance((f32 *)center, proj);
        if (d > radius) {
            return 0;
        }
        radius = Math_SafeSqrt(radius * radius - d * d);
        PointToPoint(dirA, a, proj);
        Vec3_AddScaledDirection(radius, dirA, proj, out);
        return 1;
    } else {
        if (flvecCalcDistance((f32 *)center, (f32 *)b) > radius) {
            return 0;
        }
        d = flvecCalcDistance((f32 *)center, proj);
        radius = Math_SafeSqrt(radius * radius - d * d);
        PointToPoint(dirA, a, b);
        Vec3_AddScaledDirection(radius, dirA, proj, out);
        return 1;
    }
}
