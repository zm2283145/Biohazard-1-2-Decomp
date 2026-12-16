# Room change

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **room change**

**This folder:** Changing rooms, and the results screen.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [room_change.c](room_change.c)

| Function | What it does |
|---|---|
| `initialize_scenario_service_state_model_arena_and_cleanup_callback_candidate` | NOT USED BY FILE 2: its own is in game/game_flow/room_change/room_change_f2.c |
| `dispatch_scenario_phase` |  |
| `scenario_task_callback` |  |
| `set_scenario_primary_and_clear_three_subphases_and_timer_candidate` |  |
| `sequence_scenario_initial_primary_zero_mode_and_restore_admission_candidate` | State 0: the game starts |
| `func_005D2A90` | State 14: an event (a movie with the game paused behind it), then on to state 1 |
| `func_005D1B20` | Draws n sprites in color (blend mode 5, or 1 when opaque); the original's loop jumps to its test first, as pools.c's ... |
| `RoomChange_DrawSprites` | Draws n sprites in color using an explicit picture UV rectangle (or solid boxes when kind is nonzero) |
| `func_005D2860` | Kevin (character 1) is playing |
| `func_005D2920` | The music for the rooms that start with some (the event's arg is unused) |
| `refresh_room_selection_and_four_actor_room_ids_candidate` |  |
| `load_scenario_stage_resources_then_enter_active_primary_two_candidate` | State 1's start: the room, then a fade in |
| `sequence_six_phase_scenario_shutdown_restore_and_actor_reload_candidate` | State 4: changing rooms: (0) out with a fade (or straight to 2 for a cut), (1) until the streams stop, (2) the old room goes, (3) the new one loads ... |
| `func_005D1FF0` | The index of id in D_00358F00; 999 when it is not there |
| `func_005D2170` | Counts in unk526 of D_0023BEA4's work the first three entries whose bit of unk525 is set and whose unk530 word is not 2 |
| `func_005D21E0` | Loads the picture named D_0070AC40 as resource 0x2600 unless it is loaded already |
| `func_005CEBF0` | Draws the quad D_006D8F60 with resource 0x4000's texture when that is loaded |
| `func_005D2050` | Draws the picture D_006D9A78 (0x20 by 0x19) and the two sprites of D_006D9A60, and steps the work's unk31C |
| `func_005D20E0` | Draws picture n + 5 of D_006D98F0 (0x20 square) and steps the work's unk31C |
| `func_005CEB60` | func_001CFC50, then loads the picture named D_0070A7A0 as resource 0x4000 unless it is loaded already |

### [room_change_f1.c](room_change_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `run_room_transition_step` | Runs one step of the room-change transition between two scenario rooms: fades out, stops sound, tears down and reloads the room and its actors, then fades back ... |
| `draw_item_list` | Draws a paged list: its panels, a heading with a counter, then up to eight item names from the first shown item, each at the next position of the layout table |

### [room_change_f2.c](room_change_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `initialize_scenario_service_state_model_arena_and_cleanup_callback_candidate` | Sets up the scenario's state: clears scene blocks, sets up the model arena and registers its cleanup callback |
| `func_005CE8C0` | Passes func_1D6FE0 the first address after the speech data's block that is a multiple of 64 |
| `f2_func_005CE900` | Scene start: clears the fade, overlay and letterbox state, then the online shell and item work areas or the offline ones, and the video memory |
| `func_005CE9A0` | Empty function |
| `func_005CED20` | Offline, pauses the game when the pad in port 0 is not a DualShock 2 |
| `func_005CED80` | Offline, pauses and resumes the game: it stays paused while byte 0xC7 of the game state is 1 and runs while func_005CDB10 says so; otherwise the button 0x4000 ... |
| `func_005CF300` | Returns the game state's byte 0xA6 |
| `func_005CFF10` | The logos' textures |
| `func_005D3690` | The logos' textures |

### [room_change_2.c](room_change_2.c)

| Function | What it does |
|---|---|
| `func_005CD880` | Empty function |
| `func_005CDA50` | State 8: back in the room (after a movie, say) |
| `func_005CDAD0` | likely: yn_proxy_wk_load (low; automodellista near match, 1 of 15 words differ) |
| `func_005CDB10` | Whether the map can't be opened now |
| `service_scenario_gameplay_workers_with_signed_control_flag_and_late_phase_gate_candidate` | A frame of the game |
| `read_signed_scenario_gameplay_gate_byte` | Returns the gameplay gate byte of the session settings |
| `read_signed_scenario_transition_gate` | Returns the transition gate byte of the session settings |
| `PlayTime_Count` | The play time (frames at 60 a second, twice as fast with Options.unkC) |
| `reload_current_room_resources_and_publish_room_group_under_loading_gate_candidate` | Loads the room again: model slots, scene, actors and their resources, with Options.unk10[2] set meanwhile |
| `finish_scenario_primary_five_cleanup_and_request_primary_seven_candidate` | State 5 |
| `route_fixed_eight_byte_scenario_roster` | Tells the others (message 1) our player's number and D_002F88B0's bytes 8 and 0xC and word 0x10 |
| `route_scenario_rng_seed_reply_message` | When is_session_up says so: tells the others (message 0) the word D_0023BBA0 |
| `func_005D1F70` | Decodes a line of a page of the text at 0x4C (0x1000 bytes a page, 0x40 a line, every byte inverted) into the buffer at 0x50 and returns that |
| `advance_three_phase_control_gate` | Once a frame: the game over count-down (state in unkAA, timer unkAB) |

Drafts that do not match the game yet: `GameState_Playing`.

### [room_change_3.c](room_change_3.c)

| Function | What it does |
|---|---|
| `load_two_item_message_tables_then_scenario_map_at_aligned_buffer_tail_candidate` | Loads the item message lists and the scenario's map into the buffer, one after the other, each aligned to 64 bytes |
| `teardown_scenario_services_and_choose_runtime_mode_specific_callback_install_candidate` | Clears the screen after a scenario and loads the messages and map online, or releases the menu's work offline |
| `request_scenario_exit_primary_c_when_control_byte_f9_set_candidate` | When D_0048BF89 is set, ends the session's turn and sends the scenario to state 0xC |
| `func_005CEBC0` | Releases asset 0x4000 and compacts memory |
| `func_005CF940` | Loads the results screen's six pictures (result.tex) and clears the game state bytes that say what is loaded |
| `func_005CFA30` | Sets up the results screen's work: its pictures, then the event list, special item and new fact files one after the other |
| `func_005D0370` | Draws the results screen: background and border, its sprites, the chosen mark and two lines of text |
| `func_005D2240` | Releases asset 0x2600 and compacts memory |
| `func_005D2270` | Draws the save picture and, in session mode 1 while the save is offered, the two lines that say the game can be continued from LOAD GAME |
| `func_005D2390` | Session mode 1's step after a scenario: loads the results screen's files, fades the save picture in and out and goes on to game state 0xF |

### [room_change_4_f2.c](room_change_4_f2.c)

**File 2 only.**

Drafts that do not match the game yet: `sequence_eight_phase_scenario_room_destination_resource_transition_candidate_005CF3D0`.

### [room_change_5_f2.c](room_change_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `init_scene_work` | Sets up the scene work area in the script buffer, decodes the scene's two images one after the other into it and runs the scene's start-up calls |
| `load_scene_image_archive` | Reads the scene's image archive into the work buffer and, for each entry, decompresses it and registers it in the resource cache, saving the cache slots in the ... |
| `update_scene_work` | Runs the scene's per-frame update: mode 1 calls the handler of the current step (0 to 2), mode 2 runs the other update; nothing happens without a scene work |
| `draw_scene_message` | Draws the scene's message text line by line, each line centred on a 640 pixel wide screen starting at y = 0x90, with a dim backdrop behind it |
| `draw_scene_backdrop` | Draws the scene's backdrop sprite with the cached texture 0x2600 and its render states |

### [room_change_6_f2.c](room_change_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005D3CE0` | Starts a stream file for rooms 6, 0xA, 0xF, 0x1A and 0x28: the name is built from the room number with one of two formats |
| `decode_scene_message_text` | Decodes string `n` of the work area's text (each byte xor 0xFF) into the work area's buffer and returns the buffer |

Made by `tools/signs.py`.
