/* FILE 2 ONLY | game > enemies > thanatos > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "thanatos_steps.h"

/* Actions. */
void Thanatos_WanderStep(Enemy *t);

EnemyStep D_0074C830[12] = {
    func_006CECE0,
    func_006CF640,
    func_006D0E20,
    Thanatos_Hurt,
    func_006D4680,
    func_006D09B0,
    (EnemyStep)tick_actor_follow_target,
    func_006D2760,
    func_006D2F00,
    func_006D3870,
    (EnemyStep)Thanatos_Hidden,
    (EnemyStep)func_006D5890,
};

/* Roaming. */
EnemyStep jtbl_0074C860[5] = {
    Thanatos_WanderStep,
    func_006CFCC0,
    Thanatos_RouteAheadStep,
    Thanatos_RouteAheadStep,
    Thanatos_ReturnHomeStep,
};

/* Attacks. */
EnemyStep D_0074C890[4] = {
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
EnemyStep D_0074C878[3] = {
    func_006D0A70,
    func_006D0A70,
    func_006D0A70,
};

/* Entering the room. */
EnemyStep jtbl_0074C8B8[3] = {
    Thanatos_StepDoorBreakthrough,
    func_006C3940,
    func_006D3F40,
};
