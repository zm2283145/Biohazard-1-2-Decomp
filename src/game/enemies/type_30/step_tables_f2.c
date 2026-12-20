/* FILE 2 ONLY | game > enemies > type 30 > step_tables_f2.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "type_30_steps.h"

/* Actions. */
ActorDStep D_0071CAF0[6] = {
    (ActorDStep)initialize_actor_60bd20,
    (ActorDStep)dispatch_actor_60bd20_primary_one_target,
    (ActorDStep)Enemy30_Attack,
    (ActorDStep)dispatch_actor_60bd20_primary_three,
    (ActorDStep)Enemy30_Die,
    update_target_approach_state,
};

/* Movement. */
EnemyStep D_006DACD0[9] = {
    tick_actor_60bd20_secondary_zero_ballistic_entry_and_health_reset_candidate,
    tick_actor_60bd20_secondary_one_motion0,
    tick_actor_60bd20_secondary_two_motion1_then_motion2_idle_cycle_candidate,
    tick_roam,
    start_chase_rotated,
    Enemy30_ApproachStep,
    tick_chase_turn,
    Enemy30_TurnToTargetStep,
    (EnemyStep)func_005E1D20,
};

/* Death. */
EnemyStep D_006DAD20[8] = {
    (EnemyStep)tick_offset_start,
    tick_actor_60bd20_primary_four_flags,
    Enemy30_FallWithEffectsStep,
    tick_shrink_timer,
    tick_actor_60bd20_primary_four_secondary,
    tick_actor_60bd20_primary_four_resume,
    Enemy30_FallOtherWayStep,
    tick_fade_timer,
};

/* Attacking. */
EnemyStep D_006DACF8[3] = {
    Type30_LeapAtTarget,
    tick_actor_60bd20_primary_two_secondary_one_latched_contact_and_release_candidate,
    tick_actor_60bd20_primary_two_secondary_two_ballistic_contact_retry_candidate,
};

/* Action 3. */
EnemyStep D_006DAD08[3] = {
    tick_actor_60bd20_primary_three,
    tick_actor_60bd20_primary_three_recoil,
    Type30_FallFromTarget,
};
