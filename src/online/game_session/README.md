# Game session

**You are in:** [start](../../README.md) > [src](../..) > [online](..) > **game session**

**This folder:** An online game while it runs: joining it, passing messages, who owns which item.

Built into GAME.BIN, NETAQ.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [keeping_players_in_step/](keeping_players_in_step) | Telling the other players of an online game what happens here, and acting on what they tell | 55 |

## Files here

### [aq02.c](aq02.c)

| Function | What it does |
|---|---|
| `init_AQWork` | Empties the two command lists of sender n (1 and up) and gives them their nodes |

### [aq09.c](aq09.c)

| Function | What it does |
|---|---|
| `dispatch_received_gameplay_message` | Acts on a gameplay message that arrived on channel n (1 to 9) from player m[2]: bundles (1 to 4), flags (5), game setup while the game starts (6, state 7) and ... |
| `set_other_data` | Copies another player's data out of message d (at most 0x20 bytes) and, unless flag is set, passes it to the host sync for that player |
| `dispatch_received_control_channel` | Handles a control message by its channel: channels 1 to 4 and 7 set another player's data; the rest need nothing |

### [aq_items_f2.c](aq_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_007D3170` | Moves player a into room `row` (File 1's copy in aq_msg.c does the same) |
| `get_room_first_player` | The first player listed for the current room (gOptionsRoom) in the room table D_00825810 |
| `repeat_room_announcement` | While gGame is 2, gGame+0x28 is clear and the current room has no player listed, announces this console's room (the call to func_007D3170 with `on` clear) once ... |
| `MatchPlayer_HasCode` | 1 when the code's low 12 bits are not zero and a used coded shop slot holds the code's low byte; the result text then reads the slot's values |
| `MatchPlayer_GetNamesByCode` | Copies the name and the 0x10 bytes after it from the used shop slot found by code (by player id when code is 0); 1 when found |
| `MatchPlayer_SetStateByCode` | Writes the state of every used shop slot found by code (by player id when code is 0) |
| `MatchPlayer_GetStateByCode` | The state of the used shop slot found by code (by player id when code is 0), or 0 |

### [aq_labels.c](aq_labels.c)

### [aq_leaf.c](aq_leaf.c)

