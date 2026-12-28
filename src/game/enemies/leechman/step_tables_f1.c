/* FILE 1 ONLY | game > enemies > leechman > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "leechman_steps.h"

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
