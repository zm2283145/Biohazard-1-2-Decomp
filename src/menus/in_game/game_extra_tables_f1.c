/* FILE 1 ONLY | menus > in game > game_extra_tables_f1.c */
/* GAME.BIN: remaining non-enemy action dispatch, sound task, and constant tables. */
#include "common.h"
#include "src/menus/in_game/game_extra_tables_f1.h"

u32 D_006D52D0[12] = {
    (u32)initialize_work_owner_flags_from_random_masks_and_mutable_policy_table_candidate, (u32)Job_Clear,
    (u32)tick_work_four_digit_flag_selected_code_confirmation_candidate,
    (u32)tick_work_three_choice_flag_dependent_confirmation_and_spatial_sound_candidate,
    (u32)tick_work_confirmation_wait_for_actor_readiness_then_publish_owner_and_bank_flags_candidate,
    (u32)coordinate_two_scene_curve_children_proxy_visibility_completion_counts_and_cancel_flag_candidate,
    (u32)func_00546210, (u32)func_00544960,
    (u32)tick_work_player_flag_gated_confirmation_then_numeric_action_and_message_candidate,
    (u32)tick_work_confirm_swap_numeric_sequence_signal_flag_and_delayed_message_candidate,
    (u32)tick_work_confirmation_publish_primary_bank_and_session_flags_with_distinct_cleanup_paths_candidate,
    (u32)Job_Clear,
};

u32 D_006D5300[12] = {
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)coordinate_two_scene_curve_children_proxy_visibility_completion_counts_and_cancel_flag_candidate,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)tick_alternate_work_six_room_proxy_return_pose_and_actor_completion_candidate,
};

u32 D_006D5390[20] = {
    0x0000001EU, 0x00190004U, 0x00040000U, 0x00000006U, 0x00160004U, 0x00050001U, 0x00000009U, 0x00220006U,
    0x00020000U, 0x00000000U, (u32)func_00547A70, (u32)func_00547AA0, (u32)func_00547DE0, 0x00000000U,
    (u32)Eff_StepSpinShrinkFade, (u32)Effect_UpdateSpinParticle, (u32)release_room_gated_effect_slot,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D5480[4] = {
    (u32)func_005488D0, (u32)func_00548970, (u32)func_005489B0, (u32)release_room_gated_slot,
};

u32 D_006D5D30[24] = {
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)func_00571760, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)dispatch_actor_pose_request_task, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear,
};

