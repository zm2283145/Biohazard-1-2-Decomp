# Sound

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **sound**

**This folder:** Sound effects and music.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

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

### [enemy_sound_files_f1.c](enemy_sound_files_f1.c)

**File 1 only.**

### [enemy_sound_files_f2.c](enemy_sound_files_f2.c)

**File 2 only.**

### [enemysnd.c](enemysnd.c)

| Function | What it does |
|---|---|
| `clear_enemy_sound_state` | Clears the enemy sound state table |
| `load_enemy_sounds_step` | Loads the sounds of the enemy types in types (four at most, 0 for none), one step a call: the common bank first |

### [motion_sound_choices_f1.c](motion_sound_choices_f1.c)

**File 1 only.**

### [motion_sound_choices_f2.c](motion_sound_choices_f2.c)

**File 2 only.**

### [sdr.c](sdr.c)

| Function | What it does |
|---|---|
| `sdr_initQue` | Empties the command queue: clears the read, write and send positions and marks all 32 slots free |
| `wake_thread_on_alarm` | The alarm handler of SdrDelayThread: wakes the thread that is waiting there |
| `SdrDelayThread` | SdrDelayThread: sleep for `hsync` horizontal blanks |
| `sdr_initDev` | Binds the RPC channel `id` to the client data cd, trying again until the IOP side of the sound driver is up |
| `SdrInit` | Starts the sound driver: binds the command and state RPC channels and sets the connected flag |
| `cb_sifRpc` | end of a state request: release the channel (the semaphore id comes as the parameter) |
| `SdrGetStateSend` | SdrGetStateSend: ask the driver for its state (answer arrives in D_00292FC0) |
| `init_sdr_audio_control` | Starts the sound driver, queries its state and clears the sound bank queue |
| `init_engine_audio_and_banks` | Starts the audio engine and the sound bank queue |
| `clear_sound_bank_queue` | Clears the sound bank load queue and points its buffer into the load area |
| `query_sound_bank_request_state` | Bank i's load state: 0 when no load was ever queued for it (its sounds play at once), 1 when its load has finished (slotState 2), else -1 (still loading) |
| `close_sound_bank_loader` | Closes the sound bank file that is being read (the queue's adxf) and clears the queue |
| `SdrSeReq` | Queues a request to play sound key (bank &lt;&lt; 16 \| sound &lt;&lt; 8 \| ...); a negative volume, pan or pitch means the bank's own |
| `SdrSeCancel` | SdrSeCancel: drop queued requests for the sound and queue a stop (opcode 8), once |
| `SdrSeChg` | Queues a change of a playing sound's volume, pan or pitch (negative: leave it); returns 1 when none is given |
| `SdrSeMasterVol` | Queues a change of the sound effects' master volume |
| `SdrMasterVol` | Queues a change of channel ch's master volume |
| `SdrAllStop` | Queues a command that stops every sound |
| `SdrAllMute` | Queues a command that mutes every sound (mute non-zero) or lets them play again (0) |
| `SdrSetOutputMode` | stereo (1) / mono (0) output |
| `pack_sdr_se_command_with_optional_fields` | A command with optional bytes: flags in the opcode's low bits say which follow |
| `pack_sdr_word_and_payload` | Opcode 0x35: the command word and three more bytes |
| `makebuff8` | makebuff8: up to 4 bytes of the command word, then up to 4 more bytes |
| `makebuff` | makebuff: the first len bytes of the command word |
| `makebuff_ext` | makebuff_ext: the first len bytes of a command that goes on for total bytes (no end mark yet) |
| `sending_req` | Pack one queued command; its opcode says how many bytes it takes |
| `SdrSendReq` | SdrSendReq: pack the queued commands and send them (nowait: give up if the last send is still going) |
| `flSndControll` | Sends the queued sound commands to the driver |
| `SdrPortClr` | Queues a command that clears sound port `port` |
| `sdr_dmaadr_set` |  |
| `SdrDmaLoadReq` | SdrDmaLoadReq: queue the load of sound bank `bank` (header, wave table, waves; each 16-byte aligned) |
| `SdrChkSendReq` | Has the last send finished? (nowait: 1 if it hasn't) |
| `SdrGetStateReceive` | The driver state asked for with SdrGetStateSend |
| `SdrGetState` | Ask for a state value and read it |
| `SdrSetRev` | SdrSetRev: reverb of an SPU2 core |

### [sebank.c](sebank.c)

| Function | What it does |
|---|---|
| `find_archive_name_in_table` | Looks a file name up in a partition's name table (stored XORed with 0xFF) |
| `lookup_sound_archive_name` | Returns the index of a sound archive member in the game's name table, or a negative number when it is not listed |
| `find_sound_archive_member` | Looks a sound archive member name up in partition 3's table of 420 names |
| `enqueue_sound_bank_load` | Queues loading sound bank name into slot (-1 if it can't now) |
| `pop_sound_bank_queue_slot` | Take the next request |
| `queue_sound_bank_transfers` |  |
| `service_sound_bank_load_phases` | Once a frame: work on the bank queue |
| `adxm_lock_counted` | Takes the ADXM lock on the first call and counts each nested call |
| `adxm_unlock_counted` | Counts one nested lock down and releases the ADXM lock on the last one |
| `install_sound_bank_and_wait` | Send a bank and wait until the driver has it |
| `read_snd_file_and_install_bank` | Reads a bank's .snd file into the load buffer and installs it in the given sound slot |
| `load_common_sound_bank` | Installs the common sound bank, in slot 0 |
| `flSndSetRev` | Sets the reverb mode, depth, delay and feedback of one sound core |
| `load_front_end_sound_bank` | The sound bank and reverb of a front-end screen |
| `load_start_sound_bank` | Loads front-end sound bank 0 |
| `play_bank_sound` | Plays sound `id` of sound effect bank `bank`, then the sounds chained after it |
| `change_bank_sound` | Changes sound `id` of bank `bank` (and those chained after it) as it plays: volume (scaled from the table's) and pan (-1: the table's), with the table's random ... |
| `request_sound_default_params` | Play a sound effect (the table's volume and pan) |
| `attenuate_spatial_sound_and_request` | Play a sound effect at pos (volume and pan from the listener, table k), once or (once 0) with flag |
| `request_bank12_actor_sound` | Plays a sound from bank 12 at an actor's position |
| `request_bank12_random_actor_sound` | Plays at o one of two sounds of bank 12, picked at random from the pair of o's character |
| `play_other_room_character_sound` | Plays a nearby player's sound se (0: the one their held item asks for) when it isn't ours and is within 2000 of us |
| `reserve_room_sound_record` | Takes a free one of the four sound slots for bank 2's sound id at pos; a non-zero low byte of a sets unk3 to 3 |
| `service_room_sound_following_actor` | A slot's bank 2 sound: starts it at the position copy_sound_source_position gives for unk24, then keeps its volume and pan up to date every fifth frame |
| `request_bank8_sound_at_pos` | Plays a sound from bank 8 plus the given bank number at a position |
| `request_class1_actor_sound` | Plays a bank 13 sound at a type-1 actor's position; other actors make no sound |
| `request_bank2_sound_unremapped` | Sound id of bank 2, at pos when there is one |
| `request_bank1_sound_at_pos` | Plays a bank 1 sound at a position, or at default settings when no position is given |
| `test_actor_sound_selector_not_one` | Tells whether the floor sound under the actor (the low byte of func_5445D0's answer) is anything but 1 |
| `request_spatial_actor_sound_bank12` | Sound se of bank 12 at o's position, when o has a voice (unk554) or a flag (unk31[2], byte 0x33) |
| `play_bank_sound_default` | Plays a sound from the given bank with default settings |
| `request_bank_zero_sound_event_zero` | Plays sound 0 of bank 0 (a menu sound) with default settings |
| `request_bank_zero_sound_event_one` | Plays sound 1 of bank 0 with default settings |
| `request_bank_zero_sound_event_two` | Plays sound 2 of bank 0 with default settings |
| `request_bank_zero_sound_event_three` | Plays sound 3 of bank 0 with default settings |
| `request_bank_zero_sound_event_four` | Plays sound 4 of bank 0 with default settings |
| `request_bank_twelve_sound_by_event` | Plays sound id of bank 12 (a voice) with default settings |
| `request_bank12_sound_by_event` | Plays sound id of bank 12 with default settings; the same as request_bank_twelve_sound_by_event |
| `remap_sound_event_by_scenario` | File 2's scenarios and tables |
| `request_bank2_sound_remapped` | Plays a sound effect of bank 2 (remap_sound_event_by_scenario picks it; 0xFF: none), at pos if given |
| `request_random_actor_sound_variant` | One of two sounds at random: a player's own (1 or 2), or an enemy's (request_class1_actor_sound_bank13, 0 or 1) |
| `request_class0_actor_sound` | A player's own sound se (their bank, 4 + player) at their position |
| `get_footstep_sound_offset` | The footstep sound's offset for a character (NPCs by model, players by character and costume) |
| `play_footstep_sound` | A character's footstep (kind 0/1 left and right foot, 2, 3, 4): bank 3's sound for it (players add their floor's, get_footstep_sound_offset) at its feet, plus ... |
| `install_merged_sound_bank_and_wait` | Merges the pieces into work and sends them as bank slot (waiting until the driver has it) |
| `combine_sound_payloads` | Builds a bank's sound info table from two payloads and prepares the combined bank for the sound driver; returns -1 for a slot above 15 |
| `stage_enemy_sound_bank_data` | The bank's table and its first piece's waves: {.., 0x18 table offset, 0x1C size, 0x20 info offset, 0x24 info size} with the table and the waves after a ... |
| `flSndJointInit` | Starts a merged sound bank by recording where the sequence and wave data go and clearing the counts |
| `load_s01_npc00_sound_bank_slot13` | The NPC voice bank |
| `flSndAllStop` | Stops every sound on the sound driver |
| `merge_sound_bank_metadata` | Combines the headers of several sound banks into the single header of the merged bank: the waves, samples, sample sets and programs of each bank after the ones ... |
| `install_room_sound_bank_3` | Sends a bank into slot 3 (the room's) |
| `install_room_sound_bank_2` | Sends a bank into slot 2 |
| `request_bank1_sound_no_owner` | Sound id of bank 1: at pos when given, else plain |
| `request_class1_actor_sound_bank13` | Plays a bank 13 sound at a type-1 actor's position |
| `request_actor_sound_or_class1_remap` | A hit's sound se: an enemy's own (se 0, 6, 0x19: its sounds 6, 8, 9), or for a player the item in hand's (bank 8 + kind) when func_00584790 knows the item |
| `request_actor_sound_by_type` | A character's sound se at its position: a player's from its bank (8 + player; with rnd 1, se or the one after it at random), an NPC's or enemy's (types 2 and ... |
| `dispatch_packed_actor_sound` | Plays the sound a motion event asks for: bit 0x40 a player's own (request_class0_actor_sound), else request_actor_sound_by_type with bit 0x80 as its random ... |
| `play_collection_picture_sound` | Plays the sound of picture i of the collection's record viewer (entry i of D_557C00): stops every sound, then by the entry's kind plays a bank 12 sound (1), an ... |
| `route_packed_sound_byte` | Motion event ev for o, or for the thing it carries when o is a kind 9 |
| `play_health_state_sound` | Plays sound 0 (a = 0) or 1 of bank 1, or sound 2 or 3 when our character's health is under 40 % of its maximum |
| `load_download_sound_bank` | Loads front-end sound bank 1 |
| `func_001D6CF0` | Loads front-end sound bank 2 |
| `load_shop_sound_bank` | Loads front-end sound bank 3 |
| `service_room_sound_retrigger` | Runs one looping room sound: plays it, then replays it at fixed intervals until it is cleared |
| `is_owner_active` | Returns 1 when the actor the reference names exists and is not hidden or disabled: 0 when it is missing, has status bit 8 set (types 0 and 1), or has ... |
| `func_001AD1B0` |  |

### [sebank_f2.c](sebank_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `lookup_room_part_name` | Looks a file name up in the table of 1397 names at gRoomPartNames (the movie player's lookup) |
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
