#ifdef UPSTREAM_F2_PORT
/* FILE 2 ONLY | include > caterpillar_long_crawl_f2.h */
#ifndef CATERPILLAR_LONG_CRAWL_F2_H
#define CATERPILLAR_LONG_CRAWL_F2_H

#include "common.h"
#include "thing.h"
#include "actor_f2.h"
#include "thanatos_door.h"  /* tick_actor_animation_tracks_candidate as an int */

/* The caterpillar's own values, at the end of an enemy. */
typedef struct {
    u8 unk0[0xD30];
    Vec3 nearNodePos;       /* 0xD30: the route node it goes back to */
    u8 unkD3C[0xD55 - 0xD3C];
    u8 unkD55;              /* 0xD55 */
    u8 unkD56[0xD67 - 0xD56];
    u8 unkD67;              /* 0xD67 */
    u8 unkD68;
    u8 unkD69;              /* 0xD69 */
    u8 unkD6A[2];
    u16 turnStep;           /* 0xD6C: how far it turns a frame */
    s16 unkD6E;             /* 0xD6E: frames until it looks for a target again */
    s16 framesInView;       /* 0xD70: how long its target has been before it */
    s16 unkD72;             /* 0xD72 */
    s16 chaseTime;          /* 0xD74: how long it has gone after its target */
    s16 unkD76;             /* 0xD76 */
    s16 unkD78;             /* 0xD78 */
    s16 healed;             /* 0xD7A: the health it has got back */
    s16 unkD7C;             /* 0xD7C */
    s16 unkD7E;             /* 0xD7E */
    s16 unkD80;             /* 0xD80 */
    u8 unkD82;              /* 0xD82 */
    u8 unkD83;              /* 0xD83 */
    u8 unkD84;              /* 0xD84 */
    u8 unkD85;              /* 0xD85 */
    u8 unkD86;
    s8 unkD87;              /* 0xD87 */
    s8 unkD88;              /* 0xD88 */
    s8 unkD89;              /* 0xD89 */
    s8 unkD8A;              /* 0xD8A */
} CrawlState;

extern u8 gFrameStep;
extern Thing *gCaterpillarTarget;     /* its target */
extern s8 D_24B1DC;         /* its route's group */
extern f32 D_24B1EC;        /* how far its goal is: x */
extern f32 D_24B1E8;        /* z */
extern f32 gCaterpillarGoalDistance;        /* both */
extern s16 gCaterpillarWaits[4];
extern s16 gCaterpillarCrawlMotion[];

void Caterpillar_SetMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 func_0069F940(ActorF2 *a, s32 kind);
s32 Caterpillar_IsRoomOwner(Thing *t);
s32 Caterpillar_SetGoalToNearestNode(ActorF2 *a, s32 node);
void Caterpillar_ChooseNextF2(ActorF2 *a, s32 x);
s32 Thing_IsInView(void *t, f32 *to, u32 range);
s16 func_00613E30(Thing *t, void *goal, s16 step, u16 view, s8 b);
s8 Nav_NeighbourToward(f32 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
f32 Math_SafeSqrt(f32 x);

#endif

#else
#define Enemy_TurnTowardPosF2 func_00613E30
/* FILE 2 ONLY | include > caterpillar_long_crawl_f2.h */
#ifndef CATERPILLAR_LONG_CRAWL_F2_H
#define CATERPILLAR_LONG_CRAWL_F2_H

/* The giant caterpillar (enemy type 10): crawling from node to node of its route. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"
#include "gamedecl.h"

#include "common.h"
#include "thing.h"
#include "actor_f2.h"
#include "thanatos_door.h"  /* tick_actor_animation_tracks_candidate as an int */

/* The caterpillar's own values, at the end of an enemy. */
typedef struct {
    u8 unk0[0xD30];
    Vec3 nearNodePos;       /* 0xD30: the route node it goes back to */
    u8 unkD3C[0xD6C - 0xD3C];
    u16 turnStep;           /* 0xD6C: how far it turns a frame */
    u8 unkD6E[2];
    s16 framesInView;       /* 0xD70: how long its target has been before it */
    u8 unkD72[0xD7A - 0xD72];
    s16 healed;             /* 0xD7A: the health it has got back */
    u8 unkD7C[0xD83 - 0xD7C];
    u8 unkD83;              /* 0xD83 */
    u8 unkD84[0xD8A - 0xD84];
    s8 unkD8A;              /* 0xD8A */
} CrawlState;

extern u8 gFrameStep;
extern Thing *D_0024B1F4;     /* its target */
extern s8 D_24B1DC;         /* its route's group */
extern f32 D_24B1EC;        /* how far its goal is: x */
extern f32 D_24B1E8;        /* z */
extern f32 D_0024B1E4;        /* both */
extern s16 D_00249FD0[4];
extern s16 D_0073C530[];

void Caterpillar_SetMotion(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 func_0069F940(ActorF2 *a, s32 kind);
s32 Caterpillar_IsRoomOwner(Thing *t);
s32 Caterpillar_SetGoalToNearestNode(ActorF2 *a, s32 node);
void func_0069E9E0(ActorF2 *a, s32 x);
s16 func_00613E30(Thing *t, void *goal, s16 step, u16 view, s8 b);
s8 Nav_NeighbourToward(f32 *route, f32 *pos, s8 from, s32 a, s8 group, s16 ang);
f32 Math_SafeSqrt(f32 x);

#endif

#endif
