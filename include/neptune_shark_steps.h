#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > neptune_shark_steps.h */
#ifndef NEPTUNE_SHARK_STEPS_H
#define NEPTUNE_SHARK_STEPS_H

/* The neptune shark actions and the steps they dispatch. */
#include "enemy_step.h"
#include "neptune_shark.h"

/* Actions when unk4 is set. */
void Neptune_Move(Thing *t);
void Neptune_Attack(Thing *t);
void Neptune_Hurt(Thing *t);
void Neptune_RunChaseAction(Thing *t);

/* Movement. */
void Neptune_WaitForPlayerStep(Thing *t);
void Neptune_SwimRoute(Thing *t);

/* Attacking and hurt. */
#ifdef VERSION_F1
void Neptune_LeapStep(Thing *t);
void Neptune_Flinch(Thing *t);
#endif

#endif

#else
#ifndef NEPTUNE_SHARK_STEPS_H
#define NEPTUNE_SHARK_STEPS_H

/* The neptune shark actions and the steps they dispatch. */
#include "enemy_step.h"
#include "neptune_shark.h"

/* Actions when unk4 is set. */
void Neptune_Move(Thing *t);
void Neptune_Attack(Thing *t);
void Neptune_Hurt(Thing *t);
void Neptune_RunChaseAction(Thing *t);

/* Movement. */
void Neptune_WaitForPlayerStep(Thing *t);
void Neptune_SwimRoute(Thing *t);

/* Attacking and hurt. */
#ifdef VERSION_F1
void Neptune_LeapStep(Thing *t);
void Neptune_Flinch(Thing *t);
#endif

#endif

#endif
