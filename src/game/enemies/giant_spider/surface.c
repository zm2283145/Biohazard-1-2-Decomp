/* BOTH GAMES | game > enemies > giant spider > surface.c */
/* Giant spider (type 7). */

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "object.h"
#include "giant_spider.h"

void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 func_00346C50(const f32 *from, const f32 *to);
s16 GiantSpider_GetYawToPoint(Enemy *t, f32 *target);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* Ends and starts of the four wall traces. */
SpiderTraces D_006FD190 = { {
    { 1000.0f, 0.0f, 0.0f },
    { -1000.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1000.0f },
    { 0.0f, 0.0f, -1000.0f },
} };

SpiderTraces D_006FD1C0 = { {
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, -100.0f },
    { 0.0f, 0.0f, 100.0f },
} };

/* Traces four horizontal axes around the spider for the nearest climbable wall (bits 0 and 20 of kind), writes the
   wall normal and hit point when requested, and returns the heading turn to it.
   Both games. */
s16 Spider_TraceNearestWall(Enemy *t, Vec3 *outNormal, Vec3 *outHit) {
    s32 kind;
    Vec3 normal;
    Vec3 bestNormal;
    SpiderTraces ends = D_006FD190;
    SpiderTraces starts = D_006FD1C0;
    Vec3 zero = { 0.0f };
    Vec3 hits[4];
    s8 best = -1;
    f32 bestDist = 10000;
    s16 delta = 0;
    s8 i;

    for (i = 0; i < 4; i++) {
        func_003404F0(&ends.v[i].x, &ends.v[i].x, t->pos);
        func_003404F0(&starts.v[i].x, &starts.v[i].x, t->pos);
        if (Grid_ShortenSegment(
                &starts.v[i].x, &ends.v[i].x, &hits[i].x, &normal.x, -1, 0, &kind) != 0 &&
            (kind & 1) && (kind & 0x100000)) {
            f32 dist = flvecCalcDistance(t->pos, &hits[i].x);

            if (dist < bestDist) {
                bestDist = dist;
                best = i;
                bestNormal = normal;
            }
        }
    }
    if (best >= 0) {
        Vec3 *hit = &hits[best];

        delta = (s16)func_00346C50(t->pos, &hit->x) - t->rot[1];
        if (outNormal != NULL) {
            *outNormal = bestNormal;
        }
        if (outHit != NULL) {
            *outHit = *hit;
        }
    }
    return delta;
}
