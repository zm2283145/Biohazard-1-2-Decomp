// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* BOTH GAMES | game > player > sphere_capsule.c */
/* GAME.BIN's sphere-against-capsule test. The same code is in NETWK.BIN (Capsule_TouchSphere in
   online/lobby/rooms_and_floors/hit_geometry_f1.c) and in Monster Hunter 2's decomp (mh2-decomp, CC0,
   src/sub_main/hit_geometry.c). */
#include "common.h"
#include "vu0.h"

/* match: built with MW 3.0b52 at optimisation level 4, as the NETWK.BIN copy (player.c's 3.0b38 -O3 gives other
   code), and with hit_sphr_sphr static in the same file: called as an outside function, its arguments are set up in
   another order. */
#pragma optimization_level 4

/* A capsule ready for the tests: its ends, radius, direction, middle and the radius of a sphere holding it all. */
typedef struct {
    f32 p0[3];          /* 0x00 */
    f32 p1[3];          /* 0x0C */
    f32 r;              /* 0x18 */
    f32 dir[3];         /* 0x1C: p1 - p0 */
    f32 mid[3];         /* 0x28 */
    f32 bound;          /* 0x34: the sphere's radius */
} CapsuleInfo;

extern f32 D_00239E88; /* 0.001f, in the game's small data */

/* Whether spheres (a, ra) and (b, rb) touch. Only Coll_SphereCapsule calls it.
   Both games. */
// src: MH1-SYM 0x0028CE50
static u8 hit_sphr_sphr(f32 *a, f32 *b, f32 ra, f32 rb) {
    f32 r = ra + rb;
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 dz = a[2] - b[2];

    if (dx * dx + dy * dy + dz * dz <= r * r) {
        return 1;
    }
    return 0;
}

/* Coll_SphereCapsule: collision, sphere capsule.
   Whether a sphere at center of radius sphereRadius touches capsule cap; if so out is where the center is pushed out
   to (the capsule's radius from its axis, or from the end it is past).
   Both games. */
// src: MH2 0x003C0230
s32 Coll_SphereCapsule(f32 *center, CapsuleInfo *cap, f32 *out, f32 sphereRadius) {
    f32 dir[3];
    f32 delta[3];
    f32 normal[3];
    f32 perp[3];
    f32 foot[3];
    f32 probe[3];
    f32 axisDist;
    f32 radiusSum;

    if (hit_sphr_sphr(center, cap->mid, sphereRadius, cap->bound) == 0) {
        return 0;
    }
    flvecCopy(dir, cap->dir);
    delta[0] = cap->p0[0] - center[0];
    delta[1] = cap->p0[1] - center[1];
    delta[2] = cap->p0[2] - center[2];
    flvecOuterProduct(normal, dir, delta);
    flvecOuterProduct(perp, dir, normal);
    flvecNormalize(perp);
    axisDist = flvecInnerProduct(perp, delta);
    radiusSum = sphereRadius + cap->r;
    if (!(flAbs(axisDist) <= radiusSum)) {
        return 0;
    }
    normal[0] = axisDist * perp[0];
    normal[1] = axisDist * perp[1];
    normal[2] = axisDist * perp[2];
    foot[0] = center[0] + normal[0];
    foot[1] = center[1] + normal[1];
    foot[2] = center[2] + normal[2];
    delta[0] = foot[0] - cap->p0[0];
    delta[1] = foot[1] - cap->p0[1];
    delta[2] = foot[2] - cap->p0[2];
    if (flvecInnerProduct(delta, dir) < 0.0f) {
        if (!(flvecCalcDistance(cap->p0, center) <= radiusSum)) {
            return 0;
        }
        delta[0] = center[0] - cap->p0[0];
        delta[1] = center[1] - cap->p0[1];
        delta[2] = center[2] - cap->p0[2];
        flvecNormalize(delta);
        delta[0] *= cap->r;
        delta[1] *= cap->r;
        delta[2] *= cap->r;
        out[0] = cap->p0[0] + delta[0];
        out[1] = cap->p0[1] + delta[1];
        out[2] = cap->p0[2] + delta[2];
        return 1;
    }
    delta[0] = foot[0] - cap->p1[0];
    delta[1] = foot[1] - cap->p1[1];
    delta[2] = foot[2] - cap->p1[2];
    dir[0] = -dir[0];
    dir[1] = -dir[1];
    dir[2] = -dir[2];
    if (flvecInnerProduct(delta, dir) < 0.0f) {
        if (!(flvecCalcDistance(cap->p1, center) <= radiusSum)) {
            return 0;
        }
        delta[0] = center[0] - cap->p1[0];
        delta[1] = center[1] - cap->p1[1];
        delta[2] = center[2] - cap->p1[2];
        flvecNormalize(delta);
        delta[0] *= cap->r;
        delta[1] *= cap->r;
        delta[2] *= cap->r;
        out[0] = cap->p1[0] + delta[0];
        out[1] = cap->p1[1] + delta[1];
        out[2] = cap->p1[2] + delta[2];
        return 1;
    }
    if (flAbs(axisDist) < D_00239E88) {
        /* p on the axis: any direction perpendicular to it */
        flvecCopy(probe, foot);
        probe[0] += 5.0f;
        delta[0] = probe[0] - cap->p1[0];
        delta[1] = probe[1] - cap->p1[1];
        delta[2] = probe[2] - cap->p1[2];
        flvecOuterProduct(normal, delta, dir);
        if (flvecInnerProduct(normal, normal) < D_00239E88) {
            foot[1] += 5.0f;
            delta[0] = probe[0] - cap->p1[0];
            delta[1] = probe[1] - cap->p1[1];
            delta[2] = probe[2] - cap->p1[2];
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
    delta[0] *= cap->r;
    delta[1] *= cap->r;
    delta[2] *= cap->r;
    out[0] = foot[0] + delta[0];
    out[1] = foot[1] + delta[1];
    out[2] = foot[2] + delta[2];
    return 1;
}
