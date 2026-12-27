#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > zombie_steps.h */
#ifndef ZOMBIE_STEPS_H
#define ZOMBIE_STEPS_H

/* The zombie dispatcher passes the same object to each action and step.
   Some File 2 steps use ActorF2 for that object, and its empty steps take no arguments. */
#include "thing.h"
#include "object.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#endif

typedef void (*ZombieStep)(Thing *t);

/* Actions. */
void Zombie_MarkSetAndRunStep(Thing *t);
void Zombie_Downed(Thing *t);
void Zombie_UseDoor(Thing *t);
void Enemy_PlayLoopingMotion(DrawObjFull *o);

#ifdef VERSION_F2
void Zombie_Init(Thing *t);
void Zombie_Move(ActorF2 *a);
void Zombie_RunGrab(ActorF2 *a);
void Zombie_WaitToAppear(Thing *t);
void Zombie_ReturnToRoom(Thing *t);
#else
void Zombie_Init(Thing *t);
void Zombie_Move(Thing *t);
void Zombie_RunGrab(Thing *t);
void Zombie_RunSpecialStep(Thing *t);
void Zombie_ReenterRoom(Thing *t);
#endif

/* Steps of action 1, moving. */
void Zombie_Idle(Thing *t);
void Zombie_WalkRoute(Thing *t);
void Zombie_Chase(Thing *t);
void Zombie_Rush(Thing *t);
void Zombie_Pause(Thing *t);
void Zombie_ReachForTarget(Thing *t);
void Zombie_Patrol(Thing *t);
void Zombie_HoldPose(Thing *t);
void Zombie_LieStill(Thing *t);
void Zombie_ChaseAround(Thing *t);
void Zombie_GoToPoint(Thing *t);
void Zombie_GoAroundObstacle(Thing *t);
void Zombie_ApproachObstacle(Thing *t);
void Zombie_ReturnHome(Thing *t);
void Zombie_FollowRoute(Thing *t);
void Zombie_StandAtPlacement(Thing *t);
void Zombie_LieWait(Thing *t);
void Zombie_SlowRouteWalk(Thing *t);
void Zombie_ReachChase(Thing *t);
void Zombie_LieAfterGrab(Thing *t);
void Zombie_GoToTargetNode(Thing *t);
void Zombie_LieInWait(Thing *t);
void Zombie_WalkAfterTarget(Thing *t);
void Zombie_IdleThenHalfTurnGrab(Thing *t);
void Zombie_LieForAWhile(Thing *t);

#ifdef VERSION_F2
void Zombie_WalkSlopePlus(void);
void Zombie_WalkSlopeMinus(void);
void func_006762D0(void);
void func_006762E0(void);
void func_00677170(void);
void func_00677180(void);
void Zombie_ChaseNearHome(Thing *t);
void Zombie_StepGoToRouteDoor();
void f2_func_00678E60(Thing *t);
void Zombie_WaitUntilNear2(Thing *t);
void Enemy_SlideToSavedPos20(ActorF2 *a);
#else
void Zombie_WalkSlopePlus(Thing *t);
void Zombie_WalkSlopeMinus(Thing *t);
void Zombie_ChaseSlopePlus(Thing *t);
void Zombie_ChaseSlopeMinus(Thing *t);
void Zombie_GoSlopePlus(Thing *t);
void Zombie_GoSlopeMinus(Thing *t);
void Zombie_ChaseDirect(Thing *t);
void Zombie_WalkToMark(Thing *t);
void Zombie_ActAtMark(Thing *t);
void Zombie_WalkRouteToNextDoor(Thing *t);
void Zombie_LieUntilTargetNear(Thing *t);
void Zombie_LieUntilTargetNearOtherPose(Thing *t);
void Zombie_SlideBackToSavedPlace(Thing *t);
#endif

/* Steps of action 5, waiting for a signal or entering the room. */
void Zombie_IdleUntilSetReleased(Thing *t);
void Zombie_WaitThenEnterByDoor(Thing *t);
void Zombie_WaitForRelease(Thing *t);
void Zombie_WaitForSetThenGetUp(Thing *t);
void Zombie_WaitForSetThenDown(Thing *t);
void Zombie_WaitForSetThenStand(Thing *t);
void Zombie_WaitForSetThenDownVariant(Thing *t);
void Zombie_SetFlagAndLeave(Thing *t);
void Zombie_WaitForSetThenWalk(Thing *t);
void Zombie_WaitForSetThenReach(Thing *t);
void Zombie_HideThenGetUp(Thing *t);
void Zombie_RunMotionChain(Thing *t);
void Zombie_EnterHoldPose(Thing *t);
void Zombie_ShowAndWalk(Thing *t);
void Zombie_WaitForEventThenLeave(Thing *t);
void Zombie_WaitHiddenThenLieStill(Thing *t);
void Zombie_WalkToRoutePoint(Thing *t);
void Zombie_DropOnFlag(Thing *t);
void Zombie_EndActionStep(Thing *t);
void Zombie_DropToFloor(Thing *t);
void Zombie_WaitThenDropIn(Thing *t);
void Zombie_WaitThenAttackIn(Thing *t);
void Zombie_StandThenStart(Thing *t);
void Zombie_LieThenStart(Thing *t);
void Zombie_LieThenStartOtherPose(Thing *t);

