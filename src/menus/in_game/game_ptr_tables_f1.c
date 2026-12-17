/* FILE 1 ONLY | menus > in game > game_ptr_tables_f1.c */
/* GAME.BIN: initialized non-enemy dispatch, script opcode, and data pointer tables. */
#include "common.h"
#include "src/menus/in_game/game_ptr_tables_f1.h"

u32 D_006D4EC0[4] = {
    (u32)func_005426D0, (u32)func_005426E0, (u32)release_room_gated_effect_resources_slot, 0x00000000U,
};

u32 D_006D4F00[4] = {
    (u32)D_006D4ED0, (u32)D_006D4EE0, (u32)D_006D4EF0, 0x00000000U,
};

u32 D_006D4F10[4] = {
    (u32)func_00542D20, (u32)integrate_local_effect_motion, (u32)tick_effect_fade_after_delay, 0x00000000U,
};

u32 D_006D5020[52] = {
    0x00000000U, 0x00000000U, 0xC0000000U, 0x00000002U, 0x00000000U, 0x00000004U, 0x00000000U, 0x0000000CU,
    0xC2780000U, 0x0000000FU, 0xC3070000U, 0x00000011U, 0xC3820000U, 0x00000013U, 0xC33B0000U, 0x00000017U,
    0xC35D0000U, 0x0000001BU, 0xC3740000U, 0x0000001DU, 0xC3816666U, 0x0000001EU, 0xC3730000U, 0x0000001FU,
    0xC3816666U, 0x00000022U, 0xC3816666U, 0x00000028U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000001U, (u32)D_006D4F60, 0x00000001U, (u32)D_006D4FA0, 0x00000001U, 0x00000000U,
    0x00000001U, (u32)D_006D5020, 0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U,
    0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U,
};

u32 D_006D50F0[84] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000006U, 0xBC8EF998U, 0x00000007U, 0x00000000U, 0x00000008U,
    0x00000000U, 0x0000000AU, 0xBD8EFA1EU, 0x0000000BU, 0xBD567770U, 0x0000000CU, 0x00000000U, 0x0000000EU,
    0x00000000U, 0x00000026U, 0xBDB2B884U, 0x00000027U, 0xBF6CCE70U, 0x0000002CU, 0xBFE1A2E0U, 0x0000002EU,
    0xBFF1463DU, 0x00000030U, 0xBFCFC393U, 0x00000034U, 0xBFB07CD9U, 0x00000036U, 0xBFA9C91DU, 0x00000038U,
    0xBFAC050CU, 0x0000003AU, 0xBFB4F4AEU, 0x0000003CU, 0xBFCD87ADU, 0x0000003EU, 0xBFD8B335U, 0x00000040U,
    0xBFD8B335U, 0x00000042U, 0xBFC90FD8U, 0x00000046U, 0xBFBDE450U, 0x00000048U, 0xBFBBA869U, 0x0000004AU,
    0xBFC02036U, 0x0000004CU, 0xBFC90FD8U, 0x0000004FU, 0xBFCD87ADU, 0x00000052U, 0xBFCD87ADU, 0x00000056U,
    0xBFC90FD8U, 0x0000005DU, 0xBFC90FD8U, 0x00000078U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U, (u32)D_006D50F0, 0x00000001U, 0x00000000U,
    0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U,
    0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U,
};

u32 D_006D5680[4] = {
    (u32)init_model_bound_effect, (u32)func_005549B0,
    (u32)advance_joint_effect_samples_and_enter_release_phase_on_nonzero_completion,
    (u32)release_room_gated_effect_resources,
};

u32 D_006D5C30[4] = {
    (u32)ItemObj_Update, (u32)tick_owned_weapon_instance_six_parts_six_wmd_channels_and_matrices_candidate,
    (u32)activate_delayed_resource_instance_only_at_exact_zero_counter_candidate, (u32)ItemObj_Update,
};

u32 D_006D5CD0[24] = {
    (u32)consume_position_trigger_task_after_fifty_entity_scan_candidate, (u32)func_00570960,
    (u32)func_00570960, (u32)update_pose_watch_task, (u32)update_halfword_watch_task,
    (u32)emit_position_bursts_when_room_counter_crosses_eighty_and_zero_candidate, (u32)func_00571760,
    (u32)refresh_session_flag, (u32)create_transform_at_fixed_position,
    (u32)emit_up_to_five_table_selected_yaw_pair_effects_candidate,
    (u32)activate_first_linked_entity_kind6a_then_recycle_task_candidate,
    (u32)emit_alternate_position_bursts_on_room_counter_thresholds_candidate,
    (u32)dispatch_actor_pose_request_task, (u32)update_four_child_handshake_task,
    (u32)update_code_entry_task,
    (u32)randomize_eight_scenario_flags_and_one_of_four_session_flags_candidate,
    (u32)track_room_counter_in_two_callback604b30_children_candidate,
    (u32)advance_sixteen_bit_grid_toggle_interaction_task_candidate,
    (u32)periodically_signal_callback605100_child,
    (u32)consume_session_flag_with_one_in_sixteen_audio_response_candidate, (u32)func_00573F40,
    (u32)advance_three_digit_rotary_input_interaction_task_candidate,
    (u32)sequence_audio35_36_after_flag2000_with_twenty_tick_gap_candidate, (u32)route_two_event_ids,
};

u32 D_006D5DB0[8] = {
    (u32)func_005717F0, (u32)func_00571820, (u32)func_00571900, (u32)func_005719B0,
    (u32)wait_request_completion, (u32)resume_or_recycle_actor_request, 0x00000000U, 0x00000000U,
};

u32 D_006D5E70[4] = {
    (u32)initialize_actor_pose_request_task_and_action5_candidate, (u32)Job_InitFourTargetPoses,
    (u32)finish_pose_request_clear_two_session_flags_and_recycle_candidate,
    (u32)resume_pose_request_or_clear_two_session_flags_candidate,
};

u32 D_006D5FF0[8] = {
    (u32)initialize_sliding_wait_phase,
    (u32)begin_negative_x_acceleration_after_signed_timer_expiry_candidate,
    (u32)enable_sliding_contact_flag, (u32)slide_door_to_stop, (u32)begin_positive_x_return_after_pause,
    (u32)advance_positive_x_return_and_snap, 0x00000000U, 0x00000000U,
};

u32 D_006D6010[44] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x0001FF00U, 0x00010000U, 0x0FFF0000U, 0x00010001U, 0x00000100U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x270FFF00U, 0x00010009U, 0x00FF0000U, 0x00020105U, 0x00000200U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x0001010AU, 0x00010000U, 0x00FF0000U, 0x00030105U, 0x00000100U, 0x04000000U, 0x00000000U, 0x00000000U,
    0x03200100U, 0x00010000U, 0x00010000U, 0x00040103U, 0x000A0200U, 0x40000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0xFFFF0064U,
};

u32 D_006D61E0[4] = {
    (u32)D_006D6160, (u32)D_0070E440, (u32)D_006D61A0, (u32)D_0070E480,
};

u32 D_006D66F0[44] = {
    0x00000000U, (u32)dispatch_scenario_task_by_session_owner, (u32)dispatch_scenario_task_by_session_owner,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, (u32)dispatch_work_class_callback_through, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, (u32)dispatch_guest_callback_category, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, (u32)func_006C7740, 0x00000000U, 0x00000000U,
};

u32 D_006D67A0[4] = {
    (u32)tick_optional_notification_prompt_flag64, (u32)tick_request_five_prompt_flag64,
    (u32)tick_prompt_with_flag64_completion,
    (u32)tick_channel_gated_actor_pose_action_with_retained_cleanup_phase_candidate,
};

u32 D_006D67B0[4] = {
    (u32)tick_channel_gated_actor_pose_request_three_with_saved_cleanup_phase_candidate,
    (u32)Job_StepPromptWait, (u32)admit_flag68_timer_callback,
    (u32)tick_item_ui_mode_three_confirmation_and_bounded_flag_publication_candidate,
};

u32 D_006D67C0[4] = {
    (u32)update_item_text_task, (u32)tick_notification_and_wait_for_external_gate_clear_candidate,
    0x00000000U, 0x00000000U,
};

u32 D_006D67D0[12] = {
    (u32)clear_flag60_for_record_owner, (u32)clear_flag60_for_record_owner,
    (u32)set_flag60_for_record_owner, (u32)clear_callback_record_registered_tail_adapter_candidate,
    (u32)clear_callback_record_registered_tail_adapter_candidate, (u32)set_flag60_for_record_owner,
    (u32)clear_callback_record_registered_tail_adapter_candidate,
    (u32)clear_callback_record_registered_tail_adapter_candidate,
    (u32)clear_callback_record_registered_tail_adapter_candidate,
    (u32)clear_callback_record_registered_tail_adapter_candidate, 0x00000000U, 0x00000000U,
};

u32 D_006D68C0[4] = {
    (u32)D_006D6850, (u32)D_006D6850, (u32)D_006D6850, (u32)D_006D6850,
};

u32 D_006D6980[4] = {
    (u32)D_006D6910, (u32)D_006D6910, (u32)D_006D6910, (u32)D_006D6910,
};

u32 D_006D6A40[4] = {
    (u32)D_006D69D0, (u32)D_006D69D0, (u32)D_006D69D0, (u32)D_006D69D0,
};

u32 D_006D6B00[4] = {
    (u32)D_006D6A90, (u32)D_006D6A90, (u32)D_006D6A90, (u32)D_006D6A90,
};

u32 D_006D6BC0[4] = {
    (u32)D_006D6B50, (u32)D_006D6B50, (u32)D_006D6B50, (u32)D_006D6B50,
};

u32 D_006D6C80[4] = {
    (u32)D_006D6C10, (u32)D_006D6C10, (u32)D_006D6C10, (u32)D_006D6C10,
};

u32 D_006D6D00[16] = {
    (u32)collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate,
    (u32)collision_proxy_publish_kind_one_interaction_and_optional_room_transition_candidate,
    (u32)collision_proxy_classify_kind_two_room_mask_contact_and_publish_target_candidate,
    (u32)collision_proxy_set_policy_selected_flag,
    (u32)collision_proxy_consume_query_or_destroy_inventory_content_and_publish_flag_candidate,
    (u32)collision_proxy_request_conditional,
    (u32)collision_proxy_classify_scene_anchor_actor_phase_with_facing_gate_candidate,
    (u32)collision_proxy_dispatch_class_zero_pending_interaction_or_task_mode_candidate,
    (u32)collision_proxy_set_auxiliary_work_bit_for_class_zero_selector_zero_candidate,
    (u32)play_proxy_center_sound, (u32)collision_proxy_type_ten_empty_original,
    (u32)collision_proxy_set_or_clear_auxiliary_bit_and_optionally_deactivate_candidate,
    (u32)deactivate_linked_collision_proxy_return_adapter, (u32)Zone_StepShutterHit, 0x00000000U,
    0x00000000U,
};

u32 D_006D6D40[8] = {
    (u32)publish_actor_resource_contact_candidate_and_height_band_candidate,
    (u32)collision_proxy_publish_room_grid_contact_after_facing_admission_candidate,
    (u32)collision_proxy_publish_grid_object,
    (u32)collision_proxy_publish_grid_object_interaction_mode_two_and_yaw_candidate,
    (u32)DoorZone_TouchPrompt,
    (u32)collision_proxy_mark_kind_zero_scene_slot_and_actor_transition_flag_candidate,
    (u32)collision_proxy_request_class_zero_actor, 0x00000000U,
};

