/* FILE 2 ONLY | game > combat > hit shapes > hit_shapes_f2.c */
/* Hit shapes: overlaps and pushing apart. */

#include "common.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game.h"
#include "motionm.h"
#include "object.h"
#include "options.h"
#include "thing.h"

extern f32 D_249320;
void func_00340560(f32 *out, const f32 *a, const f32 *b);
extern u8 D_00386610[];
void *memset(void *dst, s32 c, u32 n);

/* Tests two spheres: when they overlap, writes the vector that pushes sphere A out of sphere B (zero when the centres
   coincide) and returns 1. */
s32 resolve_sphere_overlap(const f32 *centerA, const f32 *centerB, f32 radiusA, f32 radiusB, f32 *out) {
    f32 away[3];
    f32 distance = flvecCalcDistance(centerA, centerB);
    f32 reach = radiusA + radiusB;
    s32 result = 0;

    if (distance <= reach) {
        if (distance > D_249320) {
            func_00340560(away, centerA, centerB);
            func_003405D0(out, away, (reach - distance) / distance);
        } else {
            out[2] = 0.0f;
            out[1] = 0.0f;
            out[0] = 0.0f;
        }
        result = 1;
    }
    return result;
}

/* Clears the 0x40-byte collision boundary work area. */
void clear_auxiliary_collision_boundary_work(void) {
    memset(D_00386610, 0, 0x40);
}
