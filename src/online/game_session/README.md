# Game session

**You are in:** [start](../../README.md) > [src](../..) > [online](..) > **game session**

**This folder:** An online game while it runs: joining it, passing messages, who owns which item.

Built into GAME.BIN, NETAQ.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [keeping_players_in_step/](keeping_players_in_step) | Telling the other players of an online game what happens here, and acting on what they tell | 56 |

## Files here

### [aq02.c](aq02.c)

| Function | What it does |
|---|---|
| `init_AQWork` | Empties the two command lists of sender n (1 and up) and gives them their nodes |

### [aq09.c](aq09.c)

| Function | What it does |
|---|---|
| `set_other_data` | Copies another player's data out of message d (at most 0x20 bytes) and, unless flag is set, passes it to the host sync for that player |
| `dispatch_received_control_channel` | Handles a control message by its channel: channels 1 to 4 and 7 set another player's data; the rest need nothing |

### [aq_items_f2.c](aq_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_007D3170` | With on clear, sends message 4 (8 bytes) with player a's value D_00476FB2 when it is under 0x80 and a is this console |
| `get_current_item_entry_byte` | The first byte of the current id's (D_003065AC) entry in D_00825810, or 0 when there is none |
| `send_console_value_tick` | While D_0048BF60 is 2, D_0048BF60+0x28 is clear and the current id has no entry, sends this console's value once every 0x3C calls |
| `can_take_item_code` | Whether the item code can be taken: an uncoded one unless a used slot holds it for the player in the top 4 bits, a coded one only when a used slot holds it |
| `copy_item_slot_name` | Copies the name and the 0x10 bytes after it from the used slot for code (by player id when code is 0); 1 when found |
| `set_item_slot_kind` | Writes kind into byte 2 of every used slot for code (by player id when code is 0) |
| `get_item_slot_kind` | Byte 2 of the used slot for code (by player id when code is 0), or 0 |

### [aq_leaf.c](aq_leaf.c)

