/* FILE 1 ONLY | game > enemies > type 58 > step_tables_f1.c */
/* The selected variant determines how the actor is set up and responds to hits. */
#include "type_58_steps.h"

/* Actions. */
EnemyStep D_006FE370[4] = {
    Enemy58_Init,
    tick_actor_6d75d0_active_variant,
    dispatch_actor_6d75d0_response,
    dispatch_actor_6d75d0_recovery,
};

/* Initialization by variant. */
EnemyStep D_006FE380[4] = {
    initialize_actor_6d75d0_variant_zero,
    initialize_actor_6d75d0_variant_one,
    initialize_actor_6d75d0_variant_two_flag,
    Enemy_HideAndZeroHealth,
};

/* Destruction. */
EnemyStep jtbl_006FE3B0[4] = {
    Enemy58_DestroyStep,
    tick_variant_one_response,
    tick_variant_two_response,
    actor_6d75d0_variant_callback_original,
};