u32 D_006D71F0[16] = {
    0x00000000U, 0x0023A8B0U, 0x0023A8B8U, 0x00000000U, 0x00000000U, (u32)D_006D71D0, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, (u32)D_006D71E0, 0x00000000U, 0x0023A8C0U,
    0x00000000U, 0x00000000U,
};

u32 D_006D7270[48] = {
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
};

u32 D_006D81E0[16] = {
    0x00000033U, (u32)update_effect_with_random_yaw, 0x00000034U, (u32)update_effect_with_random_yaw,
    0x00000036U, (u32)update_effect_with_random_yaw, 0x00000037U, (u32)update_effect_with_random_yaw,
    0x00000038U, (u32)update_effect_with_random_yaw, 0x00000039U, (u32)update_effect_with_random_yaw,
    0x0000002EU, (u32)update_effect_with_random_yaw, 0x00000000U, 0x00000000U,
};

u32 D_006D8630[8] = {
    (u32)D_006D85F0, (u32)D_006D85E0, (u32)D_006D8610, (u32)D_006D8600, (u32)D_006D8620, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006D86C0[4] = {
    (u32)D_006D8650, (u32)D_006D8650, (u32)D_006D8650, (u32)D_006D8650,
};

u32 D_006D87F0[12] = {
    (u32)D_006D86D0, (u32)D_006D86F0, (u32)D_006D8710, (u32)D_006D8730, (u32)D_006D8750, (u32)D_006D8770,
    (u32)D_006D8790, (u32)D_006D87B0, (u32)D_006D87D0, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D88D0[4] = {
    (u32)D_006D8860, (u32)D_006D8860, (u32)D_006D8860, (u32)D_006D8860,
};

u32 D_006D8A00[12] = {
    (u32)D_006D88E0, (u32)D_006D8900, (u32)D_006D8920, (u32)D_006D8940, (u32)D_006D8960, (u32)D_006D8980,
    (u32)D_006D89A0, (u32)D_006D89C0, (u32)D_006D89E0, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8B30[8] = {
    (u32)func_005C2370,
    (u32)start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate,
    (u32)handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate,
    (u32)sequence_selected_resource_pre_action_then_actor_substate_three_e_candidate,
    (u32)handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate,
    (u32)func_005C35C0,
    (u32)sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate,
    (u32)guard_mode_seven,
};

u32 D_006D8D30[16] = {
    (u32)D_006D8CF0, 0x0023A970U, 0x0023A978U, 0x0023A980U, (u32)D_006D8D00, 0x0023A988U, 0x0023A990U,
    0x0023A998U, 0x0023A9A0U, (u32)D_006D8D18, 0x0023A9A8U, 0x0023A9B0U, 0x0023A9B8U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006D8DA0[24] = {
    0x0023A9D8U, 0x0023A9E0U, 0x0023A9E8U, 0x0023A9F0U, 0x0023A9F8U, 0x0023AA00U, 0x0023AA08U, 0x0023AA10U,
    0x0023AA18U, 0x0023AA20U, 0x0023AA28U, (u32)D_006D8D80, 0x0023AA30U, (u32)D_006D8D90, 0x0023AA38U,
    0x0023AA40U, 0x00000000U, 0x00000000U, 0x00023736U, 0x3A000138U, 0x00FF0003U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_006D8E60[20] = {
    (u32)D_006D8DE8, 0x0023AA48U, 0x0023AA50U, 0x0023AA58U, 0x0023AA60U, 0x0023AA68U, (u32)D_006D8E00,
    (u32)D_006D8E18, 0x0023AA70U, (u32)D_006D8E28, 0x0023AA78U, (u32)D_006D8E38, 0x0023AA80U, 0x0023AA88U,
    0x0023AA90U, (u32)D_006D8E48, 0x0023AA98U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8EB0[44] = {
    (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30,
    (u32)D_006D8D70, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30,
    (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30,
    (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30,
    (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30,
    (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8DA0,
    (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8E60,
    0x00000000U, 0x00000000U,
};

u32 D_006D9CE0[192] = {
    0x00000065U, 0x0059008FU, 0x005A00A2U, 0x00000065U, 0x00BB0057U, 0x001000DAU, 0x00000065U, 0x00D30057U,
    0x001000DAU, 0x00000065U, 0x00EB008FU, 0x002100A2U, 0x00000065U, (u32)D_00710147, 0x001000F2U,
    0x00000065U, 0x00890147U, 0x001000F2U, 0x00000065U, 0x00A10147U, 0x001000F2U, 0x00000065U, 0x00B90147U,
    0x001000F2U, 0x00000065U, 0x00D10147U, 0x001000F2U, 0x00000065U, 0x0135003FU, 0x004701FAU, 0x00000022U,
    0x00560088U, 0x001400B0U, 0x00000026U, 0x00690088U, 0x001300B0U, 0x00000026U, 0x007C0088U, 0x001300B0U,
    0x00000026U, 0x008F0088U, 0x001300B0U, 0x0000002AU, 0x00A20088U, 0x001300B0U, 0x0000001BU, 0x00B70050U,
    0x00180010U, 0x0000001CU, 0x00B70128U, 0x00180010U, 0x0000001DU, 0x00B70060U, 0x001800C8U, 0x0000001BU,
    0x00CF0050U, 0x00180010U, 0x0000001CU, 0x00CF0128U, 0x00180010U, 0x0000001DU, 0x00CF0060U, 0x001800C8U,
    0x00000022U, 0x00E90088U, 0x001400B0U, 0x0000002AU, 0x00FC0088U, 0x001300B0U, 0x0000001BU, 0x006D0140U,
    0x00180010U, 0x0000001CU, 0x006D0230U, 0x00180010U, 0x0000001DU, (u32)func_006D0150, 0x001800E0U,
    0x0000001BU, 0x00850140U, 0x00180010U, 0x0000001CU, 0x00850230U, 0x00180010U, 0x0000001DU, 0x00850150U,
    0x001800E0U, 0x0000001BU, 0x009D0140U, 0x00180010U, 0x0000001CU, 0x009D0230U, 0x00180010U, 0x0000001DU,
    0x009D0150U, 0x001800E0U, 0x0000001BU, 0x00B50140U, 0x00180010U, 0x0000001CU, 0x00B50230U, 0x00180010U,
    0x0000001DU, 0x00B50150U, 0x001800E0U, 0x0000001BU, 0x00CD0140U, 0x00180010U, 0x0000001CU, 0x00CD0230U,
    0x00180010U, 0x0000001DU, 0x00CD0150U, 0x001800E0U, 0x00000023U, 0x01330038U, 0x00140010U, 0x00000025U,
    0x01330048U, 0x001400E8U, 0x00000027U, 0x01460038U, 0x00130010U, 0x00000029U, 0x01460048U, 0x001300E8U,
    0x00000027U, 0x01590038U, 0x00130010U, 0x00000029U, 0x01590048U, 0x001300E8U, 0x0000002BU, 0x016C0038U,
    0x00130010U, 0x0000002DU, 0x016C0048U, 0x001300E8U, 0x0000002EU, 0x01330130U, 0x00140018U, 0x0000002FU,
    0x01460130U, 0x00130018U, 0x0000002FU, 0x01590130U, 0x00130018U, 0x00000030U, 0x016C0130U, 0x00130018U,
    0x00000025U, 0x01330148U, 0x001400E8U, 0x00000024U, 0x01330230U, 0x00140010U, 0x00000029U, 0x01460148U,
    0x001300E8U, 0x00000028U, 0x01460230U, 0x00130010U, 0x00000029U, 0x01590148U, 0x001300E8U, 0x00000028U,
    0x01590230U, 0x00130010U, 0x0000002DU, 0x016C0148U, 0x001300E8U, 0x0000002CU, 0x016C0230U, 0x00130010U,
    0x00000007U, 0x01900030U, 0x001000BFU, 0x00000008U, 0x01900100U, 0x00100046U, 0x00000005U, 0x001B0194U,
    0x00180060U, 0x0000000CU, 0x001A0204U, 0x00180011U, 0x0000000FU, 0x001A0204U, 0x00180023U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006DA020[16] = {
    (u32)D_0070A8D0, (u32)D_0070A8D8, (u32)D_0070A8E0, (u32)D_0070A8E8, (u32)D_0070A8F0, (u32)D_0070A900,
    (u32)D_0070A910, (u32)D_0070A920, (u32)D_0070A940, (u32)D_0070A960, (u32)D_0070A980, (u32)D_0070A9A0,
    (u32)D_0070A9C0, (u32)D_0070A9E0, 0x00000000U, 0x00000000U,
};

u32 D_006DA350[8] = {
    (u32)D_0070ACC0, (u32)D_0070ACE0, (u32)D_0070AD00, (u32)D_0070AD20, (u32)D_0070AD40, (u32)D_0070AD60,
    (u32)D_0070AD80, (u32)D_0070ADA0,
};

u32 D_006DA370[12] = {
    (u32)D_0070ADC0, (u32)D_0070ACE0, (u32)D_0070ADE0, (u32)D_0070AE00, (u32)D_0070AE20, (u32)D_0070AE40,
    (u32)D_0070AE60, (u32)D_0070AE80, 0x00000000U, 0x42700000U, 0x00000000U, 0x42480000U,
};

u32 D_006DA5C0[4] = {
    (u32)D_006DA3C0, (u32)D_006DA430, (u32)D_006DA4B0, (u32)D_006DA530,
};

u32 D_006DA6E0[44] = {
    (u32)D_006DA5D0, (u32)D_006DA610, (u32)D_006DA690, 0x00000000U, 0x00000000U, 0x00000000U, 0x3DB2B884U,
    0x00000005U, 0xBD567770U, 0x00000008U, 0x3D567770U, 0x0000000BU, 0x00000000U, 0x0000000FU, 0x00000000U,
    0xFFFFFFFFU, 0x00000000U, 0x00000000U, 0x3D567770U, 0x00000004U, 0xBD7A365DU, 0x00000006U, 0x3C8EF998U,
    0x00000009U, 0xBC0EFBB1U, 0x0000000BU, 0x00000000U, 0x0000000FU, 0x00000000U, 0xFFFFFFFFU, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0xBCD67770U, 0x00000001U, 0xBC0EFBB1U, 0x00000002U, 0xBC8EF998U,
    0x00000003U, 0x00000000U, 0x00000006U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006DC470[4] = {
    0x00000020U, 0x01320132U, 0x00000020U, 0x01330133U,
};

u32 D_006DDB30[264] = {
    (u32)Char_CheckStandActions, (u32)actor_action_one_primary_states_01_02_priorities,
    (u32)actor_action_one_primary_states_01_02_priorities, (u32)actor_action_one_primary_state03_priorities,
    (u32)actor_action_one_primary_states_04_05_priorities,
    (u32)actor_action_one_primary_states_04_05_priorities, (u32)actor_action_one_primary_state06_priorities,
    (u32)actor_action_one_primary_states_07_08_priorities,
    (u32)actor_action_one_primary_states_07_08_priorities, (u32)actor_action_one_primary_state09,
    (u32)actor_action_one_primary_states_0a_0b, (u32)actor_action_one_primary_states_0a_0b,
    (u32)actor_action_one_primary_state0c, (u32)actor_action_one_primary_states_0d_0e,
    (u32)actor_action_one_primary_states_0d_0e, (u32)actor_action_one_primary_states_0f_10_34_priorities,
    (u32)actor_action_one_primary_states_0f_10_34_priorities, (u32)route_actor_by_stick, (u32)func_0068F680,
    (u32)actor_action_one_ce2_f80_transition, (u32)actor_action_one_ce2_f80_transition,
    (u32)actor_action_one_primary_state15_motion200b_priorities,
    (u32)actor_action_one_primary_state16_control_transition_adapter,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_state19, (u32)actor_action_one_primary_state1a_phase_gated_transition,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_category_zero_transition_predicate,
    (u32)actor_action_one_primary_state1d_to_1e_input_transition, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_category_zero_transition_predicate,
    (u32)actor_category_zero_transition_predicate, (u32)actor_category_zero_transition_predicate,
    (u32)actor_action_one_primary_zero_stub,
    (u32)process_sequenced_item_action_confirmation_and_retry_timeout_candidate,
    (u32)actor_category_zero_transition_predicate, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)preempt_state_2c, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_category_zero_transition_predicate,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_category_zero_transition_predicate,
    (u32)actor_action_one_primary_state32, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_states_0f_10_34_priorities, (u32)actor_action_one_primary_zero_stub,
    (u32)consume_sequenced_action_latch_or_expire_to_primary_idle_candidate,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_category_zero_transition_predicate,
    (u32)actor_action_one_primary_state39_control_transition_adapter,
    (u32)synthesize_f78_bit20_for_action_b2_and_probe_contact_transition_candidate,
    (u32)actor_action_one_primary_zero_stub,
    (u32)actor_category_zero_transition_predicate_candidate_005F7E80,
    (u32)actor_action_one_primary_zero_stub, (u32)publish_action_cancel_marker,
    (u32)publish_action_cancel_marker, (u32)publish_action_cancel_marker,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)Char_CheckStandActions,
    (u32)actor_action_one_ce2_f80_transition, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub,
    (u32)prioritize_actor_controls_with_local_exclusion_and_dual_edge_requests_candidate,
    (u32)prioritize_actor_controls, (u32)prioritize_actor_controls,
    (u32)prioritize_actor_controls_then_idle, (u32)prioritize_actor_controls_then_hold,
    (u32)prioritize_actor_controls_then_hold, (u32)prioritize_actor_controls_then_enter,
    (u32)prioritize_actor_controls_then_escalate, (u32)prioritize_actor_controls_then_escalate,
    (u32)prioritize_short_control_chain, (u32)prioritize_short_control_chain_then_hold,
    (u32)prioritize_short_control_chain_then_hold, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub,
    (u32)run_release_control_policy_after_secondary_clip101c_threshold_candidate,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub,
    (u32)actor_category_zero_transition_predicate_candidate_005F7CE0, (u32)func_005F7D60,
    (u32)actor_action_one_ce2_f80_transition, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)func_005F5520, (u32)func_005F5530,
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
    (u32)apply_actor_cdd_countdown_policy_and_select_edge_secondary82_or83_candidate,
    (u32)select_actor_secondary81_from_f7c_bit8_candidate,
    (u32)select_actor_secondary81_from_f7c_bit4_candidate, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)func_005F5FE0,
    (u32)select_actor_secondary8a_when_f80_bit1_clear_candidate, (u32)func_005F6040,
    (u32)select_actor_secondary8a_from_second_f80_bit1_clear_adapter_candidate, (u32)func_005F60A0,
    (u32)func_005F60B0, (u32)func_005F60C0, (u32)func_005F60C0, (u32)route_control_request,
    (u32)route_control_request, (u32)func_005F61B0, (u32)func_005F61B0, (u32)func_005F61B0,
    (u32)func_005F61B0, (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_related_actor_release, (u32)route_related_actor_release, (u32)route_related_actor_release,
    (u32)route_related_actor_release, (u32)route_related_actor_release, (u32)route_related_actor_release,
    (u32)route_related_actor_release, (u32)route_related_actor_release, (u32)route_related_actor_release,
    (u32)route_related_actor_release, (u32)route_related_actor_release,
    (u32)route_room_object_request_count_and_direction_states_candidate,
    (u32)route_shared_room_object_flag_owner_and_phase3_direction_candidate, (u32)func_005F7770,
    (u32)func_005F7780, (u32)arbitrate_shared_object, (u32)actor_action_one_primary_zero_stub,
    (u32)func_005F78F0, (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)roll_gauge_boost_or_reset, (u32)actor_category_zero_transition_predicate_candidate_005F7CA0,
    (u32)actor_category_zero_transition_predicate_candidate_005F7D20, (u32)func_00558920,
    (u32)interrupt_metric_state_to_bc, (u32)enter_primary_one_state_bc, (u32)func_00558A40,
    (u32)func_00558A50,
    (u32)choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window,
    (u32)func_00558BE0, (u32)func_00558BF0, (u32)func_00558C00, (u32)func_00558C10,
    (u32)coordinate_phase_two_against_eight_roster_actor_states_c4_c5_c8_c9, (u32)func_00558D00,
    (u32)interrupt_to_c4_on_roster_c3_phase_two_else_consume_twenty_metric_units, (u32)func_00558E50,
    (u32)func_00558E60, (u32)interrupt_on_early_roster_c3_else_consume_metric_with_old_zero_timeout,
    (u32)func_00559000, (u32)func_00559010, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub,
    (u32)consume_control_requests_then_choose_d0_d1_or_primary_three_state14,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)enter_primary_one_state_cd_when_f7c_bit8_is_set,
    (u32)enter_primary_one_state_cd_when_f7c_bit4_is_set, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)tick_actor_cdd_metric_and_enter_d8, (u32)tick_actor_cdd_metric_and_enter_d9, (u32)func_0054E960,
    (u32)func_0054E970, (u32)actor_action_one_primary_zero_stub, (u32)actor_action_one_primary_zero_stub,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate, (u32)func_005F5D10,
    (u32)func_0054E980, (u32)func_005F55F0, (u32)return_zero_o2_terminal_adapter, 0x00000000U, 0x00000000U,
    0x00140001U, 0xFF1CFF11U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0xC1200000U, 0x41200000U, 0x41F00000U, 0x00000005U, 0x00000000U, 0xC1200000U, 0x00000000U,
    0x41F00000U, 0x00000013U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x428C0000U,
};

u32 D_006DE870[14] = {
    0x00500000U, 0xFFFFFF02U, 0x00000000U, 0x41200000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006DEC90[16] = {
    (u32)actor_dispatch_noop, (u32)Char_RunStep, (u32)actor_action_two_primary_dispatch,
    (u32)actor_action_three_primary_dispatch, (u32)actor_dispatch_noop,
    (u32)actor_action_five_primary_dispatch, (u32)actor_dispatch_noop, (u32)actor_dispatch_noop,
    (u32)actor_dispatch_noop, (u32)actor_dispatch_noop, (u32)actor_dispatch_noop, (u32)actor_dispatch_noop,
    (u32)actor_dispatch_noop, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006DF100[28] = {
    0x006465A0U, (u32)Char_StepAim, (u32)Char_StepFire, (u32)Char_StepStyleShot, (u32)Char_StepUseItem,
    (u32)Char_StepAimTurnNeg, (u32)Char_StepAimTurnPos, (u32)Char_StepShotEnd, (u32)Char_StepAimMotion,
    (u32)Char_StepAimBlend, (u32)Char_StepAimAtTarget, (u32)Char_StepShotFollowUp, (u32)Char_StepBurstFire,
    (u32)Char_StepMultiShot, (u32)Char_StepStyleShot,
    (u32)actor_action_two_states0f_10_event_followup_descriptor_candidate,
    (u32)actor_action_two_states0f_10_event_followup_descriptor_candidate, (u32)actor_action_two_state11,
    (u32)Char_StepStand, (u32)Char_StepStand, (u32)actor_action_two_state14_event_followup,
    (u32)actor_action_two_state15_descriptor_hold, (u32)Char_StepTilt,
    (u32)actor_action_two_state17_frame40, (u32)actor_action_two_state18_frame16,
    (u32)actor_action_two_state19_short, (u32)Char_StepTiltTurn, (u32)actor_action_two_state1b,
};

u32 D_006DF6E0[4] = {
    (u32)D_006DF6B0, (u32)D_006DF6C0, (u32)D_006DF6D0, 0x00000000U,
};

u32 D_006DFD20[10] = {
    0x00000000U, 0x00000000U, 0x41F00000U, 0x41F00000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U,
};

u32 D_006DFD50[4] = {
    (u32)D_006DFD20, 0x00000000U, 0x00000000U, 0x00000000U,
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

u32 D_006E3810[16] = {
    0x00010004U, 0x00050006U, 0x00070000U, 0x0001000FU, 0x00000007U, 0x00040005U, 0x00060001U, 0x000F0001U,
    0x000F0006U, 0x00070004U, 0x00050001U, 0x00000001U, 0x00010005U, 0x00060007U, 0x0004000FU, 0x00010000U,
};

u32 D_006E3850[4] = {
    (u32)D_006E3750, (u32)D_006E3790, (u32)D_006E37D0, (u32)D_006E3810,
};

u32 D_006E3870[432] = {
    (u32)Scr_Nop, (u32)Scr_LoopStart, (u32)Scr_LoopBack, (u32)Scr_Skip, (u32)Scr_Sleep, (u32)Scr_StartTimer,
    (u32)Scr_StopTimer, (u32)Scr_NextRoutine, (u32)Scr_IfEventFlag, (u32)Scr_Nop, (u32)Scr_LoopBackAndYield,
    (u32)Scr_FlagOp, (u32)Scr_SetFlag, (u32)Scr_NextRoutineAndYield, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_CameraOn, (u32)Scr_CameraOff, (u32)Scr_AllCamerasOn, (u32)script_op_sequence_parameter_adapter,
    (u32)script_op_condition_sequence_state_four, (u32)Scr_ReleaseCamera,
    (u32)script_op_sequence_percent_parameter, (u32)Scr_IfCamera, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_SelectLightSet,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_LightOn, (u32)Scr_LightOff, (u32)Scr_AllLightsOn, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_RestoreItem, (u32)Scr_TakeItem, (u32)Scr_ShowItem,
    (u32)Scr_MakeItemArea, (u32)Scr_IfItemTaken, (u32)script_op_entity_parameter_adapter,
    (u32)Scr_IfItemCount, (u32)script_op_entity_signed_byte_parameter, (u32)Scr_GiveCharExtraItem,
    (u32)Scr_GiveKindExtraItem, (u32)Scr_GiveEnemyExtraItem,
    (u32)script_op_select_actor_resource_by_id_candidate,
    (u32)script_op_select_actor_type_resource_candidate, (u32)script_op_select_object_resource_candidate,
    (u32)script_op_set_matching_resource_triplet, (u32)script_op_set_matching_resource_two,
    (u32)Scr_FlagWordSet, (u32)Scr_FlagWordClear, (u32)Scr_FlagWordSetTold, (u32)Scr_FlagWordClearTold,
    (u32)script_op_flag_value_adapter, (u32)Scr_SetOption, (u32)script_op_three_argument_message_adapter,
    (u32)script_op_condition_predicate_nonzero, (u32)script_op_condition_predicate_equals_one,
    (u32)script_op_condition_byte_flag_bank, (u32)func_0065C570,
    (u32)script_op_set_type_one_packed_parameter, (u32)script_op_flag_value_adapter_5709e0,
    (u32)script_op_condition_halfword_mask, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)script_op_set_type_zero_two_word6c, (u32)script_op_set_type_one_halfword86, (u32)func_0065C830,
    (u32)func_0065C8F0, (u32)func_0065C9A0, (u32)Scr_SetExamine, (u32)Scr_ResetExamine,
    (u32)script_op_restart_type_five_byte_parameter_candidate, (u32)script_op_enable_type_three_four_odd,
    (u32)script_op_disable_type_three_four_odd, (u32)script_op_store_indexed_byte_4b9d20,
    (u32)func_0065CD90, (u32)func_0065CDF0, (u32)func_0065CE50, (u32)func_0065CED0, (u32)Scr_SetDoorLock,
    (u32)script_op_selected_actor_transition_candidate, (u32)script_op_actor_control_adapter_6671d0,
    (u32)Scr_Message, (u32)script_op_select_paired_control_action, (u32)script_op_set_all_actor_byte54d,
    (u32)script_op_store_global_byte_4b9d17, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)script_op_queue_actor_type_control, (u32)script_op_queue_actor_control, (u32)Scr_ClearSceneSlots,
    (u32)script_op_raise_global_request_4bae30, (u32)script_op_queue_actor_control_with_mode, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_PlayMusic, (u32)script_op_call_1ae190_zero, (u32)func_0065D640,
    (u32)script_op_sound_with_optional_position, (u32)script_op_create_callback_task_5d93f0, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)script_op_set_record32_flag1, (u32)script_op_clear_record32_flag1,
    (u32)script_op_object_create_default_adapter, (u32)script_op_object_release_and_notify,
    (u32)script_op_object_action_adapter_6844c0, (u32)script_op_store_indexed_byte_4b9da0,
    (u32)Scr_RemapAbsentChars, (u32)script_op_insert_object_halfword_pair,
    (u32)script_op_remove_object_pairs_all_rows, (u32)script_op_remove_object_pairs_row, (u32)Scr_PlaceNpc,
    (u32)script_op_object_position_adapter, (u32)script_op_object_flags_40000000,
    (u32)script_op_object_flags_40000008, (u32)script_op_object_flags_select_high_bit, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)script_op_create_callback_task_5d8850,
    (u32)script_op_store_global_word_49f784, (u32)script_op_create_actor_callback_task,
    (u32)script_op_create_resource_callback_task_6b7000, (u32)script_op_create_linked_task_type_five,
    (u32)script_op_room_event_flag_trigger_candidate, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)script_op_set_global_mask_bit_4b9d0c, (u32)script_op_clear_global_mask_bit_4b9d0c,
    (u32)script_op_set_global_mask_all, (u32)script_op_clear_global_mask_all,
    (u32)script_op_set_extended_flag_bit, (u32)script_op_clear_extended_flag_bit,
    (u32)script_op_call_scene_parameter_577ab0, (u32)script_op_call_scene_parameter_577b00,
    (u32)script_op_set_scaled_parameters, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)script_op_clear_actor_mapping_flag80,
    (u32)Scr_HideRoomPart, (u32)script_op_clear_alternate_actor_mapping,
    (u32)script_op_set_alternate_actor_mapping, (u32)script_op_adjust_actor_matrix, (u32)Scr_SetActorState,
    (u32)Scr_Nop, (u32)script_op_condition_strided_plus4, (u32)script_op_condition_strided_halfword,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)script_op_signed_byte_adapter_6ae310, (u32)script_op_signed_byte_adapter_6ae390,
    (u32)script_op_condition_mapped_resource_type, (u32)script_op_condition_mapped_resource_presence,
    (u32)script_op_set_grid_object_pos, (u32)script_op_set_resource_flag10,
    (u32)script_op_clear_resource_flag10, (u32)script_op_set_resource_flag20, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_StartEvent,
    (u32)Scr_SetupEvent, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)script_op_condition_flag_bank_4b9a80,
    (u32)Scr_Else, (u32)Scr_EndIf, (u32)Scr_IfFlagB, (u32)Scr_SetFlagByZone,
    (u32)script_op_store_session_counter, (u32)script_op_condition_consume_session_counter,
    (u32)Scr_IfKindInGame, (u32)script_op_set_flag_on_actor_pair_match, (u32)Scr_IfFlagAB,
    (u32)script_op_condition_alternate_flag_transition_pair, (u32)Scr_IfDifficulty,
    (u32)script_op_condition_byte_index_flag_bank, (u32)script_op_word_adapter_5dcb60,
    (u32)script_op_word_adapter_5dcb90, (u32)script_op_set_room_timer,
    (u32)script_op_set_linked_actor_halfword66, (u32)script_op_set_strided_halfword_bank,
    (u32)script_op_clear_strided_halfword_bank, (u32)func_0065FF50,
    (u32)script_op_store_global_halfword_49f788, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)script_op_queue_selected_actor_request,
    (u32)script_op_enable_records_matching_words, (u32)script_op_duplicate_byte_adapter_63f370,
    (u32)script_op_store_actor_byte54d, (u32)script_op_enable_typed_linked_records,
    (u32)script_op_disable_typed_linked_records, (u32)script_op_set_actor_target_transform,
    (u32)script_op_set_type_four_word68, (u32)script_op_set_selected_actor_flag400,
    (u32)script_op_queue_selected_actor_parameter, (u32)script_op_set_global_byte_4bae89_bit1,
    (u32)script_op_set_bounded_actor_flag80000, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_SetVar, (u32)script_op_add_counter_four, (u32)script_op_subtract_counter_four,
    (u32)script_op_condition_counter_four_unsigned_compare, (u32)Scr_ClearVars, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_TimerOn, (u32)Scr_TimerOff, (u32)script_op_change_global_byte,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)script_op_set_type_five_indexed_halfword, (u32)script_op_restart_type_five_three,
    (u32)script_op_halfword_adapter_570120, (u32)ScriptOp_DrawTickTimer, (u32)func_00660F70,
    (u32)script_op_random_filtered_type_five, (u32)script_op_restart_type_five_with_byte6e, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)script_op_store_banked_halfword_4ba420, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_IfPlayerInRoom,
    (u32)Scr_IfAllPlayersInRoom, (u32)script_op_condition_any_actor_excluded_predicate,
    (u32)Scr_IfPlayerCountInRoom, (u32)Scr_Nop, (u32)Scr_IfOurKind, (u32)Scr_IfPlayerTest,
    (u32)Scr_SetFlagWhenInZone, (u32)script_op_condition_selected_actor_room,
    (u32)script_op_condition_selected_actor, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)script_op_arm_type33_records_in_two_pools,
    (u32)script_op_disarm_type33_records, (u32)script_op_set_armed_type33_toggle,
    (u32)script_op_arm_type35_records, (u32)Scr_SetEnemyGroupGone, (u32)script_op_clear_flag,
    (u32)script_op_three_byte_adapter_5a8f40, (u32)Scr_SetFlagWhenEnemiesInZone,
    (u32)script_op_update_matching_scene_record_transform,
    (u32)script_op_scenario1c_reassign_type1b_room_candidate, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)script_op_set_resource_quantity_with_cap_candidate,
    (u32)script_op_resource_signed_byte_adapter, (u32)script_op_set_session_flag_from_actor_resource_test,
    (u32)script_op_add_resource_to_type7_actor, (u32)script_op_resource_two_halfword_adapter, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)script_op_condition_session_mode_zero, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)script_op_file1_return_only, (u32)script_op_call_1b3c40, (u32)script_op_secondary_noop_192,
    (u32)script_op_call_681c70, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop, (u32)Scr_Nop,
    (u32)Scr_Nop, (u32)Scr_Nop,
};

