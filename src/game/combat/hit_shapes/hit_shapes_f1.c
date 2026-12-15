/* FILE 1 ONLY | game > combat > hit shapes > hit_shapes_f1.c */
/* Hit shapes: pushing a capsule out of a sphere. File 2's version of the function is in
   src/game/combat/hit_shapes/hit_shapes_6_f2.c. */

#include "common.h"
#include "gamedecl.h"
#include "vu0.h"

/* A capsule: its two end points, its radius and the axis from the first end to the second. */
typedef struct {
    f32 a[3];               /* 0x00 */
    f32 b[3];               /* 0x0C */
    f32 radius;             /* 0x18 */
    f32 axis[3];            /* 0x1C */
} Capsule;

void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);

/* Tests a capsule against a sphere (radius `r`, centre `c`); when they overlap, `push` gets the vector that moves the
   capsule out of the sphere: sideways along the capsule's perpendicular, or away from the nearer end. Returns 1 on
   overlap. */
#ifdef NON_MATCHING   /* 47 words: the original keeps the reach and the offset in saved float registers */
u8 resolve_capsule_against_sphere_center_using_segment_projection_candidate(f32 r, Capsule *w, f32 *c, f32 *push) {
    f32 axis[3];
    f32 toA[3];
    f32 side[3];
    f32 sideDir[3];
    f32 foot[3];
    f32 reach;
    f32 offset;
    f32 len;

    axis[0] = w->axis[0];
    axis[1] = w->axis[1];
    axis[2] = w->axis[2];
    func_00340560(toA, w->a, c);
    flvecOuterProduct(side, axis, toA);
    flvecOuterProduct(sideDir, axis, side);
    flvecNormalize(sideDir);
    reach = w->radius + r;
    offset = flvecInnerProduct(sideDir, toA);
    if (flAbs(offset) > reach) {
        return 0;
    }
    func_003405D0(side, sideDir, offset);
    func_003404F0(foot, c, side);
    func_00340560(toA, foot, w->a);
    if (flvecInnerProduct(toA, axis) < 0.0f) {
        func_00340560(toA, w->a, c);
        len = flvecCalcLength(toA);
        if (len > reach) {
            return 0;
        }
        flvecNormalize(toA);
        func_003405D0(push, toA, reach - len);
        return 1;
    }
    func_00340560(toA, foot, w->b);
    axis[0] = -axis[0];
    axis[1] = -axis[1];
    axis[2] = -axis[2];
    if (flvecInnerProduct(toA, axis) < 0.0f) {
        func_00340560(toA, w->b, c);
        len = flvecCalcLength(toA);
        if (len > reach) {
            return 0;
        }
        flvecNormalize(toA);
        func_003405D0(push, toA, reach - len);
        return 1;
    }
    if (offset < 0.0f) {
        reach = -reach;
    }
    func_003405D0(push, sideDir, reach - offset);
    return 1;
}
#endif
