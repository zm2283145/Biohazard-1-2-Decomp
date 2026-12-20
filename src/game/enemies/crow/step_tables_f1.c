/* FILE 1 ONLY | game > enemies > crow > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "crow_steps.h"

/* Actions. */
EnemyStep D_006D7F90[6] = {
    initialize_variant_e_actor_motion_flags_and_surface_state_candidate,
    Crow_RunMoveAction,
    Crow_Attack,
    Crow_RunHurtAction,
    Crow_Down,
    Crow_Waiting,
};

/* Moving and attacking. */
EnemyStep D_006D7FB0[14] = {
    Crow_MoveStep0,
    Crow_MoveStep1,
    Crow_MoveStep2,
    Crow_MoveStep3,
    Crow_MoveStep4,
    Crow_IdlePeckOrLook,
    Crow_MoveStep6,
    Crow_TakeOffStep,
    func_005B0F00,
    Crow_DescendAndLand,
    Crow_ClimbAwayStep,
    Crow_DropAndTakeOff,
    func_005B1900,
    Crow_GlideToSentPose,
};

/* After a hit. */
EnemyStep jtbl_006D8000[8] = {
    Crow_TakeOffAfterHitStep,
    Crow_HurtAndTakeOffStep,
    Crow_HurtAndTakeOffStep,
    Crow_RecoilAndFlyOff,
    Crow_DiveAndLand,
    Crow_DiveAndLand,
    (EnemyStep)tick_variant_e_stand_sequence,
    Crow_DropToFloorAfterHit,
};

/* Waiting. */
EnemyStep jtbl_006D8020[4] = {
    Crow_CircleStep,
    Crow_CircleStep,
    Crow_WaitReleaseTakeOff,
    Crow_HideStep,
};
