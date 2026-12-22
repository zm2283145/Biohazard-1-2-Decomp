/* FILE 2 ONLY | game > enemies > gamma hunter > step_tables_f2.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "gamma_hunter_steps.h"

/* Actions. */
EnemyStep D_00718440[5] = {
    func_0057E910,
    GammaHunter_Move,
    GammaHunter_Attack,
    GammaHunter_Hurt,
    GammaHunter_Down,
};

/* Movement. */
EnemyStep D_00718460[8] = {
    GammaHunter_IdleCycle,
    GammaHunter_WalkRoute,
    GammaHunter_TurnInPlaceStep,
    GammaHunter_IdleStep,
    GammaHunter_ChaseTarget,
    (EnemyStep)GammaHunter_SideStepTurnStep,
    GammaHunter_LeapStep,
    GammaHunter_GlideToSavedSpot,
};

/* Attacks. */
EnemyStep jtbl_006D6280[8] = {
    GammaHunter_BehindAttackStep,
    GammaHunter_LungeFromWaterStep,
    GammaHunter_StepSwallowPull,
    GammaHunter_GrabAttackStep,
    GammaHunter_GrabSwallowFront,
    GammaHunter_GrabAttackOtherStep,
    GammaHunter_GrabSwallowJump,
    GammaHunter_SwipeStep,
};

/* After a hit. */
EnemyStep jtbl_006D62A0[4] = {
    GammaHunter_Flinch,
    GammaHunter_FlinchBySide,
    GammaHunter_FinishFall,
    primary_three_state3_ballistic_response_away_from_bound_entity_candidate,
};

/* Down. */
EnemyStep jtbl_006D62B0[9] = {
    GammaHunter_LieDownStep,
    GammaHunter_GetUpTurnedStep,
    func_00581630,
    func_005817F0,
    GammaHunter_GetUpStep,
    f2_func_00581A00,
    func_00581BA0,
    GammaHunter_GetUpLastStep,
    func_00581D90,
};
