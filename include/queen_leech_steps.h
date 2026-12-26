#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > queen_leech_steps.h */
#ifndef QUEEN_LEECH_STEPS_H
#define QUEEN_LEECH_STEPS_H

/* The queen leech actions and the steps they dispatch. */
#include "enemy_step.h"
#ifdef VERSION_F1
#include "npc.h"
#endif

/* Actions. */
void QueenLeech_Init(Thing *t);
void QueenLeech_RunMovingAction(Thing *t);
void QueenLeech_RunAttackAction(Thing *t);
void QueenLeech_RunHurtAction(Thing *t);
void QueenLeech_PlayDeath(Thing *t);
void QueenLeech_GlideToSavedSpotStep(Thing *t);

/* Movement. */
void QueenLeech_WaitIdleStep(Thing *t);
void QueenLeech_AlertStep(Thing *t);
void QueenLeech_WatchTargetStep(Thing *t);
void QueenLeech_WatchPlayersStep(Thing *t);
void QueenLeech_EnterAttackStep(Thing *t);

/* Attacks. */
void QueenLeech_AttackWithWindupStep(Thing *t);
void QueenLeech_AttackStep(Thing *t);
void QueenLeech_SpitStep(Thing *t);

/* After a hit. */
void QueenLeech_Flinch(Thing *t);
void QueenLeech_StaggerStep(Thing *t);

#ifdef VERSION_F1

/* Movement. */
void QueenLeech_WatchPlayersInvulnerable(Npc *n);
#else

/* Movement. */
void QueenLeech_WatchPlayersInvulnerable(Thing *t);
#endif

#endif

#else
#ifndef QUEEN_LEECH_STEPS_H
#define QUEEN_LEECH_STEPS_H

/* The queen leech actions and the steps they dispatch. */
#include "enemy_step.h"
#ifdef VERSION_F1
#include "npc.h"
#endif

/* Actions. */
void QueenLeech_Init(Thing *t);
void QueenLeech_RunMovingAction(Thing *t);
void QueenLeech_RunAttackAction(Thing *t);
void QueenLeech_RunHurtAction(Thing *t);
void QueenLeech_PlayDeath(Thing *t);
void QueenLeech_GlideToSavedSpotStep(Thing *t);

/* Movement. */
void QueenLeech_WaitIdleStep(Thing *t);
void QueenLeech_AlertStep(Thing *t);
void QueenLeech_WatchTargetStep(Thing *t);
void QueenLeech_WatchPlayersStep(Thing *t);
void QueenLeech_EnterAttackStep(Thing *t);

/* Attacks. */
void QueenLeech_AttackWithWindupStep(Thing *t);
void QueenLeech_AttackStep(Thing *t);
void QueenLeech_SpitStep(Thing *t);

/* After a hit. */
void QueenLeech_Flinch(Thing *t);
void QueenLeech_StaggerStep(Thing *t);

#ifdef VERSION_F1

/* Movement. */
void QueenLeech_WatchPlayersInvulnerable(Npc *n);
#else

/* Movement. */
void QueenLeech_WatchPlayersInvulnerable(Thing *t);
#endif

#endif

#endif