u32 D_006E50F0[12] = {
    0x00050002U, 0x012C0001U, 0xFFFF0003U, 0x00020000U, 0x00010006U, 0x0004FFFFU, 0x001E0030U, 0x00010006U,
    0x0004000DU, 0x00080000U, 0x00000000U, 0x00000000U,
};

u32 D_006E57F0[4] = {
    (u32)RoomObj_UpdateThing, (u32)RoomObj_UpdateThing, (u32)RoomObj_UpdateThing, (u32)RoomObj_UpdateThing,
};

u32 D_006E72E0[12] = {
    (u32)D_006E6EF0, (u32)D_006E6F40, (u32)D_006E6F90, (u32)D_006E6FE0, (u32)D_006E7030, (u32)D_006E7080,
    (u32)D_006E70D0, (u32)D_006E7120, (u32)D_006E7170, (u32)D_006E71C0, 0x00000000U, 0x00000000U,
};

u32 D_006E7690[12] = {
    (u32)D_006E7310, (u32)D_006E7360, (u32)D_006E73B0, (u32)D_006E7400, (u32)D_006E7450, (u32)D_006E74A0,
    (u32)D_006E74F0, (u32)D_006E7540, (u32)D_006E7590, (u32)D_006E75E0, 0x00000000U, 0x00000000U,
};

