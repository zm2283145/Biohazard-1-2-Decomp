#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > caterpillar_steps.h */
#ifndef CATERPILLAR_STEPS_H
#define CATERPILLAR_STEPS_H

/* The caterpillar actions and the steps they dispatch. */
#include "enemy_step.h"
#ifdef VERSION_F1
#include "caterpillar.h"
#else
#include "actor_f2.h"
#endif

#ifdef VERSION_F1

/* Actions. */
void Caterpillar_RunMoveAction(Thing *t);
void Caterpillar_SpitShot(Thing *t);
void Caterpillar_DieAndShrink(Thing *t);
void Caterpillar_RunCrawlAction(Thing *t);
void Caterpillar_GlideToSentPose(Thing *t);

/* Movement. */
void Caterpillar_IdleStep(Thing *t);
void Caterpillar_PlayMotionChain(Thing *t);
#else

/* Actions. */
void Caterpillar_Enter(Thing *t);
void Caterpillar_RunMoveActionF2(Thing *t);
void Caterpillar_Attack(Thing *t);
void Caterpillar_RunHurtAction(Thing *t);
void Caterpillar_Die(ActorF2 *a);
void Caterpillar_StepWatchForPrey();
void Caterpillar_RunAction6(Thing *t);
void Caterpillar_GlideToSentPose(ActorF2 *a);
void Caterpillar_Hide(ActorF2 *a);

/* Movement. */
void func_006994C0(Thing *t);
void Caterpillar_CrawlAfterTarget();
void Caterpillar_ChaseTarget(Thing *t);
void Caterpillar_ClimbAway(ActorF2 *a);
void Caterpillar_DiveAndComeUp();
void Caterpillar_RunToSpot();
void Caterpillar_WaitThenRaise(ActorF2 *a);
void Caterpillar_CrawlFarAlongRoute(Thing *t);

/* Attacks. */
void Caterpillar_AttackSingle(ActorF2 *a);
void Caterpillar_RiseAndLunge();
void Caterpillar_StepRise();
void Caterpillar_LungeAttack(ActorF2 *a);
void Caterpillar_AttackDouble(ActorF2 *a);
void Caterpillar_TurnRound();

/* After a hit. */
void Caterpillar_NoHurtStep(void);
void Caterpillar_ReactToHit(ActorF2 *a);
void Caterpillar_KnockedDown(ActorF2 *a);
void Caterpillar_StepStunned();
#endif

#endif

#else
#ifndef CATERPILLAR_STEPS_H
#define CATERPILLAR_STEPS_H

/* The caterpillar actions and the steps they dispatch. */
#include "enemy_step.h"
#ifdef VERSION_F1
#include "caterpillar.h"
#else
#include "actor_f2.h"
#endif

#ifdef VERSION_F1

/* Actions. */
void Caterpillar_RunMoveAction(Thing *t);
void Caterpillar_SpitShot(Thing *t);
void Caterpillar_DieAndShrink(Thing *t);
void Caterpillar_RunCrawlAction(Thing *t);
void Caterpillar_GlideToSentPose(Thing *t);

/* Movement. */
void Caterpillar_IdleStep(Thing *t);
void Caterpillar_PlayMotionChain(Thing *t);
#else

/* Actions. */
void Caterpillar_Enter(Thing *t);
void Caterpillar_RunMoveActionF2(Thing *t);
void Caterpillar_Attack(Thing *t);
void Caterpillar_RunHurtAction(Thing *t);
void Caterpillar_Die(ActorF2 *a);
void func_0069C690(Thing *t);
void Caterpillar_RunAction6(Thing *t);
void Caterpillar_GlideToSentPose(ActorF2 *a);
void Caterpillar_Hide(ActorF2 *a);

/* Movement. */
void func_006994C0(Thing *t);
void func_00699BD0(Thing *t);
void Caterpillar_ChaseTarget(Thing *t);
void Caterpillar_ClimbAway(ActorF2 *a);
void func_0069B1C0(Thing *t);
void func_0069B530(Thing *t);
void Caterpillar_WaitThenRaise(ActorF2 *a);
void Caterpillar_CrawlFarAlongRoute(Thing *t);

/* Attacks. */
void Caterpillar_AttackSingle(ActorF2 *a);
void func_0069D0D0(Thing *t);
void func_0069D500(Thing *t);
void Caterpillar_LungeAttack(ActorF2 *a);
void Caterpillar_AttackDouble(ActorF2 *a);
void func_0069CDF0(Thing *t);

/* After a hit. */
void Caterpillar_NoHurtStep(void);
void Caterpillar_ReactToHit(ActorF2 *a);
void Caterpillar_KnockedDown(ActorF2 *a);
void func_0069DD90(Thing *t);
#endif

#endif

#endif
