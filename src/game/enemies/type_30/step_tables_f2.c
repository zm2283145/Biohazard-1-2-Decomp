/* FILE 2 ONLY | game > enemies > type 30 > step_tables_f2.c */
#include "common.h"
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
