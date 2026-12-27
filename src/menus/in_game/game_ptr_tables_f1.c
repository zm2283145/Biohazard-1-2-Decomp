/* FILE 1 ONLY | menus > in game > game_ptr_tables_f1.c */
/* GAME.BIN: initialized non-enemy dispatch, script opcode, and data pointer tables. */
#include "common.h"
#include "src/menus/in_game/game_ptr_tables_f1.h"

u32 D_006D4F10[4] = {
    (u32)Effect_StartColourParticle, (u32)integrate_local_effect_motion, (u32)tick_effect_fade_after_delay, 0x00000000U,
};

u32 D_006D5C30[4] = {
    (u32)ItemObj_Update, (u32)tick_owned_weapon_instance_six_parts_six_wmd_channels_and_matrices_candidate,
    (u32)activate_delayed_resource_instance_only_at_exact_zero_counter_candidate, (u32)ItemObj_Update,
};

u32 D_006D5DB0[8] = {
    (u32)InteractionJob_Start, (u32)InteractionJob_ClaimItemSlot, (u32)InteractionJob_QueueMarker, (u32)func_005719B0,
    (u32)InteractionJob_WaitForClaim, (u32)InteractionJob_ResumeOrCancel, 0x00000000U, 0x00000000U,
};

u32 D_006D6010[44] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x0001FF00U, 0x00010000U, 0x0FFF0000U, 0x00010001U, 0x00000100U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x270FFF00U, 0x00010009U, 0x00FF0000U, 0x00020105U, 0x00000200U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x0001010AU, 0x00010000U, 0x00FF0000U, 0x00030105U, 0x00000100U, 0x04000000U, 0x00000000U, 0x00000000U,
    0x03200100U, 0x00010000U, 0x00010000U, 0x00040103U, 0x000A0200U, 0x40000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0xFFFF0064U,
};

