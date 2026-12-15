/* FILE 2 ONLY | game > combat > hit shapes > hit_shapes_6_f2.c */
/* Hit shapes: pushing a capsule out of a sphere. */

#include "common.h"
#include "gamedecl.h"
#include "vu0.h"

/* A capsule: its two end points, its radius and the axis from the first end to the second. */
typedef struct CapsuleShape {
    f32 start[3];           /* 0x00 */
    f32 end[3];             /* 0x0C */
    f32 radius;             /* 0x18 */
    f32 axis[3];            /* 0x1C */
} CapsuleShape;

void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);

/* Tests a capsule against a sphere (its radius and centre); when they overlap, out gets the vector that moves the
   capsule out of the sphere: sideways along the capsule's perpendicular, or away from the nearer end. Returns 1 on
   overlap.
   match: the axis is copied as one struct, and the sum of the radii is negated in place when the push goes the other
   way. */
s32 resolve_capsule_against_sphere_center_using_segment_projection_candidate(
    CapsuleShape *capsule, const f32 *center, f32 *out, f32 radius) {
    f32 axis[3];
    f32 toCenter[3];
    f32 side[3];
    f32 normal[3];
    f32 foot[3];
    f32 reach;
    f32 distance;

    *(Vec3 *)axis = *(Vec3 *)capsule->axis;
    func_00340560(toCenter, capsule->start, center);
    flvecOuterProduct(side, axis, toCenter);
    flvecOuterProduct(normal, axis, side);
    flvecNormalize(normal);
    reach = capsule->radius + radius;
    distance = flvecInnerProduct(normal, toCenter);
    if (!(flAbs(distance) <= reach)) {
        return 0;
    }
    func_003405D0(side, normal, distance);
    func_003404F0(foot, center, side);
    func_00340560(toCenter, foot, capsule->start);
    if (flvecInnerProduct(toCenter, axis) < 0.0f) {
        func_00340560(toCenter, capsule->start, center);
        distance = flvecCalcLength(toCenter);
        if (!(distance <= reach)) {
            return 0;
        }
        flvecNormalize(toCenter);
        func_003405D0(out, toCenter, reach - distance);
        return 1;
    }
    func_00340560(toCenter, foot, capsule->end);
    axis[0] = -axis[0];
    axis[1] = -axis[1];
    axis[2] = -axis[2];
    if (flvecInnerProduct(toCenter, axis) < 0.0f) {
        func_00340560(toCenter, capsule->end, center);
        distance = flvecCalcLength(toCenter);
        if (!(distance <= reach)) {
            return 0;
        }
        flvecNormalize(toCenter);
        func_003405D0(out, toCenter, reach - distance);
        return 1;
    }
    if (distance < 0.0f) {
        reach = -reach;
    }
    func_003405D0(out, normal, reach - distance);
    return 1;
}
