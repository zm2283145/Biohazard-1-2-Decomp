# Sound

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **sound**

**This folder:** Sound effects and music.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [camq0.c](camq0.c)

| Function | What it does |
|---|---|
| `request_card_confirm_sound` | Plays the confirm sound (sound 0 of bank 0) |
| `PlComebackCameraRequest` | Plays the cursor sound (sound 2 of bank 0) |

### [delay_thread_f2.c](delay_thread_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SdrDelayThread` | Sleeps for time horizontal lines: sets an alarm that wakes the thread |

### [enemysnd.c](enemysnd.c)

| Function | What it does |
|---|---|
| `clear_enemy_sound_state` | Clears the enemy sound state table |
| `load_enemy_sounds_step` | Loads the sounds of the enemy types in types (four at most, 0 for none), one step a call: the common bank first |

### [sdr.c](sdr.c)

| Function | What it does |
|---|---|
| `sdr_initQue` | SdrInitSlots |
| `wait_alarm` | SdrDelayThread's alarm: wake the sleeping thread |
| `SdrDelayThread` | SdrDelayThread: sleep for `hsync` horizontal blanks |
| `sdr_initDev` | SdrBind: bind an RPC channel, waiting until the IOP side is up |
| `SdrInit` | SdrInit |
| `cb_sifRpc` | end of a state request: release the channel (the semaphore id comes as the parameter) |
| `SdrGetStateSend` | SdrGetStateSend: ask the driver for its state (answer arrives in D_00292FC0) |
| `init_sdr_audio_control` | Starts the sound driver, queries its state and clears the sound bank queue |
| `init_engine_audio_and_banks` | Starts the audio engine and the sound bank queue |
| `clear_sound_bank_queue` | Clears the sound bank load queue and points its buffer into the load area |
| `query_sound_bank_request_state` | Entry i: 0 when D_00295C34[i] is clear, 1 when its byte at D_00295B40 + 0xE4 is 2, else -1 |
| `close_sound_bank_loader` | Closes the streamed file (unk104) and clears the stream state |
| `SdrSeCancel` | SdrSeCancel: drop queued requests for the sound and queue a stop (opcode 8), once |
| `SdrSeMasterVol` | SdrSeMasterVol |
| `SdrMasterVol` | SdrMasterVol |
| `SdrAllStop` | SdrAllStop |
| `SdrAllMute` | SdrAllMute |
| `SdrSetOutputMode` | stereo (1) / mono (0) output |
| `pack_sdr_se_command_with_optional_fields` | A command with optional bytes: flags in the opcode's low bits say which follow |
| `pack_sdr_word_and_payload` | Opcode 0x35: the command word and three more bytes |
| `makebuff8` | makebuff8: up to 4 bytes of the command word, then up to 4 more bytes |
| `makebuff` | makebuff: the first len bytes of the command word |
| `makebuff_ext` | makebuff_ext: the first len bytes of a command that goes on for total bytes (no end mark yet) |
| `SdrSendReq` | SdrSendReq: pack the queued commands and send them (nowait: give up if the last send is still going) |
| `flSndControll` | Sends the queued sound commands to the driver |
| `SdrPortClr` | SdrPortClr |
| `SdrDmaLoadReq` | SdrDmaLoadReq: queue the load of sound bank `bank` (header, wave table, waves; each 16-byte aligned) |
| `SdrChkSendReq` | Has the last send finished? (nowait: 1 if it hasn't) |
| `SdrGetStateReceive` | The driver state asked for with SdrGetStateSend |
| `SdrGetState` | Ask for a state value and read it |
| `SdrSetRev` | SdrSetRev: reverb of an SPU2 core |

Drafts that do not match the game yet: `SdrSeReq`, `SdrSeChg`, `sending_req`, `sdr_dmaadr_set`.

### [sebank.c](sebank.c)

| Function | What it does |
|---|---|
| `find_archive_name_in_table` | Looks a file name up in a partition's name table (stored XORed with 0xFF) |
| `lookup_sound_archive_name` | Returns the index of a sound archive member in the game's name table, or a negative number when it is not listed |
| `lookup_sound_archive_alias` | Looks a sound archive member name up in partition 3's table of 420 names |
| `reqqueue_enqueue_16` | Queues loading sound bank name into slot (-1 if it can't now) |
| `pop_sound_bank_queue_slot` | Take the next request |
| `service_sound_bank_load_phases` | Once a frame: work on the bank queue |
| `adxm_lock_counted` | Takes the ADXM lock on the first call and counts each nested call |
| `adxm_unlock_counted` | Counts one nested lock down and releases the ADXM lock on the last one |
| `rpc_call_sync_2arg` | Send a bank and wait until the driver has it |
| `read_snd_file_and_install_bank` | Reads a bank's .snd file into the load buffer and installs it in the given sound slot |
| `load_common_sound_bank` | Installs the common sound bank, in slot 0 |
| `flSndSetRev` | Sets the reverb mode, depth, delay and feedback of one sound core |
| `load_front_end_sound_bank` | The sound bank and reverb of a front-end screen |
| `func_001D6CD0` | Loads front-end sound bank 0 |
| `request_linked_sound_descriptor_events` | Plays sound `id` of sound effect bank `bank`, then the sounds chained after it |
| `change_linked_sound_descriptor_events` | Changes sound `id` of bank `bank` (and those chained after it) as it plays: volume (scaled from the table's) and pan (-1: the table's), with the table's random ... |
| `request_sound_default_params` | Play a sound effect (the table's volume and pan) |
| `attenuate_spatial_sound_and_request` | Play a sound effect at pos (volume and pan from the listener, table k), once or (once 0) with flag |
| `request_bank12_actor_sound` | Plays a sound from bank 12 at an actor's position |
| `request_bank12_random_actor_sound` | Plays at o one of two sounds of bank 12, picked at random from the pair of o's character (unkB98) |
| `request_gated_bank1_actor_sound` | Plays a nearby player's sound se (0: the one their held item asks for) when it isn't ours and is within 2000 of us |
| `reserve_room_sound_record` | Takes a free one of the four sound slots for bank 2's sound id at pos; a non-zero low byte of a sets unk3 to 3 |
| `func_001B86D0` | A slot's bank 2 sound: starts it at the position copy_sound_source_position gives for unk24, then keeps its volume and pan up to date every fifth frame |
| `request_bank8_sound_at_pos` | Plays a sound from bank 8 plus the given bank number at a position |
| `request_class1_actor_sound` | Plays a bank 13 sound at a type-1 actor's position; other actors make no sound |
| `request_bank2_sound_unremapped` | Sound id of bank 2, at pos when there is one |
| `request_bank1_sound_at_pos` | Plays a bank 1 sound at a position, or at default settings when no position is given |
| `test_actor_sound_selector_not_one` | Tells whether the actor's sound type is anything but 1 |
| `request_spatial_actor_sound_bank12` | Sound se of bank 12 at o's position, when o has a voice (unk554) or a flag (unk31[2], byte 0x33) |
| `DemoCameraRequest` | Plays a sound from the given bank with default settings |
| `request_bank_zero_sound_event_zero` | The menu sounds (bank 0) |
| `request_bank_zero_sound_event_one` | Plays sound 1 of bank 0 with default settings |
| `request_bank_zero_sound_event_two` | Plays sound 2 of bank 0 with default settings |
| `request_bank_zero_sound_event_three` | Plays sound 3 of bank 0 with default settings |
| `request_bank_zero_sound_event_four` | Plays sound 4 of bank 0 with default settings |
| `request_bank_twelve_sound_by_event` | Bank 12 |
| `request_bank12_sound_by_event` | Plays a sound of bank 12 with default settings |
| `remap_sound_event_by_scenario` | File 2's scenarios and tables |
| `request_bank2_sound_remapped` | Plays a sound effect of bank 2 (remap_sound_event_by_scenario picks it; 0xFF: none), at pos if given |
| `request_random_actor_sound_variant` | One of two sounds at random: a player's own (1 or 2), or an enemy's (request_class1_actor_sound_bank13, 0 or 1) |
| `request_class0_actor_sound` | A player's own sound se (their bank, 4 + player) at their position |
| `select_actor_sound_offset` | The footstep sound's offset for a character (NPCs by model, players by character and costume) |
| `request_actor_surface_sound` | A character's footstep (kind 0/1 left and right foot, 2, 3, 4): bank 3's sound for it (players add their floor's, select_actor_sound_offset) at its feet, plus ... |
| `rpc_call_sync_3arg` | Merges the pieces into work and sends them as bank slot (waiting until the driver has it) |
| `combine_sound_payloads` | Builds a bank's sound info table from two payloads and prepares the combined bank for the sound driver; returns -1 for a slot above 15 |
| `stage_enemy_sound_bank_data` | The bank's table and its first piece's waves: {.., 0x18 table offset, 0x1C size, 0x20 info offset, 0x24 info size} with the table and the waves after a ... |
| `flSndJointInit` | Starts a merged sound bank by recording where the sequence and wave data go and clearing the counts |
| `load_s01_npc00_sound_bank_slot13` | The NPC voice bank |
| `flSndAllStop` | Stops every sound on the sound driver |
| `install_room_sound_bank_3` | Sends a bank into slot 3 (the room's) |
| `install_room_sound_bank_2` | Sends a bank into slot 2 |
| `request_bank1_sound_no_owner` | Sound id of bank 1: at pos when given, else plain |
| `request_class1_actor_sound_bank13` | Plays a bank 13 sound at a type-1 actor's position |
| `request_actor_sound_or_class1_remap` | A hit's sound se: an enemy's own (se 0, 6, 0x19: its sounds 6, 8, 9), or for a player the item in hand's (bank 8 + kind) when func_00584790 knows the item |
| `request_actor_class_sound` | A character's sound se at its position: a player's from its bank (8 + player; with rnd 1, se or the one after it at random), an NPC's or enemy's (types 2 and ... |
| `dispatch_packed_actor_sound` | Plays the sound a motion event asks for: bit 0x40 a player's own (request_class0_actor_sound), else request_actor_class_sound with bit 0x80 as its random flag; ... |
| `play_collection_audio_descriptor` | Room sound entry i of D_557C00: stops everything, then starts what the entry's kind asks for |
| `route_packed_sound_byte` | Motion event ev for o, or for the thing it carries when o is a kind 9 |
| `select_bank1_sound_by_health` | Our player's health below 40 % of the maximum picks the second pair of sounds (3 or 4 instead of 1) |
| `func_001D6CE0` | Loads front-end sound bank 1 |
| `func_001D6CF0` | Loads front-end sound bank 2 |
| `func_001D6D00` | Loads front-end sound bank 3 |
| `service_room_sound_retrigger` | Runs one looping room sound: plays it, then replays it at fixed intervals until it is cleared |
| `test_related_actor_flag_clear` | 1 unless the owner is gone or silenced (players: status 8; things: unkC94 0x400) |

Drafts that do not match the game yet: `queue_sound_bank_transfers`, `se_pad16`, `se_rel`, `merge_sound_bank_metadata`.

### [sebank_f2.c](sebank_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_001AACC0` | Looks a file name up in the table of 1397 names at gRoomPartNames (the movie player's lookup) |
| `func_001B7FF0` | Plays sound 4 of bank 0 with default settings |

### [sebank_tables_f1.c](sebank_tables_f1.c)

**File 1 only.**

### [sebank_tables_f2.c](sebank_tables_f2.c)

**File 2 only.**

### [sound_p.c](sound_p.c)

| Function | What it does |
|---|---|
| `Sound_StageBank` | Copies a .snd file's bank header and sample data to the staging areas |

Made by `tools/signs.py`.
