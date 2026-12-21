/* FILE 1 ONLY | game > enemies > scissortail > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "scissortail_steps.h"

/* Actions. */
EnemyStep D_006DE5C0[6] = {
    initialize_actor_655560_variant_resources_bounds_support_and_entry_state_candidate,
    dispatch_actor_655d40_substates,
    dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback,
    mark_actor_record_status_bit10_dispatch_reaction_table_and_run_internal_variant_motion,
    dispatch_recovery_table712580_and_run_internal_motion25_hold_or_completion_path,
    dispatch_surface_reentry_table7125a0_and_run_internal_motion29_attachment_sequence,
};

/* Movement. */
EnemyStep D_006DE5E0[20] = {
    tick_motion_variant_loop,
    run_actor_motion7,
    Scissortail_WalkRoute,
    tick_timed_turn,
    tick_motion_hold_reselect,
    (EnemyStep)tick_variant_motion_hold,
    chase_target_using_motion8_route_goal,
    chase_target_using_motion9_route_goal,
    tick_motion_turn_10,
    Scissortail_TurnAway,
    retreat_with_motion8_opposite_target,
    retreat_with_motion9_opposite_target,
    tick_motion_variant_loop,
    tick_motion_2f,
    tick_motion_2e,
    Scissortail_StepSurfaceTurn,
    initialize_surface_alignment_from_cardinal_probe_then_run_timed_motion8_and_reselect_target,
    Scissortail_GoToProbePoint,
    Scissortail_GoToProbePoint,
    interpolate_actor_to_received_pose_over_twenty_updates_then_restore_saved_state_tuple,
};

/* Attacks. */
EnemyStep jtbl_006DE630[4] = {
    play_target_motion_then_respond,
    Scissortail_LeapAttack,
    Scissortail_LeapDownAttack,
    Scissortail_GrabTarget,
};

/* After a hit. */
EnemyStep jtbl_006DE640[6] = {
    Scissortail_Flinch,
    (EnemyStep)play_reaction_motion20_until_completion_then_select_health_dependent_recovery,
    (EnemyStep)play_reaction_then_enter_action_4,
    Scissortail_LaunchOffWall,
    Scissortail_KnockbackAndFall,
    Scissortail_StepBackAndFall,
};

/* Recovery. */
EnemyStep jtbl_006DE660[5] = {
    tick_motion_25,
    tick_motion_28,
    tick_motion_26,
    tick_motion_27,
    fade_actor_out_with_sound,
};

/* Returning to a surface. */
EnemyStep jtbl_006DE680[9] = {
    func_00627B10,
    tick_motion_2a,
    tick_motion_2b,
    tick_motion_2d,
    Scissortail_DropInOnTarget,
    tick_motion_08,
    relocate_actor_to_room_slot,
    Scissortail_LeapInAndLand,
    (EnemyStep)tick_motion_08_short,
};
