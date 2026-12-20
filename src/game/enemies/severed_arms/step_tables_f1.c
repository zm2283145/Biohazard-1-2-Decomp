/* FILE 1 ONLY | game > enemies > severed arms > step_tables_f1.c */
/* The first table selects an action. The following tables select a step within that action. */
#include "severed_arms_steps.h"

/* Actions. */
EnemyStep D_006FFED0[6] = {
    SeveredArms_Init,
    tick_actor_6edec0_primary_one_tracking,
    dispatch_actor_6edec0_primary_two_only,
    SeveredArms_Hurt,
    func_006BBAA0,
    SeveredArms_Reset,
};

/* Holding a victim. */
EnemyStep D_006FFFD0[6] = {
    begin_actor_6edec0_interaction_wait,
    wait_actor_6edec0_link_state_b0,
    tick_actor_6edec0_interaction_entry,
    tick_actor_6edec0_interaction_repeat,
    finish_actor_6edec0_interaction,
    finish_actor_6edec0_interaction,
};

/* Reaching out. */
EnemyStep jtbl_006FFFB8[3] = {
    SeveredArms_AppearPhase,
    SeveredArms_SettlePhase,
    tick_actor_6edec0_link_response,
};
