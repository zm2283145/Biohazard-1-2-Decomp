#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > alpha_hunter_steps.h */
#ifndef ALPHA_HUNTER_STEPS_H
#define ALPHA_HUNTER_STEPS_H

/* The alpha hunter actions and the steps they dispatch. */
#include "enemy_step.h"
#include "alpha_hunter_actions.h"
#ifdef VERSION_F2
#include "actor_d_step.h"
#include "actorm.h"
#endif

/* Movement. */
void AlphaHunter_BackAwayStep(Thing *t);
void AlphaHunter_PlayMotion6ThenChoose(Thing *t);
void AlphaHunter_WaitAndWatch(Thing *t);

/* After a hit. */
void AlphaHunter_StaggerFromHit(Thing *t);
void AlphaHunter_FallAfterHit(Thing *t);
void AlphaHunter_RecoilThenRecoverOrDie(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void AlphaHunter_Init(Thing *t);
void AlphaHunter_RunMoveAction(Thing *t);
void AlphaHunter_RunAttackAction(Thing *t);
void AlphaHunter_RunHurtAction(Thing *t);
void AlphaHunter_RunDownAction(Thing *t);
void AlphaHunter_RunHiddenAction(Thing *t);
void AlphaHunter_UnusedAction(void);
void AlphaHunter_RunEntranceAction(Thing *t);
void AlphaHunter_RunResetAction(Thing *t);

/* Movement. */
void AlphaHunter_Idle(Thing *t);
void AlphaHunter_Roam(Thing *t);
void AlphaHunter_StandAndAim(Thing *t);
void AlphaHunter_ChaseTarget(Thing *t);
void AlphaHunter_ApproachTarget(Thing *t);
void AlphaHunter_RunAfterTarget(Thing *t);
void AlphaHunter_HopForward(Thing *t);
void AlphaHunter_TurnInPlaceStep(Thing *t);

/* Turning. */
void AlphaHunter_AttackWeakTarget(Thing *t);
void AlphaHunter_TurnAroundStep1(Thing *t);
void AlphaHunter_TrackingAttack(Thing *t);
void AlphaHunter_TurnAroundStep3(Thing *t);
void AlphaHunter_TurnAroundStep5(Thing *t);

/* After a hit. */
void AlphaHunter_Flinch(Thing *t);
void AlphaHunter_RecoverFromHit(Thing *t);
void AlphaHunter_HopFromHit(Thing *t);
void AlphaHunter_KnockedDown(Thing *t);
void AlphaHunter_FallAfterStrongHit(Thing *t);
void AlphaHunter_HopFromHitThenKnockDown(Thing *t);
void AlphaHunter_ResumeChase(void *t);

/* Down. */
void AlphaHunter_LieDownPosture2(Thing *t);
void AlphaHunter_GetUpPosture2(Thing *t);
void AlphaHunter_LieDownPosture1(Thing *t);
void AlphaHunter_GetUpPosture1(Thing *t);
void AlphaHunter_FadeOutAndRelocate(Thing *t);

/* Hidden. */
void AlphaHunter_Hide(Thing *t);
void AlphaHunter_AppearAfterDelay(Thing *t);
void AlphaHunter_WaitForEventFlag(Thing *t);

/* Entering the room. */
void AlphaHunter_StepDoor(Thing *t);
void AlphaHunter_AppearAtStoredPlace(Thing *t);
void AlphaHunter_EntranceStep2(void);
void AlphaHunter_StepLinkedDoor(Thing *t);
#else

/* Actions. */
void AlphaHunter_InitF2(Thing *t);
void AlphaHunter_RunMoveActionF2(Thing *t);
void AlphaHunter_RunTurnActionF2(ActorD *a);
void AlphaHunter_RunHurtActionF2(ActorD *a);
void AlphaHunter_RunDownActionF2(ActorD *a);
void AlphaHunter_RunHiddenActionF2(ActorD *a);
void AlphaHunter_UnusedActionF2(void);
void AlphaHunter_RunEntryAction(Thing *t);
void AlphaHunter_RunResetActionF2(ActorD *a);

/* Movement. */
void AlphaHunter_IdleF2(Thing *t);
void AlphaHunter_Roam(ActorD *a);
void AlphaHunter_StandAndAimF2(ActorD *a);
void AlphaHunter_ChaseTarget(Thing *t);
void AlphaHunter_ApproachTarget(Thing *t);
void AlphaHunter_RunAfterTargetF2(Thing *t);
void AlphaHunter_HopForward(Thing *t);
void AlphaHunter_BackHop(Thing *t);

/* Attacking. */
void AlphaHunter_TurnAroundStep0F2(ActorD *a);
void AlphaHunter_TurnAroundStep1(ActorD *a);
void AlphaHunter_TurnAroundStep2F2(ActorD *a);
void AlphaHunter_TurnAroundStep3(ActorD *a);
void AlphaHunter_TurnAndPounce(Thing *t);
void AlphaHunter_TurnAroundStep5(ActorD *a);

/* After a hit. */
void AlphaHunter_FlinchF2(ActorD *a);
void AlphaHunter_KnockBackStepF2();
void AlphaHunter_HopFromHit();
void AlphaHunter_KnockedDownF2(ActorD *a);
void AlphaHunter_StepFallAndLie();
void func_005ED090(ActorD *a);
void AlphaHunter_ResumeChaseF2(Thing *t);

/* Down. */
void AlphaHunter_LieDownPosture2F2(ActorD *a);
void AlphaHunter_GetUpPosture2F2(ActorD *a);
void AlphaHunter_LieDownPosture1F2(ActorD *a);
void AlphaHunter_GetUpPosture1F2(ActorD *a);
void AlphaHunter_FadeOutAndRelocate();

/* Hidden. */
void AlphaHunter_HideF2(ActorD *a);
void AlphaHunter_AppearAfterDelay(Thing *t);
void AlphaHunter_WaitForEventFlag(ActorM *a);
void AlphaHunter_RiseAndDropIn();
void AlphaHunter_StepJumpIn();
void AlphaHunter_WaitForSetThenIdle(ActorD *a);
#endif

#endif

#else
#ifndef ALPHA_HUNTER_STEPS_H
#define ALPHA_HUNTER_STEPS_H

/* The alpha hunter actions and the steps they dispatch. */
#include "enemy_step.h"
#include "alpha_hunter_actions.h"
#ifdef VERSION_F2
#include "actor_d_step.h"
#include "actorm.h"
#endif

/* Movement. */
void AlphaHunter_BackAwayStep(Thing *t);
void AlphaHunter_PlayMotion6ThenChoose(Thing *t);
void AlphaHunter_WaitAndWatch(Thing *t);

/* After a hit. */
void AlphaHunter_StaggerFromHit(Thing *t);
void AlphaHunter_FallAfterHit(Thing *t);
void AlphaHunter_RecoilThenRecoverOrDie(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void AlphaHunter_Init(Thing *t);
void AlphaHunter_RunMoveAction(Thing *t);
void AlphaHunter_RunTurnAction(Thing *t);
void AlphaHunter_RunHurtAction(Thing *t);
void AlphaHunter_RunDownAction(Thing *t);
void AlphaHunter_RunHiddenAction(Thing *t);
void AlphaHunter_UnusedAction(void);
void AlphaHunter_RunEntranceAction(Thing *t);
void AlphaHunter_RunResetAction(Thing *t);

/* Movement. */
void AlphaHunter_Idle(Thing *t);
void AlphaHunter_Roam(Thing *t);
void AlphaHunter_StandAndAim(Thing *t);
void AlphaHunter_ChaseTarget(Thing *t);
void AlphaHunter_ApproachTarget(Thing *t);
void AlphaHunter_RunAfterTarget(Thing *t);
void AlphaHunter_HopForward(Thing *t);
void AlphaHunter_TurnInPlaceStep(Thing *t);

/* Turning. */
void AlphaHunter_TurnAroundStep0(Thing *t);
void AlphaHunter_TurnAroundStep1(Thing *t);
void AlphaHunter_TurnAroundStep2(Thing *t);
void AlphaHunter_TurnAroundStep3(Thing *t);
void AlphaHunter_TurnAroundStep5(Thing *t);

/* After a hit. */
void AlphaHunter_Flinch(Thing *t);
void AlphaHunter_RecoverFromHit(Thing *t);
void AlphaHunter_HopFromHit(Thing *t);
void AlphaHunter_KnockedDown(Thing *t);
void AlphaHunter_FallAfterStrongHit(Thing *t);
void AlphaHunter_HopFromHitThenKnockDown(Thing *t);
void AlphaHunter_ResumeChase(void *t);

/* Down. */
void AlphaHunter_LieDownPosture2(Thing *t);
void AlphaHunter_GetUpPosture2(Thing *t);
void AlphaHunter_LieDownPosture1(Thing *t);
void AlphaHunter_GetUpPosture1(Thing *t);
void AlphaHunter_FadeOutAndRelocate(Thing *t);

/* Hidden. */
void AlphaHunter_Hide(Thing *t);
void AlphaHunter_AppearAfterDelay(Thing *t);
void AlphaHunter_WaitForEventFlag(Thing *t);

/* Entering the room. */
void AlphaHunter_StepDoor(Thing *t);
void AlphaHunter_AppearAtStoredPlace(Thing *t);
void AlphaHunter_EntranceStep2(void);
void AlphaHunter_StepLinkedDoor(Thing *t);
#else

/* Actions. */
void AlphaHunter_InitF2(Thing *t);
void AlphaHunter_RunMoveActionF2(Thing *t);
void AlphaHunter_RunTurnActionF2(ActorD *a);
void AlphaHunter_RunHurtActionF2(ActorD *a);
void AlphaHunter_RunDownActionF2(ActorD *a);
void AlphaHunter_RunHiddenActionF2(ActorD *a);
void AlphaHunter_UnusedActionF2(void);
void AlphaHunter_RunEntryAction(Thing *t);
void AlphaHunter_RunResetActionF2(ActorD *a);

/* Movement. */
void AlphaHunter_IdleF2(Thing *t);
void AlphaHunter_Roam(ActorD *a);
void AlphaHunter_StandAndAimF2(ActorD *a);
void AlphaHunter_ChaseTarget(Thing *t);
void AlphaHunter_ApproachTarget(Thing *t);
void AlphaHunter_RunAfterTargetF2(Thing *t);
void func_005EAFE0(Thing *t);
void func_005EB2D0(Thing *t);

/* Turning. */
void AlphaHunter_TurnAroundStep0F2(ActorD *a);
void AlphaHunter_TurnAroundStep1(ActorD *a);
void AlphaHunter_TurnAroundStep2F2(ActorD *a);
void AlphaHunter_TurnAroundStep3(ActorD *a);
void func_005EBF50(ActorD *a);
void AlphaHunter_TurnAroundStep5(ActorD *a);

/* After a hit. */
void AlphaHunter_FlinchF2(ActorD *a);
void func_005EC680(ActorD *a);
void AlphaHunter_HopFromHit(ActorD *a);
void AlphaHunter_KnockedDownF2(ActorD *a);
void func_005ECEB0(ActorD *a);
void func_005ED090(ActorD *a);
void AlphaHunter_ResumeChaseF2(Thing *t);

/* Down. */
void AlphaHunter_LieDownPosture2F2(ActorD *a);
void AlphaHunter_GetUpPosture2F2(ActorD *a);
void AlphaHunter_LieDownPosture1F2(ActorD *a);
void AlphaHunter_GetUpPosture1F2(ActorD *a);
void AlphaHunter_FadeOutAndRelocate(ActorD *a);

/* Hidden. */
void AlphaHunter_HideF2(ActorD *a);
void AlphaHunter_AppearAfterDelay(Thing *t);
void AlphaHunter_WaitForEventFlag(ActorM *a);
void AlphaHunter_RiseAndDropIn(Thing *t);
void func_005EE6E0(ActorD *a);
void AlphaHunter_WaitForSetThenIdle(ActorD *a);
#endif

#endif

#endif
