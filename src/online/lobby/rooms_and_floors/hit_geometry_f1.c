// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | online > lobby > rooms and floors > hit_geometry_f1.c */
/* NETWK.BIN, File 1: the avatar scene's hit tests: a capsule's working copy, two spheres, a sphere against a capsule;
   then the hanging bones of Cindy's avatar, which use them.
   The hit tests are in Monster Hunter 2's decomp too (mh2-decomp, CC0, src/sub_main/hit_geometry.c); Capcom's names
   for the first two come from Monster Hunter's symbol table. */
#include "capcom/common_9.h"
#include "capcom/capsule.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "lobby_rooms_and_floors_f1_decls.h"
#include "enums/character.h"


/* match: Capsule_TouchSphere needs optimisation level 4 (without the pragma it is 359 instructions, not 353); the
   two short functions match either way. */
#pragma optimization_level 4

f32 D_005D61E0[2][3] = {
    { 0.0f, -10.6f, 10.5f },
    { 0.0f, -31.4f, 10.5f },
};

/* Sets up dst for the tests from capsule src: its ends and radius, the direction, the middle,
 * and len = half the length plus the radius (the radius of a sphere holding it all).
 * File 1 JP/US only.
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
   File 1 JP/US only.
   File 1 only. */
// src: MH2 0x003BE270
// src: MH1-SYM 0x0028CE50
static u8 hit_sphr_sphr(f32 *centerA, f32 *centerB, f32 radiusA, f32 radiusB) {
    f32 dx = centerA[0] - centerB[0];
    f32 dy = centerA[1] - centerB[1];
    f32 dz = centerA[2] - centerB[2];

    return dx * dx + dy * dy + dz * dz <= (radiusA + radiusB) * (radiusA + radiusB);
}

/* Sphere (p, r) against capsule cap: 1 and the nearest point of the capsule's surface in out if they touch.
   File 1 JP/US only.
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

/* The hanging bones of Cindy's avatar in her first costume (as the game's own copy of this code,
   Char_UpdateHangingBones): two pairs. Each bone of a pair hangs from a point on bone 0 or bone 2 toward the
   matching point on the other, and is kept out of the capsules between bones 0-1 and 2-3.
   File 1 JP/US only.
   File 1 only. */
void Avatar_UpdateHangingBones(DrawObjFull *avatar) {
    f32 dir[3];
    f32 pos[3];
    FlBone *from[4];
    FlBone *hung[4];
    f32 points[4][3];
    HitCapsule cap;
    Capsule first;
    Capsule second;
    s32 i;
    s32 j;
    s8 *bones;

    if (avatar->character == CHARACTER_CINDY && avatar->costume == 0) {
#ifdef VERSION_F1_US
        if (avatar->form == 1) {
            bones = D_0023B410;
        } else {
            bones = D_0023B408;
        }
#else
        bones = D_0023B408;
        if (avatar->form == 1) {
            bones = D_0023B410;
        }
#endif
        for (i = 0; i < 4; i++) {
            /* match: the bone table is stepped through as bytes (as an array of pointers the adds swap) */
            from[i] = *(FlBone **)&((Slot1468 *)avatar->model)->blockTable[bones[i] * 4];
            hung[i] = *(FlBone **)&((Slot1468 *)avatar->model)->blockTable[bones[i + 4] * 4];
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                flvecApplyMat33(points[j + i * 2], D_005D61E0[j], from[i * 2]->world[0]);
                points[j + i * 2][0] += from[i * 2]->world[3][0];
                points[j + i * 2][1] += from[i * 2]->world[3][1];
                points[j + i * 2][2] += from[i * 2]->world[3][2];
            }
        }
        pos[0] = 0.0f;
        cap.radius = 10.5f;
        pos[1] = -100.0f;
        pos[2] = 0.0f;
        flvecCopy(cap.a, from[0]->world[3]);
        flvecCopy(cap.b, from[1]->world[3]);
        hit_cap_pk(&cap, &first);
        flvecCopy(cap.a, from[2]->world[3]);
        flvecCopy(cap.b, from[3]->world[3]);
        hit_cap_pk(&cap, &second);
        for (i = 0; i < 2; i++) {
            dir[0] = points[i + 2][0] - points[i][0];
            dir[1] = points[i + 2][1] - points[i][1];
            dir[2] = points[i + 2][2] - points[i][2];
            flvecNormalize(dir);
            pos[0] = D_00239E98 * dir[0];
            pos[1] = D_00239E98 * dir[1];
            pos[2] = D_00239E98 * dir[2];
            flmatCopy(hung[i]->world[0], from[0]->world[0]);
            hung[i]->world[3][0] = pos[0] + points[i][0];
            hung[i]->world[3][1] = pos[1] + points[i][1];
            hung[i]->world[3][2] = pos[2] + points[i][2];
            if (Capsule_TouchSphere(hung[i]->world[3], &first, pos, 1.0f) != 0) {
                hung[i]->world[3][0] = pos[0];
                hung[i]->world[3][1] = pos[1];
                hung[i]->world[3][2] = pos[2];
            }
            pos[0] = D_00239E9C * dir[0];
            pos[1] = D_00239E9C * dir[1];
            pos[2] = D_00239E9C * dir[2];
            flmatCopy(hung[i + 2]->world[0], from[2]->world[0]);
            hung[i + 2]->world[3][0] = pos[0] + points[i + 2][0];
            hung[i + 2]->world[3][1] = pos[1] + points[i + 2][1];
            hung[i + 2]->world[3][2] = pos[2] + points[i + 2][2];
            if (Capsule_TouchSphere(hung[i + 2]->world[3], &second, pos, 1.0f) != 0) {
                hung[i + 2]->world[3][0] = pos[0];
                hung[i + 2]->world[3][1] = pos[1];
                hung[i + 2]->world[3][2] = pos[2];
            }
        }
    }
}
