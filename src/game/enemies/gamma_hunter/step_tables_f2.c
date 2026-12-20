/* FILE 2 ONLY | game > enemies > gamma hunter > step_tables_f2.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "gamma_hunter_steps.h"

/* Actions. */
EnemyStep D_00718440[5] = {
    func_0057E910,
    GammaHunter_Move,
    GammaHunter_Attack,
    func_00580B60,
    f2_func_005813A0,
};

/* Movement. */
EnemyStep D_00718460[8] = {
    GammaHunter_IdleCycle,
    func_0057ED80,
    GammaHunter_TurnInPlaceStep,
    GammaHunter_IdleStep,
    GammaHunter_ChaseTarget,
    (EnemyStep)GammaHunter_SideStepTurnStep,
    func_0057AA10,
    GammaHunter_GlideToSavedSpot,
};

/* Attacks. */
EnemyStep jtbl_006D6280[8] = {
    GammaHunter_BehindAttackStep,
    func_0057FC50,
    func_00580000,
    func_00580360,
    func_00580490,
    func_00580710,
    func_00580840,
    GammaHunter_SwipeStep,
};
