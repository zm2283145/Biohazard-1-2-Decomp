# Starting up

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **starting up**

**This folder:** Starting the game, the options and running each frame.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [boot.c](boot.c)

| Function | What it does |
|---|---|
| `init_boot_graphics_and_image` | Resets the graphics hardware, clears video memory and draws the boot image with its palette |

### [boot_f2.c](boot_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_001BBFB0` | Draws the boot notice of the screen D_00313884 names: its picture and, for screen 3, its lines of text centred on the screen |
| `clear_setup_steps` | Clears the setup screens' step and timers: this file's own copy of clear_four_option_pairs |
| `boot_sequence_step` | the language and the refresh rate are asked for first, and a button skips a notice |

### [bootinit.c](bootinit.c)

| Function | What it does |
|---|---|
| `init_cached_render_mode` | Default render state: fog from 500 to 10000 etc |
| `set_background_colour` | Takes background colour preset i, keeps it, and sets the render state's clear colour to it at full alpha |
| `lz_decompress_halfwords` | Unpacks a stream of 16-bit words: flag bits choose between copying a word, repeating earlier output at an offset, or writing zeros; a zero offset with a zero ... |
| `normalize_asset_key_range` | Texture ids 0x2100-0x23FF are per player (0x30 each) and map to 0x1800 + 0x80 per player |
| `rescache_lookup_current` | Returns the texture handle cached under this id, or 0 when none is loaded |
| `find_asset_handle_at_offset` | The loaded texture numbered n from the texture base, or 0 |
| `rescache_lookup_by_index_array` | Returns the cached texture handle for entry n (0 to 5) of an id array, or 0 when the entry is -1 or not loaded |
| `rescache_find_free_slot` | Returns the first unused slot of the 256-slot texture cache, or NULL when it is full |
| `resource_release_low_high_handles` | Releases the texture (low half) and palette (high half) of a combined handle |
| `rescache_decref_and_free` | Drops one reference to a cached texture and, at zero, releases it and clears its slot |
| `func_001CFC50` | Frees every texture slot but the first, and forgets the texture id base |
| `rescache_find_by_id_incref` | Finds the cached texture with this id and takes another reference to it; NULL when it is not loaded |
| `rescache_alloc_load_variantA` | Creates a texture from a TIM2 picture in memory, records its id and size in a free cache slot and returns the slot; NULL when the cache is full or the load ... |
| `rescache_alloc_load_variantB` | The same as rescache_alloc_load_variantA with flCreateTextureFromBMP_mem making the texture |
| `load_demo_common_texture` | File 2 loads only the archive's last entry |
| `reset_front_end_graphics` | Resets the graphics and render state, starts the letterbox and fade tasks, loads the common sound bank and picks font 6, ready for the front end |
| `load_demo_shared_textures` | The demo screens' shared textures: three pictures in demo_com.tex |
| `PatchLoadinDNAS_Init` | Resets the step counters of the DNAS data loading |
| `func_001D99C0` | Runs one step of loading the DNAS data block and returns the status once it has finished |
| `release_assets_by_key_range` | Releases textures first..first+n-1 |
| `rescache2_release_by_handle` | Releases the cached texture slot (1..255) holding handle |
| `release_asset_key_range_from_pair_table` | Releases the textures of entry n of the table at D_00218DA0 |
| `release_common_ui_keys` | The logos' textures |
| `func_001BB200` | Boot task end |
| `load_demo_common_textures` | The title's textures (six pictures in demo_com.tex), their handles to tex[] |
| `release_common_ui_keys_1_to_6` | Releases the common interface assets registered under keys 1 to 6 (1 to 15 in File 2) and compacts memory |
| `release_selection_textures` | Frees the n textures loaded from select.tex |
| `set_current_asset_registry_key` | Sets the base key that new assets are registered under |
| `load_selection_textures_key_4200` | Loads select.tex (LZ packed) and registers n of its pictures, at the given offsets, as textures 0x4200 + i; their handles go to tex |
| `load_item_message_event_list` | Loads the event list to addr |
| `load_special_item_message_table` | Loads the two boot files into buf and keeps the address |
| `load_item_message_text_table` | Loads the item message text file into buf and remembers where it is |
| `rescache_alloc_load_type4` | A movie texture (w x h, from SUBMAIN's func_0034A380) as texture id |
| `load_texture_file_by_id` | Loads a texture file as texture id (-1: the current base id) and returns its handle; when it's loaded already it only gets another reference |
| `build_numbered_asset_name` | Builds the file name of a numbered asset (kind and prefix given) in a shared text buffer and returns it |
| `build_numbered_asset_name_sub` | Builds the file name of a numbered asset with a sub-index; bit 15 of the number selects a variant |
| `build_room_texture_file_name` | Builds the file name of the room's texture list (ST\R%03d\R%03d%02d%02d) |
| `build_room_asset_name` | Builds the file name for a room and a 16-bit number split into its two bytes |
| `func_001D0880` | Builds the file name of asset n of the given kind in a shared text buffer and returns it |
| `func_001D08F0` | Builds the file name of asset n of the given kind, with another format, in a shared text buffer and returns it |
| `build_texture_file_name` |  |
| `classify_asset_extension` | Movie textures: 0x40 for MOVIE64.TM2, 0x80 for MOVIE128.TM2, else -1 |
| `load_texture_list_file` | Loads the textures a list file names (one per line, from build_texture_file_name(id, arg)) as ids id, id + 1, ...; movie textures become placeholders |
| `load_effect_texture_list` | The room's textures (only with loose files; the release has them in its models) |
| `load_effect_texture_list_2` | Loads the current scenario's texture list under key 0x2400 when no skip flag is set |
| `load_default_texture_list_at_key_2500` | Loads texture list 0 under key 0x2500 |
| `load_cutscene_texture_list_key_3000` | Loads texture list n under key 0x3000 plus n times 8 when no skip flag is set |
| `register_texture_bytes` | Registers the TIM2 picture at tim as texture id (-1: the current base), or adds a reference when it is loaded |
| `get_current_asset_registry_key` | Returns the base key that new assets are registered under |

### [bootinit_f2.c](bootinit_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_001D4060` | Builds the file name of asset n of the given kind, in File 2's format, in a shared text buffer and returns it |
| `func_001D40D0` | Builds the file name of asset n of the given kind, in File 2's second format, in a shared text buffer and returns it |
| `load_event_list_to_addr` | Loads the event list to addr |
| `load_event_list` | Loads the event list to addr |

### [boottask.c](boottask.c)

| Function | What it does |
|---|---|
| `run_boot_task` | The task's function: the set-up on the first frame, then the boot sequence |
| `init_boot_task` | Loads SUBMAIN.BIN (overlay 0) and starts the memory card, the text and the common sounds; File 1 also starts the vibration task |
| `func_001BAE50` | Runs a step of loading the DNAS patch until it answers, and keeps the answer |
| `load_dnas_overlay_and_reset_patch` | Loads overlay 4 and resets the DNAS patch loading |
| `init_transition_frontend` | Starts the front end and loads the demo's shared textures |
| `run_boot_sequence` | The boot sequence: controllers, memory card, hard disk, then the logos, then the title (DEMO.BIN) |
| `run_boot_step` | Runs the boot sequence for the task |

### [character_motion_refs_f1.c](character_motion_refs_f1.c)

**File 1 only.**

### [empty_script.c](empty_script.c)

### [enemy_choices_f1.c](enemy_choices_f1.c)

**File 1 only.**

### [enemy_choices_f2.c](enemy_choices_f2.c)

**File 2 only.**

### [enemy_shape_lists_f1.c](enemy_shape_lists_f1.c)

**File 1 only.**

### [enemy_shape_lists_f2.c](enemy_shape_lists_f2.c)

**File 2 only.**

### [engine_const_tables_f1.c](engine_const_tables_f1.c)

**File 1 only.**

### [engine_const_tables_f2.c](engine_const_tables_f2.c)

**File 2 only.**

### [engine_param_tables_f1.c](engine_param_tables_f1.c)

**File 1 only.**

### [engine_param_tables_f2.c](engine_param_tables_f2.c)

**File 2 only.**

### [engine_small_tables_f1.c](engine_small_tables_f1.c)

**File 1 only.**

### [engine_small_tables_f2.c](engine_small_tables_f2.c)

**File 2 only.**

### [engine_table_data_f1.c](engine_table_data_f1.c)

**File 1 only.**

### [engine_table_data_f2.c](engine_table_data_f2.c)

**File 2 only.**

### [face_links_f1.c](face_links_f1.c)

**File 1 only.**

### [frame.c](frame.c)

| Function | What it does |
|---|---|
| `run_system_frame_step` | The per-frame system step: on the first call it sets the system up, after that it runs once a frame |
| `end_movie_playback` | Ends movie playback: finishes Sofdec and stops the file system's threads if they are up |
| `service_adx_vblank` | Runs the ADX sound manager's vertical blank work when it is active |
| `flmwFlip` | Waits for the screen's vertical blank and swaps the displayed frame |
| `tick_sync_counter` | Asks for the display swap, or, while the delay runs, counts that down instead (File 2: not_sorted_yet/own1_f2.c) |
| `constant_zero_leaf_1AF5C0` | Returns 0 |
| `get_frame_seconds` | Seconds the last frame took (always 0 in this build) |
| `disabled_positioned_debug_text_sink` | A printf-style stub: returns 1 and prints nothing |
| `Frame_RunSystemFrames` | Run `frames` frames of system work |
| `draw_frame` | Draws one frame: sets the render state, sends the draw lists, draws the screen effects and ends the frame |
| `service_after_frame` | After the frame is sent |
| `flFlip` | One frame: finish the game's work on it, wait for the last one to be drawn and flipped, then send it |
| `read_vblank_counter` | Returns the number of vertical blanks counted so far |
| `func_001B97C0` | Empty function |
| `func_001B28C0` | Empty function |
| `flPS2DrawPreparation` | Start the next frame: clear it (a full-screen sprite in the clear colour) and set the GS state |
| `bind_render_resource_in_arrays` | Binds texture tex to entry i of render resource list n |
| `set_debug_font_cell_width_and_height` | Sets the cell width and height of the debug text, once its font exists |
| `set_debug_text_color` | The clear colour from an RGBA word (halved channels, red and blue swapped), when D_003065E4 is set |
| `set_debug_text_cursor` | Sets the position of the debug text cursor, once its font exists |
| `format_debug_text` | printf to the screen's debug text (draw_debug_text) |
| `draw_unit_axes` | Draws the three axes of model matrix m, scale long, in red, green and blue |
| `draw_actor_node_axes` | Runs draw_unit_axes with 20.0f on each of the model's entries |
| `draw_debug_text_colored` | printf at (x, y) in color, in the debug text's 8x12 font (then back to 8x8 and white) |
| `printf_at_in_color` | printf at (x, y) in color in font size `size` (then back to 8x8 and white) |
| `draw_debug_text_at_cursor` | printf at (x, y) in the 8x12 font, white |

### [g_mutant_motions.c](g_mutant_motions.c)

### [gamedata.c](gamedata.c)

| Function | What it does |
|---|---|
| `reset_packet_groups_in_use` | Marks all 700 entries of the list of packet groups in use as free |
| `reset_memory_handles_in_use` | Marks all 64 entries of the list of memory handles in use as free |
| `clear_640_motion_store` | Clears one of the six 0x640-motion stores |
| `clear_motion_set` | Clears one motion set |
| `clear_500_motion_store` | Clears one of the six 500-motion stores |
| `zero_motion_stores_reset_id_map` | Clears every character and scene motion store and resets the id map that says which motion each slot holds |
| `func_001B0230` | Rebuilds the stack of 0x480 free 0x190-byte blocks that the game's systems borrow from |
| `take_node_block` | A free 0x190-byte block from the stack (NULL: none left) |
| `func_001B02B0` | Clears the 600 materials and marks them free |
| `take_material_slot` | Takes the first free material (of 600) and returns its id; 0 when none is free |
| `release_scene_subsystems` | Resets the sound, options, textures, fades and the rest of the shell's own state |
| `clr_shell_work` | Clears the game's work when leaving it: the overlays' own (when overlay 2 or 3 is loaded, is_overlay_loaded), textures, packet groups and memory handles, then ... |
| `clear_two_scene_state_blocks` | Clears the game's state (gGame) and the block at D_0048AC10 |
| `clear_session_byte_3243CD` | Clears the settings byte at offset 0xD |
| `func_001B69A0` | Left empty in the release (it took arguments) |
| `set_session_byte_3243CD` | Sets the settings byte at offset 0xD |
| `func_001CF590` | Left empty in the release |
| `func_001CF5A0` | Draws with the movie picture's texture from here on and notes its handle in p[1] |
| `clear_scene_resource_trackers` | Forgets which resource each scene slot holds |
| `clear_resource_selectors_reset_ids` | Clears the motion and scene resource selectors and resets their id arrays |
| `release_cached_models` | Frees every packet group in use and resets the materials, the block stack and the model part buffers |
| `release_all_motion_cache_tokens` | Frees every memory handle in use |
| `add_packet_group_in_use` | Notes a packet group as in use, in the first free entry |
| `remove_packet_group_in_use` | Takes a packet group off the list of those in use |
| `add_memory_handle_in_use` | Notes a memory handle as in use, in the first free entry |
| `remove_memory_handle_in_use` | Takes a memory handle off the list of those in use |
| `is_block_free` | Tells whether a block is already on the stack of free blocks |
| `return_node_block` | Gives a block back to the pool |
| `recycle_model_node_arrays` | Gives a model's node blocks back to the block pool and clears the model's pointers to them |
| `release_model_materials` | Frees the materials a model owns |
| `clear_model_part_span` | Clears the span of 0x98-byte model parts that starts at this buffer |
| `release_scene_caches_variant` | Clears the game's work as clr_shell_work does, but keeps the session's options (no start_session_options) |
| `return_to_front_end` | Ends a game: stops sound and effects, clears the tasks and the game's work |
| `destroy_model_nodes_and_parts` | Frees a model's part groups, materials, node blocks, motion handle and part span |
| `release_model_parts_and_motion` | Releases a model's part groups, materials and motion handle, keeping its part buffer and node blocks |
| `release_model_storage_by_status` | Releases a model's parts: their groups only when no scenario model shares them (returned: 1 when one does, or when there are no parts) |
| `release_model_and_node_ownership` | Frees a model's parts and node blocks, and its materials unless a scenario model shares its groups |
| `release_model_alt_status_gate` | As release_model_and_node_ownership, asking scenario_model_shares_part_group_twin whether a scenario model shares the part groups |
| `release_model_parts_keep_motion` | Releases a model's parts and materials and leaves its motion handle and node blocks alone |
| `release_active_model_record` | What a character holds: frees its model when there's one |
| `release_motion_token_halfword_range` | Frees anims first..first+n-1 |
| `release_char_motion_record` | A motion set, let go: its 2000 anims freed and its table cleared |
| `release_500_motion_tokens` | The whole motion list of a set: 500 entries |
| `func_001B1A60` | Lets go of the three sets (D_004BBA40, D_004B9AF0, D_004B7BA0) and the eight characters' |
| `release_global_motion_stores` | Lets go of the three sets (D_004BBA40, D_004B9AF0, D_004B7BA0) |
| `func_001B1B20` | Lets go of character i's motion set |
| `release_char_motion_stores` | Releases the motion records of the eight character slots |
| `release_extra_motion_stores` | Releases the motion records of the ten extra motion slots |
| `release_motion_store_pairs` | Drops the roster motion sets: a set whose motions nobody on the roster uses is freed, else only cleared |
| `release_scene_motion_resources` | When the game state's unk28 is set: frees the motion of each of 16 entries of 0x11A0 bytes and the three roster motion tables |
| `release_all_motion_handles` | Frees the 0x640 motions of an animation list |
| `func_001B1960` | Frees one end of a motion set: mode 1 the motions marked 0x8000 stay and the anims at the end go; any other mode drops the marked ones and the anims from 5 |
| `release_char_motion_subranges` | Clears the index and animation entries that one motion family (mode) uses in a motion set |
| `release_motion_resource_family` | Releases one motion family's entries in the player's and the shared motion set |
| `release_motion_family0` | Releases motion family 0 and clears its flag |
| `release_motion_families_one_and_two` | Releases motion family 1 (File 2 has no family 2) |
| `release_all_char_motion_families` | Releases every motion family and the eight characters' motion sets, and clears the two shared sets' counts |
| `load_model_materials` | The model's materials, each given a material id; their textures by the model's own texture list (tex) or by number from the texture base (gAssetKeyBase), else ... |
| `load_model_parts` | The model's parts: their materials (state commands 0x3A on), lighting blocks and packets |
| `write_part_render_commands` | A part's render block (a mesh's 0x48 bytes, plAMOGetModelAttribute) as drawing state commands |

