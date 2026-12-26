#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > giant_spider.h */
#ifndef GIANT_SPIDER_H
#define GIANT_SPIDER_H

#include "common.h"
#include "enemy_hit.h"
#include "gamedecl.h"
#include "motionm.h"

typedef struct {
    Vec3 v[4];
} SpiderTraces;

typedef struct {
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    u8 pad0[0xCF0];
#else
    u8 pad0[0xCD8];
#endif
    u8 hitSlots[0x28];  /* 0xCD8 / 0xCF0: two 20-byte knockback slots */
} SpiderKnocks;

extern f32 kTinyX;
extern u8 D_0023B0E0[8];
extern SpiderTraces D_006FD190;
extern SpiderTraces D_006FD1C0;
extern Vec3 D_006FD1F0;
extern Vec3 D_006FD200;

f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2);
void GiantSpider_StartDownAfterHit(Thing *t);
void GiantSpider_StartHitReaction(Thing *t);

s16 Spider_TraceNearestWall(Enemy *t, Vec3 *outNormal, Vec3 *outHit);
s32 Spider_TakeHit(Thing *t);
void Spider_TiltToFloor(Thing *t);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > giant_spider.h */
#ifndef GIANT_SPIDER_H
#define GIANT_SPIDER_H

#include "common.h"
#include "enemy_hit.h"
#include "gamedecl.h"
#include "motionm.h"

typedef struct {
    Vec3 v[4];
} SpiderTraces;

typedef struct {
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    u8 pad0[0xCF0];
#else
    u8 pad0[0xCD8];
#endif
    u8 hitSlots[0x28];  /* 0xCD8 / 0xCF0: two 20-byte knockback slots */
} SpiderKnocks;

extern f32 kTinyX;
extern u8 D_0023B0E0[8];
extern SpiderTraces D_006FD190;
extern SpiderTraces D_006FD1C0;
extern Vec3 D_006FD1F0;
extern Vec3 D_006FD200;

f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2);
void GiantSpider_StartDownAfterHit(Thing *t);
void GiantSpider_StartHitReaction(Thing *t);

s16 Spider_TraceNearestWall(Enemy *t, Vec3 *outNormal, Vec3 *outHit);
s32 Spider_TakeHit(Thing *t);
void Spider_TiltToFloor(Thing *t);

#endif

#else
#ifndef GIANT_SPIDER_H
#define GIANT_SPIDER_H

#include "common.h"
#include "ver.h"
#include "enemy_hit.h"
#include "gamedecl.h"
#include "motionm.h"

typedef struct {
    Vec3 v[4];
} SpiderTraces;

typedef struct {
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    u8 pad0[VER(0xCF0, 0xCF0)];
#else
    u8 pad0[VER(0xCD8, 0xCD8)];
#endif
    u8 hitSlots[0x28];  /* 0xCD8 / 0xCF0: two 20-byte knockback slots */
} SpiderKnocks;

extern f32 kTinyX;
extern u8 D_0023B0E0[8];
extern SpiderTraces D_006FD190;
extern SpiderTraces D_006FD1C0;
extern Vec3 D_006FD1F0;
extern Vec3 D_006FD200;

f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2);
void GiantSpider_StartDownAfterHit(Thing *t);
void GiantSpider_StartHitReaction(Thing *t);

s16 Spider_TraceNearestWall(Enemy *t, Vec3 *outNormal, Vec3 *outHit);
s32 Spider_TakeHit(Thing *t);
void Spider_TiltToFloor(Thing *t);

#endif

#endif
