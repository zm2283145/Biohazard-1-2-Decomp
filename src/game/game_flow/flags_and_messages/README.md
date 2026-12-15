# Flags and messages

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **flags and messages**

**This folder:** Event flags, and asking for a line of text.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [flags_and_messages.c](flags_and_messages.c)

| Function | What it does |
|---|---|
| `request_mode2_spk_text` | request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup for a with c, d, mode 2 |
| `request_mode0_spk_text_with_explicit_lifetime_priority_one` | request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup for a with d and mode 1 |
| `request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay` | request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup for a with d and e |
| `select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate` | Only passes on to admit_actor_scene_slot_and_choose_interaction_matrix_program_candidate |
| `create_actor_bound_callback_task` | For a player (type 0): a job (tick_actor_variant_yaw_curve_matrix_task_with_owner_and_binding_cleanup_candidate) holding room model `model` with b |
| `EvFlag_Set` | Sets event flag n |
| `EvFlag_Clear` | Clears event flag n |
| `EvFlag_PutAsOurs` | likely: EvFlag_PutAsOurs (high; sets or clears an event flag and sends it to the others as our player; not applied: another overlay has its own function at ... |
| `EvFlag_PutAsScene` | likely: EvFlag_PutAsScene (high; sets or clears an event flag and sends it to the others as the scene; not applied: another overlay has its own function at ... |
| `PlayerFlag_Set` | likely: PlayerFlag_Set (high; sets bit n of a player flag block D_0048AC10; not applied: another overlay has its own function at this address) |
| `PlayerFlag_Clear` | Clears a player's flag (online; offline the one set) |
| `PlayerFlag_Put` | Sets (on) or clears a player's flag |
| `FlagWord_Clear` | Clears bit of flag word (row, col) |
| `FlagWord_Set` | Sets bit of flag word (row, col) |
| `set_room_flag_channel_two` | Sets or clears a bit of row's word 2 and tells the others |
| `FlagWord_SetTold` | Sets bit of flag word (row, col) and tells the others |
| `FlagWord_ClearTold` | Clears bit of flag word (row, col) and tells the others |
| `test_byte_bank_flag_unbounded` | Whether flag n of D_0048AE10 is set |
| `set_bounded_byte_bank_flag` | Sets flag n of D_0048AE10 (0 to 0x7F) |
| `Map_IsLevelShown` | Whether the map shows level n |
| `func_00540750` | For character o leaving zone unkAD0: when it is our player, clear_room_flag_slot_three_and_notify with the room and the zone, and again with the zone record's ... |
| `Map_ShowLevel` | Shows map level n (0 to 15) |

### [flags_and_messages_f1.c](flags_and_messages_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `decrement_room_object_counter_with_flag_gates_and_reload_scene_program_on_expiry` | Counts down one of a room's counters by `amount` frames (slots 0 to 15 are the ones that end an event): at zero it restarts the counter, reloads the scene ... |

### [flags_and_messages_f2.c](flags_and_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005438E0` | Ends the actor's interaction |

### [flags_and_messages_2.c](flags_and_messages_2.c)

| Function | What it does |
|---|---|
| `request_mode2_spk_text_with_sixty_lifetime_and_priority_one` | Shows message text `text` (mode 2) for 60 frames, priority 1 |
| `request_mode2_spk_text_with_explicit_lifetime_priority_and_zero_delay` | Shows message text `text` (mode 2) for life frames |
| `request_mode0_spk_text_with_explicit_delay_lifetime_and_priority` | Shows message text `text` (mode 0) after delay frames, for life frames |
| `create_class_zero_actor_bound_model_slot` | For a class 0 actor, creates a task that binds a model slot to the actor's pose |
| `clear_room_flag_slot_three_and_notify` | Clears a bit of flag word 3 of a row and tells the others |
| `finish_actor_interaction_adapter_candidate` | Ends the character's interaction at a door |
| `refresh_current_room_object_scene_program_from_flag_channel_four` | Shows switch chan of our room as its flag says: animation 0x1D when it is on, 0xC when it is off |
| `publish_actor_pending_interaction_code_candidate` | Asks the character for interaction `code` (0xAD4, 0xAD5) |
| `select_object_scene_program_code` | Returns the scene program code for the object slot (0xB or 0xD), plus 8 for the second kind |

### [flags_and_messages_3.c](flags_and_messages_3.c)

| Function | What it does |
|---|---|
| `request_priority_spk_text_task_with_delay_lifetime_and_previous_text_cleanup` | Starts the task that shows spoken line a for c frames after a delay of d; a line already up is taken down, unless its priority number is lower (it then stays) |

### [flags_and_messages_4.c](flags_and_messages_4.c)

| Function | What it does |
|---|---|
| `finish_actor_interaction_and_clear_room_flags_candidate` | Ends an interaction at a door: clears the room flag slots, and publishes interaction code 0x12 |
| `actor_interaction_completion_dispatch` | Publishes interaction code 0x12 or 0x27 for the actor, depending on its door's state, unless the actor is in one of three special states |

Made by `tools/signs.py`.
