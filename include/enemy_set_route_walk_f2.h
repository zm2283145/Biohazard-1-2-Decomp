/* FILE 2 ONLY | include > enemy_set_route_walk_f2.h */
#ifndef ENEMY_SET_ROUTE_WALK_F2_H
#define ENEMY_SET_ROUTE_WALK_F2_H

#include "common.h"
#include "enemy_set_route_steps_f2.h"
#include "options.h"

/* An enemy set, as far as its place on its route. */
typedef struct {
    u8 b0;              /* 0x00 */
    u8 unk1[0x1F];
    u8 unk20;
    u8 p21;             /* 0x21 */
    u8 room;            /* 0x22 */
    u8 unk23[0xB];
    u8 active;          /* 0x2E */
    u8 unk2F[0x11];
    u8 at;              /* 0x40 */
    u8 unk41[4];
    u8 flags45;         /* 0x45 */
} RouteSet;

extern u32 gEventFlags[];
extern s8 D_4912C8[];
extern u8 gOptionsHalfRate[];

s32 EnemySet_WalkFixedRoute(void *who, RouteStepWork *w);

#endif
