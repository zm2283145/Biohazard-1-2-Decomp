#ifdef UPSTREAM_F2_PORT
/* FILE 1 ONLY | include > zombie_substeps_f1.h */
#ifndef ZOMBIE_SUBSTEPS_F1_H
#define ZOMBIE_SUBSTEPS_F1_H

/* File 1's zombie handlers called through the per-action and per-kind tables. */
#include "zombie_substeps.h"
#include "zombie_f1.h"

/* The first two grab tables also receive the target. */
typedef void (*ZombieGrabStep)(Thing *t, DrawObjFull *p);

/* Movement and route following. */
void Zombie_IdleStart(Thing *t);
void Zombie_IdleLoop(Thing *t);
void Zombie_WaitThenReact(Thing *t);
void Zombie_WalkSlopePlusStart(Thing *t);
void Zombie_WalkSlopePlusLoop(Thing *t);
void Zombie_WalkSlopePlusRecheck(Thing *t);
void Zombie_WalkSlopeMinusStart(Thing *t);
void Zombie_WalkSlopeMinusLoop(Thing *t);
void Zombie_WalkSlopeMinusRecheck(Thing *t);
void Zombie_ChaseStart(Thing *t);
void Zombie_ChaseEntryLoop(Thing *t);
void Zombie_ChaseLoopTimeout(Thing *t);
void Zombie_ChaseDirectStart(Thing *t);
void Zombie_ChaseDirectLoop(Thing *t);
void Zombie_SlowRouteWalkStart(Thing *t);
void Zombie_WalkRouteGoalUntilWait(Thing *t);
void Zombie_SlowRouteWalkLoop(Thing *t);
void Zombie_MoveKind0(Thing *t);
void Zombie_MoveScripted(Thing *t);
void Zombie_MoveKind2(Thing *t);
void Zombie_MoveKind3(Thing *t);
void Zombie_MoveKind4(Thing *t);
void Zombie_MoveKind5(Thing *t);
void Zombie_MoveKind8(Thing *t);
void Zombie_MoveKind9(Thing *t);
void Zombie_MoveKind10(Thing *t);
void Zombie_WalkRouteRecheck(Thing *t);
void Zombie_PatrolStart(Thing *t);
void Zombie_PatrolEntry(Thing *t);
void Zombie_PatrolLoop(Thing *t);
void Zombie_PatrolRecheck(Thing *t);
void Zombie_ChaseAroundTurn(Thing *t);
void Zombie_ChaseAroundLoop(Thing *t);
void Zombie_GoToPointFinish(Thing *t);
void Zombie_ApproachObstacleProbe(Thing *t);
void Zombie_ApproachObstacleFinish(Thing *t);
void Zombie_ActAtMarkStart(Thing *t);
void Zombie_ActAtMarkTurn(Thing *t);
void Zombie_ActAtMarkNext(Thing *t);
void Zombie_ActAtMarkCycles(Thing *t);
void Zombie_ActAtMarkDone(Thing *t);
void Zombie_GoToTargetNodeTurn(Thing *t);
void Zombie_GoToTargetNodeLoop(Thing *t);
void Zombie_GoToTargetNodeProbe(Thing *t);

/* Grabs and turning attacks. */
void Zombie_TurnGrabStart(Thing *t);
void Zombie_TurnGrabTurn(Thing *t);
void Zombie_TurnGrabEnd(Thing *t);
void Zombie_GrabA(Thing *t);
void Zombie_GrabB(Thing *t);
void Zombie_GrabC(Thing *t);
void Zombie_Lunge(Thing *t);
void Zombie_HopToSetPlace(Thing *t);
void Zombie_PlacedGrab(Thing *t);
void Zombie_TurnSwipe(Thing *t);
void Zombie_GrabAStart(Thing *t);
void Zombie_GrabAWaitForHold(Thing *t);
void Zombie_GrabASnapToTarget(Thing *t);
void Zombie_GrabAHoldClose(Thing *t);
void Zombie_GrabAStartBites(Thing *t);
void Zombie_GrabAHoldFar(Thing *t);
void Zombie_GrabABite(Thing *t);
void Zombie_GrabAFollowTarget(Thing *t);
void Zombie_GrabBStart(Thing *t);
void Zombie_GrabBWaitForHold(Thing *t);
void Zombie_GrabBSnapToTarget(Thing *t);
void Zombie_GrabBHoldClose(Thing *t);
void Zombie_GrabBStartBites(Thing *t);
void Zombie_GrabBHoldFar(Thing *t);
void Zombie_GrabBBite(Thing *t);
void Zombie_GrabBFollowTarget(Thing *t);
void Zombie_GrabCStart(Thing *t);
void Zombie_GrabCWaitForHold(Thing *t);
void Zombie_GrabCStartBites(Thing *t);
void Zombie_GrabCFinish(Thing *t);
void Zombie_HalfTurnGrabTurn(Thing *t);
void Zombie_HalfTurnGrabLunge(Thing *t);
void Zombie_HalfTurnGrabFace(Thing *t);
void Zombie_HalfTurnGrabCatch(Thing *t);
void Zombie_PlacedGrabStart(Thing *t);
void Zombie_PlacedGrabWait(Thing *t);
void Zombie_PlacedGrabEnd(Thing *t);
void Zombie_StepBackAndDie(Thing *t);
void Zombie_TurnAttackTurn(Thing *t);
void Zombie_TurnAttackStrike(Thing *t);
void Zombie_TurnAttackFinish(Thing *t);
void Zombie_TurnSwipeStart(Thing *t);
void Zombie_TurnSwipeTurn(Thing *t);
void Zombie_TurnSwipeStrike(Thing *t);
void Zombie_TurnSwipeFace(Thing *t);
void Zombie_SwipeFinish(Thing *t);

