# Not sorted yet

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **not sorted yet**

**This folder:** Code whose place nobody has worked out yet.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [helpers_own1_f2.c](helpers_own1_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `get_stage_list_value` | The value of name in the stage's list, -1 when it isn't there |
| `func_00344AE0` | Runs func_1D30E0, an empty function in File 2's main code (File 2's copy of func_003419D0) |
| `func_00344BC0` | File 2's copy of AdxDelete__Fv (the start of in-game drawing): clears the effect work and shadow queue, registers File 2's frame callback and resets the ... |
| `func_00344C40` | File 2's start of the message screen's drawing: clears the effect work and shadow queue, registers draw_message_screen and resets the interface |
| `get_angles_between_actors` | The angles from a to b (while both are active) |
| `queue_drop_shadow` | Remakes obj's drop shadow normals and queues it at D_003134D0's position; 0 when off or the queue is full |
| `play_movie_sound` | Plays movie n's sound (n 8 while D_0024B044 is set): D_0035F820's name for 8, else one from its letter |
| `func_0034DC50` | Plays ending movie arg0 (0: the default) after starting its sound, and remembers whether it was 9 |
| `func_0034E530` | Whether n is one of 0x15, 0x16, 0x17, 0x1B, 0x1D and 0x1E |
| `func_00351000` | File 2's record log copy: as File 1's copy_record_log, but a character's id 0xC entry is kept only once, and of the id 0xD or else the id 0x26 entries (level ... |
| `does_object_match_char_id` | Whether o is the character id names: model (id & 0xFFF) - 1, or without one, the kind (id >> 12) |
| `func_00351EF0` | Clears gSuspendedGame's 0x7800 bytes |
| `func_0034FD70` | 1 unless D_00389696 is set, stage 5 is chosen and player 1's hits there sum to exactly 1 |
| `func_0034FDF0` | File 2's version of func_0034CAD0's score: facts worth 10 each, 100 instead of 500 for k 3 after an event, players down counted for its own stages, doubled by ... |
| `func_003501F0` | File 2's version of calc_scenario_score's score: facts worth 10 each, 100 instead of 500 for k 3 after an event, 10 a point of D_0049010C for k 6 to 8, doubled ... |
| `get_hits_per_100_shots` | Player's hits per 100 shots over the sixteen stages (0 without shots) |
| `ShotsShort` | The player's shots over the sixteen stages, with a halfword counter |
| `get_shot_tally_percents` | The player's eight unk900 tallies as percentages into out[1..7]; out[0] gets what is left of 100 |
| `get_count_percents` | The player's nine unk948 counts as percentages of their sum; what the rounding leaves of 100 goes to one of them |
| `func_00350A70` | The player's four unk924 tallies as percentages of their sum, the fourth getting what is left of 100 |
| `Shots` | The player's shots over the sixteen stages |
| `get_count_per_shot` | The player's unk920 count per shot, at most 100 |
| `func_00350DC0` | The factor of the time played (frames) for mode and k, File 2's way: k picks a row of band times (rows 12-14, 0x18 bytes each, instead for k 2, 3 and 5 after ... |
| `func_0034CFD0` | Replaces the shown messages before first with two headers (0x1E, then 0x16 with first's speaker) and moves those after first up behind them |
| `func_0034D0F0` | The same with a third header: 0x1E, 0x16 (first's speaker) and 0x1E |
| `unlock_collection_entry` | Unlocks the collection entry func_7D4ED0 names (kind and number): sets its got bit and, if new, its fresh bit, then the flags that kind 1 (items, with unlock ... |

### [helpers_stubs_f2.c](helpers_stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00344AD0` | Calls release_effect_movie and returns its value |
| `func_0034A870` | Does nothing |
| `func_0034E2F0` | Does nothing |
| `func_0034E300` | Does nothing |

### [own1_f2.c](own1_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `flAllocMemoryS` | Allocates memory of the given size from the file memory system |
| `release_system_block` | Frees a block of the system allocator |
| `forward_analog_select_switch` | Stores the setting that fixes the analog mode (calls tarPADFixedAnalogSelectSwitch) |
| `signal_semaphore_from_interrupt` | Signals a semaphore from an interrupt callback |
| `tick_sync_counter` | Asks for the display swap (D_00281E10), or, while the delay D_0024AC1C runs, counts that down instead |
| `open_archive_member_by_name` | Opens an archive member by name in one of two archives and returns its handle, or 0 when it is not found |
| `reset_session_state` | Clears the options and session state (0x100 bytes from gOptions) and the heap checkpoints |
| `release_room_resources` | Releases the room's models, motions and cached resources, including overlay 2's groups when it is loaded |
| `func_001AEFE0` | Sets how many vertical blanks each frame waits for, and keeps the number in the options |
| `set_starting_flag_bits` | Sets the flag bits listed in three byte lists |
| `pad0_is_dualshock2` | Whether pad 0 is a DualShock 2 (analog with pressure: flags 0x73) |
| `func_001B2A80` | Clears five session values and fills a 0x600-byte table with 0xFF |
| `func_001B2B20` | Runs a setup step for each of the three groups 1, 2 and 3 |
| `free_image_buffer` | Frees the image buffer, if there is one |
| `set_text_no_shadow` | Turns the shadow of the current draw list's text off (nonzero) or on |
| `func_001BB080` | Whether the full-screen fade with a float level (LevelFade in fade.c) has reached its end (0x63) |
| `build_update_patch_buffers_once` | Once, builds the snapshot buffers and records their addresses |
| `draw_transition_panel_10` | Draws the transition panel texture for cache slot 10 |
| `release_list_screen_assets` | Releases the list screen's assets (calls release_list_channels_and_flush) |
| `get_message_table_entry_text` | Returns the first message string of entry n of the message table, decoded, or NULL when there is no table |
| `get_message_string_second` | Returns the second message string of entry n of the message table, decoded, or NULL when there is no table |
| `func_001C2920` | Sets the first word of the menu list entry to 1 |
| `get_card_job_save_block` | Returns the address of the save screen work's first 0x40000-byte buffer (SaveScreenWork.buf1 in save_screens.c) |
| `restore_saved_options_from_block` | Restores the saved option settings from a block |
| `copy_game_state_from_block` | Copies the 0x1474-byte game state from a block |
| `verify_save_block_84d0` | Verifies the 0x84D0-byte save in the save screen work's second buffer (SaveScreenWork.buf2 and its mode); returns -1 when the check fails and 0 when it passes |
| `verify_and_restore_update_patch_block` | Verifies a 0x10050-byte save block and, when valid, restores the snapshot buffers from it; returns -1 on failure |
| `verify_and_restore_flag_block` | Verifies a 0x3FCC8-byte save block and, when valid, restores the flag sets from it; returns -1 on failure |
| `get_session_status_code` | Returns the session's error or status code, offset by 0x64 when the second code is set, or 0 when neither is set |
| `CngExitSession_online` | Shuts the online network library down |
| `run_movie_step_if_mode_one` | Runs a movie step when the movie mode is 1 |

### [own2_f2.c](own2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `release_all_motion_resources` | Releases the extra, paired and scene motion stores and the resources tied to them |
| `reset_update_patch_pointers` | Points the three update patch pointers at their default areas |
| `verify_and_restore_save_sections` | Verifies a save block and, when it is valid, restores two sections of it; returns -1 when the check fails |
| `sound_driver_buffer_append` | Appends the top n (at most 4) bytes of v to the sound driver's send buffer; -1 when it won't fit |
| `set_bit_in_array` | Sets bit n of a bit array |
| `get_save_screen_text` | Returns text n of the save screens, in the current language |
| `draw_text_list_fixed_lines` | Draws the list D_0021F0A0 (ends at a NULL) as 20-pixel lines from y = 180 at x = 30 |
| `set_alpha_render_state_two` | Sets the alpha render state to mode 2 |
| `restore_flag_sets_from_save` | Restores the flag sets from the save block's flag area |
| `clear_extra_save_block` | Clears the 0x140-byte extra save block |
| `func_001CCAF0` | Starts the online session play status: copies a timer value, clears a flag and sets status 5 |
| `reset_data_check_state` | Clears four front-end counters and loads overlay 6 |
| `step_dnas_data_check` | Runs one step of the DNAS data check on the block at src (copied into work) described by info, and applies the patches that pass it: returns 1 nothing to ... |
| `test_bit_in_array` | Tells whether bit n is set in a bit array |
| `set_bits_from_byte_list` | Sets the bits whose numbers are the n bytes at src, in a bit set of 32-bit words |
| `save_block_has_extra_text` | Tells whether the text at the extra block of a save block is not empty |
| `clear_four_option_pairs` | Clears four pairs of option values |
| `clear_slots_over_limit` | Clears every one of the 32 slots in use whose value at offset 0xB is above limit |
| `load_save_sections_from_block` | Copies two sections of a save block (0x7800 and 0x140 bytes) into the work areas |
| `load_scenario_sound_bank` | Loads the current scenario's sound bank into slot 13 |
| `load_overlay_4_or_6` | Loads overlay 4 when a is 0 and overlay 6 otherwise, and records which is loaded |
| `release_list_channels_and_flush` | Releases the list screen's asset keys 1 to 4 and 10 and compacts memory |
| `register_lobby_texture_slots` | Releases the assets under the lobby's texture keys and compacts memory |
| `count_pending_send_bytes` | Returns the unread bytes in the two send queues, or 0 when the session is in its final status (7) |
| `func_001B87B0` | Returns a value from one of two tables, chosen by the object's variant and kind fields |
| `set_sound_pos` |  |
| `store_save_sections_to_block` | Clears two sections of a save block and fills them from the work areas (0x7800 and 0x140 bytes) |
| `store_update_patches_to_block` | Copies the update patches (0x8000 and 0x40 bytes) into a save block, setting the default buffer pointers first when unset |
| `start_timed_text` | Sets up the menu list entry for item n and loads it |
| `merge_save_flags_into_game_state` | Adds the flags of the save block at obj to the game state (the other way round from fill_save_flag_sets), and marks each group whose items the state now all has |
| `fill_save_flag_sets` | Fills the flag sets of the save block at obj from the table at gSystemSave: the bit lists, the masked words at obj + 4 and obj + 0xC, and the bits at obj + ... |
| `set_default_flag_bits` | Sets, in each of five flag sets, the first bits given by a table of counts |
| `set_new_game_flags` | Gives a new game state its opening flags: the extra flag sets, the eight bytes at +8, the words at +0x10 and the fixed values |
| `request_voice_member` | Requests voice archive member n for voice slot id (0 to 4) and records n plus 1, or 0 when the request fails |
| `start_voice_member_5_stream` | Makes sure voice member 5 is loaded for slot 0 and starts stream channel 1 when it is not already running |
| `fill_and_sign_save_image` | Fills the save image of the object at base+0xE8 (three parts: 0x2030 bytes, 0x84D0 and 0x10050) and signs each |
| `load_update_patches_from_block` | Allocates and clears the update patches and fills them from a save block |
| `verify_and_restore_save_block` | Verifies a save block, copies it to the work buffer, restores the flag sets and re-encodes the profile; returns -1 when the check fails |
| `write_and_sign_save_part` | Writes one part of the save image (the one the object's mode at +0xF8 names) and signs it |
| `start_new_game_state` | Clears the game state and sets the starting flags of a new game (File 2's version) |
| `build_save_summary_text` | Builds the summary text of a save (area and character names) in the extra save block |
| `check_first_pad_ready` | Checks the first pad's state and returns a negative code for each reason it cannot continue |
| `draw_fullscreen_fade_rect` | Draws the full-screen fade rectangle (640 by 448) when the fade overlay is enabled |
| `start_card_job_two` | Starts memory card job 2 for the current layout with two parameters |
| `func_001DABC0` | Builds the sound bank name of the object's costume and queues it for loading into slot obj[3] plus 8 |
| `func_001B2E80` | 1 when the actor's kind (byte 2) groups rooms and its room (byte 0x22) is in the same group as the room in view |
| `load_weapon_sound_bank` | Loads the sound bank of the object's costume straight into slot obj[3] plus 8 |
| `load_character_voice_bank` | Loads the sound bank named for the object's variant into its slot |
| `blend_layer_motion` | Blends one layer's motion with weight t and 1 minus t |
| `f2_func_001B29F0` | Clears a 16-bit session value |
| `f2_func_001B1E30` | Clears a 0x820-byte block and sets its halfword at offset 0x810 to 0xFFFF |

Drafts that do not match the game yet: `Actor_PlayKindSound`.

### [own3_f2.c](own3_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_list_entries_in_column` | Draws the lines of card message group 0x48, one under the other, below the save screen's own text |
| `save_layer_pose` | Keeps the pose of every bone of layer id from n on: its scale and its local matrix's first two rows and translation are copied to 0x12C to 0x158 of the bone |
| `play_sound_table_entry` | Stops the sound on the channels, then plays what entry b of table a says: a bank sound (1), a stream (3), or one of eight others (4 to 11) that need the ... |
| `start_save_of_file_n` | Sets the card job to extra file n of its save layout (entry n + 4): its path and size, and a bit in f2_unkE4 for each of the other extra files |
| `draw_fade_overlay` | Draws the full-screen fade in its colour with its level as the alpha, when it is shown and not zero (File 1's LevelFade_Draw) |
| `draw_brightness_overlay` | The brightness option: above 0x80 the screen is brightened (added white, alpha level - 0x80), below it darkened (black, alpha (0x80 - level) \* 2); 0x80 draws ... |
| `draw_screen_effects_f2` | The frame's screen effects (File 1's Fade_DrawFullAndArea): clears the screen to black, draws the fade to black when the first option is 0, then the coloured ... |
| `draw_save_yes_no_choice` | Draws the save screen's yes/no choice, the chosen one in red (File 1's draw_yes_no_choice), after the string D_00243830 or D_00243838 |
| `load_next_timed_text` | Loads the next entry of a menu's list: its two numbers, and up to two of its message strings |
| `func_001C2930` | Runs the timed message list one frame: waits for the entry's start frame, shows its lines until its end frame, then loads the next one |
| `card_confirm_msg37` | Save screen: asks whether to try again (message 0x37 or 0x35 by the first option; File 1's save_screen_ask_quit_unsaved), then starts job kind 1 on yes |
| `card_confirm_msg37_twin` | Save screen: the same code as card_confirm_msg37, for another of the work's states |
| `card_confirm_msg38` | Save screen: as card_confirm_msg37 with message 0x38 and job kind 2 (File 1's save_screen_ask_quit_unloaded) |
| `card_confirm_msg38_twin` | Save screen: the same code as card_confirm_msg38, for another of the work's states |
| `card_confirm_msg47_with_list` | Save screen: asks message 0x47, with the lines of group 0x48 drawn below it when offline; starts job kind 1 on no and returns 0 on yes |

### [own4_f2.c](own4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `load_cockpit_pictures` | Loads pictures 0x2600 to 0x2603 from one packed file and then, unless it is already cached, the language's or the numbered picture as 0x2604 |
| `load_init_tex_pictures` | Loads the pictures of the init.tex bundle into the resource cache: at most four, the last one under the id 0xA |
| `load_demo_common_pictures` | The same bundle read for the ids 1 up: each picture's cache entry is stored in the array given |
| `update_flagged_player_objects` | Once the game is idle, updates each player object that is flagged and clears its flag |
| `load_npc_motion_table_if_allowed` | Loads the motion table of the character with this id (one of the ids listed in D_00247710, ended by -1) into the roster grid, from the file named after the id ... |
| `count_text_cells_by_encoding` | The same count for the file's text encoding: with a UTF-8 font, glyphs the font has count 1 and others 2, a control character 2, the tags none; with any other ... |
| `end_room_sounds_and_clear_twin` | Starts the position sound of each of the four active slots (a fixed place, the slot's own position or the position of the object it follows) and then clears ... |
| `start_object_stream` | Starts the stream with this id on channel ch + 1 for the object o, from the stream slot the object names (4 when its byte 2 is set), and sets the channel's ... |

Drafts that do not match the game yet: `Profile_DecodeInPlace`, `request_bank0_event_sound`, `encode_profile_container`, `load_archive_pictures_to_memory`, `load_select_pictures`.

### [stubs_f1.c](stubs_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `return_one_stub` | Returns 1; nothing in the asm tells which library it belongs to |

### [stubs_f2.c](stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_frame_wait` | Stores how many vertical blanks each frame waits for |
| `func_001A0990` | Stores a value in a graphics state word |
| `func_001A8A90` | Returns 1 |
| `func_001AC0A0` | Returns 0 |
| `func_001AC0B0` | Empty function |
| `func_001AC0C0` | Empty function |
| `func_001AC0D0` | Empty function |
| `func_001AC0E0` | Empty function |
| `func_001AC0F0` | Empty function |
| `func_001AC140` | Sends the queued sound commands to the driver (calls SdrSendReq) |
| `func_001AC9C0` | Calls func_001AD1B0 and returns its result |
| `func_001AEDF0` | Clears byte 0xD of the options |
| `func_001AF180` | Empty function |
| `func_001B0420` | Returns byte 0xB of the options |
| `func_001B3450` | Empty function |
| `func_001B3800` | Empty function |
| `func_001B3810` | Empty function |
| `func_001B3820` | Returns 0 |
| `func_001B7A80` | Empty function |
| `func_001B98E0` | Calls File 2's stop_stream_channel with the same arguments |
| `func_001BA950` | Empty function |
| `func_001BBD90` | Returns a boot state byte |
| `func_001BC1A0` | Calls reset_data_check_state |
| `func_001BC6C0` | Runs one step of the boot sequence |
| `func_001BFBE0` | Empty function |
| `get_options_menu_text` | Returns the current language's entry of gOptionsMenuTexts |
| `get_button_action_names` | Returns the current language's list of the controller settings' action names (appeal shift, reload, move/select ...) (read from the disc) |
| `get_button_layout_lists` | Returns the current language's list of six lists of three button actions in different orders (read from the disc) |
| `get_brightness_screen_text` | Returns the current language's entry of gBrightnessScreenTexts |
| `get_screen_adjust_text` | Returns the current language's entry of gScreenAdjustTexts |
| `get_sound_settings_text` | Returns the current language's entry of gSoundSettingsTexts |
| `get_save_load_settings_text` | Returns the current language's entry of gSaveLoadSettingsTexts |
| `get_hdd_settings_text` | Returns the current language's entry of gHddSettingsTexts |
| `get_costume_names` | Returns the current language's list of NORMAL, TYPE-B ... TYPE-F (read from the disc) |
| `get_character_profile_text` | Returns the current language's list of a character's profile (name, job, age, height and weight) (read from the disc) |
| `get_difficulty_names` | Returns the difficulty names in the current language (the save summary shows the saved one) |
| `get_extra_rule_names` | Returns the extra rule names (default, no partner, infinity, nightmare) in the current language |
| `func_001C1D40` | Returns the current language's entry of gQuitConfirmTexts |
| `get_button_hint_text` | Returns the current language's entry of gButtonHintTexts |
| `get_in_game_options_text` | Returns the current language's entry of gInGameOptionsTexts |
| `func_001C1DA0` | Returns the current language's entry of gSaveConfirmTexts |
| `get_achievement_list_text` | Returns the current language's list of achieved items and obtained SP items, CHARACTER, DIFFICULTY, PLAY TIME (read from the disc) |
| `get_character_log_basic_text` | Returns the current language's list of basic data: play time, result points, moved distance, survival rate (read from the disc) |
| `get_character_log_scenario_text` | Returns the current language's entry of gCharacterLogScenarioTexts |
| `get_character_log_battle_text` | Returns the current language's entry of gCharacterLogBattleTexts |
| `get_character_log_achievement_text` | Returns the current language's entry of gCharacterLogAchievementTexts |
| `get_character_log_sp_item_text` | Returns the current language's entry of gCharacterLogSpItemTexts |
| `get_character_log_menu_text` | Returns the current language's entry of gCharacterLogMenuTexts |
| `get_character_log_tab_text` | Returns the current language's list of tab names: basic, battle and cooperation, scenario (read from the disc) |
| `get_violence_warning_text` | Returns the current language's list of 'this game contains violent scenes and grotesque expressions' (read from the disc) |
| `func_001C50A0` | Returns 0 |
| `func_001CCB60` | Empty function |
| `func_001CCB70` | Empty function |
| `CngExitSession` | Empty function |
| `func_001D30E0` | Empty function |

Made by `tools/signs.py`.