u32 D_006E7C30[8] = {
    (u32)D_006D8820, (u32)D_006D68D0, (u32)D_006D6990, (u32)D_006D6A50, (u32)D_006D6B10, (u32)D_006D8A30,
    (u32)D_006D6BD0, (u32)D_006D6C90,
};

u32 D_006E7C50[8] = {
    (u32)D_006D87F0, (u32)D_006D87F0, (u32)D_006D87F0, (u32)D_006D87F0, (u32)D_006D87F0, (u32)D_006D8A00,
    (u32)D_006D8A00, (u32)D_006D8A00,
};

u32 D_006E7C70[8] = {
    (u32)D_006D86C0, (u32)D_006D68C0, (u32)D_006D6980, (u32)D_006D6A40, (u32)D_006D6B00, (u32)D_006D88D0,
    (u32)D_006D6BC0, (u32)D_006D6C80,
};

u32 D_006EEE60[128] = {
    (u32)D_006EEDA0, (u32)D_006EEDA0, (u32)D_006EEDB0, (u32)D_006EEDB0, 0x00000000U, 0x00000000U,
    (u32)D_006EEE30, (u32)D_006EEE20, (u32)D_006EEDC0, (u32)D_006EEE10, (u32)D_006EEDD0, (u32)D_006EEDF0,
    (u32)D_006EEDA0, (u32)D_006EEDA0, (u32)D_006EEE60, 0x0023AF70U, 0x0023AF78U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000021U, 0x3DE10300U, 0x00000022U, 0x3EDAD8C3U,
    0x00000023U, 0x3F6F4470U, 0x00000024U, 0x3FCE847BU, 0x00000025U, 0x401C868CU, 0x00000026U, 0x405A7629U,
    0x00000027U, 0x408FF492U, 0x00000028U, 0x40B5DBD1U, 0x00000029U, 0x40DE5CD7U, 0x0000002AU, 0x411A6E38U,
    0x0000002CU, 0x4173D198U, 0x00000030U, 0x41848A82U, 0x00000031U, 0x418EAAC3U, 0x00000032U, 0x41982494U,
    0x00000033U, 0x41A0D2F2U, 0x00000034U, 0x41A890E5U, 0x00000035U, 0x41AF3972U, 0x00000036U, 0x41B4A796U,
    0x00000037U, 0x41B8B655U, 0x00000038U, 0x41BB40B8U, 0x00000039U, 0x41BC21B6U, 0x0000003AU, 0x00000000U,
    0xFFFFFFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000021U, 0x3DE10300U, 0x00000022U, 0x3EDAD8C3U,
    0x00000023U, 0x3F6F4470U, 0x00000024U, 0x3FCE847BU, 0x00000025U, 0x401C868CU, 0x00000026U, 0x405A7629U,
    0x00000027U, 0x408FF492U, 0x00000028U, 0x40B5DBD1U, 0x00000029U, 0x40DE5CD7U, 0x0000002AU, 0x411A6E38U,
    0x0000002CU, 0x4173D198U, 0x00000030U, 0x41848A82U, 0x00000031U, 0x418EAAC3U, 0x00000032U, 0x41982494U,
    0x00000033U, 0x41A0D2F2U, 0x00000034U, 0x41A890E5U, 0x00000035U, 0x41AF3972U, 0x00000036U, 0x41B4A796U,
    0x00000037U, 0x41B8B655U, 0x00000038U, 0x41BB40B8U, 0x00000039U, 0x41BC21B6U, 0x0000003AU, 0x00000000U,
    0xFFFFFFFFU, 0x0000000DU, 0x00000028U, 0x00000000U, 0xFFFFFFFFU, 0x00000052U, 0x00000028U, 0x00000000U,
    0xFFFFFFFFU, 0x00000054U, 0x00000028U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006EF7D0[12] = {
    0x0048003CU, 0x001E0010U, 0x005C0048U, 0x002A001EU, (u32)D_0070005C, 0x0036002AU, 0x00860070U,
    0x00440036U, 0x008C0086U, 0x00200010U, 0x00000000U, 0x00000000U,
};

u32 D_006EF880[12] = {
    0x00400030U, 0x0022001AU, (u32)func_00540040, 0x00360030U, 0x005C0054U, 0x00380034U, 0x006C005CU,
    0x003A0036U, 0x0080006CU, 0x0046003AU, 0x00000000U, 0x00000000U,
};

u32 D_006EF8F0[16] = {
    (u32)D_006EF7D0, 0x0000000AU, (u32)D_006EF800, 0x0000000AU, (u32)D_006EF830, 0x00000008U,
    (u32)D_006EF850, 0x0000000AU, (u32)D_006EF880, 0x0000000AU, (u32)D_006EF8B0, 0x00000008U,
    (u32)D_006EF8D0, 0x00000008U, 0x00000000U, 0x00000000U,
};

u32 D_006EF930[8] = {
    0x001E0010U, 0x0048003CU, 0x002A001EU, 0x005C0048U, 0x0036002AU, (u32)D_0070005C, 0x00440036U,
    0x00860070U,
};

u32 D_006EF9B0[12] = {
    0x0022001AU, 0x00400030U, 0x00360030U, (u32)func_00540040, 0x00380034U, 0x005C0054U, 0x003A0036U,
    0x006C005CU, 0x0046003AU, 0x0080006CU, 0x00000000U, 0x00000000U,
};

u32 D_006EFA20[16] = {
    (u32)D_006EF930, 0x00000008U, (u32)D_006EF950, 0x00000008U, (u32)D_006EF970, 0x00000008U,
    (u32)D_006EF990, 0x00000008U, (u32)D_006EF9B0, 0x0000000AU, (u32)D_006EF9E0, 0x00000008U,
    (u32)D_006EFA00, 0x00000006U, 0x00000000U, 0x00000000U,
};

u32 D_006EFA60[16] = {
    0x00000000U, (u32)D_006EF8F0, 0x00000000U, 0x00000000U, (u32)D_006EFA20, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_006F17C0[46] = {
    0x20032003U, 0x00000000U, 0x00000000U, 0x302D0000U, 0x30033001U, 0x30053004U, 0x30063002U, 0x30083007U,
    0x20032003U, 0x00000000U, 0x00000000U, 0x302D0000U, 0x3010300EU, 0x30123011U, 0x3013300FU, 0x30153014U,
    0x30173016U, 0x00000000U, 0x30180000U, 0x00000000U, 0x301B3019U, 0x301D301CU, 0x301E301AU, 0x3020301FU,
    0x30223021U, 0x00000000U, 0x00000000U, 0x00000000U, 0x30253023U, 0x30273026U, 0x30283024U, 0x302A3029U,
    0x302C302BU, 0x00000000U, 0x00000000U, 0x302D0000U, 0x30333031U, 0x30353034U, 0x30363032U, 0x30383037U,
    0x303A3039U, 0x00000000U, 0x00000000U, 0x303B0000U, 0x3041303FU, 0x30433042U,
};

u32 D_006F1980[4] = {
    (u32)D_006F1990, (u32)D_006F1D40, (u32)D_006F2110, (u32)D_006F21B0,
};

u32 D_006FD420[12] = {
    0x06050A05U, 0x08050705U, 0x000000FFU, 0x00000000U, 0x0023B0F8U, 0x0023B100U, (u32)D_006FD420,
    0x0023B108U, 0x0023B110U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006FD530[12] = {
    (u32)D_006FD4E0, (u32)D_006FD4F8, 0x0023B158U, (u32)D_006FD508, (u32)D_006FD518, 0x0023B160U,
    0x3A363836U, 0x37363A39U, 0x000000FFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006FD560[4] = {
    0x00000000U, 0x0023B150U, (u32)D_006FD530, 0x0023B170U,
};

u32 D_006FD570[44] = {
    (u32)D_007204B0, 0x0023B118U, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0,
    (u32)D_006FD450, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0,
    (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0,
    (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0,
    (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0,
    (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_006FD4A0,
    (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_006FD560,
    (u32)D_007204B0, (u32)D_007204B0,
};

u32 D_006FE470[10] = {
    0x00000000U, 0x42960000U, 0x00000000U, 0x42480000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U,
};

u32 D_006FF060[60] = {
    0x0000007EU, (u32)D_00700078, 0x00180018U, 0x0100007EU, (u32)D_007001F0, 0x00180018U, 0x0000007FU,
    0x01480078U, 0x00180018U, 0x0100007FU, 0x014801F0U, 0x00180018U, 0x00000080U, 0x00730090U, 0x00EA0160U,
    0x00000080U, 0x0088007DU, 0x00C00013U, 0x00000080U, 0x008801F0U, 0x00C00013U, 0x00000079U,
    (u32)D_00700078, 0x00180018U, 0x01000079U, (u32)D_007001F0, 0x00180018U, 0x0000007AU, 0x01480078U,
    0x00180018U, 0x0100007AU, 0x014801F0U, 0x00180018U, 0x0000007CU, (u32)D_00700090, 0x00080160U,
    0x0000007BU, 0x00880078U, 0x00400008U, 0x0000007BU, 0x00C80078U, 0x00400008U, 0x0000007BU, 0x01080078U,
    0x00400008U, 0x0100007BU, 0x00880200U, 0x00400008U, 0x0100007BU, 0x00C80200U, 0x00400008U, 0x0100007BU,
    0x01080200U, 0x00400008U, 0x0000007DU, 0x01580090U, 0x00080160U, 0x0000FFFFU, 0x00000000U, 0x00000000U,
};

u32 D_006FF4D0[8] = {
    (u32)D_0070D8A0, (u32)D_0070D8B8, (u32)D_0070D8D0, (u32)D_0070D8E8, (u32)D_0070D900, (u32)D_0070D910,
    (u32)D_0070D910, (u32)D_0070D920,
};

u32 D_006FF530[4] = {
    (u32)D_0070D928, (u32)D_0070D940, (u32)D_0070D958, 0x00000000U,
};

u32 D_006FFE90[8] = {
    (u32)D_0070DE10, (u32)D_0070DE30, (u32)D_0070DE50, (u32)D_0070DE70, (u32)D_0070DE90, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006FFEB0[8] = {
    (u32)func_005C2370,
    (u32)start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate,
    (u32)handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate,
    (u32)sequence_selected_resource_pre_action_then_actor_substate_three_e_candidate,
    (u32)handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate,
    (u32)func_005C35C0,
    (u32)sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate, 0x00000000U,
};

u32 D_00707E80[4] = {
    (u32)D_00707E50, (u32)D_00707E60, (u32)D_00707E70, 0x00000000U,
};

u32 D_00708490[864] = {
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_LoopStart, 0x00000000U, (u32)Scr_LoopBack, 0x00000000U,
    (u32)Scr_Skip, 0x00000000U, (u32)Scr_Sleep, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_NextRoutine, 0x00000000U, (u32)Scr_IfEventFlag, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_LoopBackAndYield, 0x00000000U, (u32)script_op_route_global, 0x00010001U,
    (u32)script_op_route_second_context, 0x00010001U, (u32)Scr_NextRoutineAndYield, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_CameraOn, 0x00010101U,
    (u32)Scr_CameraOff, 0x00010101U, (u32)Scr_AllCamerasOn, 0x00010101U,
    (u32)script_op_sequence_parameter_adapter, 0x00010101U, (u32)script_op_condition_sequence_state_four,
    0x00010101U, (u32)Scr_ReleaseCamera, 0x00010101U, (u32)script_op_sequence_percent_parameter,
    0x00010101U, (u32)Scr_IfCamera, 0x00010001U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_SelectLightSet, 0x00010101U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_LightOn, 0x00010101U, (u32)Scr_LightOff,
    0x00010101U, (u32)Scr_AllLightsOn, 0x00010101U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_RestoreItem, 0x00010101U, (u32)Scr_TakeItem, 0x00010101U,
    (u32)Scr_ShowItem, 0x00010101U, (u32)Scr_MakeItemArea, 0x00010101U, (u32)Scr_IfItemTaken, 0x00010101U,
    (u32)script_op_entity_parameter_adapter, 0x00010101U, (u32)Scr_IfItemCount, 0x00010101U,
    (u32)script_op_entity_signed_byte_parameter, 0x00010101U, (u32)Scr_GiveCharExtraItem, 0x00010101U,
    (u32)Scr_GiveKindExtraItem, 0x00010101U, (u32)Scr_GiveEnemyExtraItem, 0x00010101U,
    (u32)script_op_select_actor_resource_by_id_candidate, 0x00010101U,
    (u32)script_op_select_actor_type_resource_candidate, 0x00010101U,
    (u32)script_op_select_object_resource_candidate, 0x00010101U,
    (u32)script_op_set_matching_resource_triplet, 0x00010101U, (u32)script_op_set_matching_resource_two,
    0x00010101U, (u32)Scr_FlagWordSet, 0x00000100U, (u32)Scr_FlagWordClear, 0x00000100U,
    (u32)Scr_FlagWordSetTold, 0x00000100U, (u32)Scr_FlagWordClearTold, 0x00000100U,
    (u32)script_op_flag_value_adapter, 0x00000100U, (u32)Scr_SetOption, 0x00010101U,
    (u32)script_op_three_argument_message_adapter, 0x00010101U, (u32)script_op_condition_predicate_nonzero,
    0x00010101U, (u32)script_op_condition_predicate_equals_one, 0x00010101U,
    (u32)script_op_condition_byte_flag_bank, 0x00010101U, (u32)func_0065C570, 0x00010101U,
    (u32)script_op_set_type_one_packed_parameter, 0x00010101U, (u32)script_op_flag_value_adapter_5709e0,
    0x00000100U, (u32)script_op_condition_halfword_mask, 0x00000100U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)func_006CDA90, 0x00000100U, (u32)script_op_set_type_one_halfword86,
    0x00010101U, (u32)func_006CDC00, 0x00000100U, (u32)func_006CDD80, 0x00000100U,
    (u32)script_op_set_zone_value, 0x00000100U, (u32)Scr_SetExamine, 0x00010101U, (u32)Scr_ResetExamine,
    0x00010101U, (u32)script_op_restart_type_five_byte_parameter_candidate, 0x00010101U, (u32)func_006CDFF0,
    0x00000100U, (u32)script_op_disarm_switch_zones_b, 0x00000100U, (u32)func_006CE2C0, 0x00000100U,
    (u32)script_op_arm_zones_1, 0x00000100U, (u32)script_op_disarm_zones_1, 0x00000100U,
    (u32)script_op_arm_zones_0_2, 0x00000100U, (u32)script_op_disarm_zones_0_2, 0x00000100U,
    (u32)Scr_SetDoorLock, 0x00010101U, (u32)script_op_selected_actor_transition_candidate, 0x00000100U,
    (u32)script_op_actor_control_adapter_6671d0, 0x00000100U, (u32)Scr_Message, 0x00000100U,
    (u32)script_op_select_paired_control_action, 0x00000100U, (u32)script_op_set_all_actor_byte54d,
    0x00000100U, (u32)script_op_store_global_byte_4b9d17, 0x00000100U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)script_op_queue_actor_type_control, 0x00000100U,
    (u32)script_op_queue_actor_control, 0x00000100U, (u32)Scr_ClearSceneSlots, 0x00000100U,
    (u32)script_op_raise_global_request_4bae30, 0x00000100U, (u32)script_op_queue_actor_control_with_mode,
    0x00010101U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_PlayMusic, 0x00010101U, (u32)script_op_call_1ae190_zero, 0x00010101U, (u32)func_0065D640,
    0x00010101U, (u32)script_op_sound_with_optional_position, 0x00010101U,
    (u32)script_op_create_callback_task_5d93f0, 0x00010101U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)script_op_set_record32_flag1, 0x00010101U, (u32)script_op_clear_record32_flag1,
    0x00010101U, (u32)script_op_object_create_default_adapter, 0x00010101U,
    (u32)script_op_object_release_and_notify, 0x00010101U, (u32)script_op_object_action_adapter_6844c0,
    0x00010101U, (u32)script_op_store_indexed_byte_4b9da0, 0x00010101U, (u32)Scr_RemapAbsentChars,
    0x00010101U, (u32)script_op_insert_object_halfword_pair, 0x00010101U,
    (u32)script_op_remove_object_pairs_all_rows, 0x00010101U, (u32)script_op_remove_object_pairs_row,
    0x00010101U, (u32)Scr_PlaceNpc, 0x00010101U, (u32)script_op_object_position_adapter, 0x00010101U,
    (u32)script_op_object_flags_40000000, 0x00010101U, (u32)script_op_object_flags_40000008, 0x00010101U,
    (u32)script_op_object_flags_select_high_bit, 0x00010101U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)script_op_create_callback_task_5d8850, 0x00010101U,
    (u32)script_op_store_global_word_49f784, 0x00010101U, (u32)script_op_create_actor_callback_task,
    0x00010101U, (u32)script_op_create_resource_callback_task_6b7000, 0x00010101U,
    (u32)script_op_create_linked_task_type_five, 0x00010101U, (u32)script_op_start_actor_callback,
    0x00010001U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)script_op_set_global_mask_bit_4b9d0c, 0x00010101U, (u32)script_op_clear_global_mask_bit_4b9d0c,
    0x00010101U, (u32)script_op_set_global_mask_all, 0x00010101U, (u32)script_op_clear_global_mask_all,
    0x00010101U, (u32)script_op_set_extended_flag_bit, 0x00010101U, (u32)script_op_clear_extended_flag_bit,
    0x00010101U, (u32)script_op_call_scene_parameter_577ab0, 0x00010101U,
    (u32)script_op_call_scene_parameter_577b00, 0x00010101U, (u32)script_op_set_scaled_parameters,
    0x00010101U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)script_op_clear_actor_mapping_flag80, 0x00010101U, (u32)Scr_HideRoomPart, 0x00010101U,
    (u32)script_op_clear_alternate_actor_mapping, 0x00010101U, (u32)script_op_set_alternate_actor_mapping,
    0x00010101U, (u32)script_op_adjust_actor_matrix, 0x00010101U, (u32)Scr_SetActorState, 0x00010101U,
    (u32)Scr_Nop, 0x00000000U, (u32)script_op_condition_strided_plus4, 0x00010101U,
    (u32)script_op_condition_strided_halfword, 0x00010101U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)script_op_signed_byte_adapter_6ae310,
    0x00010101U, (u32)script_op_signed_byte_adapter_6ae390, 0x00010101U,
    (u32)script_op_condition_mapped_resource_type, 0x00010101U,
    (u32)script_op_condition_mapped_resource_presence, 0x00010101U, (u32)script_op_set_grid_object_pos,
    0x00010101U, (u32)script_op_set_resource_flag10, 0x00010101U, (u32)script_op_clear_resource_flag10,
    0x00010101U, (u32)script_op_set_resource_flag20, 0x00010101U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_StartEvent,
    0x00010001U, (u32)Scr_SetupEvent, 0x00010001U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)script_op_e3_condition_first_context, 0x00000000U, (u32)Scr_Else,
    0x00000000U, (u32)Scr_EndIf, 0x00000000U, (u32)Scr_IfFlagB, 0x00000000U, (u32)Scr_SetFlagByZone,
    0x00010001U, (u32)script_op_store_session_counter, 0x00000000U,
    (u32)script_op_condition_consume_session_counter, 0x00000000U, (u32)Scr_IfKindInGame, 0x00000000U,
    (u32)script_op_set_flag_on_actor_pair_match, 0x00000000U, (u32)Scr_IfFlagAB, 0x00000000U,
    (u32)script_op_ed_condition_first_flag, 0x00000000U, (u32)Scr_IfDifficulty, 0x00000000U,
    (u32)script_op_ef_condition_second_context, 0x00000000U, (u32)script_op_f0_clear_room_mask_byte,
    0x00000100U, (u32)script_op_f1_set_room_mask_byte, 0x00000100U, (u32)script_op_set_room_timer,
    0x00000100U, (u32)script_op_f3_set_scene_half_66, 0x00000100U, (u32)script_op_set_strided_halfword_bank,
    0x00000100U, (u32)script_op_clear_strided_halfword_bank, 0x00000100U,
    (u32)script_op_f6_activate_category_d_scene, 0x00000100U, (u32)script_op_store_global_halfword_49f788,
    0x00010101U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)script_op_queue_selected_actor_request, 0x00010001U,
    (u32)script_op_enable_records_matching_words, 0x00010101U, (u32)script_op_duplicate_byte_adapter_63f370,
    0x00010101U, (u32)script_op_store_actor_byte54d, 0x00010101U, (u32)func_006CEB20, 0x00000100U,
    (u32)func_006CEDB0, 0x00000100U, (u32)script_op_set_actor_target_transform, 0x00000000U,
    (u32)script_op_set_type_four_word68, 0x00010101U, (u32)script_op_set_selected_actor_flag400,
    0x00010101U, (u32)script_op_queue_selected_actor_parameter, 0x00010001U,
    (u32)script_op_set_global_byte_4bae89_bit1, 0x00010101U, (u32)script_op_set_bounded_actor_flag80000,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_SetVar, 0x00000100U, (u32)script_op_add_counter_four, 0x00000100U,
    (u32)script_op_subtract_counter_four, 0x00000100U,
    (u32)script_op_condition_counter_four_unsigned_compare, 0x00000100U, (u32)Scr_ClearVars, 0x00000100U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_TimerOn, 0x00010101U, (u32)Scr_TimerOff, 0x00010101U,
    (u32)script_op_change_global_byte, 0x00010101U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)script_op_set_type_five_indexed_halfword, 0x00010101U,
    (u32)script_op_restart_type_five_three, 0x00010101U, (u32)script_op_halfword_adapter_570120,
    0x00010101U, (u32)ScriptOp_DrawTickTimer, 0x00010101U, (u32)func_00660F70, 0x00010101U,
    (u32)script_op_random_filtered_type_five, 0x00010101U, (u32)script_op_restart_type_five_with_byte6e,
    0x00010101U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)script_op_store_banked_halfword_4ba420, 0x00010101U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_IfPlayerInRoom, 0x00000100U, (u32)Scr_IfAllPlayersInRoom, 0x00000100U,
    (u32)script_op_condition_any_actor_excluded_predicate, 0x00000100U, (u32)Scr_IfPlayerCountInRoom,
    0x00000100U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_IfOurKind, 0x00000100U, (u32)Scr_IfPlayerTest,
    0x00000000U, (u32)Scr_SetFlagWhenInZone, 0x00010101U, (u32)script_op_condition_selected_actor_room,
    0x00000100U, (u32)script_op_condition_selected_actor, 0x00000100U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)script_op_arm_type33_records_in_two_pools, 0x00010101U,
    (u32)script_op_disarm_type33_records, 0x00010101U, (u32)script_op_set_armed_type33_toggle, 0x00010101U,
    (u32)script_op_arm_type35_records, 0x00010101U, (u32)Scr_SetEnemyGroupGone, 0x00010101U,
    (u32)script_op_clear_flag, 0x00010101U, (u32)script_op_three_byte_adapter_5a8f40, 0x00010101U,
    (u32)Scr_SetFlagWhenEnemiesInZone, 0x00010101U, (u32)script_op_update_matching_scene_record_transform,
    0x00010101U, (u32)script_op_scenario1c_reassign_type1b_room_candidate, 0x00010101U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)script_op_set_resource_quantity_with_cap_candidate, 0x00010100U,
    (u32)script_op_resource_signed_byte_adapter, 0x00010100U,
    (u32)script_op_set_session_flag_from_actor_resource_test, 0x00010101U,
    (u32)script_op_add_resource_to_type7_actor, 0x00010100U, (u32)script_op_resource_two_halfword_adapter,
    0x00010100U, (u32)script_op_give_slot_partner_item, 0x00010100U, (u32)script_op_give_partner_item,
    0x00010100U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)script_op_condition_session_mode_zero, 0x00000100U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)script_op_file1_return_only, 0x00000100U, (u32)script_op_call_1b3c40, 0x00000100U,
    (u32)script_op_secondary_noop_192, 0x00000100U, (u32)script_op_call_681c70, 0x00000100U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop,
    0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U, (u32)script_op_1a0_select_single_resource, 0x00010101U,
    (u32)script_op_1a1_set_single_actor_weight, 0x00010101U, (u32)script_op_warp_partner_to_room,
    0x00010101U, (u32)script_op_set_partner_action, 0x00010101U, (u32)script_op_1a4_set_active_single_actor,
    0x00010101U, (u32)script_op_1a5_set_eight_active_single, 0x00000000U,
    (u32)script_op_1a6_set_single_actor, 0x00000000U, (u32)script_op_1a7_clear_single_actor, 0x00000000U,
    (u32)script_op_1a8_set_eight_active_single, 0x00000000U, (u32)script_op_1a9_deactivate_single_actor,
    0x00010101U, (u32)script_op_1aa_condition_single_actor, 0x00000000U,
    (u32)script_op_1ab_deactivate_selected_single, 0x00010000U, (u32)script_op_condition_flag_bank,
    0x00000000U, (u32)script_op_1ad_mark_active_first_three, 0x00000000U, (u32)Scr_Nop, 0x00000000U,
    (u32)Scr_Nop, 0x00000000U,
};

