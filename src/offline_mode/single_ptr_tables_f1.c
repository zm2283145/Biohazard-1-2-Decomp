/* FILE 1 ONLY | offline mode > single_ptr_tables_f1.c */
/* SINGLE.BIN: initialized offline scenario UI and AI pointer tables. */
#include "common.h"
#include "src/offline_mode/single_ptr_tables_f1.h"

u32 D_00838800[12] = {
    0x00000000U, (u32)D_0084CF60, (u32)D_0084BF60, (u32)D_0084AF60, (u32)D_00849F60, (u32)D_00848F60,
    (u32)D_00847F60, (u32)D_00846F60, (u32)D_00845F60, (u32)D_00844F60, 0x00000000U, 0x00000000U,
};

u32 D_00838830[12] = {
    0x00000000U, (u32)D_00843F60, (u32)D_00842F60, (u32)D_00841F60, (u32)D_00840F60, (u32)D_0083FF60,
    (u32)D_0083EF60, (u32)D_0083DF60, (u32)D_0083CF60, (u32)D_0083BF60, 0x00000000U, 0x00000000U,
};

u32 D_008391A0[12] = {
    0x00000001U, (u32)D_00838D90, 0x00000002U, (u32)D_00838E40, 0x0000001CU, (u32)D_00838EE0, 0x00000023U,
    (u32)D_00838FA0, 0x00000029U, (u32)D_00839060, 0xFFFFFFFFU, 0x00000000U,
};

u32 D_00839240[16] = {
    (u32)single_actor_goal_zero_returns_zero, (u32)run_single_actor_timed_local_wander_goal,
    (u32)func_00823FF0, (u32)run_reference_offset_follow_goal, (u32)run_room_wander_follow_goal,
    (u32)goal5_target_policy_adapter, (u32)single_actor_goal_six_reset_adapter,
    (u32)run_single_actor_goal_seven_action_four, (u32)run_single_actor_goal_eight_action_five,
    (u32)run_single_actor_goal_nine_action_six, (u32)run_reference_state_goal, (u32)run_reference_item_goal,
    (u32)run_owned_item_reference_goal, (u32)run_flag8_reference_nav_goal, (u32)run_state3b_reaction_goal,
    (u32)run_char_reference_item_goal,
};

u32 D_00839460[12] = {
    (u32)single_actor_idle_action_noop, (u32)turn_actor_toward_reference_actor,
    (u32)dispatch_single_waypoint_action, (u32)run_action3_behavior_dispatch,
    (u32)run_single_actor_request_669340, (u32)run_single_actor_request_669040,
    (u32)run_single_actor_request_6690e0, (u32)maintain_reference_interaction,
    (u32)request_reference_facing_669340, (u32)request_reference_facing_669270,
    (u32)run_single_reference_request_6694c0, 0x00000000U,
};

u32 D_00839490[16] = {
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
    (u32)reset_single_actor_action_to_zero, 0x00000000U,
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
    (u32)select_single_mask_218_index_by_priority, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0083B370[16] = {
    0x00829768U, 0x00829768U, 0x00829768U, 0x00829768U, 0x00829758U, 0x00829758U, 0x00829768U, 0x00829768U,
    0x00829758U, 0x00829758U, 0x00829768U, 0x00829760U, 0x00829760U, 0x00829768U, 0x00000000U, 0x00000000U,
};

u32 D_0083B590[8] = {
    0x00832828U, 0x0083283CU, 0x00832854U, 0x00832828U, 0x00832830U, 0x00832848U, 0x00832860U, 0x00000000U,
};

u32 D_0083B5B0[8] = {
    0x00832804U, 0x00832804U, 0x00832804U, 0x00832950U, 0x00832804U, 0x00832804U, 0x00832804U, 0x00000000U,
};
