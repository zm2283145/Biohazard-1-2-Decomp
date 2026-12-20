/* FILE 1 ONLY | game > enemies > alpha hunter > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "alpha_hunter_steps.h"

/* Actions. */
EnemyStep D_006DAE20[11] = {
    AlphaHunter_Init,
    AlphaHunter_RunMoveAction,
    AlphaHunter_RunTurnAction,
    AlphaHunter_RunHurtAction,
    AlphaHunter_RunDownAction,
    AlphaHunter_RunHiddenAction,
    (EnemyStep)AlphaHunter_UnusedAction,
    AlphaHunter_RunEntranceAction,
    (EnemyStep)AlphaHunter_UnusedAction,
    (EnemyStep)AlphaHunter_UnusedAction,
    AlphaHunter_RunResetAction,
};

/* Movement. */
EnemyStep D_006DAE50[13] = {
    AlphaHunter_Idle,
    AlphaHunter_Roam,
    AlphaHunter_StandAndAim,
    AlphaHunter_ChaseTarget,
    AlphaHunter_ApproachTarget,
    AlphaHunter_RunAfterTarget,
    AlphaHunter_HopForward,
    AlphaHunter_BackHop,
    AlphaHunter_BackAwayStep,
    AlphaHunter_PlayMotion6ThenChoose,
    AlphaHunter_WaitAndWatch,
    (EnemyStep)AlphaHunter_GlideToSentPose,
    AlphaHunter_TurnInPlaceStep,
};

/* Turning. */
EnemyStep jtbl_006DAE90[6] = {
    AlphaHunter_TurnAroundStep0,
    AlphaHunter_TurnAroundStep1,
    AlphaHunter_TurnAroundStep2,
    AlphaHunter_TurnAroundStep3,
    AlphaHunter_TurnAndPounce,
    AlphaHunter_TurnAroundStep5,
};

/* After a hit. */
EnemyStep jtbl_006DAEB0[10] = {
    AlphaHunter_Flinch,
    AlphaHunter_StaggerFromHit,
    AlphaHunter_RecoverFromHit,
    tick_actor_60f710_primary_three_secondary_three_ballistic_recoil_candidate,
    AlphaHunter_FallAfterHit,
    AlphaHunter_KnockedDown,
    AlphaHunter_FallAfterStrongHit,
    tick_actor_60f710_primary_three_secondary_seven_ballistic_terminal_recoil_candidate,
    AlphaHunter_RecoilThenRecoverOrDie,
    (EnemyStep)AlphaHunter_ResumeChase,
};

/* Down. */
EnemyStep jtbl_006DAEE0[5] = {
    AlphaHunter_LieDownPosture2,
    AlphaHunter_GetUpPosture2,
    AlphaHunter_LieDownPosture1,
    AlphaHunter_GetUpPosture1,
    AlphaHunter_FadeOutAndRelocate,
};

/* Hidden. */
EnemyStep jtbl_006DAF00[5] = {
    AlphaHunter_Hide,
    AlphaHunter_Hide,
    AlphaHunter_AppearAfterDelay,
    AlphaHunter_WaitForEventFlag,
    AlphaHunter_RiseAndDropIn,
};

/* Entering the room. */
EnemyStep jtbl_006DAF30[4] = {
    func_005E2340,
    AlphaHunter_AppearAtStoredPlace,
    (EnemyStep)AlphaHunter_EntranceStep2,
    tick_actor_60f710_primary_seven_endpoint_or_point_selected_interaction_candidate,
};
