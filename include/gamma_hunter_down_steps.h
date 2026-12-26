#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > gamma_hunter_down_steps.h */
#ifndef GAMMA_HUNTER_DOWN_STEPS_H
#define GAMMA_HUNTER_DOWN_STEPS_H

/* Downed gamma hunter callbacks. */
#include "enemy_step.h"

void GammaHunter_LieDownStep(Thing *t);
void GammaHunter_GetUpTurnedStep(Thing *t);
void GammaHunter_CollapseStep(Thing *t);
void GammaHunter_LieDownAgainStep(Thing *t);
void GammaHunter_GetUpStep(Thing *t);
void GammaHunter_DieStep(Thing *t);
void GammaHunter_LieDownLastStep(Thing *t);
void GammaHunter_GetUpLastStep(Thing *t);
void GammaHunter_DieInWaterStep(Thing *t);

#endif

#else
#ifndef GAMMA_HUNTER_DOWN_STEPS_H
#define GAMMA_HUNTER_DOWN_STEPS_H

/* Downed gamma hunter callbacks. */
#include "enemy_step.h"

void GammaHunter_LieDownStep(Thing *t);
void GammaHunter_GetUpTurnedStep(Thing *t);
void GammaHunter_CollapseStep(Thing *t);
void GammaHunter_LieDownAgainStep(Thing *t);
void GammaHunter_GetUpStep(Thing *t);
void GammaHunter_DieStep(Thing *t);
void GammaHunter_LieDownLastStep(Thing *t);
void GammaHunter_GetUpLastStep(Thing *t);
void GammaHunter_DieInWaterStep(Thing *t);

#endif

#endif
