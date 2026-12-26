#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > crow_steps.h */
#ifndef CROW_STEPS_H
#define CROW_STEPS_H

/* The crow actions and the steps they dispatch. */
#include "enemy_step.h"
#include "crow_actions.h"

void Crow_GlideToSentPose(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void Crow_Init(Thing *t);
void Crow_RunMoveAction(Thing *t);
void Crow_Attack(Thing *t);
void Crow_RunHurtAction(Thing *t);
void Crow_Down(Thing *t);
void Crow_Waiting(Thing *t);

/* Moving and attacking. */
void Crow_MoveStep0(Thing *t);
void Crow_MoveStep1(Thing *t);
void Crow_MoveStep2(Thing *t);
void Crow_MoveStep3(Thing *o);
void Crow_MoveStep4(Thing *o);
void Crow_MoveStep6(Thing *t);
void Crow_TakeOffStep(Thing *t);
void Crow_ChaseFlyStep(Thing *t);
void Crow_ClimbAwayStep(Thing *t);
void Crow_RoamFlyStep(Thing *t);

/* After a hit. */
void Crow_TakeOffAfterHitStep(Thing *t);
void Crow_HurtAndTakeOffStep(Thing *t);
void tick_variant_e_stand_sequence(DrawObjFull *o);
void Crow_DropToFloorAfterHit(Thing *t);

/* Waiting. */
void Crow_CircleStep(Thing *t);
void Crow_HideStep(Thing *o);
#else

/* Actions. */
void Crow_StartF2();
void Enemy_StepWithInterest10(Thing *t);
void Crow_AttackF2(Thing *t);
void Crow_RunHurtAction(Thing *t);
void Crow_Down(Thing *t);
void Crow_Waiting(Thing *t);
void func_005B96A0(Thing *t);

/* Moving and attacking. */
void Crow_MoveStep0F2(Thing *t);
void Crow_MoveStep1F2(Thing *t);
void Crow_MoveStep2F2(Thing *t);
void Crow_MoveStep3F2(DrawObjFull *o);
void Crow_MoveStep4F2(DrawObjFull *o);
void Crow_IdlePeckOrLook(Thing *t);
void Crow_MoveStep6F2(Thing *t);
void Crow_TakeOffStepF2(Thing *t);
void func_005B66F0(Thing *t);
void Crow_DescendAndLand(Thing *t);
void Crow_ClimbAwayStepF2(Thing *t);
void Crow_DropAndTakeOff(Thing *t);
void func_005B71A0(Thing *t);
#endif

/* Attacking. */
#ifdef VERSION_F2
void Crow_AttackStep0(Thing *t);
void Crow_AttackStep1(Thing *t);
void Crow_PeckGrabbedPlayer(Thing *t);
#endif

#endif

#else
#ifndef CROW_STEPS_H
#define CROW_STEPS_H

/* The crow actions and the steps they dispatch. */
#include "enemy_step.h"
#include "crow_actions.h"

void Crow_GlideToSentPose(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void Crow_Init(Thing *t);
void Crow_RunMoveAction(Thing *t);
void Crow_Attack(Thing *t);
void Crow_RunHurtAction(Thing *t);
void Crow_Down(Thing *t);
void Crow_Waiting(Thing *t);

/* Moving and attacking. */
void Crow_MoveStep0(Thing *t);
void Crow_MoveStep1(Thing *t);
void Crow_MoveStep2(Thing *t);
void Crow_MoveStep3(Thing *o);
void Crow_MoveStep4(Thing *o);
void Crow_MoveStep6(Thing *t);
void Crow_TakeOffStep(Thing *t);
/* match: empty parameter list lets Crow_ChaseFlyStep take CrowChaseFlyView * without a cast CSE. */
void Crow_ChaseFlyStep();
void Crow_ClimbAwayStep(Thing *t);
void Crow_RoamFlyStep(Thing *t);

/* After a hit. */
void Crow_TakeOffAfterHitStep(Thing *t);
void Crow_HurtAndTakeOffStep(Thing *t);
void tick_variant_e_stand_sequence(DrawObjFull *o);
void Crow_DropToFloorAfterHit(Thing *t);

/* Waiting. */
void Crow_CircleStep(Thing *t);
void Crow_HideStep(Thing *o);
#else

/* Actions. */
void func_005B5900(Thing *t);
void Enemy_StepWithInterest10(Thing *t);
void Crow_AttackF2(Thing *t);
void Crow_RunHurtAction(Thing *t);
void Crow_Down(Thing *t);
void Crow_Waiting(Thing *t);
void func_005B96A0(Thing *t);

/* Moving and attacking. */
void Crow_MoveStep0F2(Thing *t);
void Crow_MoveStep1F2(Thing *t);
void Crow_MoveStep2F2(Thing *t);
void Crow_MoveStep3F2(DrawObjFull *o);
void Crow_MoveStep4F2(DrawObjFull *o);
void Crow_IdlePeckOrLook(Thing *t);
void Crow_MoveStep6F2(Thing *t);
void Crow_TakeOffStepF2(Thing *t);
void func_005B66F0(Thing *t);
void Crow_DescendAndLand(Thing *t);
void Crow_ClimbAwayStepF2(Thing *t);
void Crow_DropAndTakeOff(Thing *t);
void func_005B71A0(Thing *t);
#endif

/* Attacking. */
#ifdef VERSION_F2
void Crow_AttackStep0(Thing *t);
void Crow_AttackStep1(Thing *t);
void Crow_PeckGrabbedPlayer(Thing *t);
#endif

#endif

#endif
