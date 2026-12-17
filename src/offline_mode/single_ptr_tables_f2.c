/* FILE 2 ONLY | offline mode > single_ptr_tables_f2.c */
/* SINGLE.BIN: initialized offline scenario UI and AI pointer tables. */
#include "common.h"
#include "src/offline_mode/single_ptr_tables_f2.h"

u32 D_00838800[12] = {
    0x00000000U, (u32)D_008043E0, (u32)D_008033E0, (u32)D_008023E0, (u32)D_008013E0, (u32)D_008003E0,
    (u32)D_007FF3E0, (u32)D_007FE3E0, (u32)D_007FD3E0, (u32)D_007FC3E0, 0x00000000U, 0x00000000U,
};

u32 D_00838830[12] = {
    0x00000000U, (u32)D_007FB3E0, (u32)D_007FA3E0, (u32)D_007F93E0, (u32)D_007F83E0, (u32)D_007F73E0,
    (u32)D_007F63E0, (u32)D_007F53E0, (u32)D_007F43E0, (u32)D_007F33E0, 0x00000000U, 0x00000000U,
};

u32 D_00839460[12] = {
    (u32)func_007DA6E0, (u32)turn_actor_toward_reference_actor, (u32)dispatch_single_waypoint_action,
    (u32)run_action3_behavior_dispatch, (u32)run_single_actor_request_669340,
    (u32)run_single_actor_request_669040, (u32)run_single_actor_request_6690e0,
    (u32)maintain_reference_interaction, (u32)request_reference_facing_669340,
    (u32)request_reference_facing_669270, (u32)run_single_reference_request_6694c0, (u32)func_007DB970,
};

u32 D_007EF1A0[16] = {
    (u32)steer_single_waypoint_default_action, (u32)run_waypoint_actions_1_2_8_9,
    (u32)run_waypoint_actions_1_2_8_9, (u32)run_waypoint_region_actions_3_4,
    (u32)run_waypoint_region_actions_3_4, (u32)run_waypoint_condition_action_5,
    (u32)run_single_waypoint_actions_six_seven, (u32)run_single_waypoint_actions_six_seven,
    (u32)run_waypoint_actions_1_2_8_9, (u32)run_waypoint_actions_1_2_8_9,
    (u32)run_single_waypoint_action_ten, (u32)run_waypoint_actions_11_12, (u32)run_waypoint_actions_11_12,
    (u32)run_single_waypoint_action_thirteen, 0x00000000U, 0x00000000U,
};

u32 D_008394D0[12] = {
    (u32)reset_single_actor_action_to_zero, (u32)reset_single_actor_action_to_zero,
    (u32)advance_off_room_waypoint_timer, (u32)reset_single_actor_action_to_zero,
    (u32)run_single_off_room_request_824120, (u32)run_single_off_room_request_825940,
    (u32)run_single_off_room_request_825c40, (u32)reset_single_actor_action_to_zero,
    (u32)reset_single_actor_action_to_zero, (u32)reset_single_actor_action_to_zero,
    (u32)reset_single_actor_action_to_zero, (u32)reset_single_actor_action_to_zero,
};

u32 D_00839BA0[28] = {
    (u32)run_policy_cat0_bucket0, (u32)run_policy_cat0_bucket1, (u32)run_policy_cat0_bucket2,
    (u32)run_policy_fallback_bucket3, (u32)run_policy_cat1_bucket0, (u32)run_policy_cat1_bucket1,
    (u32)run_policy_cat1_random, (u32)run_policy_fallback_bucket3, (u32)policy_cat2_bucket0_thunk,
    (u32)run_policy_cat2_bucket1, (u32)policy_cat2_bucket2_thunk, (u32)run_policy_fallback_bucket3,
    (u32)run_policy_cat3_bucket0, (u32)policy_cat3_bucket1_thunk, (u32)policy_cat3_bucket2_thunk,
    (u32)run_policy_fallback_bucket3, (u32)policy_cat4_bucket0_thunk, (u32)policy_cat4_bucket1_thunk,
    (u32)policy_cat4_bucket2_thunk, (u32)run_policy_fallback_bucket3, (u32)run_policy_cat5_bucket0,
    (u32)run_policy_cat5_bucket1, (u32)run_policy_cat5_bucket2, (u32)run_policy_fallback_bucket3,
    (u32)run_policy_cat6_bucket0, (u32)run_policy_cat6_bucket1, (u32)run_policy_cat6_bucket2,
    (u32)run_policy_fallback_bucket3,
};