/* Taking damage, getting up and waiting. */
void Zombie_HoldPoseStart(Thing *t);
void Zombie_HoldPoseLoop(Thing *t);
void Zombie_HoldPoseRecheck(Thing *t);
void Zombie_LieStillStart(Thing *t);
void Zombie_LieStillThenGetUp(Thing *t);
void Zombie_LieStillRecheck(Thing *t);
void Zombie_LieWaitStart(Thing *t);
void Zombie_LieWaitLoop(Thing *t);
void Zombie_LieWaitRecheck(Thing *t);
void Zombie_HopToSetPlaceStart(Thing *t);
void Zombie_HopToSetPlaceLoop(Thing *t);
void Zombie_DropStart(Thing *t);
void Zombie_FallToFloor(Thing *t);
void Zombie_LandThenGetUp(Thing *t);
void Zombie_RecoverFromHit(Thing *t);
void Zombie_ReactByHitSide(Thing *t);
void Zombie_PlayHitMotion(Thing *t);
void func_0067D020(Thing *t);
void Zombie_LieThenGetUp(Thing *t);
void Zombie_GetUpNoBlend(Thing *t);
void Zombie_ShrinkAndRelocate(Thing *t);
void Zombie_Relocate(Thing *t);
void Zombie_RelocateOtherPose(Thing *t);
void Zombie_GetUpBlend(Thing *t);
void Zombie_RelocateStart(Thing *t);
void Zombie_RelocateStartOtherPose(Thing *t);

/* Opening doors, crossing and coming back into the room. */
void Zombie_ClearDoorway(Thing *t);
void Zombie_ComeInDoor(Thing *t);
void Zombie_ComeInLinkedDoor(Thing *t);
void Zombie_ReturnToRoomStart(Thing *t);
void Zombie_AppearSequence(Thing *t);
void Zombie_AppearTimedOrSkip(Thing *t);
void Zombie_ComeInFourCycles(Thing *t);
void Zombie_ChooseDoorStep(Thing *t);
void Zombie_LeaveByDoor(Thing *t);
void Zombie_WaitAtDoor(Thing *t);
void Zombie_OpenDoorAfterWait(Thing *t);
void Zombie_WaitAtDoorByStatus(Thing *t);
void Zombie_ProbeZoneAhead(Thing *t);
void Zombie_ComeInDoorStart(Thing *t);
void Zombie_EnterDoorStepByStatus(Thing *t);
void Zombie_WaitThenWalkOn(Thing *t);
void Zombie_NextPhaseWhenDone(Thing *t);
void Zombie_WaitForDoorSwitch(Thing *t);
void Zombie_ComeInLinkedDoorStart(Thing *t);

/* Choosing the next action by zombie kind. */
void Zombie_ChooseWalkStepBySlope(Thing *t);
void Zombie_ChooseNextAction(Thing *t);
void Zombie_ChooseMarkStep(Thing *t);
void Zombie_EnterFollowRoute(Thing *t);
void Zombie_ChooseStepRandomly(Thing *t);
void Zombie_ChooseIdleStep(Thing *t);
void Zombie_ChoosePatrolStepBySlope(Thing *t);
void Zombie_ChooseStartStep(Thing *t);
void Zombie_EnterGoToTarget(Thing *t);
void Zombie_ChooseActionKind5(Thing *t);
void Zombie_ChooseHomeAction(Thing *t);
void Zombie_ChooseChaseStepByDistance(Thing *t);
void Zombie_ChooseActionKind4(Thing *t);

