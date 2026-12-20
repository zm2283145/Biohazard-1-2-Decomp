/* FILE 1 ONLY | game > enemies > tentacle tip > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "tentacle_tip_steps.h"

/* Actions. */
EnemyStep D_006D80E0[6] = {
    TentacleTip_Init,
    dispatch_variant_f_primary_one,
    dispatch_variant_f_primary_two,
    (EnemyStep)Enemy_PlayLoopingMotion,
    dispatch_variant_f_terminal_action_four,
    dispatch_variant_f_persistent_hidden,
};

/* Movement. */
EnemyStep D_006D8100[10] = {
    variant_f_motion0_boundary_count,
    variant_f_motion1_countdown,
    (EnemyStep)tick_variant_f_turn_wait,
    func_005B5380,
    tick_variant_f_turn,
    tick_variant_f_turn_2,
    tick_variant_f_turn_3,
    TentacleTip_SeekItem,
    TentacleTip_HeadForItem,
    variant_f_twenty_update_saved_transform_interpolation_candidate,
};

/* Death. */
EnemyStep D_006D8130[5] = {
    variant_f_motion_terminal_effect,
    variant_f_motion_b_terminal_effect,
    TentacleTip_RecoilAndDie,
    TentacleTip_FadeOut,
    TentacleTip_FallDead,
};

/* Hidden. */
EnemyStep D_006D8150[11] = {
    variant_f_hide_until_room_class_gate,
    TentacleTip_ClimbOutAndDrop,
    variant_f_hide,
    TentacleTip_DropFromCeiling,
    TentacleTip_WaitForItem,
    TentacleTip_LeapToItem,
    variant_f_hidden_wait,
    TentacleTip_DropAndEnterRoom,
    TentacleTip_Respawn,
    TentacleTip_DropAndEnterRoom,
    variant_f_hide_and_suppress_motion_terminal_action_candidate,
};
