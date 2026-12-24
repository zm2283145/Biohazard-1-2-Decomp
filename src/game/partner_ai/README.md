# Partner ai

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **partner ai**

**This folder:** The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking.

Built into SINGLE.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [aiming_and_keeping_distance.c](aiming_and_keeping_distance.c)

| Function | What it does |
|---|---|
| `dispatch_single_control_primitive_by_id` | Runs step k of the table at 0x839CA0 |
| `poll_navigation_status` | Looks for the way on (advance_single_actor_navigation into unk105A): 3 when there is none; 4 when, waiting (unkFF6 3-5), the place it heads for is a room link; ... |
| `AngleRad` |  |
| `run_action3_behavior_dispatch` | The moving step: runs the table entry for the thinking step's next state (unk103B), then ends it (flag 4) |
| `control_primitive0_stub` | Not done |
| `hold_control_400_until_state_change` | Sub-step: holds button 0x400 until action 0x80, then until the second action step or a weapon without flag 2 |
| `wait_single_actor_dynamic_state_zero` | Sub-step: waits for action 0 |
| `sequence_control_prepare_repeat` | Sub-step: table entries 1, then 2 unk1042 times, then 3 |
| `approach_target_until_near` | Sub-step: walks up to the watched character (backing off when it is behind); 2 when it is within reach |
| `sequence_approach_and_control` | Sub-step: table entry 5 (2: give up the whole step), entry 1, entry 2 unk1042 times, entry 3 |
| `sequence_timed_control_repeat` | Sub-step: entry 1, hold the aim until in reach (single_target_within_descriptor_reach) or the time limit (unk1046) ends, entry 2 unk1042 times, entry 3 |
| `reason3_behavior_stub` | Not done |
| `move_single_actor_away_from_target` | Sub-step: runs away from the watched thing while it is within 1000 |
| `reason3_behavior2_complete` | Nothing to do: done |
| `reason3_behavior3_complete` | Nothing to do: done |
| `reason3_behavior4_complete` | Nothing to do: done |
| `single_reason_two_behavior_pending_stub` | Not done |
| `reason2_behavior1_arrival_thunk` | wait_within_waypoint_radius |
| `wait_within_waypoint_radius` | Sub-step: until within 50 of unk101C |
| `dispatch_reason2_behavior` | Runs entry k of the table at 0x839CC0 |
| `dispatch_reason3_behavior` | Runs entry k of the table at 0x839CF0 |
| `single_actor_special_reason_or_slot_flag` | 1 for type other than 0, or with nothing in hand while the next state is 6 |

### [choosing_a_goal.c](choosing_a_goal.c)

| Function | What it does |
|---|---|
| `HelpChanceRow` | The row of the chance table D_007F1EB0 for how the player needs help: the dying row for 1, else the other |
| `reevaluate_goal_from_weights` | The partner picks what to think about (set_single_actor_goal_and_clear_nested_state_candidate's step) when it may: the urgent cases first, then its strongest ... |
| `test_single_actor_goal_interruption_mask` | Whether something in `mask` happened that should stop the partner's thinking step (0: it is busy and can't be stopped) |
| `dispatch_goal_with_reentry` | A partner's thinking: its steps until one says stop |
| `dispatch_single_actor_off_room_action` | The partner's moves for this frame (unk105B set) |
| `dispatch_actor_action_unless_paused` | The partner's moves for this frame |
| `update_single_actor_observations_goal_and_action_candidate` | A partner's frame: its controls cleared, then (unless paused or held) its AI drives them |
| `func_00822520` | A partner's look at the scene each frame (File 2's version of func_00822520: it adds reaction 18 and 19, a third queued reminder and more timers, and passes ... |
| `reset_single_actor_ai_session_state_candidate` | A partner's AI from the start (players that are partners only) |
| `select_single_actor_weight_profile_candidate` | Its mode (one of 0x14) |
| `set_single_actor_goal_and_clear_nested_state_candidate` | Sets the partner's goal to v and clears its thinking-step state and timers; the old goal is kept in unkFF6 when v is 0 |
| `set_single_actor_action_and_clear_substates` |  |
| `clear_single_actor_action_substates` |  |
| `test_single_actor_busy_state` | Whether the partner is busy (in an action outside the free ones, held, or 0xBA0 & 0x200) |
| `publish_single_actor_control_byte` |  |
| `single_actor_goal_support_no_op` | Empty |
| `test_other_single_actor_busy_state` | 1 while the other character is in one of the listed actions or states (unk54F, status bits) |
| `single_actor_goal_six_reset_adapter` | Thinking step: back to step 0 |
| `single_actor_goal_zero_returns_zero` | Not done |
| `single_actor_dynamic_state_busy` | 1 in actions above 5, with flags 0x30000 or status 0x200 |