u32 D_00709230[4] = {
    (u32)func_006D03B0, (u32)func_006D0C00, (u32)func_006D0A80, (u32)func_006D0D40,
};

u32 D_00709240[4] = {
    (u32)func_006D11C0, (u32)func_006D11C0, (u32)func_006D11C0, 0x00000000U,
};

u32 D_00709250[8] = {
    (u32)func_006D1360, (u32)func_006D1360, (u32)func_006D1530, (u32)func_006D2C90, (u32)func_006D1880,
    0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00709270[4] = {
    (u32)func_006D3370, (u32)func_006D3370, (u32)func_006D3370, (u32)func_006D3370,
};

u32 D_00709600[8] = {
    0x00544CB8U, 0x00544D48U, 0x00544DB8U, 0x00544DD8U, 0x00544FB4U, 0x00544FB4U, 0x00544F98U, 0x00000000U,
};

u32 D_00709650[12] = {
    0x00546288U, 0x0054640CU, 0x00546894U, 0x00546474U, 0x00546654U, 0x00546754U, 0x0054684CU, 0x00546964U,
    0x00546880U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00709680[8] = {
    0x00550980U, 0x005509F4U, 0x00550A78U, 0x00550B20U, 0x00550A78U, 0x00550B20U, 0x00550BC8U, 0x00550980U,
};

u32 D_007097E0[12] = {
    0x00560114U, 0x00560140U, 0x0056016CU, 0x00560198U, 0x00560228U, 0x005602B8U, 0x00560348U, 0x00560374U,
    0x005603A0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00709980[8] = {
    0x00565E18U, 0x00565F48U, 0x00565FA0U, 0x00565F8CU, 0x00565FB0U, 0x00565FF4U, 0x00565F68U, 0x00000000U,
};

u32 D_007099C0[8] = {
    0x005709BCU, 0x00570A84U, 0x00570B08U, 0x00570BA4U, 0x00570BE0U, 0x00570C14U, 0x00000000U, 0x00000000U,
};

u32 D_00709A90[12] = {
    0x00575EB4U, 0x00576548U, 0x00575EF4U, 0x00575FACU, 0x0057607CU, 0x00576114U, 0x005761D4U, 0x0057626CU,
    0x00576338U, 0x0057641CU, 0x00000000U, 0x00000000U,
};

u32 D_00709AC0[8] = {
    0x0057AA54U, 0x0057AAE0U, 0x0057AB08U, 0x0057AB60U, 0x0057AD1CU, 0x0057AD58U, 0x00000000U, 0x00000000U,
};

u32 D_00709BA0[8] = {
    0x00584E4CU, 0x00584EDCU, 0x00584F6CU, 0x00585034U, 0x005850F4U, 0x005851B4U, 0x005851C8U, 0x00585258U,
};

u32 D_00709BE0[8] = {
    0x00586270U, 0x005862A0U, 0x00586424U, 0x00586424U, 0x00586288U, 0x005862B8U, 0x005862D0U, 0x005862E8U,
};

u32 D_00709C20[8] = {
    0x005879D4U, 0x005879F0U, 0x00587A84U, 0x00587AC4U, 0x00587AF4U, 0x00587B40U, 0x00587B74U, 0x00587B84U,
};

u32 D_00709C40[8] = {
    0x00587C94U, 0x00587D00U, 0x00587D84U, 0x00587DC4U, 0x00587DECU, 0x00587E18U, 0x00587E24U, 0x00587E34U,
};

u32 D_00709C60[12] = {
    0x00589414U, 0x0058944CU, 0x00589498U, 0x00589528U, 0x00589558U, 0x00589590U, 0x00589648U, 0x005896C8U,
    0x00589708U, 0x00589694U, 0x00000000U, 0x00000000U,
};

u32 D_00709C90[8] = {
    0x0058980CU, 0x00589844U, 0x005898BCU, 0x00589944U, 0x00589A40U, 0x00589A24U, 0x005899F0U, 0x00000000U,
};

u32 D_00709D20[8] = {
    0x0058CA98U, 0x0058CAA0U, 0x0058CB7CU, 0x0058CBD4U, 0x0058CC08U, 0x0058CC34U, 0x0058CC50U, 0x0058CC90U,
};

u32 D_00709E90[16] = {
    0x00590E80U, 0x00590EECU, 0x00590F38U, 0x00590FA0U, 0x00590FB0U, 0x00590FC0U, 0x00590FD0U, 0x00590FF8U,
    0x00591090U, 0x005910B4U, 0x00591098U, 0x005910B0U, 0x005910B0U, 0x005910B0U, 0x00000000U, 0x00000000U,
};

u32 D_00709ED0[12] = {
    0x00592308U, 0x00592364U, 0x005923C0U, 0x00592420U, 0x005923C0U, 0x00592420U, 0x0059247CU, 0x0059230CU,
    0x00592338U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00709F00[8] = {
    0x00592684U, 0x00592574U, 0x00592590U, 0x005925C4U, 0x005925F8U, 0x00592614U, 0x00592648U, 0x00000000U,
};

u32 D_00709F50[8] = {
    0x00599134U, 0x005993C0U, 0x00599480U, 0x005996A0U, 0x00599810U, 0x005998A4U, 0x00000000U, 0x00000000U,
};

u32 D_0070A090[16] = {
    0x005AC6B4U, 0x005AC418U, 0x005AC440U, 0x005AC480U, 0x005AC498U, 0x005AC4C0U, 0x005AC4F0U, 0x005AC508U,
    0x005AC518U, 0x005AC6B4U, 0x005AC5A8U, 0x005AC694U, 0x005AC5B8U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070A0D0[12] = {
    0x005AC94CU, 0x005AC958U, 0x005AC960U, 0x005AC968U, 0x005ACA14U, 0x005AC938U, 0x005AC990U, 0x005AC97CU,
    0x005ACA1CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070A100[8] = {
    0x005B2064U, 0x005B20B4U, 0x005B216CU, 0x005B2288U, 0x005B246CU, 0x005B252CU, 0x00000000U, 0x00000000U,
};

u32 D_0070A120[8] = {
    0x005B2624U, 0x005B2674U, 0x005B272CU, 0x005B284CU, 0x005B29B8U, 0x005B2A88U, 0x00000000U, 0x00000000U,
};

u32 D_0070A310[8] = {
    0x005C366CU, 0x005C36B8U, 0x005C36D4U, 0x005C374CU, 0x005C37CCU, 0x005C389CU, 0x00000000U, 0x00000000U,
};

u32 D_0070A810[20] = {
    0x005CECFCU, 0x005CEDB0U, 0x005CEDD8U, 0x005CEE00U, 0x005CEE24U, 0x005CEE70U, 0x005CEED0U, 0x005CEEF4U,
    0x005CEF38U, 0x005CEFA4U, 0x005CEFF0U, 0x005CF018U, 0x005CF060U, 0x005CF0A0U, 0x005CF110U, 0x005CF154U,
    0x005CF19CU, 0x005CF1DCU, 0x00000000U, 0x00000000U,
};

u32 D_0070A860[28] = {
    0x005CF290U, 0x005CF368U, 0x005CF390U, 0x005CF3B8U, 0x005CF414U, 0x005CF460U, 0x005CF4C4U, 0x005CF4E8U,
    0x005CF52CU, 0x005CF590U, 0x005CF5F8U, 0x005CF63CU, 0x005CF684U, 0x005CF6E4U, 0x005CF710U, 0x005CF758U,
    0x005CF798U, 0x005CF808U, 0x005CF850U, 0x005CF88CU, 0x005CF8CCU, 0x00000000U, 0x55534552U, 0x4F50544CU,
    0x00544E49U, 0x00000000U, 0x54504D45U, 0x00000059U,
};

u32 D_0070AB70[8] = {
    0x005D1088U, 0x005D1114U, 0x005D112CU, 0x005D1150U, 0x005D11A4U, 0x005D11C8U, 0x00643325U, 0x00000000U,
};

u32 D_0070ABA0[12] = {
    0x005D17B0U, 0x005D17B8U, 0x005D17C0U, 0x005D17C8U, 0x005D17D0U, 0x005D17D8U, 0x005D17F0U, 0x005D17FCU,
    0x005D1808U, 0x005D1814U, 0x005D1820U, 0x005D182CU,
};

u32 D_0070AF30[12] = {
    0x005D5C80U, 0x005D5CB8U, 0x005D5F24U, 0x005D5F30U, 0x005D5F68U, 0x005D5F8CU, 0x005D6044U, 0x005D6044U,
    0x005D6044U, 0x005D6044U, 0x005D5FD4U, 0x005D5FF0U,
};

u32 D_0070AF60[8] = {
    0x005D6C70U, 0x005D6D74U, 0x005D6DE0U, 0x005D6E4CU, 0x005D6E4CU, 0x005D6ED0U, 0x00000000U, 0x00000000U,
};

u32 D_0070B080[8] = {
    0x005E239CU, 0x005E25D8U, 0x005E2614U, 0x005E26D0U, 0x005E2724U, 0x005E2808U, 0x005E285CU, 0x00000000U,
};

u32 D_0070B0A0[8] = {
    0x005E2A44U, 0x005E2D68U, 0x005E2DA4U, 0x005E2E60U, 0x005E2EB4U, 0x005E2FDCU, 0x005E3030U, 0x00000000U,
};

u32 D_0070B0C0[8] = {
    0x005ECC74U, 0x005ECCD4U, 0x005ECD34U, 0x005ECD9CU, 0x005ECDFCU, 0x005ECE70U, 0x005ECEF4U, 0x00000000U,
};

u32 D_0070B1E0[12] = {
    0x005F6D90U, 0x005F6D90U, 0x005F6D90U, 0x005F6D90U, 0x005F6D90U, 0x005F6D90U, 0x005F6D90U, 0x005F6D90U,
    0x005F6D90U, 0x005F6D90U, 0x005F6D90U, 0x00000000U,
};

u32 D_0070B240[12] = {
    0x005FC4B4U, 0x005FC4C4U, 0x005FC4D4U, 0x005FC4E4U, 0x005FC4ECU, 0x005FC4F4U, 0x005FC4FCU, 0x005FC50CU,
    0x005FC51CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070B270[12] = {
    0x005FC38CU, 0x005FC398U, 0x005FC3A4U, 0x005FC3B0U, 0x005FC3BCU, 0x005FC3C8U, 0x005FC3D4U, 0x005FC3E0U,
    0x005FC3ECU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070B2A0[12] = {
    0x005FC2E0U, 0x005FC2E0U, 0x005FC2E0U, 0x005FC2E0U, 0x005FC2E0U, 0x005FC2E0U, 0x005FC2E0U, 0x005FC2E0U,
    0x005FC2E0U, 0x005FC2E0U, 0x005FC0DCU, 0x00000000U,
};

u32 D_0070B2D0[12] = {
    0x005FCBE8U, 0x005FCBE8U, 0x005FCBE8U, 0x005FCBE8U, 0x005FCBE8U, 0x005FCBE8U, 0x005FCBE8U, 0x005FCBE8U,
    0x005FCBE8U, 0x005FCBE8U, 0x005FCB00U, 0x00000000U,
};

u32 D_0070B360[12] = {
    0x0060185CU, 0x00601770U, 0x006017A0U, 0x0060185CU, 0x006017D0U, 0x006017F0U, 0x0060185CU, 0x00601810U,
    0x00601838U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070B390[12] = {
    0x0060185CU, 0x00601644U, 0x00601674U, 0x0060185CU, 0x006016A4U, 0x006016CCU, 0x0060185CU, 0x006016F4U,
    0x0060171CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070B3C0[8] = {
    0x0060D11CU, 0x0060D124U, 0x0060D12CU, 0x0060D134U, 0x0060D13CU, 0x0060D144U, 0x00000000U, 0x00000000U,
};

u32 D_0070B3E0[8] = {
    0x0060CE74U, 0x0060CE7CU, 0x0060CE84U, 0x0060CE8CU, 0x0060CE94U, 0x0060CE9CU, 0x00000000U, 0x00000000U,
};

u32 D_0070B400[92] = {
    0x00609614U, 0x006098B4U, 0x00609AFCU, 0x0060D628U, 0x0060D628U, 0x0060D628U, 0x00609CF0U, 0x00609F34U,
    0x0060A178U, 0x0060A1B4U, 0x0060A1F4U, 0x0060D628U, 0x0060D628U, 0x0060D628U, 0x0060A31CU, 0x0060D628U,
    0x0060D628U, 0x0060A4A0U, 0x0060A5C0U, 0x0060A658U, 0x0060A7DCU, 0x0060D628U, 0x0060D628U, 0x0060D628U,
    0x0060A830U, 0x0060A8C0U, 0x0060D628U, 0x0060D628U, 0x0060A9CCU, 0x0060AA08U, 0x0060AAB8U, 0x0060AAF4U,
    0x0060AC2CU, 0x0060AD54U, 0x0060ADF8U, 0x0060AEB0U, 0x0060D628U, 0x0060D628U, 0x0060D628U, 0x0060D628U,
    0x0060AF5CU, 0x0060B2A0U, 0x0060B690U, 0x0060B178U, 0x0060B518U, 0x0060B8DCU, 0x0060BAA4U, 0x0060BBB4U,
    0x0060D628U, 0x0060D628U, 0x0060BC70U, 0x0060BC94U, 0x0060BD30U, 0x0060BD3CU, 0x0060BD74U, 0x0060BDB0U,
    0x0060BE88U, 0x0060BEACU, 0x0060BEB8U, 0x0060BF5CU, 0x0060C0B8U, 0x0060C160U, 0x0060C294U, 0x0060C380U,
    0x0060C3E4U, 0x0060C564U, 0x0060C628U, 0x0060C684U, 0x0060C7A0U, 0x0060C7D4U, 0x0060C838U, 0x0060C8C8U,
    0x0060C9F0U, 0x0060CA1CU, 0x0060CA38U, 0x0060D628U, 0x0060CAD8U, 0x0060CB14U, 0x0060CB80U, 0x0060CBCCU,
    0x0060CC10U, 0x0060CCCCU, 0x0060CDE4U, 0x0060D0BCU, 0x0060D330U, 0x0060D398U, 0x0060D628U, 0x0060D460U,
    0x0060D540U, 0x0060D598U, 0x00000000U, 0x00000000U,
};

u32 D_0070B590[8] = {
    0x00623288U, 0x006231F0U, 0x00623200U, 0x0062320CU, 0x00623224U, 0x00623230U, 0x00623274U, 0x00000000U,
};

u32 D_0070B5B0[8] = {
    0x00622FA4U, 0x0062301CU, 0x0062333CU, 0x00623500U, 0x00623358U, 0x006233DCU, 0x0062344CU, 0x00000000U,
};

u32 D_0070B5D0[12] = {
    0x006268D0U, 0x0062697CU, 0x006269ECU, 0x00626B54U, 0x00626BA0U, 0x00626BE4U, 0x00626C6CU, 0x00626C6CU,
    0x00626C6CU, 0x00626C6CU, 0x00626C0CU, 0x00626C24U,
};

u32 D_0070B6B0[8] = {
    0x0062FB2CU, 0x0062FC68U, 0x00630190U, 0x006307A8U, 0x006302B4U, 0x006304DCU, 0x006305D0U, 0x00000000U,
};

u32 D_0070B6D0[12] = {
    0x00632824U, 0x00632824U, 0x00632824U, 0x00632824U, 0x00632824U, 0x00632824U, 0x00632824U, 0x00632824U,
    0x00632824U, 0x00632824U, 0x00632824U, 0x00632824U,
};

u32 D_0070B700[12] = {
    0x006324FCU, 0x006324FCU, 0x006324FCU, 0x006324FCU, 0x006324FCU, 0x006324FCU, 0x006324FCU, 0x006324FCU,
    0x006324FCU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070B750[8] = {
    0x00634CECU, 0x00634DA0U, 0x00634D88U, 0x00634DC4U, 0x00634CF8U, 0x00634E24U, 0x00634EACU, 0x00000000U,
};

u32 D_0070B770[8] = {
    0x006395D8U, 0x006395B8U, 0x006395D8U, 0x006395D8U, 0x006395A8U, 0x006395D8U, 0x00639638U, 0x00639638U,
};

u32 D_0070B7F0[8] = {
    0x0063B638U, 0x0063B6B0U, 0x0063B6BCU, 0x0063B774U, 0x0063B854U, 0x0063BA5CU, 0x0063BBB0U, 0x0063BC24U,
};

u32 D_0070B830[8] = {
    0x0063F0ECU, 0x0063F148U, 0x0063F18CU, 0x0063F1ECU, 0x0063F354U, 0x0063F3B4U, 0x0063F538U, 0x00000000U,
};

u32 D_0070B850[8] = {
    0x0063F88CU, 0x0063F970U, 0x0063F9C8U, 0x0063FA48U, 0x0063FA74U, 0x0063FAB8U, 0x0063FB18U, 0x0063FBB8U,
};

u32 D_0070B890[12] = {
    0x00644AB4U, 0x00643DE0U, 0x00644AB4U, 0x00643DE0U, 0x00644AB4U, 0x00643DE0U, 0x00643DE0U, 0x00643DE0U,
    0x00643DE0U, 0x00643DE0U, 0x00000000U, 0x00000000U,
};

u32 D_0070B8E0[12] = {
    0x00645C7CU, 0x00645D28U, 0x00645D50U, 0x00645DE4U, 0x00645E54U, 0x00645EB4U, 0x00645F88U, 0x00645FE8U,
    0x006460BCU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070B9B0[12] = {
    0x0064C178U, 0x0064C1C0U, 0x0064C218U, 0x0064C320U, 0x0064C3FCU, 0x0064C438U, 0x0064C458U, 0x0064C480U,
    0x0064C524U, 0x0064C498U, 0x0064C4B4U, 0x00000000U,
};

u32 D_0070B9E0[16] = {
    0x0064C700U, 0x0064C708U, 0x0064C83CU, 0x0064C8B8U, 0x0064C8F8U, 0x0064C930U, 0x0064CA54U, 0x0064CA88U,
    0x0064CC7CU, 0x0064CD48U, 0x0064CDACU, 0x0064CDE4U, 0x0064CE58U, 0x0064CE80U, 0x0064CE88U, 0x0064CEACU,
};

u32 D_0070BA20[16] = {
    0x0064D228U, 0x0064D230U, 0x0064D544U, 0x0064D6E4U, 0x0064D710U, 0x0064D734U, 0x0064D92CU, 0x0064D950U,
    0x0064E008U, 0x0064E0B4U, 0x0064E108U, 0x0064E130U, 0x0064E18CU, 0x0064E1A4U, 0x0064E1B8U, 0x0064E1CCU,
};

u32 D_0070BA80[24] = {
    0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U,
    0x006501F0U, 0x006501F0U, 0x00650198U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U,
    0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501C0U, 0x00000000U, 0x00000000U,
};

u32 D_0070BC00[12] = {
    0x00664F64U, 0x00664F90U, 0x00665040U, 0x0066508CU, 0x0066508CU, 0x006650A8U, 0x00665158U, 0x0066519CU,
    0x0066519CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070BCF0[8] = {
    0x00671004U, 0x006711DCU, 0x00671244U, 0x00671280U, 0x006712E0U, 0x0067131CU, 0x00671360U, 0x006713A4U,
};

u32 D_0070BDD0[12] = {
    0x006775ACU, 0x006775E0U, 0x006776D0U, 0x00677704U, 0x00677784U, 0x006775ACU, 0x00677808U, 0x0067784CU,
    0x0067783CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070DBD0[8] = {
    0x006AC5CCU, 0x006AC6DCU, 0x006AC78CU, 0x006AC7B4U, 0x006AC79CU, 0x006AC7ACU, 0x00000000U, 0x00000000U,
};

u32 D_0070DC80[8] = {
    0x006AE55CU, 0x006AE640U, 0x006AE6F4U, 0x006AE71CU, 0x006AE7FCU, 0x006AE890U, 0x00000000U, 0x00000000U,
};

u32 D_0070DCA0[12] = {
    0x006B013CU, 0x006B013CU, 0x006B0194U, 0x006B014CU, 0x006B0164U, 0x006B01ECU, 0x006B0208U, 0x006B0228U,
    0x006B0220U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070DCD0[12] = {
    0x006AFFBCU, 0x006AFFE0U, 0x006B0280U, 0x006B075CU, 0x006B07ACU, 0x006B080CU, 0x006B0830U, 0x006B08D0U,
    0x006B08DCU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070DD00[12] = {
    0x006B0E18U, 0x006B0E18U, 0x006B0E68U, 0x006B0E28U, 0x006B0E40U, 0x006B0F18U, 0x006B0F34U, 0x006B0FFCU,
    0x006B0F4CU, 0x006B0F78U, 0x006B0FD4U, 0x00000000U,
};

u32 D_0070DD30[12] = {
    0x006B0AE8U, 0x006B0B44U, 0x006B1060U, 0x006B130CU, 0x006B1360U, 0x006B13A8U, 0x006B13C8U, 0x006B1514U,
    0x006B1528U, 0x006B1724U, 0x006B1A90U, 0x00000000U,
};

u32 D_0070E020[8] = {
    0x006BF2C8U, 0x006BF3B0U, 0x006BF400U, 0x006BF4F8U, 0x006BF598U, 0x006BF638U, 0x006BF654U, 0x006BF698U,
};

u32 D_0070E060[8] = {
    0x006C36B0U, 0x006C35E0U, 0x006C3588U, 0x006C3588U, 0x006C3588U, 0x006C35C4U, 0x006C35C4U, 0x00000000U,
};

u32 D_0070E080[8] = {
    0x006C5CF8U, 0x006C5D6CU, 0x006C5DF0U, 0x006C5E98U, 0x006C5DF0U, 0x006C5E98U, 0x006C5F40U, 0x006C5CF8U,
};

u32 D_0070E0A0[8] = {
    0x006C7820U, 0x006C78ECU, 0x006C7958U, 0x006C79C8U, 0x006C7A04U, 0x006C7A24U, 0x006C7A44U, 0x00000000U,
};

u32 D_0070E0D0[12] = {
    0x006C7BD4U, 0x006C7D64U, 0x006C81F4U, 0x006C7DCCU, 0x006C7FB4U, 0x006C80B4U, 0x006C81ACU, 0x006C82C4U,
    0x006C81E0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070E140[8] = {
    0x006C95D8U, 0x006C9660U, 0x006C96FCU, 0x006C9720U, 0x006C9744U, 0x006C9828U, 0x006C9844U, 0x006C9844U,
};

u32 D_0070E160[12] = {
    0x006C9CDCU, 0x006CA0ECU, 0x006CA458U, 0x006CA478U, 0x006CA4E0U, 0x006CA514U, 0x006CA540U, 0x006CA734U,
    0x006CA7A0U, 0x006CA800U, 0x006CA800U, 0x00000000U,
};

u32 D_0070E190[16] = {
    0x006CAA3CU, 0x006CAB1CU, 0x006CB400U, 0x006CAB54U, 0x006CAD2CU, 0x006CAD4CU, 0x006CAFC4U, 0x006CAFE8U,
    0x006CB030U, 0x006CB074U, 0x006CB150U, 0x006CB1C0U, 0x006CB1F4U, 0x006CB2BCU, 0x006CB36CU, 0x00000000U,
};

u32 D_0070E1D0[12] = {
    0x006CB4BCU, 0x006CB534U, 0x006CB9FCU, 0x006CB548U, 0x006CB9FCU, 0x006CB570U, 0x006CB758U, 0x006CB7ACU,
    0x006CB7F4U, 0x006CB840U, 0x006CB9BCU, 0x00000000U,
};

u32 D_0070E200[8] = {
    0x006CBB50U, 0x006CBC14U, 0x006CBC40U, 0x006CBC9CU, 0x006CBD1CU, 0x006CBD64U, 0x006CBDA8U, 0x006CBDD8U,
};
