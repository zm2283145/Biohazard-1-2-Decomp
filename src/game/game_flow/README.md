# Game flow

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **game flow**

**This folder:** Starting a game, changing rooms, event flags, record points, the results.

Built into GAME.BIN, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [flags_and_messages/](flags_and_messages) | Event flags, and asking for a line of text | 36 |
| [game_setup/](game_setup) | Starting a game, loading and releasing models, messages | 87 |
| [room_change/](room_change) | Changing rooms, and the results screen | 61 |

## Files here

### [game_flow.c](game_flow.c)

| Function | What it does |
|---|---|
| `random_content_value_by_difficulty` | A random number from 0 to the limit the table holds for the difficulty, the row `base` and a room item of id 0x19E to 0x1A1; 0 for any other item |
| `prepare_short_saved_transform_reentry_delta_candidate` | Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (0 to 7), less than 500 away |
| `enter_actor_family_saved_transform_interpolation_state` | Starts action 1, step 8 without saving where it starts |
| `prepare_variant_e_delta` | The same for a variant E actor with a saved target of kind 8, 9, 12 or 13; it does not note whether the place is more than 200 units away |
| `enter_variant_e_saved_state_interpolation_without_initializer_candidate` | Starts action 1, step 0xD without saving where it starts |
| `prepare_variant_f_saved_transform_interpolation_if_near_candidate` | Whether an enemy can glide to the pose another player sent: it has one in action 1 with an allowed step (variant F: 0 to 8), less than 500 away |
| `enter_variant_f_saved_transform_interpolation_without_initializer_candidate` | Starts action 1, step 9 without saving where it starts |
| `initialize_actor_6d6de0_command_fields` | Flags the NPC's record, clears its script bytes, puts it in action 0 and, unless its status says otherwise, shows it |
| `initialize_actor_6ed9c0_record_flags` | Flags the NPC's record, clears its script bytes and puts it in action 0 |

### [game_flow_f1.c](game_flow_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `enter_primary_one_secondary12_save` | Puts the actor in action 1, substate 0x12, saves its start state and publishes the change |
| `enter_primary_three_secondary13_save` | Puts the actor in action 3, substate 0x13, saves its start state and publishes the change |
| `func_0068F680` | Returns 0 |
| `start_actor_6d6de0_related_record_retry` | Sets the NPC's command state to 2, shows it and runs its related record retry sequence |
| `actor_6d6de0_saved_transform_restore` | Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments |
| `actor_6d6de0_route_transfer_adapter` | Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments |
| `actor_6d6de0_command_transition_poll` | Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments |
| `actor_6d6de0_related_record_retry` | Runs the NPC's related record retry sequence |
| `actor_6d6de0_primary_four_original_noop` | (empty) |
| `dispatch_actor_6d6de0_scenario16` | Runs the scenario 0x16 sequence step selected by the actor's phase (0x1150); other scenarios just restart the held state |
| `dispatch_actor_6ed9c0_numeric_command_then_shared_updates_candidate` | Runs the handler for the NPC's current command state, then its common updates |
| `enter_actor_6ed9c0_command_two` | Sets the NPC's command state to 2, shows it and runs its related record retry sequence |
| `actor_6ed9c0_restore_saved_transform` | Calls tick_actor_saved_transform_restore_sequence_candidate with its arguments |
| `actor_6ed9c0_route_endpoint_transition` | Calls tick_actor_route_endpoint_and_room_transfer_sequence_candidate with its arguments |
| `actor_6ed9c0_primary_transition_adapter` | Calls poll_actor_command_transition_and_route_primary_state_candidate with its arguments |
| `actor_6ed9c0_transition_work10a4_adapter` | Runs the NPC's related record retry sequence |
| `actor_6ed9c0_command_four_noop` | (empty) |
| `tick_actor_6ed9c0_auxiliary_sequence` | Runs the auxiliary sequence of the actor, only in scenario 0x1C |
| `tick_actor_scenario_1c_repeated_numeric` | Keeps an NPC at request 0x64D (way 8), asking again each time it ends, and moves to the next phase once global flag 0x80 is set |

### [game_flow_f2.c](game_flow_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00558140` | Puts the actor in action 1, step 0xCE, saves its start position and sends its state to the other players |
| `func_0055B810` | Puts the actor in action 1, step 0xC2, saves its start position and sends its state to the other players |
| `func_0055B860` | Puts the actor in action 1, step 0xC3, saves its start position and sends its state to the other players |
| `func_00583A20` | When the actor's saved action is 1 and its step one of the first seven, works out the way and the turn back to the saved position and which of two ranges it is ... |
| `func_0058DCB0` | When the actor's saved action is 1 and its step one of the first seven, works out the way and the turn back to the saved position and which of two ranges it is ... |
| `func_005DA9C0` | When the actor's saved action is 1 and its step one of those listed, works out the way and the turn back to the saved position; returns 1 when it is between 10 ... |
| `func_005DFC50` | When the actor's saved action is 1 and its step one of the first eight, works out the way and the turn back to the saved position and which of two ranges it is ... |
| `func_005E4A60` | When the actor's saved action is 1 and its step one of the first eight, works out the way and the turn back to the saved position and which of two ranges it is ... |
| `func_00601460` | Puts the actor in action 1, step 0x1D, saves its start position and sends its state to the other players |
| `func_006014B0` | Puts the actor in action 1, step 0x1A, saves its start position and sends its state to the other players |
| `func_00601730` | Puts the actor in action 1, step 0x6B, saves its start position and sends its state to the other players |
| `func_00601860` | Puts the actor in action 1, step 0x61, saves its start position and sends its state to the other players |
| `func_00601940` | Puts the actor in action 1, step 0x39, saves its start position and sends its state to the other players |
| `func_00601990` | Puts the actor in action 1, step 0x7F, saves its start position and sends its state to the other players |
| `func_00601C10` | Puts the actor in action 1, step 0x41, saves its start position and sends its state to the other players |
| `func_00601CC0` | Puts the actor in action 1, step 0xB6, saves its start position and sends its state to the other players |
| `func_006B4540` | Shows the actor, sets its state to 2 and steps its retry sequence |
| `func_006B4560` | State 5 of an NPC: steps its return to the saved place |
| `func_006B4570` | State 6 of an NPC: steps its walk to the end of its route and into the next room |
| `func_006B4580` | State 3 of an NPC (dying): looks for a change of its command |
| `func_006B4590` | Steps the actor's retry sequence |
| `func_006B45A0` | Empty function |
| `func_006CA670` | Shows the actor, sets its state to 2 and steps its retry sequence |
| `func_006CA690` | State 5 of an NPC: steps its return to the saved place |
| `func_006CA6A0` | State 6 of an NPC: steps its walk to the end of its route and into the next room |
| `func_006CA6B0` | State 3 of an NPC (dying): looks for a change of its command |
| `func_006CA6C0` | Steps the actor's retry sequence |
| `func_006CA6D0` | Empty function |

