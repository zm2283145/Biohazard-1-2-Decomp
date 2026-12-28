/* FILE 2 ONLY | game > enemies > gamma hunter > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "gamma_hunter_steps.h"

EnemyStep D_00718440[5] = {
    func_0057E910,
    GammaHunter_Move,
    GammaHunter_Attack,
    GammaHunter_Hurt,
    GammaHunter_Down,
};
