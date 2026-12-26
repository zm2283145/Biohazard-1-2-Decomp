/* FILE 2 ONLY | include > alpha_hunter_knock_back_step_f2.h */
#ifndef ALPHA_HUNTER_KNOCK_BACK_STEP_F2_H
#define ALPHA_HUNTER_KNOCK_BACK_STEP_F2_H

#include "common.h"
#include "thing.h"
#include "object.h"
#include "actor_f2.h"
#include "row_views_f2.h"

/* Four frames. */
typedef struct {
    f32 at[4];
} FourFrames;

extern FourFrames D_0071CF30;
extern EnemyRowByte D_0071A074[];

void AlphaHunter_ChangeMotionF2();
void AlphaHunter_ChangeAction();
void Effect_Spawn41AtBone(Actor *, s32, f32);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *, f32);
void AlphaHunter_LeanWithFloor(Thing *o, s8 a, s32 b);

void AlphaHunter_KnockBackStepF2(ActorF2 *o);

#endif
