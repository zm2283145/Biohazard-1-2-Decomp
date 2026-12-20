/* FILE 1 ONLY | game > enemies > licker > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "licker_steps.h"

/* Actions. */
EnemyStep D_006DBBA0[6] = {
    initialize_actor_61c3e0_channels_surface_basis_and_saved_activation_candidate,
    Licker_RunMovingAction,
    Licker_RunAttackAction,
    Licker_RunHurtAction,
    Licker_RunDownAction,
    Licker_RunHiddenAction,
};

/* Movement. */
EnemyStep D_006DBBC0[22] = {
    Licker_IdleStep,
    Licker_WalkRouteStep,
    (EnemyStep)Licker_LookAroundStep,
    tick_spin_in_place,
    Licker_TurnToFaceTargetStep,
    tick_actor_61c3e0_primary_one_secondary,
    tick_actor_61c3e0_primary_one_motion7,
    Licker_SideStepTurnStep,
    Licker_IdleThenChooseStep,
    Licker_SideStepOppositeStep,
    Licker_TurnAwayStep,
    Licker_BackAwayStep,
    Licker_SideStepTurnRepeatStep,
    (EnemyStep)Licker_CrouchWaitStep,
    (EnemyStep)Licker_JumpDownStep,
    Licker_ChangeSurfaceStep,
    Licker_TurnToSurface,
    Licker_WalkOntoCeilingStep,
    Licker_WalkToGoalStep,
    Licker_RestWhileFlagStep,
    (EnemyStep)Licker_ReachForGoalStep,
    tick_actor_61c3e0_primary_one_secondary_twenty_one_twenty_step_snapshot_restore_candidate,
};

/* Attacks. */
EnemyStep jtbl_006DBC20[4] = {
    Licker_MeleeAttackStep,
    (EnemyStep)Licker_ReachForTargetStep,
    Licker_PounceStep,
    Licker_HoldTargetStep,
};

/* After a hit. */
EnemyStep jtbl_006DBC30[6] = {
    Licker_Flinch,
    Licker_RecoilStep,
    Licker_RecoilFallStep,
    Licker_KnockedOffSurfaceStep,
    (EnemyStep)Licker_FallFromSurfaceStep,
    Licker_RecoilAndFall,
};

/* Down. */
EnemyStep jtbl_006DBC50[9] = {
    Licker_FallDownStep,
    tick_actor_61c3e0_primary_four_motion2a,
    tick_actor_61c3e0_primary_four_motion2b,
    Licker_LieStep,
    Licker_LieDownStep,
    tick_actor_61c3e0_primary_four_motion2e,
    tick_actor_61c3e0_primary_four_motion2f,
    Licker_LieOtherSideStep,
    Licker_FadeOutStep,
};

/* Hidden. */
EnemyStep jtbl_006DBC80[6] = {
    Licker_WaitToComeOutStep,
    Licker_ReturnFromHidingStep,
    Licker_DropInStep,
    Licker_WalkInStep,
    Licker_HiddenSignalStep,
    Licker_HideStep,
};
