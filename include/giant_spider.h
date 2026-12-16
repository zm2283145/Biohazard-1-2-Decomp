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

extern f32 D_00239CE4;
extern u8 D_0023B0E0[8];
extern SpiderTraces D_006FD190;
extern SpiderTraces D_006FD1C0;
extern Vec3 D_006FD1F0;
extern Vec3 D_006FD200;

f32 flvecCalcDistance(const void *lpvec1, const void *lpvec2);
void select_actor_6d_classified_response_state_from_alignment_and_health_candidate(Thing *t);
void select_actor_6d_unclassified_response_state_with_health_fallback_candidate(Thing *t);

s16 Spider_TraceNearestWall(Enemy *t, Vec3 *outNormal, Vec3 *outHit);
s32 Spider_TakeHit(Thing *t);
void Spider_TiltToFloor(Thing *t);

#endif
