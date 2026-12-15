# Game setup

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **game setup**

**This folder:** Starting a game, loading and releasing models, messages.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [game_setup.c](game_setup.c)

| Function | What it does |
|---|---|
| `func_005BA390` | Clears the game's data and every subsystem |
| `func_005BA2B0` | Clears the game's state for a new game |
| `initialize_scenario_from_launch_record_and_room_zero_candidate` |  |
| `func_005BA9D0` | NOT USED BY FILE 2: its own is in game/game_flow/game_setup/game_setup_11_f2.c |
| `initialize_scene_stream_stage_once_using_flag43fe_candidate` |  |
| `compact_resource_heap_around_two_resource_setup_stages_candidate` |  |
| `func_005BA810` |  |
| `reload_current_scene_and_reinitialize_roster_actor_bindings_candidate` |  |
| `finalize_room_loading_and_recreate_actor_resource_instances_candidate` |  |
| `hide_roster_and_teardown_room_resources_by_transition_flags_candidate` | Leaving a room: the characters hidden, and the room's things, effects, routes and the rest cleared (less of it when a message is to play in it) |
| `initialize_temporary_scene_actor_storage_candidate` | The message's work memory and its 8 characters, cleared |
| `func_005BC430` | The message's scene: its room, its things and their sets (1: not ready yet) |
| `call_stream_channel_operation1adf50_for_channel_one_candidate` | The demo stream (1) resumes |
| `stop_stream_channel_one_adapter_candidate` | The demo stream (1) is let go |
| `func_005BDD10` | Each frame of a message: the next scene when its time comes (or both its move lists ended), then the scene's moves due now |
| `dispatch_cutscene_actor_resource_event_records_once_candidate` | Each frame of a message: the effects due now |
| `consume_two_cutscene_effect_streams_per_group_candidate` | Each frame of a message: the lights' changes due now |
| `func_005BEF10` | Each frame of a message: the cuts due now |
| `func_005BEE70` | Each frame of a message: the scene effects due now |
| `func_005BDD00` | (Nothing.) |
| `func_005BEFD0` | Each frame of a message: START (not in its first or last half second) asks to skip it |
| `func_005BD690` | The message plays: (0) its text or movie starts, (1) its stream is ready, (2) the movie ends, (3) each frame until it's over |
| `func_005BDA70` | While changing rooms: the queued messages play (1 once the queue is empty) |
| `find_inactive_temporary_scene_actor` | The first free player slot (its number goes into kind); NULL when all 8 are taken |
| `append_scene_character_reservation_unchecked` | Adds v to the byte list D_0070E4F0 |
| `func_005C0020` | Whether v is 0xFF or in one of the byte lists D_0070E510 and D_0070E4F0 |
| `func_005BFF40` | release_actor_model_resource_slot_candidate for the four players, then release_motion_family0 |
| `claim_temporary_scene_object_record` | The first free slot of D_00360104's 16 (not in use, unk1198 clear): made type 10 and taken |
| `func_005BFFA0` | Fills both byte lists with 0x88 and empties them, then copies n bytes from src into D_0070E510 |
| `test_local_scene_acknowledgement_bit` | Whether bit 0 of the game state's byte 0x3E is set |

Drafts that do not match the game yet: `consume_seven_cutscene_entity_streams_at_exact_frame_candidate`, `consume_seven_cutscene_model_object_command_streams_candidate`, `collect_roster_for_cutscene_and_begin_scene_transition_candidate`.

### [game_setup_f1.c](game_setup_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `mark_player_has_item` | Marks a player slot as acknowledged: slot 0 for the local player, otherwise the first free bit; does nothing unless the acknowledgement matches the current ... |

Drafts that do not match the game yet: `func_005BFE90`, `configure_scene_actor`.

