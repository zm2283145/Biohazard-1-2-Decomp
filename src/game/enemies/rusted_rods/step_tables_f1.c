/* FILE 1 ONLY | game > enemies > rusted rods > step_tables_f1.c */
/* RustedRods_Update calls the current action on the cluster. */
#include "rusted_rods_steps.h"

/* Actions. */
EnemyStep D_006D5B70[6] = {
    (EnemyStep)RustedRods_SetUpFromParent,
    (EnemyStep)RustedRods_RunFirstStepTable,
    (EnemyStep)func_0055EF20,
    (EnemyStep)RustedRods_StartDropAhead,
    RustedRods_PlayHoldMotionStep,
    (EnemyStep)RustedRods_Hide,
};
