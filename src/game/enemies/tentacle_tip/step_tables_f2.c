/* FILE 2 ONLY | game > enemies > tentacle tip > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "tentacle_tip_steps.h"

/* Actions. */
EnemyStep D_0071A2C0[6] = {
    TentacleTip_Init,
    Enemy_StepWithInterest4,
    dispatch_variant_f_primary_two,
    (EnemyStep)Enemy_PlayLoopingMotion,
    dispatch_variant_f_terminal_action_four,
    dispatch_variant_f_persistent_hidden,
};

/* Movement. */
EnemyStep D_0071A2E0[8] = {
    variant_f_motion0_boundary_count,
    variant_f_motion1_countdown,
    (EnemyStep)tick_variant_f_turn_wait,
    func_005B5380,
    tick_variant_f_turn,
    tick_variant_f_turn_2,
    tick_variant_f_turn_3,
    (EnemyStep)TentacleTip_GlideToSentPose,
};

/* Death. */
EnemyStep D_006D8130[4] = {
    (EnemyStep)TentacleTip_DieMotionA,
    (EnemyStep)TentacleTip_DieMotionB,
    TentacleTip_RecoilAndDie,
    func_005BBE30,
};

/* Hidden. */
EnemyStep D_006D8150[3] = {
    TentacleTip_Respawn,
    TentacleTip_DropAndEnterRoom,
    variant_f_hide_and_suppress_motion_terminal_action_candidate,
};