### [game_setup_f2.c](game_setup_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MotionEvents_005BB880` | Motion events of the characters' motion set 2: the footsteps, sounds, attacks and effects of layer 1's motion, then the footsteps of layer 0's |
| `func_005C0800` | Restores the level of stream channel 0 and resumes it |
| `func_005C0810` | Stops stream channel 0 |
| `clear_cutscene_transition_tables_and_counts_candidate` | Clears the cutscene transition tables and their counts |
| `func_005C25E0` | Empty function |
| `func_005C5670` | Empty function |

### [game_setup_2.c](game_setup_2.c)

| Function | What it does |
|---|---|
| `func_005BA5A0` | Sets up the players from the selection screen's table: their characters, costumes, and whether they are NPCs |
| `reset_pools_initialize_roster_and_session_actor_flags_candidate` | Resets the record pools and the roster, and sets the session's actor flags |
| `prepare_current_scenario_resource_subsystems_candidate` | Per-scenario set-up |
| `release_two_scene_models_and_resource_range_candidate` | Releases the room's model, the object model and assets 0x1800 to 0x1FFF |
| `release_npc_models_and_reload_range` | Releases the models of the ten NPCs (and the held model of those that hold one), then the assets of the 0x1600 range, and reloads the room's NPC range (4 ... |
| `func_005BB110` | Releases the models and textures (and for modes 2 and 4 the motion groups) that mode 1, 4 or 2 covers, then compacts memory |
| `release_special_mode_scene_models_and_reset_three_ids_candidate` | In the special mode, releases three scene models and their assets and resets three ids to 0xFF |
| `MotionEvents_005BB880` | Motion events of one character's own motions (layer 1's, then layer 0's) |
| `apply_376cf0_to_eight_active_transition_actor_records_candidate` | Runs the transition routine on each of the eight actor records that are active |
| `apply_pose_work_to_visible_transition_actor_sets_candidate` | Finishes the head turn and the face of every visible player and NPC |
| `func_005C0C00` | The offset of record idx in the table of 0x20 length-prefixed records |
| `func_005C0C60` | Everyone has seen the message to its end (offline: we have) |
| `func_005C0E10` | Empty function |

### [game_setup_3.c](game_setup_3.c)

| Function | What it does |
|---|---|
| `Msg_Queue` | Queue an event message |
| `Msg_GetSpeaker` | Who says a message of this kind: 2 our character, 3 the item's holder (or us), 1 and 5 whether the item's holder (unkB99) ... match: static (only Msg_ShowNext ... |
| `Msg_ShowNext` | Show the next queued message, with the ones of the same exchange after it |
| `Msg_Finish` | After a message: its work cleared, Msg_LoadShown(1), the fade reset |
| `MsgFile_GetTables` | Find the tables in a message file |
| `MsgFile_Append` | Append a message file's tables (src) to the ones gathered so far (acc): a table's closing entry (0xFFFF) is dropped first, and the new entries' indices (field ... |
| `Msg_LoadShown` | Load the messages being shown (D_0048BF60.msgs: file dm&lt;text>&lt;text>&lt;speaker>.bin each) and merge their tables in work memory |
| `func_005BDC80` | Once a frame while a message is up |
| `S32Val` | Read through a call so the argument is loaded first |
| `func_005BF080` | NOT USED BY FILE 2: its own is not finished yet |
| `func_005BEC50` | The same from the room's speech data |
| `apply_alternate_cutscene_scene_bit_grid` | Do the actions whose time has come |
| `apply_cutscene_scene_bit_grid` | The same while a message plays in a room change (through D_0023BE7C) |
| `dispatch_alternate_cutscene_word4` | Start the vibrations whose time has come |
| `func_005BEDD0` | The same while a message plays in a room change |
| `tick_scene_countdown_and_clear_completion_word` | Count the cue effect down |

### [game_setup_4.c](game_setup_4.c)

| Function | What it does |
|---|---|
| `release_actor_model_and_group` | Frees an actor slot's model nodes and its asset key range, hides the actor and clears its buffer |
| `release_character_resource_record_tail` | Releases the motion record of one character kind |
| `initialize_actor_resource_bundle` | Sets the asset key for an actor's slot, picks its texture list and prepares its main model |
| `conditionally_prepare_character_resource` | Prepares a character's resources unless the session flag is set |
| `ensure_actor_model_resource_slot_candidate` | Character slot's model, reloaded when it holds another kind (or detail) |
| `ensure_room_resources_for_cache_key` | Loads the room's models, objects, script and events when the loaded room, or its two sub-ids, differs from the requested one |
| `conditionally_release_linked_actor` | With a 1 and b 1 or -1, release_model_and_node_ownership for every thing's model; then release_motion_store_pairs between two func_00687E90 |
| `release_linked_scene_models_and_select_primary_resource_range_candidate` | conditionally_release_linked_actor (1, -1), then func_005BB110 with 4 (a 0) or 1 |

Drafts that do not match the game yet: `release_actor_model_resource_slot_candidate`.

### [game_setup_5.c](game_setup_5.c)

| Function | What it does |
|---|---|
| `apply_pending_actor_bound_scene_transition_control_candidate` | Carries out our player's pending door request (GameState.unk37 is its mode, unk35 the door) and clears it |
| `update_active_transition_actors_in_fixed_and_linked_sets_candidate` | Links the faces and runs the frame step of the eight actors at D_00360100 and of the NPCs in use |
| `get_scene_entity_model_node_candidate` |  |

### [game_setup_6.c](game_setup_6.c)

| Function | What it does |
|---|---|
| `compact_resource_heap_around_two_parameterized_load_calls_candidate` | NPC slot's model (and its held item's) |

