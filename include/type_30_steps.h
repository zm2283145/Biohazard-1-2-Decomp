#ifndef TYPE_30_STEPS_H
#define TYPE_30_STEPS_H

/* The type 30 actions and the steps they dispatch. */
#include "enemy_step.h"
#include "enemy_type30.h"
#ifdef VERSION_F2
#include "actor_f2.h"
#include "actor_d_step.h"
#endif

/* Actions. */
void dispatch_actor_60bd20_primary_one_target(Thing *t);
void Enemy30_Attack(Thing *t);
void dispatch_actor_60bd20_primary_three(Thing *t);
void Enemy30_Die(Thing *t);

/* Movement. */
void tick_actor_60bd20_secondary_zero_ballistic_entry_and_health_reset_candidate(Enemy *t);
void tick_actor_60bd20_secondary_one_motion0(Thing *t);
void tick_actor_60bd20_secondary_two_motion1_then_motion2_idle_cycle_candidate(Thing *t);
void tick_roam(Thing *t);
void start_chase_rotated(Thing *t);
void Enemy30_ApproachStep(Thing *t);
void tick_chase_turn(Thing *t);
void Enemy30_TurnToTargetStep(Thing *t);

/* Death. */
void tick_offset_start(DrawObjFull *o);
void tick_actor_60bd20_primary_four_flags(Thing *t);
void tick_shrink_timer(Thing *t);
void tick_actor_60bd20_primary_four_secondary(Thing *t);
void tick_actor_60bd20_primary_four_resume(Thing *t);
void tick_fade_timer(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void initialize_actor_60bd20(DrawObjFull *o);
void Enemy30_ComeBack(Thing *t);

/* Movement. */
void func_005DB7E0(Thing *t);

/* Death. */
void tick_actor_60bd20_primary_four_effect(Thing *o);
void tick_actor_60bd20_primary_effect(Thing *o);
#else

/* Actions. */
void initialize_actor_60bd20(Enemy *t);
void update_target_approach_state(ActorD *a);

/* Movement. */
void func_005E1D20(ActorF2 *o);

/* Death. */
void Enemy30_FallWithEffectsStep(Thing *t);
void Enemy30_FallOtherWayStep(Thing *t);
#endif

/* Attacking and action 3. */
void tick_actor_60bd20_primary_two_secondary_one_latched_contact_and_release_candidate(Enemy *t);
void tick_actor_60bd20_primary_two_secondary_two_ballistic_contact_retry_candidate(Enemy *t);
void tick_actor_60bd20_primary_three(Thing *t);
void tick_actor_60bd20_primary_three_recoil(Thing *t);

#endif
