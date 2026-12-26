#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > g_mutant_steps.h */
#ifndef G_MUTANT_STEPS_H
#define G_MUTANT_STEPS_H

/* The g mutant actions and the steps they dispatch. */
#include "enemy_step.h"
#include "g_mutant_actions.h"

/* Actions. */
void GMutant_Move(Thing *t);
void GMutant_Attack(Thing *t);
void GMutant_Hurt(Thing *t);
void GMutant_Dead(Thing *t);
void GMutant_FollowTarget(Thing *t);
void GMutant_GlideToSentPose(Thing *t);

/* Movement. */
void GMutant_StandStep(Thing *t);
void GMutant_WalkStep(Thing *t);
void GMutant_WalkStepFlagSpeed(Thing *t);
void GMutant_MoveStep5(Thing *t);
void GMutant_PlayMotion7Step(Thing *t);

/* After a hit. */
void GMutant_Flinch(Thing *t);
void GMutant_HurtHard(Thing *t);
void GMutant_Stagger(Thing *t);
void GMutant_PlayMotion6Step(Thing *t);

/* Death. */
void GMutant_Die(Thing *t);

#ifdef VERSION_F1
#else

/* Actions. */
void GMutant_Init(Thing *t);

/* After a hit. */
void GMutant_HeavyHitSequence(Thing *t);

/* Death. */
void GMutant_DieBySide(Thing *t);
#endif

/* Attacking and following the target. */
void GMutant_AttackStrike(Thing *t);
void GMutant_FollowStep2(Thing *t);

#endif

#else
#ifndef G_MUTANT_STEPS_H
#define G_MUTANT_STEPS_H

/* The g mutant actions and the steps they dispatch. */
#include "enemy_step.h"
#include "g_mutant_actions.h"

/* Actions. */
void GMutant_Move(Thing *t);
void GMutant_Attack(Thing *t);
void GMutant_Hurt(Thing *t);
void GMutant_Dead(Thing *t);
void GMutant_FollowTarget(Thing *t);
void GMutant_GlideToSentPose(Thing *t);

/* Movement. */
void GMutant_StandStep(Thing *t);
void GMutant_WalkStep(Thing *t);
void GMutant_WalkStepFlagSpeed(Thing *t);
void GMutant_MoveStep5(Thing *t);
void GMutant_PlayMotion7Step(Thing *t);

/* After a hit. */
void GMutant_Flinch(Thing *t);
void GMutant_HurtHard(Thing *t);
void GMutant_Stagger(Thing *t);
void GMutant_PlayMotion6Step(Thing *t);

/* Death. */
void GMutant_Die(Thing *t);

#ifdef VERSION_F1
#else

/* Actions. */
void GMutant_Init(Thing *t);

/* After a hit. */
void GMutant_HeavyHitSequence(Thing *t);

/* Death. */
void GMutant_DieBySide(Thing *t);
#endif

/* Attacking and following the target. */
void GMutant_AttackStrike(Thing *t);
void GMutant_FollowStep2(Thing *t);

#endif

#endif
