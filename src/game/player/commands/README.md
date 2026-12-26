# Commands

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **commands**

**This folder:** Starting, refusing and cancelling a character's actions.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_step_starts.c](action_step_starts.c)

| Function | What it does |
|---|---|
| `reset_screen_load_flags_and_reload` | Clears the loaded flags of the screen data (item messages, map, files screen) and one more flag, then loads the files screen's data again |

### [char_step_cdd_edge_action.c](char_step_cdd_edge_action.c)

| Function | What it does |
|---|---|
| `Char_StepCddEdgeAction` | Ticks the 0xCDD struggle counter for motion set 0x304 and routes edge buttons 8 or 4 to action 0x82 or 0x83 |

### [commands.c](commands.c)

| Function | What it does |
|---|---|
| `Command_RouteResult` | Runs an NPC's conversation turn while it lives; when it is dying or dead, notes that (state 3 or 4) and tells the others |
| `poll_actor_command_transition_and_route_primary_state_candidate` | Waits for an NPC's life to settle: alive, it is shown again and goes to state 2 with its way dropped; dead, it goes to state 4 |
| `set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate` | Starts action 1 at step sel, or at 0x71 or 0x72 for pending interaction 0xD or 0xE, and tells the others |
| `set_actor_secondary8c_or8d` | Puts the actor in action 1 with substate 0x8C when it was in one of 0x88 to 0x8B and substate 0x8D otherwise, and saves its start state |
| `initialize_actor_zero_health_flags` | Sets up an actor whose health is gone: clears its flags and counters, puts it in action 1 and starts motion 0x2050 |
| `restore_actor_saved_transform` | Puts the actor back at its saved position and facing, clears its tilt and its motion vector |
| `set_actor_action_one_secondary_0` | Puts the actor in action 1, substate 0, saves its start state and publishes the change |
| `set_actor_action_one_snapshot` | Puts the actor in action 1, substate 0, sets two flags and sends its state to the other players |
| `func_005F5520` | Returns 0 |
| `func_005F5530` | Returns 0 |
| `route_actor_f78_flag_to_d10_mode_and_optional_secondary6e_candidate` | Byte 0xD10 is 5, with a footstep, in a frame where a button is pressed, else 1; button 0x20 starts action 1, step 0x6E. Returns 1 when it did |
| `func_005F55C0` | Returns 0 |
| `func_005F55D0` | Returns 0 |
| `func_005F55E0` | Returns 0 |
| `func_005F55F0` | Returns 0 |
| `func_005F5600` | Returns 0 |
| `preempt_actor_category_zero_control` | Nothing for our player while D_0048BF7E names it |
| `preempt_actor_control_chain` | Obstacles, the action button, zones, walking, pressing left or right; letting go of both starts step 0x74 |
| `preempt_actor_control_chain_or_select_secondary74_when_f80_bit1_clear_candidate` | A player's checks (obstacle, the action button, zones, turning); then, with up let go, a turning step or action 1, step 0x74 |
| `preempt_actor_control_chain_or_select` | Obstacles, the action button, zones; letting go of up starts a turning step or step 0x74; turning; with up held step 0x77 goes on at sub-step 1 |
| `preempt_actor_reduced_control_chain_or_select_secondary74_when_f80_bit2_clear_candidate` | A player's checks (obstacle, zones, turning); then, with down let go, action 1, step 0x74 |
| `preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate` | A player's checks (obstacle, zones); then, with down let go, action 1, step 0x74; after the check for turning, with down held, step 0x7A at sub-step 1 |
| `func_005F5CF0` | Returns 0 |
| `func_005F5D00` | Returns 0 |
| `func_005F5D10` | Returns 0 |
| `seed_actor_cdd_and_edge_timer` | On the first step sets the actor's metric to 10 and its timer to 30 frames (15 while gOptionsHalfRate is set); 0 |
| `func_005F5D60` | Returns 0 |
| `func_005F5FE0` | Returns 0 |
| `func_005F6040` | Returns 0 |
| `func_005F60A0` | Returns 0 |
| `func_005F60B0` | Returns 0 |
| `func_005F60C0` | Returns 0 |
| `func_005F61B0` | Returns 0 |

