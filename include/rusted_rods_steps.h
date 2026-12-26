#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > rusted_rods_steps.h */
#ifndef RUSTED_RODS_STEPS_H
#define RUSTED_RODS_STEPS_H

/* The rusted rods actions and the steps they dispatch. */
#include "enemy_step.h"
#include "rusted_rods.h"

/* Actions. */
void RustedRods_SetUpFromParent(DrawObjFull *o);
void RustedRods_RunFirstStepTable(DrawObjFull *o);
void RustedRods_PlayHoldMotionStep(Thing *t);
void RustedRods_Hide(DrawObjFull *o);

#ifdef VERSION_F1

/* Actions. */
void RustedRods_RunSecondStepTable(DrawObjFull *o);
#else

/* Actions. */
void RustedRods_RunSecondStepTable(DrawObjFull *o);
#endif

#endif

#else
#ifndef RUSTED_RODS_STEPS_H
#define RUSTED_RODS_STEPS_H

/* The rusted rods actions and the steps they dispatch. */
#include "enemy_step.h"
#include "rusted_rods.h"

/* Actions. */
void RustedRods_SetUpFromParent(DrawObjFull *o);
void RustedRods_RunFirstStepTable(DrawObjFull *o);
void RustedRods_PlayHoldMotionStep(Thing *t);
void RustedRods_Hide(DrawObjFull *o);

#ifdef VERSION_F1

/* Actions. */
void func_0055EF20(DrawObjFull *o);
#else

/* Actions. */
void RustedRods_RunSecondStepTable(DrawObjFull *o);
#endif

#endif

#endif
