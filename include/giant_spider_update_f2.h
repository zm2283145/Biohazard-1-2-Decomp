#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > giant_spider_update_f2.h */
#ifndef GIANT_SPIDER_UPDATE_F2_H
#define GIANT_SPIDER_UPDATE_F2_H

#include "common.h"
#include "vu0.h"
#include "actor_f2.h"
#include "row_views_f2.h"

typedef struct {
    u8 unk0[0xBBB];
    u8 surface;         /* 0xBBB */
    u8 unkBBC[0xD18 - 0xBBC];
    Vec3 normal;        /* 0xD18 */
    Vec3 contact;       /* 0xD24 */
    f32 quat[4];        /* 0xD30 */
    f32 ceiling;        /* 0xD40 */
    f32 floor;          /* 0xD44 */
} SpiderSurface;

extern f32 D_0047092C[];
extern void (*D_0073E030[])(ActorF2 *o);
extern u8 D_0073E0B8[];
extern Row4 *D_0073E250[];
extern Row4 *D_0073E254[];

f32 Enemy_MeasureTargetDistance();
s16 GiantSpider_GetYawToPoint();
void Enemy_DecayKnockDown();
u8 GiantSpider_TakeHit();
void GiantSpider_SetStepTimers();
void Enemy_SendChangedMessage();
void GiantSpider_ApplyMotionMovement();
void Spider_TiltToFloor();
void Enemy_AddToHittableList();
void Enemy_RunKnockbacks();
void GiantSpider_TurnOntoWall();
void GiantSpider_FollowSurfaceEdge();
void GiantSpider_ApplyMovement();
void *memset(void *, int, u32);

void GiantSpider_UpdateF2(ActorF2 *o);

#endif
#endif
