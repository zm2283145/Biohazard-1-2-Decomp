/* FILE 2 ONLY | game > enemies > regis licker > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "regis_licker_steps.h"

/* Actions. */
EnemyStep D_006D6490[5] = {
    RegisLicker_Init,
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

/* Idle. */
EnemyStep jtbl_006D64A8[3] = {
    RegisLicker_IdleStep,
    RegisLicker_TurnToFaceTargetStep,
    RegisLicker_WaitInvulnerableStep,
};

/* Hurt. */
EnemyStep jtbl_006D64D0[3] = {
    RegisLicker_Flinch,
    (EnemyStep)RegisLicker_FlinchSecondStep,
    (EnemyStep)RegisLicker_FlinchThirdStep,
};