#ifdef VERSION_F2
void Zombie_WaitThenTurnAround(ActorF2 *a);
void Zombie_AppearWithEffect(ActorF2 *a);
void Zombie_WaitAtFixedSpot(ActorF2 *a);
void Zombie_WaitThenWalkIn(ActorF2 *a);
void func_0067FE80(void);
void func_0067FE90(void);
void Zombie_StayHidden(ActorF2 *a);
void Zombie_AppearLaterAction(ActorF2 *a);
void Zombie_WaitThenAppear(ActorF2 *a);
void Zombie_WaitStandingThenWalkIn(ActorF2 *a);
void Zombie_WaitThenSlowWalkIn(ActorF2 *a);
void Zombie_FadeOutAfterMotions(Thing *t);
void Zombie_HideThenWalkAndGetUp(ActorF2 *a);
void Zombie_StandThenRaiseFlag(ActorF2 *a);
void func_006825F0(Thing *t);
void func_006829C0(Thing *t);
#else
void Zombie_HoldUntilReleased(Thing *t);
void Zombie_WaitLyingThenRise(Thing *t);
void Zombie_WaitThenFallIn(Thing *t);
void Zombie_AppearAfterDelay(Thing *t);
void Zombie_ComeOutOfDoor(Thing *t);
void Zombie_HideThenReturnToStandSpot(Thing *t);
void Zombie_HideInPlace(Thing *t);
void Zombie_HideThenWalkIn(Thing *t);
void Zombie_HideThenShowAndChoose(Thing *t);
void Zombie_HideThenWalkForAWhile(Thing *t);
void Zombie_WaitThenSlowWalkIn(Thing *t);
void Zombie_HideThenWalkAndGetUp(Thing *t);
void Zombie_StandThenRaiseFlag(Thing *t);
#endif

#endif

#else
#ifndef ZOMBIE_STEPS_H
#define ZOMBIE_STEPS_H

/* The zombie dispatcher passes the same object to each action and step.
   Some File 2 steps use ActorF2 for that object, and its empty steps take no arguments. */
#include "thing.h"
#include "object.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#endif

typedef void (*ZombieStep)(Thing *t);

/* Actions. */
void Zombie_MarkSetAndRunStep(Thing *t);
void Zombie_Downed(Thing *t);
void Zombie_UseDoor(Thing *t);
void Enemy_PlayLoopingMotion(DrawObjFull *o);

#ifdef VERSION_F2
void Zombie_Init(Thing *t);
void Zombie_Move(ActorF2 *a);
void Zombie_RunGrab(ActorF2 *a);
void Zombie_WaitToAppear(Thing *t);
void Zombie_ReturnToRoom(Thing *t);
#else
void Zombie_Init(Thing *t);
void Zombie_Move(Thing *t);
void Zombie_RunGrab(Thing *t);
void Zombie_RunSpecialStep(Thing *t);
void Zombie_ReenterRoom(Thing *t);
#endif

/* Steps of action 1, moving. */
void Zombie_Idle(Thing *t);
void Zombie_WalkRoute(Thing *t);
void Zombie_Chase(Thing *t);
void Zombie_Rush(Thing *t);
void Zombie_Pause(Thing *t);
void Zombie_ReachForTarget(Thing *t);
void Zombie_Patrol(Thing *t);
void Zombie_HoldPose(Thing *t);
void Zombie_LieStill(Thing *t);
void Zombie_ChaseAround(Thing *t);
void Zombie_GoToPoint(Thing *t);
void Zombie_GoAroundObstacle(Thing *t);
void Zombie_ApproachObstacle(Thing *t);
void Zombie_ReturnHome(Thing *t);
void Zombie_FollowRoute(Thing *t);
void Zombie_StandAtPlacement(Thing *t);
void Zombie_LieWait(Thing *t);
void Zombie_SlowRouteWalk(Thing *t);
void Zombie_ReachChase(Thing *t);
void Zombie_LieAfterGrab(Thing *t);
void Zombie_GoToTargetNode(Thing *t);
void Zombie_LieInWait(Thing *t);
void Zombie_WalkAfterTarget(Thing *t);
void Zombie_IdleThenHalfTurnGrab(Thing *t);
void Zombie_LieForAWhile(Thing *t);

