/* FILE 1 ONLY | game > enemies > regis licker > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "regis_licker_steps.h"

/* Actions. */
EnemyStep D_006D6490[5] = {
    (EnemyStep)RegisLicker_Init,
    RegisLicker_RunIdleAction,
    RegisLicker_RunAttackAction,
    RegisLicker_RunHurtAction,
    RegisLicker_RunDownAction,
};

/* Attacks. */
EnemyStep jtbl_006D64C0[4] = {
    RegisLicker_PitchedAttackStep,
    RegisLicker_TongueSnare,
    RegisLicker_PullHeldVictim,
    RegisLicker_TripleSlash,
};
