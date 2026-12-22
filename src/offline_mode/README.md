# Offline mode

**You are in:** [start](../README.md) > [src](..) > **offline mode**

**This folder:** Playing offline: the game's messages without a network. The partners' AI is in game/partner_ai.

Built into SINGLE.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [aq09.c](aq09.c)

### [item_request_f2.c](item_request_f2.c)

**File 2 only.**

### [single.c](single.c)

| Function | What it does |
|---|---|
| `clear_single_room_navigation_banks` | Clears the offline room link table and the per-room navigation records |
| `reset_offline_session` | Sets up the offline session: clears its state, sets the three room tables to 0xFF (empty) and gives each message queue its buffer |
| `func_008201D0` | Sets the offline session up and notes in the options (sessionReady) that it has been |
| `func_00820200` | Runs the offline session once a frame: draws the debug display, then by state starts the session, counts the frame's bytes, drains the message queues, sends ... |
| `mark_players_in_session` | Marks the first D_0023BE14 players in gPartnerWork.unk38 as in the session; returns that number |
| `activate_single_local_peer_zero` | Starts the offline session as player 0: marks it running and records the start time |
| `drain_single_control_packet_slots` | Hands each control message queued for remote player n to the control channel handler, then empties the queue |
| `drain_single_gameplay_packet_slots` | Hands each gameplay message queued for remote player n to the gameplay message handler, then empties the queue |
| `drain_nine_single_local_channels` | Drains the control queues (which is 1) or the gameplay queues of players 1 to 9 |
| `flush_and_reset_single_peer_accumulators` | Sends what the four outgoing buffers hold |
| `func_00820820` | While the session runs: sends what the peers' buffers hold and keeps the frame's byte count (unk28 in unk40) |
| `func_00825E30` | Sets up the offline script's rooms (mode 2: without starting them) |
| `get_script_room_table` | The room table: its address (word 2 of the script is its offset) |
| `get_script_room_count` | How many rooms the table lists |
| `get_script_room_entry` | Entry i of the room table (NULL past the end) |
| `get_script_room_block` | The data block of room table entry i (NULL without one) |
| `find_script_room_entry` | The script's entry for room a, variant b (NULL: none) |
| `get_single_resource_variant_or_minus_one` | Its unk8 (-1: none) |
| `select_single_resource_variant` | Sets the entry's unk8 to n (0-3) and makes every present partner think again |
| `get_script_place_count` | How many places (64-byte records) entry i's block holds |
| `get_script_room_offset_table` | What the second word of entry i's block points to (a table of 16 offsets) |
| `func_008263B0` | Turns the 16 offsets of each room's table into pointers (once, when the script is loaded) |
| `get_script_link_table` | The link table: its address (word 1 of the script is its offset) |
| `get_script_link_count` | How many links the table holds |
| `get_script_links` | Where the link records (12 bytes each) start |
| `get_script_links_end` | Where the link records end |
| `get_script_link_matrix` | What follows the link records: a table of count x count bytes, in whole words |
| `get_script_places` | Where entry i's places start (12 bytes into its block) |
| `get_script_places_end` | Where entry i's places end (its routes follow) |
| `get_script_switch_count` | The number of switches entry i has, stored after the first part of its block (whose size is the block's first word) |
| `get_script_switches` | Where entry i's switches start (after their count) |
| `get_script_second_part` | Where the second part of entry i's block begins: the word that holds the switch count |
| `append_single_packet_to_fixed_local_slot` | Queues a message for its receiver (offline, everything stays in this machine) |
| `wrap_and_append_single_outgoing_message` | Sends a message: kind 0 to one receiver, 1 to everyone |
| `emit_single_room_owner_deltas` | Sends the rooms whose four players changed since the last send (as the owner's room change message) |
| `func_00821750` | Tells whether room changes are exchanged this session (gPartnerWork.unk5) |
| `func_00821D00` | Tells whether player i is in the session |
| `func_00821D20` | Which player is in room (-1: nobody) |
| `enqueue_single_local_actor_transform` | Sends our player's position and heading to player `to` |
| `apply_single_addressed_actor_transform` | Takes a position message meant for us: puts its sender there |
| `ignore_channel6_roster_message` | Does nothing: the handler of the roster message (channel 6, kind 1, while in state 7) |
| `SaveNetFile_init` | Ends the offline session: clears the options' sessionReady and unk3B. (MH1's symbol name: SaveNetFile_init, "save net file init".) |
| `func_00821C30` | Whether player p (0-3) is the first one in the current room |
| `func_00821C80` | Whether player p (0-3) is in the current room |
| `func_00821170` | Sends message m to 'to' (1-9; 10 means 8): to players 1-4 (kind 0) it is queued, else it is sent now when there is room |
| `coalesce_single_outgoing_peer_message` | Queues m for player 'to' (1-4), in 4-byte steps (another player's queue: sent now) |
| `dispatch_single_gameplay_message` | A message that arrived on channel n (1 to 9); m[2] is who sent it |
| `dispatch_single_control_channel` | Acts on a packet that arrived on control channel n (1 to 4 and 7 are passed on to Single_ForwardControlMsg; 8 is ignored) and shows the channel on the debug ... |
| `send_item_request_reply` | Answers player to's item request req with r (as the server would) |
| `func_00821D60` | (Offline, standing in for the server) an item request from player to, of the kind in the message (1 reserve an item, 2 release it, 3 to 6 the room grid ... |
| `apply_single_received_owner_deltas` | Takes the rooms' four players from a message: (len - 6) / 5 entries of a room number and its 4 player bytes |
| `sync_host_sub` | Acts on a message passed on from slot `to`, by its type (data[3]): 0 an item request (answered), 1 a time reply, 2 another player's actor position, 3 a ... |
| `func_00821B10` | (Offline) player 0 leaves room (gone 0: tells the others its room; else it leaves room's list D_0083B960, when unk5) |
| `func_00821950` | (Offline) player 0 enters a room (mode 0: tells the others its room; else it takes the room's first free place in D_0083B960 and leaves every other room, when unk5); the offline copy of NETAQ.BIN's func_00821130 |

### [single_const_tables_f1.c](single_const_tables_f1.c)

**File 1 only.**

### [single_const_tables_f2.c](single_const_tables_f2.c)

**File 2 only.**

### [single_messages.c](single_messages.c)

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
