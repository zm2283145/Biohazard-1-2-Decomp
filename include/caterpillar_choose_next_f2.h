/* FILE 2 ONLY | include > caterpillar_choose_next_f2.h */
#ifndef CATERPILLAR_CHOOSE_NEXT_F2_H
#define CATERPILLAR_CHOOSE_NEXT_F2_H

#include "common.h"
#include "object.h"
#include "actor_f2.h"
#include "row_views_f2.h"

/* A caterpillar, as far as its timer. */
typedef struct {
    u8 unk0[0xD6E];
    s16 unkD6E;
} CaterpillarWait;

extern s32 D_249FA0[4], D_249FA8[4];
extern FourFloats **D_007350C4[];
extern ActorF2 *D_0024B1F4;
extern u8 D_0024B1F8;

s32 Caterpillar_IsRoomOwner();
s32 Caterpillar_SetGoalToNearestNode();
s32 Caterpillar_TryCloseAttack();
s32 Caterpillar_FindPlayerToCatch();
s8 tick_actor_animation_tracks_candidate(DrawObjFull *, f32);
u16 random_number(s32 n);
s32 Enemy_GetSideInView(ActorF2 *a, ActorF2 *p, s32 mask, s32 id, f32 range);
void Caterpillar_ChoosePatternMove();

void Caterpillar_ChooseNextF2(ActorF2 *o, s32 how);

#endif