### [gameinit.c](gameinit.c)

| Function | What it does |
|---|---|
| `clear_heap_checkpoints` | Clears the table of heap checkpoints and its two counters |
| `clear_session_settings` | Clears the session settings and the heap checkpoints |
| `push_front_arena_checkpoint` | Records a heap position in the first free of eight checkpoint slots (hangs when all are used) |
| `alloc_front_arena_bytes` | Take memory under the innermost mark |
| `pop_front_arena_checkpoint` | Gives back everything taken since a mark (and the marks inside it) |
| `empty_leaf_1AF900_preserving_v0` | Empty function |
| `initialize_small_unaligned_bump_arena` | Sets up the small bump allocator over the given memory range |
| `alloc_small_arena_bytes` | Takes size bytes from the small bump allocator and returns their address, or 0 when it is full |
| `func_001AFB80` | Fills a table with 0xFF bytes |
| `func_001A85B0` | Returns 1 |
| `PatchInitCS` |  |
| `init_new_game_state` | Clears the game state and sets the starting flags of a new game |
| `allocate_game_system_memory` | Memory for the game's systems: a 5.75 MiB block from the heap, split into named areas |

### [gamestart.c](gamestart.c)

| Function | What it does |
|---|---|
| `init_movie_player` | Sets up the movie player (display timing and refresh rate) and clears its work area |
| `Loading_Request` | Empty function |
| `reset_resource_table` | Clears the resource table, resets the asset registry key and sets the load buffer pointers |
| `clear_frame_callbacks` | clear_frame_callbacks: clear effect work |
| `poll_cd_clock` | Read the clock every 20 calls |
| `seed_random_numbers` | Seeds the game's and the sound's random number generators from the clock's seconds |
| `SchedulerInit` | Clears the task control blocks |
| `reset_game_start_state` | Resets the game's per-start state: audio, options, per-frame callbacks, resources, timers and tasks |
| `func_001B6E70` | Sets the default value of the display setting at D_0023BB50 |
| `alloc_font_texture_resource` | Reserves 0x2000 bytes of GS memory for the font's glyphs |
| `func_001B28B0` | Empty function |
| `func_001B28A0` | Empty function |
| `clear_fullscreen_fade` | Clears the pause menu's work area |
| `clear_fade_work` | Clears the work area of the snapshot module and the pause menu |
| `start_boot_systems` | Starts the game's systems at boot: audio, disc error handling, resources, fonts and the pause work |
| `load_font_file` | Reads font file n (the top bit is dropped) into the work area, makes it the font and resets the text settings |

