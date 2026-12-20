/* FILE 1 ONLY | game > enemies > gamma hunter > gamma_hunter_down_steps_f1.c */
/* Action 4 indexes all nine steps. The item health table uses a biased base
   eight bytes into this array, at D_006D62B8. */
#include "gamma_hunter_down_steps.h"

EnemyStep jtbl_006D62B0[9] = {
    GammaHunter_LieDownStep,
    GammaHunter_GetUpTurnedStep,
    GammaHunter_CollapseStep,
    GammaHunter_LieDownAgainStep,
    GammaHunter_GetUpStep,
    GammaHunter_DieStep,
    GammaHunter_LieDownLastStep,
    GammaHunter_GetUpLastStep,
    GammaHunter_DieInWaterStep,
};
