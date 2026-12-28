#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > tentacle_tip_steps.h */
#ifndef TENTACLE_TIP_STEPS_H
#define TENTACLE_TIP_STEPS_H

/* The tentacle tip actions and the steps they dispatch. */
#include "enemy_step.h"
#include "tentacle_tip.h"

/* Actions. */
void dispatch_variant_f_primary_two(Thing *t);
void dispatch_variant_f_terminal_action_four(Thing *t);
void dispatch_variant_f_persistent_hidden(Thing *t);

/* Movement. */
void variant_f_motion0_boundary_count(Thing *o);
void variant_f_motion1_countdown(Thing *o);
void tick_variant_f_turn_wait(DrawObjFull *o);
void func_005B5380(Thing *t);
void tick_variant_f_turn(Thing *t);
void tick_variant_f_turn_2(Thing *t);
void tick_variant_f_turn_3(Thing *t);

void variant_f_hide_and_suppress_motion_terminal_action_candidate(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void TentacleTip_RunMoveAction(Thing *t);

/* Movement. */
void TentacleTip_HeadForItem(Thing *t);
void TentacleTip_GlideToSentPose(Thing *t);

/* Death. */
void TentacleTip_DieA(Thing *o);
void TentacleTip_DieB(Thing *o);
void TentacleTip_FadeOut(Thing *t);

/* Hidden. */
void TentacleTip_HideUntilOurs(Thing *o);
void TentacleTip_HideThenDrop(Thing *o);
void TentacleTip_WaitForItem(Thing *t);
void TentacleTip_WaitHiddenForTarget(Thing *t);
void TentacleTip_Respawn(Thing *t);
#else

/* Actions. */
void TentacleTip_Init(Thing *t);
void Enemy_StepWithInterest4(Thing *t);

/* Movement. */
void TentacleTip_GlideToSentPose(Thing *t);

/* Death. */
void TentacleTip_DieMotionA(Thing *t);
void TentacleTip_DieMotionB(Thing *t);
void TentacleTip_StepShrinkAway();
#endif

/* Hidden. */
#ifdef VERSION_F2
void TentacleTip_Respawn();
void TentacleTip_DropAndEnterRoom(Thing *t);
#endif

#endif

#else
#ifndef TENTACLE_TIP_STEPS_H
#define TENTACLE_TIP_STEPS_H

/* The tentacle tip actions and the steps they dispatch. */
#include "enemy_step.h"
#include "tentacle_tip.h"

/* Actions. */
void dispatch_variant_f_primary_two(Thing *t);
void dispatch_variant_f_terminal_action_four(Thing *t);
void dispatch_variant_f_persistent_hidden(Thing *t);

/* Movement. */
void variant_f_motion0_boundary_count(Thing *o);
void variant_f_motion1_countdown(Thing *o);
void tick_variant_f_turn_wait(DrawObjFull *o);
void func_005B5380(Thing *t);
void tick_variant_f_turn(Thing *t);
void tick_variant_f_turn_2(Thing *t);
void tick_variant_f_turn_3(Thing *t);

void variant_f_hide_and_suppress_motion_terminal_action_candidate(Thing *t);

#ifdef VERSION_F1

/* Actions. */
void dispatch_variant_f_primary_one(Thing *t);

/* Movement. */
void TentacleTip_HeadForItem(Thing *t);
void variant_f_twenty_update_saved_transform_interpolation_candidate(Thing *t);

/* Death. */
void variant_f_motion_terminal_effect(Thing *o);
void variant_f_motion_b_terminal_effect(Thing *o);
void TentacleTip_FadeOut(Thing *t);

/* Hidden. */
void variant_f_hide_until_room_class_gate(Thing *o);
void variant_f_hide(Thing *o);
void TentacleTip_WaitForItem(Thing *t);
void variant_f_hidden_wait(Thing *t);
void TentacleTip_Respawn(Thing *t);
#else

/* Actions. */
void TentacleTip_Init(Thing *t);
void Enemy_StepWithInterest4(Thing *t);

/* Movement. */
void TentacleTip_GlideToSentPose(DrawObjFull *o);

/* Death. */
void TentacleTip_DieMotionA(DrawObjFull *o);
void TentacleTip_DieMotionB(DrawObjFull *o);
void TentacleTip_StepShrinkAway(Thing *t);
#endif

/* Hidden. */
#ifdef VERSION_F2
void TentacleTip_Respawn(Thing *t);
void TentacleTip_DropAndEnterRoom(Thing *t);
#endif

#endif

#endif
