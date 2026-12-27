# Scripts

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **scripts**

**This folder:** The scripts that run a room's events.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [camera_step_sequence.c](camera_step_sequence.c)

| Function | What it does |
|---|---|
| `Thing_StepCameraSequence` | Camera step sequence (mode 1 to 3 at +0xD6D, countdown at +0xD6E): when the countdown ends it queues the next camera task from the D_0023B3B0 table and ... |

### [enemy_zone.c](enemy_zone.c)

| Function | What it does |
|---|---|
| `Scr_SetFlagWhenEnemiesInZone` | Op 0x167 raises the event or scene flag for enemies with scene flag args[3] |

### [job_fade_room_parts_f2.c](job_fade_room_parts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_FadeRoomParts` | Fades up to four models of the room in while an event flag is set, and out while it is not |

### [room_model_turn.c](room_model_turn.c)

| Function | What it does |
|---|---|
| `RoomCounter` | File 1 has 24 counters per room and File 2 has 32 |
| `RoomEventSet` | Whether the room event has already fired |
| `Scr_TriggerRoomModelTurn` | Signal the job and start the turn when the counter runs out with the flag clear |
| `script_op_start_actor_callback` | Op 0x95: once room counter args[2] is used up and flag args[4] is not set, ends the player's job in slot args[3] (when it is the mode 6 callback), starts the ... |

### [scr_if_player_count_in_room_f1.c](scr_if_player_count_in_room_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Scr_IfPlayerCountInRoom` | Op 0x153 checks the number of characters in room args[0] |

### [scr_pick_range_action.c](scr_pick_range_action.c)

| Function | What it does |
|---|---|
| `Scr_PickRangeAction` | Picks a near or far (>120) action triple from D_007093F0 and sets a random wait from D_0023B3D0 |
| `Scr_RemapAbsentChars` | Records absent playable character indices in ABSENT_CHARS and remaps placeholder NPC and spawn models |

### [scr_step_node_angle_pair.c](scr_step_node_angle_pair.c)

| Function | What it does |
|---|---|
| `Scr_StepNodeAnglePair` | Steps up to two scripted bone-angle interpolation slots at 0xCD8/0xCF0 and applies them to model matrices |

### [script_op_draw_tick_timer.c](script_op_draw_tick_timer.c)

| Function | What it does |
|---|---|
| `ScriptOp_DrawTickTimer` | Draws the eight-digit MM:SS:CC countdown timer for the selected timer slot using texture 0x2500 |

### [script_op_select_resource.c](script_op_select_resource.c)

