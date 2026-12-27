/* BOTH GAMES | game > enemies > licker > probe_surfaces.c */
/* Licker (type 0): looking for a surface to hold on to (Licker_ProbeSurfaces). */

#include "licker.h"
#include "vu0.h"

s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

#ifdef VERSION_F2
extern CardinalPts D_0071D960;
extern CardinalPts D_0071D990;
#else
extern CardinalPts D_006DBCF0;
extern CardinalPts D_006DBD20;
#endif

#ifdef VERSION_F2
/* The far and near ends of Licker_ProbeSurfaces's four lines. */
CardinalPts D_0071D960 = { {
    { 1000.0f, 0.0f, 0.0f },
    { -1000.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, -1000.0f },
} };

CardinalPts D_0071D990 = { {
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -100.0f },
    { 0.0f, 0.0f, 100.0f },
} };
#else
/* The far and near ends of Licker_ProbeSurfaces's four lines. */
CardinalPts D_006DBCF0 = { {
    { 1000.0f, 0.0f, 0.0f },
    { -1000.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, -1000.0f },
} };

CardinalPts D_006DBD20 = { {
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -100.0f },
    { 0.0f, 0.0f, 100.0f },
} };
#endif

/* Looks for a wall to hold on to: casts four lines out from the licker, one on each side along x and z, keeps the
   nearest wall hit, writes its normal and point when asked, and returns how far the licker must turn to face it. The
   scissortail's wall probe is the same code.
   Both games. */
s16 Licker_ProbeSurfaces(Thing *t, Vec3 *outNormal, Vec3 *outHit) {
    Vec3 normal;
    Vec3 bestNormal;
#ifdef VERSION_F2
    CardinalPts toPts = D_0071D960;
    CardinalPts fromPts = D_0071D990;
#else
    CardinalPts toPts = D_006DBCF0;
    CardinalPts fromPts = D_006DBD20;
#endif
    f32 hitPts[4][3];
    f32 zeroVec[3] = { 0.0f, 0.0f, 0.0f };
    s32 hitFlags;
    f32 bestDist;
    f32 dist;
    s8 bestIdx;
    s16 yawDiff;
    f32 *bestHit;
    s8 i;

    (void)zeroVec;
    bestDist = (f32)10000;
    bestIdx = -1;
    yawDiff = 0;
    for (i = 0; i < 4; i++) {
        func_003404F0(toPts.p[i], toPts.p[i], t->pos);
        func_003404F0(fromPts.p[i], fromPts.p[i], t->pos);
        if (Grid_ShortenSegment(
                fromPts.p[i], toPts.p[i], hitPts[i], &normal.x, -1, 0, &hitFlags) != 0 &&
            (hitFlags & 1) && (hitFlags & 0x100000)) {
            dist = flvecCalcDistance(t->pos, hitPts[i]);
            if (dist < bestDist) {
                bestIdx = i;
                bestDist = dist;
                bestNormal = normal;
            }
        }
    }
    if (bestIdx >= 0) {
        bestHit = hitPts[bestIdx];
        yawDiff = func_00346C50(t->pos, bestHit) - t->rot[1];
        if (outNormal != NULL) {
            *outNormal = bestNormal;
        }
        if (outHit != NULL) {
            *outHit = *(Vec3 *)bestHit;
        }
    }
    return yawDiff;
}
