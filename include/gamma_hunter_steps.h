#ifndef GAMMA_HUNTER_STEPS_H
#define GAMMA_HUNTER_STEPS_H

/* The gamma hunter actions and the steps they dispatch. */
#include "enemy_step.h"
#include "gamma_hunter_actions.h"
#include "enemy_splash.h"

/* Actions. */
void GammaHunter_Move(Thing *t);
void GammaHunter_Attack(Thing *t);

/* Movement. */
void GammaHunter_TurnInPlaceStep(Thing *t);
void GammaHunter_IdleStep(Thing *t);
void GammaHunter_SideStepTurnStep(DrawObjFull *o);
void func_0057AA10(Thing *t);

/* Attacks. */
void GammaHunter_BehindAttackStep(Thing *t);
void GammaHunter_SwipeStep(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void GammaHunter_Hurt(Thing *t);
void GammaHunter_Down(Thing *t);

/* Attacks. */
void func_0057B140(Thing *t);
void GammaHunter_GrabAttackStep(Thing *o);
void GammaHunter_GrabAttackOtherStep(Thing *o);

/* After a hit. */
void GammaHunter_Flinch(Thing *t);
void GammaHunter_FlinchBySide(Thing *t);
void primary_three_state3_ballistic_response_away_from_bound_entity_candidate(Thing *t);
#else

/* Actions. */
void func_0057E910(Thing *t);
void func_00580B60(Thing *t);
void f2_func_005813A0(Thing *t);

/* Movement. */
void func_0057ED80(Thing *t);

/* Attacks. */
void func_0057FC50(Thing *t);
void func_00580000(Thing *t);
void func_00580360(Thing *t);
void func_00580490(Thing *t);
void func_00580710(Thing *t);
void func_00580840(Thing *t);
#endif

#endif
