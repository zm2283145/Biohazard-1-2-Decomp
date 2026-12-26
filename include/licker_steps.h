#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > licker_steps.h */
#ifndef LICKER_STEPS_H
#define LICKER_STEPS_H

/* The licker actions and the steps they dispatch. */
#include "enemy_step.h"
#include "licker.h"
#ifdef VERSION_F2
#include "actor_d_step.h"
#endif

/* Actions. */
void Licker_RunMovingAction(Thing *t);

/* Movement. */
void Licker_IdleStep(Thing *t);
void Licker_LookAroundStep(DrawObjFull *o);
void tick_spin_in_place(Thing *t);
void Licker_TurnToFaceTargetStep(Thing *t);
void Licker_IdleThenChooseStep(Thing *t);
void Licker_CrouchWaitStep(DrawObjFull *o);
void Licker_JumpDownStep(DrawObjFull *o);
void Licker_ChangeSurfaceStep(Thing *t);
void Licker_WalkOntoCeilingStep(Thing *t);

/* Attacks. */
void Licker_ReachForTargetStep(DrawObjFull *o);

/* After a hit. */
void Licker_RecoilStep(Thing *t);
void Licker_RecoilFallStep(Thing *t);
void Licker_KnockedOffSurfaceStep();
void Licker_FallFromSurfaceStep(DrawObjFull *o);

/* Down. */
void Licker_LieDownStep(Thing *t);

