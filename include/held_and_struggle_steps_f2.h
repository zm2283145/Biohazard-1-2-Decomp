/* FILE 2 ONLY | include > held_and_struggle_steps_f2.h */
#ifndef HELD_AND_STRUGGLE_STEPS_F2_H
#define HELD_AND_STRUGGLE_STEPS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "motion_ref.h"
#include "effect.h"

extern DrawObjFull gPlayers[];
extern u16 gOptionsScenario[];
extern u8 gOptionsHalfRate[];
extern MotRef D_006D57D0[];
extern MotRef D_006DC270[];
extern MotRef D_24A380[1];
extern u8 D_4912BE[];

s32 Char_CheckZonesAndIdle();
s32 Char_TakeMotionChange();
void Char_SaveStart();
void or_primary_animation_track_flags_82();
void Char_StartMotionRef(DrawObjFull *o, f32 a, f32 b, MotRef *m);
u8 Char_FindSideOfRoomModel(DrawObjFull *o, s16 turn);
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate();
s32 is_locally_controlled_actor();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
s32 Char_CheckNothingAfterStickFlick();
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate();
void toggle_camera_override_mode_one_to_zero_other_modes_to_three_candidate();
void func_00631CE0();
void choose_actor_gauge_flag();
s32 func_00567830();
s32 func_00568080();
s32 Struggle_StepGrab1And2();
s32 func_005689B0();
s32 func_00569130();
s32 func_00568830();
s32 service_action_five_flagged_metric_branch_and_recovery_states_six_ten();
s32 service_action_five_metric_high_bit_to_state_seven_and_six_recovery();
s32 service_action_five_metric_102_and_state_three_publish_ten();
s32 func_00568B30();
s32 func_00568C40();
s32 func_00568D50();
s32 func_00569530();
s32 func_00568E70();
s32 func_00568EF0();
s32 func_00569010();
s32 func_00569450();
void Actor_QueueDoorReaction();
void set_resource_instance_high_flag(u8 i, s8 on);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 Char_CheckNothingAfterCondition();
s32 Char_CheckObstacle();
s32 check_action_button_for_local_player();
s32 Char_CheckRun();
s32 Char_CheckWalk();
s32 Char_CheckBackAway();
s32 Char_CheckTurn();

void Char_StepThrownDown(DrawObjFull *o);
s32 Char_CheckStruggleFree(DrawObjFull *o);
s32 Char_CheckHeldByMany(DrawObjFull *o);
s32 Char_AnswerHitByMotion(DrawObjFull *o);
void complete_interaction_and_wait_timed(DrawObjFull *o);
void Char_UseHandItemAtDoorSpot(DrawObjFull *o);
s32 Char_PrioritizeControls(DrawObjFull *o);

#endif
