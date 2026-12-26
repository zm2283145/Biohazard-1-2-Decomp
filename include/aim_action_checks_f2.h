/* FILE 2 ONLY | include > aim_action_checks_f2.h */
#ifndef AIM_ACTION_CHECKS_F2_H
#define AIM_ACTION_CHECKS_F2_H

#include "char_step_helpers_f2.h"
#include "row_views_f2.h"

extern WeaponRowKind D_006E5945[];

s32 Char_CheckZonesAndIdle();
s32 Char_StepReadyWeapon();
s32 Char_CheckAimTurnLeft();
s32 Char_CheckAimTurnRight();
s32 Char_CheckNextStrike();
s32 Char_CheckReadyWeapon();
s32 Char_ItemStepReady();
s32 Char_ItemStepRepeatUseNarrow();
s32 enter_resource_state_one_on_low_control_bits_else_run_policy_but_return_zero();
s32 Char_StepHoldFire();
s32 Char_StepStandingReady();
s32 Player_CheckConfirmAimRelease();
s32 f2_func_00555F80();
s32 Player_CheckIdleOrReadyWeapon();
s32 end_actor_phase4_when_f80_bit10_released_candidate();
s32 gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate();
s32 func_00554C10();
s32 func_00555E80();
s32 func_00556370();
s32 func_00556590();
s32 Char_CheckWalkWithWeapon();
s32 func_00604E00();
s32 func_00605130();
s32 func_00605170();
s32 func_00605220();
void func_00631CE0();
s32 route_actor_phase2_3_request_release();
s32 steer_actor_yaw();

s32 Char_CheckNextBlow(DrawObjFull *o);
void Char_CheckAimStep(DrawObjFull *o);

#endif
