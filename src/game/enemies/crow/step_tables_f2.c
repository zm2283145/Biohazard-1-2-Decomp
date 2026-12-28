/* FILE 2 ONLY | game > enemies > crow > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "crow_steps.h"

/* Actions. */
EnemyStep D_0071A160[11] = {
    func_005B5900,
    Enemy_StepWithInterest10,
    Crow_AttackF2,
    Crow_RunHurtAction,
    Crow_Down,
    Crow_Waiting,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    func_005B96A0,
};
