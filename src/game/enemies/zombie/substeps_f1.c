/* FILE 1 ONLY | game > enemies > zombie > substeps_f1.c */
/* Each action uses its own list of steps. The final three tables pick
   the next action by zombie kind instead of by step number. */
#include "zombie_substeps_f1.h"

/* Movement and route following. */

/* Zombie_Idle */
ZombieStep jtbl_006E51E8[3] = {
    Zombie_IdleStart,
    Zombie_IdleLoop,
    Zombie_WaitThenReact,
};

/* Zombie_WalkSlopePlus */
ZombieStep jtbl_006E5210[3] = {
    Zombie_WalkSlopePlusStart,
    Zombie_WalkSlopePlusLoop,
    Zombie_WalkSlopePlusRecheck,
};

/* Zombie_WalkSlopeMinus */
ZombieStep jtbl_006E5220[3] = {
    Zombie_WalkSlopeMinusStart,
    Zombie_WalkSlopeMinusLoop,
    Zombie_WalkSlopeMinusRecheck,
};

/* Zombie_Chase */
ZombieStep jtbl_006E5270[3] = {
    Zombie_ChaseStart,
    Zombie_ChaseEntryLoop,
    Zombie_ChaseLoopTimeout,
};

/* Zombie_ChaseDirect */
ZombieStep jtbl_006E53C0[3] = {
    Zombie_ChaseDirectStart,
    Zombie_ChaseDirectLoop,
    Zombie_ChaseInHomeCircle,
};

/* Zombie_SlowRouteWalk */
ZombieStep jtbl_006E53F8[3] = {
    Zombie_SlowRouteWalkStart,
    Zombie_WalkRouteGoalUntilWait,
    Zombie_SlowRouteWalkLoop,
};

/* Zombie_Move */
ZombieStep D_006E4CF0[11] = {
    Zombie_MoveKind0,
    Zombie_MoveScripted,
    Zombie_MoveKind2,
    Zombie_MoveKind3,
    Zombie_MoveKind4,
    Zombie_MoveKind5,
    Zombie_RunMoveStep,
    Zombie_MoveStepOffFloor,
    Zombie_MoveKind8,
    Zombie_MoveKind9,
    Zombie_MoveKind10,
};

/* Zombie_WalkRoute */
ZombieStep jtbl_006E5200[4] = {
    Zombie_WalkRouteStart,
    Zombie_WalkRouteTurnTimer,
    Zombie_WalkRouteRecheck,
    Zombie_WalkRouteLoop,
};

/* Zombie_Patrol */
ZombieStep jtbl_006E5300[4] = {
    Zombie_PatrolStart,
    Zombie_PatrolEntry,
    Zombie_PatrolLoop,
    Zombie_PatrolRecheck,
};

/* Zombie_ChaseAround */
ZombieStep jtbl_006E5340[6] = {
    Zombie_ChaseAroundStart,
    Zombie_ChaseAroundTurn,
    Zombie_ApproachDetourGoal,
    Zombie_ChaseRushStart,
    Zombie_ChaseAroundLoop,
    Zombie_GoToPointFinish,
};

/* Zombie_ApproachObstacle */
ZombieStep jtbl_006E5360[5] = {
    Zombie_ApproachObstacleStart,
    Zombie_ApproachObstacleTurn,
    Zombie_ApproachObstacleNext,
    Zombie_ApproachObstacleProbe,
    Zombie_ApproachObstacleFinish,
};

/* Zombie_ActAtMark */
ZombieStep jtbl_006E53D0[5] = {
    Zombie_ActAtMarkStart,
    Zombie_ActAtMarkTurn,
    Zombie_ActAtMarkNext,
    Zombie_ActAtMarkCycles,
    Zombie_ActAtMarkDone,
};

/* Zombie_GoToTargetNode */
ZombieStep jtbl_006E5410[5] = {
    Zombie_GoToTargetNodeStart,
    Zombie_GoToTargetNodeTurn,
    Zombie_GoToTargetNodeLoop,
    Zombie_GoToTargetNodeProbe,
    Zombie_GoToTargetNodeFinish,
};

/* Grabs and turning attacks. */

/* Zombie_TurnGrab */
ZombieStep jtbl_006E5518[3] = {
    Zombie_TurnGrabStart,
    Zombie_TurnGrabTurn,
    Zombie_TurnGrabEnd,
};

/* Zombie_RunGrab */
ZombieStep D_006E4AB0[13] = {
    Zombie_GrabA,
    Zombie_GrabB,
    Zombie_GrabC,
    Zombie_TurnGrab,
    Zombie_Lunge,
    Zombie_ReachGrab,
    Zombie_HalfTurnGrab,
    Zombie_HopToSetPlace,
    Zombie_PlacedGrab,
    Zombie_TurnAttack,
    Zombie_Drop,
    Zombie_Swipe,
    Zombie_TurnSwipe,
};

