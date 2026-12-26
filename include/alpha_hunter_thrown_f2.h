#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > alpha_hunter_thrown_f2.h */
#ifndef ALPHA_HUNTER_THROWN_F2_H
#define ALPHA_HUNTER_THROWN_F2_H

#include "common.h"
#include "vu0.h"
#include "actor_f2.h"
#include "object.h"
#include "thing.h"
#include "actor.h"
#include "row_views_f2.h"

typedef struct {
    u8 unk0[4];
    Row4 *pose;
} HunterPoseRows;

extern HunterPoseRows *gHunterPoseSources[];
extern Row4 D_0071CF40;
extern EnemyRowByte D_0071A074[];

s16 Enemy_BearingFromTarget();
void AlphaHunter_ChangeMotionF2();
s8 Actor_AdvanceMotionTracks(DrawObjFull *, f32);
f32 Coll_GetFloorHeight();
void AlphaHunter_ChangeAction();
void Effect_Spawn41AtBone(Actor *, s32, f32);
void AlphaHunter_LeanWithFloor();

void AlphaHunter_StepThrown(ActorF2 *o);

#endif
#endif
