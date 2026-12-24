/* BOTH GAMES | game > combat > hit shapes > hit_shapes_margin.c */
/* Hit shapes: segment-against-sphere boundary point with admission margin. */

#include "common.h"
#include "object.h"
#define Vec3_AddScaledDirection Vec3_AddScaledDirection_Decl
#include "gamedecl.h"
#include "vu0.h"
#include "ver.h"
#include "actor_step.h"
#undef Vec3_AddScaledDirection

void Vec3_AddScaledDirection(const f32 *dir, const f32 *p, f32 s, f32 *out);

/* Finds the boundary contact point of segment (a, b) against the sphere at center within radius + margin; returns 1 when within margin.
   Both games. */
s32 find_segment_sphere_boundary_point_with_additional_admission_margin_candidate(
    const f32 *a, const f32 *b, const f32 *center, f32 radius, f32 margin, f32 *out) {
    f32 v1[4];
    f32 v2[4];
    f32 near[4];
    f32 dotA;
    f32 dotB;
    f32 dist;

    PointToPoint(v1, center, a);
    PointToPoint(v2, b, a);
    dotA = flvecInnerProduct(v1, v2);
    PointToPoint(v1, center, b);
    PointToPoint(v2, a, b);
    dotB = flvecInnerProduct(v1, v2);
    if (!(dotA < 0.0f) && !(dotB < 0.0f)) {
        find_nearest_point_on_line_3d(a, b, center, near);
        dist = flvecCalcDistance((f32 *)center, near);
        if (!(dist <= margin + radius)) {
            return 0;
        }
        if (dist < radius) {
            dist = Math_SafeSqrt(radius * radius - dist * dist);
            if (flvecCalcDistance((f32 *)a, near) < dist) {
                out[0] = a[0];
                out[1] = a[1];
                out[2] = a[2];
            } else {
                PointToPoint(v1, a, near);
                Vec3_AddScaledDirection(v1, near, dist, out);
            }
        } else {
            PointToPoint(v1, near, center);
            Vec3_AddScaledDirection(v1, center, radius, out);
        }
    } else if (dotA < 0.0f) {
        dist = flvecCalcDistance((f32 *)center, (f32 *)a);
        if (!(dist <= margin + radius)) {
            return 0;
        }
        if (dist < radius) {
            out[0] = a[0];
            out[1] = a[1];
            out[2] = a[2];
        } else {
            PointToPoint(v1, a, center);
            Vec3_AddScaledDirection(v1, center, radius, out);
        }
    } else {
        dist = flvecCalcDistance((f32 *)center, (f32 *)b);
        if (!(dist <= margin + radius)) {
            return 0;
        }
        if (dist < radius) {
            find_nearest_point_on_line_3d(a, b, center, near);
            dist = flvecCalcDistance((f32 *)center, near);
            dist = Math_SafeSqrt(radius * radius - dist * dist);
            PointToPoint(v1, a, b);
            Vec3_AddScaledDirection(v1, near, dist, out);
        } else {
            PointToPoint(v1, b, center);
            Vec3_AddScaledDirection(v1, center, radius, out);
        }
    }
    return 1;
}
