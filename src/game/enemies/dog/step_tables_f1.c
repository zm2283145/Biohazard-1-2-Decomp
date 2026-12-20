/* FILE 1 ONLY | game > enemies > dog > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "dog_steps.h"

/* Actions. */
EnemyStep D_006DA8A0[6] = {
    Dog_Setup,
    Dog_RunMoveAction,
    Dog_Attack,
    Dog_RunHurtAction,
    Dog_RunDownAction,
    Dog_RunHiddenAction,
};

/* Movement. */
EnemyStep D_006DA8C0[16] = {
    Dog_MoveStep0,
    func_005D49A0,
    Dog_MoveStep2,
    Dog_MoveStep3,
    Dog_ChaseStep,
    tick_actor_6055e0_secondary_five_approach_obstacle_and_reversal_candidate,
    Dog_MoveStep6,
    Dog_MoveStep7,
    Dog_MoveStep8,
    Dog_CircleTargetStep,
    Dog_WatchTargetStep,
    Dog_WatchTargetLoopStep,
    Dog_TurnToTargetStep,
    (EnemyStep)Dog_EmptyMoveStep13,
    (EnemyStep)Dog_EmptyMoveStep14,
    Dog_GlideToSentPose,
};

/* After a hit. */
EnemyStep jtbl_006DA910[6] = {
    Dog_Flinch,
    Dog_ThrowBackStep,
    Dog_RecoilStep,
    Dog_FallDownStep,
    Dog_StepBallisticRecoil,
    Dog_TumbleOffLedgeStep,
};

/* Down. */
EnemyStep jtbl_006DA930[6] = {
    Dog_PlayFallMotion,
    Dog_LieDownAndTwitch,
    Dog_GetUpStep,
    Dog_DownStep3,
    Dog_DownStep4,
    Dog_FadeAwayStep,
};

/* Hidden. */
EnemyStep jtbl_006DA950[6] = {
    Dog_WaitForSignalStep,
    Dog_WakeUpStep,
    Dog_WaitOutDelayStep,
    tick_actor_primary_five_secondary_three_scaled_spawn_fall_and_resume_candidate,
    Dog_AmbushRestStep,
    Dog_HiddenReturnStep,
};

/* Attacking. */
EnemyStep jtbl_006DA900[3] = {
    func_005D5C20,
    Dog_LungeAndGrabStep,
    Dog_BiteHeldTarget,
};
