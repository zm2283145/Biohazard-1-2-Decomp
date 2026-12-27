#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > giant_bee_steps.h */
#ifndef GIANT_BEE_STEPS_H
#define GIANT_BEE_STEPS_H

/* The giant bee actions and the steps they dispatch. */
#include "enemy_step.h"
#include "giant_bee.h"

/* Actions. */
void GiantBee_Move(Thing *t);
void GiantBee_Attack(Thing *t);
void GiantBee_Hurt(Thing *t);
void GiantBee_Down(Thing *t);
void GiantBee_Hidden(Thing *t);
void GiantBee_Respawned(Thing *t);

/* Moving. */
void GiantBee_IdleStep(Thing *t);
void GiantBee_WalkAboutStep(Thing *t);
void GiantBee_TakeOffStep(Thing *t);
void GiantBee_TakeOffFromWallStep(Thing *t);
void GiantBee_ChaseTarget(Thing *t);
void GiantBee_Descend(Thing *t);
void GiantBee_EmergeOntoWallStep(Thing *t);
void GiantBee_TurnInPlaceStep(Thing *t);
void GiantBee_WaitUnhittableStep(Thing *t);
void GiantBee_StandStep(Thing *t);
void GiantBee_DescendAndWatchStep(Thing *t);
void GiantBee_FlyToPointHeightStep(Thing *t);
void GiantBee_HoverNearPointStep(Thing *t);

/* After a hit. */
void GiantBee_FallAndLandStep(Thing *t);
void GiantBee_FallAndLandStepCopy(Thing *t);
void GiantBee_FlinchInAirStep(Thing *t);
void GiantBee_SinkToFloor(Thing *t);
void GiantBee_StaggerStep(Thing *t);
void GiantBee_FallFromWallStep(Thing *t);
void GiantBee_FallFromCeilingStep(Thing *t);
void GiantBee_DieOnFloorStep(Thing *t);

/* Hidden. */
void GiantBee_StayHidden(Thing *t);
void GiantBee_WaitToAppearStep(Thing *t);
void GiantBee_AppearOnWallNowStep(Thing *t);
void GiantBee_AppearOnWallStep(Thing *t);

#ifdef VERSION_F2

/* Actions. */
void GiantBee_Init(Thing *t);

/* Moving. */
void GiantBee_WanderInAir(Thing *t);

/* After a hit. */
void GiantBee_DieInAir(Thing *t);
#endif

/* Down. */
void GiantBee_FadeAwayStep(Thing *t);
void GiantBee_GetUpStep(Thing *t);
void GiantBee_Respawn(Thing *t);

#endif

#else
#ifndef GIANT_BEE_STEPS_H
#define GIANT_BEE_STEPS_H

/* The giant bee actions and the steps they dispatch. */
#include "enemy_step.h"
#include "giant_bee.h"

/* Actions. */
void GiantBee_Move(Thing *t);
void GiantBee_Attack(Thing *t);
void GiantBee_Hurt(Thing *t);
void GiantBee_Down(Thing *t);
void GiantBee_Hidden(Thing *t);
void GiantBee_Respawned(Thing *t);

/* Moving. */
void GiantBee_IdleStep(Thing *t);
void GiantBee_WalkAboutStep(Thing *t);
void GiantBee_TakeOffStep(Thing *t);
void GiantBee_TakeOffFromWallStep(Thing *t);
void GiantBee_ChaseTarget(Thing *t);
void GiantBee_Descend(Thing *t);
void GiantBee_EmergeOntoWallStep(Thing *t);
void GiantBee_TurnInPlaceStep(Thing *t);
void GiantBee_WaitUnhittableStep(Thing *t);
void GiantBee_StandStep(Thing *t);
void GiantBee_DescendAndWatchStep(Thing *t);
void GiantBee_FlyToPointHeightStep(Thing *t);
void GiantBee_HoverNearPointStep(Thing *t);

/* After a hit. */
void GiantBee_FallAndLandStep(Thing *t);
void GiantBee_FallAndLandStepCopy(Thing *t);
void GiantBee_FlinchInAirStep(Thing *t);
void GiantBee_SinkToFloor(Thing *t);
void GiantBee_StaggerStep(Thing *t);
void GiantBee_FallFromWallStep(Thing *t);
void GiantBee_FallFromCeilingStep(Thing *t);
void GiantBee_DieOnFloorStep(Thing *t);

/* Hidden. */
void GiantBee_StayHidden(Thing *t);
void GiantBee_WaitToAppearStep(Thing *t);
void GiantBee_AppearOnWallNowStep(Thing *t);
void GiantBee_AppearOnWallStep(Thing *t);

#ifdef VERSION_F2

/* Actions. */
void GiantBee_Init(Thing *t);

/* Moving. */
void GiantBee_WanderInAir(Thing *t);

/* After a hit. */
void GiantBee_DieInAir(Thing *t);
#endif

/* Down. */
void GiantBee_FadeAwayStep(Thing *t);
void GiantBee_GetUpStep(Thing *t);
void GiantBee_Respawn(Thing *t);

#endif

#endif
