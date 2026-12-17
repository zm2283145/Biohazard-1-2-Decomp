# Rooms

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **rooms**

**This folder:** Collision, room objects and lighting.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [collision/](collision) | Floor heights, walls and triangles of the room | 16 |
| [lights/](lights) | Room lighting and fog | 49 |
| [objects/](objects) | Objects in the room, the grid they stand on, and pushing them | 100 |

## Files here

### [room_switch_tables_f1.c](room_switch_tables_f1.c)

**File 1 only.**

### [room_switch_tables_f2.c](room_switch_tables_f2.c)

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

### [rooms_f1.c](rooms_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00683D40` | (empty) |
| `dispatch_record_pair_query_only_when_gate_byte_zero_candidate` | While the gate byte is 0, mode 0 chooses the record's interaction step and mode 1 runs its route step; returns the step's result, or 0 |
| `read_record_type_route_auxiliary_parameter_candidate` | Returns the auxiliary route parameter for a record's type |
| `poll_route_edge_gate` | The gate of a record walking along a route: counts its retry timer down and, when it runs out, answers 1 (go on), or -1 and reloads the timer when the next ... |
| `task_request_model_yaw_threshold_sound_with_cooldown_candidate` | Follows the model of the kind this job's variant names; when its yaw passes the variant's threshold (one way, then the other) requests a sound and waits ten ... |
| `task_request_model_type10_sound_when_parameter_nonpositive_candidate` | Follows the first model of kind 0x10: every 0x14 frames that its first parameter is not positive, requests sound 0x44 where its anchor matrix and its own ... |
| `task_request_variant_model_sound_below_parameter_epsilon_candidate` | Follows the model of the kind this job's variant names and requests one of two sounds from it when either of its second and third parameters is at or below the ... |
| `task_request_variant_model_height_or_parameter_sound_candidate` | Follows the model of the kind this job's variant names and requests one of two sounds from it: for variant 0 when its third parameter sits between the small ... |

Drafts that do not match the game yet: `admit_actor_scene_slot_and_choose_interaction_matrix_program_candidate`.

### [rooms_f2.c](rooms_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005432F0` | For a player (type 0), starts a task that moves room model `model`; b is stored as the task's byte 4 |
| `func_005596B0` | Moves the room to the x and z that D_007177D0 gives for the halfword of the current D_003AEF50 entry, or back to 0 when that is 12 or more |
| `func_0055B250` | Runs the handler for an enemy's action and passes its event on; an enemy that has been hit goes to action 2 first when this machine owns the room |
| `send_type33_record_position_event_and_refresh_linked_entity_candidate` | Moves an enemy's set entry to a room and sends where it is (kind 0x33) to the other players; then refreshes the thing the entry is linked to |
| `func_005CCF30` | Searches the scenario's route graph depth first from room `from` to room `to`; D_0070E650 holds the rooms on the way, so none is entered twice |
| `handle_zone_action_phase` | Action-phase handler: a zone action sends state message 3 and returns 1 |
| `func_00610380` | Builds a bone tree from a skeleton, with scale type 2 |
| `func_00610390` | Builds a bone tree from a skeleton, with scale type 1 |
| `func_00620120` | For a player (type 0), runs the zone and idle checks; returns 1 when they start an action |
| `func_00675B50` | Counts down the actor's wait and routes it on; ticks its animation at its profile's speed |
| `func_006B20F0` | Returns the table entry for a record's third byte |
| `initialize_record_route` | Finds the record's node in its route sequence, takes the relocation descriptor for its room as the place position, picks the nearest route point and a jittered ... |
| `poll_route_edge_gate` | The gate of a record walking along a route: counts its retry timer down and, when it runs out, answers 1 (go on), or -1 and reloads the timer when the next ... |
| `func_0070AD40` | Sets up a record's route for step 0: the usual way for variant 0, func_006B2460 for variant 1 |
| `func_0070ADD0` | Sets up a record's route for step 0: the usual way for variant 0, func_006B2460 for variant 1 |
| `func_007136C0` | By the room, sets up its light table and runs the actor's next step |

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
| `Room_StepVariantEActor` | Runs a crow/variant-E enemy's per-frame hit, floor-height, action table, displacement, and sync steps |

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
| `choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate` | Sets switch n up as its zone (kind 0 or 2) says, in state 1: its animation by type, its model and first key |
| `restart_current_scene_program_curve_group_at_existing_cursor_candidate` | Starts switch n (when the room has it) as its zone says |
| `restart_scene_slot_curve_from_direct_remap_selector_candidate` |  |
| `Npc_SendRouteArrivePacket` | Samples an enemy set's arrival point, sends packet 0x3A to other players, and refreshes its active enemy |
| `Door_InitSlotProgram` | Chooses a room door slot's program sequence from its door zone, binds its pose, and primes step 1 |

Drafts that do not match the game yet: `tick_scene_slot_matrix_curve_and_scheduled_position_sound_candidate`, `commit_admitted_scene_program_terminal_first_segment_matrix_candidate`.

### [rooms_4.c](rooms_4.c)