### [gamework.c](gamework.c)

| Function | What it does |
|---|---|
| `initialize_model_part_record_arena` | Takes the game's work memory (again), with room for count entries |
| `record_pool_reserve` |  |
| `clear_two_shared_motion_bank_cursors` | Resets the two shared motion bank cursors to zero |
| `func_001B1D30` | (empty) |
| `reload_motion_banks_on_room_change` | The scenario's player motions, when they differ from the ones loaded |
| `trim_model_part_arena_tail` | Gives back every part buffer after the last one still owned |
| `EnemyType_SharesModels` | Whether enemy type `type` shares its models (its bit in D_006D6150), as 0 or 1 |
| `func_001B1E70` | The enemy kinds (and their models) the room's enemy sets have now, for the two enemy groups: the lists before are kept in prev\*, and D_0023BD84/5 say the ... |
| `test_scene_record_in_active_group` | Whether an enemy set of a group's type is in the same area (by the group's table) as us |
| `clear_model_part_arena` | Gives the game's work memory back, when it is taken |

### [main.c](main.c)

| Function | What it does |
|---|---|
| `main` | Sets the system up, then runs one frame step after another; while online it checks the connection every 32 frames |

### [misc2.c](misc2.c)

| Function | What it does |
|---|---|
| `begin_render_pass_once` | Starts a render pass unless one is already open |
| `end_render_pass` | Ends rendering when a render pass is open and counts it down |
| `flBeginRender` | Marks the start of a render pass |
| `flEndRender` | Marks the end of a render pass |
| `disabled_feature_query_zero` | Returns 0 |
| `service_sound_bank_queue` | Runs the sound bank loading steps for this frame |
| `flSetRenderState` | Sets render state cmd to the given value |
| `set_blend_mode` | Sets how drawing blends with the picture: source factor a, destination factor b; the options keep both |
| `func_001CF550` | Decodes the next movie picture through whichever movie player is active |
| `update_all_controllers` | Updates the player and menu controllers for this frame, including the repeat of held menu directions |