### [game_flow_2.c](game_flow_2.c)

| Function | What it does |
|---|---|
| `advance_actor_6d6de0_scenario_sequence_clear_substates` | The same as advance_room_route_script_phase_and_clear_local_subphase_state_candidate |

### [game_flow_3.c](game_flow_3.c)

### [game_flow_4.c](game_flow_4.c)

| Function | What it does |
|---|---|
| `save_actor_6d6de0_transform_and_sequence` | Saves the NPC's position, heading, room and the word at 0x1150 in its record |

### [game_flow_5_f1.c](game_flow_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `update_actor_6d6de0_primary_command_dispatch_candidate` | Runs the actor's command step selected by byte 0xFCF (0 to 7), then the resource and pose helpers, the queued control publication and the transition message ... |
| `tick_actor_6d6de0_normal` | Runs the NPC's scenario sequence while it lives; when it is hurt or dead, sets its state, zeroes its health and sends the change |
| `tick_actor_6d6de0_scenario16_wait_for_flag_candidate` | Phase 0 clears the actor's held action bytes (when held) and makes it visible, then both phases wait for bit 25 of D_0048AD9C and advance the scenario sequence |
| `tick_actor_6ed9c0_scenario_work` | Runs the NPC's auxiliary sequence while it lives; when it is hurt or dead, sets its state, zeroes its health and sends the change |

### [game_flow_5_f2.c](game_flow_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00601780` | Puts the actor in action 1, substate 0x6C and saves its start state |
| `func_006017F0` | Puts the actor in action 1, substate 0x70 and saves its start state |
| `func_006019E0` | Puts the actor in action 1, substate 0x80 and saves its start state |
| `func_006B45B0` | State 2 of an NPC: runs its commands and its retry sequence while it lives; dying, it goes to state 3, dead, to state 4 with no health |
| `tick_actor_6d6de0_scenario16_wait_for_flag_candidate` | Step 0 puts the actor into state 0, then both steps wait for event flag 0x79 and go on with the sequence |
| `func_006CA6E0` | State 2 of an NPC: runs its commands and its retry sequence while it lives; dying, it goes to state 3, dead, to state 4 with no health |

### [game_flow_6_f1.c](game_flow_6_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `tick_actor_6d6de0_approach_fixed_scenario_position_candidate`.

### [game_flow_7_f2.c](game_flow_7_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A3EF0` | Puts the actor in action 1, step 0x12, saves its start position and sends its state to the other players |
| `func_006A3F40` | Puts the actor in action 3, step 0x13, saves its start position and sends its state to the other players |
| `func_006B43B0` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `dispatch_actor_6d6de0_scenario16` | Runs room variant 0x16's sequence step, chosen by the count at 0x1168; elsewhere the actor just enters state 0 |
| `func_006CA520` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `func_006CA760` | Runs func_006CA7A0 on the enemy in scene 0x1A only |

### [game_flow_8_f2.c](game_flow_8_f2.c)

**File 2 only.**

Drafts that do not match the game yet: `set_resting_mode`, `tick_actor_6d6de0_approach_fixed_scenario_position_candidate`.

### [record_log.c](record_log.c)

| Function | What it does |
|---|---|
| `clear_record_log` | Empties the record log: clears every node and puts all of them back on the free list |
| `func_0034B100` |  |

### [records.c](records.c)

| Function | What it does |
|---|---|
| `TestBit` | The same test as BIT through a word pointer: the event conditions use one form for the items' flags and the other for the scene flags |
| `test_event_condition` |  |
| `alloc_record_node` | Takes a free node, clears it and adds it to the end of the log; NULL when none is free |
| `drop_old_records` |  |
| `log_record_event` |  |
| `func_0034B7D0` | Logs event id now with two values, unless the log already dropped its level |
| `award_room_event` | Marks event e done and adds its points to the score |
| `func_0034B260` | Once a frame: the room's events whose conditions hold now |
| `func_0034B330` | The room's second event table, when something calls for op: its events with condition 1 on op |
| `release_record_node` | Takes n out of the log's list and back among the free nodes; 0 when all of them are free already |

Made by `tools/signs.py`.