u32 D_006DDB30[264] = {
    (u32)Char_CheckStandActions, (u32)Char_ChooseActionTurningOnSpot,
    (u32)Char_ChooseActionTurningOnSpot, (u32)Char_ChooseActionWalking,
    (u32)Char_ChooseActionTurningWalking,
    (u32)Char_ChooseActionTurningWalking, (u32)Char_ChooseActionRunning,
    (u32)Char_ChooseActionTurningRunning,
    (u32)Char_ChooseActionTurningRunning, (u32)Char_ChooseActionBackingAway,
    (u32)Char_ChooseActionTurningBackingAway, (u32)Char_ChooseActionTurningBackingAway,
    (u32)Char_ChooseActionStep0C, (u32)Char_ChooseActionSteps0D0E,
    (u32)Char_ChooseActionSteps0D0E, (u32)Char_ChooseActionSteps0F1034,
    (u32)Char_ChooseActionSteps0F1034, (u32)route_actor_by_stick, (u32)func_0068F680,
    (u32)actor_action_one_ce2_f80_transition, (u32)actor_action_one_ce2_f80_transition,
    (u32)Char_ChooseActionQuickTurning,
    (u32)Char_CheckZonesInStep16,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_CheckNothingInStep19, (u32)Char_CheckStep1AConfirm,
    (u32)Char_StepAlwaysZero, (u32)Char_TryZoneOrIdleAction,
    (u32)Char_CheckStep1DConfirm, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_TryZoneOrIdleAction,
    (u32)Char_TryZoneOrIdleAction, (u32)Char_TryZoneOrIdleAction,
    (u32)Char_StepAlwaysZero,
    (u32)wait_for_item_action_confirmation,
    (u32)Char_TryZoneOrIdleAction, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_CheckStep2CInterrupt, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_TryZoneOrIdleAction,
    (u32)Char_StepAlwaysZero, (u32)Char_TryZoneOrIdleAction,
    (u32)Char_ChooseActionStopping, (u32)Char_StepAlwaysZero,
    (u32)Char_ChooseActionSteps0F1034, (u32)Char_StepAlwaysZero,
    (u32)Char_WaitForServerAnswer,
    (u32)Char_StepAlwaysZero, (u32)Char_TryZoneOrIdleAction,
    (u32)Char_CheckZonesInStep39,
    (u32)Char_CheckObstacleInStep3A,
    (u32)Char_StepAlwaysZero,
    (u32)actor_category_zero_transition_predicate_candidate_005F7E80,
    (u32)Char_StepAlwaysZero, (u32)Char_CheckStepEndButton,
    (u32)Char_CheckStepEndButton, (u32)Char_CheckStepEndButton,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_CheckStandActions,
    (u32)actor_action_one_ce2_f80_transition, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero,
    (u32)Char_PrioritizeControls,
    (u32)Char_ChooseActionReadyTurningOnSpot, (u32)Char_ChooseActionReadyTurningOnSpot,
    (u32)Char_ChooseActionReadyWalking, (u32)Char_ChooseActionReadyTurningWalking,
    (u32)Char_ChooseActionReadyTurningWalking, (u32)Char_ChooseActionReadyRunning,
    (u32)Char_ChooseActionReadyTurningRunning, (u32)Char_ChooseActionReadyTurningRunning,
    (u32)Char_ChooseActionReadyBackingAway, (u32)Char_ChooseActionReadyTurnBackAway,
    (u32)Char_ChooseActionReadyTurnBackAway, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero,
    (u32)Char_StepClip101CRelease,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero,
    (u32)actor_category_zero_transition_predicate_candidate_005F7CE0, (u32)func_005F7D60,
    (u32)actor_action_one_ce2_f80_transition, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)func_005F5520, (u32)func_005F5530,
    (u32)route_actor_f78_flag_to_d10_mode_and_optional_secondary6e_candidate, (u32)func_005F55C0,
    (u32)func_005F55D0, (u32)func_005F55E0, (u32)func_005F5600, (u32)func_005F5600, (u32)func_005F5600,
    (u32)preempt_actor_category_zero_control, (u32)preempt_actor_control_chain,
    (u32)preempt_actor_control_chain,
    (u32)preempt_actor_control_chain_or_select_secondary74_when_f80_bit1_clear_candidate,
    (u32)preempt_actor_control_chain_or_select, (u32)preempt_actor_control_chain_or_select,
    (u32)preempt_actor_reduced_control_chain_or_select_secondary74_when_f80_bit2_clear_candidate,
    (u32)preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate,
    (u32)preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate, (u32)func_005F5CF0,
    (u32)func_005F5D00, (u32)seed_actor_cdd_and_edge_timer, (u32)func_005F5D60,
    (u32)Char_StepCddEdgeAction,
    (u32)select_actor_secondary81_from_f7c_bit8_candidate,
    (u32)select_actor_secondary81_from_f7c_bit4_candidate, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)func_005F5FE0,
    (u32)select_actor_secondary8a_when_f80_bit1_clear_candidate, (u32)func_005F6040,
    (u32)select_actor_secondary8a_from_second_f80_bit1_clear_adapter_candidate, (u32)func_005F60A0,
    (u32)func_005F60B0, (u32)func_005F60C0, (u32)func_005F60C0, (u32)route_control_request,
    (u32)route_control_request, (u32)func_005F61B0, (u32)func_005F61B0, (u32)func_005F61B0,
    (u32)func_005F61B0, (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_SteerPair,
    (u32)Char_SteerPair,
    (u32)Char_SteerPair,
    (u32)Char_SteerPair,
    (u32)Char_SteerPair,
    (u32)Char_SteerPair,
    (u32)Char_SteerPair,
    (u32)Char_SteerPair,
    (u32)Char_SteerPair,
    (u32)Char_SteerPair,
    (u32)Char_SteerPair,
    (u32)route_related_actor_release, (u32)route_related_actor_release, (u32)route_related_actor_release,
    (u32)route_related_actor_release, (u32)route_related_actor_release, (u32)route_related_actor_release,
    (u32)route_related_actor_release, (u32)route_related_actor_release, (u32)route_related_actor_release,
    (u32)route_related_actor_release, (u32)route_related_actor_release,
    (u32)route_room_object_request_count_and_direction_states_candidate,
    (u32)route_shared_room_object_flag_owner_and_phase3_direction_candidate, (u32)func_005F7770,
    (u32)func_005F7780, (u32)arbitrate_shared_object, (u32)Char_StepAlwaysZero,
    (u32)Char_JoinSharedObjectPush, (u32)Char_SteerPair,
    (u32)roll_gauge_boost_or_reset, (u32)actor_category_zero_transition_predicate_candidate_005F7CA0,
    (u32)actor_category_zero_transition_predicate_candidate_005F7D20, (u32)func_00558920,
    (u32)interrupt_metric_state_to_bc, (u32)enter_primary_one_state_bc, (u32)func_00558A40,
    (u32)func_00558A50,
    (u32)choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window,
    (u32)func_00558BE0, (u32)func_00558BF0, (u32)func_00558C00, (u32)func_00558C10,
    (u32)coordinate_phase_two_against_eight_roster_actor_states_c4_c5_c8_c9, (u32)func_00558D00,
    (u32)interrupt_to_c4_on_roster_c3_phase_two_else_consume_twenty_metric_units, (u32)func_00558E50,
    (u32)func_00558E60, (u32)interrupt_on_early_roster_c3_else_consume_metric_with_old_zero_timeout,
    (u32)func_00559000, (u32)func_00559010, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero,
    (u32)consume_control_requests_then_choose_d0_d1_or_primary_three_state14,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)enter_primary_one_state_cd_when_f7c_bit8_is_set,
    (u32)enter_primary_one_state_cd_when_f7c_bit4_is_set, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)tick_actor_cdd_metric_and_enter_d8, (u32)tick_actor_cdd_metric_and_enter_d9, (u32)func_0054E960,
    (u32)func_0054E970, (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_SteerPair, (u32)func_005F5D10,
    (u32)func_0054E980, (u32)func_005F55F0, (u32)return_zero_o2_terminal_adapter, 0x00000000U, 0x00000000U,
    0x00140001U, 0xFF1CFF11U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0xC1200000U, 0x41200000U, 0x41F00000U, 0x00000005U, 0x00000000U, 0xC1200000U, 0x00000000U,
    0x41F00000U, 0x00000013U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x428C0000U,
};

