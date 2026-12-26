#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > licker_edge_f1.h */
#ifndef LICKER_EDGE_F1_H
#define LICKER_EDGE_F1_H

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} LickerEdgeVec3;

typedef struct {
    u8 pad0[0xC0];
    LickerEdgeVec3 vel;     /* 0xC0 */
    u8 padCC[0x454];
    s16 motion;             /* 0x520 */
    u8 pad522[ENM(0xD00) - 0x522];
    LickerEdgeVec3 refVec;  /* 0xD00 */
    LickerEdgeVec3 contact; /* 0xD0C */
    f32 alignQuat[4];       /* 0xD18 */
    f32 upperHeight;        /* 0xD28 */
    f32 lowerHeight;        /* 0xD2C */
    s16 savedMotion;        /* 0xD30 */
} LickerEdgeView;

extern f32 D_00239E30;
s32 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void Enemy_ForgetTargets(Thing *t);

#endif

#else
#ifndef LICKER_EDGE_F1_H
#define LICKER_EDGE_F1_H

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} LickerEdgeVec3;

typedef struct {
    u8 pad0[0xC0];
    LickerEdgeVec3 vel;     /* 0xC0 */
    u8 padCC[0x454];
    s16 motion;             /* 0x520 */
    u8 pad522[ENM(0xD00) - 0x522];
    LickerEdgeVec3 refVec;  /* 0xD00 */
    LickerEdgeVec3 contact; /* 0xD0C */
    f32 alignQuat[4];       /* 0xD18 */
    f32 upperHeight;        /* 0xD28 */
    f32 lowerHeight;        /* 0xD2C */
    s16 savedMotion;        /* 0xD30 */
} LickerEdgeView;

extern f32 D_00239E30;
s32 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void Enemy_ForgetTargets(Thing *t);
void Licker_FollowSurfaceEdge(Thing *t);

#endif

#endif
