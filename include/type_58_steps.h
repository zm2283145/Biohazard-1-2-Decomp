#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > type_58_steps.h */
#ifndef TYPE_58_STEPS_H
#define TYPE_58_STEPS_H

/* The type 58 actions and the steps they dispatch. */
#include "enemy_step.h"

/* Actions. */
void Enemy58_Init(Thing *t);
void Enemy58_RunIntactAction(Thing *t);
void Enemy58_RunDestroyAction(Thing *t);
void Enemy58_RunDestroyedAction(Thing *t);

/* Initialization by variant. */
void Enemy58_InitRespawning(Thing *t);
void Enemy58_InitHidden(Thing *t);
void Enemy58_InitShown(Thing *t);
void Enemy_HideAndZeroHealth(Thing *t);

/* Intact behavior by variant. */
void Enemy58_DoNothing(Thing *t);
void Enemy58_ShowIntactModel(Thing *t);

/* Hit response by variant. */
void Enemy58_TakeHit(Thing *t);

/* Destruction. */
void Enemy58_DestroyStep(Thing *t);
void Enemy58_BreakWithLight(Thing *t);
void Enemy58_BreakWithLightAndVanish(Thing *t);

/* Recovery. */
void Enemy58_RestoreStep(Thing *t);
void Enemy58_ShowBrokenModel(Thing *t);
void Enemy58_HideDestroyed(Thing *t);

#endif

#else
#ifndef TYPE_58_STEPS_H
#define TYPE_58_STEPS_H

/* The type 58 actions and the steps they dispatch. */
#include "enemy_step.h"

/* Actions. */
void Enemy58_Init(Thing *t);
void tick_actor_6d75d0_active_variant(Thing *t);
void dispatch_actor_6d75d0_response(Thing *t);
void dispatch_actor_6d75d0_recovery(Thing *t);

/* Initialization by variant. */
void initialize_actor_6d75d0_variant_zero(Thing *t);
void initialize_actor_6d75d0_variant_one(Thing *t);
void initialize_actor_6d75d0_variant_two_flag(Thing *t);
void Enemy_HideAndZeroHealth(Thing *t);

/* Intact behavior by variant. */
void actor_6d75d0_variant_callback_original(Thing *t);
void tick_actor_6d75d0_active_resource_pair_visibility_candidate(Thing *t);

/* Hit response by variant. */
void admit_actor_6d75d0_resource_flag10(Thing *t);

/* Destruction. */
void Enemy58_DestroyStep(Thing *t);
void tick_variant_one_response(Thing *t);
void tick_variant_two_response(Thing *t);

/* Recovery. */
void Enemy58_RestoreStep(Thing *t);
void tick_actor_6d75d0_variant_one_terminal_resource_pair_candidate(Thing *t);
void tick_actor_6d75d0_variant_two_terminal(Thing *t);

#endif

#endif