| Function | What it does |
|---|---|
| `send_peer_action_result_message` | Sends message 0 (7 bytes) from this console's player: three values |
| `apply_aligned_bundled_gameplay_updates` | Hands each gameplay update bundled in msg (after its 4-byte header, each padded to a whole word) to func_0064D140 |
| `func_00820F20` | The byte D_00825CF5 |
| `func_00820F30` | Empty |
| `apply_received_room_owner_row_deltas` | Applies the room owner rows a message carries: each 5-byte entry names a room and gives its four owners |
| `func_008214A0` | Whether player i (0 to 3) is the first owner listed for the current room (D_003065AC) |
| `func_008214F0` | Whether player i (0 to 3) is one of the four owners listed for the current room |
| `func_00821570` | Byte i of D_00825D28 |
| `func_00821590` | The first owner listed for room i, or -1 (none, or i out of range) |
| `count_nonempty_peer_roster_slots` | Counts the entries of D_00825400 (of 4) that are in use (not 0xFF) |
| `publish_peer_roster_prefix_and_count` | Copies the first n of the three-byte entries D_00825400 into the AQ slots D_002F88B0, clears the other slots |
| `reset_network_overlay_state` | Clears the AQ session's state, player tables and message lists |
| `start_online_session` | Joins the online session and counts the attempt |
| `poll_session_up` | Once the session is up, takes its connection id and whether this console hosts it; 1 when up |
| `copy_item_table` | Copies the 0x200-byte table D_00825810 into D_00825610 and D_00825410 |
| `run_net_command` | Takes the next command due by now from a sender's lists (the second when bit 7 of mode is set); 0 when none is |
| `func_00822760` | When the session runs and this frame queued anything: sends the peers' buffers and then the frame's packet |
| `publish_connected_peer_prefix_flags` | Marks the joined players (the AQ state's bytes 0x38 + i), clears the rest of the four; returns the number joined |
| `func_008229C0` | Leaves the offline session and clears the session flags |
| `func_008229F0` | Leaves the online session and clears the session flags |
| `configure_network_backend_mode_1_11` | Sets the network device module up |
| `set_session_time_clamped` | Sets the time D_0023C288, clamped to 0 .. 0x405F76F8 |
| `func_00822DC0` | Copies the 0x800 bytes at D_008B4C40 to dst |
| `clamp_time_value` | Sets the time D_0023C284, at most 999,999,999 |
| `func_00822DA0` | Returns the two stored times (D_0023C288, then D_0023C284) |
| `func_00822DD0` | Counts over up to 0x80 entries of 16 bytes: 1 for each of kind 1 and the table D_00824640's value for each of kind 2; any other kind ends the list |
| `format_aq_record_text` | Writes a record as text: hours (at most 99), minutes of the rest, and the name decode_event_list_text gives |
| `copy_record_label_one_line` | Copies the record label of id into dst with its line breaks turned into spaces; empty when there is none |
| `is_lb_shop_entry_ready` | 1 if the lbShop entry (of 4) whose id byte is id is in use and its byte 4 is set |
| `func_00823FF0` | Fills lbShop entry id (0 to 3): marks it used, with the name, the 0x14 bytes after it and its id byte: kind, or with flag set the byte D_00358F00 lists for ... |
| `func_00824140` | Copies lbShop entry id's fields out (two bytes, the name and the 0x10 bytes after it); returns its byte 3 |
| `find_shop_slot_data` | Finds the lobby shop slot (of 4) in use by id and copies its 8 and 0x10 bytes of data out; 0 when there is none |
| `set_lb_shop_entry_kind` | Writes kind into byte 2 of the in-use lbShop entry (of 4) whose id byte is id |
| `get_first_active_peer_state_byte` | Byte 2 of the in-use lbShop entry whose id byte is id, or 0 when there is none |
| `set_network_auxiliary_flag_byte` | Sets the byte D_0023C280 |
| `get_network_auxiliary_flag_byte` | The byte D_0023C280 |
| `clear_session_auxiliary_record_12_bytes` | Clears entry i of the 12-byte records at 0x4154 in D_00301D60 |
| `count_nonempty_network_identity_entries` | Counts the free rows of the table of 50 names |
| `lookup_session_name` | Looks a name up in the table of 50: 1 if its entry's second string matches too, 2 if not, 0 if the name is absent |
| `set_lb_shop_entry_flag` | Sets byte 3 of the lbShop entry (of 4) whose id byte is id |
| `func_008244F0` | Stores v in D_008B910C |

### [aq_msg.c](aq_msg.c)

| Function | What it does |
|---|---|
| `sync_host_sub` | Handles one received record: its byte 0xB says what it carries (0 data, 1 asks for an answer, 2 a position request, 3 for the game overlay, 4 a table update) |
| `route_outgoing_gameplay_message` | Sends this console's message on channel chan (1-9, 0xA sent as 8): channels 1-4 go to coalesce_outgoing_peer_message unless mode is set; else it is queued with ... |
| `coalesce_outgoing_peer_message` | Adds a message for channel chan (1-9) to that player's pending data (0xAC bytes, sent together by flush_peer_message_accumulators); while the data waits for ... |
| `flush_peer_message_accumulators` | Sends each player's pending data (only this console's own while get_session_mode_byte gives 1) as message 0 on its channel, then empties all four |
| `emit_changed_room_owner_rows` | The host's table update: message 4, with an entry (index and four bytes) for each of the 0x80 rows of D_00825410 that differs from D_00825610 (then copied) |
| `func_00821130` | Player `player` (0-3) joining: with mode zero, this console's player tells the others (message 4); otherwise the host adds the player to the row of D_00825410 ... |
| `func_008212F0` | Player `player` (0-3) leaving: with a2 zero, this console's player tells the others (message 4 with its state); otherwise the host takes the player out of the ... |
| `func_00821400` | message 4 (8 bytes): byte 0 type, 1 size, 2 sender, 3 type again, 4 1, 5 player, 6 its state (unk_0x1E2), 7 0 |
| `remove_actor_from_owner_row` | Takes the player (0-3) out of the list D_00825810 gives for the player's state unk_0x1E2: later entries move up and the last becomes 0xFF |
| `dispatch_authority_checked_peer_action` | A received item or event record for player idx: byte 8 says which kind, bytes 0xC and 0xE what; with x nonzero only the player in this console's room (byte 0xD ... |
| `apply_addressed_peer_actor_transform` | Message 2 for this console: places the player it names |
| `func_00821B50` | @bug: with host 0 the address string is passed without having been written |
| `func_00821D60` | The session's step with its debug display: while the debug switch of disabled_feature_query_zero (always off) is on, shows the traffic counters, the current ... |
| `func_00822180` | The session's step, once per new value of read_vblank_counter: polls while joining; once running, adds up the traffic counters (per 0xE10 of that value), takes ... |
| `receive_session_packets` | Receives once: marks the host's table once, then handles what the library reports: 1 packets (each handed to its sender's work, stopping if one cannot be), 4 a ... |
| `drain_nine_channel_receive_descriptors` | Takes one queued block for each of the other nine players (aqwork[0..8]) and hands it on: with mode 1 whole, to dispatch_received_control_channel, else its ... |
| `enqueue_outgoing_net_message` | Queues a message on a channel (1-9): a 0x10-byte head and the message |
| `func_00822A30` | Fills the summary sent for the tally at D_00301D60: totals, percentages and the best (lowest nonzero) time of each of the first 16 records |
| `get_result_text_line` | Writes line `n` of the text of the results at r: walks the records, counting each one's lines, until the line is reached; an unknown record kind gives an empty ... |

Drafts that do not match the game yet: `func_007D4B30`.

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
| `reset_lobby_shop` | Clears the lobby shop slots and the buffers beside them |

### [stubs_f2.c](stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00823050` | Passes its four arguments on to func_007D5210 |
| `func_007D6D50` | Returns 0 |

Made by `tools/signs.py`.
