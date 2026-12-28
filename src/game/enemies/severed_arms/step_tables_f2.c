/* FILE 2 ONLY | game > enemies > severed arms > step_tables_f2.c */
#include "common.h"
/* The first table selects an action. The following tables select a step within that action. */
#include "severed_arms_steps.h"

/* Holding a victim. */
SeveredArmStep D_00740DD0[6] = {
    (SeveredArmStep)begin_actor_6edec0_interaction_wait,
    SeveredArms_WaitForHoldStep,
    (SeveredArmStep)tick_actor_6edec0_interaction_entry,
    (SeveredArmStep)tick_actor_6edec0_interaction_repeat,
    (SeveredArmStep)SeveredArms_LetGoStep,
    (SeveredArmStep)SeveredArms_LetGoStep,
};
