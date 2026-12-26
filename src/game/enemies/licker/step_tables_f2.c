/* FILE 2 ONLY | game > enemies > licker > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "licker_steps.h"

/* Actions. */
EnemyStep D_0071D860[6] = {
    func_005F8440,
    Licker_RunMovingAction,
    (EnemyStep)Licker_RunAttackAction,
    (EnemyStep)Licker_RunHurtAction,
    (EnemyStep)Licker_RunDownAction,
    (EnemyStep)Licker_RunHiddenAction,
};

/* Movement. */
EnemyStep D_0071D880[16] = {
    Licker_IdleStep,
    Licker_WalkRouteStep,
    (EnemyStep)Licker_LookAroundStep,
    tick_spin_in_place,
    Licker_TurnToFaceTargetStep,
    Licker_ChaseWalkStep,
    Licker_ChaseRunStep,
    (EnemyStep)Licker_SideStepTurnStep,
    Licker_IdleThenChooseStep,
    (EnemyStep)Licker_SideStepTurnRepeatStep,
    (EnemyStep)Licker_CrouchWaitStep,
    (EnemyStep)Licker_JumpDownStep,
    Licker_ChangeSurfaceStep,
    Licker_TurnToSurface,
    Licker_WalkOntoCeilingStep,
    (EnemyStep)Licker_GlideToSavedPointStep,
};

/* Attacks. */
ActorDStep jtbl_0071D8C0[4] = {
    Licker_MeleeAttackStep,
    (ActorDStep)Licker_ReachForTargetStep,
    (ActorDStep)Licker_PounceStep,
    Licker_HoldTargetStep,
};

/* After a hit. */
ActorDStep jtbl_0071D8D0[6] = {
    Licker_Flinch,
    (ActorDStep)Licker_RecoilStep,
    (ActorDStep)Licker_RecoilFallStep,
    (ActorDStep)Licker_KnockedOffSurfaceStep,
    (ActorDStep)Licker_FallFromSurfaceStep,
    (ActorDStep)Licker_RecoilAndFall,
};

/* Down. */
ActorDStep jtbl_0071D8F0[9] = {
    Licker_FallDownStep,
    (ActorDStep)Licker_ReviveStep,
    func_005FB5D0,
    Licker_LieStep,
    (ActorDStep)Licker_LieDownStep,
    (ActorDStep)Licker_ReviveOtherSideStep,
    func_005FBA20,
    Licker_LieOtherSideStep,
    Licker_FadeOutStep,
};

/* Hidden. */
ActorDStep jtbl_0071D920[6] = {
    Licker_HiddenStepEmpty,
    (ActorDStep)Licker_HiddenStepEmptyOne,
    (ActorDStep)Licker_HiddenStepEmptyTwo,
    (ActorDStep)Licker_HiddenStepEmptyThree,
    (ActorDStep)Licker_HiddenSignalStep,
    Licker_HideStep,
};
