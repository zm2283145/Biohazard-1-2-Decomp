/* FILE 1 ONLY | game > enemies > gamma hunter > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "gamma_hunter_steps.h"

/* Actions. */
EnemyStep D_006D6230[5] = {
    GammaHunter_Init,
    GammaHunter_Move,
    GammaHunter_Attack,
    GammaHunter_Hurt,
    GammaHunter_Down,
};
