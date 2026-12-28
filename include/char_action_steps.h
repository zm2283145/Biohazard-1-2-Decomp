#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > char_action_steps.h */
#ifndef CHAR_ACTION_STEPS_H
#define CHAR_ACTION_STEPS_H

/* Character handlers selected by the action and step bytes. */
#include "object.h"
#ifdef VERSION_F2
#include "actor_d_step.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy_placement.h"
#endif

typedef void (*CharStep)(DrawObjFull *o);

void Char_ActAppear(DrawObjFull *o);
void Char_RunKindStep(DrawObjFull *o);

#ifdef VERSION_F1

/* Actions. */
void Char_StepWeaponAction(DrawObjFull *o);
void Char_RunActionThree(DrawObjFull *o);
void Actor_RunDeadAction(DrawObjFull *o);
void Actor_RunActionFive(DrawObjFull *o);
void actor_action_six_secondary_initialize_and_tick(DrawObjFull *o);
void Noop_Void(void);
void actor_dispatch_noop(void);

/* Action 5, paired motions. */
void Char_StepPairedGrab3(DrawObjFull *o);
void Char_HeldByZombie(DrawObjFull *o);
void update_paired_response_wait62_active63_and_release4_sequence_candidate(DrawObjFull *o);
void Char_HeldByNeptune(DrawObjFull *o);
void Char_HeldAtBoneF2(DrawObjFull *o);
void Char_StepPairedGrab6(DrawObjFull *o);
void Char_StepPairedGrab7(DrawObjFull *o);
void Char_StepPairedGrab8(DrawObjFull *o);
void Char_HeldByDog(DrawObjFull *o);
void Char_StepPairedGrab11(DrawObjFull *o);
void Char_StepPairedGrab12(DrawObjFull *o);
void Char_HeldByLeechman(DrawObjFull *o);
void Char_StepPairedGrab17(DrawObjFull *o);
void Char_StepPairedGrab19(DrawObjFull *o);
void Char_StepPairedGrab18(DrawObjFull *o);
void Char_BittenByPattern(DrawObjFull *o);
void Char_StepPairedGrab23(DrawObjFull *o);
void Char_StepPairedGrab21(DrawObjFull *o);
void Char_HeldInJaws(DrawObjFull *o);
void Char_HeldInLeapingJaws(DrawObjFull *o);
void Char_StepPairedGrab26(DrawObjFull *o);
#else

/* Actions. */
void Char_StepWeaponAction(DrawObjFull *o);
void func_0059CC00(DrawObjFull *o);
void Char_RunDeathAction(DrawObjFull *o);
void Actor_RunActionFiveF2(ActorD *a);
void actor_action_six_secondary_initialize_and_tick(DrawObjFull *o);
void func_00652CA0(void);
void func_00640860(void);

