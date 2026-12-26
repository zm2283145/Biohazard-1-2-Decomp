/* FILE 2 ONLY | game > enemies > alpha hunter > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "alpha_hunter_steps.h"

/* Actions. */
EnemyStep D_0071CE80[11] = {
    AlphaHunter_InitF2,
    AlphaHunter_RunMoveActionF2,
    (EnemyStep)AlphaHunter_RunTurnActionF2,
    (EnemyStep)AlphaHunter_RunHurtActionF2,
    (EnemyStep)AlphaHunter_RunDownActionF2,
    (EnemyStep)AlphaHunter_RunHiddenActionF2,
    (EnemyStep)AlphaHunter_UnusedActionF2,
    func_005EEB50,
    (EnemyStep)AlphaHunter_UnusedActionF2,
    (EnemyStep)AlphaHunter_UnusedActionF2,
    (EnemyStep)AlphaHunter_RunResetActionF2,
};

/* Movement. */
EnemyStep D_0071CEB0[12] = {
    AlphaHunter_IdleF2,
    (EnemyStep)AlphaHunter_Roam,
    (EnemyStep)AlphaHunter_StandAndAimF2,
    AlphaHunter_ChaseTarget,
    AlphaHunter_ApproachTarget,
    AlphaHunter_RunAfterTargetF2,
    func_005EAFE0,
    func_005EB2D0,
    AlphaHunter_BackAwayStep,
    AlphaHunter_PlayMotion6ThenChoose,
    AlphaHunter_WaitAndWatch,
    (EnemyStep)AlphaHunter_GlideToSentPose,
};

/* Turning. */
ActorDStep jtbl_0071CEE0[6] = {
    AlphaHunter_TurnAroundStep0F2,
    AlphaHunter_TurnAroundStep1,
    AlphaHunter_TurnAroundStep2F2,
    AlphaHunter_TurnAroundStep3,
    func_005EBF50,
    AlphaHunter_TurnAroundStep5,
};

/* After a hit. */
ActorDStep jtbl_0071CF00[10] = {
    AlphaHunter_FlinchF2,
    (ActorDStep)AlphaHunter_StaggerFromHit,
    func_005EC680,
    AlphaHunter_HopFromHit,
    (ActorDStep)AlphaHunter_FallAfterHit,
    AlphaHunter_KnockedDownF2,
    func_005ECEB0,
    func_005ED090,
    (ActorDStep)AlphaHunter_RecoilThenRecoverOrDie,
    (ActorDStep)AlphaHunter_ResumeChaseF2,
};

/* Down. */
ActorDStep jtbl_0071CF50[5] = {
    AlphaHunter_LieDownPosture2F2,
    AlphaHunter_GetUpPosture2F2,
    AlphaHunter_LieDownPosture1F2,
    AlphaHunter_GetUpPosture1F2,
    AlphaHunter_FadeOutAndRelocate,
};

/* Hidden. */
ActorDStep jtbl_0071CF70[7] = {
    AlphaHunter_HideF2,
    AlphaHunter_HideF2,
    (ActorDStep)AlphaHunter_AppearAfterDelay,
    (ActorDStep)AlphaHunter_WaitForEventFlag,
    (ActorDStep)AlphaHunter_RiseAndDropIn,
    func_005EE6E0,
    AlphaHunter_WaitForSetThenIdle,
};
