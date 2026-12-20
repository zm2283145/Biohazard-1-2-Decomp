/* FILE 1 ONLY | game > enemies > leechman > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "leechman_steps.h"

/* Actions. */
EnemyStep D_006D6F20[6] = {
    Leechman_Init,
    Leechman_RunAction1,
    Leechman_Attack,
    Leechman_Hurt,
    Leechman_Down,
    Leechman_Hidden,
};

/* Movement. */
EnemyStep D_006D6F40[16] = {
    Leechman_IdleStep,
    Leechman_ListenStep,
    (EnemyStep)Leechman_TurnWhileIdleStep,
    Leechman_WalkAlongRouteStep,
    Leechman_WaitStep,
    Leechman_ChaseTarget,
    Leechman_TurnInPlaceStep,
    Leechman_LungeStep,
    Leechman_ChaseItem,
    Leechman_ReachItem,
    Leechman_TakeItemStep,
    Leechman_WalkToPoint,
    (EnemyStep)Leechman_LeaveRoomStep,
    (EnemyStep)Leechman_UseDoorAction29,
    (EnemyStep)Leechman_StrikeDoor,
    Leechman_GlideStep,
};

/* Attacks. */
EnemyStep jtbl_006D6F80[4] = {
    Leechman_SwipeTarget,
    (EnemyStep)Leechman_GrabAttackStep,
    Leechman_GrabMotion15,
    Leechman_GrabMotion19,
};

/* Down. */
EnemyStep jtbl_006D6F90[8] = {
    Leechman_LieDownStep,
    Leechman_GetUpStep,
    Leechman_LieStillStep,
    Leechman_GetUpAfterLieStillStep,
    Leechman_HoldTurnedStep,
    Leechman_PlayTurnedMotionStep,
    Leechman_HoldTurnedOtherWayStep,
    Leechman_PlayTurnedOtherWayMotionStep,
};

/* Hidden. */
EnemyStep jtbl_006D6FB0[5] = {
    Leechman_StayHidden,
    Leechman_EnterAtPlace,
    Leechman_WaitToEmergeStep,
    Leechman_EmergeAtSpawnPoint,
    Leechman_HideForAWhileStep,
};
