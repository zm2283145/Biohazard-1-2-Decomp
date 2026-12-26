/* FILE 2 ONLY | game > enemies > severed arms > step_tables_f2.c */
#include "common.h"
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
SeveredArmStep D_00740DD0[6] = {
    (SeveredArmStep)begin_actor_6edec0_interaction_wait,
    SeveredArms_WaitForHoldStep,
    (SeveredArmStep)tick_actor_6edec0_interaction_entry,
    (SeveredArmStep)tick_actor_6edec0_interaction_repeat,
    (SeveredArmStep)SeveredArms_LetGoStep,
    (SeveredArmStep)SeveredArms_LetGoStep,
};

/* Reaching out. */
EnemyStep jtbl_006FFFB8[3] = {
    SeveredArms_AppearPhase,
    SeveredArms_SettlePhase,
    tick_actor_6edec0_link_response,
};