/* Action 1, character movement and scripted motions. */
void Char_StepStand(DrawObjFull *o);
void Char_StepTurn(DrawObjFull *o);
void Char_StepWalk(DrawObjFull *o);
void Char_StepRun(DrawObjFull *o);
void actor_action_one_states_09_0a_0b(DrawObjFull *o);
void Player_LiftEnterUp(ActorF2 *a);
void Player_LiftEnterDown(ActorF2 *a);
void hold_visual1e_secondary_descriptor(DrawObjFull *o);
void Char_WalkToSpotThenPlayThreeMotions(DrawObjFull *o);
void Char_StepClimbOnto(DrawObjFull *o);
void Char_StepClimbDown(DrawObjFull *o);
void Char_StepTurnRound(DrawObjFull *o);
void func_00641F50(DrawObjFull *o);
void Char_StepDoor(DrawObjFull *o);
void actor_action_one_state18_align(DrawObjFull *o);
void Char_AlignAndHoldForPickupConfirm(DrawObjFull *o);
void Player_DoorSlideOut(ActorF2 *a);
void func_006448A0(void);
void Char_StepTurnRoundAtDoor(DrawObjFull *o);
void actor_action_one_state1e_motion_three(DrawObjFull *o);
void actor_action_one_states21_22_motion(DrawObjFull *o);
void actor_action_one_state24_request_wait_and_motion_candidate(DrawObjFull *o);
void actor_action_one_state25_completion(DrawObjFull *o);
void Char_StepDoorMotion(DrawObjFull *o);
void Char_StepDoorWalkOn(DrawObjFull *o);
void Player_DoorExit(ActorF2 *a);
void Char_StepWalkInFromDoor(DrawObjFull *o);
void actor_action_one_state2d_snap(DrawObjFull *o);
void Char_StepHoldMotionUntilTold(DrawObjFull *o);
void Char_StepTakeInHand(DrawObjFull *o);
void actor_action_one_state30_clear_actor_active1_candidate(DrawObjFull *o);
void actor_action_one_state31_motion2017(DrawObjFull *o);
void Char_StepDoorAlign(DrawObjFull *o);
void Player_LiftWait(ActorF2 *a);
void Char_StepLeaveLadder(DrawObjFull *o);
void Char_StepClimbOntoRoomModel(DrawObjFull *o);
void Char_StepClimbOffRoomModel(DrawObjFull *o);
void Char_StepReload(DrawObjFull *o);
void actor_action_one_state39_anchor(DrawObjFull *o);
void Char_StepProbeWalkTo(DrawObjFull *o);
void play_visual_42_then_return(ActorD *a);
void func_0060E6C0(DrawObjFull *o);
void Char_StepCombineItems(DrawObjFull *o);
void Char_WalkThroughDoorForActions42And65(DrawObjFull *o);
void Char_StepCrawlUnder(DrawObjFull *o);
void func_0063FC40(DrawObjFull *o);
void Player_LiftArrive(ActorF2 *a);
void Char_PlayScriptedMotion(ActorF2 *a);
void actor_action_one_state4a_motion1010_hold(DrawObjFull *o);
void actor_action_one_states4b_4c_turn(DrawObjFull *o);
void func_0064BDD0(DrawObjFull *o);
void func_0064BF20(DrawObjFull *o);
void actor_action_one_states53_54_55(DrawObjFull *o);
void Player_DoorEnter(ActorF2 *a);
void Player_DoorEnterQuick(ActorF2 *a);
void Player_DropIntoWater(ActorF2 *a);
void actor_action_one_state59_motion101a(DrawObjFull *o);
void actor_action_one_state5a_halfturn(DrawObjFull *o);
void actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate(DrawObjFull *o);
void Char_StepLieThenGetUp(DrawObjFull *o);
void align_scripted_target_wait_then_move(DrawObjFull *o);
void Char_PlayConditionMotion(ActorF2 *a);
void align_state64_play_two_descriptors_turn(DrawObjFull *o);
void Char_WalkThroughDoorAndLeave(DrawObjFull *o);
void align_actor_then_play_descriptor2d3(DrawObjFull *o);
void Char_StepGoIntoHiding(DrawObjFull *o);
void func_00605820(ActorD *a);
void play_resource_release_descriptors2d7_26e(DrawObjFull *o);
void play_descriptor_2d6_with_task(DrawObjFull *o);
void snap_saved_target_and_loop_descriptor2d4(DrawObjFull *o);
void align_states71_72(DrawObjFull *o);
void func_00606390(DrawObjFull *o);
void steer_by_state_75_76(ActorD *a);
void steer_states77_78_79(ActorD *a);
void steer_states7a_7b_7c(ActorD *a);
void play_descriptor_2dd_then_state_74(DrawObjFull *o);
void play_descriptor_2e1_then_return(DrawObjFull *o);
void align_then_play_descriptor399(DrawObjFull *o);
void play_descriptors39c_39e_clear_mask2(DrawObjFull *o);
void func_00607050(DrawObjFull *o);
void play_side_motion_and_classify_collision(DrawObjFull *o);
void func_0055DD90(DrawObjFull *o);
void Char_WalkToSpotThenPlayDoorEntry(DrawObjFull *o);
void finish_interaction_then_loop_ab9_pair(DrawObjFull *o);
void clear_interaction_flags_play_ab9_pair(DrawObjFull *o);
void loop_ab9_pair_descriptor_plus_three(DrawObjFull *o);
void play_ab9_pair_descriptor_plus_four(DrawObjFull *o);
void func_005FABC0(DrawObjFull *o);
void actor_action_one_state56_align_mode0(DrawObjFull *o);
void complete_interaction_and_wait_timed(DrawObjFull *o);
void play_visual33_exit_descriptors(DrawObjFull *o);
void func_00608D70(DrawObjFull *o);
void Char_ShoulderPartner(DrawObjFull *o);
void Char_StepReleasePair(DrawObjFull *o);
void Char_StepLeanOnPartner(DrawObjFull *o);
void Char_StepGetRevived();
void validate_room_object(DrawObjFull *o);
void validate_room_object_play_descriptor21c(DrawObjFull *o);
void request_room_object_sound(DrawObjFull *o);
void send_object_action4_play_descriptor21d(DrawObjFull *o);
void Char_StepPushRoomModel(DrawObjFull *o);
void Char_StepHitByOwnDoor(DrawObjFull *o);
void finish_shared_room_object_descriptor21b(DrawObjFull *o);
void play_visual36_descriptors125_126(DrawObjFull *o);
void play_visual37_descriptorf6(DrawObjFull *o);
void play_visual3f_motion2034_and_emit_sound(DrawObjFull *o);
void Char_StepStunned(DrawObjFull *o);
void Char_StepScriptedStand(DrawObjFull *o);
void Char_SlideIntoSpotThenEndState(DrawObjFull *o);
void f2_func_0055C520(DrawObjFull *o);
void play_hidden_flag_action30(DrawObjFull *o);
void func_0055C870(DrawObjFull *o);
void Char_AlignAction30ToGoal(ActorAlign *a);
void Char_WaitByGoalThenTurnAway(DrawObjFull *o);
void delay_action3d_motion(DrawObjFull *o);
void func_0055D440(DrawObjFull *o);
void play_ba0_flagged_action30(DrawObjFull *o);
void play_ba0_ba4_flagged_action30(DrawObjFull *o);
void func_0055D830(DrawObjFull *o);
void play_ba0_ba4_flagged_action30_c5(DrawObjFull *o);
void func_0055DA90(DrawObjFull *o);
void play_paired_related_actor_motion(DrawObjFull *o);
void initialize_action3b_then_play(DrawObjFull *o);
void initialize_numeric_action27_contact(DrawObjFull *o);
void align_actor_to_saved_goal(DrawObjFull *o);
void Char_StepSideRoll(DrawObjFull *o);
void play_d2_d3_recovery_motion(DrawObjFull *o);
void play_d4_d5_two_stage_motion(DrawObjFull *o);
void Char_StepThrownDown(DrawObjFull *o);
void Char_StepScriptedMotionD7(DrawObjFull *o);
void Char_StepScriptedMotionD8(DrawObjFull *o);
void Char_StepScriptedMotionD9(DrawObjFull *o);
void Char_WalkToSpotThenSlideWithMotion(DrawObjFull *o);
void Char_PlayShortMotionThenStand(DrawObjFull *o);
void Char_WalkToDoorSpotThenPlayMotion(DrawObjFull *o);
void play_descriptor2e3_turn_half_circle(DrawObjFull *o);
void Char_WalkToSpotThenHoldMotionWithFlag(DrawObjFull *o);
void delay_resource_release(DrawObjFull *o);
void Char_UseHandItemAtDoorSpot(DrawObjFull *o);