u32 D_0083A1D0[8] = {
    (u32)select_index_by_compat_priority, (u32)select_single_mask_one_index_by_priority,
    (u32)select_mask4_index_by_priority, (u32)select_single_nonempty_mask_c02_index,
    (u32)pick_lowest_priority_item, (u32)select_single_mask_218_index_by_priority,
    (u32)pick_lowest_priority_room_item, 0x00000000U,
};

u32 D_008391A0[16] = {
    0x00000006U, (u32)D_007F1900, 0x0000000AU, (u32)D_007F1A70, 0x0000000FU, (u32)D_007F1B70, 0x00000014U,
    (u32)D_007F1C10, 0x0000001AU, (u32)D_007F1C40, 0x00000028U, (u32)D_007F1D60, 0xFFFFFFFFU, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_007F23C0[40] = {
    0x00000006U, (u32)D_007F1EC0, 0x00000005U, 0x0000000AU, (u32)D_007F2000, 0x00000003U, 0x0000000FU,
    (u32)D_007F20C0, 0x00000003U, 0x00000014U, (u32)D_007F2180, 0x00000001U, 0x0000001AU, (u32)D_007F21C0,
    0x00000004U, 0x00000028U, (u32)D_007F22C0, 0x00000004U, 0x00000015U, (u32)D_008055A0, 0x00000001U,
    0x00000016U, (u32)D_008055A0, 0x00000001U, 0x00000017U, (u32)D_008055A0, 0x00000001U, 0x0000001BU,
    (u32)D_008055A0, 0x00000001U, 0x0000001DU, (u32)D_008055A0, 0x00000001U, 0x0000001EU, (u32)D_008055A0,
    0x00000001U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00839240[40] = {
    (u32)single_actor_goal_zero_returns_zero, (u32)run_single_actor_timed_local_wander_goal,
    (u32)func_00823FF0, (u32)run_reference_offset_follow_goal, (u32)run_room_wander_follow_goal,
    (u32)goal5_target_policy_adapter, (u32)single_actor_goal_six_reset_adapter,
    (u32)run_single_actor_goal_seven_action_four, (u32)run_single_actor_goal_eight_action_five,
    (u32)run_single_actor_goal_nine_action_six, (u32)run_partner_beside_lead_step,
    (u32)run_reference_item_goal, (u32)run_partner_bring_item_step, (u32)run_flag8_reference_nav_goal,
    (u32)run_state3b_reaction_goal, (u32)run_char_reference_item_goal, (u32)run_partner_step_0b,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007F28F0[16] = {
    0x007D9708U, 0x007D9708U, 0x007D9708U, 0x007D9708U, 0x007D96F8U, 0x007D96F8U, 0x007D9708U, 0x007D9708U,
    0x007D96F8U, 0x007D96F8U, 0x007D9708U, 0x007D9700U, 0x007D9700U, 0x007D9708U, 0x00000000U, 0x00000000U,
};

u32 D_007F2B10[8] = {
    0x007E2CD8U, 0x007E2CECU, 0x007E2D04U, 0x007E2CD8U, 0x007E2CE0U, 0x007E2CF8U, 0x007E2D10U, 0x00000000U,
};

u32 D_007F2B30[8] = {
    0x007E2CB4U, 0x007E2CB4U, 0x007E2CB4U, 0x007E2E00U, 0x007E2CB4U, 0x007E2CB4U, 0x007E2CB4U, 0x007E2E40U,
};

u32 D_007F2B80[8] = {
    0x007EB194U, 0x007EB1A8U, 0x007EB1BCU, 0x007EB1D8U, 0x007EB1F8U, 0x007EB20CU, 0x007EB224U, 0x00000000U,
};
