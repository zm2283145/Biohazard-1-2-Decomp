/* FILE 2 ONLY | include > npc_fixed_route_f2.h */
#ifndef NPC_FIXED_ROUTE_F2_H
#define NPC_FIXED_ROUTE_F2_H

/* What the walk along six fixed points uses. */

#include "common.h"

extern Vec3 D_0074ED50[6];      /* the points it walks to */

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
u16 get_yaw_between_points();
f32 flAbs(f32 x);

/* An NPC, as far as its wait at a point. */
typedef struct {
    u8 unk0[0xFD8];
    s16 wait;           /* 0xFD8 */
} WaitingNpc;

#endif