### [options.c](options.c)

| Function | What it does |
|---|---|
| `clamp_saved_options` | Puts each saved option back in range: an invalid button layout, sound or vibration flag, volume, screen offset or brightness is reset |
| `reset_saved_settings` | Resets the settings block that the save keeps to its defaults |
| `func_001B6970` | Empty function |
| `func_001B6990` |  |
| `store_screen_adjust` | Stores two display values, the second with its lowest bit cleared |
| `set_screen_adjust` | Stores two GS words |
| `set_sound_effect_volume` | Sound effect master volume (ch -1) or one channel's; volume 0 mutes everything |
| `queue_sdr_toggle_command_42` | Sets the sound driver's output mode: stereo when mono is 0, mono otherwise |
| `forward_stream_parameter_and_return_zero` | Passes the mono switch (1 mono, 0 stereo) on to the music stream library; returns 0 |
| `apply_stereo_mono_option` | Applies the stereo or mono option to the sound driver and to the music streams |
| `set_stream_channel_max_level` | Sets the output volume of music stream channel n from the volume table and lowers its current level to the new maximum when it is above it |
| `apply_se_volume` |  |
| `apply_bgm_volume` | BGM volume (0-7); File 2 sets the streams' volume here |
| `apply_saved_effect_gain` | Sets the sound effects' master gain from the saved effect volume and clears the room sound records |
| `clear_all_four_room_sound_work_records` | Clears the four room sound records |
| `start_session_options` | in the language of the setup screen, else English |
| `apply_saved_options` | Takes the saved options into the running ones and applies the screen position and volumes |
| `stop_three_stream_channels` | Stop streams that are playing |
| `init_audio_streams` | Sets up the three ADX audio streams and their buffers; stops them and returns -1 when they were already set up |
| `pause_ADXT_channel` | Pauses stream n |
| `stop_stream_channel` | Stops music stream channel n and clears its paused flag |
| `stop_stream_channel_after_backend_noop` | Lets go of stream n |
| `set_stream_channel_level` | Sets stream n's volume now (vol 0-127, scaled by its set volume), stopping any fade |
| `arm_stream_start_wait` | The next start of stream n waits for release_stream_start_wait |
| `release_stream_start_wait` | Lets stream n play, at its set volume |
| `prepare_stream_channel_afs_start` | Starts an ADX file on stream n, paused until conditionally_release_stream_start_wait: by name from partition 3, or (byId) file `file` of partition ptid (0 if ... |
| `query_stream_channel_start_ready` | Whether stream n is ready to start (1 when there's nothing to wait for) |
| `conditionally_release_stream_start_wait` | Starts stream n playing |
| `select_stream_backend_afs_entry_by_name` | Queues the AFS file name on ADXT slot (partition 3) unless sound is off (disabled_feature_query_zero(14)) |
| `configure_stream_channel_level_ramp` | Fades stream n's volume to limit (at most its set volume) over the given frames |
| `test_stream_channel_ramp_nonzero` | Whether stream n is fading |
| `get_session_mode_byte` | Returns the session mode that the options hold |
| `is_session_submode_1_or_2` | 1 when Options.unk3B is 1 or 2 |
| `is_session_offline` | Whether the session mode is 0 |
| `is_locally_controlled_actor` | Whether player o is played here: offline the first (the others are partners), online ours |
| `is_secondary_actor_in_mode_zero` | Whether o (type 0) is a character other than the first while offline |
| `run_pending_player_resets` | The players whose reset is pending: offline all of them, online ours |
| `func_001AF000` | Sends a message to the others (offline: to the partners' code) |
| `announce_own_player_left_room` | Tells the other consoles that this console's player is leaving its room, through the overlay for the session mode (offline: the single-player handler, which ... |
| `is_session_up` | The session is up (always, outside the network modes) |
| `is_player_in_session` | Player i is in the session |
| `get_first_room_owner` | Which player is in room (-1: nobody; outside the network modes, us when it's ours) |
| `route_session_op_8101D0_or_811BB0` | Hands a call to the loaded game mode's overlay |
| `route_session_op_810200_or_811DE0` | Once a frame: the game mode overlay's work |
| `route_session_op_810840_or_812920` | Once a frame, after the game's work: the game mode overlay's |
| `invoke_overlay_810F40_in_mode1` | Calls the overlay's entry at 0x820F30 when the session mode is 1 |
| `route_session_op_two_zero_args` | A player is in the room now |
| `route_session_op_810AC0_or_812B80` | Calls the overlay entry for the session mode (0: 0x820AA0, 1: 0x8229C0); modes 2 and 3 do nothing |
| `route_session_pair_op` | Hands two numbers to the overlay for the session mode; modes 2 and 3 do nothing |
| `unpause_three_nonnull_stream_channels` | Unpauses the three ADXT streams that are open |
| `service_stream_volume_ramps` | Volume fades of the three ADX streams, once a frame |
| `random_number` | Random numbers: 0 the game seed as is, 1 and 3 the next number from each generator (x \* 176 mod 65363), 2 a byte the game keeps |
| `query_stream_channel` | What stream n is doing: 0 its ADXT status, 1 its volume, 2 / 3 two more of its handle's, 4 whether it's in use |
| `request_stream_or_prior_transition` | Plays music `bgm` on stream n; if it's already playing (paused), fades it back in |
| `start_ADXT_archive_member` | Starts file `fid` of partition ptid (0 if negative) on stream n at its set volume |
| `start_named_AFS_member` | Starts stream n on file name from the voice archive's partition 3, paused (nothing for stream 0 while slot 10 is playing, or any while slot 14 is) |
| `request_actor_voice_stream` | Says voice clip id for o on stream 2 (its character's archive, 5 for any but players), at the volume its distance gives (table 1); -1 if there's none or the ... |
| `clear_voice_archive_slot_bytes` | Clears the five bytes that say which voice archives are loaded |
| `start_owned_e3_mix_adx_on_channel_zero` | Starts the stream for an event on the BGM stream (paused until it is ready) |
| `load_voice_archive_slot` | Player p's voice archive (the name it builds is left unused) |
| `set_object_pad` | Gives a character its pad |
| `func_001AFBB0` | Each character in the game is handed its pad |
| `compute_placed_sound_volume_pan` | A placed sound's volume (from tbl, one entry per 300 units, eased between) and pan (from where pos is on screen) as the camera hears it: 0 when out of range ... |
| `service_room_sound_spatial` | Runs one positional room sound: plays it and adjusts its volume and pan as the player moves |
| `restore_channel_level_and_unpause` | Resets stream n's volume level and takes it out of the paused state |
| `announce_player_left_room` | Tells the other consoles that a player (0-3) is leaving its room, through the overlay for the session mode (the same message as above, but sent whichever ... |
| `test_first_room_owner_by_session_mode` | Asks the overlay for the session mode whether the player is the first room owner; modes 2 and 3 answer 1 |
| `test_any_room_owner_by_session_mode` | Asks the overlay for the session mode whether the player owns any room; modes 2 and 3 answer 1 |
| `copy_saved_settings` | Copies the settings the save keeps into gSavedOptions |
| `restart_stream_backend` | Restarts stream n's playlist from its files, seamless, at its target volume |

### [room_links_f2.c](room_links_f2.c)

**File 2 only.**

### [roomdata.c](roomdata.c)

| Function | What it does |
|---|---|
| `read_room_rdt` | Reads the current room's RDT file into its buffer and records its size |
| `load_relocate_dispatch_room_sections` | Loads the room's RDT file, turns its section offsets into pointers and runs each section's loader |
| `load_scenario_dm_event_file` | Load the room's dm file (mode 0: to Options.speech, 1: to unk6C + 0x10000); a missing one leaves a zero word |

### [scenario.c](scenario.c)

| Function | What it does |
|---|---|
| `func_001AB970` | Left empty in the release |
| `load_scenario_common_sound_bank_slot1` | The scenario's common sound bank |
| `load_room_lighting` | Loads the room's lighting: its light sets, then its lights |
| `load_scenario_env_archive` | The scenario's environment archive |
| `request_voice_archive_member` |  |
| `load_scenario_movie_archive` | The scenario's movie archive: partition 2, one of five |
| `load_room_script` | The room script, from loose files or (the release) the AFS archives |
| `load_single_player_script` | Offline: the scenario's single-player script |
| `decode_npc_set_file_to_spawns` |  |
| `load_actor_weapon_sound_bank_sync` | The character's weapon sound bank (slot kind + 8) and voice bank (slot kind + 4) |
| `queue_actor_weapon_sound_bank` | The same, loaded at once (enqueue_sound_bank_load) |
| `load_actor_voice_bank_slot4_plus` | Loads the actor's voice sound bank (named by its voice number) into bank slot 4 plus the actor's kind |
| `load_scenario_message_binary` | The room's messages |
| `load_scenario_rtp_route_buffer` | The room's r%02d.rtp |
| `load_scenario_enemy_placement_epp` | The room's enemy placements |
| `load_missing_lobby_textures` | Loads the files gLobbyPictureFiles names into the resource cache (0x4000..) when they aren't there |
| `replace_lobby_room_texture_key` | Loads the lobby picture lobby_r%03d.tm2 of room func_34B0C0(c) into the cache entry after those, replacing what is there |
| `load_lobby_player_textures` | Loads the pictures of up to four entries of gLobbyPlayerPictureFiles listed in list (-1: none) into the entries after that |
| `func_001D5200` | The status screen's textures (the "cockpit") and the room's item pictures |
| `refresh_spk_spm_resource_tables` | Loads the room's sp and spm speech files into their places in gOptions.speech and binds their tables |
| `clear_messages_or_speech` | Marks the messages' second part empty, or with 0 the room's speech |
| `load_named_assets_pair` | Loads two fixed sound banks, into slots 1 and 12 |
| `load_lobby_sound_bank` | Loads the selected lobby sound bank into slot 12, then starts the reverb effect with the 0x2500 setting |

### [sys.c](sys.c)

| Function | What it does |
|---|---|
| `start_embedded_iop_module` | Loads and starts an IOP module held in the boot archive, retrying until the load succeeds, and returns its result |
| `reset_iop_and_init_usb` | Resets the IOP, loads its modules from the boot archive and starts the USB driver |
| `flPS2VramInit` | Clears the video memory block table and the texture block records |
| `system_work_init` | Clears the engine's work area and takes its memory: a 22 MiB heap from malloc, 14 MiB of it managed by the block allocator |
| `flPS2SystemTmpBuffInit` | Allocates the packet buffers: two 512 KiB blocks, one filled while the other is drawn |
| `flPS2SystemTmpBuffFlush` | Points the packet buffer at the one of the current frame and rewinds it |
| `init_iop_and_graphics_hardware` | Resets the IOP, the system work, the GS paths and DMA, notes the ten DMA channels and starts the DMA queue; returns 0 on failure |
| `flInitialize` | Starts the graphics system for a screen of the given size; returns 0 on failure |
| `flInitPhaseStarted` | Marks the start of the loading phase of the graphics system |
| `flInitPhaseFinished` | Marks the end of the loading phase of the graphics system |
| `flSetFPS` | Sets how many v-blanks each frame lasts, from the next frame on |
| `set_clay_buffer_address` | Stores a value in a graphics state word |

### [sys_f2.c](sys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_001A0970` | Marks the end of the loading phase of the graphics system |

### [task.c](task.c)

| Function | What it does |
|---|---|
| `Tsk_Execute` | Starts a task in the given slot, running the function |
| `replace_resident_callback_slot` | Replaces the task in a slot, calling the old one's cleanup first |
| `remove_resident_callback_slot` | Ends the task in a slot, calling its cleanup function, and clears the slot |
| `clear_resident_callback_slots` | Clears slots 0-11, calling the cleanup function of the tasks that are running or waiting |
| `set_callback_slot_cleanup` | Sets the function called when the task in a slot is ended |
| `request_overlays` | Requests the next two overlays to load, unless they are already the current ones |
| `go_to_front_end` | Goes to the front end: its task takes over slot 4 once DEMO is loaded |
| `start_front_end_task` | Goes to the front end as go_to_front_end does, without ending the task that was in slot 4 |
| `go_to_game` | Goes to the game: its task takes over slot 4 once GAME and NETAQ (online) or SINGLE (offline) are loaded |
| `go_to_network_screens` | Goes to the network screens: their task takes over slot 4 once NETWK and NETAQ are loaded |
| `go_to_network_screens_second_task` | Goes to the network screens through their other task, with overlays 3 and 7 |
| `get_callback_scheduler_gate` | Returns the flag that holds back all tasks but those in slots 13-15 |
| `run_frame_tasks` | Once a frame: loads the overlays asked for, then runs the tasks, the per-frame callbacks and the screen fades |
| `func_001B69B0` | Empty function |

### [task_f2.c](task_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_001B7A10` | Replaces the task in slot 4 and requests overlays 3 and 9 |

### [zombie_step_pairs_f2.c](zombie_step_pairs_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