### [choosing_a_goal_f2.c](choosing_a_goal_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `reset_partner_ai` | Starts a computer partner over: its AI's fields, the timers (random, half at 30 frames a second) and mode 0 |
| `func_007E97D0` | (File 2's 0x10D8-0x10F3; object.h has no fields there.) |
| `set_players_area_mode` | Gives the three players the area's mode (D_008391A0) |
| `update_partner_frame` | A partner's frame: its controls cleared, then (unless paused or held) its AI drives them (File 2's copy of ... |
| `run_partner_step_0b` | The partner's thinking step 0xB: waits for unkFF8 to clear, then picks by 0xCBE |

### [danger_f1.c](danger_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Players_UpdateDanger` | Each frame, for every player: notes whether its ad-lib changed, keeps last frame's motion, health level and virus level, and sets its danger flag from the ... |

### [danger_f2.c](danger_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Players_UpdateDanger` | Each frame, for every player: notes whether its ad-lib changed, keeps last frame's motion, health level and virus level, and sets its two danger flags |

### [fighting_plans.c](fighting_plans.c)

| Function | What it does |
|---|---|
| `select_single_reference_state_five_task` |  |
| `single_actor_ready_for_policy_action_candidate` | 0 in actions 0x1A, 0xA, 0x27, 6, 0x31 or with flag 0x10000; 1 when poisoned (8), in action 0x3B, when unk1080 is 1, unk108A is set or status 0x200; else 0 ... |
| `evaluate_single_policy_interruption_mask` | Whether any of the conditions mask asks about holds, so the partner's step should stop; 1 too when it watches no character |
| `select_flag_policy_task` | Picks the partner's next step by its character's odds, when the character it watches allows it |
| `select_vertical_fallback_task` | Unless it holds a loaded weapon that needs loading and the watched character is within reach: when the partner stands more than 50 above that character, ... |
| `run_single_actor_target_policy_cycle` | Moving step: in our room, goes to the nearest enemy-watching place (choose_weighted_admitted_room_node), draws (movement 0xE), then picks the thinking step ... |
| `run_policy_cat0_bucket0` | As run_policy_cat0_bucket1, but by the weapon in hand (unkCA8): step 0xC8 unless it is one of the weapons flagged 0x10 whose item still has some left |
| `run_policy_cat0_bucket1` | Thinking step: idle until something starts it; when free and empty handed, step 0xC8 |
| `run_policy_cat0_bucket2` | The same as run_policy_cat0_bucket1 |
| `run_policy_cat1_bucket0` | Thinking step: idle (select_policy_task_random mode 1), then the sub-steps by state |
| `run_policy_cat1_bucket1` | The same with another state 0x32 |
| `run_policy_cat1_random` | The same, timed: states 0x32/0x96/0xA0 pick 0x33 or 0x34 at random |
| `run_policy_fallback_bucket3` | Thinking step: timed; goes straight to step 0xC8 when select_single_reference_state_five_task lets it |
| `run_policy_cat2_bucket1` | Thinking step: when Enemy_IsInterestedInPlayerTarget lets it at the watched character, step 0xC8 |
| `run_policy_cat3_bucket0` | Thinking step: idle (mode 0), state 0x32 by run_nested_random_cond12_16 |
| `run_policy_cat5_bucket0` | Thinking step: idle (mode 0), the attack states by run_nested_target_relation_conds |
| `run_policy_cat5_bucket1` | The same as run_policy_cat5_bucket0 |
| `run_policy_cat5_bucket2` | Thinking step: timed; picks the attack state by unk104C[4], reach and chance |
| `run_policy_cat6_bucket0` | Thinking step: idle, else select_vertical_fallback_task; the attack states by run_nested_desc_random_tasks |
| `run_policy_cat6_bucket1` | The same with run_nested_desc_random_tasks_alt |
| `run_policy_cat6_bucket2` | run_policy_cat6_bucket0, timed |
| `snapshot_single_actor_policy_item_status` | Clears the step's flags (1 with an item in hand) and keeps get_item_priority_no_actor of it |
| `mark_policy_target_changed` | Sets flag 2 when the watched thing isn't the one it chose (unk106E) |
| `score_single_actor_policy_status` | The partner's score: by Player_GetHealthLevel and Player_GetVirusLevel, its status bits 1 and 2 and the item in hand |
| `bucket_policy_score` | Which of the character's three thresholds n reaches (3, 0, 1; else 2) |
| `goal5_target_policy_adapter` | Moving step 0x82C8C0 |
| `policy_cat2_bucket0_thunk` | Thinking step 0x82D030 |
| `policy_cat2_bucket2_thunk` | Thinking step 0x82D350 |
| `policy_cat3_bucket1_thunk` | Thinking step 0x82D860 |
| `policy_cat3_bucket2_thunk` | The same |
| `policy_cat4_bucket0_thunk` | Thinking step 0x82D030 |
| `policy_cat4_bucket1_thunk` | Thinking step 0x82D690 |
| `policy_cat4_bucket2_thunk` | Thinking step 0x82D850 |

### [fighting_plans_f2.c](fighting_plans_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `mark_partner_watching_other` | Flags the partner (unk1048 & 2) when its watched character isn't the enemy unk106E names |
| `func_007E3A20` | Without a target (0x106E) and with find_nearest_kind7_zone at its place: half the time |
| `ZoneAtHeight` | Whether height y is within zone z (200 under it at most) |
| `find_nearest_kind7_zone` | The nearest on kind 7 zone of id 4 at pos's height (within 10000); pos moves to its centre |

### [fighting_steps.c](fighting_steps.c)

| Function | What it does |
|---|---|
| `run_nested_cond13_0feee004` | Thinking step 0xD (0x12C frames, 0x258 on normal) |
| `run_nested_cond22_0efbd004` | Thinking step 0x16 |
| `run_nested_alt_task2_random` | Thinking step 2 (as step 1) |
| `run_nested_alt_task1_random` | Thinking step 1 |
| `single_policy_optional_gate_always_false` | A step that never finishes |
| `dispatch_single_policy_condition_by_id` | Runs step k of the table at 0x839C10 |
| `dispatch_alt_task_with_status` | Runs step k of the table at 0x839C70; with flag 0x10, sets status bit 0x2000000 first |
| `start_single_actor_action_three_behavior` | Ends the current step: clears flag 4, keeps v, and switches to step 3 |
| `run_nested_cond1_0ef01004` | Thinking step 1 (needs single_target_within_descriptor_reach first, else step 2 for 200 frames) |
| `run_nested_cond2_0ef3d004` | Thinking step 2 (needs single_target_within_descriptor_reach first, else step 2 for 200 frames) |
| `run_nested_cond6_0efbd004` | Thinking step 0x6: needs single_target_within_descriptor_reach (else step 2 for 200 frames); then on to its second stage |
| `run_nested_cond6_0ef3d004` | Thinking step 0x6: needs single_target_within_descriptor_reach (else step 2 for 200 frames); then on to its second stage |
| `run_nested_cond6_0efff004` | Thinking step 0x6: needs single_target_within_descriptor_reach (else step 2 for 200 frames); then on to its second stage |
| `run_nested_cond10_0ef31004` | Thinking step 0xa |
| `run_nested_cond10_0ef31004_alt` | Thinking step 0xa: set up, then once set up (stage 1) looks for its chance |
| `run_nested_cond21_0ef0d004` | Thinking step 0x15: set up, then once set up (stage 1) looks for its chance |
| `run_nested_cond10_0ef31004_alt2` | Thinking step 0xa: set up, then once set up (stage 1) looks for its chance |
| `run_nested_desc_cond3_1` | Thinking step 3: set up, then stage 1 (a weapon that needs loading, flag 0x10) or 2 |
| `run_nested_random_cond12_16` | Thinking step 0x10: when waiting (unkFF6 3 or 4) stage 1 half the time, stage 2 30%, else step 4 for 160 frames; otherwise stage 3 |
| `run_nested_target_relation_conds` | Attack step: picks sub-step 1-4 by reach, the watched character and unk104C[4]; 1 when done |
| `run_nested_desc_random_tasks` | Attack step: picks sub-step 1-5 by the weapon (flag 0x10), unk104C[4] and chance; 1 when done |
| `run_nested_desc_random_tasks_alt` | The same with other odds |
| `single_task_step_immediate_complete` | Nothing to do: done |
| `task_step_action4_1_or_5_units` | Sub-step: one attack (five with a weapon of flag 8) through step 4 |
| `task_step_action4_random_units` | The same with one to three attacks (times five with flag 8) |
| `task_step_action4_3_or_15_units` | The same with three |
| `task_step_action4_target_units` | Sub-step: attacks the watched thing 0x14 times (enemy type 0x2B with def 0), else 0x100 |
| `single_task_step_route_request_mode_two` | Sub-step: send_partner_near_enemy kind 2 (when it takes over: step 2 for 200 frames), then wait for poll_navigation_status |
| `eft01_set` | The same with the caller's kind |
| `single_task_step_route_mode_zero_thunk` | eft01_set kind 0 |
| `single_task_step_route_mode_one_thunk` | eft01_set kind 1 |
| `Partner_FightStepKind2` | eft01_set kind 2 |
| `single_task_step_request_823040_and_wait` | Sub-step: start_route_to_unvisited_link, then wait for poll_navigation_status |
| `task_step_reference_target_action6` | Sub-step: watch the nearest thing and attack it (step 6) once, or five times with flag 8 |
| `task_step_action4_1_or_5_units_alt` | Sub-step: one attack (five with flag 8) through step 4 |
| `task_step_active_target_action6` | The same on the thing already watched, while it is there |
| `task_step_route_request_mode3` | single_task_step_route_request_mode_two with kind 3 |
| `task_step_route_mode5_thunk_a` | eft01_set kind 5 |
| `task_step_route_mode5_thunk_b` | eft01_set kind 5 |
| `single_task_step_route_mode_six_thunk` | eft01_set kind 6 |
| `task_step_active_random_action6` | Sub-step: one to three attacks (times five with flag 8) on the watched thing (step 6) |
| `task_step_active_target_action5` | Sub-step: step 5 on the watched thing, until its sub-step ends (flag 4) |
| `task_step_action7_random_repeat` | Sub-step: one to three shots (times five with flag 8) through step 7, with a time limit by the room |
| `single_alternate_task_immediate_complete` | Nothing to do: done |
| `alt_task_resume_waypoint_a` | Sub-step: moving step 2 until poll_navigation_status gives a result |
| `alt_task_resume_waypoint_b` | The same |
| `alt_task_resume_waypoint_c` | The same |

### [finding_the_way.c](finding_the_way.c)

| Function | What it does |
|---|---|
| `collect_sorted_room_links` | The links out of room id's variant that obj can take and a way reaches (dispatch_single_room_route_policy, from place to the link's place, or back with ... |
| `collect_sorted_room_link_bytes` | collect_sorted_room_links with the listed indices kept as bytes |
| `select_actor_room_route` | The partner's next two places (and points) toward unk100D in room `room` (another room: select_single_cross_room_route) |
| `select_single_cross_room_route` | The partner's way from place `from` of room id to place `to` of another room: through a link of id's that leads into room and is a link's pair there, else ... |
| `find_link_route_via_adjacency` | The way from link from's room on to link to: a link out of it that obj can take whose other end is to, or else, through links the table joins to `to` ... |
| `dispatch_single_room_route_policy` | The way from place `from` to place `to` of room id (mode 0, 1 or 2 picks the search): the next places and their points; \*link gets the room link at `to` the ... |
| `find_single_cross_room_link_by_triplet` | The room link at place `place` of room/variant, or NULL |
| `find_admitted_single_cross_room_link` | The room link at place `place` of room/variant that obj can take (admit_single_cross_room_link_condition), or NULL |
| `admit_single_cross_room_link_condition` |  |
| `follow_first_ranked_room_route_recursive` |  |
| `select_lowest_bounded_cost_room_route` | Search 3 for the shortest way from `from` to `to`: each place `from` leads to, then search_neighbor_room_costs on |
| `search_neighbor_room_costs` | The search's walk from place at toward to (four links a place): the length of the shortest way found (10000: none), its first step in \*next at depth 1 |
| `select_room_route_from_four_rankeds` |  |
| `follow_ranked_room_route` | The depth-first part of search 1: from place `at` on to `to`; \*next gets the second step (at depth 1), \*dist adds up |
| `select_room_route_from_first_ranked` | Search 1 for the way from `from` to `to`: the first route step, then follow_ranked_room_route on |
| `BitOf` | Bit b of w |
| `resolve_actor_applicable_room_condition` | Switch n of room id if it concerns the partner (kind 1: by who), else -1 |
| `admit_single_room_condition_record` | Whether switch n of room id lets the partner through |
| `admit_single_room_node_edge` | Whether the partner may go from place `from` to `to` (-1: just whether it may leave `from`) in room id: the way's kind, its conditions, and the place's switch |
| `get_single_actor_cross_room_visit_mask` | Player n's buffer |
| `clear_link_visits_and_occupancy` | Clears player n's buffer and its bit in every room's places |
| `get_single_cross_room_adjacency_byte` | A player's byte for link i (the link buffers) |

### [following_and_waiting.c](following_and_waiting.c)

| Function | What it does |
|---|---|
| `roll_random_counter_times_30` | A random wait: 1-hi (at least lo) half-seconds, in frames |
| `run_reference_state_goal` | Thinking step following the first player, by unkFFF as maintain_reference_interaction by unk100B: walks to it (to select_position_node_query_mode's place when ... |
| `run_flag8_reference_nav_goal` | The partner's step to the player's place: every 90 frames counts unkFFC[1] up (Partner_QueueAdLib 4 once it has), starts toward the player's nearest place when ... |
| `func_00823FF0` | Thinking step: go to a place (0: pick and set off, 1: on the way, 2: wait there) |
| `run_reference_offset_follow_goal` | @bug: mask is not set when unk1000[0] has just run out; test_single_actor_goal_interruption_mask gets what the register held |
| `run_room_wander_follow_goal` | The partner's step to the player: starts for a place in its own room, or for the player's nearest place from another room; walks there, giving up when the ... |
| `maintain_reference_interaction` | Following step toward the first player, by unk100B: 0 (and others) while the status 8 holds, 1 while that player is in action 0x30 with flag 0x1000000, 2 while ... |
| `run_single_actor_timed_local_wander_goal` | Thinking step: wait, walk to another of the room's places (not unk100C), and repeat until the step's time (unk1000[1]) is used up or something calls for ... |
| `turn_actor_toward_reference_actor` | While in our room (not action 0x3B): turns until it faces away enough from player 0 |
| `run_state3b_reaction_goal` | Thinking step while down (action 0x3B): every 180 frames (first after 10) Partner_QueueAdLib 2, then 3 |

### [following_and_waiting_f2.c](following_and_waiting_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `run_partner_go_to_place_step` | The thinking step towards the place it stands at: heads there, waits near it, and ends when evaluate_single_policy_interruption_mask allows |
| `run_partner_beside_lead_step` | The partner's step beside the lead: while what the lead does matches unkFFC[3], goes to him, remarks on arriving and waits there up to 300 frames |

### [going_to_other_rooms.c](going_to_other_rooms.c)

| Function | What it does |
|---|---|
| `refresh_single_actor_active_room_transition_candidate` | A partner entering (in our scenario's room) or leaving the room; mode 1 also resets its AI (func_006CCDA0) |
| `advance_off_room_waypoint_timer` | The moving step: waits the move's frames (estimate_actor_travel_units) out, arrives on unk101C's point at unk100E, and for a door (unk1054 4, 5, 8, 9, 11, 12) ... |
| `synthesize_off_room_state_code` | Sets the action that goes with moving step 2 (by unk1054's low byte) |
| `RandBelow` | A random number below n (0 when n is) |
| `start_route_to_unvisited_link` | Asks collect_sorted_room_link_bytes for a way from the nearest place; moves to the link it gives (1: no way) |
| `lookup_policy_value` | The value in column col for (a, b) under key; 0 when there is none |
| `classify_single_node_reverse_edge_action` | What the way into place of room is: 4, 5, 8, 9 or 11 from the ways of the places it leads to, else by its switch; -1 when nothing |
| `query_or_execute_single_cross_room_action_candidate` | Takes the way from the partner's place by what it is (classify_single_node_reverse_edge_action: 4 and 5 doors, 8 and 9 passages, 11 a pair of places): how 1 ... |

### [helping_the_player.c](helping_the_player.c)

| Function | What it does |
|---|---|
| `run_reference_item_goal` | The partner's step bringing the player an item (player's unk54F 0x15): walks within 80 of it, hands over unk1090 when the place admit_single_inventory_item ... |
| `run_owned_item_reference_goal` | Thinking step bringing the player the item unk108C: within 80 of it, holds it out (movement 9), giving up after 0x96 frames or when the player, the room or the ... |
| `request_reference_facing_669340` | Fetching step: (0) goes to the first player while it faces it, until Char_StartPickUp stops asking for item unk1090, (1) once the item's owner isn't that ... |
| `select_single_character_seven_item_for_other_actor_candidate` | Which item the partner obj (a medic, 7) would use on player: its own healing item (slot 0x1C, item 0x131) when the player is in danger with health under that ... |
| `request_reference_facing_669270` | Moving step: admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate (action 0x15) facing player 0 |
| `run_single_reference_request_6694c0` | Moving step: admit_target_actor_resource_use_set_turn_delta_and_apply_effect_candidate on player 0 (action 0x12) with Partner_QueueAdLib 0xC |
| `run_char_reference_item_goal` | The partner's step following the player: walks to it while it can (select_single_character_seven_item_for_other_actor_candidate), waits near it (within 80) for ... |

### [helping_the_player_f2.c](helping_the_player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `choose_partner_item_for_lead` | The item among slots the partner should pick for the lead: for characters 3 and 7 first by the lead's state (low health, status, the partner's status), then by ... |
| `pick_partner_item_for_request` | For a lead's request item (0x136, 0x137, 0x13A, 0x13C), picks the partner's item among its 0xF-0x12 (the one asked for first, an empty one at once) into \*out; ... |
| `run_partner_bring_item_step` | The partner's step bringing the lead his item (unk10AC): walks to him (and back to where he was), waits within 200, and hands over; gives up when the lead is ... |

### [partner_items_f2.c](partner_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Partner_ChooseCapsuleMedicine` | Which item the partner loads an empty capsule shooter with: the hemostat when the player bleeds, else the recovery medicine when the player's health is at or ... |

### [partner_zone_tables_f1.c](partner_zone_tables_f1.c)

**File 1 only.**

### [partner_zone_tables_f2.c](partner_zone_tables_f2.c)

**File 2 only.**

### [picking_up_items.c](picking_up_items.c)

| Function | What it does |
|---|---|
| `classify_item_capacity_or_combine` | Whether the partner can take item: 1 when it has room, 3 when character 6's extra slots have room, 4 when it combines with a carried item (stored in \*at), 2 ... |
| `plan_single_inventory_keep_or_replace` | With no room for item: which of the partner's items to give up for it |
| `Partner_TakeItem` | Takes item into a free slot (Char_AddItem), or character 6's extra slots; with none free first gives up one of its own it need not keep (the last usable one) |
| `classify_single_item_combine_or_consume` | Whether the partner wants item: for an item with flag 2, 2 (and \*at) when it has a stack of it that isn't full; for flag 4 (a cure), 1 when it helps what ails ... |
| `does_cure_help_partner` | 1 when a cure (item flag 4) helps what ails the partner (bleeding, status 1, the virus level, or health under its character's share) |
| `find_weapon_taking_ammo` | For ammunition (item flags 0xC02): when the weapon picked from what the partner holds takes it (Item_GetCombineKind 1, 7, 0xC or 0x16), 2 with the weapon in ... |
| `U16Val` |  |
| `acquire_or_replace_single_inventory_item` |  |
| `execute_single_inventory_admission_result_candidate` | The partner does what it picked up item for (how: 1 take it, 2 with at, 3, 4 ...), then the reservations go; single_inventory_refresh_main_thunk if it did |
| `select_item_partner_action` | Whether the partner should load the weapon in hand (the ammunition find_compatible_partner_id finds into at): with no enemy, or with few rounds left and its ... |
| `service_inventory_event_mask` | The partner's requests (inventoryEvents: 1..0x20), each taken once: 1 when one starts its thinking step (7, 8, 9 or 0x10); none while ... |
| `run_single_actor_goal_seven_action_four` | Thinking step 0 (idle): on first entry set_single_actor_action_and_clear_substates 4; when it isn't moving, service_inventory_event_mask on unk1096 (1 if that ... |
| `run_single_actor_goal_eight_action_five` | The same with set_single_actor_action_and_clear_substates 5 |
| `run_single_actor_goal_nine_action_six` | The same with set_single_actor_action_and_clear_substates 6 |
| `run_single_actor_request_669340` | Thinking step: (0) until Char_StartPickUp says no for item unk1090 (then step 0), and on to 1 at motion 9; (1) step 0 once out of motion 9; each frame ... |
| `run_single_off_room_request_824120` | Moving step: execute_single_inventory_admission_result_candidate with the found item, then step 0 |
| `select_nearby_unclaimed_room_record` | Looks for a free item of the room lying where the partner stands (within 50 across, from 20 above the item's height to 180 below it) and notes it with where it ... |
| `admit_single_inventory_item` | Whether the partner can take room item `item` (ours or free, in reach of Item_CanTake): classify_item_capacity_or_combine's result (2: then ... |
| `acquire_char6_extra_item` | The one with two hands for items (unkB98 6) takes item into its second set; its owner (if any) gives it up |
| `func_007E74C0` | What the partner does with its item when the player asks about it: 0 nothing, 1 it used or combined it itself, 2 it takes it in hand, 3 or 6 it combines it ... |

### [picking_up_items_f2.c](picking_up_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `pick_lowest_priority_item` | Of list's items 0x1A2-0x1A4, the one with the least get_single_inventory_priority_byte; -1 without |
| `pick_lowest_priority_room_item` | Which of list's n room items with ids 0xF to 0x12 get_single_inventory_priority_byte rates lowest for obj (-1: none) |

### [places_and_zones.c](places_and_zones.c)

| Function | What it does |
|---|---|
| `find_clear_room_node_beyond_range` | Of room's places anyone may use within the watched enemy's danger distance `which` of obj, the nearest to pos that nothing hides from it (-1: none) |
| `room_node_has_action_twelve` | Whether place `place` of room id has a way of kind 12 |
| `positions_not_strictly_within_radius` | 0 when pos is within r of to |
| `find_region_object_for_actor` | The room's zone that resolve_actor_applicable_room_condition's choice n names (by unk3F, + 1); NULL if none |
| `find_region_for_actor_condition` | The same among zones[0..n) |
| `get_single_room_node_count` | How many places room id has |
| `choose_weighted_admitted_room_node` | A place of room `room` to go to (not `not`; with check 1 only ones find_single_cross_room_link_by_triplet allows) that the partner can reach, picked at random ... |
| `copy_single_room_node_xyz` | Place `place` of room id's: its point |
| `sort_nearest_active_room_nodes` | The nearest place of the room (for who, any when &lt; 0) to pos; with flags & 1 the nearest that test_nav_segment_collision says is free to reach |
| `find_group_zero_node_with_segment_filter` |  |
| `find_nearest_group_zero_room_node` |  |
| `test_nav_segment_collision` | Whether the way from `from` to `to` (10 up, `to` 20 up) is blocked by something other than the kinds a partner can pass (hit gets what it hit) |
| `estimate_actor_travel_units` | How many frames motion takes the partner from `from` to `to`, by its speed for the motion's row (rows 0-6 also by unkB9B); half as many while gOptionsHalfRate |
| `collect_actor_current_or_forward_regions` | collect_matching_region_objects at a point by the partner (by its action: where it stands, or ahead) |
| `collect_matching_region_objects` | The zones (on, and not unk3D) at pos (kind 0x85: at the partner; 0x80/0x81 within r) whose top is near pos's height, into out by priority (unk32); how many |
| `find_chained_action_twelve_neighbor` | The place after place's first way on, along its kind 12 way; -1 when there is none |
| `get_actor_destination_node` | The place the partner heads for: its own in this room, else the link's (unk10AA) |
| `copy_actor_destination_xyz` | That place's position |

Drafts that do not match the game yet: `select_position_node_query_mode`.

### [talking_f1.c](talking_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Partner_QueueAdLib` | Queues the ad-lib for a situation, by the chance (in 100) for the partner's character |

### [talking_f2.c](talking_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Partner_QueueAdLib` | Queues the ad-lib for a situation |

### [using_items.c](using_items.c)

| Function | What it does |
|---|---|
| `find_single_carried_item_id_by_type` | The item slot (in the character's four, 0xC84) holding item id; character 6 asks Char_FindItemSlot |
| `combine_inventory_pair` | Combines item slots a and b (Item_Combine): 2 used a up, 3 used b up (then dropped from the partner, ... |
| `flatten_single_actor_carried_item_ids` | File 2 clears the max slots first |
| `combine_preferred_pairs_and_stacks` | The partner tidies its items: refills each of D_0083A238's from D_0083A228's, then merges pairs of part-full stacks that combine (Item_GetCombineKind 3) |
| `service_inventory_combinations` | Combines the partner's items by preferred pair, by stack and by character (File 2 also reloads what it carries) |
| `use_status_recovery_items` | Request 2's second pass: the partner uses item 0x137 when bleeding, a cure when poisoned (0xBA0 & 1), item 0x138 or (unhurt otherwise and its health low) a ... |
| `use_percent_recovery_items` | Request 2's third pass: while its health is under its character's share, the partner uses healing items (0 from ... |
| `single_inventory_refresh_main_thunk` | Tidies the partner's items |
| `service_inventory_auto_actions` | Request 2: the partner looks over its items (four passes) |
| `run_single_actor_request_669040` | Thinking step: the same with Char_StartUseItem and motion 0x17, without apply_actor_steering_flags |
| `func_007DB970` | File 2: as run_single_actor_request_669040, for weapon 0x3F |
| `run_single_actor_request_6690e0` | Moving step: uses item unk1090 (action 0x1C), pressing button 0x10 once should_stop_item_partner_action agrees |
| `run_single_off_room_request_825940` | Moving step: takes unk1090 in hand, then step 0 |
| `run_single_off_room_request_825c40` | Moving step: apply_item_partner_operation with unk1090, then step 0 |
| `change_single_actor_current_item` | Takes item in hand: puts the old one back, makes the new one ours and loads its weapon |
| `should_stop_item_partner_action` | Whether to switch weapons: nothing usable in hand, or the enemy within the character's range |
| `apply_item_partner_operation` | apply_owned_resource_quantity_pair_operation_candidate of the item in hand with item; 3 also runs ... |
| `repeat_item_operation_bounded` | Runs func_00581A00 on the item in hand up to n times (2: the item is used up); 1 when it did anything |
| `combine_item_with_partner` | Combines item with at (apply_active_resource_pair_recipe_types_three_four_candidate; 2: its owner gives it up first); 1 when it did, noted in unkD92 |

Drafts that do not match the game yet: `combine_char_specific_items`.

### [using_items_f2.c](using_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `can_partner_use_item_entry` | Whether item entry e can be used here: not a kind with unk16 while unk28 is 0, nor entry 0x54 in stage 6 |
| `load_partner_carried_items` | For each of the four items on the partner (unkC84) other than the one in hand: loads the first of 0x101-0x105 its kind (0x18-0x1B) allows |
| `choose_partner_item_to_load` | The item the partner should load: choose_partner_item_for_lead's (while talk state 2) or the one of its own (below 0x190) with the most ... |
| `func_007EE0E0` | Of D_00725530's row, which of four columns is greatest for p's id (Char_FindItemSlot 0x19E on) |

### [walking.c](walking.c)

| Function | What it does |
|---|---|
| `advance_single_actor_navigation` | Each step of the partner's walk: on to the next place when it reaches the one it heads for (within 50, 100 when running); 1 when it has arrived, -1 when there ... |
| `refresh_single_actor_route_and_action` | The partner's next steps toward unk100D (select_actor_room_route), its place marked seen, and how it moves on the way (unk1056) |
| `set_single_actor_navigation_destination` | Sets the partner off to pos in room `room`: its target place and the first steps (-1: no way) |
| `dispatch_single_waypoint_action` | Moving step: unk1054 follows unk1056 (when the step's state allows, clearing it), then the movement it says |
| `run_waypoint_region_actions_3_4` | Thinking step: going through the zone obj->unk1054 >> 8 names (a door or the like): (0, 1) until derive_actor_steering_mode gets it there, (2) by what ... |
| `test_near_selected_waypoint_collision` | Whether something (of the kinds that can be opened or pushed) stands in the way to the next point, near enough (55) and check_yaw_opposite_heading says so |
| `derive_actor_steering_mode` | The heading the partner should take (unk1038): toward its next point (sw -1), or at the zone of switch sw (its own heading for kinds 0/1/2/6, else toward it); ... |
| `apply_actor_steering_flags` | Turns the partner's wanted heading (unk1038) into controller input for this frame, by steering mode how, then adds the buttons its action asks for |
| `steer_single_waypoint_default_action` | Movement 0: stop (or wait for the way) |
| `run_waypoint_actions_1_2_8_9` | A thinking step through a switch: walk to it (unk1054 >> 8), wait to reach the start, note a free switch zone in the way and turn to climb, then go |
| `single_actor_idle_action_noop` | An empty thinking step |
| `run_waypoint_condition_action_5` | Moving step: takes the zone of way unk1054's high byte and moves by it; gives up when there is none |
| `run_single_waypoint_actions_six_seven` | Moving step through a zone with action 0x27 (turning to face unk101C once in it) |
| `run_single_waypoint_action_ten` | Moving step through a zone, ending when the way is direct |
| `run_waypoint_actions_11_12` | Moving step through a zone |
| `run_single_waypoint_action_thirteen` | run_single_waypoint_actions_six_seven with action 0x31 |
| `clear_substates_and_snap_to_node` | Ends the moving step: clears its state and, unless flag 0x20, puts the partner at its place |
| `reset_single_actor_action_to_zero` | Back to moving step 0 |
| `relocate_single_actor_to_admitted_plain_node_candidate` | Sends the partner to the nearest other place without a switch that it can reach, and starts it walking there; not from a place whose own mark (unk3C) holds it |

### [weapons.c](weapons.c)

| Function | What it does |
|---|---|
| `select_policy_task_random` | Picks the next thinking step by the character's odds (the facing row when mode is 1 and the watched character looks our way): step 1 for 50 frames, or step 2 ... |
| `run_control_400_trigger_repeat` | The attack step (sub-step unk1008[2]): holds button 0x400, presses 0x800 when ready, then by what is in hand (classify_record_empty_state) 0x20 or 0x10, and ... |
| `single_target_within_descriptor_reach` | Whether the watched character (unk1068) is within reach: 100 for classify_record_empty_state's 1, else the weapon's reach (at least 200 for character kind ... |
| `classify_record_empty_state` | What the partner can do with the item in hand: 0 nothing in hand, or one with a count (unk24) left; else 1 for characters 0 and 3, 2 for the others |
| `select_single_empty_record_fallback_task` | When classify_record_empty_state gives 2: step 2 for 200 frames |
| `find_compatible_partner_id` | Which carried item reloads weapon w: the fullest ammunition that holds more than the weapon does, else the fullest box that combines with it; File 2 lets ... |
| `get_single_inventory_priority_byte` | How good the item in slot is to the partner in hand (lower better, 0xFF never): breakable ones by what's left of them, others by D_00839D50's tables of id and ... |
| `func_008356E0` | With its enemy out of D_0083A1F0's range: the best (get_single_inventory_priority_byte) of the partner's other weapons that can be loaded ... |
| `select_single_current_inventory_item` | The weapon the partner should hold (the best get_single_inventory_priority_byte ranks of the weapons it has, not 0x135 or 0x20) into \*item: 1 to change to it, ... |
| `get_single_item_signed_policy_score` | The bonus for the item in hand: by its class (ItemSlot_TestFlags 0xF000) and count; 5 with nothing |
| `get_item_priority_no_actor` | get_single_inventory_priority_byte's score of weapon item (0xFF: none or no weapon) |
| `sum_compatible_item_quantities` | The rounds the partner carries that go with item (Item_GetCombineKind 1 or 12) |
| `select_index_by_compat_priority` | The best weapon among items (not 0x135, 0x20): those with weapon flag 0x10 first; -1 when none |
| `select_single_mask_one_index_by_priority` | The best weapon among items (not 0x135, 0x20) by get_single_inventory_priority_byte; -1 when none |
| `select_mask4_index_by_priority` | The best of items with flag 4 by get_single_inventory_priority_byte; -1 when none |
| `select_single_nonempty_mask_c02_index` | The best loaded one of items with flags 0xC02 |
| `select_single_mask_218_index_by_priority` | The best of items with flags 0x218 |

Made by `tools/signs.py`.