/* Zombie_GrabA */
ZombieGrabStep D_006E5440[8] = {
    (ZombieGrabStep)Zombie_GrabAStart,
    (ZombieGrabStep)Zombie_GrabAWaitForHold,
    (ZombieGrabStep)Zombie_GrabASnapToTarget,
    (ZombieGrabStep)Zombie_GrabAHoldClose,
    (ZombieGrabStep)Zombie_GrabAStartBites,
    (ZombieGrabStep)Zombie_GrabAHoldFar,
    (ZombieGrabStep)Zombie_GrabABite,
    (ZombieGrabStep)Zombie_GrabAFollowTarget,
};

/* Zombie_GrabB */
ZombieGrabStep D_006E54A0[8] = {
    (ZombieGrabStep)Zombie_GrabBStart,
    (ZombieGrabStep)Zombie_GrabBWaitForHold,
    (ZombieGrabStep)Zombie_GrabBSnapToTarget,
    (ZombieGrabStep)Zombie_GrabBHoldClose,
    (ZombieGrabStep)Zombie_GrabBStartBites,
    (ZombieGrabStep)Zombie_GrabBHoldFar,
    (ZombieGrabStep)Zombie_GrabBBite,
    (ZombieGrabStep)Zombie_GrabBFollowTarget,
};

/* Zombie_GrabC */
ZombieStep D_006E54F0[6] = {
    Zombie_GrabCStart,
    Zombie_GrabCWaitForHold,
    Zombie_GrabCStartBites,
    Zombie_WaitWhileHolding,
    Zombie_GrabCFinish,
    Zombie_GrabCFinish,
};

/* Zombie_HalfTurnGrab */
ZombieStep jtbl_006E5530[5] = {
    Zombie_HalfTurnGrabStart,
    Zombie_HalfTurnGrabTurn,
    Zombie_HalfTurnGrabLunge,
    Zombie_HalfTurnGrabFace,
    Zombie_HalfTurnGrabCatch,
};

/* Zombie_PlacedGrab */
ZombieStep D_006E5580[6] = {
    Zombie_PlacedGrabStart,
    Zombie_PlacedGrabWait,
    Zombie_PlacedGrabHold,
    Zombie_HoldAtPlace,
    Zombie_PlacedGrabEnd,
    Zombie_StepBackAndDie,
};

/* Zombie_TurnAttack */
ZombieStep jtbl_006E55B0[5] = {
    Zombie_TurnAttackStart,
    Zombie_TurnAttackTurn,
    Zombie_TurnAttackStrike,
    Zombie_TurnAttackFace,
    Zombie_TurnAttackFinish,
};

/* Zombie_TurnSwipe */
ZombieStep jtbl_006E55E0[5] = {
    Zombie_TurnSwipeStart,
    Zombie_TurnSwipeTurn,
    Zombie_TurnSwipeStrike,
    Zombie_TurnSwipeFace,
    Zombie_SwipeFinish,
};

/* Taking damage, getting up and waiting. */

/* Zombie_HoldPose */
ZombieStep jtbl_006E5310[3] = {
    Zombie_HoldPoseStart,
    Zombie_HoldPoseLoop,
    Zombie_HoldPoseRecheck,
};

/* Zombie_LieStill */
ZombieStep jtbl_006E5320[3] = {
    Zombie_LieStillStart,
    Zombie_LieStillThenGetUp,
    Zombie_LieStillRecheck,
};

/* Zombie_LieWait */
ZombieStep jtbl_006E53E8[3] = {
    Zombie_LieWaitStart,
    Zombie_LieWaitLoop,
    Zombie_LieWaitRecheck,
};

/* Zombie_HopToSetPlace */
ZombieStep jtbl_006E5558[3] = {
    Zombie_HopToSetPlaceStart,
    Zombie_HopToSetPlaceLoop,
    Zombie_HoldSetOffset,
};

/* Zombie_Drop */
ZombieStep jtbl_006E55C8[3] = {
    Zombie_DropStart,
    Zombie_FallToFloor,
    Zombie_LandThenGetUp,
};

/* Zombie_MarkSetAndRunStep */
ZombieStep jtbl_006E4AF0[9] = {
    Zombie_Flinch,
    Zombie_PlayFallBySide,
    Zombie_RecoverFromHit,
    Zombie_ReactByHitSide,
    Zombie_StandUp,
    Zombie_PlayHitMotion,
    Zombie_StartDownMotion,
    Zombie_LieForTenUpdates,
    Zombie_StartDownMotionLate,
};

/* Zombie_Downed */
ZombieStep jtbl_006E4B20[13] = {
    Zombie_LieDowned,
    Zombie_GetUpPoseA,
    Zombie_LieThenGetUp,
    Zombie_GetUpNoBlend,
    Zombie_GetUpPoseB,
    Zombie_GetUpPoseC,
    Zombie_GetUpPoseD,
    Zombie_ShrinkAndRelocate,
    Zombie_Reappear,
    Zombie_FadeOutBody,
    Zombie_Relocate,
    Zombie_RelocateOtherPose,
    Zombie_GetUpBlend,
};

