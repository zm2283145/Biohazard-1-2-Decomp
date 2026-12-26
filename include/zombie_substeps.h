#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > zombie_substeps.h */
#ifndef ZOMBIE_SUBSTEPS_H
#define ZOMBIE_SUBSTEPS_H

/* Handlers shared by the two zombie sub-step tables. */
#include "zombie_steps.h"

/* Movement and route following. */
void Zombie_RunMoveStep(Thing *t);
void Zombie_MoveStepOffFloor(Thing *t);
void Zombie_WalkRouteStart(Thing *t);
void Zombie_WalkRouteLoop(Thing *t);
void Zombie_WalkRouteTurnTimer(Thing *t);
void Zombie_ChaseAroundStart(Thing *t);
void Zombie_ChaseRushStart(Thing *t);
void Zombie_ApproachObstacleStart(Thing *t);
void Zombie_ApproachObstacleTurn(Thing *t);
void Zombie_ApproachObstacleNext(Thing *t);
void Zombie_GoToTargetNodeStart(Thing *t);
void Zombie_GoToTargetNodeFinish(Thing *t);

/* Grabs and turning attacks. */
void Zombie_TurnGrab(Thing *t);
void Zombie_ReachGrab(Thing *t);
void Zombie_HalfTurnGrab(Thing *t);
void Zombie_TurnAttack(Thing *t);
void Zombie_Drop(Thing *t);
void Zombie_Swipe(Thing *t);
void Zombie_WaitWhileHolding(Thing *t);
void Zombie_HalfTurnGrabStart(Thing *t);
void Zombie_PlacedGrabHold(Thing *t);
void Zombie_HoldAtPlace(Thing *t);
void Zombie_TurnAttackStart(Thing *t);
void Zombie_TurnAttackFace(Thing *t);

/* Taking damage, getting up and waiting. */
void Zombie_Flinch(Thing *t);
void Zombie_PlayFallBySide(Thing *t);
void Zombie_StartDownMotion(Thing *t);
void Zombie_LieForTenUpdates(Thing *t);
void Zombie_StartDownMotionLate(Thing *t);
void Zombie_GetUpPoseA(Thing *t);
void Zombie_GetUpPoseB(Thing *t);
void Zombie_GetUpPoseC(Thing *t);
void Zombie_GetUpPoseD(Thing *t);
void Zombie_Reappear(Thing *t);
void Zombie_FadeOutBody(Thing *t);
void Zombie_FadeWait(Thing *t);
void Zombie_FadeOut(Thing *t);
void Zombie_RespawnAtRoomPoint(Thing *t);
void Zombie_HideAndPlayWaitMotion(Thing *t);

/* Opening doors, crossing and coming back into the room. */
void Zombie_GoThroughDoor(Thing *t);
void Zombie_OpenDoor(Thing *t);
void Zombie_DoorDelay(Thing *t);
void Zombie_WalkOutOfDoor(Thing *t);
void Zombie_GoThroughDoorStart(Thing *t);
void Zombie_WalkToDoorSpot(Thing *t);
void Zombie_StartSidestepWhenDone(Thing *t);
void Zombie_IdleWhenDone(Thing *t);
void Zombie_OpenDoorStart(Thing *t);
void Zombie_TurnToDoorFacing(Thing *t);
void Zombie_WaitThenFollowRoute(Thing *t);
void Zombie_StartTimedMotion(Thing *t);
void Zombie_WaitInDoorway(Thing *t);

/* Choosing the next action by zombie kind. */
void Zombie_ChooseActionKind6(Thing *t);
void Zombie_ChooseStateByHomeDistance(Thing *t);
void Zombie_ChooseLieOrSlowWalk(Thing *t);

/* A helper the route walk calls (zombie_steps.c). */
s32 Zombie_PickRandomMotion(Thing *t);

#endif

#else
#ifndef ZOMBIE_SUBSTEPS_H
#define ZOMBIE_SUBSTEPS_H

/* Handlers shared by the two zombie sub-step tables. */
#include "zombie_steps.h"

/* Movement and route following. */
void Zombie_RunMoveStep(Thing *t);
void Zombie_MoveStepOffFloor(Thing *t);
void Zombie_WalkRouteStart(Thing *t);
void Zombie_WalkRouteLoop(Thing *t);
void Zombie_ChaseAroundStart(Thing *t);
void Zombie_ChaseRushStart(Thing *t);
void Zombie_ApproachObstacleStart(Thing *t);
void Zombie_ApproachObstacleTurn(Thing *t);
void Zombie_ApproachObstacleNext(Thing *t);
void Zombie_GoToTargetNodeStart(Thing *t);
void Zombie_GoToTargetNodeFinish(Thing *t);

/* Grabs and turning attacks. */
void Zombie_TurnGrab(Thing *t);
void Zombie_ReachGrab(Thing *t);
void Zombie_HalfTurnGrab(Thing *t);
void Zombie_TurnAttack(Thing *t);
void Zombie_Drop(Thing *t);
void Zombie_Swipe(Thing *t);
void Zombie_WaitWhileHolding(Thing *t);
void Zombie_HalfTurnGrabStart(Thing *t);
void Zombie_PlacedGrabHold(Thing *t);
void Zombie_HoldAtPlace(Thing *t);
void Zombie_TurnAttackStart(Thing *t);
void Zombie_TurnAttackFace(Thing *t);

/* Taking damage, getting up and waiting. */
void Zombie_Flinch(Thing *t);
void Zombie_PlayFallBySide(Thing *t);
void Zombie_StartDownMotion(Thing *t);
void Zombie_LieForTenUpdates(Thing *t);
void Zombie_StartDownMotionLate(Thing *t);
void Zombie_GetUpPoseA(Thing *t);
void Zombie_GetUpPoseB(Thing *t);
void Zombie_GetUpPoseC(Thing *t);
void Zombie_GetUpPoseD(Thing *t);
void Zombie_Reappear(Thing *t);
void Zombie_FadeOutBody(Thing *t);
void Zombie_FadeWait(Thing *t);
void Zombie_FadeOut(Thing *t);
void Zombie_RespawnAtRoomPoint(Thing *t);
void Zombie_HideAndPlayWaitMotion(Thing *t);

/* Opening doors, crossing and coming back into the room. */
void Zombie_GoThroughDoor(Thing *t);
void Zombie_OpenDoor(Thing *t);
void Zombie_DoorDelay(Thing *t);
void Zombie_WalkOutOfDoor(Thing *t);
void Zombie_GoThroughDoorStart(Thing *t);
void Zombie_WalkToDoorSpot(Thing *t);
void Zombie_StartSidestepWhenDone(Thing *t);
void Zombie_IdleWhenDone(Thing *t);
void Zombie_OpenDoorStart(Thing *t);
void Zombie_TurnToDoorFacing(Thing *t);
void Zombie_WaitThenFollowRoute(Thing *t);
void Zombie_StartTimedMotion(Thing *t);
void Zombie_WaitInDoorway(Thing *t);

/* Choosing the next action by zombie kind. */
void Zombie_ChooseActionKind6(Thing *t);
void Zombie_ChooseStateByHomeDistance(Thing *t);
void Zombie_ChooseLieOrSlowWalk(Thing *t);

#endif

#endif