#endif

#else
#ifndef ZOMBIE_SUBSTEPS_F1_H
#define ZOMBIE_SUBSTEPS_F1_H

/* File 1's zombie handlers called through the per-action and per-kind tables. */
#include "zombie_substeps.h"
#include "zombie_f1.h"

/* The first two grab tables also receive the target. */
typedef void (*ZombieGrabStep)(Thing *t, DrawObjFull *p);

/* Movement and route following. */
void Zombie_IdleStart(Thing *t);
void Zombie_IdleLoop(Thing *t);
void Zombie_WaitThenReact(Thing *t);
void Zombie_WalkSlopePlusStart(Thing *t);
void Zombie_WalkSlopePlusLoop(Thing *t);
void Zombie_WalkSlopePlusRecheck(Thing *t);
void Zombie_WalkSlopeMinusStart(Thing *t);
void Zombie_WalkSlopeMinusLoop(Thing *t);
void Zombie_WalkSlopeMinusRecheck(Thing *t);
void Zombie_ChaseStart(Thing *t);
void Zombie_ChaseEntryLoop(Thing *t);
void Zombie_ChaseLoopTimeout(Thing *t);
void Zombie_ChaseDirectStart(Thing *t);
void Zombie_ChaseDirectLoop(Thing *t);
void Zombie_SlowRouteWalkStart(Thing *t);
void Zombie_WalkRouteGoalUntilWait(Thing *t);
void Zombie_SlowRouteWalkLoop(Thing *t);
void Zombie_MoveKind0(Thing *t);
void Zombie_MoveScripted(Thing *t);
void Zombie_MoveKind2(Thing *t);
void Zombie_MoveKind3(Thing *t);
void Zombie_MoveKind4(Thing *t);
void Zombie_MoveKind5(Thing *t);
void Zombie_MoveKind8(Thing *t);
void Zombie_MoveKind9(Thing *t);
void Zombie_MoveKind10(Thing *t);
void Zombie_WalkRouteTurnTimer(Thing *t);
void Zombie_WalkRouteRecheck(Thing *t);
void Zombie_PatrolStart(Thing *t);
void Zombie_PatrolEntry(Thing *t);
void Zombie_PatrolLoop(Thing *t);
void Zombie_PatrolRecheck(Thing *t);
void Zombie_ChaseAroundTurn(Thing *t);
void Zombie_ChaseAroundLoop(Thing *t);
void Zombie_GoToPointFinish(Thing *t);
void Zombie_ApproachObstacleProbe(Thing *t);
void Zombie_ApproachObstacleFinish(Thing *t);
void Zombie_ActAtMarkStart(Thing *t);
void Zombie_ActAtMarkTurn(Thing *t);
void Zombie_ActAtMarkNext(Thing *t);
void Zombie_ActAtMarkCycles(Thing *t);
void Zombie_ActAtMarkDone(Thing *t);
void Zombie_GoToTargetNodeTurn(Thing *t);
void Zombie_GoToTargetNodeLoop(Thing *t);
void Zombie_GoToTargetNodeProbe(Thing *t);

/* Grabs and turning attacks. */
void Zombie_TurnGrabStart(Thing *t);
void Zombie_TurnGrabTurn(Thing *t);
void Zombie_TurnGrabEnd(Thing *t);
void Zombie_GrabA(Thing *t);
void Zombie_GrabB(Thing *t);
void Zombie_GrabC(Thing *t);
void Zombie_Lunge(Thing *t);
void Zombie_HopToSetPlace(Thing *t);
void Zombie_PlacedGrab(Thing *t);
void Zombie_TurnSwipe(Thing *t);
void Zombie_GrabAStart(Thing *t);
void Zombie_GrabAWaitForHold(Thing *t);
void Zombie_GrabASnapToTarget(Thing *t);
void Zombie_GrabAHoldClose(Thing *t);
void Zombie_GrabAStartBites(Thing *t);
void Zombie_GrabAHoldFar(Thing *t);
void Zombie_GrabABite(Thing *t);
void Zombie_GrabAFollowTarget(Thing *t);
void Zombie_GrabBStart(Thing *t);
void Zombie_GrabBWaitForHold(Thing *t);
void Zombie_GrabBSnapToTarget(Thing *t);
void Zombie_GrabBHoldClose(Thing *t);
void Zombie_GrabBStartBites(Thing *t);
void Zombie_GrabBHoldFar(Thing *t);
void Zombie_GrabBBite(Thing *t);
void Zombie_GrabBFollowTarget(Thing *t);
void Zombie_GrabCStart(Thing *t);
void Zombie_GrabCWaitForHold(Thing *t);
void Zombie_GrabCStartBites(Thing *t);
void Zombie_GrabCFinish(Thing *t);
void Zombie_HalfTurnGrabTurn(Thing *t);
void Zombie_HalfTurnGrabLunge(Thing *t);
void Zombie_HalfTurnGrabFace(Thing *t);
void Zombie_HalfTurnGrabCatch(Thing *t);
void Zombie_PlacedGrabStart(Thing *t);
void Zombie_PlacedGrabWait(Thing *t);
void Zombie_PlacedGrabEnd(Thing *t);
void Zombie_StepBackAndDie(Thing *t);
void Zombie_TurnAttackTurn(Thing *t);
void Zombie_TurnAttackStrike(Thing *t);
void Zombie_TurnAttackFinish(Thing *t);
void Zombie_TurnSwipeStart(Thing *t);
void Zombie_TurnSwipeTurn(Thing *t);
void Zombie_TurnSwipeStrike(Thing *t);
void Zombie_TurnSwipeFace(Thing *t);
void Zombie_SwipeFinish(Thing *t);