| Function | What it does |
|---|---|
| `lookup_record_route_sequence_for_type_bank_and_selector_candidate` | Returns the route list of an enemy slot's type and room for the current scenario, or NULL when there is none |
| `find_signed_byte` | Returns the position of a room in a list that ends at a negative value, or -1 when it is not in it |
| `build_previous_current_next_route_node` | The rooms either side of `at` in ring (out[0] before, out[2] after, out[1] o's own 0x22), with wrap-around and 0 meaning o's own |
| `seed_record_route_work_timer` | Sets t's countdown (unk12) to ten times the slot's unk3C, or 150 when that is not positive |
| `read_record_type_route_wait_parameter_candidate` | The slot's type's entry in D_006FD620 |
| `test_record_byte44_equals_one` | Whether the slot's unk44 is 1 |
| `initialize_record_route_work` | Places t from record e: its unk10 and unk16 from the record's position and v (find_nearest_route_point_index_for_neighbor_filters_candidate, ... |
| `initialize_record_route_work_phase_from_flags_candidate` | Sets t's unk18 from record e: 8 when its unk2E is 0; 0x14 or 0x15 (by test_record_byte44_equals_one) with bit 0 of unk45, 0x16 with bit 1; otherwise 10 when ... |
| `advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate` | Steps e's unk40 through list; back to 0 at a negative entry |
| `test_record_route_flag` | Whether record e has bit 0 of unk45, unk44 at 1 and its set's timer off (0xFF) |

### [rooms_5.c](rooms_5.c)

| Function | What it does |
|---|---|
| `lookup_direct_or_recursive_route_neighbor_and_edge_candidate` | The next room on the way from room `from` to `to` (scenario table D_006D8EB0): a direct link (3-byte entries, -1 ends) gives its door in \*next; else a search ... |
| `func_005CCF30` | Depth-first search of the scenario's route graph from room `from` to `to`: D_0070E650 holds the rooms on the way, so a room already on it is not entered again |
| `find_route_graph_node_list_by_signed_id_candidate` | The byte after the first byte of the first string in list (NULL ends it) that starts with v; NULL when none does |
| `test_scene_route_node_edges_for_signed_byte_neighbor_candidate` | Whether the node list of from (in the scenario's route table) names the neighbour id |
| `Coll_CellQuarter` | Which quarter of its grid-0 cell p is in: +1 in the far half along x, +2 along z |
| `Coll_IsOverGrid0` | Whether p is over grid 0 |

### [rooms_6_f1.c](rooms_6_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `advance_record_work_timer_then_latch_class_selected_flag_and_clear_active_byte` | Counts a record's timer up and, once it passes its limit in seconds, sets the class's event flag and deactivates the record |

### [rooms_7.c](rooms_7.c)

| Function | What it does |
|---|---|
| `reset_runtime_route_point_records_and_count_candidate` | Clears the 32 route point records, marks each one's link as unset and resets the count |

### [rooms_8_f1.c](rooms_8_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `initialize_record_route` | Starts a record on its route: finds its node in the sequence, moves its position to the room's relocation point and on to a jittered route point, sets the wait ... |
| `poll_record_bidirectional_route_edge` | Checks that the record's route has an edge to the target node in both directions; when the wait counter at +0x12 runs out it reloads it and publishes the ... |
| `task_request_fixed_scene_sound_2e` | Every 30 frames plays one of two sounds at a fixed position |
| `task_request_flag_variant_scene_sounds` | Task step: plays the room sounds that go with the current flag and the actor's variant |
| `func_006A34B0` | Reserves a room sound record for the actor's side (picked by its unk4 value) at that side's fixed position |
| `task_request_second_fixed_scene_sound_2e` | Every 30 frames plays one of two sounds at a second fixed position |

### [rooms_9_f2.c](rooms_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00575030` | Draws the confirmation cursor rectangle once, on the left or right choice, with a width taken from the room's table |
| `func_0057D6F0` | Sets byte 0x2E of the room's enemy set whose scene flag is `id` and whose variant is `variant` |

### [rooms_10_f1.c](rooms_10_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `task_bind_scene_matrix_run_two_horizontal_curves_and_notify_parent_candidate` | Moves a bound model slot along a keyframed horizontal path (the second pair of the scene's key lists), tells the task that spawned it when each part is done, ... |
| `tick_actor_variant_yaw_curve_matrix_task_with_owner_and_binding_cleanup_candidate` | Turns the second matrix of an actor's model slot by the actor variant's keyframed yaw curve, sounding on schedule; the curve ends when the last key passes or, ... |

Drafts that do not match the game yet: `tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_006841A0`, `evaluate_scene_slot_first_curve_segment_into_matrix_without_advancement_candidate`.

### [rooms_10_f2.c](rooms_10_f2.c)

**File 2 only.**

Drafts that do not match the game yet: `tick_actor_variant_yaw_curve_matrix_task_with_owner_and_binding_cleanup_candidate`.

### [rooms_11_f1.c](rooms_11_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `advance_record_route_segment` | Steps a record's route to the next node for the target, samples the next route point into the place (first and then jittered endpoint), restarts its work timer ... |
| `task_request_fixed_position_bank_one` | Task step: plays sound 8 of bank 1 at a fixed position and ends the task |
| `task_wait_flag100000` | Task step: waits for flag 0x100000 and then plays sound 0x20 of bank 1 and ends the task |

### [rooms_11_f2.c](rooms_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `advance_record_route_segment` | Steps a record's route to the next node for the target, samples the next route point into the place (first and then jittered endpoint), restarts its work timer ... |
| `func_00714370` | Job: goes on to state 3, keeping the state it was in as its step, while the character has flag 0x40 of unkBA4 (a partner also has to be in room unk22); ... |

### [rooms_12_f2.c](rooms_12_f2.c)

**File 2 only.**

Drafts that do not match the game yet: `evaluate_scene_slot_first_curve_segment_into_matrix_without_advancement_candidate`.

### [variant_yaw_tables_f1.c](variant_yaw_tables_f1.c)

**File 1 only.**

### [variant_yaw_tables_f2.c](variant_yaw_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
