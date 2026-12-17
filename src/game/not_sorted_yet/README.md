# Not sorted yet

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **not sorted yet**

**This folder:** Code whose place nobody has worked out yet.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [character_common_work.c](character_common_work.c)

| Function | What it does |
|---|---|
| `Char_StepCollSphere` | Keeps last frame's collision sphere (0x1AC), then moves it towards the one it is changing to (0xCB8) over the frames left in 0xCB2 |
| `enqueue_actor_tag1_with_class_and_locality_selected_tag0_or3_candidate` | Queues the character for this frame's later work, unless bit 2 of 0x54A or the game state's unk28 says not: request (1, 0) for an NPC or, online, another ... |
| `build_rotated_actor_displacement_candidate_0062CA30` | likely: Char_ApplyVelocity (high; it only does what the line above says) |
| `Char_UpdateMatrix` | The character's world matrix (at 0x50) from its angles and position, its facing (0xA8), and the frame's pushes (0xD8 in its own frame, 0xE4 in the world's) ... |
| `Char_UpdateHeldItem` | Uses the item in hand, as bit 31 of unkBA0 asked |
| `Char_IsInFrontOf` | Whether p's heading (how 0) or the direction to p (how 1) is within 90 degrees of o's heading |
| `Player_PutAwayHandItem` | Our own player puts the item in hand away: it is remembered in unkC7F, and item event 0x20 (unkD92) is raised |
| `Char_PickAimTarget` | Picks what to aim at: the nearest enemy within the weapon's range (its byte 0xA, times 100) |

Drafts that do not match the game yet: `Char_FindThingInView`.

### [func_005E30B0_f1.c](func_005E30B0_f1.c)

**File 1 only.**

### [hide_actor.c](hide_actor.c)

| Function | What it does |
|---|---|
| `initialize_actor_6d75d0_variant_three` | Hides the actor and its shadow, clears four of its bytes and takes its health |

### [linked_sequence_actor_f1.c](linked_sequence_actor_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `follow_linked_sequence_actor` | A linked sequence actor that follows the actor in unk24 |

### [not_sorted_yet.c](not_sorted_yet.c)

| Function | What it does |
|---|---|
| `S32Val` | i read through this goes second in first + i (as in the original) |
| `func_005426E0` | Moves an effect's parts one step of their program on, at the place its followed matrix gives; the frame count restarts when it runs out |
| `func_00542D00` | Runs the handler for the actor's action from jtbl_006D4F10 |
| `tick_effect_fade_after_delay` | Updates an effect, waits out its delay, then fades it out and frees it |
| `optional_handler_zero_stub_a` | Returns 0 |
| `optional_handler_zero_stub_b` | Returns 0 |
| `dispatch_optional_zero_stubs` | Runs the optional handler stub chosen by y (0: a, 1: b) when x is 0; both stubs do nothing and return 0 |
| `dispatch_actor_category_cleanup_candidate` | Before the motions advance: characters' and things' own step |
| `animation_event_crosses_frame_candidate_00543460` | Whether layer's motion passes frame in this step of speed (twice as fast when Options.unkC is 1), wrapping at the loop |
| `effect_family_noop` | Empty function |
| `update_periodic_sound_effect` | Update of an effect that follows the first live effect whose type matches D_0023A794[unk4]; while the target is below height 0x45D it plays sound 0x2E or 0x2F ... |
| `update_z_crossing_sound_effect` | Update of an effect that follows the first live effect whose type matches D_0023A798[unk4]; plays sound 0x72 at the target's world position when the target ... |
| `dispatch_work_class_callback_through` | Runs the callback for the actor's class: one table when the game is idle and the actor is flagged, another otherwise |
| `patch_selected_color_markup` | Rewrites the colour tags of a message so that the selected choice shows in one colour and the others in another |
| `instantiate_scene_render_program_work` | Sets up the light effect for room light i |
| `initialize_scene_texture_color_and_render_program_workers_candidate` | Starts the scene's texture, colour and render program workers |
| `initialize_scene_texture_frame_workers` | Creates a render work item for each texture animation record of the scene, and hooks up the texture of the first plain one |
| `instantiate_scene_global_color_program` | Creates a render work item for each global colour record of the scene and fills in its start values |
| `tick_scene_render_program_channels_atlas` |  |
| `func_00547F30` | Runs the handler for the actor's action from jtbl_006D53C8 |
| `func_005488B0` | Runs the handler for the actor's action from jtbl_006D5480 |
| `func_005488D0` | Starts the thing hidden in action 1, shrinks its value at 0xA8 by its number, seeds its random value and runs its first step |
| `enter_actor_action_one_d7` | Puts the actor in action 1, substate 0xD7 and starts its random counters |
| `tick_actor_cdd_metric_and_enter_d8` | Counts down a vibration timer and puts the actor in action 1, substate 0xD8 when its metric changes; returns 0 |
| `tick_actor_cdd_metric_and_enter_d9` | Counts down a vibration timer and, once the metric has run out and a flag is set, clears a player flag and puts the actor in substate 0xD9; returns 0 |
| `func_0054E960` | Returns 0 |
| `func_0054E970` | Returns 0 |
| `func_0054E980` | Returns 0 |
| `actor_motion02fe_phase_sequence` | As play_action2a_descriptor709268, for action 0x25 and the motion D_006D54C0 |
| `update_camera_adjusted_effect` | Update of an effect that samples its parts and shifts each one shown by 15 relative to the camera until its time (unkE, down by 2 a frame) is below 0, then ... |
| `actor_action_two_default_zero_stub` | Returns 0 |
| `allow_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f` | Tells whether the actor may break off its action: when it is idle in a zone, or when a control in mask 0xB3F is pressed and its policy allows it |
| `enter_resource_state_one_on_low_control_bits_else_run_policy_but_return_zero` | Puts the actor in action 2, substate 1 when its resource and a control bit allow it (returns 1), else applies the control policy and returns 0 |
| `allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f` | Tells whether the actor may break off its action: when it is idle in a zone, or when a control in mask 0xB3F is pressed and its policy allows it |
| `check_inventory_content_198_and_remove_inactive_first_match` | Returns 1 when the actor holds item 0x198 in an active slot; takes an inactive copy out of its inventory |
| `func_0055F560` | Runs the handler for the actor's action from jtbl_006D5BD8 |
| `compare_four_task_digit_bytes_against_code` | Tells whether four digit bytes of a task match the given four-digit code |
| `display_at_most_two_indexed_resource` |  |
| `str_play_vol` | Shows vol lines of the text table ch, for file frames, with priority 0 |
| `enable_sliding_contact_flag` | Counts down the actor's wait, then moves it to its next substate with the sliding contact flag set; until then slides it |
| `begin_positive_x_return_after_pause` | Counts down a pause, then starts the actor's return along positive x with a sound and a 480-frame timer |
| `advance_positive_x_return_and_snap` | Moves the actor along x and, when it reaches its limit, snaps it to its home position and ends the move |
| `write_record40_and_optionally_send_type39_event_candidate` | Sets byte 0x40 of an enemy set and, in an online session, sends it to the other players as message 0x39; online a set whose unk2B is 1 stays as it is |
| `write_record39_and_optionally_send` | Sets byte 0x39 of an enemy set the same way, with message 0x34 |
| `write_record2a_and_optionally_send` | Sets byte 0x2A of an enemy set the same way, with message 0x32 |
| `dispatch_guest_callback_category` | Runs the callback for the actor's class: one table when the game is idle and the actor is flagged, another otherwise |
| `compare_four_task_digit_bytes_code` | Tells whether four digit bytes of a task match the given four-digit code |
| `set_flag28_only_for_scenario23` | Sets event flag 0x28 when the scenario is 0x23 and the room is 0x20 |
| `consume_inventory_content34C2` | Job: destroys the first item 0x34C2 its player carries and ends |
| `clear_flag60_for_record_owner` | Job: clears the player flag args[0] for the job's player and ends |
| `set_flag60_for_record_owner` | Job: sets the player flag args[0] for the job's player and ends |
| `dispatch_ce_three_motion_indexed_surface` | NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c |
| `dispatch_ce_nine_motion_indexed_surface` | The same for another item's motions |
| `install_camera_chunk_channels` | Starts a message's camera cut from a chunk: each channel in an entry's mask (the first one set) gets the entry's keys, and the cut ends at the last time of ... |
| `collision_proxy_type_ten_empty_original` | Empty function |
| `collision_proxy_request_class_zero_actor` | For a collision proxy of a locally controlled class 0 actor, queues the actor's callback record and stores the proxy's value |
| `set_three_model_instance_scale_fields` | Sets the three floats at 4 of o's model's D_004BEEF0 entry |
| `create_delayed_sample_effect` | Creates the effect of resource 1 at pos, following a copy of the matrix when one is given, with a variant number, and starts its parts |
| `Eff_SpawnPlayerHitByFloor` | Builds a basis or look-at matrix for a player owner's contact hit and spawns its floor-dependent hit effect |
| `Eff_StepSpinShrinkFade` | Counts down a particle's delay, then jitters its base position, randomizes its spin, and starts it |
| `Char_LerpBreathNodes` | Interpolates chest breath bone y-offsets 24 and 26 toward, at, or back from the first keyframe over breathTimer |
| `Eff_SpawnAtItemSlotOffset` | Spawns effect resId at room item slot's table offset rotated into world space |
| `Job_InitFourTargetPoses` | Sets one of four fixed stand positions, headings, and walk radii from job args[0] (0x30..0x34) once |

### [not_sorted_yet_f1.c](not_sorted_yet_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00550220` |  |
| `compute_category_and_distance_scaled_contact_value_candidate` | Works out the damage value of a hit `rec` from `attacker` on `victim` (scaled by `scale`) and the class of reaction it asks for (0 to 2, written to ... |
| `DoorZone_TouchPrompt` | Hands the one standing in a door's trigger zone the door's motion and direction; our own character also marks the door as seen and notes the room it is going to |
| `update_actor_record_state_and_optional_type33_payload_candidate` | Records a change to an enemy's set entry (its new room, and for kind 0x33 the position it was last at) in the shared message buffer and publishes it; only in ... |
| `tick_bound_model_slot_rounded_yaw_task_and_commit_pose_candidate` |  |
| `tick_bound_model_slot_selected_vertical_curve_task_and_commit_candidate` |  |
| `tick_bound_model_slot_fixed_vertical_curve_with_audio_aa_candidate` |  |
| `tick_bound_model_slot_radian_yaw_curve_with_scene_flag_candidate` |  |
| `reflect_entity_yaw_across_horizontal_axis_derived_from_vector_candidate` |  |
| `send_type33_record_position_event_and_refresh_linked_entity_candidate` | Moves an enemy's set entry to a room and sends where it is (kind 0x33) to the other players; then refreshes the thing the entry is linked to |
| `advance_three_digit_rotary_input_interaction_task_candidate` | The three-digit dial lock: picks one of eight codes, turns the dial on the model as the player steps through digits against a time limit, and routes the job on ... |
| `advance_sixteen_bit_grid_toggle_interaction_task_candidate` |  |
| `apply_record_state_to_entity_when_record_room_matches_candidate` | Loads a set entry's state into its thing when the entry is in the current room, otherwise clears the thing |

Drafts that do not match the game yet: `apply_ordered_action_two_control_resource_target_and_repeat_timing_policy`, `advance_fifty_unit_pose_projectile_then_select_contact_replacement_and_release`, `collision_proxy_publish_kind_one_interaction_and_optional_room_transition_candidate`, `apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate`, `admit_room_pair_policy_once_and_spawn_scene_matrix_text_work_candidate`, `edit_digits`, `edit_four_digit_task_values_and_cursor_from_input_candidate`, `edit_four_task_digits_and_cursor_with_repeat_and_confirm_candidate`.

### [not_sorted_yet_f2.c](not_sorted_yet_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00545410` | Sets up a record's route for step 0: the usual way for variant 0, func_006B2460 for variant 1 |
| `func_005454A0` | Sets up a record's route for step 0: the usual way for variant 0, func_006B2460 for variant 1 |
| `resolve_scenario_callback_pointer` | Returns the entry of the current scenario's callback table for the given index, or NULL for a scenario without a table |
| `func_005477A0` | Releases an effect's matrix records and returns its slot to the pool |
| `func_00547C30` | Releases an effect's matrix records and returns its slot to the pool |
| `func_00548710` | Releases an effect's matrix records and returns its slot to the pool |
| `func_00548A30` | Updates the enemy's interest in the players, plays one of two motions and counts down its wait, reacting to a target |
| `func_00548E80` | Plays the sounds of motions 0x64 and 0x65 at their frames |
| `func_0054A750` | Puts in out the point r1 from a toward b and returns 1, unless b is further than r1 + r2 away (then 0) |
| `func_0054D5C0` | Puts the actor in action 1, substate 0xD9 and saves its start state |
| `func_0054D630` | Puts the actor in action 1, substate 0xDB and saves its start state |
| `func_0054D6A0` | Puts the actor in action 1, substate 0xDF, saves its start state and publishes the change |
| `func_0054D6F0` | Puts the actor in action 1, substate 0xDF, saves its start state, sets its variant to 1 and publishes the change |
| `resolve_resource_byte_id_table16` | Returns the byte at id of the 16-entry table, or 0 for an id above 15 |
| `func_00550E10` | Sets the actor's flags by its health, runs the handler for its action and publishes the change |
| `func_00551050` | Hides or shows the actor by its health and runs its step; moves it to action 3 when its health is gone |
| `f2_func_005521B0` | Calls func_005521C0 |
| `func_00552600` | Shows the actor in its first action step |
| `func_00552730` | Follows the item thing in the task's slot (its position and matrix) while the item has a thing and the owner is still in action 2 at the step the task started ... |
| `func_005580F0` | Puts the actor in action 1, substate 0xCF, and sends its state on with code 3 |
| `func_0055B780` | Hides the actor, resets a byte and flags its slot |
| `func_0055B7C0` | Puts the actor in action 1, substate 0xBE, and sends its state on with code 3 |
| `func_0058E230` | Clears a job |
| `func_0058E9A0` | Sets the callback phase of the first matching owner in category 3 to 7 |
| `func_0058E9B0` | Sets the callback phase of the first matching owner in category 4 to 5 |
| `initialize_actor_request_task` | Starts a request job at step 1 and gives the character interaction code 5 |
| `route_matching_actor_event_record` | Ends the player's job in slot 3 when it is of kind 11, with its count set so that the player is not told |
| `update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate` | An NPC's frame: at health 0 it goes down (action 4, dropping what it holds); then it takes its pending hit and runs its action, on its own for actions 3 and up ... |
| `tick_FB7_two_point_approach_using_substate_six_candidate` | Way 2: turns the character toward its point, then moves to it (substate 6) until it is within 20 units |
| `tick_FB7_seven_reverse_point_approach_then_face_away_candidate` | Way 7: turns the character's back to its point, then moves to it facing away (substate 9) until it is within 20 units |
| `tick_FB7_thirteen_align_explicit_command_yaw_and_clear_acknowledgement_candidate` | Way 13: turns the character to the yaw it is given, then stands and ends the way |
| `tick_FB7_fifteen_classify_command_yaw_then_point_steer_substate_six_candidate` | Way 15: turns the character to the yaw it is given, then moves on (substate 6) while it turns toward its point |
| `func_00594380` | Sets the actor a push to pos that lasts frames frames (at least 1), with no step or turn of its own yet |
| `reset_camera_notification_duration` | Clears the camera notification's timer and state and the flag at 0x3B31F7 |
| `func_00595E50` | Whether p is in front of the plane through q with normal n |
| `func_005902F0` | Tells whether a position is nearer to the camera than the draw distance D_006D6CF0 gives for the level (measured from 100 units above it for levels over 0); 0 ... |
| `func_00596B10` | The same test with a longer reach for some: range 3 counts as 4 when `alive` is 0 |
| `func_00590B60` | Clears the pool of 128 zones and lists each one as free |
| `f2_func_0059F8D0` | Only passes on to func_0059D490 |
| `func_005A3010` | Takes a character out of play: hides it, sets its flags, empties its health and stops it; a player's room owner is asked for, and the local player also sets ... |
| `func_005A3100` | Takes a character out of play: hides it, sets its flags, empties its health and stops it; a player's room owner is asked for, and the local player also sets ... |
| `func_005A31F0` | Takes a character with no health left out of play: hides it, flags it dead and, for a player, requests a new room owner |
| `f2_func_005A32B0` | Takes a character out of play: hides it, sets its flags, empties its health and stops it; a player's room owner is asked for, and the local player also sets ... |
| `func_005ABAA0` | Finds the first record in a linked list with the given kind |
| `func_005A9D20` | Runs the collision step on the eight primary actors and every secondary actor, then applies surface state to them |
| `reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate` | Clears a character's hits for the frame and, unless it is still in its hit wait (unk32; 0xFF: never), lists it among the targets when it has a hit shape ... |
| `func_005B14E0` | Calls func_005B1210 with 1.0 |
| `spawn_effect_by_id_palette_with_optional_vector_and_counter_candidate` | Spawns an effect by id with the given palette, offset and counter |
| `func_005B5C00` | Runs func_00604750 with the actor's own values and 0xA, then the handler for its substate |
| `func_005B9F80` | Puts the actor in action 3 with substate 7 or 6, by a flag |
| `func_005BA1A0` | Stores x, y and z in a vector |
| `func_005BA9B0` | Updates the enemy's interest in the players, looks for a target in phases 3 to 6, shows it in white at its resource scale on its first frame and runs the ... |
| `choose_variant_f_random_primary_one_state_zero_to_two_candidate` | Saves the actor's state and moves it to action 1 with a random substate from 0 to 2 |
| `func_005BD9B0` | Releases an effect's matrix records and returns its slot to the pool |
| `spawn_surface81_effect_at_query_height_with_optional_scale_candidate` | Starts a surface effect at the floor height under a position when the floor is type 0x81, with an optional scale |
| `allocate_actor_owned_surface_effect_from_mode_table_candidate` | Creates an effect of the given kind at an offset from its owner, with the matrix and flags the kind table gives |
| `func_006015C0` | Puts the actor in action 1, substate 0x2E, variant 2 |
| `func_00601610` | Puts the actor in action 1, substate 0x2E, variant 3 |
| `func_00601660` | Puts the actor in action 1, substate 0x2E, variant 4 |
| `f2_func_00601D10` | Puts the actor in action 1, substate 0xB8, and sends its state on with code 1 |

### [not_sorted_yet_2.c](not_sorted_yet_2.c)

| Function | What it does |
|---|---|
| `Char_GetAimTarget` | The character o aims at, or NULL |
| `Char_LeanToAim` | Turns the character's gun elevation toward its aim target, within +-0x2000 |
| `dispatch_optional_pair_handler_candidate_00543300` | Runs the route of a record of kind 0: y 0 starts it, y 1 moves it on |
| `func_005437C0` |  |
| `run_four_active_large_callbacks` |  |
| `actor_phase_sequence_motion02fc` | Plays the motion D_006D54B0 of action 0x25 and stays in it |
| `actor_phase_sequence_motion02fd` | Plays the motion D_006D54B8 of action 0x25 and stays in it |
| `unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate` | Switch id's zone (ids from 0x10 are pooled objects, find_linked_interaction_proxy_kind_one_by_id_candidate): \*kind, \*room and \*bit as the switch flags take ... |
| `route_encoded_interaction_id_to_kind0_or_kind1_actor_placement` | func_00550220 for a below 0x10, func_005508A0 for the rest (from 0) |
| `test_route_edge_bit_in_node_halfword_offset_six_candidate` | Whether bit of row's word 3 is set |
| `test_route_edge_bit_in_node_halfword_offset_zero_candidate` | Whether bit of row's word 0 is set |
| `classify_interaction_status_from_room_masks_and_scene_slot_state_candidate` | The state of the room's switch id: 1 / 2 / 3 by its flags (columns 2, 0, 3 of the room's row); else by its kind (4-6), 0 if the room has no such switch |
| `func_00551FF0` |  |
| `interrupt_direction_eight_state_on_control_loss_primary_request_or_target_reset` | Breaks off the actor's action: for a zone, for a pressed 0x20 or 0x10, and (to action 2, substate 9) once control 8 or both controls of 0x440 are let go; ... |
| `interrupt_direction_four_state_on_control_loss_primary_request_or_target_reset` | As interrupt_direction_eight_state_on_control_loss_primary_request_or_target_reset, with control 4 |
| `calculate_turn16_xz_bearing_transformed` | The heading (0x10000 a turn) that matrix m turns the y axis to, seen from above |
| `consume_position_trigger_task_after_fifty_entity_scan_candidate` | Event job: sets its event flag when an enemy of kind 1 stands in the zone (kind 3) with the flag's id, then ends |
| `consume_session_flag_with_one_in_sixteen_audio_response_candidate` | Event job: once its event flag is set, one time in 16 plays sound 0x85 or 0x86 and sets player flag 0x32 or 0x33 (by args[4]) |
| `sequence_audio35_36_after_flag2000_with_twenty_tick_gap_candidate` | Event job: once event flag 0x2000 of word 3 is set, plays sound 0x35 and 20 frames later 0x36 |
| `initialize_sliding_wait_phase` | Moves an action on to step 1 with its speeds and its timer cleared |
| `test_inventory_resource_ID_low_byte` | Whether o holds item id (Char_FindItemSlot finds a slot) |
| `dispatch_active_callback_bank_zero_and_session_mode_extra_banks_candidate` |  |
| `install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate` | Start job `slot` of the given kind for `player` (offline) or for us |
| `dispatch_optional_pair_handler_candidate_0058A9E0` | The same as dispatch_optional_pair_handler_candidate_00543300, for another caller |
| `dispatch_ce_four_motion_indexed_surface` | Plays the footsteps, sounds and effects of seven motions of a character's second layer as their listed frames pass; motion 0x125 also makes a class two ... |
| `tick_FB7_two_point_approach_using_substate_six_candidate` | NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c |
| `tick_FB7_four_substate_F_approach_until_full_distance_below_fifty_candidate` | Steps the actor toward its goal in substate 0xF until it is within 50 units, then holds |
| `tick_FB7_five_substate_10_approach_until_full_distance_below_fifty_candidate` | Steps the actor toward its goal in substate 0x10 until it is within 50 units, then holds |
| `tick_FB7_six_interaction_request_and_substate_completion_candidate` | Starts a zone action for the actor, then runs its step until the actor reaches substate 0 or 0x34 |
| `tick_FB7_seven_reverse_point_approach_then_face_away_candidate` | NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c |
| `tick_FB7_eight_action_one_48_or_49_with_command_halfword_candidate` | Puts the actor in action 1, substate 0x48 or 0x49 by a flag, then runs its secondary action |
| `tick_FB7_nine_enter_action_two_and_acknowledge_dispatch_phase_candidate` | Moves the actor from action 1 to action 2 and then runs its secondary action once |
| `tick_FB7_ten_action_two_refresh_then_wait_for_substate_one_candidate` |  |
| `tick_FB7_eleven_action_two_substate_seven_until_return_to_action_one_candidate` | Puts an actor in action 2 into substate 7 and runs it until it is back in action 1 |
| `tick_FB7_twelve_or_fourteen_repeated_target_action_two_sequence_candidate` | Repeats the aimed action on its target: File 2 also keeps the gun turned toward the target |
| `tick_FB7_thirteen_align_explicit_command_yaw_and_clear_acknowledgement_candidate` | NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c |
| `tick_FB7_fifteen_classify_command_yaw_then_point_steer_substate_six_candidate` | NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c |
| `compose_model_node_matrix` | A bone's world matrix from its parent's (whose scale px, py, pz it takes back out): its own scale (0x104, also into scale for its children), turn (0x40) and ... |
| `update_model_hierarchy` | Updates the skeleton from its root bone under the world matrix m |
| `walk_model_node_child` | Updates bone and its children and siblings from parent: each with an IK chain on it runs its callback (0x178; compose_model_node_matrix also gets the scale and ... |
| `func_005A5370` | The chain's middle bone: posed with its first (solve_two_link_model_constraint) |
| `func_005A5BA0` | The feet on the floor: with any chain on, each leg's chain (0x560, 0x620) aims at its foot and lifts it to the floor under it (0xAA0, 0xAA4), then the skeleton ... |
| `func_005A5FC0` | Fits two-link constraint frames to the actor's model bones |
| `clear_active_byte_in_sixteen_interaction_records` | Clears byte 2 of the room's 16 texture animations (0x60 each at 0x4730) |
| `service_deferred_actor_cleanup_and_sixteen_scripted_interactions_candidate` |  |
| `apply_model_style_override_and_advance_interaction_records_candidate` | NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_41_f2.c |
| `bind_model_slot_to_external_pose_and_copy_current_pose` |  |
| `reset_all_128_model_slot_style_words_to_minus_one` | Sets the room's 0x80 words at 0x920 to -1 |
| `start_owned_resource_action_nine_and_request_remote_actor_voice_then_cleanup_models_candidate` | Task of a character handing over an item (action 1 step 0x24): makes the item, says the character's line when it is not our player, and removes the item when ... |
| `create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate` |  |
| `Zone_RunPeriodicEffect` | Spawns a random effect at the zone's point at a steady interval until the flag the zone names is set |
| `func_005A9D20` | NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c |
| `reset_and_transform_collision_points_for_eight_active_primary_actors_candidate` |  |
| `func_005ABB40` |  |
| `func_005ABB80` |  |
| `clear_indexed_upper_scene_render_mask_bit_candidate` | Clears bit n + 28 of D_003938E8 |
| `set_indexed_upper_scene_render_mask_bit_candidate` | Sets bit n + 28 of D_003938E8 |
| `spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate` |  |
| `spawn_effect41_at_actor_node_xz_and_actor_height_candidate` |  |
| `construct_type1a_effect_copying_parent_matrix_candidate` | Makes a hidden effect of kind 0x1A that starts at o's matrix and follows o, adding effect 0x10 as it goes |

Drafts that do not match the game yet: `solve_two_link_model_constraint`, `construct_two_link_constraint_frames`.

### [not_sorted_yet_3.c](not_sorted_yet_3.c)

| Function | What it does |
|---|---|
| `tick_surface_mark` | Holds a surface mark (240 frames, 150 in File 2), fades its opacity out over 60 more, then releases the effect |
| `func_00542680` | Runs an effect's step; without a target, or with the target in another room, it goes to step 2 first and clears the target's byte 0xD33 |
| `func_005426D0` | Shows the effect, sets step 1 and runs it |
| `resolve_scenario_callback_pointer` | Returns the entry of the current scenario's callback table for the given index, or NULL for a scenario without a table |
| `func_00547530` | Animates a texture: after a first wait shows the pictures from 0x13D to 0x13E in turn, each for the frames in 0x13C |
| `func_00547A50` | Runs an effect's step from jtbl_006D53B8 |
| `func_00547A70` | Shows the effect, clears its movement, loads its time from its data and runs step 1 |
| `spawn_effect_7a` | Creates effect 0x7A at pos, then drops the burst's position to the floor and emits the short delayed burst |
| `init_effect_0d` | Fills in effect type 0x0D from a parameter block: its scale, then an optional override of three render parameters |
| `return_first_matching_type_c_proxy_payload_only_when_admission_callback_returns_one` | The data (from 0x48) of the last kind 0xC zone with id 1 and second id key, when pos is inside it; else NULL |
| `func_00551F20` | Returns an item of a 64-record pool to its free table and unlinks it from the active list; returns 0 when the table is full |
| `func_00553E80` | Waits until the effect has finished its work, then flags it done and returns its pool record |
| `mark_joint_effect_for_thirty_count_fade_when_owner_status_or_identity_is_invalid` | Starts a 30-frame fade of a joint effect when its owner is gone, dead or no longer the one it was made for |
| `actor_action_two_primary_dispatch` | Runs what may interrupt a character's action 2 (item in hand) by its step, unless a motion change is pending |
| `refresh_resource_class_and_consume_primary_or_character_action_request` | Action 2 step 0: reads the held weapon's kind, then uses it on control 0x20 or starts the character's own action on 0x10 |
| `interrupt_resource_state_on_quantity_input_loss_or_broad_control_request` | Stops the held weapon's repeated use (weapon flag 8) with action 2 step 8 when a control is let go or the weapon runs out; otherwise lets any control of 0xB3F ... |
| `interrupt_resource_state_on_quantity_input_loss_or_narrow_control_request` | As interrupt_resource_state_on_quantity_input_loss_or_broad_control_request, but only controls 0x440 interrupt |
| `leave_resource_action_for_primary_idle_on_extended_control_mask` | Lets the actor leave its item action: a zone action or item use returns 1, a held control in the mask sends it back to action 1, substate 0 |
| `enter_character_specific_secondary_action_fourteen_to_twentyseven` | Starts the character's own action of action 2, a step each; character 4 needs item 0x198 for it |
| `select_actor_resource_action_exit_by_locality_and_flag2_candidate` | Leaves using an item: our player and partners go to action 2 step 1, or 9 when the item type has flag 2; other players' characters go to step 7 |
| `func_00571760` | Runs a request job's step, at step 4 when its player has status 0x20000, and sets D_0048C019 to 3 for a real player or 2 for a partner |
| `func_005717F0` | Starts a request job at step 1 with step 5 to go back to, and publishes interaction 5 for the player |
| `func_005719B0` | Completes a request job: with a count, sends the player to a fixed place (interaction 0x15) when another one is in action 1, step 0xC5 or 0xC8, else shows text ... |
| `wait_request_completion` | Waits for a timed claim to resolve, then clears its flag and frees the job; asks again every 300 frames while it waits |
| `resume_or_recycle_actor_request` | Moves the request on when its actor is still valid, otherwise clears its flag, releases its claim and frees the job |
| `route_matching_actor_event_record_to_request_completion_candidate_00571C80` | Marks the player's third job as answered and completes it, when it is the kind 6 one |
| `create_transform_at_fixed_position` | Creates a pose shot at a fixed position and clears the job |
| `emit_up_to_five_table_selected_yaw_pair_effects_candidate` | Event job: makes the effects its five words number (0: none) from three tables, then ends |
| `finish_pose_request_clear_two_session_flags_and_recycle_candidate` | Ends a pose request: publishes interaction code 0 when needed, clears its two player flags and frees the job |
| `route_matching_kind_c_event_record_to_pose_request_cleanup_candidate` | Marks the player's first job as answered and finishes it, when it is the kind 0xC one |
| `resume_pose_request_or_clear_two_session_flags_candidate` | Goes back to the step the job was in before (its byte 3) while the player has flag 0x40 and D_0048BF50 is 0; a partner also has to be in the room on screen |
| `close_selected_task_resource_and_clear_actor_session_state_candidate_00572BF0` | Ends an event job: stops the timer it started, clears our player's interaction code and the job's player flag |
| `str_play_sub` | Shows the first n (one or two) lines of tbl as text, for msg frames |
| `start_sliding` | Starts the sliding action when bit 0 of D_0048ADDC is set: stops the slide's speed, starts three looping sounds and plays sound 0x7A |
| `func_005758E0` | Sends the first enemy of kind 0x34 into action 2 step 3 for 45 frames, when it is ours to run, and tells the others |
| `write_record_position` | Stores the position in the entry and, in an online session, sends it to the others with event 0x35; an entry another machine runs is left alone |
| `write_record_position_flag` | The same for the position and the byte at 0x2A, with event 0x4C |
| `write_record_pose_dirty` | Does what write_record_pose does, with event 0x4D, and also clears byte 0x39 for enemy type 1 when byte 0x46 is 1 |
| `write_record_pose` | The same for the position, the health and the bytes at 0x45 and 0x40, with event 0x4E |
| `write_record_position_flags` | The same for the position and the bytes at 0x2A and 0x40, with event 0x4F |
| `send_explicit_xyz_record_event` | In an online session, stores the position, the room and the byte at 0x24 in an entry this machine runs, sends them with event 0x33 and brings the entry's thing ... |
| `dispatch_five_category_specific_entity_refresh_adapters_candidate` | Aligns a thing to the ground under it and moves it, by its kind's own function |
| `invoke_selected_player_matrix_position` | Spawns a contact effect group at a fixed position on the selected player and frees the job |
| `tick_random_delay_then_set_flag60_except_zero_delay_skip_candidate` | A job that waits one of eight random times and then sets a player flag; a time of 0 ends it without the flag |
| `set_first_matching_selected_owner_callback_phase_by_category_and_exact_handler_candidate` | Sets the step of our player's first active job of a kind that still runs that kind's function |
| `tick_notification_and_wait_for_external_gate_clear_candidate` | A job that starts a camera (its first argument), raises D_0048C027, and stops the camera once that is cleared |
| `collision_proxy_mark_kind_zero_scene_slot_and_actor_transition_flag_candidate` | A zone's function: marks its switch as used and, for our player, sets its bit in the room's flags and flag 0x20000 of the player |
| `play_proxy_center_sound` | Plays the proxy's sound at the middle of its box and clears its flag, when its info names class 0 |
| `set_phase_translation` | Moves render state 0x19's matrix up by the actor's first or second phase fraction |
| `override_actor_motion_for_flag80_candidate` | Replaces the standing and walking motions by D_006DC3C8 and the running and turning ones by D_006DC3D0 |
| `expire_resource_visual_task_when_timer_or_owner_action_gate_fails_candidate` | Keeps an item shown in the hand of its owner while its time runs and the owner is in action 1, step 0x38, 0x3E, 0x3F or 0x40; then frees the item and the task |
| `func_005A9890` | Returns an item of a second 64-record pool to its free table and unlinks it from the active list; returns 0 when the table is full |
| `trace_contact_surface` | Traces the segment through the first collision grid and then, up to that hit, the second one |
| `construct_type17_effect_for_each_fixed_actor_candidate` | Makes a hidden kind 0x17 effect for each player |
| `spawn_effect_by_id_palette_with_optional_vector_and_counter_candidate` | Makes effect id on matrix m at ofs (or at its middle) and sets its counter |
| `test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate` | Whether o is too busy to use an item: not in action 1, or in one of ten steps; an offline partner may only in steps 0 to 0xB |
| `initialize_actor_room_and_dispatch_matching_scene_placement_candidate` | When the room matches, places the actor from the scene record of the given kind |
| `Job_RandomizeEightFlags` | Picks one of 22 8-flag scenario presets (0x1F2..0x1F9), sets player flag 0x5E, and sets one of 0x20..0x23 |

Drafts that do not match the game yet: `Map_AddTileSprite`, `copy_packed_three_span_scene_parameter`, `edit_selected_halfword_digit_with_wrapping_and_four_column_cursor_candidate`.

### [not_sorted_yet_4.c](not_sorted_yet_4.c)

| Function | What it does |
|---|---|
| `func_005479C0` | Makes the effects of room 0x17 (mode 0) or room 0x14 (mode 1) of scenario 1 |
| `func_00547A10` | Sends every effect with flag 0x20000 to step 2 |
| `func_00548970` | Waits out the object's delay, then shows it and runs its step 2 |
| `enter_actor_action_one_d9_and_save_transform` | Starts action 1, step 0xD9 |
| `enter_actor_action_one_da_save_and_serialize_candidate` | Starts action 1, step 0xDA and tells the others (message 3) |
| `enter_actor_action_one_db_and_save_transform` | Starts action 1, step 0xDB |
| `enter_actor_action_one_dc_save_and_serialize_candidate` | Starts action 1, step 0xDC and tells the others (message 3) |
| `enter_actor_action_one_df_save_and_serialize_candidate` | Starts action 1, step 0xDF and tells the others (message 3) |
| `actor_motion02f8_zero_blend_phase` | Plays motion D_0023A7D0 without a blend, then stands |
| `func_0054F1C0` | Goes to a door's spot, plays motion D_0023A7D8 and stands |
| `resolve_resource_byte_id_table16_00551650` | The room model number of entry id (below 16) in the room data's table at 0x8000; 0 for a higher id |
| `func_00551E30` | A new (cleared) shot with its place in the pool, put last in the list, or first when last is 0; NULL when none is free |
| `clear_pose_work_active_and_render_flags_then_return_pool_record` | Hides a pose work and gives it back to its pool |
| `enable_pose_work_render_flag_on_initial_update_only` | Shows a pose work on its first frame |
| `func_00554810` | Ends a joint effect whose owner is gone, and runs its step |
| `advance_joint_effect_samples_and_enter_release_phase_on_nonzero_completion` | Samples a joint effect's parts and ends it once they are through |
| `actor_category_zero_transition_predicate_candidate_00555BF0` | A player's zone and idle checks; returns 1 when they started an action |
| `actor_category_zero_transition_predicate_candidate_00555D50` | A player's zone and idle checks; returns 1 when they started an action |
| `test_other_active_actor_for_primary1_substate_c5_or_c8_candidate` | Tells whether another active player is in action 1, substate 0xC5 or 0xC8; always 0 for a job whose first argument is 0xA |
| `dispatch_actor_pose_request_task` | Ends the pose request task early when the control lock is set, then runs the handler for the task's current state |
| `initialize_actor_pose_request_task_and_action5_candidate` | Starts a request job at step 1 with step 3 to go back to, and publishes interaction 5 for the player |
| `route_two_event_ids` | For event ids 0x29 and 0x2F, starts fade effects on their room models (each ends at its own event flag), then ends the job |
| `dispatch_six_sliding_motion_phases` | Runs the handler for the actor's current phase, then pushes its contacts out of the sliding model's rectangle |
| `finish_sliding_cycle_reset_action_and_optional_scenario_flag_candidate` | Ends a cycle of the sliding model with a sound: back to action 1, and event flag 0x60 cleared |
| `send_type49_record_event_with_ff_payload_candidate` | In an online session, sends a type 0x49 event about an enemy set entry to the other players, unless another machine runs it |
| `clear_callback_record_category_twenty_tail_adapter_candidate` | Ends the job |
| `request_matching_category_three_callback_phase_seven_candidate` | Sends our player's kind 3 job to step 7 |
| `request_matching_category_four_callback_phase_five_candidate` | Sends our player's kind 4 job to step 5 |
| `clear_callback_record_registered_tail_adapter_candidate` | Ends the job |
| `set_actor_d90_target_xyz_and_clear_delta_fields_candidate` | Sets a push to end at pos after frames (at least 1), with no movement or turn per frame yet |
| `queue_camera_mode_five_task_parameters_and_clear_phase_candidate` | Starts camera task 5 (the shake) with its four values |
| `func_005903A0` | Clears the two records of func_005903E0, D_003AEF56 and the four bytes at 0x290 of the scene data |
| `func_005903E0` | Keeps p in D_0023BD48, or in D_0023BD4C when its second byte is set |
| `clear_camera_curve_channel_state_108_bytes_candidate` | Clears the camera cut |
| `collision_proxy_set_auxiliary_work_bit_for_class_zero_selector_zero_candidate` | A zone's function: a player in it sets script flag 0x48 says, when its id is 0 |
| `collision_proxy_set_or_clear_auxiliary_bit_and_optionally_deactivate_candidate` | A zone's function: sets or clears the script flag 0x48 says, by the word at 0x44, and turns the zone off unless 0x4C is set |
| `deactivate_linked_collision_proxy_return_adapter` | Turns the zone off |
| `enter_actor_primary_one_secondary_fifteen_and_clear_subphases` | Starts action 1, step 0xF without saving where it starts |
| `or_packed_low_and_high_nibbles_into_two_primary_animation_channel_flags_candidate` | Sets flags of the first two motion layers: the low and the high four bits of packed |
| `func_005A7D30` | Ends the object when the one it belongs to has left action 2, step 0xB, then passes on to func_005A7D80 |
| `func_005A7D70` | Only passes on to func_005A7D80 |
| `func_005A9080` | Each frame: the camera follows our player while it uses an item (kind 1, from behind it, turning with it) or looks through the door it uses (kind 2); ends with ... |
| `func_005A97C0` | A new (cleared) 0x40-byte record: with at 0 it becomes D_0023BDA0 (the front the releasing function starts from), otherwise D_0023BD9C (the back); NULL when ... |
| `spawn_effect62_at_position_with_flag80_candidate` | Puts effect 0x62 at pos with a random heading |
| `func_005AFC90` | The first effect of a kind in list 0, or NULL |
| `test_actor_flags_and_mode_specific_resource_action_blocking_candidate` | Whether o can't do what now (1 pick up, 3 / 9 / 6 / 7 ...): its status, not standing, or ... |
| `set_control_gate_4bae8d` | Sets D_0048C01D |
| `set_actor_primary_one_secondary_fifteen_and_reset_subphases` | Starts action 1, step 0xF without saving where it starts |
| `set_actor_60bd20_primary_one_received_interpolation_secondary_eight` | Starts action 1, step 8 without saving where it starts |
| `write_gs_register67_alpha_when_actor_selector_matches_candidate` | For the model part named at 0xCA0, sets render state 0x67 to white with the opacity at 0xCA1 |
| `func_005E8600` | Empties the list of the objects' triangles |
| `Enemy_Wither` | While its enemy set is flagged (0x8) to wither: a thing standing (action 1, or 2 at step 7) loses 5 hp a frame and, when that would kill it (and ... |
| `func_00682800` | (empty) |
| `Zone_StepShutterHit` | Steps a shutter or breakable lock zone hit by a player, updating its lock durability, flags, and stand pose |
| `Task_StepCamHeightCurve` | Steps a keyframed vertical camera offset on D_00306338[1] and [4] while camera override mode 5 is active |

Drafts that do not match the game yet: `tick_camera_override_modes_effect_tasks`.

### [not_sorted_yet_5.c](not_sorted_yet_5.c)

| Function | What it does |
|---|---|
| `run_enabled_secondary_task_callbacks` | Runs the draw callback of each active, visible object of the secondary list |
| `probabilistically_set_contact_response` | Sets o's flag 4 of unk143 with the chance (in 100) that the hit's record gives (unk1A) |
| `convert_response_code_three_to_nine` | Turns state 3 (unk141) of an enemy or type-3 object into 9 |
| `count_filtered_segment_polygon_hits` | The nearest of a cell's triangles (of mask's kinds, not b's) the line from-to hits: how many it hits; hit, normal and kind (0xFF none) for the nearest |
| `Coll_SegmentCrossTriangle` | Whether the segment from-to crosses the triangle; hit gets the crossing (nudged past it) |
| `shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate` | The nearest hit along from-to on grid 0 and the objects' triangles (of mask's kinds): 1 when there is one (hit, normal and kind set) |
| `Coll_Grid0CellsOnSegment` | likely: Coll_Grid0CellsOnSegment (high; the grid 0 cells a segment crosses; not applied: another overlay has its own function at this address) |
| `Coll_IsBlockedOnGrid0` | likely: Coll_IsBlockedOnGrid0 (high; whether anything on grid 0 or the object triangles blocks a segment; not applied: another overlay has its own function at ... |
| `test_first_filtered_polygon_segment_hit` | Whether a triangle of a cell's list (that filter_collision_record_by_type_masks accepts for kind, a) blocks from-to; which gets the blocker's ... |
| `Coll_GetPairKind` | What kind of pair a and b are: 0 player on enemy, 1 enemy on player, 2 two players, 3 two enemies; 0x63 anything else |
| `Coll_Grid1CellsOnSegment` | The cells of grid 1 the segment from-to crosses (in x/z), in order, without repeats; out ends with 0 |
| `any_triangle_segment_hit` | Whether any triangle in a cell's list blocks from-to: kind 0xFF means any kind; skip is a kind to ignore |
| `query_grid_b_first_list_with_triangle_segment_hit_candidate` | How many cells of the segment from-to have a hit (Coll_FindNearestTriHit); stops at the first |
| `Coll_IsLineBlocked` | Whether anything of kind (0xFF: any) other than skip blocks the line from-to |
| `resolve_resource_byte_id_table32` | The room script's second table (at its 0x8004): an entry per room object model (&lt; 0x20) |
| `Zone_CheckFloorSwitches` | The floor switches (zones of kind 0x85 whose switch is armed) a character steps on |
| `func_00552030` | Draws each active, visible object of the list |
| `update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate` | likely: Npc_Step (medium; death check then the action or the way of moving) |
| `Npc_StepWay` | The movement step of a character's current way of moving (0xFB7) |
| `Char_TurnToward` | Turns the character toward 0xFDC (mode 2: away from it), eased, at most 0x400 a frame |
| `Npc_WayWalkTo` | Way 1: walking to 0xFDC (Char_GetStepToward picks the step: 3 there, 1/2 turning, 0x15 ...), then standing once within 20 |
| `Char_GetStepToward` | The step that turns the character toward `to`: 3 already facing it (within tol), 1 turning left (0xA000 and over), 2 right (under 0x6000), 0x15 turning round |
| `Zone_ItemAllows` | (Item zones, kind 0x81) whether o sets the zone off: anyone but a player does; a player when RoomObj_IsAtPushSide says so for the zone's item |
| `return_one_actor_action_admission_stub` | Always 1 |
| `Char_Breathe` | Breathing: while alive and not busy, sets two bones' 0x74 from the curve at the timer, then advances it by s (looping) |
| `adjust_model_root_y_from_reference_joint_height_and_actor_scale_parameter_candidate` | While the head bone is more than D_00239E8C above the feet, sets bone 1's 0x74 from how far, scaled by 0xAA8 and the character's size (never below the scaled ... |
| `Task_HideTakenItem` | Each frame: the item in the owner's hand stays hidden (unk1 0) until the time's up or it's no longer taking it (motion 0x17), then shows again and the task ends |
| `Char_MoveCollSphere` | Moves o's collision sphere (0x1AC: its offset and radius) with it, from where it was (its last position plus the offset then, 0x1CC) to where it is, and pushes ... |
| `append_work_pointer_and_halfword_tags_to_bounded32_queue_candidate` | Queues request (a, b) for o |
| `Zone_Contains` | Whether p stands in zone z: inside its outline (func_00340940) and between its bottom and up to 200 below its top |
| `func_005AE8E0` | Eff_SpawnAtItemSlotOffset for the room objects with ids 0x6E (0, 0xBF), 0x6A and 0x6F (1, 0xC0) and 0x74 (2, 0x5A and 3, 0x5B) |
| `actor_action_one_primary_zero_stub` | Never |
| `actor_category_zero_transition_predicate` | The same check as actor_action_one_primary_state16_control_transition_adapter (another action's) |
| `Task_StepColorFade` | Steps a keyframed RGB color fade into D_00470924 across 4-short entries in D_0023A908[bank] |
| `Eff_StepBonePeriodicD0` | Emits periodic bone-15 effects while the owner stays in action 1/0x24 or 1/0x40 on clip 0xD0 |
| `Eff_SpawnJitterBurst7B` | Spawns a jittered burst of 0x7B child effects around pos with either random or offset delays |
| `Coll_FindNearestTriHit` | Finds the nearest two-sided triangle hit along from..to in list, writing hit, normal, and kind |
| `Char_StepDirectionalPose` | Evaluates all four directional pose track combinations and blends primary and secondary nodes |

Drafts that do not match the game yet: `constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate`, `Npc_WayStand`, `Char_GetStrideFrame`, `Zone_Trigger`.

### [not_sorted_yet_6.c](not_sorted_yet_6.c)

| Function | What it does |
|---|---|
| `resolve_interaction_pose_through_two_id_banks_candidate` | Where character o stands, and which way it faces, for pose id: from 0x10 on a fixed pose (find_fixed_interaction_pose), below that func_005510C0's |
| `dispatch_interaction_update_mode_zero_through_five_adapter_candidate` | Starts character o on door or pose id, the way mode says: 1 and 5 walk through the door (func_00550220), 2 is func_005508A0 and 4 Zone_PlaceActorAtLift; 0 and ... |
| `find_first_byte_id` | Where v is in the 16 bytes that the room script's pointer at 0x8000 gives; 0xFF when it is not there |
| `Shot_Fire` | Character o fires item (a weapon in hand): a shot from its muzzle matrix m and pos (or the item thing's own for weapons with flag 0x1000000 or 0x10400), with ... |
| `Shot_Update` |  |
| `update_pose_watch_task` | Task that follows a halfword of the room table D_00472F90 with one child that shakes a room model: the child starts from the model's matrix again when the ... |
| `update_halfword_watch_task` | Task that follows a halfword of the room table D_00472F90, which event flag 0xC or 0xD clears: it starts a child that turns a room model, tells it each time ... |
| `update_four_child_handshake_task` | Starts four z-translation children and steps through their three acknowledgements, with a sound after the first two, then waits and sets its event flag |
| `update_code_entry_task` | Four-digit code entry task: asks first, lets the player type the digits, then compares them with one of four codes picked by flags 0x21 to 0x23 of D_0048AC10 |
| `rewrite_code_line` | Redraws the four-digit code line: the cell under the cursor gets the selected style and every cell the character code of its digit |
| `update_item_text_task` | Task of a special item's text: asks for confirmation with the item's name and prompts shown; on yes it notes the item among the facts collected and deactivates ... |
| `copy_track_specific_model_node_transforms_to_secondary_bank_candidate` | likely: Char_CopyLayerBones (high; copies the bones a motion layer moves to the second skeleton; not applied: a netwk comment names it, and the rename tool ... |
| `Char_NoteMotionSource` | Notes (0xCE0, 0xCE1) which motion set a motion comes from: the shared or own (by unkB99), the character's (players: +2; NPCs: 10), or another character's (0xFF ... |
| `Char_UnpackMotionRef` | Unpacks motion reference m (set 0xF: the character's own entry, m's last number on) |
| `Char_GetMotionRef` | The motion for id (0x1000s: plain, 0x2000s: by weapon and condition, 0x3000s: by condition; the condition is 3 when poisoned or bleeding, 0 with status 0x20) |
| `Char_GetMotionSet` | The motion set number set means for o: its own three, or those of another character |
| `Char_GetMotionEndFrame` | The length of motion id's layer-0 (which 0) or layer-1 (1) motion, in frames |
| `Char_GetMotionLoopFrame` | The frame motion id's layer-0 (which 0) or layer-1 (1) motion loops back to (0 when it doesn't) |
| `Char_MapFrameToMotion` | Where layer `which` is in motion id, mapped from its own frames (begin..end) onto id's (Char_GetMotionLoopFrame..Char_GetMotionEndFrame) |
| `Char_StartMotion` | Starts motion id on o (a and b: the blend and the start frame, it seems) |
| `Char_StartMotionRef` | Starts motion m on o and records its id (m's last number) in unk520 |
| `Char_TakeStepMove` | Takes the root's forward move out of the step motions into o's 0x4EC (0-10): motion 0x67 (as layer 0) while it runs (from where it started, 0xCE4); 10 for ... |
| `clear_contact_registry_and_auxiliary_collision_boundary_candidate` | Clears the actor contact registry and the auxiliary collision boundary |
| `clear_actor_contact_registration_count_and_sixty_four_pointer_slots_candidate` | Clears the actor contact count and its 64 slots |
| `spawn_effect54_with_local_vector` | Creates the effect 0x54 render work at the offset ofs (the origin when it is NULL) |
| `periodically_spawn_effect80_near_random_actor_node_candidate` | Every 5 or 6 calls, creates effect 0x80 within 25 units of one of ten of the actor's model parts, picked at random |
| `test_actor_below_surface_type81_query` | Tells whether the floor found from 200 units above the actor is of kind 0x81 and the actor is at or below its height |

Drafts that do not match the game yet: `Char_ApplyMotionRef`.

### [not_sorted_yet_7.c](not_sorted_yet_7.c)

| Function | What it does |
|---|---|
| `func_00543580` | Clears a pool of 32 records and lists each one in its free table |
| `func_00543600` | A cleared task, put first in the list (last when last != 0); NULL when none is free |
| `func_005436F0` | Frees task t (takes it out of the list) |
| `create_callback_task` | A task of kind 5 running fn for owner |
| `clear_four_large_callback_records` | Clears the four large callback records |
| `func_00543D00` | Clears a work record and resets its counters and its limit value |
| `func_00543D40` | Takes the room's sound sources, ambient sounds and reverb from f |
| `positive_dot_after_transform_predicate` | Whether p is in front of the plane through q with normal n |
| `func_005445D0` | The id of the sound area at p: the one of highest unk0 of the areas (flag 1) it is in, else the room's (0xD70) |
| `find_linked_interaction_proxy_kind_one_by_id_candidate` | The object in use (list D_0023BD90) of kind 1 with id; NULL when none |
| `func_00551DB0` | Clears a pool of 64 records and lists each one in its free table |
| `clear_entity_control_and_assign_category_reset_code_candidate` | Some types' things outside their room start differently |
| `cleanup_callback_banks_by_session_state_and_run_saved_phase_callbacks_candidate` | Runs every live callback record's saved phase once and frees the finished ones (in session state 4; otherwise the later banks run and the whole pool is cleared) |
| `unregister_two_callback_render_functions` | Removes two drawing callbacks from the render list and clears their data |
| `reset_camera_notification_duration` | Clears two bytes of the camera notification state |
| `toggle_camera_override_mode_one_to_zero_other_modes_to_three_candidate` | Flips D_003AEF75 between 1 and 0; any other value becomes 3 |
| `publish_selected_notification_ID_duration_and_active_record_candidate` | Starts entry n with value v: marks it used and sets the state to 4 |
| `clear_current_notification_and_refresh_camera_view_dispatch_candidate` | Ends the current entry (D_003AEF55, 0xFF none): its state, its in-use mark and value cleared, then RoomCam_Choose |
| `func_00590B40` | Sets the state (D_003AEF75) to s and clears D_003AEF52 |
| `func_00590B60` | Clears a pool of 128 records and lists each one in its free table |
| `reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate` | Resets the model slot table, its styles and the sixteen interaction records |
| `func_005A9740` | Clears another pool of 64 records, lists each one in its free table and resets a counter |
| `attach_contact_descriptor_from_three_banks_to_owner_packet` | Starts sound id of table (0, 1 or 2) for owner |

Drafts that do not match the game yet: `test_point_plus_y10_against_six_authored`.

### [not_sorted_yet_8.c](not_sorted_yet_8.c)

| Function | What it does |
|---|---|
| `func_00590CC0` | Takes zone a out of the list (prev at 0x28 towards D_0023BD90's end) into the free ones; 0 if those are full |
| `func_005902F0` | Whether pos (100 up) is within draw distance range of the camera; never while D_0048BF88 |
| `func_00590BF0` | A new (cleared) area, put first in the list (last when at is 0); NULL when none is free |
| `create_inactive_type85_proxy` |  |
| `reset_collision_proxy_type_five_contact_status_fields_candidate` | Type 5: starts off |
| `reproject_only_proxy_corners_one` | Type 6: corners 1 and 2 taken through model p.w[8]'s matrix (from its frame) |
| `create_active_type80_proxy` | A new item area (type 0x80): footprint c, heights top/bottom, for item slot index |
| `create_active_type81_proxy` | A room object's own area (type 0x81) |
| `create_active_type82_proxy` | A room object's side area (type 0x82; side 0 or 1) |
| `create_active_type83_proxy` | The area on top of a room object (type 0x83) |
| `dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate` | Runs the zone's per-type function |
| `func_00550E90` | The state (2 or 6) of the first type-6 area whose unk54 is id that is in one of those states; -1 when there is none (or all 0x80 areas are in use) |
| `allocate_type86_quad_record` | A new area of type 0x86 from func_00590BF0: src's 0x20 bytes at its start, b and c at 0x20 and 0x24, 0x80 bytes cleared from 0x40, unk3C set |
| `Zone_PlaceActorAtSide` | @bug: called in not_sorted_yet_3.c with a pointer argument while taking u8 side here |
| `Zone_CheckLiftFloor` | Checks whether actor has reached the matching type-6 lift floor zone (upper 0 or 1) and returns 0..3 |

Drafts that do not match the game yet: `func_00590D90`, `create_type84_proxy`, `collision_proxy_set_policy_selected_flag`, `collision_proxy_request_conditional`, `collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate`.

### [not_sorted_yet_9.c](not_sorted_yet_9.c)

| Function | What it does |
|---|---|
| `conditionally_encode_actor_action_and_flush_changed_record_candidate` | With is_session_submode_1_or_2 (Options.unk3B 1 or 2): passes t's event se (0: none) on |
| `send_four_byte_actor_record_event_candidate` | With is_session_submode_1_or_2: queues message (3, m) about t's slot (mark type 2) for our player |
| `send_once_actor_event_from_four_scenario_tables_candidate` | Once (0xC2C): message mode (0-3) for this room about t, when t's slot is ours |
| `initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate` | Sets up t's two knockbacks to wait 2 game frames, with args from one of four pairs in args (picked at random; 0xFF: none) |
| `build_up_alignment_quaternion_for_one_or_two_modes_candidate` | q for v by mode: 1 from v about D_006D61F0, 2 that times v about D_006D6200 (flQuatMul), otherwise the identity (0, 0, 0, 1) |
| `build_direction_pair_quaternion_from_normalized_sum_candidate` | q from a and b's normalised func_003404F0: their outer product and inner product |
| `test_entity_reference_descriptor_resolves_to_object_candidate` | Whether t's watched character (0x119/0x11A, or 0x117/0x118 when 0x11A is 0xFF) exists |
| `configure_all_animation_tracks_from_category_motion_descriptor_candidate` | Starts motion on all of t's layers |
| `configure_one_animation_track_from_category_motion_descriptor_candidate` | Starts motion on one of t's layers |
| `select_actor_action_one_variant_from_session_mode_zero_candidate` | Action 1 step 0x1F when idle, else step 6 |
| `test_and_apply_related_actor_interaction_admission_candidate` | Whether t can hit p: not in action 2, p not out (0x2000000) or down (0x178: t forgets p, unkBF8) nor in motions 0x90, 0xA0, 0xB0, 0xD or 0x2B; then ... |
| `read_category_resource_float_at_bba_index` | The enemy's size (its variant's scale) |
| `refresh_actor_control_and_snapshot_current_substate_candidate` | t leaves: online, when another player runs it, its enemy set's timer restarts (by difficulty, plus 2 up to 0xFF); otherwise ... |
| `refresh_actor_control_and_store_explicit_substate_candidate` | As refresh_actor_control_and_snapshot_current_substate_candidate, keeping step in unkB9E |

Drafts that do not match the game yet: `func_00577870`.

### [not_sorted_yet_10_f1.c](not_sorted_yet_10_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `launch_pose_arc_toward_selected_actor_then_emit_four_landing_children` | Launches a pose effect in an arc toward the selected actor (state 0), then moves it along the arc until it reaches the floor (state 1): there it makes a sound, ... |

### [not_sorted_yet_11.c](not_sorted_yet_11.c)

| Function | What it does |
|---|---|
| `refresh_session_flag` | Room 1's job kind 7: clears our player's flag args[1], set again while Kevin (0xB98 1) is in action 0x16 with object 0x1D (of type 1) |
| `periodically_signal_callback605100_child` | Room 1's job kind 0x12: starts animate_z_rotation_child_using_split_curve_and_time_tables_candidate for room part args[2], then every 90 frames pokes it (0x10) ... |
| `dispatch_scenario_task_by_session_owner` | Room 1's (and 2's) job: by its kind, the online version for another player's |
| `clear_auxiliary_work_bits` | Runs the script routines of the kind-11 zones that ask for it |
| `Zone_FindDoor` | The zone of kind 0 or 2 with id `id` (the last one first), or NULL |
| `Zone_FindDoorSub` | The zone of kind 0 with id `id`, or of kind 2 with id `id` and sub-id `sub` (the last one first), or NULL |
| `test_selected_control_lock_byte_or_player_BA0_mask80000_candidate` | Whether our player is busy: D_0048BF7E is set or its status has bit 0x80000 |
| `test_selected_player_BA0_mask20000` | Whether our player is busy, or its status has bit 0x20000 |
| `set_callback_cancel_phase` | When our player is busy (test_selected_player_BA0_mask20000's test), stores v in j[4] and with mode 1 publish_actor_pending_interaction_code_candidate; returns ... |
| `admit_flag68_timer_callback` | Room job: once scene bit args[2] is set (and no menu is up), hands over to render_registered_timer_digits_or_pulsing_status_glyph_candidate |
| `emit_timer_sprite` | Draws picture pic of D_006D6820 at column col (D_006D6800) in color |
| `Job_Clear` | Clears a job, unhooking it first |
| `Job_Hook` | Registers a job's draw callback in its hook slot |
| `Job_Unhook` | Removes a hook slot's draw callback and clears the slot |
| `Job_StepPromptWait` | @bug: calls display_indexed_task_message_without_extra_parameter_candidate without its second color argument |

### [not_sorted_yet_12.c](not_sorted_yet_12.c)

| Function | What it does |
|---|---|
| `dispatch_first_proxy_outside_polygon` | Finds the first live zone of kind 0x83 and the given sub-kind and, if the point is outside its outline, notes who set it off and runs its function; the search ... |
| `spawn_effect_b9_burst` | Spawns three to six small effects (id 0xB9) at a point, each with a random start of 0 to 7 frames, hanging 5 units above the source's height and following the ... |
| `tick_rising_pose_work` | Lifts a pose work for 3 seconds (or until it is hit) with a growing speed, then releases it |
| `step_toward_point` | When the target is within step + slack of the start, writes the step vector toward it (the unit direction times step) and returns 1; otherwise returns 0 |
| `tick_falling_pose_work` | Throws a pose work out turned by its own number of quarter turns and lets it fall with a growing speed until it reaches the floor, where it settles and is ... |
| `spawn_linked_effects_72_73_74` | Puts three linked effects at 5 units above an actor: 0x74 turned a quarter turn from its heading and bound to the actor, and 0x72 and 0x73 unturned, numbered ... |
| `create_three_model_works` | Creates three effects on an actor (resources 0x70, 0x6E and 0x6F) |
| `tick_upward_falling_pose_work` | The second falling pose work: like the first but thrown more upward (4 and 8), and it tells its owner at the start |
| `find_fixed_interaction_pose` | Looks up the last kind 1 zone with the given id |
| `integrate_local_effect_motion` | Moves an effect's local offset by its speed (which accelerates), places the effect at its position plus the offset turned by its own angle, and when it falls ... |
| `create_pose_shot` | Creates a shot of weapon `item` for an owner at a position, with the matrix it flies by and no end of life: its kind, one byte at 0x30 and the contact ... |
| `create_shot` | Creates a shot of the given kind and weapon item for an owner, with the optional position and matrix to start from and a life in frames, and attaches its ... |
| `IdS32` |  |
| `Shot_StepDropBelowFloor` | Launches a shot's pose effect by its owner's action, steps its velocity, and frees it once it drops below floor |

### [not_sorted_yet_13.c](not_sorted_yet_13.c)

| Function | What it does |
|---|---|
| `IdS32` |  |
| `IdF32` |  |
| `IdU32` | Each frame of the owner's motion 0x15F / 0x160 windows (the owner's byte 0xF6 is set while this task runs): copies the target's anchor matrix into the owner's ... |
| `FlagTest` | Is event flag n set? (The word is read into a local first: that is the original's operand order.) |
| `task_copy_anchor_matrices_and_delay_offset_for_f6_motion_windows_candidate` |  |
| `select_actor_inventory_slot_compatible_with_resource_candidate` | The slot in o's inventory that goes with room item slot `slot` for a use of `kind` (1 or 0xC), 0xFF for none |
| `tick_selected_player_request8_message` | Job: a yes/no prompt (message args[4], the next one for character 6); yes sets event flag args[1] and plays sound 0x66 at our player |
| `tick_message_with_optional_notification` | Job: a yes/no prompt (message args[4], with notification args[3] unless it is 0xFF); yes shows text args[2] |
| `tick_message64_then_flag60` | Job: a yes/no prompt (message args[1]); yes sets event flag args[0] and shows text args[2] |
| `tick_record_selected_transition_channel` | Job: asks for timed claim args[0] and waits for the answer; when it is ours, sets player flag args[1] |
| `tick_optional_notification_prompt_flag64` | Job: a yes/no prompt (message args[4], with notification args[2] unless it is 0xFF); yes sets event flag args[1] |
| `tick_request_five_prompt_flag64` | As tick_optional_notification_prompt_flag64, also marking our player as busy with the prompt (code 5) |
| `tick_prompt_with_flag64_completion` | As tick_optional_notification_prompt_flag64, but an event flag that is set already counts as yes, and no sets the player flag instead of clearing it |
| `query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate` | Sweeps the point `ref` (on the actor's skeleton, or its own bone) from where the record last saw it to where it is now: against the actor grid (kind 1, twice ... |
| `Job_StepRoom18VisitGate` | Tracks room 0x18 entries in D_0048BF38 and claims slot 0 once the visit threshold is met to set flags |

Drafts that do not match the game yet: `select_admitted_response_motion_avoiding_previous_candidate_from_direction_and_impact_class`.

### [not_sorted_yet_14.c](not_sorted_yet_14.c)

| Function | What it does |
|---|---|
| `spawn_surface_effect89` | Puts effect 0x89 on the floor under a point when that floor, looked for from 300 units above, is of kind 0x81: 2 units above it, with a random heading |
| `spawn_surface_effect1e` | Puts effect 0x1E on the floor under a point when that floor, looked for from 200 units above, is of kind 0x81: 3 units above it, with its own colour override ... |
| `spawn_scaled_effect_by_table` | Starts the effect the table D_006D7D08 names for index at a point, scaled unless scale is 1, and plays the sound beside it in the table (-1: none) |
| `integrate_slider_velocity` | One step of a sliding model: moves it by its speed, speeds it up by the acceleration up to the limit, and puts the panel's bounds half the distance from the ... |
| `slide_door_to_stop` | A sliding model brought to a stop: the first frame sets its speed limit and acceleration to 0, starts a 20-frame timer and a sound (with a camera shake and ... |
| `camera_halfspace_ramp` | 0 for a point behind the camera or nearer than `near`, 1 beyond `far`, and in between a ramp from 0 to 1 over the distance |
| `spawn_yaw_effects_72_73_74` | Puts three effects 2 units above an actor's position, turned to its heading: 0x72, 0x73, and 0x74, which is also turned a quarter turn about x and lasts 300 ... |
| `set_head_node_height_by_mode` | Sets the height (local y) of the model's bones 24 and 26 by mode: 0 and 3 the table's first value, 2 its third, 1 halfway between; mode 3 also shows the second ... |
| `average_joint_points` | The average of up to two points fixed to joints: each offset is turned by its joint's matrix and moved to the joint; joints below 0 are skipped |

### [not_sorted_yet_15.c](not_sorted_yet_15.c)

| Function | What it does |
|---|---|
| `lookup_halfword_from_one_two_matching` | Returns the value for a room from the table of the first matching type, or 0xFFFF when none matches |
| `cache_ten_localized_resource_strings_in_bounded_slots_candidate` | Copies ten of the interaction prompt strings into bounded slots, cutting each to 38 characters |
| `display_indexed_task_message_without_extra_parameter_candidate` | display_at_most_two_indexed_resource in mode 0 |
| `display_indexed_task_message_and_two_confirmation_strings_candidate` | display_at_most_two_indexed_resource in mode 0, then display_two_cached_confirmation_strings |
| `display_at_most_two_resource_pointer_lines_at_coordinates_candidate` | Draws the first one or two of n text lines at x, y (the second 0x16 lower) in color |
| `initialize_confirmation_selection_and_register_draw_callback_candidate` | Shows side's message lines (D_0070E280: both marked 0x37) for 15 frames, run by func_00575030 |
| `tick_confirmation_input_and_route_parent_task_phase_candidate` | The yes/no choice of job j: after its timer, up and down (or the 0x10 button) pick a side, with a sound; the 0x20 button takes it (yes for side 0, else no) |
| `set_first_matching_record2e_and_emit` | The enemy of group (its number sub in it): unk2E = v, told on |
| `display_two_cached_confirmation_strings` | Draws the two lines D_0070E280[0] and [1] at (0x188, 0x198) and (0x1D0, 0x198) in color |
| `emit_grid_sized_rectangle_from_signed_coordinates_candidate` | Draws a box in color round w by h cells of 24 at x, y |

### [not_sorted_yet_16.c](not_sorted_yet_16.c)

| Function | What it does |
|---|---|
| `func_005457D0` | In scenario 0x1C, room 0x21, sets the event flag that goes with object 0 or 1 of kind 0x13 |
| `release_room_gated_effect_resources` | Releases an effect's matrix records and returns its slot to the pool |
| `activate_first_linked_entity_kind6a_then_recycle_task_candidate` | Sends the first live kind-0x6A entity its command, then frees the calling task |
| `func_00575030` | When hook 0 is set, draws one of two boxes by its job's halfword at 0xC, and clears the hook |
| `begin_negative_x_acceleration_after_signed_timer_expiry_candidate` | Lets the sliding model go on until its wait is over, then sends it back along x with a growing speed (from -1, at most -9) for 180 frames |
| `apply_x_displacement_to_bound_pose_and_linked_entity_candidate` | Copies the sliding model's matrix from the room, moved along x by dx, and gives dx to the thing linked to it when that one is shown |
| `clear_matching_notification_and_reset_selected_player_request_candidate` | Stops camera n when it is the one in use and takes back our player's pending interaction |
| `func_00590AE0` | The full angle of view for x (0 counts as 1): twice the arc tangent of D_00239EA4 / (D_00239EA0 \* x), times D_00239EA8 |
| `spawn_yaw_effect5c_then_selector5_directional_burst_candidate` | Puts effect 0x5C at pos, turned to yaw, and a burst of effect 0x19 the same way |
| `Eff_SpawnTurned5cPairs` | Spawns effect 0x5C at pos turned by yaw, three rotated pairs of effects 0x3C and 0x3D, and optional sound sfx |

### [not_sorted_yet_17.c](not_sorted_yet_17.c)

| Function | What it does |
|---|---|
| `construct_context_attached_type15_effect_with_random_counter_candidate` | (A poisoned player) its effect |
| `func_005AEA90` | The effects some items carry (a glow and the like), started on their thing o |
| `construct_actor_attached_type32_effect_unless_definition_excludes_candidate` | Starts t's effect n (a kind 0x32 effect following t), except for type 1's flagged variants |
| `test_resource_below_capacity_and_available_compatible_inventory_quantity` | Whether o can load the weapon in slot now (not full, and ammunition of its kinds at hand, select_actor_inventory_slot_compatible_with_resource_candidate) |
| `update_local_actor_resource_pose_pitch_candidate` |  |
| `func_00554740` | Sets effect p up as kind 0xF, entry k of D_006D5660 (with b), for owner |
| `func_00553300` | An effect's update: step 0 takes its owner's position as its offset and waits 10 frames in step 1, then ... |
| `func_00553990` | An effect's update: step 0 lowers its z by 400; step 1 counts unkC down while unk116 is clear |
| `spawn_effect55_and_scene_position_response_then_count_down_hidden_pose_work` | An effect's update: step 0 hides it, makes effect 0x55 at its position and tells its owner (create_orange_light_task); after 0x4B frames it sets bit 0 of ... |

### [not_sorted_yet_18.c](not_sorted_yet_18.c)

| Function | What it does |
|---|---|
| `service_linked_contact_packets_dispatch` | File 2: 331 of 445 instructions differ |
| `reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate` | Clears o's hits for the frame and, unless it is still in its hit wait (0x32; 0xFF: never), lists it among the targets (when it has a hit shape, 0x1D8) |
| `transform_terminated_model_joint_collision_points_into_world_xyz_candidate` | Where o's hit spheres are this frame (into 0x1DC, their number into 0x1E0), by its bones |
| `transform_terminated_collision_points_by_actor_matrix50_candidate` | The same for a thing, by its own matrix (0x50) |

### [not_sorted_yet_19.c](not_sorted_yet_19.c)

| Function | What it does |
|---|---|
| `restore_packet_response_serial` | Copies the response serial of a packet into the actor (and its linked partner) and clears four related bytes |
| `allow_narrow_action_interrupt_only_when_ce2_bit80_and_control_mask440` | Tells whether the actor may break off its action: when idle in a zone, or when a control in mask 0x440 is pressed and its policy allows it |

Drafts that do not match the game yet: `collision_proxy_publish_grid_object`.

### [not_sorted_yet_20.c](not_sorted_yet_20.c)

| Function | What it does |
|---|---|
| `apply_nonlocal_class_one_actor_position_correction_until_D90_expires_candidate` | An NPC being pushed (0xD80 a frame for 0xD90 frames, ending at 0xD74): 2 while it lasts, 1 on its last frame, 0 when there's none (or it can't be pushed now, ... |
| `schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate` | Every 30 (2-frame) ticks, in its kind's slot: the NPC's idle pack_actor_transition_selector_message_and_update_local_record_mirror_candidate requests (3 in the ... |
| `classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate` | Where the direction ang lies from o's heading: 3 within w either side, 1 behind-left (from 0xA000), 2 right (below 0x6000), 0x15 straight behind |

### [not_sorted_yet_21.c](not_sorted_yet_21.c)

| Function | What it does |
|---|---|
| `initialize_128_room_shared_counter_rows` | Fills every room's 0x18 entries from the difficulty's table |
| `set_remapped_model_slot_style_word` | Sets the script variable that entry i of the script's variable map (its header word 0x8004) names |
| `unbind_model_slot_and_clear_external_pose_pointer` | Clears flag n and its value |

### [not_sorted_yet_22.c](not_sorted_yet_22.c)

| Function | What it does |
|---|---|
| `update_saved_target_band` | Updates the turn error toward the saved target and whether it is in the near band (within 200) or the far band (within 500); tells whether the target is within ... |
| `spawn_job_effects` | Spawns the table effect for each of the job's five selected entries, then clears the job |
| `signal_category_nine_variant` | Sets one of four completion flags of the job's player by a random pick, then the common flag, and ends the job |
| `Job_StepPairVerticalCurve` | Spawns two vertical-curve slot tasks once flag 0x2000 in D_0048AD90[5] is set, waits 30 frames, and sets flag 0x83 |

### [not_sorted_yet_23_f1.c](not_sorted_yet_23_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `FlagTest` | Is event flag n set? (The word is read into a local first: that is the original's operand order.) |
| `tick_four_decimal_digit_code_menu` | The menu of a four digit number: confirm, edit, compare with the code of the game's mode; the right code sets the event flag |
| `tick_four_alphanumeric_code_menu` | The menu of a four character code: each of three codes sets its own event flag (args[0] to args[2]), the third only after flag 0x13; message args[4] + n tells ... |

### [not_sorted_yet_24.c](not_sorted_yet_24.c)

| Function | What it does |
|---|---|
| `tick_item_ui_mode_three_confirmation_and_bounded_flag_publication_candidate` | Shows the question until the player answers: yes sets the story flag, no shows the "nothing happened" line; either way our player is released |

### [not_sorted_yet_25.c](not_sorted_yet_25.c)

| Function | What it does |
|---|---|
| `Bone_InitTreeRoot` | @note: the donor's types and parameter names; see the file comment |

### [not_sorted_yet_26.c](not_sorted_yet_26.c)

| Function | What it does |
|---|---|
| `Display_SetOffset` | Moves the picture by (x, y) |

### [not_sorted_yet_27_f1.c](not_sorted_yet_27_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Effect_UpdateSpinParticle` | Moves a spinning particle: its rotation, its offset (turned by the spin angle) around the base position, the offset's speed and its acceleration; once its ... |
| `release_room_gated_effect_resources_slot` | Releases an effect's matrix records and returns its slot to the pool |
| `func_00547DE0` | Releases an effect's matrix records and returns its slot to the pool |
| `release_room_gated_effect_slot` | Releases an effect's matrix records and returns its slot to the pool |
| `release_room_gated_slot` | Releases an effect's matrix records and returns its slot to the pool |
| `func_00544960` | Places the job's first pose shot and its four optional effects from fixed tables, then clears the job |
| `spawn_random_policy_joint_particle_with_mode_delay_and_parent_floor_candidate` | Starts a particle at an object's joint, coloured by a random pick from a table |
| `construct_type7_local_flight_effect_from_mapped_style_and_matrix_y_axis_bearing` |  |
| `func_00542290` | Places an effect at its weapon's muzzle: the offset and matrix follow the holder's weapon |
| `create_actor_owned_effect_channel_from_mode_variant_pair_candidate` | Creates an effect owned by an actor, picked by its mode and variant, at a position and optional matrix |
| `coordinate_two_scene_curve_children_proxy_visibility_completion_counts_and_cancel_flag_candidate` | Runs the two scene-curve child tasks: starts them, shows the proxy while they finish, and releases them when cancelled |
| `tick_alternate_work_six_room_proxy_return_pose_and_actor_completion_candidate` |  |
| `spawn_yaw_pair_and_surface_adjusted_effect3e_candidate` | Spawns two effects at a rotated offset and a third one on the floor beneath it, with an optional sound |
| `tick_owner_effect_flags_for_periodic_single_and_six_or_ten_joint_bursts_candidate` | Runs an effect's owner-driven bursts: a single burst every 15 to 30 frames, and six or ten joint bursts each frame; ends the effect when the owner is gone or ... |

Drafts that do not match the game yet: `tick_work_player_flag_gated_confirmation_then_numeric_action_and_message_candidate`, `tick_work_three_choice_flag_dependent_confirmation_and_spatial_sound_candidate`.

### [not_sorted_yet_28_f2.c](not_sorted_yet_28_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00548740` | Starts a thing's action group: refreshes its distance and direction to its target, runs the action's handler, and flags it by whether it still has hp |
| `func_00548D70` | Enters action state `state`, remembering the previous one; in action 1 it also picks a random variant and wait |
| `func_0054D870` | Returns 0 |
| `func_0054D880` | Returns 0 |
| `func_005510E0` | While this machine owns the enemy's room, counts its wait down and then runs func_00551360 and starts a new one of 3 to 5 seconds |
| `func_00553FE0` | Drops a task by 51 units a frame, with the effect of func_005B3640 at the start; once it is below the floor, plays sound 1 there (moving its owner for the ... |
| `func_005540D0` | Plays sound 0x36 when triggered (at most every 15 frames) and ends when its event flag bit is set |
| `func_005541A0` | Plays sound 0x88 or 0x89, at random, at its position each time it is triggered, and ends when its timer runs out |
| `func_0058E210` | Ends the job |
| `func_0058E220` | Ends the job |
| `func_0058F830` | Task of a special item's text (File 1's update_item_text_task): asks for confirmation with the item's name and prompts shown; on yes it notes the item among ... |
| `func_00590380` | Finds the character's job that runs the function at D_00718828, marks it (unk7[0]) and steps it with func_00590010 |
| `func_005905F0` | Ends the job |
| `func_00590760` | Ends the job in the character's slot 7 when it is of kind 1 (offline each character has its own jobs, online ours are the first) |
| `func_0059BBC0` | Empty function |
| `func_0059E380` | Kills a character: puts it down (action 4), drops what it holds and tells the others |
| `func_0059F680` | Passes its arguments on to func_0059D490 |
| `func_005A39E0` | Runs a step for the actor in action 1, substate 0xBA or action 4, substate 9 |
| `func_005A3A60` | Turns six of the reactions to a hit into the plain one (0) for a character that carries item 0x1A4, or for everyone on difficulty 0 while bit 8 of unkC6 is ... |
| `advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate` | Advances the four motion channels of an actor by a speed, blends them and sets its motion flags |
| `classify_actor_yaw_relative_to_queried_surface_up_axis_projection_candidate` | The slope of the floor ahead of the actor against its heading: 0xFF with no kind-1 floor ahead, else 2, 0 or 1 by the turn between them |
| `Char_TakeStepMove` | Takes the character's forward step (at most 10) from its motion |
| `func_005A90B0` | Passes its argument on to func_005A7D80 |
| `resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate` |  |
| `func_005AB090` | Follows effect `id`; when the effect's height first drops to the watched level, plays one of two sounds at its position |
| `func_005AB650` | Follows effect `id`; plays one of two sounds when the halfword at 0xF6 of the effect equals the watched number |
| `func_005ABAE0` | Takes one off the counter of the owner's kind and, once that runs out, ends the task on the next frame; ends it at once when the owner is gone or dead, or ... |
| `func_005B0640` | Starts effect 0x41 at bone bone's position (and o's height), scaled by scale unless that is 1 |
| `spawn_surface_effect89` | Puts effect 0x89 2 units above the floor of kind 0x81 found from 300 above pos, when there is one |
| `func_005B1E80` | Puts effect 0x1E for 300 frames 3 units above the floor of kind 0x81 found from 200 above pos, when there is one and the character is at or below it |
| `func_005B2850` | Starts effect id as func_005B2910 does, scaled by scale unless that is 1 and tinted by tint when given: three values, then a size that is used unless it is 1 |
| `func_005B2910` | Starts effect id at ofs from matrix m, or at the origin, after `life` frames when that is not 0; returns it |
| `f2_func_005B3980` | Starts effect 0x6D at pos, and a second effect made from resource 0x75 (kind 0x35) with a random wait of up to 9 |
| `func_005B3E80` | Starts three effects around pos: one 30 above it (0x87) and two at it (0x92), the last held for 3 frames |
| `MotionEvents_005B4070` | Motion events of things of kind 0x29: the sounds, footsteps and attacks of each motion as its listed frames pass; variant 1 (0xBD2) has sounds of its own and ... |
| `func_005B78E0` | Runs the handler for the actor's current substate when it has a target |
| `func_005B7EA0` | Moves a thing by its velocity and acceleration and spins it about X; when its time is up, stops it, starts motion 0xC and goes to the next step |
| `func_005B7F70` | Moves a thing by its velocity and acceleration and, when its motion ends, turns it round, starts motion 7 and sends it to action 1, substate 8 |
| `func_005B8F80` | When the actor's timer is set and it has fallen to its resting height, runs its landing step and clears the timer |
| `func_005B99D0` | Picks the next action of an enemy that has a target: action 1, substate 0xA, while its countdown runs; substate 8 when its interest is under 250, the target's ... |
| `func_005B9B60` | Reads the enemy's step when it has a target and is in action 1; nothing uses it |
| `func_005B9B90` | Sets the actor's timer from its action: the preset wait in action 1 step 0, or a random two to ten seconds scaled by the frame rate in step 8 |
| `func_005BA0A0` | Shows either model part 0 or part 1 by the second motion: part 1 in motions 0x64 to 0x6A, in 0x12C and 0x12D before frame 1 and in 0x96 before frame 10; part 0 ... |
| `func_006200B0` | Runs the actor's per-step handler (the table entry for its second action byte) unless flag 4 of its status is set |
| `func_00674F70` | Sends the one-shot actor event 2 when the actor is of type 0 or 8 and has byte 0xBBF set, event 0 otherwise |
| `func_00675690` | Starts the actor going for a target: unless its byte at 0xBB4 is 1 it calls func_00604750 with its values at 0xBE4, 0xBE8, 0xCA8 and 0xD6D, shows the actor, ... |
| `func_006757D0` | Runs the handler for the actor's current phase |
| `func_00675C80` | Empty function |
| `func_00675C90` | Empty function |
| `func_00675CA0` | Runs the handler for the actor's current phase |
| `func_006793E0` | Shows the actor and runs its per-state handler, but only for state 0xB or when it has a target |
| `func_006B3500` | Whether a character is still a target: not in status 8 or 0x400, not out of the game, and not in the state test_actor_category_two_substate_forty_one_candidate ... |
| `func_006B37F0` | Whether this player owns the actor's room, where the session asks for an owner |
| `func_006E6F10` | Ends the job |
| `func_006FA230` | Runs the handler for the actor's type |
| `func_0070A270` | In step 0 advances the step, hides the actor and starts motion 0x66 on all tracks |
| `func_007120D0` | Ends the job |
| `func_00712780` | Ends the job |
| `func_00713EC0` | Runs the handler for the actor's type |
| `func_007147F0` | Empty function |

### [not_sorted_yet_29_f1.c](not_sorted_yet_29_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `PoseAt` |  |
| `track_room_counter_in_two_callback604b30_children_candidate` | Follows one counter of a room: starts two child tasks, wakes them when the counter changes (the second also sounds 0x8C), and when they are done sets its event ... |
| `set_actor_primary_seven_and_substate` | Puts the actor in action 7, substate 1 or 0 depending on a threshold in its field at 0xAD0 |
| `conditionally_enter_actor_primary_three` | Puts the actor in action 3, substate 2, when the flag is 0 |
| `refresh_actor_6d_alignment_quaternion_and_commit_movement_candidate` | Copies the actor's position into its matrix when it is in action 1, substate 7, and rebuilds its up-direction alignment |
| `select_actor_6d_primary_one_secondary` | Puts the actor in action 1, substate 8 |
| `place_actor_from_last_matching_category_one_scene_record_candidate` | Places an actor where the last scene record of a category says (position, facing, action and timer by the record's kind) and sets the record's event flag; kind ... |
| `tick_slot_x_curve` |  |
| `start_actor_category_six_selected_player` | Starts the category-6 actor's link with the selected player: plays its sound and records the player in the linked proxy |
| `emit_actor_category_seven_five_optional` | Spawns the effect for each of the five optional slot indices (1-based) a job carries, then clears the job |
| `compare_four_task_digit_bytes_against` | Tells whether four code digits match the four digits stored in the task |
| `write_four_digit_template_glyphs` | Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit |
| `wait_actor_category_twenty_scene_flag` | Job step: waits for scene flag 0x8000, plays sound 0x38 once and ends the job |

Drafts that do not match the game yet: `emit_position_bursts_when_room_counter_crosses_eighty_and_zero_candidate`, `emit_alternate_position_bursts_on_room_counter_thresholds_candidate`, `collision_proxy_dispatch_class_zero_pending_interaction_or_task_mode_candidate`, `tick_actor_category_five_scene_and_actor_vertical_offset_candidate`.

### [not_sorted_yet_30_f2.c](not_sorted_yet_30_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00548E30` | Starts the motion on all tracks when the actor is not already in it, otherwise steps the animation |
| `func_0054B4F0` | Puts in out where a character that moves from ref to pos ends up: pos, or what func_0068C650 makes of it when objects are placed in the room and ref is 50 to ... |
| `func_0054D5E0` | Puts the actor in action 1, step 0xDA, saves its start position and sends its state to the other players |
| `func_0054D650` | Puts the actor in action 1, step 0xDC, saves its start position and sends its state to the other players |
| `func_0054D890` | Returns 0 |
| `func_00554250` | Counts down an effect's timer; when it runs out, or when byte 0x116 is set, gives the effect's pool record back |
| `func_00583B00` | Puts the actor in action 1, step 7 |
| `func_0058DD90` | Puts the actor in action 1, step 7 |
| `func_0058EB60` | Whether our player has status 0x4000000 or 0x8000000, or byte 0x1E of the game state is set |
| `func_0058EBD0` | Whether byte 0x1E of the game state is set or our player has status 0x8000000 |
| `func_0058FD10` | Steps byte unk2A of the enemy set of the enemy in D_3896D0 by one (dir 1 up, 0 down), unless it is unused (0xFF) or unkC7 of the game state is off |
| `func_0058FF80` | Job: once, gives the character the place to stand and heading of entry args[0] and publishes that entry's interaction code |
| `f2_func_005902F0` | Job: tells whether another player is in action 1, step 0xC5 or 0xC8, when args[0] has bit 0; otherwise 0 |
| `Room_RunSpecialStep` | Runs the step some rooms have of their own: the actor event record in room 0xF, func_00590760 in 0x1B, 0x1D and 0x1E |
| `func_00595390` | Starts the callback task that runs func_005AAB90 with the given arguments, flagging byte 0x3B31F7 while it exists |
| `func_0059BC20` | Zone callback: clears the zone's byte 0x3C |
| `func_0059C0B0` | Zone callback: for a player we control, starts job 9 in slot 8 with the zone's byte 0x44 and word 0x40 |
| `func_005B27F0` | Starts the effect func_005B2910 makes and, when `scale` is not 1, gives it that scale |
| `func_005B2BF0` | Spawns effect 7 at the point 3 above the floor under pos, lasting 0x5A |
| `func_005B3640` | Starts effect 0x5F 424 units below o, with flag 0x10000 of its first part off |
| `f2_func_005B3B70` | Makes effect 0x24 or 0x25, at random, at other's point 0x200 and links it to other (its target) and to self |
| `f2_func_005B3E00` | Makes effect 0x8B at self's position, turned to other's heading, and links it to self (its target) and other |
| `func_005B7920` | Runs the handler for the actor's current step (six steps) |
| `func_005B79C0` | Moves to the next phase, clears the actor's tilt, sets a countdown and a speed and starts motion 9 |
| `func_005B80E0` | Runs the handler for the actor's current step (six steps) |
| `rotate_variant_e_followup_state_using_category_cycle_candidate` | Picks the actor's next substate by cycling through its table at random and puts it in action 1 |
| `func_005B9910` | When the actor has a target, saves its state and picks a route action from a table, or sends it to action 1, substate 7 |
| `func_005B9AF0` | Saves the actor's action and substate, enters a new action and substate and sets its control value (0x20 in action 10, 1 otherwise) |
| `func_005BA600` | Puts the actor in action 1, step 0xD |
| `reset_variant_f_base_motion_with_action4_special_case_candidate` | Starts motion 0xB from frame 50 in action 4, otherwise motion 0 |
| `refresh_variant_f_contact_and_priority_target_returning_boolean_candidate` | Picks the actor's target and checks its contact; returns 1 when either finds something |
| `func_005BD6A0` | Puts the actor in action 1, step 7 |
| `func_005DAA80` | Puts the actor in action 1, step 0x12 |
| `func_005DFD30` | Puts the actor in action 1, step 8 |
| `func_005E4B40` | Puts the actor in action 1, step 8 |
| `func_005F6260` | Runs func_005B0640 with 5 and the constant at gp-0x7E94 once the actor's animation event crosses `frame` |
| `func_005FFBC0` | Puts the actor in action 1, step 0xF |
| `func_00601A00` | Sets flag 0x1000 of the actor |
| `func_00601B90` | Sets flag 0x1000 of the actor and its byte at 0xBE8 |
| `func_006783D0` | Runs the handler for the actor's current phase |
| `func_00679160` | Runs the handler for the actor's current phase |
| `func_006794E0` | Moves the actor to its next sub-step and sets its timer at 0x10 to a second |
| `func_006B18B0` | Puts the actor in action 1, step 8 |
| `func_006B2E80` | Sets the actor's flags, runs the handler of its current action and sends the action it chose (0xC54) |
| `func_006B2F00` | Puts the actor, hidden and with a health of 1, in action 1; its timer runs out after one update |
| `func_006B2F30` | Runs the handler for the actor's current substate |
| `func_006B2F50` | While the room check passes and the action step is 0, counts down the wait; when it ends, picks a target slot: with one found it starts action 2, otherwise it ... |
| `func_006B3010` | Runs the handler for the actor's current substate |
| `func_006F18C0` | Flags the actor's slot and runs the handler for its current substate |
| `func_006F1A10` | Sets flags 0x209 on the actor and its byte 0x32 to 0xFF, then runs the handler for its current substate |
| `func_006F1C10` | Remembers the actor's action and step, then picks its new step: 2 once event flag 0x55 is up, 0 within 70 units of a fixed point, else 1, and starts action 1 |
| `func_006F1CB0` | Saves the actor's action and step, starts the given ones with their timers (func_006F1D20) and sets its message number (0xC54) to 1 |
| `func_006F1D00` | Does nothing for this kind except read the target and action bytes |
| `func_006F1D20` | Clears the actor's two counters at 0xC and 0xE, then in action 1 sets 0xE from func_00603480 (step 0) or to 90 (step 1) and runs func_006F1D00 |
| `func_006F1FE0` | Sets the actor's flags unk54A to 1 and unkC94 to 0x209, then runs the handler for its current action |
| `func_006FDD90` | Calls func_005B1210 with the 0x10-byte entry of D_0074FEE0 that byte 4 of its task picks, then ends with func_005436F0 |
| `func_0070AB70` | Hides the actor |

Drafts that do not match the game yet: `load_relative_collision_proxy_records_and_type_specific_room_state_candidate`, `collision_proxy_publish_room_grid_contact_after_facing_admission_candidate`.

### [not_sorted_yet_31_f1.c](not_sorted_yet_31_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `advance_forward_falling_pose_effect_and_request_owner_sound_on_floor_contact` | Per-frame task of a falling-pose effect: the first step starts the fall (speed -2 and the floor height under it); the second moves it forward by 1.5 times its ... |
| `request_actor_bone_offset_child_resource64_with_callback580230_candidate` | Starts a child render effect at the offset D_006D54F8 turned by its target's yaw and carried by one of the target's bone matrices (bone 14, or 21 when the ... |
| `func_00547E10` | Plays the effect's start sound once, then casts a segment 30 units down from pos onto the floor; on the first hit it marks the effect and starts the splash ... |
| `follow_linked_resource_pose_until_contact_loss_or_owner_stop_flag` | Per-frame task: copies the linked item's muzzle position and matrix until the item is gone or its owner's flag 1 is set, then marks the effect done and clears ... |
| `sample_joint_effect_children_and_advance_two_step_render_counters` | Refreshes the matrix an effect follows, samples each of its parts into the part flags, then steps its two render counters by 2; returns 1 when the countdown ... |
| `select_animation_window_followup_phase_before_narrow_control_interrupt` | Tells whether the action may move on: in step 2 or 5 a press of control 0x20 picks the next step (3 or 6 inside the animation's frame window, 10 or 11 outside ... |
| `task_copy_anchor_matrices_and_apply_motion_window_scale_for_f7_candidate` | Copies the source actor's pose matrix into the owner's two matrix slots, scaling the first by a factor that follows the owner's animation frame, then offsets ... |
| `func_005524F0` | Creates a shot of weapon `item` for an actor in the current room, flying by the given matrix, position and angles for 180 frames |
| `create_secondary_follow_work_then_walk_pose_on_floor_with_fixed_offset` | Per-frame task: the first step makes the secondary follow work (or frees the effect when none can be made) and sets its timer; then it moves by the fixed ... |
| `construct_room_local_pose_work_from_preset_without_initial_descriptor_attachment` | Creates a shot of weapon `item` in the owner's current room, from a position, matrix and four turn angles, with a kind and a second byte of its own; no contact ... |
| `Eff_SpawnBoneFollow65` | Spawns child effect 0x65 at the target enemy's bone offset (bone 14 or 21) and binds its matrix records |
| `Eff_StepBoneFollow65Children` | Emits child effects 0x66 at the work matrix offset and 0x67 snapped onto the floor beneath it |

### [not_sorted_yet_31_f2.c](not_sorted_yet_31_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `IdS32` |  |
| `IdF32` |  |
| `func_00547E10` | Plays the effect's start sound once, then casts a segment 30 units down from pos onto the floor; on the first hit it marks the effect and starts the splash ... |
| `Effect_UpdateSpinParticle` | Moves a spinning particle: its rotation, its offset (turned by the spin angle) around the base position, the offset's speed and its acceleration; once its ... |
| `update_camera_adjusted_effect` | Updates an effect with child records: its first frame takes the owner's value and copies its offset to its position; each frame it samples every child (moving ... |
| `func_005511A0` | Keeps the enemy from being hit and counts its timer down; after it has passed zero, sets event flag 0x2C as ours unless it is set already |
| `func_005512F0` | Resets the delay of every active thing of kind 0xB or 0xE in the room pool to one second of frames |
| `launch_pose_arc_toward_selected_actor_then_emit_four_landing_children` | Launches a pose effect in an arc toward the selected actor (state 0), then moves it along the arc until it reaches the floor (state 1): there it makes a sound, ... |
| `func_005542A0` | Waits `wait` frames, then ends the task once its bit in the flag words at the start of D_0048AC10 is set |
| `func_0057E6D0` | Tells whether id has its bit in D_00718200; in scenes 0x15 to 0x17 only 0x29 and 0x2B count |
| `dispatch_ce_three_motion_indexed_surface` | Plays the footsteps, sounds, attacks and effects of the motions 0x65 to 0x68, 0x12C to 0x135, 0x172 and 0x174, and the footsteps of the second motions 0x11F, ... |
| `dispatch_ce_four_motion_indexed_surface` | Plays the footsteps, sounds, attacks and effects of the motions 0x65 to 0x68, 0x125 and 0x12C to 0x130; motion 0x12C starts with one of two sounds at random |
| `dispatch_ce_five_motion_events` | Plays the footsteps, sounds, attacks and effects of the motions 0x65 to 0x68 and 0x12D, whose attack depends on the action step |
| `dispatch_ce_six_primary` | Plays the footsteps, sounds, attacks and effects of the motions 0x65 to 0x68, 0x12C to 0x133, 0x172 and 0x174, and the footsteps of the second motions 0x11F to ... |
| `dispatch_ce_eight_motion_surface` | Plays the footsteps, sounds, attacks and effects of the motions 0x65 to 0x68 and 0x12C to 0x131 |
| `Char_TurnToward` | Turns the character toward the point in unkFDC (mode 2: away from it), eased, at most 0x400 a frame |
| `Npc_WayWalkTo` | Way 1: walks to the point in unkFDC (Char_GetStepToward picks the step: 3 walking on, 1 and 2 turning, 0x15 ...), then stands once within 20 units of it |
| `DoorZone_TouchPrompt` | A character stands on a door's trigger zone: by its kind it gets the door's prompt (message, heading and model) and, for the local player, the room change and ... |
| `adjust_model_root_y_from_reference_joint_height_and_actor_scale_parameter_candidate` | While the head bone is more than D_00239E8C above the feet, sets the root bone's 0x74 by how far, scaled by unkAA8 and the character's size (never below the ... |
| `func_005A8840` | Clears a 12-byte local buffer; nothing reads it afterwards |
| `func_005A8880` | Fills the 128 by 32 halfwords at D_00470090 + 0x2F00 with the value D_007253B0 gives for the difficulty |
| `query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate` | Sweeps the point `ref` (on the actor's skeleton, or its own bone) from where the record last saw it to where it is now: against the actor grid (kind 1, twice ... |
| `spawn_node_surface_effect` | Spawns the actor-owned surface effect where the node of the thing's model is, if the floor under it is surface 0x81 (or any for mode 1); mat, when given, turns ... |

Drafts that do not match the game yet: `func_0059BF30`.

### [not_sorted_yet_32_f1.c](not_sorted_yet_32_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `select_primary_motion_and_secondary_motion_id_then_blend_both_channels_candidate` | Starts motion id on the primary channel, loads motion id2's two layers from its set and blends the channels by w |
| `advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate` | Advances the four motion channels of an actor by a speed, blends them and sets its motion flags |
| `classify_actor_yaw_relative_to_queried_surface_up_axis_projection_candidate` | The slope of the floor ahead of the actor against its heading: 0xFF with no kind-1 floor ahead, else 2, 0 or 1 by the turn between them |
| `resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate` |  |
| `request_positional_sound_and_smooth_gain_pan_changes_over_four_updates_candidate` | Per-frame task of a sound that follows a position: the first call starts the sound at the volume and pan the listener's position gives; later calls ease the ... |
| `create_room_surface_tagged_lighting_record_at_selected_actor_interaction_proxy_anchor_candidate` | Builds a light from the preset at D_006D7A20 and binds it to the room surface under the door that the selected player view points at, placed at the actor's ... |
| `query_owner_bound_segment_against_scene_and_actor_regions_with_contact_effects_candidate` | Sweeps an owner-bound segment against the scene and the actor regions, ends it at the first hit and records the contact |
| `spawn_actor_effect82_with_mode_selected_multiplicity_candidate` | Makes an effect at an actor; with mode 2 it makes two more, each a random height above it, at half size |
| `func_006C7740` | Runs the handler for the actor's type: the idle handler when the game is idle and the actor has a part set, the normal one otherwise |
| `func_006CC440` | Spawns an effect for each of a job's five arguments that is set, plays a sound and ends the job |
| `Char_BlendTwoMotions` | Applies motion ref1 on the primary channel, unpacks ref2 across the secondary channels, and blends both by w |
| `Item_FollowBoneBasis` | Aligns an attached item's matrix and position to a normalized bone basis and scaled offset on character o |
| `tick_signed_byte_counter_and_emit_actor_node_effect69_candidate` | Counts down a signed byte timer on enemy o and spawns blood-drip effect 0x69 on one of its bones when negative |

### [not_sorted_yet_33_f2.c](not_sorted_yet_33_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0054D8A0` | Plays one motion of action 0x25 and ticks its animation |
| `func_0054D990` | Plays another motion of action 0x25 and ticks its animation |
| `request_actor_bone_offset_child_resource64_with_callback580230_candidate` | Starts a child render effect at the offset D_006D54F8 turned by its target's yaw and carried by one of the target's bone matrices (bone 14, or 21 when the ... |
| `func_005A3510` | Sets up an actor whose health is gone: flags it, stops its motion, requests its room owner and plays its death sound |
| `func_005A35F0` | Sets up an actor whose health is gone: flags it, stops its motion, requests its room owner and plays its death sound |
| `func_005B6080` | Plays motion 3, then at each loop either picks the next state, or counts down a wait while it looks for a target |
| `func_005B61E0` | Plays motion 4, then at each loop either picks the next state, or counts down a wait while it looks for a target |
| `func_005BD5C0` | When the actor's saved action is 1 and its step one of the first seven, works out the way and the turn back to the saved position and which of two ranges it is ... |
| `func_00709610` | Sets the actor's flags (unk54A to 0x17, 0x309 in unkC94) and its byte 0x32 to 0xFF, then runs the handler for its current action |
| `func_00714200` | Resets the actor to kind 3 and tells the other actor to wait for an interaction (code 5) |
| `Eff_SpawnBoneFollow65` | Spawns child effect 0x65 at the target enemy's bone offset (bone 14 or 21) and binds its matrix records |
| `Eff_StepBoneFollow65Children` | Emits child effects 0x66 at the work matrix offset and 0x67 snapped onto the floor beneath it |

### [not_sorted_yet_34_f1.c](not_sorted_yet_34_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `dispatch_ce_six_primary` | Requests the footsteps, sounds, effects and attack and collision events of the actor's motions as their listed frames pass |
| `dispatch_ce_eight_motion_surface` | Requests the footsteps, sounds and effects of the actor's motions as their listed frames pass |
| `dispatch_ce_five_motion_events` | Requests the footsteps, sounds, effects and attack and collision events of the actor's motions as their listed frames pass |
| `func_00588680` | Links the linked proxy to the local player's actor slot, then clears the job |
| `DigitCode` | The two-byte character code step places after the pair's first one |
| `func_00586E40` | Fills the four cells of the code line: the selected one in the highlight style, each with the glyph code of its digit |
| `choose_flag_owner_from_random_branch_or_admitted_actor_rooms_candidate` | Picks which player an event belongs to (a random one in the 0x18 branch, else the first partner in one of the five rooms), sets the event and player flags for ... |

Drafts that do not match the game yet: `collision_proxy_classify_kind_two_room_mask_contact_and_publish_target_candidate`, `collision_proxy_publish_grid_object_interaction_mode_two_and_yaw_candidate`.

### [not_sorted_yet_35_f2.c](not_sorted_yet_35_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0054DA80` | Plays one motion of action 0x25 once, then returns the actor to its standing action and motion 0x2050 |
| `func_005B10D0` | Starts effect 0x62 at ofs with a random turn about Y, counting down `life` first, scaled by scale unless that is 1 |
| `func_005B3A50` | Starts the effect group a request names: kind 0 the one func_005B2C80 makes, kind 1 effects 0x81 and 0xC2 (the second held for 3), kind 2 effect 0x41 counting ... |
| `func_005B3BF0` | Starts effect 0x62 at a random point near the matrix (42 to 57 across and 109 to 140 up in its own frame), moved 30 units along the direction func_00340410 ... |
| `func_005B3F50` | Starts three ground effects (0x28 with a random spin, 0x29, 0x2A) 1 above the floor under the thing's point moved by ofs, all turned a quarter about X and Y |
| `func_005B85D0` | Plays motions 0x18, 0x14 and 0x16 one after another, then 7 from frame 20, and hands over to action 1 step 8 |
| `func_005B9640` | Hides the actor and sets its flags and opacity for the hidden state |
| `func_005BA1B0` | Moves an enemy by its velocity (0x4E4) turned to its heading, at its x and z scale unless bit 3 of unk54A is set (which this clears), and times the factor at ... |
| `func_005BB0D0` |  |
| `func_005BBA40` | Starts motion 0xA with linked effects and a sound, then sends the actor to action 4 when the animation ends |
| `func_005BBAF0` | Starts motion 0xB with linked effects and a sound, then sends the actor to action 4 when the animation ends |
| `func_0070B2B0` |  |

### [not_sorted_yet_36_f1.c](not_sorted_yet_36_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `set_actor_primary_one_substate_twenty` | Puts the actor in action 1, substate 0x25 and clears its step |
| `clear_actor_category_two_record_adapter` | Calls Job_Clear with its arguments |
| `tick_actor_category_four_4x4_xor_mask_puzzle_candidate` | Runs the 4x4 light puzzle task: pad presses move a cursor and flip a pattern of lights; all lit sets an event flag |

Drafts that do not match the game yet: `func_00571900`.

### [not_sorted_yet_37_f2.c](not_sorted_yet_37_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `advance_forward_falling_pose_effect_and_request_owner_sound_on_floor_contact` | Per-frame task of a falling-pose effect: the first step starts the fall (speed -2 and the floor height under it); the second moves it forward by 1.5 times its ... |
| `func_0059E430` | Puts the actor in action 1, substate 0 and starts motion 0x2050 |
| `request_positional_sound_and_smooth_gain_pan_changes_over_four_updates_candidate` | Per-frame task of a sound that follows a position: the first call starts the sound at the volume and pan the listener's position gives; later calls restart it ... |
| `select_variant_f_motion_or_tick_when_already_selected_candidate_005BCC30` | Starts motion from frame start, blending over 10 frames in action 1; the same motion just runs on |
| `func_006F1A40` | Starts a step in its first phase and steps the animation in its second |
| `func_006F1F50` | Starts the given motion (with a blend unless the actor is in action 0) or ticks it when it is already playing |
| `func_0070A0A0` | Saves the actor's previous position and rotation, then runs its action handler |

### [not_sorted_yet_38_f1.c](not_sorted_yet_38_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_bound_model_slot_horizontal_keyframe_task_and_parent_completion_candidate` | Moves a bound model slot along a keyframed horizontal path, tells the task that spawned it when each part is done, and releases the slot at the end |
| `close_selected_task_resource_and_clear_actor_session_state_candidate_006C9AE0` | Clears the task's claim on the selected session slot, publishes code 0 for the local player's actor, drops the task's player flag and frees the job |
| `emit_actor_category_fourteen_two_position_actor_and_effect_bundle_candidate` | Spawns the category-fourteen pose work and child render work at the job's selected one of two preset positions, plays sound 0xC6, adds the blue light and frees ... |

### [not_sorted_yet_39_f2.c](not_sorted_yet_39_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005B5C60` | Idles with motion 0 for a random number of loops, then picks the next idle step (rotate_variant_e_followup_state_using_category_cycle_candidate) |
| `func_005B5DE0` | Idles with motion 1 once, then picks the next idle step (rotate_variant_e_followup_state_using_category_cycle_candidate) |
| `func_005B5F30` |  |
| `func_005B64D0` | Idles with motion 6 for a random number of loops, then picks the next idle step (rotate_variant_e_followup_state_using_category_cycle_candidate) |
| `func_005B6650` | Starts motion 7, then moves the actor to action 1, substate 8 once it passes frame 20 |
| `func_005B6EA0` | Slides the actor up to a height limit while its rotation eases back, then moves to action 5, substate 3 |
| `func_005BA330` | Moves a thing by its velocity turned to its heading plus its push, clears both, and copies the new position into its matrix |

### [not_sorted_yet_40_f1.c](not_sorted_yet_40_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_thing_sound_task` | Task that finds the room thing of its kind and, while that thing's value stays at or above a threshold, plays one of two sounds at its position; state 2 ... |
| `tick_slot_turn_task` | Task that turns a model slot's pose a quarter step a frame in the direction its owner's state asks, places the pose at the slot's table offsets and lets go of ... |

### [not_sorted_yet_41_f2.c](not_sorted_yet_41_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Cond_Differs` | Whether a condition's result is not the one its record expects |
| `dispatch_ce_nine_motion_indexed_surface` | Plays the footsteps, sounds and effects of the motions 0x65 to 0x68, 0x125 and 0x12C at their frames |
| `f2_func_0059B090` | Runs a script condition against a character: mode 1 and 2 compare its kind or character number with the value (the result must equal expect), mode 3 is true ... |
| `apply_model_style_override_and_advance_interaction_records_candidate` | Applies the saved model style to the player slots, starts each room record's program once it is pending and idle, and clears the interaction records |
| `start_owned_resource_action_nine_and_request_remote_actor_voice_then_cleanup_models_candidate` | Runs the owner's resource action: starts it at the owner's location, makes the owner's remote actor speak a voice line chosen by its character, and removes the ... |
| `func_005B7E40` | Seeds the idle countdown of an actor from its action: a random span (in frames, scaled by the frame rate) that depends on the step, then sets its facing phase |

Drafts that do not match the game yet: `func_005B9FC0`.

### [not_sorted_yet_42_f2.c](not_sorted_yet_42_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0059F690` | Kills a character with an attack: turns it toward or away from the attacker, plays the motion D_00718EE0 gives for that side, then drops its items and leaves ... |
| `func_0059FE70` | Kills a character with an attack: turns it toward or away from the attacker, plays the motion D_00718F50 gives for that side, then drops its items and leaves ... |
| `f2_func_005A0720` | Kills a character with an attack: turns it toward or away from the attacker, plays the motion D_00718FD0 gives for that side, then drops its items and leaves ... |
| `func_005A1530` | Kills a character with an attack: turns it toward or away from the attacker, plays the motion D_00719020 gives for that side, then drops its items and leaves ... |
| `func_005A1C60` | Kills a character with an attack: turns it toward or away from the attacker, plays the motion D_007190C0 gives for that side, then drops its items and leaves ... |

### [not_sorted_yet_43_f1.c](not_sorted_yet_43_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_selected_player_target_pose_then_room_dependent_countdown_candidate` | Event job: stands our player at point args[2] of D_006D6660 with reaction 0x16, waits (half as long in room 0x13), then sets the event flag args[1] |

### [not_sorted_yet_44_f2.c](not_sorted_yet_44_f2.c)

**File 2 only.**

Drafts that do not match the game yet: `record_hit_on_target`, `func_0054A040`, `record_volume_hit`, `func_0054ADF0`, `collision_proxy_classify_scene_anchor_actor_phase_with_facing_gate_candidate`.

### [not_sorted_yet_45_f1.c](not_sorted_yet_45_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `copy_matching_model_component_parameters_into_instance_component_bank_candidate` | Copies the parameters of the model component with the given id into the matching slot of the instance's component bank |

### [not_sorted_yet_46_f2.c](not_sorted_yet_46_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00678430` | The same as func_00676230, but the second timer ends at zero instead of below it |
| `func_006F1910` | Action handler of a drop: step 0 starts motion 1, step 1 plays it until frame 16 and step 2 lowers the actor by 5 a frame until it reaches the floor (0x170), ... |
| `func_006F1AA0` | Action handler that brings the actor back: steps 0 and 1 play motion 2, step 2 fades it out by 8 a frame, and step 3 puts it at D_0074E9C8 with full health, ... |

### [not_sorted_yet_47_f1.c](not_sorted_yet_47_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `refresh_actor_61c3e0_surface_basis_and_commit_pose_candidate` |  |

### [not_sorted_yet_48_f2.c](not_sorted_yet_48_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate` | Clears the room work area: model slot bindings, style overrides, the model records and the 16 interaction records |

### [not_sorted_yet_49_f2.c](not_sorted_yet_49_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005BA430` | Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus yawOffset, against the room; when it hits, ... |

### [not_sorted_yet_50_f2.c](not_sorted_yet_50_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005B5380` | Starts motion 0, counts down the actor's wait, then chooses its next target action or turn |

### [script_phase_steps_f1.c](script_phase_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `select_scene_list_adx_entries_and_restart_stream_candidate` | Selects the stream entry for each scene key in the list (D_0048BF60), then restarts the retained stream and pauses it |

### [show_or_break_free.c](show_or_break_free.c)

| Function | What it does |
|---|---|
| `func_0055EE70` | While the actor D_0023BE58 is shown, plays motion 2 at its speed; otherwise hides t and puts it in action 5 |

### [variant_e_motion_chain_f1.c](variant_e_motion_chain_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_variant_e_stand_sequence` | A variant E actor's chain of three motions (0x11, 0x14, 0x17): each one starts the next when its animation ends, and the last one changes the actor's action to ... |
| `apply_variant_e_deltas` | Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder unless its first state byte is 2), moves the ... |
| `probe_variant_e_forward` | Traces a segment of `length` forward from a variant E actor's position, turned by its pitch and its heading plus yawOffset, against the room; when it hits, ... |

### [wait_for_player_then_link_sequence_f1.c](wait_for_player_then_link_sequence_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `wait_for_actor_states_d7_d8_then_link_model_sequence_or_start_global_fallback` | Waits until a player enters step 0xD7 or 0xD8 and takes hold of them (action 2 step 0); without one, event flag 0x8000000 starts action 2 step 1 |

Made by `tools/signs.py`.
