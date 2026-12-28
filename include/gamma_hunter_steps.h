#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > gamma_hunter_steps.h */
#ifndef GAMMA_HUNTER_STEPS_H
#define GAMMA_HUNTER_STEPS_H

/* The gamma hunter actions and the steps they dispatch. */
#include "enemy_step.h"
#include "gamma_hunter_actions.h"
#include "enemy_splash.h"
#include "gamma_hunter_down_steps.h"

/* Actions. */
void GammaHunter_Move(Thing *t);
void GammaHunter_Attack(Thing *t);
void GammaHunter_Hurt(Thing *t);
void GammaHunter_Down(Thing *t);

/* Movement. */
void GammaHunter_TurnInPlaceStep(Thing *t);
void GammaHunter_IdleStep(Thing *t);
void GammaHunter_SideStepTurnStep(DrawObjFull *o);
void GammaHunter_LeapStep(Thing *t);

/* Attacks. */
void GammaHunter_BehindAttackStep(Thing *t);
void GammaHunter_SwipeStep(Thing *t);

/* After a hit. */
void GammaHunter_Flinch(Thing *t);
void GammaHunter_FlinchBySide(Thing *t);
void GammaHunter_KnockbackFlyStep(Thing *t);

#ifdef VERSION_F1

/* Attacks. */
void GammaHunter_LungeFromWaterStep(Thing *t);
void GammaHunter_GrabAttackStep(Thing *o);
void GammaHunter_GrabAttackOtherStep(Thing *o);

#else

/* Actions. */
void GammaHunter_StartF2();

/* Movement. */
void GammaHunter_WalkRoute(Thing *t);

/* Attacks. */
void GammaHunter_LungeFromWaterStep(Thing *t);
void GammaHunter_StepSwallowPull(Thing *t);
void GammaHunter_GrabAttackStep(Thing *t);
void GammaHunter_GrabSwallowFront(Thing *t);
void GammaHunter_GrabAttackOtherStep(Thing *t);
void GammaHunter_GrabSwallowJump(Thing *t);


/* Down. */
void GammaHunter_StepFallAndLie();
void func_005817F0(Thing *t);
void GammaHunter_StepDieForward();
void func_00581BA0(Thing *t);
void GammaHunter_StepDieBackward();
#endif

#endif

#else
#ifndef GAMMA_HUNTER_STEPS_H
#define GAMMA_HUNTER_STEPS_H

/* The gamma hunter actions and the steps they dispatch. */
#include "enemy_step.h"
#include "gamma_hunter_actions.h"
#include "enemy_splash.h"
#include "gamma_hunter_down_steps.h"

/* Actions. */
void GammaHunter_Move(Thing *t);
void GammaHunter_Attack(Thing *t);
void GammaHunter_Hurt(Thing *t);
void GammaHunter_Down(Thing *t);

/* Movement. */
void GammaHunter_TurnInPlaceStep(Thing *t);
void GammaHunter_IdleStep(Thing *t);
void GammaHunter_SideStepTurnStep(DrawObjFull *o);
void GammaHunter_LeapStep(Thing *t);

/* Attacks. */
void GammaHunter_BehindAttackStep(Thing *t);
void GammaHunter_SwipeStep(Thing *t);

/* After a hit. */
void GammaHunter_Flinch(Thing *t);
void GammaHunter_FlinchBySide(Thing *t);
/* match: empty parameter list lets the definition take GammaBallisticView * without a cast CSE. */
void GammaHunter_KnockbackFlyStep();

#ifdef VERSION_F1

/* Attacks. */
void GammaHunter_LungeFromWaterStep(Thing *t);
void GammaHunter_GrabAttackStep(Thing *o);
void GammaHunter_GrabAttackOtherStep(Thing *o);

#else

/* Actions. */
void func_0057E910(Thing *t);

/* Movement. */
void GammaHunter_WalkRoute(Thing *t);

/* Attacks. */
void GammaHunter_LungeFromWaterStep(Thing *t);
void GammaHunter_StepSwallowPull(Thing *t);
void GammaHunter_GrabAttackStep(Thing *t);
void GammaHunter_GrabSwallowFront(Thing *t);
void GammaHunter_GrabAttackOtherStep(Thing *t);
void GammaHunter_GrabSwallowJump(Thing *t);


/* Down. */
void GammaHunter_StepFallAndLie(Thing *t);
void func_005817F0(Thing *t);
void f2_func_00581A00(Thing *t);
void func_00581BA0(Thing *t);
void GammaHunter_StepDieBackward(Thing *t);
#endif

#endif

#endif
