/* FILE 1 ONLY | game > enemies > giant bee > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "giant_bee_steps.h"

/* Actions. */
EnemyStep D_006FC210[11] = {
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
    GiantBee_DieInAir,
};
