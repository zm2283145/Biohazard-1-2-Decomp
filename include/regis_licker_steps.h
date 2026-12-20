#ifndef REGIS_LICKER_STEPS_H
#define REGIS_LICKER_STEPS_H

/* The regis licker actions and the steps they dispatch. */
#include "enemy_step.h"
#include "regis_licker.h"

typedef struct RegisInitView RegisInitView;

/* Actions. */
void RegisLicker_RunIdleAction(Thing *t);
void RegisLicker_RunAttackAction(Thing *t);
void RegisLicker_RunHurtAction(Thing *t);

/* Attacks. */
void RegisLicker_PitchedAttackStep(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void RegisLicker_Init(RegisInitView *o);
void RegisLicker_RunDownAction(Thing *t);
#else

/* Actions. */
void func_00583CA0(Thing *t);
void func_00584E10(Thing *t);

/* Attacks. */
void func_00584340(Thing *t);
void RegisLicker_TripleSlash(Thing *t);
void f2_func_00584740(Thing *t);
#endif

#endif
