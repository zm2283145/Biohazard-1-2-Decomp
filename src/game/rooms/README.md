# Rooms

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **rooms**

**This folder:** Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [collision/](collision) | Floor heights, walls and triangles of the room | 19 |
| [lights/](lights) | Room lighting and fog | 51 |
| [objects/](objects) | Objects in the room, the grid they stand on, and pushing them | 99 |

## Files here

### [bone_tree_setup_f2.c](bone_tree_setup_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `init_bone_tree_mode2` | Builds a bone tree from skeleton `skel` by calling Bone_InitTree with mode 2 (its third argument, which it does not use, is 0) |
| `init_bone_tree_mode1` | Builds a bone tree from skeleton `skel` by calling Bone_InitTree with mode 1; the caller's third argument goes on unchanged (Bone_InitTree does not use it) |

### [door_init_slot_program.c](door_init_slot_program.c)

| Function | What it does |
|---|---|
| `Npc_SendRouteArrivePacket` | Samples an enemy set's arrival point, sends packet 0x3A to other players, and refreshes its active enemy |
| `start_door_slot_program_from_zone` | Chooses a room door slot's program sequence from its door zone, binds its pose, and primes step 1 |

### [door_slot_motion_f1.c](door_slot_motion_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `start_door_slot_program_for_character` | Claims the slot of the door model for the character going through it and starts the program the character's door action asks for |
| `func_00683D40` | Does nothing in File 1; File 2 starts the program of the door's slot from the same place |
| `task_slide_door_slot_along_z` | Slides the door's model along its own z by the curve of the character's motion group, asking for the curve's sounds as the frames pass; at the end the task ... |
| `task_swing_door_slot` | Swings the door's model about the vertical axis by the curve of the character's motion group, asking for the curve's sounds as the frames pass |
| `set_door_slot_pose_from_first_key` | Sets a door slot's pose from the first segment of its curve at the slot's time, without stepping the slot: the model slot's matrix is turned, slid or lifted by ... |
| `task_slide_door_slot_in_two_moves` | Slides the door's model along x by a keyframed curve (the second pair of the move lists), tells the task that started it when each part is done, and lets go of ... |

### [door_slot_motion_f2.c](door_slot_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_door_slide_along_z_task` | For a player (type 0), starts the task that slides door model `model` along its own z; `set` picks the curve |
| `Offset` | Sets a door slot's pose from the first segment of its curve at the slot's time, without stepping the slot: the model slot's matrix is turned, slid or lifted by ... |
| `set_door_slot_pose_from_first_key` |  |
| `task_swing_door_slot` | Swings the door's model about the vertical axis by the curve of the character's motion group, asking for the curve's sounds as the frames pass |

### [enemy_action_dispatch_f2.c](enemy_action_dispatch_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `run_enemy_action_handler` | Runs the handler for an enemy's action and passes its event on; an enemy that has been hit goes to action 2 first when this machine owns the room |
| `tick_enemy_wait_step` | Counts down an enemy's wait step |

### [enemy_route_timers.c](enemy_route_timers.c)

### [enemy_set_routes_f1.c](enemy_set_routes_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `run_hellfire_enemy_set_operation` | While the gate byte is 0, mode 0 chooses the enemy set's interaction step and mode 1 runs its route step; returns the step's result, or 0 |
| `get_enemy_type_route_value` | Returns the value that goes with an enemy type when it goes through a door (60 for most types) |
| `start_enemy_set_route` | Puts an enemy set on its route: finds its room in the route, moves it to the room's respawn point and on to the nearest route point and a jittered end point, ... |
| `poll_enemy_set_door_gate` | The gate of an enemy set walking along a route to room `to`: counts its wait down |
| `poll_enemy_set_two_way_door` | Checks that the route has a door to the target room in both directions |

### [enemy_set_routes_f2.c](enemy_set_routes_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemySet_MoveToRoomOnline` | Puts an enemy set in `room`. Only in an online session (submode 1 or 2) and for a set that is not scripted: it takes a route point for the move from its old ... |
| `search_room_route` | Searches the scenario's route graph depth first from room `from` to room `to`; D_0070E650 holds the rooms on the way, so none is entered twice |
| `get_enemy_type_route_value` | Returns the value that goes with an enemy type when it goes through a door (60 for most types) |
| `start_enemy_set_route` | Puts an enemy set on its route: finds its room in the route, moves it to the room's respawn point and on to the nearest route point and a jittered end point, ... |
| `poll_enemy_set_door_gate` | The gate of an enemy set walking along a route to room `to`: counts its wait down |
| `run_underbelly_enemy_set_operation` | The enemy set operation of Underbelly (scenario 10): for step 0 it starts the set's route the usual way (variant 0) or through func_006B2460 (variant 1) and ... |
| `run_desperate_times_enemy_set_operation` | The enemy set operation of Desperate Times (scenario 15): for step 0 it starts the set's route the usual way (variant 0) or through func_006B2460 (variant 1), ... |
| `func_006B2B60` | The gate of an enemy set at a two-way door to room `to`: 0 when the route has no door either way; when its wait has run out, reloads the wait and puts the ... |

