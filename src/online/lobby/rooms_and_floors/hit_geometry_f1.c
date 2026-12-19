/* FILE 1 ONLY | online > lobby > rooms and floors > hit_geometry_f1.c */
/* NETWK.BIN, File 1: the avatar scene's hit tests: a capsule's working copy, two spheres, a sphere against a capsule.
   The same code is in Monster Hunter 2's decomp (mh2-decomp, CC0, src/sub_main/hit_geometry.c); Capcom's names
   for the first two come from Monster Hunter's symbol table. */
#include "capcom/common_9.h"
#include "capcom/capsule.h"
#include "object.h"
#include "vu0.h"


/* match: Capsule_TouchSphere needs optimisation level 4 (without the pragma it is 359 instructions, not 353); the
   two short functions match either way. */
#pragma optimization_level 4


/* Sets up dst for the tests from capsule src: its ends and radius, the direction, the middle,
 * and len = half the length plus the radius (the radius of a sphere holding it all).
 * File 1 only. */
// src: MH2 0x003BE140
// src: MH1-SYM 0x0028CD20
void hit_cap_pk(HitCapsule *src, Capsule *dst) {
    flvecCopy(dst->a, src->a);
    flvecCopy(dst->b, src->b);
    dst->radius = src->radius;
    dst->dir[0] = src->b[0] - src->a[0];
    dst->dir[1] = src->b[1] - src->a[1];
    dst->dir[2] = src->b[2] - src->a[2];
    dst->mid[0] = 0.5f * (src->a[0] + src->b[0]);
    dst->mid[1] = 0.5f * (src->a[1] + src->b[1]);
    dst->mid[2] = 0.5f * (src->a[2] + src->b[2]);
    dst->len = flvecCalcDistance(src->a, dst->mid);
    dst->len += src->radius;
}


/* 1 if spheres (a, ra) and (b, rb) touch.
   File 1 only. */
// src: MH2 0x003BE270
// src: MH1-SYM 0x0028CE50
static u8 hit_sphr_sphr(f32 *centerA, f32 *centerB, f32 radiusA, f32 radiusB) {
    f32 dx = centerA[0] - centerB[0];
    f32 dy = centerA[1] - centerB[1];
    f32 dz = centerA[2] - centerB[2];

    return dx * dx + dy * dy + dz * dz <= (radiusA + radiusB) * (radiusA + radiusB);
}

extern f32 D_00239EB8; /* 0.001f, in the game's small data */

/* Sphere (p, r) against capsule cap: 1 and the nearest point of the capsule's surface in out if they touch.
   File 1 only. */
// src: MH2 0x003C0230
s32 Capsule_TouchSphere(f32 *center, Capsule *cap, f32 *out, f32 sphereRadius) {
    f32 dir[3];
    f32 delta[3];
    f32 normal[3];
    f32 perp[3];
    f32 foot[3];
    f32 probe[3];
    f32 axisDist;
    f32 radiusSum;

    if (hit_sphr_sphr(center, cap->mid, sphereRadius, cap->len) == 0) {
        return 0;
    }
    flvecCopy(dir, cap->dir);
    delta[0] = cap->a[0] - center[0];
    delta[1] = cap->a[1] - center[1];
    delta[2] = cap->a[2] - center[2];
    flvecOuterProduct(normal, dir, delta);
    flvecOuterProduct(perp, dir, normal);
    flvecNormalize(perp);
    axisDist = flvecInnerProduct(perp, delta);
    radiusSum = sphereRadius + cap->radius;
    if (!(flAbs(axisDist) <= radiusSum)) {
        return 0;
    }
    normal[0] = axisDist * perp[0];
    normal[1] = axisDist * perp[1];
    normal[2] = axisDist * perp[2];
    foot[0] = center[0] + normal[0];
    foot[1] = center[1] + normal[1];
    foot[2] = center[2] + normal[2];
    delta[0] = foot[0] - cap->a[0];
    delta[1] = foot[1] - cap->a[1];
    delta[2] = foot[2] - cap->a[2];
    if (flvecInnerProduct(delta, dir) < 0.0f) {
        if (!(flvecCalcDistance(cap->a, center) <= radiusSum)) {
            return 0;
        }
        delta[0] = center[0] - cap->a[0];
        delta[1] = center[1] - cap->a[1];
        delta[2] = center[2] - cap->a[2];
        flvecNormalize(delta);
        delta[0] *= cap->radius;
        delta[1] *= cap->radius;
        delta[2] *= cap->radius;
        out[0] = cap->a[0] + delta[0];
        out[1] = cap->a[1] + delta[1];
        out[2] = cap->a[2] + delta[2];
        return 1;
    }
    delta[0] = foot[0] - cap->b[0];
    delta[1] = foot[1] - cap->b[1];
    delta[2] = foot[2] - cap->b[2];
    dir[0] = -dir[0];
    dir[1] = -dir[1];
    dir[2] = -dir[2];
    if (flvecInnerProduct(delta, dir) < 0.0f) {
        if (!(flvecCalcDistance(cap->b, center) <= radiusSum)) {
            return 0;
        }
        delta[0] = center[0] - cap->b[0];
        delta[1] = center[1] - cap->b[1];
        delta[2] = center[2] - cap->b[2];
        flvecNormalize(delta);
        delta[0] *= cap->radius;
        delta[1] *= cap->radius;
        delta[2] *= cap->radius;
        out[0] = cap->b[0] + delta[0];
        out[1] = cap->b[1] + delta[1];
        out[2] = cap->b[2] + delta[2];
        return 1;
    }
    if (flAbs(axisDist) < D_00239EB8) {
        /* p on the axis: any direction perpendicular to it */
        flvecCopy(probe, foot);
        probe[0] += 5.0f;
        delta[0] = probe[0] - cap->b[0];
        delta[1] = probe[1] - cap->b[1];
        delta[2] = probe[2] - cap->b[2];
        flvecOuterProduct(normal, delta, dir);
        if (flvecInnerProduct(normal, normal) < D_00239EB8) {
            foot[1] += 5.0f;
            delta[0] = probe[0] - cap->b[0];
            delta[1] = probe[1] - cap->b[1];
            delta[2] = probe[2] - cap->b[2];
            flvecOuterProduct(normal, delta, dir);
        }
        flvecOuterProduct(delta, normal, dir);
        flvecNormalize(delta);
    } else {
        delta[0] = center[0] - foot[0];
        delta[1] = center[1] - foot[1];
        delta[2] = center[2] - foot[2];
        flvecNormalize(delta);
    }
    delta[0] *= cap->radius;
    delta[1] *= cap->radius;
    delta[2] *= cap->radius;
    out[0] = foot[0] + delta[0];
    out[1] = foot[1] + delta[1];
    out[2] = foot[2] + delta[2];
    return 1;
}