#ifdef VERSION_F2
void Zombie_WalkSlopePlus(void);
void Zombie_WalkSlopeMinus(void);
void func_006762D0(void);
void func_006762E0(void);
void func_00677170(void);
void func_00677180(void);
void Zombie_ChaseNearHome(Thing *t);
void Zombie_StepGoToRouteDoor(Thing *t);
void f2_func_00678E60(Thing *t);
void func_00678FE0(Thing *t);
void func_00679230(ActorF2 *a);
#else
void Zombie_WalkSlopePlus(Thing *t);
void Zombie_WalkSlopeMinus(Thing *t);
void Zombie_ChaseSlopePlus(Thing *t);
void Zombie_ChaseSlopeMinus(Thing *t);
void Zombie_GoSlopePlus(Thing *t);
void Zombie_GoSlopeMinus(Thing *t);
void Zombie_ChaseDirect(Thing *t);
void Zombie_WalkToMark(Thing *t);
void Zombie_ActAtMark(Thing *t);
void Zombie_WalkRouteToNextDoor(Thing *t);
void Zombie_LieUntilTargetNear(Thing *t);
void Zombie_LieUntilTargetNearOtherPose(Thing *t);
void Zombie_SlideBackToSavedPlace(Thing *t);
#endif

/* Steps of action 5, waiting for a signal or entering the room. */
void Zombie_IdleUntilSetReleased(Thing *t);
void Zombie_WaitThenEnterByDoor(Thing *t);
void Zombie_WaitForRelease(Thing *t);
void Zombie_WaitForSetThenGetUp(Thing *t);
void Zombie_WaitForSetThenDown(Thing *t);
void Zombie_WaitForSetThenStand(Thing *t);
void Zombie_WaitForSetThenDownVariant(Thing *t);
void Zombie_SetFlagAndLeave(Thing *t);
void Zombie_WaitForSetThenWalk(Thing *t);
void Zombie_WaitForSetThenReach(Thing *t);
void Zombie_HideThenGetUp(Thing *t);
void Zombie_RunMotionChain(Thing *t);
void Zombie_EnterHoldPose(Thing *t);
void Zombie_ShowAndWalk(Thing *t);
void Zombie_WaitForEventThenLeave(Thing *t);
void Zombie_WaitHiddenThenLieStill(Thing *t);
void Zombie_WalkToRoutePoint(Thing *t);
void Zombie_DropOnFlag(Thing *t);
void Zombie_EndActionStep(Thing *t);
void Zombie_DropToFloor(Thing *t);
void Zombie_WaitThenDropIn(Thing *t);
void Zombie_WaitThenAttackIn(Thing *t);
void Zombie_StandThenStart(Thing *t);
void Zombie_LieThenStart(Thing *t);
void Zombie_LieThenStartOtherPose(Thing *t);

#ifdef VERSION_F2
void func_0067F170(ActorF2 *a);
void func_0067F330(ActorF2 *a);
void func_0067F4E0(ActorF2 *a);
void Zombie_WaitThenWalkIn(ActorF2 *a);
void func_0067FE80(void);
void func_0067FE90(void);
void Zombie_StayHidden(ActorF2 *a);
void func_0067FEE0(ActorF2 *a);
void Zombie_WaitThenAppear(ActorF2 *a);
void Zombie_WaitStandingThenWalkIn(ActorF2 *a);
void Zombie_WaitThenSlowWalkIn(ActorF2 *a);
void Zombie_FadeOutAfterMotions(Thing *t);
void Zombie_HideThenWalkAndGetUp(ActorF2 *a);
void Zombie_StandThenRaiseFlag(ActorF2 *a);
void func_006825F0(Thing *t);
void func_006829C0(Thing *t);
#else
void Zombie_HoldUntilReleased(Thing *t);
void Zombie_WaitLyingThenRise(Thing *t);
void Zombie_WaitThenFallIn(Thing *t);
void Zombie_HideThenChooseStep(Thing *t);
void replay_roster_interaction_class_into_motion_wait_or_three_clip_chain(Thing *t);
void Zombie_HideThenReturnToStandSpot(Thing *t);
void Zombie_HideInPlace(Thing *t);
void Zombie_HideThenWalkIn(Thing *t);
void Zombie_HideThenShowAndChoose(Thing *t);
void Zombie_HideThenWalkForAWhile(Thing *t);
void Zombie_WaitThenSlowWalkIn(Thing *t);
void Zombie_HideThenWalkAndGetUp(Thing *t);
void Zombie_StandThenRaiseFlag(Thing *t);
#endif

#endif

#endif