/* Action 5, paired motions. */
void Char_HeldByLicker();
void Char_HeldByZombie(DrawObjFull *o);
void Char_HeldFacingEnemy();
void Char_ReturnToStanding(DrawObjFull *t);
void Char_HeldAtBoneF2(DrawObjFull *o);
void Char_HeldAtSideOfEnemy(DrawObjFull *o);
void Char_HeldWhereItStands();
void Char_HeldFaceToFace();
void Char_HeldByDog(DrawObjFull *o);
void Char_HeldByLeechman(DrawObjFull *o);
void Char_HeldAndDragged(DrawObjFull *o);
void Char_HeldInWater();
void Char_HeldAtBoneThenThrown();
void Char_HeldAtSpotOfEnemy();
void Char_HeldThenDroppedInWater();
void Char_HeldInJaws(DrawObjFull *o);
void Char_HeldInLeapingJaws(DrawObjFull *o);
void Char_HeldAndTakenAway(DrawObjFull *o);
#endif

#endif

#else
#ifndef CHAR_ACTION_STEPS_H
#define CHAR_ACTION_STEPS_H

/* Character handlers selected by the action and step bytes. */
#include "object.h"
void Char_StepWeaponAction(DrawObjFull *o);
void Char_StepRaiseWeapon(DrawObjFull *o);

