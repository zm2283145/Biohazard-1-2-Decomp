/* FILE 2 ONLY | game > enemies > scissortail > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "scissortail_steps.h"

/* Actions. */
EnemyStep D_006DE5C0[6] = {
    func_00629DC0,
    func_0062A270,
    dispatch_actor_secondary_table712550_and_run_internal_motion12_descriptor17_callback,
    (EnemyStep)dispatch_step_62C6B0,
    (EnemyStep)dispatch_step_62CF20,
    (EnemyStep)dispatch_step_62D530,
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
