#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > dog_steps.h */
#ifndef DOG_STEPS_H
#define DOG_STEPS_H

/* The dog actions and the steps they dispatch. */
#include "enemy_step.h"
#ifdef VERSION_F1
#include "dog_f1.h"
#else
#include "actor_d_step.h"
#endif

/* Movement. */
void Dog_MoveStep3(Thing *t);
void Dog_MoveStep6(Thing *t);
void Dog_GlideToSentPose(Thing *t);

/* Hidden. */
void Dog_WakeUpStep(Thing *t);
void Dog_WaitOutDelayStep(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void Dog_Setup(Thing *t);
void Dog_RunMoveAction(Thing *t);
void Dog_Attack(Thing *t);
void Dog_RunHurtAction(Thing *t);
void Dog_RunDownAction(Thing *t);
void Dog_RunHiddenAction(Thing *t);

/* Movement. */
void Dog_IdleStep(Thing *t);
void Dog_RoamStep(Thing *t);
void Dog_MoveStep2(Thing *t);
void Dog_ChaseStep(Thing *t);
void Dog_RushTargetStep(Thing *t);
void Dog_ApproachTargetStep(Thing *t);
void Dog_MoveStep8(Thing *t);
void Dog_CircleTargetStep(Thing *t);
void Dog_WatchTargetStep(Thing *t);
void Dog_WatchTargetLoopStep(Thing *t);
void Dog_TurnToTargetStep(Thing *t);
void Dog_EmptyMoveStep13(void);
void Dog_EmptyMoveStep14(void);

/* After a hit. */
void Dog_Flinch(Thing *t);
void Dog_ThrowBackStep(Thing *t);
void Dog_RecoilStep(Thing *t);
void Dog_FallDownStep(Thing *t);
void Dog_TumbleOffLedgeStep(Thing *t);

/* Down. */
void Dog_PlayFallMotion(Thing *t);
void Dog_GetUpStep(Thing *t);
void Dog_DownStep3(Thing *t);
void Dog_DownStep4(Thing *t);
void Dog_FadeAwayStep(Thing *t);

/* Hidden. */
void Dog_WaitForSignalStep(Thing *t);
void Dog_DropInStep(Thing *t);
void Dog_AmbushRestStep(Thing *t);
void Dog_HiddenReturnStep(Thing *t);
#else

/* Actions. */
void Dog_StartF2();
void Dog_RunMoveActionF2(Thing *t);
void Dog_RunAttackActionF2();
void Dog_RunHurtActionF2(ActorD *a);
void Dog_RunDownActionF2(ActorD *a);
void Dog_RunHiddenActionF2(ActorD *a);

/* Movement. */
void Dog_SearchIdleStepF2(Thing *t);
void Dog_RoamStepF2();
void Dog_ChaseStepF2();
void Dog_StepRunToTarget();
void Dog_IdleWaitStepF2(Thing *t);
void Dog_StepTurnRound();

/* After a hit. */
void Dog_FlinchF2(ActorD *a);
void Dog_TurnBackToAttackerStepF2(ActorD *a);
void Dog_RecoilStepF2(Thing *t);
void Dog_FallDownStepF2(Thing *t);
void Dog_StepBallisticRecoilF2();

/* Down. */
void Dog_PlayHurtMotionF2(ActorD *a);
void Dog_LieDownAndTwitchF2();
void Dog_GetUpStepF2(ActorD *a);
void Dog_PlayFallMotion(ActorD *a);
void Dog_LieDownStepF2(Thing *t);
void Dog_FadeAwayStepF2(ActorD *a);

/* Hidden. */
void Dog_WaitForSignalStepF2(ActorD *a);
void Dog_DropInStepF2();
void Dog_HiddenReturnStepF2(ActorD *a);
#endif

/* Attacking. */
#ifdef VERSION_F1
void Dog_LeapAttackStep(Thing *t);
void Dog_LungeAndGrabStep(Thing *t);
#endif

#endif

#else
#ifndef DOG_STEPS_H
#define DOG_STEPS_H

/* The dog actions and the steps they dispatch. */
#include "enemy_step.h"
#ifdef VERSION_F1
#include "dog_f1.h"
#else
#include "actor_d_step.h"
#endif

/* Movement. */
void Dog_MoveStep3(Thing *t);
void Dog_MoveStep6(Thing *t);
void Dog_GlideToSentPose(Thing *t);

/* Hidden. */
void Dog_WakeUpStep(Thing *t);
void Dog_WaitOutDelayStep(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void Dog_Setup(Thing *t);
void Dog_RunMoveAction(Thing *t);
void Dog_Attack(Thing *t);
void Dog_RunHurtAction(Thing *t);
void Dog_RunDownAction(Thing *t);
void Dog_RunHiddenAction(Thing *t);

/* Movement. */
void Dog_MoveStep0(Thing *t);
void Dog_MoveStep1(Thing *t);
void Dog_MoveStep2(Thing *t);
void Dog_ChaseStep(Thing *t);
/* match: empty parameter list lets Dog_RushTargetStep take DogRushView * without a cast CSE. */
void Dog_RushTargetStep();
void Dog_MoveStep7(Thing *t);
void Dog_MoveStep8(Thing *t);
void Dog_CircleTargetStep(Thing *t);
void Dog_WatchTargetStep(Thing *t);
void Dog_WatchTargetLoopStep(Thing *t);
void Dog_TurnToTargetStep(Thing *t);
void Dog_EmptyMoveStep13(void);
void Dog_EmptyMoveStep14(void);

/* After a hit. */
void Dog_Flinch(Thing *t);
void Dog_ThrowBackStep(Thing *t);
void Dog_RecoilStep(Thing *t);
void Dog_FallDownStep(Thing *t);
void Dog_TumbleOffLedgeStep(Thing *t);

/* Down. */
void Dog_PlayFallMotion(Thing *t);
void Dog_GetUpStep(Thing *t);
void Dog_DownStep3(Thing *t);
void Dog_DownStep4(Thing *t);
void Dog_FadeAwayStep(Thing *t);

/* Hidden. */
void Dog_WaitForSignalStep(Thing *t);
void Dog_DropInStep(Thing *t);
void Dog_AmbushRestStep(Thing *t);
void Dog_HiddenReturnStep(Thing *t);
#else

/* Actions. */
void func_005DAD30(Thing *t);
void Dog_RunMoveActionF2(Thing *t);
void func_005DBEC0(Thing *t);
void Dog_RunHurtActionF2(ActorD *a);
void Dog_RunDownActionF2(ActorD *a);
void Dog_RunHiddenActionF2(ActorD *a);

/* Movement. */
void Dog_SearchIdleStepF2(Thing *t);
void func_005DB170(Thing *t);
void func_005DB3C0(Thing *t);
void func_005DB5B0(Thing *t);
void Dog_IdleWaitStepF2(Thing *t);
void func_005DBB40(Thing *t);

/* After a hit. */
void Dog_FlinchF2(ActorD *a);
void Dog_TurnBackToAttackerStepF2(ActorD *a);
void Dog_RecoilStepF2(Thing *t);
void Dog_FallDownStepF2(Thing *t);
void Dog_StepBallisticRecoilF2(ActorD *a);

/* Down. */
void Dog_PlayHurtMotionF2(ActorD *a);
void Dog_LieDownAndTwitchF2(ActorD *a);
void Dog_GetUpStepF2(ActorD *a);
void Dog_PlayFallMotion(ActorD *a);
void Dog_LieDownStepF2(Thing *t);
void Dog_FadeAwayStepF2(ActorD *a);

/* Hidden. */
void Dog_WaitForSignalStepF2(ActorD *a);
void func_005DDB90(ActorD *a);
void Dog_HiddenReturnStepF2(ActorD *a);
#endif

/* Attacking. */
#ifdef VERSION_F1
/* match: empty parameter list lets Dog_LeapAttackStep take DogLeapView * without a cast CSE. */
void Dog_LeapAttackStep();
void Dog_LungeAndGrabStep(Thing *t);
#endif

#endif

#endif
