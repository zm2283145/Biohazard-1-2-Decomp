/* FILE 2 ONLY | game > enemies > dog > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "dog_steps.h"

/* Actions. */
EnemyStep D_006DA8A0[6] = {
    func_005DAD30,
    Dog_RunMoveActionF2,
    func_005DBEC0,
    (EnemyStep)Dog_RunHurtActionF2,
    (EnemyStep)Dog_RunDownActionF2,
    (EnemyStep)Dog_RunHiddenActionF2,
};

/* Movement. */
EnemyStep D_0071C590[9] = {
    Dog_SearchIdleStepF2,
    func_005DB170,
    Dog_MoveStep3,
    func_005DB3C0,
    func_005DB5B0,
    Dog_MoveStep6,
    Dog_IdleWaitStepF2,
    func_005DBB40,
    Dog_GlideToSentPose,
};

/* After a hit. */
ActorDStep jtbl_0071C5D0[5] = {
    Dog_FlinchF2,
    Dog_TurnBackToAttackerStepF2,
    (ActorDStep)Dog_RecoilStepF2,
    (ActorDStep)Dog_FallDownStepF2,
    Dog_StepBallisticRecoilF2,
};

/* Down. */
ActorDStep jtbl_0071C5F0[6] = {
    Dog_PlayHurtMotionF2,
    Dog_LieDownAndTwitchF2,
    Dog_GetUpStepF2,
    Dog_PlayFallMotion,
    (ActorDStep)Dog_LieDownStepF2,
    Dog_FadeAwayStepF2,
};

/* Hidden. */
ActorDStep jtbl_0071C610[5] = {
    Dog_WaitForSignalStepF2,
    (ActorDStep)Dog_WakeUpStep,
    (ActorDStep)Dog_WaitOutDelayStep,
    func_005DDB90,
    Dog_HiddenReturnStepF2,
};
