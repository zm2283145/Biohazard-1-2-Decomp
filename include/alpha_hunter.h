#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > alpha_hunter.h */
#ifndef ALPHA_HUNTER_H
#define ALPHA_HUNTER_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* The alpha hunter's steps that other files of the hunter call. In File 2 a few of these have their own copy under a
   name ending in F2. */
void AlphaHunter_StartIdleOrRoam(Thing *t);
void AlphaHunter_ChooseNextAction(Thing *t);
void AlphaHunter_ChangeAction(Thing *t, s32 act, s32 step);
void AlphaHunter_StartChase(Thing *t);
void AlphaHunter_IdleWatchForTarget(Thing *t);
void AlphaHunter_AimBodyAtTarget(Thing *t, s32 aim);
void AlphaHunter_SetStepTimers(Thing *t);

/* Looks for a wall within reach of the hunter at a yaw offset from its heading. When it finds one it gives the wall's
   normal and the point hit and returns 1. */
s32 AlphaHunter_ProbeForWall(DrawObjFull *o, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach);

#endif

#else
#ifndef ALPHA_HUNTER_H
#define ALPHA_HUNTER_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* The alpha hunter's steps that other files of the hunter call. In File 2 a few of these have their own copy under a
   name ending in F2. */
void AlphaHunter_StartIdleOrRoam(Thing *t);
void AlphaHunter_ChooseNextAction(Thing *t);
void AlphaHunter_ChangeAction(Thing *t, s32 act, s32 step);
void AlphaHunter_StartChase(Thing *t);
void AlphaHunter_IdleWatchForTarget(Thing *t);
void AlphaHunter_AimBodyAtTarget(Thing *t, s32 aim);
void AlphaHunter_SetStepTimers(Thing *t);

/* Looks for a wall within reach of the hunter at a yaw offset from its heading. When it finds one it gives the wall's
   normal and the point hit and returns 1. */
s32 AlphaHunter_ProbeForWall(DrawObjFull *o, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach);

#endif

#endif