#ifdef VERSION_F2
#include "actor_d_step.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy_placement.h"
#endif

typedef void (*CharStep)(DrawObjFull *o);

void Char_ActAppear(DrawObjFull *o);
void Char_RunKindStep(DrawObjFull *o);

#ifdef VERSION_F1

/* Actions. */
void actor_action_three_secondary_dispatch(DrawObjFull *o);
void actor_action_four_secondary_dispatch(DrawObjFull *o);
void Actor_RunActionFive(DrawObjFull *o);
void actor_action_six_secondary_initialize_and_tick(DrawObjFull *o);
void func_0064A660(void);
void actor_dispatch_noop(void);

/* Action 5, paired motions. */
void Char_StepPairedGrab3(DrawObjFull *o);
void Char_HeldByZombie(DrawObjFull *o);
void Char_StepPairedGrab2(DrawObjFull *o);
void Char_HeldByNeptune(DrawObjFull *o);
void Char_StepPairedGrab5(DrawObjFull *o);
void Char_StepPairedGrab6(DrawObjFull *o);
void Char_StepPairedGrab7(DrawObjFull *o);
void Char_StepPairedGrab8(DrawObjFull *o);
void Char_HeldByDog(DrawObjFull *o);
void Char_StepPairedGrab11(DrawObjFull *o);
void Char_StepPairedGrab12(DrawObjFull *o);
void Char_HeldByLeechman(DrawObjFull *o);
void Char_StepPairedGrab17(DrawObjFull *o);
void Char_StepPairedGrab19(DrawObjFull *o);
void Char_StepPairedGrab18(DrawObjFull *o);
void Char_BittenByPattern(DrawObjFull *o);
void Char_StepPairedGrab23(DrawObjFull *o);
void Char_StepPairedGrab21(DrawObjFull *o);
void Char_HeldInJaws(DrawObjFull *o);
void Char_HeldInLeapingJaws(DrawObjFull *o);
void Char_StepPairedGrab26(DrawObjFull *o);
#else

/* Actions. */
void func_0059CC00(DrawObjFull *o);
void Char_RunDeathAction(DrawObjFull *o);
void Actor_RunActionFiveF2(ActorD *a);
void actor_action_six_secondary_initialize_and_tick(DrawObjFull *o);
void func_00652CA0(void);
void func_00640860(void);

