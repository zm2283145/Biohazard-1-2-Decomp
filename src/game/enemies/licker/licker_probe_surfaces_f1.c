/* FILE 1 ONLY | game > enemies > licker > licker_probe_surfaces_f1.c */
/* Licker (type 0), File 1: looking for a surface to hold on to (Licker_ProbeSurfaces). */

#include "common.h"
#include "vu0.h"

/* The probe segments of the four-way surface check: four start offsets and four end offsets, relative to the actor. */
typedef struct {
    f32 v[4][3];
} ProbeTable;

typedef struct {
    f32 x, y, z;
} ProbeVec;

/* The part of an actor the surface probe reads. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];             /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x92 */
} ProbeActor;

s32 func_00346C50(f32 *from, f32 *to);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 a, s32 *kind);

extern ProbeTable D_006DBCF0;
extern ProbeTable D_006DBD20;
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

/* Looks for a surface to hold on to: casts four short lines out from the licker (up, down and to both sides, by the
   table), keeps the nearest wall, floor or ceiling hit, and returns how far it must turn to face it.
   File 1 only. */
#ifdef NON_MATCHING /* 19 words: the original works out the address of hits[i] once, for both calls that take it */
s32 Licker_ProbeSurfaces(ProbeActor *a, f32 *normalOut,
                                                                              f32 *pointOut) {
    ProbeTable startTable = D_006DBCF0;
    ProbeTable endTable = D_006DBD20;
    ProbeVec normal;
    ProbeVec bestNormal;
    ProbeVec unused = {0.0f, 0.0f, 0.0f};
    ProbeVec hits[4];
    s32 kind;
    f32 dist;
    f32 bestDist = 10000.0f;
    s8 best = -1;
    s32 diff = 0;
    s8 i;

    for (i = 0; i < 4; i++) {
        func_003404F0(startTable.v[i], startTable.v[i], a->pos);
        func_003404F0(endTable.v[i], endTable.v[i], a->pos);
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                endTable.v[i], startTable.v[i], &hits[i].x, &normal.x, -1, 0, &kind) != 0 &&
            (kind & 1) && (kind & 0x100000)) {
            dist = flvecCalcDistance(a->pos, &hits[i].x);
            if (dist < bestDist) {
                bestDist = dist;
                best = i;
                bestNormal = normal;
            }
        }
    }
    if (best >= 0) {
        diff = (s16)((s16)func_00346C50(a->pos, &hits[best].x) - a->yaw);
        if (normalOut != NULL) {
            *(ProbeVec *)normalOut = bestNormal;
        }
        if (pointOut != NULL) {
            *(ProbeVec *)pointOut = hits[best];
        }
    }
    return diff;
}
#endif