/* Taking damage, getting up and waiting. */
void Zombie_HoldPoseStart(Thing *t);
void Zombie_HoldPoseLoop(Thing *t);
void Zombie_HoldPoseRecheck(Thing *t);
void Zombie_LieStillStart(Thing *t);
void Zombie_LieStillThenGetUp(Thing *t);
void Zombie_LieStillRecheck(Thing *t);
void Zombie_LieWaitStart(Thing *t);
void Zombie_LieWaitLoop(Thing *t);
void Zombie_LieWaitRecheck(Thing *t);
void Zombie_HopToSetPlaceStart(Thing *t);
void Zombie_HopToSetPlaceLoop(Thing *t);
void Zombie_DropStart(Thing *t);
void Zombie_FallToFloor(Thing *t);
void Zombie_LandThenGetUp(Thing *t);
void Zombie_RecoverFromHit(Thing *t);
void Zombie_ReactByHitSide(Thing *t);
void Zombie_PlayHitMotion(Thing *t);
void Zombie_LieDowned(Thing *t);
void Zombie_LieThenGetUp(Thing *t);
void Zombie_GetUpNoBlend(Thing *t);
void Zombie_ShrinkAndRelocate(Thing *t);
void Zombie_Relocate(Thing *t);
void Zombie_RelocateOtherPose(Thing *t);
void Zombie_GetUpBlend(Thing *t);
void Zombie_RelocateStart(Thing *t);
void Zombie_RelocateStartOtherPose(Thing *t);

/* Opening doors, crossing and coming back into the room. */
void Zombie_ClearDoorway(Thing *t);
void Zombie_ComeInDoor(Thing *t);
void Zombie_ComeInLinkedDoor(Thing *t);
void Zombie_ReturnToRoomStart(Thing *t);
void Zombie_AppearSequence(Thing *t);
void Zombie_AppearTimedOrSkip(Thing *t);
void Zombie_ComeInFourCycles(Thing *t);
void Zombie_ChooseDoorStep(Thing *t);
void Zombie_LeaveByDoor(Thing *t);
void Zombie_WaitAtDoor(Thing *t);
void Zombie_OpenDoorAfterWait(Thing *t);
void Zombie_WaitAtDoorByStatus(Thing *t);
void Zombie_ProbeZoneAhead(Thing *t);
void Zombie_ComeInDoorStart(Thing *t);
void Zombie_EnterDoorStepByStatus(Thing *t);
void Zombie_WaitThenWalkOn(Thing *t);
void Zombie_NextPhaseWhenDone(Thing *t);
void Zombie_WaitForDoorSwitch(Thing *t);
void Zombie_ComeInLinkedDoorStart(Thing *t);

/* Choosing the next action by zombie kind. */
void Zombie_ChooseWalkStepBySlope(Thing *t);
void Zombie_ChooseStepByMode(Thing *t);
void Zombie_ChooseMarkStep(Thing *t);
void Zombie_EnterFollowRoute(Thing *t);
void Zombie_ChooseStepRandomly(Thing *t);
void Zombie_ChooseIdleStep(Thing *t);
void Zombie_ChoosePatrolStepBySlope(Thing *t);
void Zombie_ChooseStartStep(Thing *t);
void Zombie_EnterGoToTarget(Thing *t);
void Zombie_ChooseActionKind5(Thing *t);
void Zombie_ChooseHomeAction(Thing *t);
void Zombie_ChooseChaseStepByDistance(Thing *t);
void Zombie_ChooseActionKind4(Thing *t);

#endif

#endif