/* Action 1, character movement and scripted motions. */
void Char_StepStand(DrawObjFull *o);
void Char_StepTurn(DrawObjFull *o);
void Char_StepWalk(DrawObjFull *o);
void Char_StepRun(DrawObjFull *o);
void actor_action_one_states_09_0a_0b(DrawObjFull *o);
void func_00641A80(ActorF2 *a);
void func_00641C10(ActorF2 *a);
void hold_visual1e_secondary_descriptor(DrawObjFull *o);
void Char_WalkToSpotThenPlayThreeMotions(DrawObjFull *o);
void Char_StepClimbOnto(DrawObjFull *o);
void Char_StepClimbDown(DrawObjFull *o);
void Char_StepTurnRound(DrawObjFull *o);
void Char_StepPickUp(DrawObjFull *o);
void Char_StepDoor(DrawObjFull *o);
void actor_action_one_state18_align(DrawObjFull *o);
void Char_AlignAndHoldForPickupConfirm(DrawObjFull *o);
void func_00644680(ActorF2 *a);
void func_006448A0(void);
void Char_StepTurnRoundAtDoor(DrawObjFull *o);
void actor_action_one_state1e_motion_three(DrawObjFull *o);
void actor_action_one_states21_22_motion(DrawObjFull *o);
void actor_action_one_state24_request_wait_and_motion_candidate(DrawObjFull *o);
void actor_action_one_state25_completion(DrawObjFull *o);
void Char_StepDoorMotion(DrawObjFull *o);
void Char_StepDoorWalkOn(DrawObjFull *o);
void func_00645DD0(ActorF2 *a);
void Char_StepWalkInFromDoor(DrawObjFull *o);
void actor_action_one_state2d_snap(DrawObjFull *o);
void Char_StepScriptedPickUp(DrawObjFull *o);
void Char_StepTakeInHand(DrawObjFull *o);
void actor_action_one_state30_clear_actor_active1_candidate(DrawObjFull *o);
void actor_action_one_state31_motion2017(DrawObjFull *o);
void Char_StepDoorAlign(DrawObjFull *o);
void func_006481F0(ActorF2 *a);
void f2_func_006482D0(DrawObjFull *o);
void Char_StepClimbOntoRoomModel(DrawObjFull *o);
void Char_StepClimbOffRoomModel(DrawObjFull *o);
void Char_StepReload(DrawObjFull *o);
void actor_action_one_state39_anchor(DrawObjFull *o);
void Char_StepProbeWalkTo(DrawObjFull *o);
void play_visual_42_then_return(ActorD *a);
void func_0060E6C0(DrawObjFull *o);
void Char_StepCombineItems(DrawObjFull *o);
void Char_WalkThroughDoorForActions42And65(DrawObjFull *o);
void Char_StepCrawlUnder(DrawObjFull *o);
void func_0063FC40(DrawObjFull *o);
void func_00647490(ActorF2 *a);
void func_0064B9D0(ActorF2 *a);
void actor_action_one_state4a_motion1010_hold(DrawObjFull *o);
void actor_action_one_states4b_4c_turn(DrawObjFull *o);
void func_0064BDD0(DrawObjFull *o);
void func_0064BF20(DrawObjFull *o);
void actor_action_one_states53_54_55(DrawObjFull *o);
void func_0064C1B0(ActorF2 *a);
void func_0064C340(ActorF2 *a);
void func_0064C4F0(ActorF2 *a);
void actor_action_one_state59_motion101a(DrawObjFull *o);
void actor_action_one_state5a_halfturn(DrawObjFull *o);
void actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate(DrawObjFull *o);
void Char_StepLieThenGetUp(DrawObjFull *o);
void align_scripted_target_wait_then_move(DrawObjFull *o);
void Char_PlayConditionMotion(ActorF2 *a);
void align_state64_play_two_descriptors_turn(DrawObjFull *o);
void Char_WalkThroughDoorAndLeave(DrawObjFull *o);
void align_actor_then_play_descriptor2d3(DrawObjFull *o);
void Char_StepGoIntoHiding(DrawObjFull *o);
void func_00605820(ActorD *a);
void play_resource_release_descriptors2d7_26e(DrawObjFull *o);
void play_descriptor_2d6_with_task(DrawObjFull *o);
void snap_saved_target_and_loop_descriptor2d4(DrawObjFull *o);
void align_states71_72(DrawObjFull *o);
void func_00606390(DrawObjFull *o);
void steer_by_state_75_76(ActorD *a);
void steer_states77_78_79(ActorD *a);
void steer_states7a_7b_7c(ActorD *a);
void play_descriptor_2dd_then_state_74(DrawObjFull *o);
void play_descriptor_2e1_then_return(DrawObjFull *o);
void align_then_play_descriptor399(DrawObjFull *o);
void play_descriptors39c_39e_clear_mask2(DrawObjFull *o);
void func_00607050(DrawObjFull *o);
void play_side_motion_and_classify_collision(DrawObjFull *o);
void play_ba0_flagged_action30_with_banks(DrawObjFull *o);
void Char_WalkToSpotThenPlayDoorEntry(DrawObjFull *o);
void finish_interaction_then_loop_ab9_pair(DrawObjFull *o);
void clear_interaction_flags_play_ab9_pair(DrawObjFull *o);
void loop_ab9_pair_descriptor_plus_three(DrawObjFull *o);
void play_ab9_pair_descriptor_plus_four(DrawObjFull *o);
void func_005FABC0(DrawObjFull *o);
void actor_action_one_state56_align_mode0(DrawObjFull *o);
void complete_interaction_and_wait_timed(DrawObjFull *o);
void play_visual33_exit_descriptors(DrawObjFull *o);
void func_00608D70(DrawObjFull *o);
void Char_ShoulderPartner(DrawObjFull *o);
void Char_StepReleasePair(DrawObjFull *o);
void Char_StepLeanOnPartner(DrawObjFull *o);
void Char_StepGetRevived(DrawObjFull *o);
void validate_room_object(DrawObjFull *o);
void validate_room_object_play_descriptor21c(DrawObjFull *o);
void request_room_object_sound(DrawObjFull *o);
void send_object_action4_play_descriptor21d(DrawObjFull *o);
void Char_StepPushRoomModel(DrawObjFull *o);
void Char_StepHitByOwnDoor(DrawObjFull *o);
void finish_shared_room_object_descriptor21b(DrawObjFull *o);
void play_visual36_descriptors125_126(DrawObjFull *o);
void play_visual37_descriptorf6(DrawObjFull *o);
void play_visual3f_motion2034_and_emit_sound(DrawObjFull *o);
void Char_StepStunned(DrawObjFull *o);
void Char_StepScriptedStand(DrawObjFull *o);
void Char_SlideIntoSpotThenEndState(DrawObjFull *o);
void f2_func_0055C520(DrawObjFull *o);
void play_hidden_flag_action30(DrawObjFull *o);
void func_0055C870(DrawObjFull *o);
void Char_AlignAction30ToGoal(ActorAlign *a);
void Char_WaitByGoalThenTurnAway(DrawObjFull *o);
void delay_action3d_motion(DrawObjFull *o);
void func_0055D440(DrawObjFull *o);
void play_ba0_flagged_action30(DrawObjFull *o);
void play_ba0_ba4_flagged_action30(DrawObjFull *o);
void func_0055D830(DrawObjFull *o);
void play_ba0_ba4_flagged_action30_c5(DrawObjFull *o);
void func_0055DA90(DrawObjFull *o);
void play_paired_related_actor_motion(DrawObjFull *o);
void initialize_action3b_then_play(DrawObjFull *o);
void initialize_numeric_action27_contact(DrawObjFull *o);
void align_actor_to_saved_goal(DrawObjFull *o);
void Char_StepSideRoll(DrawObjFull *o);
void play_d2_d3_recovery_motion(DrawObjFull *o);
void play_d4_d5_two_stage_motion(DrawObjFull *o);
void f2_func_00558E50(DrawObjFull *o);
void Char_StepScriptedMotionD7(DrawObjFull *o);
void Char_StepScriptedMotionD8(DrawObjFull *o);
void Char_StepScriptedMotionD9(DrawObjFull *o);
void Char_WalkToSpotThenSlideWithMotion(DrawObjFull *o);
void Char_PlayShortMotionThenStand(DrawObjFull *o);
void Char_WalkToDoorSpotThenPlayMotion(DrawObjFull *o);
void play_descriptor2e3_turn_half_circle(DrawObjFull *o);
void Char_WalkToSpotThenHoldMotionWithFlag(DrawObjFull *o);
void delay_resource_release(DrawObjFull *o);
void Char_UseHandItemAtDoorSpot(DrawObjFull *o);

/* Action 5, paired motions. */
void func_00617530(ActorD *a);
void Char_HeldByZombie(ActorD *a);
void func_00618BA0(ActorD *a);
void Char_ReturnToStanding(DrawObjFull *t);
void Char_HeldAtBoneF2(ActorD *a);
void func_0061E030(ActorD *a);
void func_0061A2F0(ActorD *a);
void func_00619C50(ActorD *a);
void Char_HeldByDog(ActorD *a);
void Char_HeldByLeechman(ActorD *a);
void Char_HeldAndDragged(ActorD *a);
void func_0061B760(ActorD *a);
void func_0061BC80(ActorD *a);
void func_0061F8B0(ActorD *a);
void func_0061C440(ActorD *a);
void Char_HeldInJaws(ActorD *a);
void Char_HeldInLeapingJaws(ActorD *a);
void Char_HeldAndTakenAway(ActorD *a);
#endif

#endif

#endif
