/* FILE 2 ONLY | game > enemies > g mutant > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "g_mutant_steps.h"

/* Actions. */
EnemyStep D_00721240[7] = {
    GMutant_Init,
    GMutant_Move,
    GMutant_Attack,
    GMutant_Hurt,
    GMutant_Dead,
    GMutant_FollowTarget,
    GMutant_GlideToSentPose,
};

/* Movement. */
EnemyStep D_006E0500[7] = {
    GMutant_StandStep,
    GMutant_WalkAlongRoute,
    GMutant_WalkAlongRoute,
    GMutant_WalkStep,
    GMutant_WalkStepFlagSpeed,
    GMutant_MoveStep5,
    GMutant_PlayMotion7Step,
};

/* After a hit. */
EnemyStep jtbl_00721290[7] = {
    GMutant_Flinch,
    GMutant_HurtHard,
    GMutant_HeavyHitSequence,
    GMutant_StaggerSequence,
    GMutant_Stagger,
    GMutant_PlayMotion6Step,
    GMutant_HeavyHitSequence,
};

/* Death. */
EnemyStep D_006E0550[7] = {
    GMutant_DieBySide,
    GMutant_Die,
    GMutant_DieBySide,
    GMutant_DieBySide,
    GMutant_DieBySide,
    GMutant_DieBySide,
    GMutant_DieBySide,
};

/* Attacking. */
EnemyStep jtbl_006E0520[3] = {
    GMutant_PlayMotion7Step,
    GMutant_AttackStrike,
    GMutant_PlayMotion6Step,
};

/* Following the target. */
EnemyStep D_006E0570[3] = {
    GMutant_ChaseAlongRoute,
    GMutant_ChaseAlongRoute,
    GMutant_FollowStep2,
};