### [commands_f1.c](commands_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_actor_route_endpoint_and_room_transfer_sequence_candidate` | Walks an NPC to the endpoint of its route and on through the room transfer |

### [commands_f2.c](commands_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `classify_actor_command_target_active_and_saved_link_policy_candidate` | Whether player p can be what the NPC looks for: answers 2 for "no" (not there, not shown, or hurt, dying or dead: any of status bits 0x20 to 0x100), 1 for "not ... |
| `Npc_FindWantedTarget` | Finds whom the NPC looks for, by its findKind, and keeps it in `found`: the player, character, NPC model or enemy with the number findWho (0 to 3), the nearest ... |
| `Npc_GetLifeState` | Says whether an NPC lives: 2 dead (status bit 0x40, File 2's dead mark), 1 hurt (status bit 0x400, File 2's "being hurt" mark, while in the hurt action, action ... |
| `tick_actor_saved_transform_restore_sequence_candidate` | State 5 of an NPC (put back at its saved place; the NPC's states: 2 alive, 3 hurt, 4 dead, 5 this): it is set at its saved place and walked onto the floor there |
| `clear_actor_transient_command_and_restore_saved_word_candidate` | Drops what a character was doing so a reaction can start: no command is pending, the "script's command" status mark (File 2's bit 0x1000) comes off, and when a ... |

### [commands_2.c](commands_2.c)

| Function | What it does |
|---|---|
| `set_actor_action_one_secondary_6c_and_tail_snapshot` | Starts action 1, step 0x6C |
| `set_actor_action_one_secondary_70_and_tail_snapshot` | Starts action 1, step 0x70 |
| `set_actor_action_one_secondary_80_and_tail_snapshot` | Starts action 1, step 0x80 |
| `queue_actor_command_secondary_selector_byte_candidate` | Gives an NPC the command sel (0x114C, 0x114D) |
| `set_actor_command_pending_flag_and_global_notification_byte` | Marks the character (0xBD0) and sets D_0048AEA8 |
| `set_actor_ba0_transient_command_bit200000` | Sets status 0x200000 |
| `set_actor_ba0_command_bit200000_and_pending_byte` | Sets status 0x200000 and marks the character (0xBD0) |
| `set_actor_action_one_secondary_1d_snapshot_and_publish_selector_3` | Starts action 1, step 0x1D and tells the others (message 3) |
| `set_actor_action_one_secondary_1a_snapshot_and_publish_selector_3` | Starts action 1, step 0x1A and tells the others (message 3) |
| `set_actor_action_one_secondary_6b_snapshot_and_publish_selector_3` | Starts action 1, step 0x6B and tells the others (message 3) |
| `set_actor_action_one_secondary_61_snapshot_and_publish_selector_3` | Starts action 1, step 0x61 and tells the others (message 3) |
| `set_actor_action_one_secondary_0_snapshot_and_publish_selector_1_005F4C70` | Starts action 1, step 0, marks the character (0xBD0) and tells the others (message 1) |
| `set_actor_action_one_secondary_2e_variant_0_and_snapshot` | Starts action 1, step 0x2E, sub-step 0, and marks the character (0xBD0) |
| `set_actor_action_one_secondary_2e_variant_1_and_snapshot` | Starts action 1, step 0x2E, sub-step 1, and marks the character (0xBD0) |
| `set_actor_action_one_secondary_2e_variant_2_and_snapshot` | Starts action 1, step 0x2E, sub-step 2, and marks the character (0xBD0) |
| `set_actor_action_one_secondary_2e_variant_3_and_snapshot` | Starts action 1, step 0x2E, sub-step 3, and marks the character (0xBD0) |
| `set_actor_action_one_secondary_2e_variant_4_and_snapshot` | Starts action 1, step 0x2E, sub-step 4, and marks the character (0xBD0) |
| `clear_actor_transient_command_then_set_secondary6f_and_snapshot_candidate` | Cancels what the character was doing and starts action 1, step 0x6F |
| `conditionally_set_actor_secondary_e0_from_type2b_and_state6d_candidate` | From step 0x6D with byte 0x54F at 0x2B, starts action 1, step 0xE0 |
| `set_actor_action_one_secondary_39_snapshot_and_publish_selector_3` | Starts action 1, step 0x39 and tells the others (message 3) |
| `set_actor_action_one_secondary_7f_snapshot_and_publish_selector_3` | Starts action 1, step 0x7F and tells the others (message 3) |
| `set_actor_action_one_secondary_b6_snapshot_and_publish_selector_1` | Starts action 1, step 0xB6 and tells the others (message 1) |
| `set_actor_action_one_secondary_b8_snapshot_and_publish_selector_1` | Starts action 1, step 0xB8 and tells the others (message 1) |
| `select_actor_secondary81_from_f7c_bit8_candidate` | Letting go of left starts action 1, step 0x81; returns 1 when it did |
| `select_actor_secondary81_from_f7c_bit4_candidate` | Letting go of right starts action 1, step 0x81; returns 1 when it did |
| `select_actor_secondary8a_when_f80_bit1_clear_candidate` | Without up held, starts action 1, step 0x8A; returns 1 when it did |
| `select_actor_secondary8a_from_second_f80_bit1_clear_adapter_candidate` | Without up held, starts action 1, step 0x8A; returns 1 when it did |

### [commands_3.c](commands_3.c)

| Function | What it does |
|---|---|
| `publish_zero_actor_transition_payload_candidate` |  |
| `tick_actor_related_record_retry_sequence_candidate` | Steps NPC n's conversation turn b: waits for a speaker as its model (Talk_FindTalker) and the length of its line (0xDBC), asks to talk (0xDA8), holds while ... |
| `Npc_GetLifeState` | An NPC's life: 2 dead (0xBA0 & 0x20), 1 dying once its action is 3 or later, else 0 |
| `Npc_SetState` | The NPC's state becomes s (0xFCF), its steps from the start |
| `classify_actor_command_target_active_and_saved_link_policy_candidate` | NOT USED BY FILE 2: its own is in game/player/commands/commands_f2.c |
| `Npc_FindWantedTarget` | Finds what the NPC looks for (0xFCD's way, 0xFF6) into 0x1024: 0 the player numbered, 1 the character, 2 the NPC of that model, 3 the thing of that kind, 4/5 ... |
| `queue_actor_control_publication_mode_candidate` | Queues a pack_actor_transition_selector_message_and_update_local_record_mirror_candidate request (0x1138, 0x1139) |
| `actor_command_post_update_original_noop` | Empty (a debug hook) |
| `flush_queued_actor_control_publication_candidate` | Plays the NPC's queued pack_actor_transition_selector_message_and_update_local_record_mirror_candidate request (0x1139), once |
| `publish_actor_transition_pair_payload_candidate` | Queues message 1 for id with the bytes 1, 1, b, c for our player |

### [commands_4.c](commands_4.c)

| Function | What it does |
|---|---|
| `clear_actor_transient_command_and_restore_saved_word_candidate` | likely: Player_CancelForReaction (medium; clears 0x200000 and lets the buttons go before a reaction) |

### [commands_5_f1.c](commands_5_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `route_control_request` | Runs a zone action and tells the other players, starts standing on control bit 0x10, or on bit 0x20 takes the remembered item and sets off the zones at the ... |

### [commands_6_f1.c](commands_6_f1.c)

**File 1 only.**

### [pair_steering.c](pair_steering.c)

### [tick_actor_saved_transform_restore_sequence_f1.c](tick_actor_saved_transform_restore_sequence_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_actor_saved_transform_restore_sequence_candidate` | Restores an NPC to its saved stand position and heading, waits five frames, and walks it back onto the floor |

Made by `tools/signs.py`.
