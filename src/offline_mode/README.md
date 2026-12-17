# Offline mode

**You are in:** [start](../README.md) > [src](..) > **offline mode**

**This folder:** Playing offline: the game's messages without a network. The partners' AI is in game/partner_ai.

Built into SINGLE.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [aq09.c](aq09.c)

| Function | What it does |
|---|---|
| `set_other_data` | Copies another player's data out of message d (at most 0x20 bytes) and, unless flag is set, passes it to the host sync for that player |

### [item_request_f2.c](item_request_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00821D60` | A received item or event record for player idx: byte 8 says which kind, bytes 0xC and 0xE what; with x nonzero only the player in this console's room (byte ... |

### [single.c](single.c)

| Function | What it does |
|---|---|
| `clear_single_room_navigation_banks` | Clears the offline room link table and the per-room navigation records |
| `func_00820080` | Sets up the offline session: clears its state, sets the scenario flag tables to 0xFF and gives each message queue its buffer |
| `func_008201D0` | Sets the offline session up and notes in the options (unk3A) that it has been |
| `func_00820200` | Once a frame while offline |
| `activate_single_local_peer_zero` | Starts the offline session as player 0: marks it running and records the start time |
| `drain_single_control_packet_slots` | Hands each control message queued for remote player n to the control channel handler, then empties the queue |
| `drain_single_gameplay_packet_slots` | Hands each gameplay message queued for remote player n to the gameplay message handler, then empties the queue |
| `drain_nine_single_local_channels` | Drains the control queues (which is 1) or the gameplay queues of players 1 to 9 |
| `flush_and_reset_single_peer_accumulators` | Sends what the four outgoing buffers hold |
| `func_00820820` | While the session runs: sends what the peers' buffers hold and keeps the frame's byte count (unk28 in unk40) |
| `func_00825E30` | Sets up the offline script's rooms (mode 2: without starting them) |
| `get_single_resource_section_b_base` | The room table: its address (word 2 of the script is its offset) |
| `get_single_resource_section_b_count` | How many rooms the table lists |
| `get_single_resource_section_b_record` | Entry i of the room table (NULL past the end) |
| `resolve_single_resource_record_data` | The data block of room table entry i (NULL without one) |
| `find_single_resource_record_by_ids` | The script's entry for room a, variant b (NULL: none) |
| `get_single_resource_variant_or_minus_one` | Its unk8 (-1: none) |
| `select_single_resource_variant` | Sets the entry's unk8 to n (0-3) and makes every present partner think again |
| `get_single_resource_data_count` | How many places (64-byte records) entry i's block holds |
| `resolve_single_resource_relative_ptr` | What the second word of entry i's block points to (a table of 16 offsets) |
| `func_008263B0` | Turns the 16 offsets of each room's table into pointers (once, when the script is loaded) |
| `get_single_resource_section_a_base` | The link table: its address (word 1 of the script is its offset) |
| `get_single_resource_section_a_count` | How many links the table holds |
| `get_single_resource_section_a_records` | Where the link records (12 bytes each) start |
| `get_single_resource_section_a_record_end` | Where the link records end |
| `get_single_resource_section_a_tail` | What follows the link records: a table of count x count bytes, in whole words |
| `get_single_resource_data_array` | Where entry i's places start (12 bytes into its block) |
| `get_single_resource_data_array_end` | Where entry i's places end (its routes follow) |
| `get_single_resource_tail_count_word` | The number of switches entry i has, stored after the first part of its block (whose size is the block's first word) |
| `get_single_resource_tail_payload` | Where entry i's switches start (after their count) |
| `get_single_resource_tail_aligned_base` | Where the second part of entry i's block begins: the word that holds the switch count |
| `append_single_packet_to_fixed_local_slot` | Queues a message for its receiver (offline, everything stays in this machine) |
| `wrap_and_append_single_outgoing_message` | Sends a message: kind 0 to one receiver, 1 to everyone |
| `emit_single_room_owner_deltas` | Sends the scenario flags that changed this frame |
| `func_00821750` |  |
| `func_00821D00` |  |
| `func_00821D20` | Which player is in room (-1: nobody) |
| `enqueue_single_local_actor_transform` | Sends our player's position and heading to player `to` |
| `apply_single_addressed_actor_transform` | Takes a position message meant for us: puts its sender there |
| `single_peer_roster_update_noop` | Does nothing (handler of one kind of type-7 message) |
| `SaveNetFile_init` | Clears the saved-game flags at 0x3A/0x3B of the options (MH1-SYM: SaveNetFile_init) |
| `func_00821C30` | Whether player p (0-3) is the first one in the current room |
| `func_00821C80` | Whether player p (0-3) is in the current room |
| `func_00821170` |  |
| `coalesce_single_outgoing_peer_message` | Queues m for player 'to' (1-4), in 4-byte steps (another player's queue: sent now) |
| `dispatch_single_gameplay_message` | A message of kind n received (m[2]: who from) |
| `dispatch_single_control_channel` |  |
| `enqueue_single_peer_action_result` |  |
| `func_00821D60` | NOT USED BY FILE 2: its own is in offline_mode/item_request_f2.c |
| `apply_single_received_owner_deltas` | Takes rooms' scenario flags from a message: (len - 6) / 5 entries of a room and its 4 bytes |
| `sync_host_sub` |  |
| `func_00821B10` | (Offline) player 0 leaves room (gone 0: tells the others its room; else it leaves room's list D_0083B960, when unk5) |

Drafts that do not match the game yet: `func_00821950`.

### [single_const_tables_f1.c](single_const_tables_f1.c)

**File 1 only.**

### [single_const_tables_f2.c](single_const_tables_f2.c)

**File 2 only.**

### [single_ptr_tables_f1.c](single_ptr_tables_f1.c)

**File 1 only.**

### [single_ptr_tables_f2.c](single_ptr_tables_f2.c)

**File 2 only.**

### [single_table_data_f1.c](single_table_data_f1.c)

**File 1 only.**

### [single_table_data_f2.c](single_table_data_f2.c)

**File 2 only.**

### [stubs_f2.c](stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_007DA6E0` | Empty |
| `func_007EDE80` | Empty |

Made by `tools/signs.py`.
