/* BOTH GAMES | game > enemies > scissortail > wall_probe.c */
/* Scissortail (type 36): finding the nearest wall to climb. */

#include "scissortail.h"

CardinalPts D_006DE730 = { {
    { 1000.0f, 0.0f, 0.0f },
    { -1000.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, -1000.0f },
} };

CardinalPts D_006DE760 = { {
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -100.0f },
    { 0.0f, 0.0f, 100.0f },
} };

/* Probes four cardinal segments around the scissortail, writes the nearest wall normal and hit point when requested,
   and returns the signed heading delta toward that hit point.
   Both games. */
s16 Scissortail_ProbeNearestWall(Thing *t, Vec3 *outNormal, Vec3 *outHit) {
    Vec3 normal;
    Vec3 bestNormal;
    CardinalPts toPts = D_006DE730;
    CardinalPts fromPts = D_006DE760;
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
