#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > regis_licker_steps.h */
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
void RegisLicker_Init();
void RegisLicker_RunDownAction(Thing *t);

/* Attacks. */
void RegisLicker_TongueSnare(Thing *t);
void RegisLicker_TripleSlash(Thing *t);
void RegisLicker_PullHeldVictim(Thing *t);
#endif

/* Idle and hurt. */
void RegisLicker_IdleStep(Thing *t);
void RegisLicker_TurnToFaceTargetStep(Thing *t);
void RegisLicker_WaitInvulnerableStep(Thing *t);
void RegisLicker_Flinch(Thing *t);
#ifdef VERSION_F1
void RegisLicker_RecoilA(DrawObjFull *o);
void RegisLicker_RecoilB(DrawObjFull *o);
#else
void RegisLicker_FlinchSecondStep(DrawObjFull *o);
void RegisLicker_FlinchThirdStep(DrawObjFull *o);
#endif

#endif

#else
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
void RegisLicker_Init(Thing *t);   /* takes its own view of the thing; see regis_licker_5.c */
void RegisLicker_RunDownAction(Thing *t);

/* Attacks. */
void RegisLicker_TongueSnare(Thing *t);
void RegisLicker_TripleSlash(Thing *t);
void RegisLicker_PullHeldVictim(Thing *t);
#endif

/* Idle and hurt. */
void RegisLicker_IdleStep(Thing *t);
void RegisLicker_TurnToFaceTargetStep(Thing *t);
void RegisLicker_WaitInvulnerableStep(Thing *t);
void RegisLicker_Flinch(Thing *t);
#ifdef VERSION_F1
void related_actor_motion_e(DrawObjFull *o);
void related_actor_motion_f(DrawObjFull *o);
#else
void RegisLicker_FlinchSecondStep(DrawObjFull *o);
void RegisLicker_FlinchThirdStep(DrawObjFull *o);
#endif

#endif

#endif