| Function | What it does |
|---|---|
| `send_peer_action_result_message` | Sends message 0 (7 bytes) from this console's player: three values |
| `unpack_bundled_messages` | Hands each gameplay update bundled in msg (after its 4-byte header, each padded to a whole word) to func_0064D140 |
| `func_00820F20` | 1 when this console is the session's host: receive_session_packets sets D_00825CF5 when the library says so |
| `func_00820F30` | Empty |
| `apply_room_table_update` | Applies the room table update a message carries: each 5-byte entry names a room and gives its four players |
| `func_008214A0` | Whether player i (0 to 3) is the first player listed for the current room (gOptionsRoom) |
| `func_008214F0` | Whether player i (0 to 3) is one of the four players listed for the current room |
| `func_00821570` | Byte i of D_00825D28 |
| `func_00821590` | The first player listed for room i, or -1 (none, or i out of range) |
| `count_nonempty_peer_roster_slots` | Counts the entries of D_00825400 (of 4) that are in use (not 0xFF) |
| `save_players_to_boot_info` | Copies the first n of the three-byte entries D_00825400 into the AQ slots gBootInfo, clears the other slots |
| `reset_aq_session_state` | Clears the AQ session's state, the room player tables (0xFF for no player) and the pending message lists |
| `start_online_session` | Joins the online session and counts the attempt |
| `poll_session_up` | Once the session is up, takes its connection id and whether this console hosts it; 1 when up |
| `copy_room_table_to_snapshots` | Copies the room player table D_00825810 (128 rooms of four players) into its two copies: D_00825410, which joins and leaves change, and D_00825610, which holds ... |
| `get_next_received_command` | Fetches the next received command due by now from a sender's lists (the second list when bit 7 of mode is set); 0 when none is due |
| `func_00822760` | When the session runs and this frame queued anything: sends the peers' buffers and then the frame's packet |
| `refresh_joined_player_flags` | Marks the joined players (the AQ state's bytes 0x38 + i), clears the rest of the four; returns the number joined |
| `func_008229C0` | Leaves the offline session and clears the session flags |
| `leave_online_session` | Leaves the online session and clears the session flags |
| `configure_network_backend` | Sets the network device module up |
| `set_session_time_clamped` | Sets the time D_0023C288, clamped to 0 .. 0x405F76F8 (which time it is has not been proven) |
| `func_00822DC0` | Copies the 0x800 bytes at D_008B4C40 to dst |
| `clamp_time_value` | Stores t in D_0023C284, at most 999,999,999 (it returns nothing; which value it is has not been proven) |
| `get_stored_times` | Returns the two stored times (D_0023C288, then D_0023C284) |
| `count_result_record_lines` | Counts over up to 0x80 entries of 16 bytes: 1 for each of kind 1 and the table D_00824640's value for each of kind 2; any other kind ends the list |
| `format_aq_record_text` | Writes a record as text: hours (at most 99), minutes of the rest, and the name decode_event_list_text gives |
| `copy_record_label_one_line` | Copies the record label of id into dst with its line breaks turned into spaces; empty when there is none |
| `Result_FormatRecordLines` | Writes the three lines of text of result record r: the time (hours, at most 99, and minutes) and what happened, by its id, with the names and map label it ... |
| `MatchPlayer_IsCoded` | 1 if the shop slot (of 4) whose id byte is id is in use and coded |
| `MatchPlayer_Set` | Fills shop slot id (0 to 3): marks it used, with state 1, its code, the name and the 0x14 bytes after it |
| `MatchPlayer_Get` | Copies shop slot id's code and coded bytes, its name and the 0x10 bytes after it out; returns its flag |
| `MatchPlayer_GetNames` | Finds the shop slot (of 4) in use by id and copies its name and 0x10 bytes out; 0 when there is none |
| `MatchPlayer_SetState` | Writes the state of the in-use shop slot (of 4) whose id byte is id |
| `MatchPlayer_GetState` | The state of the in-use shop slot whose id byte is id, or 0 when there is none |
| `set_network_auxiliary_flag_byte` | Stores v in D_0023C280 (only get_network_auxiliary_flag_byte reads it; what it is for is not proven) |
| `get_network_auxiliary_flag_byte` | The byte set_network_auxiliary_flag_byte stored in D_0023C280 |
| `clear_saved_session_record` | Clears entry i of the 12-byte records at 0x4154 in gSystemSave |
| `count_free_name_rows` | Counts the free rows of the table of 50 names |
| `lookup_session_name` | Looks a name up in the table of 50: 1 if its entry's second string matches too, 2 if not, 0 if the name is absent |
| `MatchPlayer_SetFlag` | Sets the flag of the shop slot (of 4) whose id byte is id |
| `func_008244F0` | Stores v in D_008B910C (game_start.c sets it to 1 and the results code to 3; what it means is not proven) |

### [aq_msg.c](aq_msg.c)

| Function | What it does |
|---|---|
| `sync_host_sub` | Handles one received message: its byte 0xB says what it carries (0 a request about a shared room object, 1 asks for an answer, 2 a position request, 3 a flag ... |
| `route_outgoing_gameplay_message` | Sends this console's message on channel chan (1-9, 0xA sent as 8): channels 1-4 go to coalesce_outgoing_peer_message unless mode is set; else it is queued with ... |
| `coalesce_outgoing_peer_message` | Adds a message for channel chan (1-9) to that player's pending data (0xAC bytes, sent together by flush_peer_message_accumulators); while the data waits for ... |
| `flush_peer_message_accumulators` | Sends each player's pending data (only this console's own while get_session_mode_byte gives 1) as message 0 on its channel, then empties all four |
| `send_room_table_changes` | The host's room table update: message 4, with an entry (room and four players) for each of the 0x80 rooms of D_00825410 that differs from D_00825610 (then ... |
| `func_00821130` | Moves player `player` (0-3) into room `row` (File 2 has its own copy of this in aq_items_f2.c) |
| `func_008212F0` | Player `player` (0-3) leaving room a1: with a2 zero, this console's player tells the others (message 4 with its room value); otherwise the host takes the ... |
| `func_00821400` | Tells the other consoles that player `player` (0-3) leaves its room, when a2 is zero: sends message 4 with sub-type 1 (8 bytes: byte 0 type, 1 size, 2 sender, ... |
| `remove_player_from_room` | Takes the player (0-3) out of the room table D_00825810's list for the player's room value unk_0x1E2: later entries move up and the last becomes 0xFF |
| `handle_shared_object_request` | A received item or event record for player idx: byte 8 says which kind, bytes 0xC and 0xE what; with x nonzero only the player in this console's room (byte 0xD ... |
| `apply_addressed_peer_actor_transform` | Message 2 for this console: places the player it names |
| `func_00821B50` | @bug: with host 0 the address string is passed without having been written |
| `func_00821D60` | The session's step with its debug display: while the debug switch of disabled_feature_query_zero (always off) is on, shows the traffic counters, the current ... |
| `func_00822180` | The session's step, once per new value of read_vblank_counter: polls while joining; once running, adds up the traffic counters (per 0xE10 of that value), takes ... |
| `receive_session_packets` | Receives once: marks the host's table once, then handles what the library reports: 1 packets (each handed to its sender's work, stopping if one cannot be), 4 a ... |
| `process_received_messages` | Takes one queued block for each of the nine senders (aqwork[0..8]) and hands it on: with mode 1 whole, to dispatch_received_control_channel, else its data (8 ... |
| `enqueue_outgoing_net_message` | Queues a message on a channel (1-9): a 0x10-byte head and the message |
| `func_007D4B30` | File 2's version of build_play_statistics (func_007D4B30): fills the summary sent for the tally at gSystemSave |
| `build_play_statistics` | Fills the summary sent for the tally at gSystemSave: totals, percentages and the best (lowest nonzero) time of each of the first 16 records |
| `get_result_text_line` | Writes line `n` of the text of the results at r: walks the records, counting each one's lines, until the line is reached; an unknown record kind gives an empty ... |

### [lb_by89_f1.c](lb_by89_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Lb_shop_init` |  |

### [netaq_ptr_tables_f1.c](netaq_ptr_tables_f1.c)

**File 1 only.**

### [netaq_ptr_tables_f2.c](netaq_ptr_tables_f2.c)

**File 2 only.**

### [netaq_table_data_f1.c](netaq_table_data_f1.c)

**File 1 only.**

### [netaq_table_data_f2.c](netaq_table_data_f2.c)

**File 2 only.**

### [own1_f2.c](own1_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_007D4EC0` | Stores two values |
| `func_007D4ED0` | Returns the two values func_007D4EC0 stored, each less one |
| `func_007D66D0` | Passes bits 12 to 15 of flags to func_1C17D0 (0 when they are 8 or more) |
| `MatchPlayer_ClearAll` | Clears the lobby shop slots and the buffers beside them |

### [stubs_f2.c](stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Result_FormatRecordLines` | Passes its four arguments on to Result_FormatRecordLinesFromTexts |
| `Result_FormatRecordLinesFromTexts` | Writes the three lines of text of result record r, as File 1's Result_FormatRecordLines does, but File 2 takes the words from the current language's text table ... |
| `NetAuxFlag_GetF2` | File 2's get_network_auxiliary_flag_byte: always 0 (File 1's returns the byte its setter stored) |

Made by `tools/signs.py`.