u32 D_006D65A0[24] = {
    (u32)tick_four_decimal_digit_code_menu, (u32)tick_selected_player_request8_message,
    (u32)tick_selected_player_target_pose_then_room_dependent_countdown_candidate,
    (u32)tick_message_audio75_and_flag60_set_clear_with_twenty_count_followup_candidate,
    (u32)tick_message_with_optional_notification,
    (u32)seed_visit_threshold_random_flag_choices_and_player_permutation_candidate,
    (u32)Job_StepRoom18VisitGate, (u32)Job_Clear,
    (u32)tick_channel_one_transition_message_and_flag_cleanup_sequence_candidate,
    (u32)tick_message64_then_flag60, (u32)tick_record_selected_transition_channel,
    (u32)invoke_selected_player_matrix_position,
    (u32)spawn_actor_linked_effects_at_transformed_offset_with_per_actor_timers_candidate,
    (u32)func_00588680, (u32)tick_item135_admission_channel_two_prompt_and_delayed_consumption_candidate,
    (u32)tick_four_alphanumeric_code_menu,
    (u32)tick_two_counter_driven_child_models_and_complete_flag_pair_candidate,
    (u32)tick_random_delay_then_set_flag60_except_zero_delay_skip_candidate,
    (u32)consume_inventory_content34C2,
    (u32)choose_flag_owner_from_random_branch_or_admitted_actor_rooms_candidate,
    (u32)clear_callback_record_category_twenty_tail_adapter_candidate, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_006D6600[24] = {
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8A70[16] = {
    (u32)func_005BDD10, (u32)consume_seven_cutscene_entity_streams_at_exact_frame_candidate,
    (u32)consume_seven_cutscene_model_object_command_streams_candidate,
    (u32)dispatch_cutscene_actor_resource_event_records_once_candidate, (u32)func_005BEC50,
    (u32)consume_two_cutscene_effect_streams_per_group_candidate, (u32)apply_cutscene_scene_bit_grid,
    (u32)func_005BEDD0, (u32)func_005BEF10, (u32)func_005BEE70, (u32)func_005BDD00, (u32)func_005BDD00,
    (u32)func_005BDD00, (u32)func_005BDD00, (u32)func_005BDD00, (u32)func_005BEFD0,
};

u32 D_006DDA80[44] = {
    (u32)clear_actor_transient_command_and_restore_saved_word_candidate,
    (u32)set_actor_action_one_secondary_0_snapshot_and_publish_selector_1_005F4C70,
    (u32)set_actor_action_one_secondary_1d_snapshot_and_publish_selector_3,
    (u32)set_actor_action_one_secondary_1a_snapshot_and_publish_selector_3,
    (u32)set_actor_action_one_secondary_6b_snapshot_and_publish_selector_3,
    (u32)set_actor_command_pending_flag_and_global_notification_byte,
    (u32)set_actor_action_one_secondary_2e_variant_0_and_snapshot,
    (u32)set_actor_action_one_secondary_2e_variant_1_and_snapshot,
    (u32)set_actor_action_one_secondary_2e_variant_2_and_snapshot,
    (u32)set_actor_action_one_secondary_2e_variant_3_and_snapshot,
    (u32)set_actor_action_one_secondary_2e_variant_4_and_snapshot,
    (u32)enter_actor_action_one_db_and_save_transform, (u32)enter_actor_action_one_d7,
    (u32)set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate,
    (u32)set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate,
    (u32)set_actor_action_one_secondary_70_and_tail_snapshot,
    (u32)clear_actor_transient_command_then_set_secondary6f_and_snapshot_candidate,
    (u32)set_actor_action_one_secondary_6c_and_tail_snapshot, (u32)set_actor_secondary8c_or8d,
    (u32)enter_primary_one_secondary_be_and_publish_state_mode_three,
    (u32)enter_primary_one_secondary_c2_and_publish_state_mode_three,
    (u32)enter_primary_one_secondary_c3_and_publish_state_mode_three,
    (u32)enter_actor_action_one_dc_save_and_serialize_candidate,
    (u32)enter_actor_action_one_d9_and_save_transform, (u32)enter_primary_one_secondary12_save,
    (u32)enter_actor_action_one_df_save_and_serialize_candidate,
    (u32)enter_primary_one_secondary_cf_and_publish_state_mode_three,
    (u32)enter_primary_one_secondary_ce_and_publish_state_mode_three,
    (u32)conditionally_set_actor_secondary_e0_from_type2b_and_state6d_candidate,
    (u32)set_actor_action_one_secondary_61_snapshot_and_publish_selector_3,
    (u32)set_actor_action_one_secondary_39_snapshot_and_publish_selector_3,
    (u32)set_actor_action_one_secondary_7f_snapshot_and_publish_selector_3,
    (u32)set_actor_action_one_secondary_80_and_tail_snapshot, (u32)enter_primary_three_secondary13_save,
    (u32)enter_actor_action_one_substate_e1, (u32)enter_actor_action_one_da_save_and_serialize_candidate,
    (u32)set_actor_ba0_transient_command_bit200000, (u32)initialize_actor_zero_health_flags,
    (u32)restore_actor_saved_transform, (u32)set_actor_action_one_secondary_0,
    (u32)set_actor_ba0_command_bit200000_and_pending_byte, (u32)set_actor_action_one_snapshot,
    (u32)set_cdd_metric_sixty_then_enter_primary_one_state_b9, 0x00000000U,
};

u32 D_006DED10[228] = {
    (u32)Char_StepStand, (u32)Char_StepTurn, (u32)Char_StepTurn, (u32)Char_StepWalk, (u32)Char_StepWalk,
    (u32)Char_StepWalk, (u32)Char_StepRun, (u32)Char_StepRun, (u32)Char_StepRun,
    (u32)actor_action_one_states_09_0a_0b, (u32)actor_action_one_states_09_0a_0b,
    (u32)actor_action_one_states_09_0a_0b, (u32)actor_action_one_state0c_secondary_noop,
    (u32)actor_action_one_state0c_secondary_noop, (u32)actor_action_one_state0c_secondary_noop,
    (u32)actor_action_one_state0f_motion205d, (u32)actor_action_one_state10_motion205e,
    (u32)hold_visual1e_secondary_descriptor,
    (u32)tick_state12_target_alignment_and_three_descriptor_root_sequence_candidate,
    (u32)align_states13_47_and_interpolate_motion_offset_endpoint_candidate, (u32)func_005FED60,
    (u32)Char_StepTurnRound, (u32)Char_StepPickUp, (u32)Char_StepDoor, (u32)actor_action_one_state18_align,
    (u32)actor_action_one_state19_secondary_noop,
    (u32)actor_action_one_state1a_align_motion204a_and_external_gate_candidate,
    (u32)actor_action_one_state1b_root_distance, (u32)actor_action_one_state1c_motion204c,
    (u32)actor_action_one_state1d_motion_three, (u32)actor_action_one_state1e_motion_three,
    (u32)actor_action_one_state1f_secondary_noop, (u32)actor_action_one_state20_motion204d,
    (u32)actor_action_one_states21_22_motion, (u32)actor_action_one_states21_22_motion,
    (u32)initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion,
    (u32)actor_action_one_state24_request_wait_and_motion_candidate,
    (u32)actor_action_one_state25_completion, (u32)Char_StepDoorMotion, (u32)Char_StepDoorMotion,
    (u32)Char_StepDoorMotion, (u32)Char_StepDoorMotion, (u32)func_0063F060, (u32)func_0063F5D0,
    (u32)func_0063FED0, (u32)actor_action_one_state2d_snap,
    (u32)actor_action_one_state2e_motion_gate_and_bd0_handshake_candidate, (u32)Char_StepTakeInHand,
    (u32)actor_action_one_state30_clear_actor_active1_candidate, (u32)actor_action_one_state31_motion2017,
    (u32)actor_action_one_state32_noop, (u32)Char_StepDoorAlign,
    (u32)actor_action_one_state34_motion205f_hold,
    (u32)actor_action_one_states35_5e_63_height_cycles_and_exit_candidate,
    (u32)actor_action_one_state36_align, (u32)actor_action_one_state37_disable,
    (u32)actor_action_one_states38_3e_3f_resource_quantity_transition_candidate,
    (u32)actor_action_one_state39_anchor,
    (u32)actor_action_one_state3a_contact_bounded_root_compensation_candidate, (u32)func_005FED60,
    (u32)play_visual_42_then_return, (u32)Char_StepStand,
    (u32)actor_action_one_states38_3e_3f_resource_quantity_transition_candidate,
    (u32)actor_action_one_states38_3e_3f_resource_quantity_transition_candidate,
    (u32)actor_action_one_state40_explicit_resource_pair_transition_candidate, (u32)Char_StepStand,
    (u32)func_0063F820, (u32)actor_action_one_states43_66_offset_motion2021_recovery_candidate,
    (u32)func_0063FC40, (u32)actor_action_one_states45_5c_consume, (u32)actor_action_one_state46_motion2018,
    (u32)align_states13_47_and_interpolate_motion_offset_endpoint_candidate,
    (u32)actor_action_one_states48_49_direct, (u32)actor_action_one_states48_49_direct,
    (u32)actor_action_one_state4a_motion1010_hold, (u32)actor_action_one_states4b_4c_turn,
    (u32)actor_action_one_states4b_4c_turn, (u32)actor_action_one_states4d_4e_4f,
    (u32)actor_action_one_states4d_4e_4f, (u32)actor_action_one_states4d_4e_4f,
    (u32)actor_action_one_states50_51_52, (u32)actor_action_one_states50_51_52,
    (u32)actor_action_one_states50_51_52, (u32)actor_action_one_states53_54_55,
    (u32)actor_action_one_states53_54_55, (u32)actor_action_one_states53_54_55,
    (u32)actor_action_one_state56_align_mode0, (u32)actor_action_one_state57_align_mode3,
    (u32)actor_action_one_state58_vertical, (u32)actor_action_one_state59_motion101a,
    (u32)actor_action_one_state5a_halfturn, (u32)func_0063FC40, (u32)actor_action_one_states45_5c_consume,
    (u32)Char_StepDoorAlign, (u32)actor_action_one_states35_5e_63_height_cycles_and_exit_candidate,
    (u32)actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate,
    (u32)run_state60_flagged_motion_recovery_timer_and_directional_finish_candidate,
    (u32)align_scripted_target_wait_then_move, (u32)actor_action_one_state62_class,
    (u32)actor_action_one_states35_5e_63_height_cycles_and_exit_candidate,
    (u32)align_state64_play_two_descriptors_turn, (u32)func_0063F820,
    (u32)actor_action_one_states43_66_offset_motion2021_recovery_candidate,
    (u32)actor_action_one_state67_align_wait_and_consume_root_distance_candidate, (u32)func_0063FED0,
    (u32)Char_StepDoorMotion, (u32)Char_StepDoorMotion, (u32)align_actor_then_play_descriptor2d3,
    (u32)play_resource_flagged_descriptor2d5, (u32)initialize_resource_flag,
    (u32)play_resource_release_descriptors2d7_26e, (u32)play_descriptor_2d6_with_task,
    (u32)snap_saved_target_and_loop_descriptor2d4, (u32)align_states71_72, (u32)align_states71_72,
    (u32)align_states71_72, (u32)initialize_visual_state2d, (u32)steer_by_state_75_76,
    (u32)steer_by_state_75_76, (u32)steer_states77_78_79, (u32)steer_states77_78_79,
    (u32)steer_states77_78_79, (u32)steer_states7a_7b_7c, (u32)steer_states7a_7b_7c,
    (u32)steer_states7a_7b_7c, (u32)play_descriptor_2dd_then_state_74, (u32)play_descriptor_2e1_then_return,
    (u32)align_then_play_descriptor399, (u32)play_descriptors39c_39e_clear_mask2,
    (u32)initialize_visual31_and_loop, (u32)play_side_motion_and_classify_collision,
    (u32)play_side_motion_and_classify_collision, (u32)Char_StepStand, (u32)Char_StepStand,
    (u32)Char_StepStand, (u32)Char_StepStand,
    (u32)align_and_interpolate_ab9_pair_entry_motion_then_enter_state89_candidate,
    (u32)finish_interaction_then_loop_ab9_pair, (u32)clear_interaction_flags_play_ab9_pair,
    (u32)loop_ab9_pair_descriptor_plus_three, (u32)play_ab9_pair_descriptor_plus_four, (u32)func_005FABC0,
    (u32)align_states8e_8f, (u32)align_states8e_8f, (u32)complete_interaction_and_wait_timed,
    (u32)complete_interaction_and_wait_timed, (u32)play_visual33_exit_descriptors,
    (u32)play_visual33_exit_descriptors, (u32)play_visual33_exit_descriptors,
    (u32)play_visual33_exit_descriptors, (u32)play_visual34_descriptor16d, (u32)play_visual34_descriptor16e,
    (u32)func_005FBF80, (u32)func_005FBF80, (u32)func_005FBF80, (u32)func_005FBF80, (u32)func_005FBF80,
    (u32)func_005FBF80, (u32)func_005FBF80, (u32)func_005FBF80, (u32)func_005FBF80,
    (u32)enter_reciprocal_actor_pair_control_with_alignment_and_dual_motion_candidate,
    (u32)Char_StepReleasePair,
    (u32)service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate,
    (u32)service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate,
    (u32)service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate,
    (u32)service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate,
    (u32)service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate,
    (u32)service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate,
    (u32)service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate,
    (u32)service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate,
    (u32)service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate,
    (u32)service_partner_statesa3_throughac_with_link_phase_and_recovery_candidate,
    (u32)restore_pair_partner_class_then_play_descriptorbc_and_return_candidate, (u32)validate_room_object,
    (u32)validate_room_object_play_descriptor21c, (u32)request_room_object_sound,
    (u32)send_object_action4_play_descriptor21d, (u32)func_005FD920, (u32)Char_StepStand,
    (u32)finish_shared_room_object_descriptor21b, (u32)Char_StepReleasePair,
    (u32)play_visual36_descriptors125_126, (u32)play_visual37_descriptorf6,
    (u32)play_visual3f_motion2034_and_emit_sound, (u32)play_numeric_action2a_descriptor,
    (u32)initialize_action2a_motion, (u32)initialize_action2a_motion_transition,
    (u32)play_action2a_descriptor709268, (u32)play_action2a_descriptor709270, (u32)func_005595F0,
    (u32)play_action30_descriptor709288, (u32)play_hidden_flag_action30,
    (u32)play_action30_descriptor709298, (u32)Char_AlignAction30ToGoal,
    (u32)align_action30_offset_goal_wait_with_timeout_then_play_two_stage_exit_motion,
    (u32)delay_action3d_motion, (u32)hold_action30_descriptor7092c8, (u32)play_ba0_flagged_action30,
    (u32)play_ba0_ba4_flagged_action30, (u32)hold_action30_descriptor7092d8,
    (u32)play_ba0_ba4_flagged_action30_c5,
    (u32)play_action30_then_accelerate_model_track_offset_and_force_zero_health_terminal_state,
    (u32)play_paired_related_actor_motion, (u32)initialize_action3b_then_play,
    (u32)initialize_numeric_action27_contact, (u32)align_actor_to_saved_goal,
    (u32)align_actor_to_saved_goal, (u32)Char_StepSideRoll, (u32)Char_StepSideRoll,
    (u32)play_d2_d3_recovery_motion, (u32)play_d2_d3_recovery_motion, (u32)play_d4_d5_two_stage_motion,
    (u32)play_d4_d5_two_stage_motion, (u32)play_single_descriptor10_transition,
    (u32)actor_phase_sequence_motion02fc, (u32)actor_phase_sequence_motion02fd,
    (u32)actor_motion02fe_phase_sequence, (u32)actor_align_target_then_motion02ff_and_return_base_candidate,
    (u32)actor_motion02f8_zero_blend_phase, (u32)func_0054F1C0, (u32)Char_StepReleasePair,
    (u32)play_descriptor2e3_turn_half_circle, (u32)func_0054F340, (u32)delay_resource_release,
    (u32)advance_actor_alignment_then_resource_flag_motion_action_candidate, 0x00000000U, 0x00000000U,
};

const u32 D_006F4C94 = 0x0023AC70U;

u32 D_00707B48[3] = {
    0x00110001U, 0x00070012U, 0x0000FFFFU,
};

u32 D_00708230[24] = {
    (u32)func_006C77D0, (u32)func_006C7B30, (u32)clear_actor_category_two_record_adapter,
    (u32)tick_actor_category_three_paired_model_slot_visibility_blink_candidate,
    (u32)tick_actor_category_four_4x4_xor_mask_puzzle_candidate,
    (u32)tick_actor_category_five_scene_and_actor_vertical_offset_candidate,
    (u32)start_actor_category_six_selected_player, (u32)emit_actor_category_seven_five_optional,
    (u32)tick_actor_category_eight_four_digit_code_entry_candidate, (u32)signal_category_nine_variant,
    (u32)tick_actor_category_ten_three_condition_model_reveal_sequence_candidate,
    (u32)Job_StepPairVerticalCurve,
    (u32)tick_actor_category_twelve_two_stage_twelve_position_rotation_puzzle_candidate,
    (u32)tick_actor_category_thirteen_binary_model_selection_sequence_candidate,
    (u32)emit_actor_category_fourteen_two_position_actor_and_effect_bundle_candidate, (u32)func_006CBB10,
    (u32)func_006CBF00, (u32)func_006CC240, (u32)func_006CC440, (u32)spawn_job_effects,
    (u32)wait_actor_category_twenty_scene_flag, (u32)Job_Clear, 0x00000000U, 0x00000000U,
};

u32 D_00708290[24] = {
    (u32)func_006C77D0, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)Job_Clear, (u32)Job_Clear, (u32)Job_Clear,
    (u32)tick_alternate_actor_category_twenty_one_return_route_candidate, 0x00000000U, 0x00000000U,
};

const u32 D_0070951C = 0x000000D3U;

u32 D_0070D868[3] = {
    0x64323025U, 0x3230255FU, 0x64255F64U,
};

u32 D_0070D878[3] = {
    0x73257325U, 0x7864612EU, 0x00000000U,
};

u32 D_0070D888[3] = {
    0x6F6D6564U, 0x0000005CU, 0x00000000U,
};