u32 D_006DF6E0[4] = {
    (u32)D_006DF6B0, (u32)D_006DF6C0, (u32)D_006DF6D0, 0x00000000U,
};

u32 D_006E0350[16] = {
    0xFFFF0001U, 0xFF150906U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E0460[4] = {
    (u32)D_006E03D0, (u32)D_006E0410, 0x00000000U, 0x00000000U,
};

u32 D_006E04D0[4] = {
    (u32)D_006E0470, (u32)D_006E0490, (u32)D_006E04B0, 0x00000000U,
};

u32 D_006E2480[4] = {
    (u32)D_006E2410, 0x006E2410U, 0x006E2410U, 0x006E2410U,
};

u32 D_006FD420[12] = {
    0x06050A05U, 0x08050705U, 0x000000FFU, 0x00000000U, 0x0023B0F8U, 0x0023B100U, (u32)D_006FD420,
    0x0023B108U, 0x0023B110U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00707E80[4] = {
    (u32)D_00707E50, (u32)D_00707E60, (u32)D_00707E70, 0x00000000U,
};

u32 D_00709270[4] = {
    (u32)func_006D3370, (u32)func_006D3370, (u32)func_006D3370, (u32)func_006D3370,
};

/* D_00709680 is the jump table of Zone_PlaceActorAtKind1Pose, built from C. */

/* D_007097E0 is the jump table of Effect_SampleTrackPose, built from C. */

/* the jump table of MotEvent_Effect comes from its C */

/* D_00709A90 is the jump table of select_interaction_response_code_from_actor_policy_and_contact_candidate, built from C. */

/* D_00709BA0 is the jump table of Char_HasItemMatchingSelector, built from C. */

/* D_00709BE0 is the jump table of record_local_actor_resource_recipe, built from C. */

/* D_00709E90 is the jump table of func_00590D90, built from C. */

/* D_00709ED0 is the jump table of Zone_StartDoorWalkFromKind1, built from C. */

/* D_00709F00 is the jump table of admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate, built from C. */

/* D_0070A810 is the jump table of GamePhase_ScenarioEnd, built from C. */
/* D_0070A860 is the jump table of GamePhase_ScenarioEndOnline, built from C. */

/* D_0070AB70 retired: jump table built from C. */

/* The tables at 0x0070B240, 0x0070B270 and 0x0070B2A0 are func_005FBF80's jump tables, built from C. */

/* D_0070B360 is the first jump table of Char_TurnLinkedPush, built from C. */

/* D_0070B390 is the second jump table of Char_TurnLinkedPush, built from C. */

/* D_0070B3C0 retired: jump table built from C. */

/* D_0070B3E0 retired: jump table built from C. */

/* D_0070B400 retired: jump table built from C. */

/* D_0070B590 is the inner jump table of update_resource_bound_render_work_..., built from C. */
/* D_0070B5B0 is the outer jump table of update_resource_bound_render_work_..., built from C. */

/* D_0070B9B0 retired: jump table built from C. */

/* D_0070DBD0 retired: jump table built from C. */

/* D_0070E160 retired: jump table built from C. */

/* D_0070E190 is the jump table of tick_actor_category_twelve_two_stage_twelve_position_rotation_puzzle_candidate, built from C. */
