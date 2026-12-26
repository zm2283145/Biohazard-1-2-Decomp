/* FILE 2 ONLY | game > enemies > rusted rods > step_tables_f2.c */
#include "common.h"
/* RustedRods_Update calls the current action on the cluster. */
#include "rusted_rods_steps.h"

/* Actions. */
EnemyStep D_006D5B70[6] = {
    (EnemyStep)RustedRods_SetUpFromParent,
    (EnemyStep)RustedRods_RunFirstStepTable,
    (EnemyStep)RustedRods_RunSecondStepTable,
    (EnemyStep)RustedRods_StartDropAhead,
    RustedRods_PlayHoldMotionStep,
    (EnemyStep)RustedRods_Hide,
};
