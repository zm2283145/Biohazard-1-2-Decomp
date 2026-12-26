/* FILE 2 ONLY | game > enemies > scissortail > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "scissortail_steps.h"

/* Actions. */
EnemyStep D_0071F660[6] = {
    func_00629DC0,
    func_0062A270,
    dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback,
    (EnemyStep)dispatch_step_62C6B0,
    (EnemyStep)dispatch_step_62CF20,
    (EnemyStep)dispatch_step_62D530,
};

/* Movement. */
EnemyStep D_0071F680[13] = {
    func_0062A330,
    func_0062A430,
    Scissortail_WalkRoute,
    (EnemyStep)func_0062A6D0,
    tick_motion_hold_reselect,
    (EnemyStep)tick_variant_motion_hold,
    func_0062AAB0,
    func_0062AC70,
    tick_motion_turn_10,
    func_0062AF50,
    func_0062B160,
    Scissortail_StepSurfaceTurn,
    (EnemyStep)func_0062B5F0,
};

/* Attacks. */
EnemyStep jtbl_006DE630[4] = {
    (EnemyStep)play_target_motion_then_respond,
    func_0062B8A0,
    Scissortail_LeapDownAttack,
    Scissortail_GrabTarget,
};

/* After a hit. */
ActorDStep jtbl_0071F6D0[6] = {
    play_category_motion_then_follow_up,
    (ActorDStep)play_reaction_motion20_until_completion_then_select_health_dependent_recovery,
    play_reaction_then_enter_action_4,
    (ActorDStep)Scissortail_LaunchOffWall,
    (ActorDStep)Scissortail_KnockbackAndFall,
    (ActorDStep)Scissortail_StepBackAndFall,
};

/* These steps scale their forward offsets before rotating them by the heading. */
Vec3 D_0071F728 = { 0.0f, 0.0f, 60.0f };
Vec3 D_0071F738 = { 0.0f, 0.0f, -14.0f };
