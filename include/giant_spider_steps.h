#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > giant_spider_steps.h */
#ifndef GIANT_SPIDER_STEPS_H
#define GIANT_SPIDER_STEPS_H

/* The giant spider actions and the steps they dispatch. */
#include "enemy_step.h"

/* Actions. */
void GiantSpider_Move(Thing *t);
void GiantSpider_Attack(Thing *t);
void GiantSpider_Hurt(Thing *t);
void GiantSpider_Down(Thing *t);

/* Moving on a surface. */
void GiantSpider_IdleStep(Thing *t);
void GiantSpider_WalkAboutStep(Thing *t);
void GiantSpider_TurnInPlaceStep(Thing *t);
void GiantSpider_StandStep(Thing *t);
void GiantSpider_ChaseStep(Thing *t);
void GiantSpider_TurnToTargetStep(Thing *t);
void GiantSpider_DropToFloor(Thing *t);
void GiantSpider_TurnOntoSurface(Thing *t);
void GiantSpider_SlideBackStep(Thing *t);

/* Attacking. */
void GiantSpider_SpitStep(Thing *t);
void GiantSpider_LeapAtTargetStep(Thing *t);
void GiantSpider_SpitSlowStep(Thing *t);
void GiantSpider_BiteStep(Thing *t);

/* Falling and getting up. */
void GiantSpider_FallDownStep(Thing *t);
void GiantSpider_GetUpStep(Thing *t);
void GiantSpider_DieStep(Thing *t);
void GiantSpider_StaggerStep(Thing *t);
void GiantSpider_GetUpOtherSideStep(Thing *t);
void GiantSpider_DieOtherSideStep(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void GiantSpider_Init(Thing *t);
#else

/* Actions. */
void GiantSpider_StartF2();
#endif

/* Hurt. */
void GiantSpider_Flinch(Thing *t);
void GiantSpider_JumpOffSurfaceStep(Thing *t);
void GiantSpider_Drop(Thing *t);

#endif

#else
#ifndef GIANT_SPIDER_STEPS_H
#define GIANT_SPIDER_STEPS_H

/* The giant spider actions and the steps they dispatch. */
#include "enemy_step.h"

/* Actions. */
void GiantSpider_Move(Thing *t);
void GiantSpider_Attack(Thing *t);
void GiantSpider_Hurt(Thing *t);
void GiantSpider_Down(Thing *t);

/* Moving on a surface. */
void GiantSpider_IdleStep(Thing *t);
void GiantSpider_WalkAboutStep(Thing *t);
void GiantSpider_TurnInPlaceStep(Thing *t);
void GiantSpider_StandStep(Thing *t);
void GiantSpider_ChaseStep(Thing *t);
void GiantSpider_TurnToTargetStep(Thing *t);
void GiantSpider_DropToFloor(Thing *t);
void GiantSpider_TurnOntoSurface(Thing *t);
void GiantSpider_SlideBackStep(Thing *t);

/* Attacking. */
void GiantSpider_SpitStep(Thing *t);
void GiantSpider_LeapAtTargetStep(Thing *t);
void GiantSpider_SpitSlowStep(Thing *t);
void GiantSpider_BiteStep(Thing *t);

/* Falling and getting up. */
void GiantSpider_FallDownStep(Thing *t);
void GiantSpider_GetUpStep(Thing *t);
void GiantSpider_DieStep(Thing *t);
void GiantSpider_StaggerStep(Thing *t);
void GiantSpider_GetUpOtherSideStep(Thing *t);
void GiantSpider_DieOtherSideStep(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void GiantSpider_Init(Thing *t);
#else

/* Actions. */
void func_006ACEC0(Thing *t);
#endif

/* Hurt. */
void GiantSpider_Flinch(Thing *t);
void GiantSpider_JumpOffSurfaceStep(Thing *t);
void GiantSpider_Drop(Thing *t);

#endif

#endif