/* Hidden. */
void Licker_HiddenSignalStep(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void Licker_Init(Thing *t);
void Licker_RunAttackAction(Thing *t);
void Licker_RunHurtAction(Thing *t);
void Licker_RunDownAction(Thing *t);
void Licker_RunHiddenAction(Thing *t);

/* Movement. */
void Licker_WalkRouteStep(Thing *t);
void Licker_ChaseWithMotion6(Thing *o);
void Licker_ChaseWithMotion7(Thing *o);
void Licker_SideStepTurnStep(Thing *t);
void Licker_SideStepOppositeStep(Thing *t);
void Licker_TurnAwayStep(Thing *t);
void Licker_BackAwayStep(Thing *t);
void Licker_SideStepTurnRepeatStep(Thing *t);
void Licker_WalkToGoalStep(Thing *t);
void Licker_RestWhileFlagStep(Thing *t);
void Licker_ReachForGoalStep(DrawObjFull *o);
void Licker_GlideToSentPose(Thing *t);

/* Attacks. */
void Licker_MeleeAttackStep(Thing *t);
void Licker_PounceStep(Thing *t);
void Licker_HoldTargetStep();

/* After a hit. */
void Licker_Flinch(Thing *t);

/* Down. */
void Licker_FallDownStep(Thing *t);
void Licker_ReviveA(Thing *o);
void Licker_CollapseA(Thing *o);
void Licker_LieStep(Thing *t);
void Licker_ReviveB(Thing *o);
void Licker_CollapseB(Thing *o);
void Licker_LieOtherSideStep(Thing *t);
void Licker_FadeOutStep(Thing *t);

/* Hidden. */
void Licker_WaitToComeOutStep(Thing *t);
void Licker_ReturnFromHidingStep(Thing *t);
void Licker_DropInStep(Thing *t);
void Licker_WalkInStep(Thing *t);
void Licker_HideStep(Thing *t);
#else

/* Actions. */
void func_005F8440(Thing *t);
void Licker_RunAttackAction(ActorD *a);
void Licker_RunHurtAction(ActorD *a);
void Licker_RunDownAction(ActorD *a);
void Licker_RunHiddenAction(ActorD *a);

/* Movement. */
void Licker_WalkRouteStep(Thing *t);
void Licker_ChaseWalkStep(Thing *t);
void Licker_ChaseRunStep(Thing *t);
void Licker_SideStepTurnStep(ActorD *a);
void Licker_SideStepTurnRepeatStep(ActorD *a);
void Licker_GlideToSavedPointStep(ActorD *a);

/* Attacks. */
void Licker_MeleeAttackStep(ActorD *a);
void Licker_PounceStep(Thing *t);
void Licker_HoldTargetStep();

/* After a hit. */
void Licker_Flinch(ActorD *a);

/* Down. */
void Licker_FallDownStep(ActorD *a);
void Licker_ReviveStep(Thing *t);
void Licker_StepFallAndLie();
void Licker_LieStep(ActorD *a);
void Licker_ReviveOtherSideStep(Thing *t);
void Licker_StepFallAndLieOtherSide();
void Licker_LieOtherSideStep(ActorD *a);
void Licker_FadeOutStep(ActorD *a);

/* Hidden. */
void Licker_HiddenStepEmpty(ActorD *a);
void Licker_HiddenStepEmptyOne(void);
void Licker_HiddenStepEmptyTwo(void);
void Licker_HiddenStepEmptyThree(void);
void Licker_HideStep(ActorD *a);
#endif

#endif

#else
#ifndef LICKER_STEPS_H
#define LICKER_STEPS_H

/* The licker actions and the steps they dispatch. */
#include "enemy_step.h"
#include "licker.h"
#ifdef VERSION_F2
#include "actor_d_step.h"
#endif

/* Actions. */
void Licker_RunMovingAction(Thing *t);

/* Movement. */
void Licker_IdleStep(Thing *t);
void Licker_LookAroundStep(DrawObjFull *o);
void tick_spin_in_place(Thing *t);
void Licker_TurnToFaceTargetStep(Thing *t);
void Licker_IdleThenChooseStep(Thing *t);
void Licker_CrouchWaitStep(DrawObjFull *o);
void Licker_JumpDownStep(DrawObjFull *o);
void Licker_ChangeSurfaceStep(Thing *t);
void Licker_WalkOntoCeilingStep(Thing *t);

/* Attacks. */
void Licker_ReachForTargetStep(DrawObjFull *o);

/* After a hit. */
void Licker_RecoilStep(Thing *t);
void Licker_RecoilFallStep(Thing *t);
void Licker_KnockedOffSurfaceStep(Thing *t);
void Licker_FallFromSurfaceStep(DrawObjFull *o);

/* Down. */
void Licker_LieDownStep(Thing *t);

/* Hidden. */
void Licker_HiddenSignalStep(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void initialize_actor_61c3e0_channels_surface_basis_and_saved_activation_candidate(Thing *t);
void Licker_RunAttackAction(Thing *t);
void Licker_RunHurtAction(Thing *t);
void Licker_RunDownAction(Thing *t);
void Licker_RunHiddenAction(Thing *t);

/* Movement. */
void Licker_WalkRouteStep(Thing *t);
void tick_actor_61c3e0_primary_one_secondary(Thing *o);
void tick_actor_61c3e0_primary_one_motion7(Thing *o);
void Licker_SideStepTurnStep(Thing *t);
void Licker_SideStepOppositeStep(Thing *t);
void Licker_TurnAwayStep(Thing *t);
void Licker_BackAwayStep(Thing *t);
void Licker_SideStepTurnRepeatStep(Thing *t);
void Licker_WalkToGoalStep(Thing *t);
void Licker_RestWhileFlagStep(Thing *t);
void Licker_ReachForGoalStep(DrawObjFull *o);
void tick_actor_61c3e0_primary_one_secondary_twenty_one_twenty_step_snapshot_restore_candidate(Thing *t);

/* Attacks. */
void Licker_MeleeAttackStep(Thing *t);
void Licker_PounceStep(Thing *t);
void Licker_HoldTargetStep(Thing *t);

/* After a hit. */
void Licker_Flinch(Thing *t);

/* Down. */
void Licker_FallDownStep(Thing *t);
void tick_actor_61c3e0_primary_four_motion2a(Thing *o);
void tick_actor_61c3e0_primary_four_motion2b(Thing *o);
void Licker_LieStep(Thing *t);
void tick_actor_61c3e0_primary_four_motion2e(Thing *o);
void tick_actor_61c3e0_primary_four_motion2f(Thing *o);
void Licker_LieOtherSideStep(Thing *t);
void Licker_FadeOutStep(Thing *t);

/* Hidden. */
void Licker_WaitToComeOutStep(Thing *t);
void Licker_ReturnFromHidingStep(Thing *t);
void Licker_DropInStep(Thing *t);
void Licker_WalkInStep(Thing *t);
void Licker_HideStep(Thing *t);
#else

/* Actions. */
void func_005F8440(Thing *t);
void Licker_RunAttackAction(ActorD *a);
void Licker_RunHurtAction(ActorD *a);
void Licker_RunDownAction(ActorD *a);
void Licker_RunHiddenAction(ActorD *a);

/* Movement. */
void Licker_WalkRouteStep(Thing *t);
void Licker_ChaseWalkStep(Thing *t);
void Licker_ChaseRunStep(Thing *t);
void Licker_SideStepTurnStep(ActorD *a);
void Licker_SideStepTurnRepeatStep(ActorD *a);
void Licker_GlideToSavedPointStep(ActorD *a);

/* Attacks. */
void Licker_MeleeAttackStep(ActorD *a);
void Licker_PounceStep(Thing *t);
void Licker_HoldTargetStep(ActorD *a);

/* After a hit. */
void Licker_Flinch(ActorD *a);

/* Down. */
void Licker_FallDownStep(ActorD *a);
void Licker_ReviveStep(Thing *t);
void func_005FB5D0(ActorD *a);
void Licker_LieStep(ActorD *a);
void Licker_ReviveOtherSideStep(Thing *t);
void func_005FBA20(ActorD *a);
void Licker_LieOtherSideStep(ActorD *a);
void Licker_FadeOutStep(ActorD *a);

/* Hidden. */
void Licker_HiddenStepEmpty(ActorD *a);
void Licker_HiddenStepEmptyOne(void);
void Licker_HiddenStepEmptyTwo(void);
void Licker_HiddenStepEmptyThree(void);
void Licker_HideStep(ActorD *a);
#endif

#endif

#endif
