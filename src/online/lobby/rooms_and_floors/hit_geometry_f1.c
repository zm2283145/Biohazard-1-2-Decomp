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

/* A lobby avatar as its hanging bones read it: the model's bone table, the form, the character and the costume. */
typedef struct {
    f32 world[4][4];
} LobbyBone;
typedef struct {
    u8 unk0[0x820];
    LobbyBone **blockTable;         /* 0x820 */
} LobbyModel;
typedef struct {
    u8 unk0[0x34];
    LobbyModel *model;              /* 0x34 */
    u8 unk38[0x54D - 0x38];
    u8 form;                        /* 0x54D */
    u8 unk54E[0xB98 - 0x54E];
    u8 character;                   /* 0xB98 */
    u8 unkB99[0xBBC - 0xB99];
    u8 costume;                     /* 0xBBC */
} LobbyAvatar;
extern s8 D_23B408[8];              /* the bones: four hung from, four hanging */
extern s8 D_23B410[8];              /* the same in form 1 */
extern f32 D_005D61E0[2][3];        /* the two points on a bone the pairs hang from */
extern f32 D_00239E98;              /* how far the first of a pair hangs */
extern f32 D_00239E9C;              /* and the second */

#ifdef NON_MATCHING /* 1 word long (267 against 266) */
/* The original spills bone 2 to the stack (a 16 byte larger frame), as the game's draft does. */
/* Cindy's hanging bones in the lobby (character 7 in her first costume), the same code as the game's
   Char_UpdateHangingBones (player.c): two pairs, each hung from two points on bones 0 and 2 toward the matching points
   on the other one, and kept out of the capsules between bones 0-1 and 2-3.
   File 1 only. */
void func_005471F0(LobbyAvatar *o) {
    f32 d[3];
    f32 v[3];
    LobbyBone *a[4];
    LobbyBone *b[4];
    f32 p[4][3];
    HitCapsule cap;
    Capsule m0;
    Capsule m1;
    s32 i;
    s8 *ids;
    s32 j;

    if (o->character == 7 && o->costume == 0) {
        ids = D_23B408;
        if (o->form == 1) {
            ids = D_23B410;
        }
        for (i = 0; i < 4; i++) {
            a[i] = o->model->blockTable[ids[i]];
            b[i] = o->model->blockTable[ids[i + 4]];
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                flvecApplyMat33(p[j + i * 2], D_005D61E0[j], a[i * 2]->world[0]);
                p[j + i * 2][0] += a[i * 2]->world[3][0];
                p[j + i * 2][1] += a[i * 2]->world[3][1];
                p[j + i * 2][2] += a[i * 2]->world[3][2];
            }
        }
        v[0] = 0.0f;
        cap.radius = 10.5f;
        v[1] = -100.0f;
        v[2] = 0.0f;
        flvecCopy(cap.a, a[0]->world[3]);
        flvecCopy(cap.b, a[1]->world[3]);
        hit_cap_pk(&cap, &m0);
        flvecCopy(cap.a, a[2]->world[3]);
        flvecCopy(cap.b, a[3]->world[3]);
        hit_cap_pk(&cap, &m1);
        for (i = 0; i < 2; i++) {
            d[0] = p[i + 2][0] - p[i][0];
            d[1] = p[i + 2][1] - p[i][1];
            d[2] = p[i + 2][2] - p[i][2];
            flvecNormalize(d);
            v[0] = D_00239E98 * d[0];
            v[1] = D_00239E98 * d[1];
            v[2] = D_00239E98 * d[2];
            flmatCopy(b[i]->world[0], a[0]->world[0]);
            b[i]->world[3][0] = v[0] + p[i][0];
            b[i]->world[3][1] = v[1] + p[i][1];
            b[i]->world[3][2] = v[2] + p[i][2];
            if (Capsule_TouchSphere(b[i]->world[3], &m0, v, 1.0f)) {
                b[i]->world[3][0] = v[0];
                b[i]->world[3][1] = v[1];
                b[i]->world[3][2] = v[2];
            }
            v[0] = D_00239E9C * d[0];
            v[1] = D_00239E9C * d[1];
            v[2] = D_00239E9C * d[2];
            flmatCopy(b[i + 2]->world[0], a[2]->world[0]);
            b[i + 2]->world[3][0] = v[0] + p[i + 2][0];
            b[i + 2]->world[3][1] = v[1] + p[i + 2][1];
            b[i + 2]->world[3][2] = v[2] + p[i + 2][2];
            if (Capsule_TouchSphere(b[i + 2]->world[3], &m1, v, 1.0f)) {
                b[i + 2]->world[3][0] = v[0];
                b[i + 2]->world[3][1] = v[1];
                b[i + 2]->world[3][2] = v[2];
            }
        }
    }
}
#endif
