#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > severed_arms_steps.h */
#ifndef SEVERED_ARMS_STEPS_H
#define SEVERED_ARMS_STEPS_H

/* The severed arms actions and the steps they dispatch. */
#include "enemy_step.h"
#ifdef VERSION_F2
#include "actor_f2.h"

typedef void (*SeveredArmStep)(ActorF2 *a);
#endif

/* Actions. */
void SeveredArms_Init(Thing *t);
void dispatch_actor_6edec0_primary_two_only(Thing *t);
void SeveredArms_Hurt(Thing *t);
void func_006BBAA0(Thing *t);
void SeveredArms_Reset(Thing *t);

/* Holding a victim. */
void begin_actor_6edec0_interaction_wait(Thing *t);
void tick_actor_6edec0_interaction_entry(Thing *t);
void tick_actor_6edec0_interaction_repeat(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void tick_actor_6edec0_primary_one_tracking(Thing *t);

/* Holding a victim. */
void SeveredArms_WaitForHold(Thing *t);
void SeveredArms_FinishGrab(Thing *t);
#else

/* Actions. */
void tick_actor_6edec0_primary_one_tracking(Thing *t);

/* Holding a victim. */
void SeveredArms_WaitForHoldStep(ActorF2 *a);
void SeveredArms_LetGoStep(Thing *t);
#endif

/* Reaching out. */
void SeveredArms_AppearPhase(Thing *t);
void SeveredArms_SettlePhase(Thing *t);
#ifdef VERSION_F1
void tick_actor_6edec0_link_response(Thing *t);
#else
void tick_actor_6edec0_link_response(Thing *t);
#endif

#endif

#else
#ifndef SEVERED_ARMS_STEPS_H
#define SEVERED_ARMS_STEPS_H

/* The severed arms actions and the steps they dispatch. */
#include "enemy_step.h"
#ifdef VERSION_F2
#include "actor_f2.h"

typedef void (*SeveredArmStep)(ActorF2 *a);
#endif

/* Actions. */
void SeveredArms_Init(Thing *t);
void dispatch_actor_6edec0_primary_two_only(Thing *t);
void SeveredArms_Hurt(Thing *t);
void func_006BBAA0(Thing *t);
void SeveredArms_Reset(Thing *t);

/* Holding a victim. */
void begin_actor_6edec0_interaction_wait(Thing *t);
void tick_actor_6edec0_interaction_entry(Thing *t);
void tick_actor_6edec0_interaction_repeat(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void tick_actor_6edec0_primary_one_tracking(Thing *t);

/* Holding a victim. */
void wait_actor_6edec0_link_state_b0(Thing *t);
void finish_actor_6edec0_interaction(Thing *t);
#else

/* Actions. */
void tick_actor_6edec0_primary_one_tracking(Thing *t);

/* Holding a victim. */
void SeveredArms_WaitForHoldStep(ActorF2 *a);
void SeveredArms_LetGoStep(Thing *t);
#endif

/* Reaching out. */
void SeveredArms_AppearPhase(Thing *t);
void SeveredArms_SettlePhase(Thing *t);
#ifdef VERSION_F1
void tick_actor_6edec0_link_response(Thing *t);
#else
void tick_actor_6edec0_link_response(Thing *t);
#endif

#endif

#endif
