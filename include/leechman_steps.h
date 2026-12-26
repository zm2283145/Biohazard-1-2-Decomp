#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > leechman_steps.h */
#ifndef LEECHMAN_STEPS_H
#define LEECHMAN_STEPS_H

/* The leechman actions and the steps they dispatch. */
#include "enemy_step.h"
#include "leechman.h"

/* Actions. */
void Leechman_Init(Thing *t);
void Leechman_Attack(Thing *t);
void Leechman_Hurt(Thing *t);
void Leechman_Down(Thing *t);
void Leechman_Hidden(Thing *t);

/* Movement. */
void Leechman_IdleStep(Thing *t);
void Leechman_ListenStep(Thing *t);
void Leechman_TurnWhileIdleStep(DrawObjFull *o);
void Leechman_WalkAlongRouteStep(Thing *t);
void Leechman_WaitStep(Thing *t);
void Leechman_TurnInPlaceStep(Thing *t);
void Leechman_LungeStep(Thing *t);
void Leechman_TakeItemStep(Thing *t);
void Leechman_LeaveRoomStep(DrawObjFull *o);
void Leechman_GlideStep(Thing *t);

/* Attacks. */
void Leechman_GrabAttackStep(DrawObjFull *o);
void Leechman_GrabMotion15(Thing *t);
void Leechman_GrabMotion19(Thing *t);

/* Down. */
void Leechman_LieDownStep(Thing *t);
void Leechman_GetUpStep(Thing *o);
void Leechman_LieStillStep(Thing *t);
void Leechman_GetUpAfterLieStillStep(Thing *o);
void Leechman_HoldTurnedStep(Thing *o);
void Leechman_PlayTurnedMotionStep(Thing *o);
void Leechman_HoldTurnedOtherWayStep(Thing *o);
void Leechman_PlayTurnedOtherWayMotionStep(Thing *o);

/* Hidden. */
void Leechman_StayHidden(Thing *t);
void Leechman_WaitToEmergeStep(Thing *o);
void Leechman_EmergeAtSpawnPoint(Thing *t);
void Leechman_HideForAWhileStep(Thing *t);

#endif

#else
#ifndef LEECHMAN_STEPS_H
#define LEECHMAN_STEPS_H

/* The leechman actions and the steps they dispatch. */
#include "enemy_step.h"
#include "leechman.h"

/* Actions. */
void Leechman_Init(Thing *t);
void Leechman_Attack(Thing *t);
void Leechman_Hurt(Thing *t);
void Leechman_Down(Thing *t);
void Leechman_Hidden(Thing *t);

/* Movement. */
void Leechman_IdleStep(Thing *t);
void Leechman_ListenStep(Thing *t);
void Leechman_TurnWhileIdleStep(DrawObjFull *o);
void Leechman_WalkAlongRouteStep(Thing *t);
void Leechman_WaitStep(Thing *t);
void Leechman_TurnInPlaceStep(Thing *t);
void Leechman_LungeStep(Thing *t);
void Leechman_TakeItemStep(Thing *t);
void Leechman_LeaveRoomStep(DrawObjFull *o);
void Leechman_GlideStep(Thing *t);

/* Attacks. */
void Leechman_GrabAttackStep(DrawObjFull *o);
void Leechman_GrabMotion15(Thing *t);
void Leechman_GrabMotion19(Thing *t);

/* Down. */
void Leechman_LieDownStep(Thing *t);
void Leechman_GetUpStep(Thing *o);
void Leechman_LieStillStep(Thing *t);
void Leechman_GetUpAfterLieStillStep(Thing *o);
void Leechman_HoldTurnedStep(Thing *o);
void Leechman_PlayTurnedMotionStep(Thing *o);
void Leechman_HoldTurnedOtherWayStep(Thing *o);
void Leechman_PlayTurnedOtherWayMotionStep(Thing *o);

/* Hidden. */
void Leechman_StayHidden(Thing *t);
void Leechman_WaitToEmergeStep(Thing *o);
void Leechman_EmergeAtSpawnPoint(Thing *t);
void Leechman_HideForAWhileStep(Thing *t);

#endif

#endif
