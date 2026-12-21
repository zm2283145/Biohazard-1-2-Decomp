/* FILE 1 ONLY | game > enemies > gamma hunter > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "gamma_hunter_steps.h"

/* Actions. */
EnemyStep D_006D6230[5] = {
    GammaHunter_Init,
    GammaHunter_Move,
    GammaHunter_Attack,
    GammaHunter_Hurt,
    GammaHunter_Down,
};

/* Movement. */
EnemyStep D_006D6250[9] = {
    GammaHunter_IdleCycle,
    GammaHunter_WalkRoute,
    GammaHunter_TurnInPlaceStep,
    GammaHunter_IdleStep,
    GammaHunter_ChaseTarget,
    (EnemyStep)GammaHunter_SideStepTurnStep,
    GammaHunter_LeapStep,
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