### [game_setup_7.c](game_setup_7.c)

| Function | What it does |
|---|---|
| `clear_cutscene_transition_tables_and_counts_candidate` | Clears the two cutscene transition tables and their counts |

### [game_setup_8_f1.c](game_setup_8_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `emit_motion212_specific_frame_events_set` | Requests the footsteps, sounds and effects of the actor's motions as their listed frames pass |
| `func_005BCBF0` | Ends the message scene: releases its characters, hands the room back to the scenario and marks every player's actor |

### [game_setup_9_f2.c](game_setup_9_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `mark_player_has_item` | Marks that a player has the record's item: looks up its slot by name and sets bit 0 of the slot's byte for our own player, or the first free bit above it for ... |

Drafts that do not match the game yet: `func_005BFE90`, `configure_scene_actor`.

### [game_setup_10_f1.c](game_setup_10_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `apply_seven_cutscene_actor_command_kinds_candidate` | Applies one cutscene command to an actor: 0 places and turns it, 1 sets its animation and size, 2 its aim, 3 binds a face motion by file name, 4 whether it ... |

Drafts that do not match the game yet: `ReserveListedCharacter`, `ReserveFirstFreeCharacter`, `reserve_and_allocate_scene_character_instances_candidate`.

### [game_setup_11_f2.c](game_setup_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005BA9D0` | Loads everything a scenario room needs: character assets and voices, the scenario records, messages, routes and enemy placements |
| `emit_motion212_specific_frame_events_set` | Plays the footsteps, sounds and effects of the motions 0x65 to 0x68 and 0x12C |

### [game_setup_12_f2.c](game_setup_12_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `apply_seven_cutscene_actor_command_kinds_candidate` | Applies one cutscene command to an actor: 0 places and turns it, 1 sets its animation and size, 2 its aim, 3 binds a face motion by file name, 4 whether it ... |

Drafts that do not match the game yet: `ReserveListedCharacter`, `ReserveFirstFreeCharacter`, `reserve_and_allocate_scene_character_instances_candidate`.

### [game_setup_13_f2.c](game_setup_13_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005C5600` | Online, looks up the name made from bytes 0x361810 and 0x361811 in the group byte 0x36180F names, and keeps that entry's D_00755BA0 value in unk3D[1] |

Made by `tools/signs.py`.
