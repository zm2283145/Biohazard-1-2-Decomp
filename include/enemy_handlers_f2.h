#ifdef UPSTREAM_F2_PORT
/* FILE 2 ONLY | include > enemy_handlers_f2.h */
#ifndef ENEMY_HANDLERS_F2_H
#define ENEMY_HANDLERS_F2_H

#include "enemy_kind_handlers.h"
#include "object.h"
#include "savedtarget.h"
#include "actor_f2.h"
#include "actord.h"

/* Checks whether this enemy can slide to the pose the other machine sent. */
s32 Licker_CheckSavedPose(ActorF2 *o);
s32 update_saved_target_band(SavedTargetThing *o);
s32 Dog_CheckSavedPose(SavedTargetThing *t);
s32 Enemy_ZeroHandlerC(Thing *t);
s32 Crow_CheckSavedPose(DrawObjFull *o);
s32 GiantSpider_CheckSavedPose(Thing *t);
s32 Enemy16_CheckSavedPose(SavedTargetThing *t);
s32 func_0065B580(Thing *t);
s32 QueenLeech_CanGlideToSavedPlace(Thing *t);
s32 GammaHunter_CheckSavedPose(SavedTargetThing *t);
s32 GMutant_CanGlideToSentPose(SavedTargetThing *t);
s32 Enemy30_CheckSavedPose(SavedTargetThing *t);
s32 Enemy32_CheckSavedPose(SavedTargetThing *t);
s32 Caterpillar_MeasureSavedPoseDistance(SavedTargetThing *t);
s32 func_00630ED0(ActorD *a);
s32 func_00708C60(ActorF2 *a);
s32 func_006D5740(ActorF2 *a);
s32 func_007100D0(Thing *t);
s32 func_005E9B10(ActorD *a);
s32 TentacleTip_CheckSavedPose(Thing *t);

/* Starts the slide selected for this enemy type. */
void Licker_EnterStepF(ActorF2 *a);
void func_006883F0(ActorF2 *a);
void Dog_EnterStep8(ActorF2 *a);
void Enemy_EmptyHandlerD(Thing *t);
void Crow_EnterStepD(ActorF2 *a);
void GiantSpider_EnterStep8(ActorF2 *a);
void Enemy16_EnterStep7(ActorF2 *a);
void func_0065B640(ActorF2 *a);
void QueenLeech_StartGlide(ActorF2 *a);
void GammaHunter_EnterStep7(ActorF2 *a);
void GMutant_StartGlide(Thing *t);
void Enemy30_EnterStep8(ActorF2 *a);
void Enemy32_EnterStep12(ActorF2 *a);
void Caterpillar_StartGlide(ActorF2 *a);
void func_00630FE0(ActorF2 *a);
void func_00708D80(ActorF2 *a);
void enter_actor_6f18a0_primary_four_or_seven(Thing *t);
void func_00710190(ActorF2 *a);
void Enemy45_StartSlideToSavedPlace(ActorF2 *a);
void TentacleTip_EnterStep7(ActorF2 *a);

#endif

#else
#ifndef ENEMY_HANDLERS_F2_H
#define ENEMY_HANDLERS_F2_H

#include "enemy_kind_handlers.h"
#include "object.h"
#include "savedtarget.h"
#include "actor_f2.h"
#include "actord.h"

/* Checks whether this enemy can slide to the pose the other machine sent. */
s32 Licker_CheckSavedPose(ActorF2 *o);
s32 update_saved_target_band(SavedTargetThing *o);
s32 Dog_CheckSavedPose(SavedTargetThing *t);
s32 Enemy_ZeroHandlerC(Thing *t);
s32 Crow_CheckSavedPose(DrawObjFull *o);
s32 GiantSpider_CheckSavedPose(Thing *t);
s32 Enemy16_CheckSavedPose(SavedTargetThing *t);
s32 func_0065B580(Thing *t);
s32 QueenLeech_CanGlideToSavedPlace(Thing *t);
s32 GammaHunter_CheckSavedPose(SavedTargetThing *t);
s32 GMutant_CanGlideToSentPose(SavedTargetThing *t);
s32 Enemy30_CheckSavedPose(SavedTargetThing *t);
s32 Enemy32_CheckSavedPose(SavedTargetThing *t);
s32 Caterpillar_MeasureSavedPoseDistance(SavedTargetThing *t);
s32 func_00630ED0(ActorD *a);
s32 func_00708C60(ActorF2 *a);
s32 func_006D5740(ActorF2 *a);
s32 func_007100D0(Thing *t);
s32 func_005E9B10(ActorD *a);
s32 TentacleTip_CheckSavedPose(Thing *t);

/* Starts the slide selected for this enemy type. */
void Licker_EnterStepF(ActorF2 *a);
void func_006883F0(ActorF2 *a);
void Dog_EnterStep8(ActorF2 *a);
void Enemy_EmptyHandlerD(Thing *t);
void Crow_EnterStepD(ActorF2 *a);
void GiantSpider_EnterStep8(ActorF2 *a);
void Enemy16_EnterStep7(ActorF2 *a);
void func_0065B640(ActorF2 *a);
void QueenLeech_StartGlide(ActorF2 *a);
void GammaHunter_EnterStep7(ActorF2 *a);
void GMutant_StartGlide(Thing *t);
void Enemy30_EnterStep8(ActorF2 *a);
void Enemy32_EnterStep12(ActorF2 *a);
void Caterpillar_StartGlide(ActorF2 *a);
void func_00630FE0(ActorF2 *a);
void func_00708D80(ActorF2 *a);
void enter_actor_6f18a0_primary_four_or_seven(Thing *t);
void func_00710190(ActorF2 *a);
void Enemy45_StartSlideToSavedPlace(ActorF2 *a);
void TentacleTip_EnterStep7(ActorF2 *a);

#endif

#endif