### [model_keys_f1.c](model_keys_f1.c)

**File 1 only.**

### [model_keys_f2.c](model_keys_f2.c)

**File 2 only.**

### [player_zone_actions_f2.c](player_zone_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `handle_zone_action_phase` | One step of a character's action that looks for zone actions |
| `check_player_zones_and_idle` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |

### [push_zone.c](push_zone.c)

| Function | What it does |
|---|---|
| `Count_PushContact` | Counts frames facing a pushable object from its push side |
| `Zone_MarkTouchingCharacter` | Asks the character in the zone to push its object unless already pushing that one |
| `Char_TurnToGridExitSide` | Faces the character toward a free side of the object and requests the second push action |

### [room_step_variant_eactor.c](room_step_variant_eactor.c)

| Function | What it does |
|---|---|
| `Room_StepVariantEActor` | Runs a crow/variant-E enemy's per-frame hit, floor-height, action table, displacement, and sync steps |

### [room_switch_tables_f1.c](room_switch_tables_f1.c)

**File 1 only.**

### [room_switch_tables_f2.c](room_switch_tables_f2.c)

**File 2 only.**

### [room_variant_schedule_f2.c](room_variant_schedule_f2.c)

**File 2 only.**

### [rooms.c](rooms.c)

| Function | What it does |
|---|---|
| `Nav_ReadNodes` | Takes the nodes in f into nodes (and the n by n matrix after them into mat); returns how many there are |
| `Nav_SetUp` | Sets the room's nodes up from f |
| `Nav_GetCount` | How many route nodes there are |
| `Nav_GetNodes` | The route nodes |
| `Nav_GetNextNode` | The next node on the way from node from to node to (0xFF: none) |
| `Nav_GetNodePos` | Node i's spot into out |
| `count_distinct_signed_neighbor_indices` | How many different neighbours node n has |
| `Nav_NearestNode` | The node nearest pos |
| `flGetHierarchySI` | The node nearest pos among those of one group |
| `Bone_InitTree` | The node nearest pos (in group, unless negative; the name Bone_InitTree is wrong, see bones.c) |
| `Nav_NeighbourToward` | A neighbour of the node nearest pos to walk to (in group if not negative, within 45 degrees either side of ang if one is; at random, rather not back to node ... |
| `Nav_RandomNeighbour` | A neighbour of the node nearest pos to walk to, at random (rather not back to node from unless a random 0-3 is under limit); its spot into out (or pos itself ... |
| `Nav_NextPoint` | The next point on the way from b to a (through the room's nodes): the next node's spot, or a itself; the next node (-1 none) |
| `resolve_actor_route_goal` | As Nav_NextPoint for o (an object, its spot at +0x38): a itself if o can see it from the same node, and the node o is at if it can see the next one |
| `resolve_actor_route_goal_with_trace` | resolve_actor_route_goal without its unused argument |

### [rooms_2.c](rooms_2.c)

| Function | What it does |
|---|---|
| `choose_record_interaction_substate_or_prepare_route_relocation` | Picks the next step (o's byte 0x18) for an enemy set entry that is not enabled (8), marked by bits 1 and 2 of 0x45 (0x14 to 0x16) or free to walk (its route is ... |
| `func_005A1250` | Returns 0 |
| `publish_fixed_scenario_spawn_xyz_when_record_gate_is_set` | Writes the scenario's fixed position for an enemy set entry (by its byte 0x34) into it when the entry is enabled (byte 0x2E), and marks in w whether it did; ... |
| `publish_fixed_scenario_spawn_xyz_once_when_work_substate_zero` | The same, but only the first time the entry is enabled, and without clearing the mark |
| `route_variant_e_motion_specific_callback_parameters_candidate` | For two motions, sets the collision flag and descriptor update the actor needs, using values that depend on its action |
| `initialize_and_relocate_collision_grid` | Sets up the first grid from the room's file: copies its header, empties the objects' triangles and turns the cells' offsets into pointers |
| `initialize_and_relocate_floor_grid_b` | Sets up the second grid the same way, without emptying the objects' triangles |
| `lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate` | Looks up one 0x14-byte entry in the room's enemy respawn point file (.epp): the table is rows of (room, variant, offset) ending at 0xFF |
| `route_two_item_record_types_to_b6_or_b8_actor_command_candidate` |  |
| `start_switch_anim_c` | Starts the animation of switch n (from 0xC, by its zone's direction; 0x18 or 0x19 for types 1 and 3) |
| `start_switch_anim_1d` | Starts the animation of switch n (from 0x1D, by its zone's direction; 0x21 or 0x22 for types 1 and 3) |
| `request_position_sound_with_scenario_slot_byte_or_event_half_candidate` | Plays a sound at a position: its number is the scenario's byte for the slot, with the extra bits added |
| `clear_record_route_cursor_and_publish_ff_candidate` | Takes an enemy set off its route and tells the other players |
| `initialize_record_route_from_integer_xyz` | Starts an enemy set on its route: finds its room in the route, picks its first point and publishes its position |
| `service_record_route_substates_waits_point_progress_and_pose_transitions` |  |
| `advance_record_route_work_phase_and_select_next_segment_candidate` |  |

### [rooms_3.c](rooms_3.c)

| Function | What it does |
|---|---|
| `prepare_route_cursor` | Sets an entry's route cursor: the route point of its room nearest to its position, an end point sampled near it, and the wait (the halfword at 0x3C, in seconds) |
| `admit_route_node_progress_from_numeric_node_and_scenario_flag_mask` | Whether an enemy's way past node n is open: node 2 always, nodes 1, 5, 0xB and 0xD by an event flag each |
| `publish_next_route_node_transition_after_edge_lookup_and_optional_resampling` | Sends an enemy set into room to: finds the door, picks the points to enter by and tells the others |
| `wait_for_route_edge_then_transition_or_return_blocked_with_type_wait` | When its wait is over, sends an enemy set into room to and returns 1, or waits again and returns -1 while the door's bit in word 0 or 3 of the room's flags is ... |
| `service_bidirectional_route_edge_auxiliary_updates_before_node_transition` | An enemy set held up by a door: each time its wait is over it applies its type's value to both sides of the door, and it goes through once the door's bits in ... |
| `dispatch_actor_resource_operation_by_family_and_mode_candidate` | Runs the route work of an enemy set by its kind: mode 0 starts it, mode 1 moves it on |
| `func_00602160` |  |
| `Offset` | Runs switch i's animation: its matrix is its model's, turned or moved by the keyframed value as its kind (unkA) says, once or twice a frame (gOptions.unkC) |
| `tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate` |  |
| `choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate` | Sets switch n up as its zone (kind 0 or 2) says, in state 1: its animation by type, its model and first key |
| `commit_admitted_scene_program_terminal_first_segment_matrix_candidate` | Starts switch n (when the room has it) as its zone says |
| `restart_current_scene_program_curve_group_at_existing_cursor_candidate` |  |
| `restart_scene_slot_curve_from_direct_remap_selector_candidate` |  |

### [rooms_4.c](rooms_4.c)

| Function | What it does |
|---|---|
| `lookup_record_route_sequence_for_type_bank_and_selector_candidate` | Returns the route list of an enemy slot's type and room for the current scenario, or NULL when there is none |
| `find_signed_byte` | Returns the position of a room in a list that ends at a negative value, or -1 when it is not in it |
| `build_previous_current_next_route_node` | The rooms either side of `at` in ring (out[0] before, out[2] after, out[1] o's own 0x22), with wrap-around and 0 meaning o's own |
| `seed_record_route_work_timer` | Sets t's countdown (unk12) to ten times the slot's unk3C, or 150 when that is not positive |
| `read_record_type_route_wait_parameter_candidate` | The slot's type's entry in D_006FD620 |
| `test_record_byte44_equals_one` | Whether the slot's unk44 is 1 |
| `initialize_record_route_work` | Places t from record e: its unk10 and unk16 from the record's position and v (Route_FindNearestLinkPoint, ... |
| `initialize_record_route_work_phase_from_flags_candidate` | Sets t's unk18 from record e: 8 when its unk2E is 0; 0x14 or 0x15 (by test_record_byte44_equals_one) with bit 0 of unk45, 0x16 with bit 1; otherwise 10 when ... |
| `advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate` | Steps e's unk40 through list; back to 0 at a negative entry |
| `test_record_route_flag` | Whether record e has bit 0 of unk45, unk44 at 1 and its set's timer off (0xFF) |

### [rooms_5.c](rooms_5.c)

| Function | What it does |
|---|---|
| `lookup_direct_or_recursive_route_neighbor_and_edge_candidate` | The next room on the way from room `from` to `to` (scenario table D_006D8EB0): a direct link (3-byte entries, -1 ends) gives its door in \*next; else a search ... |
| `search_room_route` | Depth-first search of the scenario's route graph from room `from` to `to`: D_0070E650 holds the rooms on the way, so a room already on it is not entered again |
| `find_route_graph_node_list_by_signed_id_candidate` | The byte after the first byte of the first string in list (NULL ends it) that starts with v; NULL when none does |
| `test_scene_route_node_edges_for_signed_byte_neighbor_candidate` | Whether the node list of from (in the scenario's route table) names the neighbour id |
| `Coll_CellQuarter` | Which quarter of its grid-0 cell p is in: +1 in the far half along x, +2 along z |
| `Coll_IsOverGrid0` | Whether p is over grid 0 |

### [rooms_6_f1.c](rooms_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Record_AdvanceWorkTimer` | Counts a record's timer up and, once it passes its limit in seconds, sets the class's event flag and deactivates the record |

### [rooms_7.c](rooms_7.c)

| Function | What it does |
|---|---|
| `reset_runtime_route_point_records_and_count_candidate` | Clears the 32 route point records, marks each one's link as unset and resets the count |

### [scenario_callbacks_f1.c](scenario_callbacks_f1.c)

**File 1 only.**

### [scenario_callbacks_f2.c](scenario_callbacks_f2.c)

**File 2 only.**

### [scenario_room_tasks_f1.c](scenario_room_tasks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `advance_enemy_set_route` | Sets an enemy set up for its next walk along its route, toward room `to`: steps the route cursor, picks the route points to walk to (the first, then a jittered ... |
| `below_freezing_play_yaw_limit_sound` | Follows the model of the kind this job's variant names; when its yaw passes the variant's threshold (one way, then the other) requests a sound and waits ten ... |
| `below_freezing_play_ambient_sound` | Every 30 frames plays one of two sounds at a fixed position |
| `below_freezing_play_kind16_sound` | Follows the first model of kind 16: every 20 frames that its first parameter is not positive, requests sound 0x44 at the model's position (its anchor matrix ... |
| `below_freezing_play_low_param_sound` | Follows the model of the kind this job's variant names and requests one of two sounds from it when either of its second and third parameters is at or below the ... |
| `below_freezing_play_flag_sounds` | Task step: plays sound 0x49 when event flag 0x40000 is set; otherwise, for variant 1, reserves room sound 0x47 at a fixed spot |
| `below_freezing_play_fixed_sound` | Task step: plays sound 8 of bank 1 at a fixed position and ends the task |
| `below_freezing_reserve_side_sound` | Reserves a room sound record at the fixed spot of the side the job's variant names (0 or 1), with that side's sound number, and ends the task |
| `below_freezing_wait_for_event_sound` | Task step: waits for flag 0x100000 and then plays sound 0x20 of bank 1 and ends the task |
| `hive_play_height_sound` | Follows the model of the kind this job's variant names and requests one of two sounds from it: for variant 0 when its third parameter sits between the small ... |
| `hive_play_ambient_sound` | Every 30 frames plays one of two sounds at a second fixed position |

### [scenario_room_tasks_f2.c](scenario_room_tasks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_room_offset_from_camera` | Puts the room at the x and z offset its current camera needs, taken from a table by the camera's kind; a camera of kind 12 or more has no entry, and the room ... |
| `advance_enemy_set_route` | Sets an enemy set up for its next walk along its route, toward room `to`: steps the route cursor, picks the route points to walk to (the first, then a jittered ... |
| `start_room_scenario_sound` | Task: in rooms 0x19, 0x1D, 0x1F and 0x20 hands that room's table to func_005AAE20, then frees its own task |

### [scenario_routes_f2.c](scenario_routes_f2.c)

**File 2 only.**

### [script_job_hooks_f2.c](script_job_hooks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_choice_cursor` | Draws the cursor rectangle of a two-way choice (yes or no) once, on the left or the right choice; its width comes from a table indexed by the byte ... |
| `func_0057D6F0` | Sets `released` (a waiting enemy may start) of the first enemy set whose scene flag is `id` and whose group number is `variant` to `value` |
| `hold_flag_job_while_character_flagged` | Job: while the character has flag 0x40 set in `flags`, the global byte D_0048BF50 is 0 and (for a partner) the character is in the room the game goes to next, ... |

### [table_copy.c](table_copy.c)

| Function | What it does |
|---|---|
| `RoomData_CopyThreeTables` | Copies the room block as one piece, then points at the three tables in the copy |

### [variant_yaw_tables_f1.c](variant_yaw_tables_f1.c)

**File 1 only.**

### [variant_yaw_tables_f2.c](variant_yaw_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
