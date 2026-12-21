/* FILE 1 ONLY | game > enemies > thanatos > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "thanatos_steps.h"

/* Actions. */
EnemyStep D_00707AB0[11] = {
    Thanatos_SetUp,
    Thanatos_Roam,
    Thanatos_Attack,
    Thanatos_Hurt,
    tick_actor_6f18a0_primary_four,
    Thanatos_Wait,
    Thanatos_Chase,
    func_006C23B0,
    Thanatos_GoToNextRoom,
    Thanatos_ComeIntoRoom,
    Thanatos_Hidden,
};

/* Roaming. */
EnemyStep jtbl_00707AE0[5] = {
    Thanatos_WanderStep,
    Thanatos_TurnAndWaitStep,
    Thanatos_RouteAheadStep,
    Thanatos_RouteAheadStep,
    Thanatos_ReturnHomeStep,
};

/* Attacks. */
EnemyStep D_00707B10[4] = {
    Thanatos_StrikeStep,
    Thanatos_StrikeStep,
    Thanatos_TurnAndWatchTarget,
    Thanatos_StrikeStep,
};

/* After a hit. */
EnemyStep jtbl_00707B20[6] = {
    Thanatos_Flinch,
    tick_actor_6f18a0_alternate_directional,
    tick_actor_6f18a0_alternate_directional,
    tick_actor_6f18a0_primary_three_fixed,
    Thanatos_StaggerAndHold,
    Thanatos_Flinch,
};

/* Waiting. */
EnemyStep D_00707AF8[3] = {
    Thanatos_WaitStep,
    Thanatos_WaitStep,
    Thanatos_WaitStep,
};

/* Entering the room. */
EnemyStep jtbl_00707B38[3] = {
    Thanatos_StepDoorBreakthrough,
    func_006C3940,
    Thanatos_PauseAfterEntryStep,
};
