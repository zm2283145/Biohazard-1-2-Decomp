/* FILE 2 ONLY | game > enemies > giant bee > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "giant_bee_steps.h"

/* Actions. */
EnemyStep D_0073CCE0[11] = {
    GiantBee_Init,
    GiantBee_Move,
    GiantBee_Attack,
    GiantBee_Hurt,
    GiantBee_Down,
    GiantBee_Hidden,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    GiantBee_Respawned,
};

/* Moving. */
EnemyStep D_0073CC00[17] = {
    GiantBee_IdleStep,
    GiantBee_WalkAboutStep,
    GiantBee_TakeOffStep,
    GiantBee_TakeOffFromWallStep,
    GiantBee_ChaseTarget,
    GiantBee_Descend,
    GiantBee_EmergeOntoWallStep,
    GiantBee_ChangeSurfaceStep,
    GiantBee_TurnInPlaceStep,
    GiantBee_WaitUnhittableStep,
    GiantBee_StandStep,
    GiantBee_WanderInAir,
    GiantBee_DescendAndWatchStep,
    GiantBee_FlyToPointHeightStep,
    GiantBee_HoverNearPointStep,
    GiantBee_SwoopAndBob,
    GiantBee_GlideStopAndGo,
};

/* After a hit. */
EnemyStep jtbl_006FC180[11] = {
    GiantBee_FallAndLandStep,
    GiantBee_FallAndLandStepCopy,
    GiantBee_FallAndLandStepCopy,
    GiantBee_FlinchInAirStep,
    GiantBee_SinkToFloor,
    GiantBee_SinkToFloor,
    GiantBee_StaggerStep,
    GiantBee_FallFromWallStep,
    GiantBee_FallFromCeilingStep,
    GiantBee_DieOnFloorStep,
    func_006A9040,
};

/* Hidden. */
EnemyStep D_0073CC90[5] = {
    GiantBee_StayHidden,
    GiantBee_StayHidden,
    GiantBee_WaitToAppearStep,
    GiantBee_AppearOnWallNowStep,
    GiantBee_AppearOnWallStep,
};

/* Down. */
EnemyStep jtbl_006FC1B0[3] = {
    GiantBee_FadeAwayStep,
    GiantBee_GetUpStep,
    GiantBee_Respawn,
};
