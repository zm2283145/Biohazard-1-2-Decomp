/* FILE 2 ONLY | game > enemies > zombie > type_45_steps_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "type_45_steps.h"

EnemyStep D_0071CC50[12] = {
    func_005E4D50,
    Enemy45_Move,
    (EnemyStep)dispatch_step_5E5ED0,
    (EnemyStep)dispatch_step_5E6640,
    (EnemyStep)dispatch_step_5E68A0,
    Zombie_RunSpecialStep,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)dispatch_step_5E7790,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)dispatch_step_5E8AB0,
    (EnemyStep)Enemy_PlayLoopingMotion,
};
