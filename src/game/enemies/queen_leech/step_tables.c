/* BOTH GAMES | game > enemies > queen leech > step_tables.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "queen_leech_steps.h"

/* Actions. */
EnemyStep D_006FB870[6] = {
    QueenLeech_Init,
    QueenLeech_RunMovingAction,
    QueenLeech_RunAttackAction,
    QueenLeech_RunHurtAction,
    QueenLeech_PlayDeath,
    QueenLeech_GlideToSavedSpotStep,
};

/* Movement. */
EnemyStep jtbl_006FB890[7] = {
    QueenLeech_WaitIdleStep,
    QueenLeech_WaitIdleStep,
    QueenLeech_AlertStep,
    QueenLeech_WatchTargetStep,
    QueenLeech_WatchPlayersStep,
    QueenLeech_EnterAttackStep,
    (EnemyStep)QueenLeech_WatchPlayersInvulnerable,
};

/* Attacks. */
EnemyStep jtbl_006FB8B0[4] = {
    QueenLeech_AttackWithWindupStep,
    QueenLeech_AttackStep,
    QueenLeech_SpitStep,
    QueenLeech_AttackStep,
};

/* After a hit. */
EnemyStep jtbl_006FB8C0[7] = {
    QueenLeech_Flinch,
    QueenLeech_Flinch,
    QueenLeech_StaggerStep,
    QueenLeech_Flinch,
    QueenLeech_Flinch,
    QueenLeech_Flinch,
    QueenLeech_Flinch,
};