/* Zombie_Relocate */
ZombieStep jtbl_006E5600[6] = {
    Zombie_RelocateStart,
    Zombie_FadeWait,
    Zombie_FadeOut,
    Zombie_RespawnAtRoomPoint,
    Zombie_RelocateStart,
    Zombie_HideAndPlayWaitMotion,
};

/* Zombie_RelocateOtherPose */
ZombieStep jtbl_006E5620[6] = {
    Zombie_RelocateStartOtherPose,
    Zombie_FadeWait,
    Zombie_FadeOut,
    Zombie_RespawnAtRoomPoint,
    Zombie_RelocateStartOtherPose,
    Zombie_HideAndPlayWaitMotion,
};

/* Opening doors, crossing and coming back into the room. */

/* Zombie_UseDoor */
ZombieStep jtbl_006E4C40[7] = {
    Zombie_GoThroughDoor,
    Zombie_OpenDoor,
    Zombie_DoorDelay,
    Zombie_ClearDoorway,
    Zombie_ComeInDoor,
    Zombie_WalkOutOfDoor,
    Zombie_ComeInLinkedDoor,
};

/* Zombie_ReenterRoom */
ZombieStep jtbl_006E4C60[5] = {
    Zombie_ReturnToRoomStart,
    Zombie_WaitInitialIncline,
    Zombie_AppearSequence,
    Zombie_AppearTimedOrSkip,
    Zombie_ComeInFourCycles,
};

/* Zombie_GoThroughDoor */
ZombieStep jtbl_006E5690[10] = {
    Zombie_GoThroughDoorStart,
    Zombie_WalkToDoorSpot,
    func_00673DB0,
    Zombie_LeaveByDoor,
    Zombie_WaitAtDoor,
    Zombie_OpenDoorAfterWait,
    Zombie_StartSidestepWhenDone,
    Zombie_HoldDoorAndStepToSpot,
    Zombie_IdleWhenDone,
    Zombie_WaitAtDoorByStatus,
};

/* Zombie_OpenDoor */
ZombieStep jtbl_006E56D0[4] = {
    Zombie_OpenDoorStart,
    Zombie_TurnToDoorFacing,
    Zombie_ProbeZoneAhead,
    Zombie_WaitSlopeAndCrossDoor,
};

/* Zombie_ComeInDoor */
ZombieStep jtbl_006E5700[8] = {
    Zombie_ComeInDoorStart,
    Zombie_WaitThenFollowRoute,
    Zombie_EnterDoorStepByStatus,
    Zombie_WaitThenWalkOn,
    Zombie_StartTimedMotion,
    Zombie_WaitInDoorway,
    Zombie_NextPhaseWhenDone,
    Zombie_WaitForDoorSwitch,
};

/* Zombie_ComeInLinkedDoor */
ZombieStep jtbl_006E5720[8] = {
    Zombie_ComeInLinkedDoorStart,
    Zombie_WaitThenFollowRoute,
    Zombie_EnterDoorStepByStatus,
    Zombie_WaitThenWalkOn,
    Zombie_StartTimedMotion,
    Zombie_WaitInDoorway,
    Zombie_NextPhaseWhenDone,
    Zombie_WaitForDoorSwitch,
};

/* Choosing the next action by zombie kind. */

/* Enemy_SaveStateAndEndAction */
ZombieStep D_006E5740[11] = {
    Zombie_ChooseWalkStepBySlope,
    choose_actor_category_one_control_from_d60_mode_and_target_regions_candidate,
    Zombie_ChooseMarkStep,
    Zombie_EnterFollowRoute,
    Zombie_ChooseStepRandomly,
    Zombie_ChooseIdleStep,
    Zombie_ChooseActionKind6,
    Zombie_ChooseStateByHomeDistance,
    Zombie_ChoosePatrolStepBySlope,
    Zombie_ChooseLieOrSlowWalk,
    Zombie_ChooseStartStep,
};

/* Zombie_StartWander */
ZombieStep D_006E5770[11] = {
    Zombie_ChooseBaseAction,
    choose_actor_category_one_control_from_d60_mode_and_target_regions_candidate,
    Zombie_ChooseMarkStep,
    Zombie_EnterFollowRoute,
    Zombie_EnterGoToTarget,
    Zombie_ChooseActionKind5,
    Zombie_ChooseActionKind6,
    Zombie_ChooseHomeAction,
    Zombie_ChooseBaseAction,
    Zombie_ChooseChaseStepByDistance,
    Zombie_ChooseBaseAction,
};

/* Enemy_EndAction */
ZombieStep D_006E57A0[11] = {
    Zombie_ChooseBaseAction,
    choose_actor_category_one_control_from_d60_mode_and_target_regions_candidate,
    Zombie_ChooseMarkStep,
    Zombie_EnterFollowRoute,
    Zombie_ChooseActionKind4,
    Zombie_ChooseActionKind5,
    Zombie_ChooseActionKind6,
    Zombie_ChooseHomeAction,
    Zombie_ChooseBaseAction,
    Zombie_ChooseChaseStepByDistance,
    Zombie_ChooseBaseAction,
};
