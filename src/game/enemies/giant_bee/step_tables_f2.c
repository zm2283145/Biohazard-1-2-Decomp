/* FILE 2 ONLY | game > enemies > giant bee > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "giant_bee_steps.h"

/* Actions. */
EnemyStep gGiantBeeActionsF2[11] = {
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

/* Hidden. */
EnemyStep D_0073CC90[5] = {
    GiantBee_StayHidden,
    GiantBee_StayHidden,
    GiantBee_WaitToAppearStep,
    GiantBee_AppearOnWallNowStep,
    GiantBee_AppearOnWallStep,
};