| Function | What it does |
|---|---|
| `script_op_select_actor_resource_by_id_candidate` | Script op: selects the attached resource of player args[0] when the item id args[1] is in one of that player's item slots; ids 400 to 420 (400 to 417 in File ... |
| `script_op_select_actor_type_resource_candidate` | Script command: for the player of character args[0], selects the attached resource of the first slot whose record id equals args[2]; ids 400 to 420 (400 to 417 ... |

### [script_remove_npc_f2.c](script_remove_npc_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Game_SetPlaceMark` | Sets one of the marks a place has in the state of the game: a bit of its own byte, places counted from 1 |
| `Script_RemoveNpc` | Script step: takes an NPC out of the room and out of the list |

### [scripts.c](scripts.c)

| Function | What it does |
|---|---|
| `Scr_Nop` | 0x00, and the unused opcodes |
| `Scr_LoopStart` | Op 0x01: marks the loop start (the next instruction) |
| `Scr_LoopBack` | Op 0x02: back to the loop start |
| `Scr_Skip` | Op 0x03: goes forward args[0] instructions |
| `Scr_Sleep` | Op 0x04: sleeps args[0] frames |
| `Scr_StartTimer` | Op 0x05: starts our timer args[0] (args[1] frames, args[2] what for) unless it runs |
| `Scr_StopTimer` | Op 0x06: stops our timer args[0] |
| `Scr_NextRoutine` | Op 0x07: on to the next routine |
| `Scr_IfEventFlag` | Op 0x08: if event flag args[0] is (byte) args[1] |
| `Scr_LoopBackAndYield` | Op 0x0A: back to the loop start |
| `Scr_FlagOp` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `Scr_SetFlag` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `Scr_NextRoutineAndYield` | Op 0x0D |
| `Scr_CameraOn` | Op 0x10 |
| `Scr_CameraOff` | Op 0x11 |
| `Scr_AllCamerasOn` | Op 0x12 |
| `script_op_sequence_parameter_adapter` | Op 0x13 |
| `Scr_ReleaseCamera` | Op 0x15 |
| `script_op_condition_sequence_state_four` | Op 0x14: if (gRoomCameras.unk25 != 4) is args[0] |
| `script_op_sequence_percent_parameter` | Op 0x16: args[3] is a percentage |
| `Scr_IfCamera` | Op 0x17: if (gRoomCameras.unk3 == args[0]) is args[1] |
| `Scr_SelectLightSet` | Op 0x20 |
| `Scr_LightOn` | Op 0x23 |
| `Scr_LightOff` | Op 0x24 |
| `Scr_AllLightsOn` | Op 0x25 |
| `Scr_RestoreItem` | Op 0x30 |
| `Scr_TakeItem` | Op 0x31 |
| `Scr_ShowItem` | Op 0x32 |
| `Scr_MakeItemArea` | Op 0x33 |
| `Scr_IfItemTaken` | Op 0x34: if ItemPlace_IsTaken(args[0]) |
| `script_op_entity_parameter_adapter` | Op 0x35 |
| `Scr_IfItemCount` | Op 0x36: compares ItemSlot_FindOwned(args[0])->unk24 with args[1] (args[2]: ==, !=, >=, &lt;=, &lt;, >) |
| `script_op_entity_signed_byte_parameter` | Op 0x37 |
| `Scr_GiveCharExtraItem` | Op 0x38: makes item args[1] for character args[0] and adds it to the character's extra items (unkC84, or unkC88 for items 400-420) |
| `Scr_GiveKindExtraItem` | Op 0x39: as op 0x38, for every active character of kind args[0] |
| `Scr_GiveEnemyExtraItem` | Op 0x3A: makes item args[1] for enemy args[0] and adds it to the enemy's extra items (unk4C) |
| `Scr_Message` | Op 0x62: a message (args[0..4]); a stock one when our character is in no state to (status 0x80) |
| `Scr_SetFlagByZone` | Op 0xE7: sets event flag args[0] once the kind 3 zone with that id holds every player (args[1] 0: players out of the game count as inside) or no player ... |
| `Scr_SetFlagWhenInZone` | Op 0x157: arms the kind 12 zone args[0] and, when the player picked by slot (args[3] 0, 4: ours) or by character args[4] stands in it, raises the flag args[2] ... |
| `Scr_IfKindInGame` | Op 0xEA: if character kind args[0] is (args[1] 1) or isn't (0) one of the players |
| `Scr_Else` | Op 0xE4: else (reached from the true branch: skip to the endif) |
| `Scr_IfOurKind` | Op 0x155: if our character is (args[1] != 0) or isn't kind args[0] |
| `Scr_IfPlayerTest` | Op 0x156: if the player picked by slot (args[0] 0, 4: ours) or by character (args[0] 1) passes test args[2] with the value args[3] is (args[4] 1) or isn't (0) ... |
| `Scr_IfPlayerInRoom` | Op 0x150: if character args[0] (4: ours) is (args[2] != 0) or isn't player args[1], and alive |
| `Scr_EndIf` | Op 0xE5: endif |
| `Scr_IfFlagB` | Op 0xE6: if bit args[0] of gGlobalFlags is args[1] |
| `FlagTest` | Is event flag n set in flags? (The word is read into a local first: that is the original's operand order.) |
| `Scr_IfFlagAB` | Op 0xEC: if event flag args[0] is set and its gGlobalFlags bit clear, is args[1] |
| `Scr_IfDifficulty` | Op 0xEE: if gGame.unkBA compares with (byte) args[0] by (byte) args[1]: ==, !=, >=, &lt;=, >, &lt; |
| `script_op_set_room_timer` | Op 0xF2 |
| `Scr_StartEvent` | Op 0xD0: start job args[1] (kind args[0]) running the room's function with args[2..6], unless it runs |
| `Scr_SetupEvent` | Op 0xD1 |
| `script_op_set_strided_halfword_bank` | Op 0xF4 |
| `Scr_FlagWordSet` | Op 0x40: Flag word bits (gRoomState, column 0): set, clear, and set/clear telling the others |
| `Scr_FlagWordClear` | Op 0x41 |
| `Scr_FlagWordSetTold` | Op 0x42 |
| `Scr_FlagWordClearTold` | Op 0x43 |
| `script_op_condition_strided_halfword` | Op 0xB8: if flag word args[0]'s bit args[1] (column 0) is args[2] |
| `Scr_SetOption` | Op 0x45: entry args[2] (of 8) of a table: args[1] (\| 0x8000 with args[0]) and args[3] |
| `script_op_queue_actor_type_control` | Op 0x68: For the players playing character args[0]: their 3-byte state in the scene (0x280) = {0, args[1], args[2]}; when that's us, a flag for the script |
| `script_op_add_resource_to_type7_actor` | Gives the player playing character 7 (if she has item 0x19D) args[1] of item args[0] (0x12C-0x12E), up to 3 in all (op 0x173) |
| `script_op_insert_object_halfword_pair` | Op 0x85 |
| `script_op_raise_global_request_4bae30` | Op 0x6B |
| `script_op_object_action_adapter_6844c0` | Op 0x82 |
| `script_op_object_position_adapter` | Op 0x89: A sound at (args[2..4]) |
| `script_op_object_flags_40000000` | Op 0x8A |
| `script_op_object_flags_40000008` | Op 0x8B |
| `script_op_object_flags_select_high_bit` | Op 0x8C |
| `script_op_store_indexed_byte_4b9da0` | Op 0x83 |
| `Scr_SetVar` | Op 0x110: Script variable args[0] (0-3, at 0xC8) = args[1] |
| `Scr_ClearVars` | Op 0x114 |
| `Scr_TimerOn` | Op 0x120 |
| `Scr_TimerOff` | Op 0x121 |
| `script_op_change_global_byte` | Op 0x122: Byte 0x295 = args[0]; when it changes, byte 0x294 = 0xFF |
| `func_0065C570` | Op 0x4A: The zones of kind 0 and 2 with id args[0]: flag 0x73 (kind 0) or 0x72 (kind 2) set and 0x74 = args[1] &lt;&lt; 12 \| args[2] |
| `Scr_SetDoorLock` | Op 0x5F: The zones of kind 0 and 2 with id args[0]: 0x68 (unk5A[7]) = args[1] |
| `Scr_SetActorState` | Op 0xB5: The zones of kind 0 with id args[0], and of kind 2 (when unk50 is set): unk71 = args[1], and ... |
| `script_op_random_filtered_type_five` | Op 0x135: The kind-5 zone with id args[0] armed with one of args[1..4] (picked at random by the difficulty's table): none when it's -1, already among the ... |
| `script_op_restart_type_five_three` | Op 0x131: The kind-5 zones with id args[0]: armed (unk3C) with args[1..3] |
| `script_op_restart_type_five_with_byte6e` | Op 0x136: The kind-5 zones with id args[0]: armed (unk3C) with args[1], byte 0x6E set |
| `Scr_SetExamine` | Op 0x55: The kind-5 zones with id args[0]: armed (unk3C) afresh, with args[1] and args[2] |
| `script_op_set_type_five_indexed_halfword` | Op 0x130: The kind-5 zones with id args[0]: armed (unk3C), with args[1] for its slot args[2] & 7 |
| `Scr_PlaceNpc` | Op 0x88: The NPC of model args[0] placed at (args[1..3]) |
| `Scr_SetEnemyGroupGone` | Op 0x164: Enemy group args[0] gone (its bit in D_0048BBC0) |
| `script_op_three_byte_adapter_5a8f40` | Op 0x166 |
| `Scr_IfAllPlayersInRoom` | Op 0x151: if every player still in the game is in room args[0] (args[1] 1) / none is (args[1] 0); false when nobody is left |
| `script_op_condition_selected_actor_room` | Op 0x158: if we are the player in this room is args[0] |
| `script_op_condition_session_mode_zero` | Op 0x180: if is_session_offline (the talk state) is 1 (args[0] 0) or 0 (args[0] 1) |
| `script_op_file1_return_only` | Op 0x190: 0x190 (does nothing in the release) |
| `script_op_call_1b3c40` | Op 0x191: (does nothing in the release either) |
| `script_op_set_global_mask_all` | likely: rsSofdecStop (low; automodellista exact match of a single store) |
| `Scr_PlayMusic` | Op 0x70: plays music args[0] |
| `Scr_HideRoomPart` | Op 0xB1: hides the room part of model args[0] |
| `emit_table_selected_timer_digit` | Draws picture pic of D_006E3610 at column col (D_006E35F0), opaque white |
| `script_op_condition_mapped_resource_type` | Op 0xC2 |
| `Scr_ResetExamine` | Op 0x56: the doors' zones (kind 5) of switch args[0] are set off (reset_collision_proxy_type_five_contact_status_fields_candidate) |
| `Scr_ClearSceneSlots` | Op 0x6A: clears the four entries at D_0048AC10 + 0x280 |

### [scripts_f1.c](scripts_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_set_matching_resource_triplet` | Script command: finds the live kind 0x80 node with the given key and sets its mode to 1 with three values; returns 0 |
| `script_op_set_matching_resource_two` | Script command: finds the live kind 0x80 node with the given key and sets its mode to 2 with three values; returns 0 |
| `script_op_flag_value_adapter` | Script command: sets a flag in the bounded byte bank |
| `script_op_condition_byte_flag_bank` | Script condition: skips the following block unless a bit of the byte flag bank is set (or clear, if negated); returns 2 when it skips |
| `script_op_flag_value_adapter_5709e0` | Script command: shows a map level |
| `script_op_store_indexed_byte_4b9d20` | Script command: stores a byte at an index in the session byte table |
| `script_op_actor_control_adapter_6671d0` | Script command: forces the player into its terminal state |
| `script_op_sound_with_optional_position` | Script command: plays a sound with no position, at a character's position or at a given position; returns 0 |
| `script_op_call_scene_parameter_577ab0` | Script command: calls a scene routine with one parameter |
| `script_op_call_scene_parameter_577b00` | Script command: calls a second scene routine with one parameter |
| `script_op_condition_strided_plus4` | Script condition: skips the following block unless a bit of a table entry is set (or clear, if negated); returns 2 when it skips |
| `script_op_signed_byte_adapter_6ae310` | Script command: enables a room grid object and rebuilds the room's collision |
| `script_op_signed_byte_adapter_6ae390` | Script command: disables a room grid object |
| `script_op_clear_resource_flag10` | Script command: clears flag 0x10 on the active room slot with the given id |
| `script_op_set_resource_flag20` | Script command: sets flag 0x20 on the active room slot with the given id |
| `script_op_word_adapter_5dcb60` | Script command: clears one bit of the upper scene render mask |
| `script_op_word_adapter_5dcb90` | Script command: sets one bit of the upper scene render mask |
| `script_op_store_global_halfword_49f788` | Script command: stores its first argument in a global halfword; returns 0 |
| `script_op_store_actor_byte54d` | Script command: stores a byte in one actor's field at 0x54D |
| `script_op_set_actor_target_transform` | Script command: stores a target position and facing in an actor (4 means the selected one) |
| `script_op_set_selected_actor_flag400` | Script command: sets flag 0x400 on the selected actor and closes the gameplay interface |
| `script_op_set_bounded_actor_flag80000` | Script command: sets flag 0x80000 on one of the four player actors (4 means the selected one) |
| `script_op_condition_selected_actor` | Script condition: skips the false branch when the selected actor has flag 0x80 set |
| `Scr_ArmType33Enemies` | Scr_ArmType33Enemies: room script command, arm type 33 records in two pools |
| `script_op_set_armed_type33_toggle` | Script command: switches the armed type 0x33 enemies with the given id on or off, in the room's records and in the things placed from them |
| `script_op_resource_signed_byte_adapter` | Script command: sets or clears the glint on an item place |
| `script_op_secondary_noop_192` | Returns 0 |
| `script_op_call_681c70` | Script command: clears the local player's ownership in the registry |
| `script_op_warp_partner_to_room` | Script op 0x1A2: moves a player character to a room and place, restarts its state and binds the route to it (or refreshes its room transition) |
| `script_op_set_partner_action` | Script op 0x1A3: sets a player character's scripted action and heading, restarts its state and, for another room's character, plays the reaction when the ... |
| `func_006D1150` | Picks the actor's target and, when found, runs func_006D3B60 on it; otherwise sets the stop bit and runs the handler for the actor's substate |
| `func_006D20F0` | Copies the target's position into the actor's route and runs the handler for its substate; without a target runs func_006D3980 instead |
| `func_006D3A80` | Picks a new action for the 0x6D3A80 actor from the table row the dice choose, after the actor's own set-up, and arms its wait |
| `func_006D3B60` | Picks the actor's next action from D_007092F0 by whether its target is past 300 units, sets its wait timer, and starts motion 4 when entering action 6, step 1 ... |

### [scripts_f2.c](scripts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SetAreaFlag` | Sets a bit in a 16-bit word of flags |
| `func_0066B670` | Resets the script VM: threads 0 and 4 start at the script D_0023AD18 without a wait, the three pairs at 0x90 and the eight sound slots are cleared |
| `func_0066C200` | Returns 0 |
| `func_0066C950` | Script op: runs func_00595390 with the op's three values and its strength, given in hundredths, in mode 0 |
| `func_0066CA50` | Script op: the same as func_0066C950 in mode 1 |
| `func_0066CAD0` | Script command: selects a room light set |
| `func_0066CAF0` | Script command: turns the light of a room light set on |
| `func_0066CB10` | Script command: turns the light of a room light set off |
| `func_0066CB70` | Script command: restores an item place |
| `func_0066CB90` | Script command: takes the item from its place |
| `func_0066CBB0` | Script command: shows the item in its place |
| `func_0066CDF0` | Script command: runs a routine with a halfword and a byte from the command |
| `func_0066CE20` | Script op: makes an item (+4, count +8) that belongs to character +0 and, for a player, puts its slot into the first free byte of their extra items (0xC98 for ... |
| `func_0066CF40` | Script op: the same as func_0066CE20 for every player whose character is the one at +0 |
| `func_0066D090` | Script op: makes an item (+4, count +8) for NPC +0 and puts its slot into the first free item byte of the NPC record with that id and the kind at +0xC. Always ... |
| `func_0066DB80` | Script op: sets bit args[0] in the 12-byte row of D_0048AFB2 for the current area |
| `script_op_restart_type_five_byte_parameter_candidate` | Script op: restarts every type 5 zone with the given id and sets its on flag and three parameters |
| `f2_func_0066E500` | Script command: kills the given player |
| `func_0066EC20` | Script op: plays sound +0 without a position (mode 0), at a player (mode 1; 4 means our own) or at the position from +8 on (mode 2) |
| `script_op_create_resource_callback_task_6b7000` | Creates a callback task bound to the room script model named by args[0] (through the script's byte table at 0x8004), with the task's fields filled from the ... |
| `func_0066FC30` | Script command: runs a scene routine |
| `f2_func_00670410` | Script command: clears flag 0x10 on the active room object with the given id; returns 0 |
| `func_006705C0` | Script command: clears flag 0x40 on the active room object with the given id; returns 0 |
| `script_op_condition_consume_session_counter` | Script condition: takes one from the per-player counter (the local player's while idle, else player 0) and skips the false branch when the test on it fails |
| `script_op_condition_alternate_flag_transition_pair` | Script condition on a pair of flag banks (D_0048AC10 and D_0048ACD0): with the second word set both bits must be set and clear respectively to continue, ... |
| `f2_func_00671430` | Script command: sets the given bit of the upper scene render mask |
| `func_00671BD0` | Script op: sets where a player stands to go through a door (0xABC) and the heading for it (0xAC8); player 4 means our own |
| `func_00672240` | Script condition: passes when the running bit of timer +0 (D_00719628) is as the word at +4 says; otherwise, and for a number from 0x200 on, skips the false ... |
| `func_006723F0` | Script op: switches on the kind 5 zones with id args[0], starting their periodic effect when they were off, and sets their three halfwords from args[1] to ... |
| `func_00660F70` | Script op: like script_op_restart_type_five_byte_parameter_candidate with the full parameter set |
| `func_00672F50` | Script op: counts the players whose id at 0x1E2 equals the op's first word, as present or absent, compares the count with the wanted number and skips the false ... |
| `func_00673770` | Script condition: finds the NPC record with the id at +0 and the kind at +4 and compares the answer with the word at +0x10; test 4 asks whether the NPC is ... |
| `func_00673870` | Script op: moves the first active enemy whose set bytes at 0xBC1 and 0xBC2 are those at +0 and +4 to the position from +8 on, and turns it to the heading at ... |
| `func_00673A60` | Script command: sets one bit of a flag array |
| `func_00673B40` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `func_00673B70` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `script_op_update_matching_scene_record_transform` | Script op: rewrites the position and one word of the first scene record that matches the given two bytes |
| `f2_func_00673DB0` | Script op: sets how many of item +0 are left to the count at +4, at most a full stack; with a count of 0 an item with flag 0x40000 is taken from its holder ... |
| `func_00673EA0` | Script command: runs a second routine with a halfword and a byte from the command |
| `func_00674190` | Script command: runs a routine |
| `func_00674360` | Script command: runs a routine (calls func_001B3800) |
| `func_00674380` | Script command: runs a routine (calls func_001B3810) |
| `func_006CECE0` | Runs the handler for the actor's current substate |
| `Thanatos_Hidden` | Hides the actor and sets its flags at 0x546 and 0x32 |
| `func_006CF640` | Runs the handler for the actor's current substate |
| `func_006D2F00` | Runs the handler for the actor's current substate |
| `func_006C4410` | Resets the actor's counters, light vectors and a few flags to their start values |
| `func_006D4BB0` | Whether this player owns the actor's room, where the session asks for an owner |
| `func_006C4DA0` | Returns whether bit 0x40 of the actor's byte at 0x143 is set |
| `func_006D6AD0` | Runs the handler for the actor's current substate |
| `func_006D6CB0` | Empty function |
| `func_006D6CC0` | Empty function |
| `Enemy60_UnusedStepRead` | Reads the actor's third action byte when it has a target |
| `Enemy60_SetStepTimers` | Sets the wait time of the state being entered from the actor's delay, then polls the target |
| `func_006DA2B0` | Runs the handler for the actor's current substate |
| `func_006DE5A0` | Whether this player owns the actor's room, where the session asks for an owner |
| `func_006DEF60` | Returns 0 |

Drafts that do not match the game yet: `func_0066B860`, `func_0066E770`, `func_0066EF90`.

### [scripts_2.c](scripts_2.c)

| Function | What it does |
|---|---|
| `script_op_condition_predicate_nonzero` | Script condition: skips the following block unless we hold a timed claim slot (or when we do, with args[1] 0); returns 2 when it skips |
| `script_op_condition_predicate_equals_one` | Script condition: skips the following block unless a timed claim slot's state is 1, neither ours (0) nor marked in gClaimTimes (2), or when it is, with args[1] ... |
| `script_op_set_type_one_packed_parameter` | Script command: sets a packed parameter on every kind 1 zone record with the given id; returns 0 |
| `script_op_condition_halfword_mask` | Script condition: skips the following block unless a bit of a halfword mask is set (or clear, if negated); returns 2 when it skips |
| `script_op_set_type_zero_two_word6c` | Script command: sets a word on every kind 0 zone record (and the kind 2 ones with the given sub-id) with the given id; returns 0 |
| `script_op_set_type_one_halfword86` | Script command: sets a halfword on every kind 1 zone record with the given id; returns 0 |
| `func_0065C830` | Script command: the same for second ids 0 and 2, and a word at 0x64 of 0; returns 0 |
| `func_0065C8F0` | Script command: disables the kind 3 zones with the given id and second id 0 or 2, and the kind 4 ones whose word at 0x64 is 0; returns 0 |
| `func_0065C9A0` | Script command: sets a value and a byte on every kind 0 zone record with the given id; returns 0 |
| `script_op_enable_type_three_four_odd` | Script command: enables the kind 3 zones with the given id and second id 1 or 3 (3 also gets the halfword at 0x58), and the kind 4 ones whose word at 0x64 is ... |
| `script_op_disable_type_three_four_odd` | Script command: the same for second ids 1 and 3, and a word at 0x64 of 1; returns 0 |
| `func_0065CD90` | Script command: enables every kind 1 zone record with the given id; returns 0 |
| `func_0065CDF0` | Script command: disables every kind 1 zone record with the given id; returns 0 |
| `func_0065CE50` | Script command: enables every kind 0 and kind 2 zone record with the given id; returns 0 |
| `func_0065CED0` | Script command: disables every kind 0 and kind 2 zone record with the given id; returns 0 |
| `script_op_select_paired_control_action` | Script command: sets the control gate, or clears the gates when the argument is 0; returns 0 |
| `script_op_store_global_byte_4b9d17` | Script command: stores the byte at 0x48AEA7; returns 0 |
| `script_op_call_1ae190_zero` | Script command: stops stream channel 0; returns 0 |
| `func_0065D640` | Script command: enables every kind 9 zone record with the given id and sets its second id; returns 0 |
| `script_op_create_callback_task_5d93f0` | Script command: starts a positional sound task at the given position; returns 0 |
| `script_op_set_record32_flag1` | Script command: sets flag 1 on the numbered record of a table of 32, if it is in use; returns 0 |
| `script_op_clear_record32_flag1` | Script command: clears flag 1 on the numbered record of a table of 32, if it is in use; returns 0 |
| `script_op_object_create_default_adapter` | Script command: places an NPC model at (0, 0, 0) (200 and up name one through gRoomNpcIds); returns 0 |
| `script_op_object_release_and_notify` | Script command: takes an NPC model out of the room (200 and up name one through gRoomNpcIds) and removes its entity; returns 0 |
| `script_op_remove_object_pairs_all_rows` | Script command: takes a model out of every scenario's list of NPC models; returns 0 |
| `script_op_remove_object_pairs_row` | Script command: takes a model out of one scenario's list of NPC models; returns 0 |
| `script_op_create_callback_task_5d8850` | Script command: creates a callback task and gives it the first argument |
| `script_op_store_global_word_49f784` | Script command: stores the word at 0x470924; returns 0 |
| `script_op_create_linked_task_type_five` | Script command: creates a type 5 linked task with the scenario's callback for the given id; returns 0 |
| `script_op_set_global_mask_bit_4b9d0c` | Script command: sets one bit of the global mask |
| `script_op_clear_global_mask_bit_4b9d0c` | Script command: clears one bit of the global mask |
| `script_op_clear_global_mask_all` | Script command: clears the mask at 0x48AE9C; returns 0 |
| `script_op_clear_extended_flag_bit` | Script command: clears one bit of the flag words at 0x48BFA0; returns 0 |
| `script_op_set_scaled_parameters` | Script command: sets four scene parameters from thousandths and starts the effect for each fixed actor; returns 0 |
| `script_op_store_session_counter` | Script command: stores a value in counter n of our player (offline) or of player 0 (online); returns 0 |
| `script_op_set_linked_actor_halfword66` | Script command: sets the halfword at 0x66 of a door zone (kind 0), or of both zones of a kind 2 door; returns 0 |
| `func_0065FF50` | Script command: enables every kind 13 zone with the given second id and sets its halfword at 0x62; returns 0 |
| `script_op_enable_records_matching_words` | Script command: enables every zone record with the given id and second id; returns 0 |
| `script_op_duplicate_byte_adapter_63f370` | Script command: stores a byte in the shared control byte table at its own number; returns 0 |
| `script_op_set_type_four_word68` | Script command: sets a word on every kind 4 zone record with the given second id; returns 0 |
| `script_op_set_global_byte_4bae89_bit1` | Script command: sets bit 0 of the byte at 0x48C019; returns 0 |
| `script_op_halfword_adapter_570120` | Script command: shows a text message for 60 frames |
| `script_op_store_banked_halfword_4ba420` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `script_op_clear_flag` | Script op: enemy group args[0] back (its bit in D_0048BBC0 cleared; the marks of its enemies gone) |
| `script_op_resource_two_halfword_adapter` | Script command: puts an item back in its place |
| `func_006CE2C0` | Script command: sets a room's variant and runs func_00825E30(2); returns 0 |
| `func_006D0360` | Sends the actor's one-time event for the scenario and runs the handler for its current substate |
| `func_006D0A80` |  |
| `func_006D12F0` | Runs the handler for the actor's current substate and counts down the timer at 0xD56; byte 0x32 stays 0xFF until it runs out |
| `func_006D2C20` | Tells whether the target is close enough: within 200 units when its condition is 2 or 3 or the actor's byte 0xD6B is set, otherwise within 150 |
| `func_006D4330` | Picks a random value for a session variable and puts the actor in action 2, substate 3 |
| `func_006D4410` | Returns 2 while the actor plays the second of two motions between frames 110 and 240, 1 in the rest of it or in the first motion, else 0 |
| `dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate` | Plays the sounds and applies the collision and descriptor changes of the 703300 actor's motions as their listed frames pass |

### [scripts_3.c](scripts_3.c)

| Function | What it does |
|---|---|
| `interpret_context_filtered_room_script` | Runs script thread t until it sleeps or ends, skipping the instructions that are not for the player the script is running as; an if-block that is skipped is ... |
| `func_006CCEE0` |  |
| `query_first_context_selected_script_flag` | Tests script flag n in the current script context |
| `script_op_e3_condition_first_context` | Op 0xE3 online: if this player's event flag args[0] is args[1] |
| `script_op_ed_condition_first_flag` | Op 0xED online: if this player's event flag args[0] is set and its second-set flag clear, is args[1] |
| `script_op_ef_condition_second_context` | Op 0xEF online: if this player's second-set event flag args[0] is args[1] |
| `query_second_context_selected_script` | Tests script flag n in the current second flag set |
| `set_first_script_flag_in_selected` | Sets script flag n in the current first flag set (and in its mirror sets in the main context) |
| `set_second_script_flag_in_selected` | Sets script flag n in the current second flag set (and in its mirror sets in the main context) |
| `clear_first_script_flag_in_selected` | Clears script flag n in the current first flag set (and in its mirror sets in the main context) |
| `clear_second_script_flag_in_selected` | Clears script flag n in the current second flag set (and in its mirror sets in the main context) |
| `script_op_route_global` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `script_op_route_second_context` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `script_op_1a1_set_single_actor_weight` | Op 0x1A1 online: the partner AI mode args[2] for player args[1] (args[0] 0), or for the partners playing character args[1] |
| `script_op_1a4_set_active_single_actor` | Op 0x1A4 online: The partner script ops (offline): on player args[0] when it is a partner |
| `script_op_1a5_set_eight_active_single` | Op 0x1A5 online: Every partner: unk1034 = (args[0] == 1) |
| `script_op_1a6_set_single_actor` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `script_op_1a7_clear_single_actor` | Op 0x1A7 online |
| `script_op_1a8_set_eight_active_single` | Op 0x1A8 online: Every partner: unk10A8 = args[0] (0-2) |
| `script_op_1a9_deactivate_single_actor` | Op 0x1A9 online: Partner args[0] leaves |
| `script_op_1aa_condition_single_actor` | Op 0x1AA online: if partner args[0] is player args[1] at place args[2] and within 30 of it |
| `BitTest` | Bit n of a flag array (the word is read before the mask is made) |
| `script_op_1ab_deactivate_selected_single` | Op 0x1AB online: Our partner leaves when event flag args[1] (args[0] 0: the shared one, else this player's) is args[2] |
| `script_op_1a0_select_single_resource` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `func_006CDA90` | Op 0x50 online: Sets the value of the zones (and, for the player, the offline switches) of kind 0 with id args[0] or kind 2 with ids args[0], args[2] to args[1] |
| `script_op_f3_set_scene_half_66` | Op 0xF3 online: Sets the value (0x66) of the zone with id args[0] (kind 2: both of its halves) to args[1] |
| `script_op_f0_clear_room_mask_byte` | Op 0xF0 online: Clears what script_op_f1_set_room_mask_byte marks |
| `script_op_f1_set_room_mask_byte` | Op 0xF1 online: Marks id args[0] (in the scene: set_indexed_upper_scene_render_mask_bit_candidate's flag too) as done for this player |
| `script_op_f6_activate_category_d_scene` | Op 0xF6 online: Arms the kind-13 zones with id args[0], with args[1] (at 0x62) |
| `func_006CEB20` | Op 0x104 online: Arms the zones of kind args[0] with id args[1] (and second id args[2] for kinds 2 and 3; where a kind keeps its id differs) and the matching ... |
| `func_006CEDB0` | Op 0x105 online: Disarms the zones of kind args[0] with id args[1] (and second id args[2] for kinds 2 and 3; where a kind keeps its id differs) and the ... |
| `func_006CDD80` | Op 0x53 online: Disarms the kind-3 zones (sub-kinds 0 and 2) and the kind-4 zones (0x64 0) with id args[0], and the matching offline switches |
| `func_006CDC00` | Op 0x52 online: Arms the kind-3 zones (sub-kinds 0 and 2; 2 also takes args[1] at 0x58) and the kind-4 zones (0x64 0) with id args[0], and the matching offline ... |
| `func_006CDFF0` | Op 0x58 online: Arms the kind-3 zones (sub-kinds 1 and 3; 3 also takes args[1] at 0x58) and the kind-4 zones (0x64 1) with id args[0], and the matching offline ... |
| `func_006CCE30` | Starts thread t on routine 8 of room's script (and thread 5 on routine 12) |
| `func_006CCD20` | Starts each of the first three characters' threads on their rooms' scripts |
| `func_006CCDA0` | Offline, for a partner: starts its character's thread on its room's script |
| `func_006CCDE0` | Runs the first character's thread on room's script, as our own player |

### [scripts_4.c](scripts_4.c)

| Function | What it does |
|---|---|
| `func_0065A370` | likely: Script_SetUpRoom (high; resets the script threads and relocates the room script; not applied: the main executable calls it) |
| `func_0065A2B0` | likely: Script_SetUpEmpty (high; points threads 0 and 4 at the empty script; not applied: the main executable calls it) |
| `Script_LoadSceneTables` | Copies the lists the script header's entries 8-11 and 14-15 point at into the scene's tables |
| `Script_RunThread` |  |
| `Script_RunRoomStart` | Runs routine 0 of the room script on thread 0 |
| `Script_RunRoomRoutine1` | Runs routine 1 of the room script on thread 0 |
| `Script_UpdateDelayedFlags` |  |
| `Script_Update` |  |
| `Script_SkipInstructions` | Skips n instructions |
| `Script_IsIfInstruction` | Whether insn opens an if-block (its opcode is in D_006E3640's list, ended by -1) |
| `Script_SkipFalseIf` | A false if: skips to the matching else (0xE4, run what follows) or endif (0xE5) |
| `Script_SkipElse` | At an else: skips to the matching endif |
| `Script_StartIdleThreads` | Starts threads 1-3 on the built-in idle script and thread 5 on the empty one |
| `Script_Load` | Takes the room script (size bytes) into the script buffer at 0x8000, turns its 16 routine offsets into pointers and, online, starts threads 1 and 5 on routines ... |

### [scripts_5.c](scripts_5.c)

| Function | What it does |
|---|---|
| `script_op_condition_flag_bank_4b9a80` | Script condition: skips the following block unless a bit of the flag bank is set (or clear, if negated); returns 2 when it skips |
| `script_op_condition_byte_index_flag_bank` | Script condition: skips the following block unless a bit of the flag bank is set (or clear, if negated); returns 2 when it skips |
| `script_op_clear_strided_halfword_bank` | Script command: clears one bit of a row of the strided halfword bank |
| `script_op_enable_typed_linked_records` | Arms the zones of kind args[0] picked by id args[1] (and args[2] for kinds 2 and 3) |
| `script_op_disable_typed_linked_records` | Disarms the zones of kind args[0] picked by id args[1] (and args[2] for kinds 2 and 3) |
| `script_op_add_counter_four` | Script command: adds a value to one of four (File 2: eight) counters; returns 0 |
| `script_op_subtract_counter_four` | Script command: subtracts a value from one of four (File 2: eight) counters; returns 0 |
| `script_op_set_zone_value` | Online: sets the value args[1] and the byte args[2] of the kind-0 zones with id args[0], and the value of the matching offline switches that are on |
| `script_op_disarm_switch_zones_b` | Op 0x59 online: disarms the kind-3 zones (sub-kinds 1 and 3) and the kind-4 zones (0x64 1) with id args[0], and the matching offline switches |
| `script_op_arm_zones_1` | Online: arms the kind-1 zones with id args[0] and the matching offline switches |
| `script_op_disarm_zones_1` | Online: disarms the kind-1 zones with id args[0] and the matching offline switches |
| `script_op_arm_zones_0_2` | Online: arms the kind-0 and kind-2 zones with id args[0] and the matching offline switches |
| `script_op_disarm_zones_0_2` | Online: disarms the kind-0 and kind-2 zones with id args[0] and the matching offline switches |

### [scripts_6.c](scripts_6.c)

| Function | What it does |
|---|---|
| `script_op_condition_flag_bank` | Script condition: tests one bit of flag bank 0 to 2 and skips the false branch when it is set (or clear, with the third word set) |
| `func_006D1FC0` | Moves the actor to the next waypoint of its route, or to its target when it has none, and wraps the step counter after 16 |
| `func_006D3320` | Sets bit 4 of byte 0x45 of the actor's enemy set, saves its word at 0x11C and runs the handler for its current substate |
| `func_006D3370` | Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40), then plays it and hands over to the next ... |
| `func_006D3880` | Starts the motion a table row names on every animation track of the actor that has no active bank |

### [scripts_7.c](scripts_7.c)

| Function | What it does |
|---|---|
| `func_006D3980` | func_006C4410 for another kind (start point D_006F4D2C's second); a kind that has lost 1000 hp since unkD4E staggers (action 2-4) instead of func_006D3A80 |
| `func_006D4380` | Unless Enemy_IsRunByThisMachine says so, starts action 5 with a random one of D_0023B3D0's waits |
| `func_006D4040` | Whether player p is hidden from t (Thing_IsPlayerHidden) |
| `Thanatos_TakeHitB` | Takes a hit on Thanatos in its second update (Thanatos_UpdateScripted; Thanatos_TakeHit is the first one's): notes the attacker and from which eighth around it ... |

### [scripts_8_f1.c](scripts_8_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_select_object_resource_candidate` | Script op: the NPCs of model args[0] hold item args[1] (if they carry it) |

### [scripts_9_f1.c](scripts_9_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_set_resource_flag10` | Script op: the room's extra thing args[0] (0-0x1F) gets flag 0x10 |

### [scripts_10.c](scripts_10.c)

| Function | What it does |
|---|---|
| `func_006D36F0` | func_006C4300 for another kind: func_006D3800, the banks from D_007092A0[set], then func_006D3880 and activate_actor_animation_track_banks |

### [scripts_11_f1.c](scripts_11_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_queue_actor_control` | Script command: for actor args[0] (4: our player), command 0xF0 restores its saved transform with the position from entry args[8] of D_00489C10, 0xF1 restores ... |
| `script_op_queue_actor_control_with_mode` | Script command: the same as script_op_queue_actor_control, but first stores the mode args[0xC] in the actor (0xAD5) and marks it as set (0xAD4) |
| `script_op_create_actor_callback_task` | Script command: creates a callback task for an actor resource and binds a model slot to it |
| `script_op_set_extended_flag_bit` | Script command: sets one bit of the extended flag array |
| `script_op_clear_actor_mapping_flag80` | Script command: clears flag 0x80 of an actor's mapping entry |
| `script_op_clear_alternate_actor_mapping` | Script command: clears flag 0x80 of an actor's alternate mapping entry |
| `script_op_set_alternate_actor_mapping` | Script command: sets flag 0x80 of an actor's alternate mapping entry |
| `script_op_adjust_actor_matrix` | Script op: turns the mapped actor's matrix by a table entry and shifts it by the entry's offset |
| `script_op_set_grid_object_pos` | Script op: moves the grid object with the given id to a cell inside the room and republishes its center |
| `script_op_condition_counter_four_unsigned_compare` | Script condition: compares one of four counters with a value (by the mode word: equal, different, below, above, at most or at least) and skips the false branch ... |
| `script_op_disarm_type33_records` | Script command: disarms every type 0x33 slot and kills every type 0x33 actor that belongs to the given owner id; returns 0 |
| `script_op_arm_type35_records` | Script command: arms every type 0x35 slot and actor that belongs to the given owner id with a health and two values; returns 0 |
| `script_op_1ad_mark_active_first_three` | Script command: sets a flag on one of the first three player actors when it is active |
| `func_006D0C00` | Plays motion 0xA, waits two frames (scaled by the frame rate) after it ends, then turns the actor half a turn and puts it in action 5 |
| `func_006D11C0` | Plays the actor's current motion, then waits out its timer and the end of the animation before handing over |
| `func_006D2B30` | The same as func_006C21E0, but with the whole low byte of the frame |
| `func_006D34D0` | In an online session, sends the actor's current action record |
| `func_006D3510` | Plays the strike motion of a hit actor (turning it around when the blow lands past frame 40), then the follow-up motion, counts down 90 frames and sets event ... |
| `func_006D3800` | The same body as adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate, for another actor kind |

### [scripts_11_f2.c](scripts_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0066C270` | Copies a session value from one table to another for the current index |
| `func_0066C520` | Copies a session value from one table to another for the current index |
| `func_0066CBD0` | Script command: enables the alternate way an item resource is created |
| `func_0066D420` | Script op: for each NPC record of the given model and variant, puts the carried item whose id is the one at +4 in its hand; always returns 0 |
| `func_0066D6F0` | Script command: sets a flag in the bounded byte bank |
| `func_0066DAC0` | Script command: shows a map level |
| `func_0066E210` | Script command: sets the variant of a room |
| `func_0066E470` | Script command: unless our character is out of the game, sets D_0048BF89 and D_00389696 and sends its final state to the others; returns 0 |
| `func_0066E6D0` | Script command: sets byte unk54D of every player to args[0]; returns 0 |
| `func_0066E730` | Script command: sets the first byte of a row of the three-byte table at 0x4900F0 to 0xFF, unless it is 0 |
| `func_0066E940` | Script command: marks the start record of each of the four players that has one as used (0xFF); returns 0 |
| `func_0066EB50` | Script command: ramps the level of stream channel 0 down to 0 over the given frames |
| `func_0066EB80` | Script command: ramps the level of stream channel 0 to 0x7F over the given frames |
| `func_0066EF40` | Script command: runs func_006634C0 for NPC args[0] with args[1]; ids from 200 are the room's own (gRoomNpcIds) |
| `func_0066F2A0` | Script command: sets a byte of the table that follows the room variants |
| `func_0066FA80` | Script command: starts one of the two scene effects func_005479C0 knows |
| `func_0066FAA0` | Script command: ends the effects that have flag 0x20000 |
| `func_0066FC50` | Script command: clears bit 0x80 of the byte at 0x475080 that the room script's 32-entry table gives for the id |
| `func_0066FC90` | Script command: sets bit 0x80 of the byte at 0x475080 that the room script's 32-entry table gives for the id |
| `func_0066FCD0` | Script command: clears bit 0x80 of the byte at 0x475080 that the room script's 16-entry table gives for the id |
| `func_0066FD10` | Script command: sets bit 0x80 of the byte at 0x475080 that the room script's 16-entry table gives for the id |
| `func_006700C0` | Script command: enables a room grid object and rebuilds the room's collision |
| `func_006700E0` | Script command: disables a room grid object |
| `func_00670F30` | Script op: raises the event flag at +8 when some player's character record matches the kind at +0 and the id at +4; always returns 0 |
| `func_00671410` | Script command: clears one bit of the upper scene render mask |
| `func_00671690` | Script command: stores the halfword at 0x475078 |
| `func_006716B0` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `func_00671710` | Script command: has our character react with reaction args[0] (unkAD4, unkAD5); returns 0 |
| `func_00671810` | Script command: sets byte 0x549 of a player |
| `func_00671D00` | Script command: gives our character flag 0x400, keeps the map from being opened and closes the game's menus; returns 0 |
| `func_00671DE0` | Script command: gives player args[0] (4: ours) flag 0x80000; returns 0 |
| `func_00672150` | Script command: clears the four fact words at 0x491188 |
| `func_00672180` | Script command: sets the id of the item picked last |
| `func_00673670` | Script command: adds 1 to the current script's counter; returns 0 |
| `script_op_arm_type35_records` | Script command: arms every type 0x35 slot and actor that belongs to the given owner id with a health and two values; returns 0 |
| `func_00673ED0` | Script op: raises or clears the flag at +4 (in D_0048AC10) by whether the local player holds the item at +0; always returns 0, and does nothing for a ... |
| `func_006CFCC0` | Plays motion 7, waits two frames (scaled by the frame rate) after it ends, then turns the actor half a turn and puts it in action 5 |
| `func_006D0830` | Starts action 7 and picks its step from a per-slot table for the room variants 4, 0x50 and 0x56, then puts the actor back at its home position and heading |
| `func_006D08F0` | Whether the actor's points at 0xD2C and 0xC60 are the same |
| `func_006D0950` | Whether the actor's points at 0xABC and 0xC60 are the same |
| `func_006D0E20` | Runs the handler for the enemy's current substate, then sets player flag 0x50 outside scenes 0x15 to 0x17 |
| `Thanatos_SetTurnToPoint` | Works out the turn step and the number of frames the actor needs to face a target point |
| `func_006C21E0` | The frames of motion 0xC8 that start something: returns 0x2A, 0x18, 0x1A or 0x28 on them and 0 on the others; 1 during another motion, 0 while the target is ... |
| `filter_kind_by_distance` | Returns the requested kind while the target is within that kind's range, else 0; while its score (0xC00) is below 250 the range does not matter |
| `func_006D2760` | Runs the handler for the enemy's current substate with its target in D_24B264 (func_006C4410 without one), then sets player flag 0x50 outside scenes 0x15 to ... |
| `func_006D3870` | Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, then runs the handler for its current substate |
| `func_006D4680` | Sets flag 1 on the actor and runs the handler for its current substate |
| `func_006D47F0` | While motion D_0074DD6A plays, between frames 240 and 770, turns the enemy a quarter turn and resets the rotation of model bone 1 |
| `func_006D4F90` | Turns the actor round for the check and looks through the four players for one it may act on behind it; returns the player's number or -1 |
| `func_006D5050` | Tells whether the line from the actor to the one in D_24B264 is blocked on grid 0 |
| `func_006D57E0` | Tells whether the actor's saved action (0xCDA) is 1, 5 or 6; the two branches on its definition test the same |
| `MotionEvents_006C5480` | Motion events of things of kind 0x2B (D_00718320): the sounds and attacks of each motion as its listed frames pass; variants other than 0 (0xBD2) use ... |
| `func_006D8C10` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `func_006D97F0` | Script op: for each computer-controlled partner sets the byte at 0x10D0 to 2, 1 or 0 for args[0] of 2, 1 or anything else |
| `func_006D9C00` | Script command: sets byte 0x32 and status 0x10000000 of one of the first three players, when it is in use |
| `func_006DAF40` | Plays motion 0xA, waits two frames (scaled by the frame rate) after it ends, then turns the actor half a turn and puts it in action 5 |
| `func_006D2B30` | Like func_006C21E0, but on the exact frame, so all five are reached |
| `func_006DDD20` | While motion D_0074DD6A plays, between frames 240 and 770, turns the enemy a quarter turn and resets the rotation of model bone 1 |
| `func_006DE4B0` | Turns the actor round for the check and looks through the four players for one it may act on behind it; returns the player's number or -1 |
| `func_006DEF10` | Puts the actor in action 1, step 0xE1, saves its start position and sends its state to the other players |
| `func_006D2460` | Whether the Thanatos should let go of its target (D_0023BFF4): a player or NPC that is out of the game, has bit 0x400 or 8 of 0xBB8, or is in motion kind 0xA; ... |
| `Thanatos_CanKeepTarget` | 1 while the Thanatos's target (D_0023BFF4) is a player or NPC who is in the game, without bit 0x400 or 8 of 0xBB8 and not in motion kind 0xA; with any other ... |

### [scripts_12_f2.c](scripts_12_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0066C340` | Script condition: skips the following block unless a coin toss with random stream args[0] comes up 1 (0 when args[1] is 0); returns 2 when it skips |
| `func_0066D8C0` | Script op: tests an event flag, picked by the low byte plus a random part within the high byte's mask, against the setting at +4; skips the next block and ... |
| `func_00670100` | Script condition: skips the following block unless the room object of id args[0] exists, has args[4] as its unk2 and is without flag 2; returns 2 when it skips |
| `func_006701C0` | Script condition: skips the following block when the id args[0] has no room object; when args[4] is 0, when it has one without flag 2; returns 2 when it skips |
| `Scr_IfKindInGame` | Script condition: skips the following block unless character args[0] is in the game (when args[4] is 0: unless it is not); returns 2 when it skips |
| `func_00671D60` | Script op: gives the local player a pending reaction (0xAD4) of kind args[0] with the value args[1] |
| `func_00672E50` | Script op: goes on when every player is in the game (args[0] set) or when some player is out of it (args[0] 0); otherwise skips the next block and returns 2 |
| `Scr_IfOurKind` | Script condition: skips the following block unless we play character args[0] (when args[1] is 0: unless we do not); returns 2 when it skips |
| `func_006736A0` | Script condition: skips the following block unless our character has status 0x20 (when args[0] is 0: unless it has not); returns 2 when it skips |
| `func_006741B0` | Script condition: skips the following block unless an item args[4] lies in room args[0] (when args[8] is 0: unless none does); returns 2 when it skips |
| `f2_func_00674260` | Script op: takes item args[1] from the inventory of player args[0] (the local player when it is 4) |
| `func_006D09B0` | Once past its first phase, an actor with unkD65 clear that finds a target goes on to Thanatos_PickSpottedAction; otherwise runs the handler for its substate ... |
| `func_006D35A0` | Moves the actor's record along its route to the next point and updates its position |
| `Thanatos_PlaceAtRoomEntry` | Puts the actor at the fixed position and heading of scenarios 0x51, 0x53, 0x56 and 0x5B (two of them by an event flag) and returns 0 or 1; any other scenario ... |
| `func_006D3F40` | Waits 180 frames (scaled by the frame rate), then sets the actor up again; outside scenes 0x15 to 0x17 it keeps player flag 0x50 set |
| `func_006D5740` | When func_006D57E0 allows it, measures the way from the actor to the saved position (0xCBC) and the turn to the saved heading |
| `func_006D9610` | Script op: for each computer-controlled partner sets the word at 0x1050 to 1 when args[0] is 1, else to 0 |
| `func_006D9870` | Script command: takes partner args[0] out of the game, leaving behind what it holds; nothing for a person's character |
| `func_006DA580` | Waits out the actor's timer in its current motion, then runs Enemy_RecoverFromHit |
| `func_006DB4C0` | Once past its first phase, an actor with unkD65 clear that finds a target goes on to Thanatos_PickActionFromTable; otherwise sets bit 0 of the byte at 0x115 ... |
| `func_006D1360` | Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x19/0x1A by the motion now playing and act[1], waits for the animation and the view check, then hands ... |
| `func_006DCF50` | Starts motion 5 on the actor and ticks it until its animation ends, then runs the next step |
| `func_006DDFB0` | Picks a new four-step action for the actor from the table row the dice choose and arms its wait, unless the actor's state check refuses |
| `func_006D4380` | Sends an enemy whose room another machine owns to action 5 with a random wait; returns 1 when it did |
| `dispatch_actor_703300_motion_frame_audio_and_event_crossings_candidate` | Motion events of the other variants of things of kind 0x2B (MotionEvents_006C5480): the sounds and attacks of each motion as its listed frames pass |
| `func_006DFF00` | Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit |
| `func_006E4480` | Starts effect 3 at the position chosen by the job's first value, then ends the job |

### [scripts_13_f1.c](scripts_13_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_set_flag_on_actor_pair_match` | Script command: sets an event flag when a character matching the two given bytes is found; returns 0 |
| `script_op_scenario1c_reassign_type1b_room_candidate` | In scenario 0x1C, moves the type 0x1B enemy set named by the script op to the room a living player is in, unless two such sets already stand there, and marks ... |

### [scripts_14_f2.c](scripts_14_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `f2_func_0066C3E0` | Script command: moves the script's counter to its next entry and loads its program position |
| `f2_func_0066CC60` | Script command: takes an item from its holder |
| `Scr_MessageF2` | Op 0x62 (File 2): a message (args[0..4]); a stock one when our character is in no state to (status 0x30) |
| `func_0066FFF0` | Script condition: skips the following block unless bit args[1] of room args[0]'s open word is set (clear when args[2] is 0); returns 2 when it skips |
| `func_00670380` | Script command: sets flag 0x10 on the active room object with the given id; returns 0 |
| `func_006704A0` | Script command: sets flag 0x20 on the active room object with the given id; returns 0 |
| `func_00670530` | Script command: sets flag 0x40 on the active room object with the given id; returns 0 |
| `script_op_random_filtered_type_five` | Script op: when the local player is the one in charge, arms the kind 5 zone args[0] with the position that args[1..4] holds for the current difficulty (File 1 ... |
| `script_op_warp_partner_to_room` | Script op 0x1A2: moves a player character to a room and place, restarts its state and binds the route to it (or refreshes its room transition) |
| `script_op_set_partner_action` | Script op 0x1A3: sets a player character's scripted action and heading, restarts its state and, for another room's character, plays the reaction when the ... |
| `script_op_give_slot_partner_item` | Script op: gives the item args->item to the computer-controlled partner in player slot args->player |
| `script_op_give_partner_item` | Script op: gives the item args[2] (count args[6]) to the computer-controlled partner whose character is args[0] |

### [scripts_15_f1.c](scripts_15_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_queue_selected_actor_request` | Script command: queues a request with an argument for the selected player actor |
| `script_op_queue_selected_actor_parameter` | Script command: queues a request with an argument and a parameter for the selected player actor |

### [scripts_16_f2.c](scripts_16_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0066D4F0` | Script command: finds the live kind 0x80 node with the given key and sets its mode to 1 with three values; returns 0 |
| `func_0066D590` | Script command: finds the live kind 0x80 node with the given key and sets its mode to 2 with three values; returns 0 |
| `func_0066E800` | Script command: books start point args[8] for player args[0] (4: ours) |
| `func_0066E9B0` | Script command: books start point args[8] for player args[0] (4: ours) |
| `script_op_adjust_actor_matrix` | Script op: turns the mapped actor's matrix by a table entry and shifts it by the entry's offset |
| `script_op_set_grid_object_pos` | Script op: moves the grid object with the given id to a cell inside the room and republishes its center |
| `script_op_condition_counter_four_unsigned_compare` | Script condition: compares one of eight counters with a value (by the mode word: equal, different, below, above, at most or at least) and skips the false ... |
| `func_006E50E0` |  |
| `func_006E5550` |  |
| `func_006E5C40` |  |

### [scripts_17_f1.c](scripts_17_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_give_slot_partner_item` | Script op: gives the item args->item to the computer-controlled partner in player slot args->player |
| `script_op_give_partner_item` | Script op: gives the item args[2] (count args[6]) to the computer-controlled partner whose character is args[0] |

### [scripts_18_f2.c](scripts_18_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006D4B20` | Returns 1 when the enemy is ours to run (func_006D4BB0); otherwise puts it in action 5 with a random wait from D_0023B2F0 (over gFrameStep) and returns 0 |
| `func_006D5890` | The same steps as func_00679230 with motions 4 and 3; the halfword at 0xBD2 chooses between two motion routines |
| `func_006D9760` | When the player record named by the first value is in use and its byte 0xBB4 is set, clears its fields at 0x10C4 and 0x10C8 and runs two reset calls |
| `func_006DC4F0` | Runs the handler for the enemy's current substate with its target in D_0024B298 and the target's position in unkC60; Enemy_RecoverFromHit without a target |
| `func_006E5030` | Job: starts the callback task Task_LiftRoomModelWithSound, resets camera args[2] when it is the one in use, and ends |

### [scripts_19_f1.c](scripts_19_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_006D3F80` | Returns the index of the first of the four players behind the actor, within 500 units, that the actor may act on, or -1 (it turns the actor half round for the ... |

### [scripts_20_f2.c](scripts_20_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006720D0` | Clears four bytes of a counter table |
| `func_00672100` | Script command: sums four counters into a session variable |

Drafts that do not match the game yet: `task_slide_door_slot_along_z`.

### [scripts_21_f2.c](scripts_21_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `tick_actor_follow_target` | Keeps an actor on its target: copies the target's position to the actor's vector at 0xC60 while the byte at 0xD84 is clear, runs the handler for the current ... |

### [scripts_22_f2.c](scripts_22_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006C4300` | Same as GMutant_SetMotion with the tables D_0074CC14 and D_0074C908, after passing the motion to func_006D47F0 |

### [scripts_23_f2.c](scripts_23_f2.c)

**File 2 only.**

### [scripts_24.c](scripts_24.c)

| Function | What it does |
|---|---|
| `script_op_restart_type_five_byte_parameter_candidate` | Script op: restarts every type 5 zone with the given id and sets its on flag and three parameters |
| `script_op_selected_actor_transition_candidate` | Script command: unless the selected player is out of the game, sets two flags and publishes its terminal state |
| `script_op_set_all_actor_byte54d` | Script command: stores a byte in every player actor's field at 0x54D |
| `script_op_create_resource_callback_task_6b7000` | Creates a callback task bound to the room script model named by args[0] (through the script's byte table at 0x8004), with the task's fields filled from the ... |
| `script_op_condition_mapped_resource_presence` | Script condition: tests whether the resource mapped to the given slot exists (second byte set) or is absent, and skips the false branch otherwise |
| `script_op_condition_consume_session_counter` | Script condition: takes one from the per-player counter (the local player's while idle, else player 0) and skips the false branch when the test on it fails |
| `script_op_condition_alternate_flag_transition_pair` | Script condition on a pair of flag banks (D_0048AC10 and D_0048ACD0): with the second word set both bits must be set and clear respectively to continue, ... |
| `func_00660F70` | Script op: like script_op_restart_type_five_byte_parameter_candidate with the full parameter set |
| `script_op_condition_any_actor_excluded_predicate` | Script condition over the actors (gPlayers, D_0023BE14 of them): with the flag set it skips the false branch as soon as one is out of the game; with the flag ... |
| `script_op_update_matching_scene_record_transform` | Script op: rewrites the position and one word of the first scene record that matches the given two bytes |
| `script_op_set_resource_quantity_with_cap_candidate` | Script op: sets the owned item's count, capped at its maximum; an item that cannot be kept at zero is taken from its holder instead |
| `script_op_set_session_flag_from_actor_resource_test` | Script op: sets or clears a bit of the session flag words according to Char_FindItemSlot on the local player |
| `func_006D1360` | Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x19/0x1A by the current frame and act[1], waits for the animation and the view check, then hands over to ... |
| `Scr_MotionStepSpawningFloorEffects` | Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x17 by the motion now playing, and at frame 110 of 0x17 puts effect 0x81 on the floor under two bones of ... |
| `func_006D0150` | Sets up an enemy of the kind func_006D3980 finishes: targets the first player in play (D_0023C028), builds its matrix, shows it, starts motion 0, sets its full ... |
| `Thanatos_ScriptedRouteAheadStep` | A scripted Thanatos's route step (from D_00709210): like Thanatos_RouteAheadStep it goes from node to node of the route map, each time taking the neighbour ... |
| `Thanatos_ScriptedTryRetarget` | Whether a scripted Thanatos turns on a player now (then it starts action 2, step 3, and this gives 1) |
| `Thanatos_ScriptedChaseWalkStep` | A scripted Thanatos's chase walk (a step from its tables): like Thanatos_ChaseWalkStep it walks after its target, by the route map (Nav_NextPoint) while ... |
| `Thanatos_ScriptedJumpAtTarget` | A scripted Thanatos's leap onto its target: it crouches (motion 5) unless already standing in motion 4, jumps up and forward with motion 0x11 (rising at 150, ... |
| `Thanatos_ScriptedChaseRunStep` | A scripted Thanatos's chase run: it runs after its target for up to 240 frames (then rests, action 2 step 3), steering like the walk step at four times its ... |
| `Thanatos_ScriptedPatrolWalkStep` | A scripted Thanatos's patrol walk: it walks (motion 3) from route node to node, each time taking the neighbour most nearly ahead, steering at its own turn ... |
| `Thanatos_ScriptedLeapAlongRoute` | A scripted Thanatos's run of leaps: like Thanatos_ScriptedJumpAtTarget it crouches, leaps up and comes down, but each time it comes down on the next waypoint ... |

### [scripts_port_f2.c](scripts_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SetAreaFlag` | Turns on mark number `bit` (0 to 15) of a set of 16 on/off marks kept in one number |
| `Script_ResetThreads` |  |
| `Script_LoadSceneTables` | Copies the lists of a room script into D_0048AC10: the area each room is in, then for three groups of enemies the type, the kind and the areas, and the models ... |
| `Script_StartRoomScript` | Starts a room's script: threads 0 and 4 begin at its routines 0 and 4, the sound slots are cleared, the offsets in its head become addresses, and its tables ... |
| `Scr_NopF2` |  |
| `func_0066C950` |  |
| `func_0066CA50` |  |
| `Scr_SelectLightSetF2` |  |
| `Scr_LightOnF2` |  |
| `Scr_LightOffF2` |  |
| `Scr_RestoreItemF2` |  |
| `Scr_TakeItemF2` |  |
| `Scr_ShowItemF2` |  |
| `Script_SetItemGlint` |  |
| `Scr_GiveItemToPlayer` |  |
| `Scr_GiveItemToCharacter` |  |
| `Scr_GiveItemToNpc` |  |
| `Script_SetRoomBit` |  |
| `script_op_restart_type_five_byte_parameter_candidate` |  |
| `f2_func_0066E500` |  |
| `Script_SetPlayerRow` | Room script op 0x68: for each player playing character args[0], sets their entry (row) in the world state's player list, which says where they go next: room ... |
| `Scr_PlaySound` |  |
| `script_op_create_resource_callback_task_6b7000` |  |
| `func_0066FC30` |  |
| `f2_func_00670410` |  |
| `Script_ClearGridFlag40` |  |
| `script_op_condition_consume_session_counter` |  |
| `script_op_condition_alternate_flag_transition_pair` |  |
| `f2_func_00671430` |  |
| `script_op_set_room_timer` |  |
| `Scr_SetDoorStandPoint` |  |
| `Scr_IfTimerRunning` |  |
| `Script_StartRandomContactZone` |  |
| `func_00660F70` |  |
| `Scr_IfPlayerCount` |  |
| `Scr_IfNpcAnswer` |  |
| `Scr_MoveEnemy` |  |
| `Script_SetBit` |  |
| `func_00673B40` |  |
| `func_00673B70` |  |
| `script_op_update_matching_scene_record_transform` |  |
| `f2_func_00673DB0` |  |
| `Script_SetItemNoGlint` |  |
| `func_00674190` |  |
| `func_00674360` |  |
| `func_00674380` |  |
| `func_006CECE0` |  |
| `Thanatos_Hidden` |  |
| `func_006CF640` |  |
| `func_006D2F00` |  |
| `func_006C4410` |  |
| `Enemy_IsRunHere` |  |
| `func_006C4DA0` |  |
| `func_006D6AD0` |  |
| `func_006D6CB0` |  |
| `func_006D6CC0` |  |
| `Enemy60_SetStepTimers` |  |
| `func_006DA2B0` |  |
| `func_006DE5A0` |  |
| `func_006DEF60` |  |
| `Scr_GiveCindyExtraItems` | Script op: gives the character who plays Cindy (character 7) as many of item args[0] (300 to 302) as args[1], up to three in all, if she carries item 0x19D. ... |

Drafts that do not match the game yet: `Script_RemoveNpc`.

### [start_zone_interaction.c](start_zone_interaction.c)

| Function | What it does |
|---|---|
| `Zone_StartInteractionForCharacter` | Starts what a zone of a given kind asks of the character that steps into it: kinds 3 and 4 start a timed job; kinds 2, 13, 14, 26, 27, 31, 33 and 34 aim the ... |

### [thanatos_leap_along_route_port_f2.c](thanatos_leap_along_route_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_ScriptedLeapAlongRoute` | A scripted Thanatos's run of leaps: like Thanatos_ScriptedJumpAtTarget it crouches, leaps up and comes down, but each time it comes down on the next waypoint ... |
| `Thanatos_ScriptedJumpAtTarget` |  |

Made by `tools/signs.py`.
