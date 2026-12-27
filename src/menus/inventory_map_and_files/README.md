# Inventory map and files

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **inventory map and files**

**This folder:** The file, map, message and inventory screens.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cell_kind_and_room_parts_f2.c](cell_kind_and_room_parts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemMenu_GetCellListKind` | Which list of choices a cell of the menu opens: 0 when it is empty, or when its item cannot be used while the character is held |
| `list_room_map_parts` |  |

### [file_reader_page_f2.c](file_reader_page_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FileReader_DrawTextPageF2` | Draws the open file's text page: the title, the page counter, then the page body with its line breaks and the &lt;c0> and &lt;c1> colour tags, and the arrows for the ... |

### [file_screen_pages_f2.c](file_screen_pages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_file_reader_page` | Draws the file reader page: the frame, then the open file's icon and text (page 3), or else up to six file titles taken from the scenario's document pack (the ... |
| `Inventory_DrawVirusPercent` | Draws the item message background (unless D_00723F95 is set), then the local player's virus percentage as sprite digits, unless the player's flag 0x1000 is set ... |
| `draw_special_item_list_page` | Draws the file list page: the frame, then either the chosen entry's name and description or up to six names of the list from the scroll position, with the ... |

### [files_and_map.c](files_and_map.c)

| Function | What it does |
|---|---|
| `on_text_window_ended` | An empty hook the original calls when a text window ends (clear_text_window and the message subtitle code call it) |
| `load_files_screen_data` | Loads the files screen's background (once, into VRAM) and the room's file texts after it, past the map in the map buffer: where they are, or 0 |
| `Map_LoadFile` | Loads the room's map file into buf: its size, or 0 if it is missing or over 0x78000 bytes |
| `open_map_view` | Opens the map: loads its file (once per room), reads its header, and sets up the floors with the one we are on shown |
| `initialize_map_texture_three_palettes` | Sets the map module up from the opened map: its tables, its palettes (the second colour lit in the two other copies) and its two draw packets after them in p |
| `list_room_map_parts` | The map parts (byte 1 of each) of the floor room is on that belong to this scenario's variant of it, for the rooms with such parts |
| `copy_up_to_sixteen_map_view_identifier` | The floors' levels, at most 16 |
| `read_selected_map_view_float_scale` | Floor n's scale |
| `append_map_psm4_texture_upload_reference` | And its texture |
| `append_map_tile_sprite_packet_from_cached_uv_and_draw_state_candidate` | Appends one textured map tile sprite packet scaled to the screen width from the map draw state's cached UVs, palette and RGBA, and returns the next free packet ... |
| `set_files_background_draw_list` | Remembers where the files screen background's draw list starts (0x50 bytes into the background) |
| `find_npc_model_name_index` | The index of id in D_00358F00; -1 when it is not there |
| `reload_map_if_loaded` | Reloads the map, when there is one |
| `String_CopyInverted` | Copies src to dst with every byte inverted (at most its length), then a 0 |
| `load_loading_message` | Points the load message area (D_0023BFC8) at the room's dlmsg%03d.dat (1 to 0x2000 bytes, from the disc or the scenario archive) in mode 0, or at the room's ... |
| `clear_text_window` | Clears the text window |
| `copy_controller_to_menu_input` | copy_controller_to_menu_input: copy controller to menu state |
| `reset_ui_state_for_previous_subpage` | In modes 0 to 2 (D_00723F9F): clears the first four bytes and byte 0x33B4 of the menu state (D_00720BE0) |
| `func_006AC490` | Whether a menu page is open: never while gGame.unk63 is 0, and the page with state 2 only when gGame.unk1E is set |
| `Menu_IsOptionsPageOpen` | Whether the options screen is the open menu page |
| `hide_virus_meter` | Hides the virus meter: unregisters its draw callback and clears its two state flags |
| `update_virus_meter` | Each frame: shows the virus meter when the virus percent reaches 95 or one of the marks of D_006FFCB0 (when nothing holds the virus back), and hides it again ... |
| `close_status_menu` | Closes the open item menu page: frees the picked-up item, clears the screen flag and resets the shared menu state |
| `get_item_cell_text` | fill_item_cell_text into D_007205E0; returns that buffer's part at 0x54 |
| `count_row_entries_in_use` | How many of row n's first four entries of D_006FFC30 are in use (not -1) |
| `start_item_selection` | Clears D_00720B98 and sets D_00720B81 |
| `selected_cell_differs` | Whether D_00720B84's record differs from (a, b, c): its bytes 0 and 1 and its word at 2 |
| `draw_held_item_marker` | Draws a 40 by 16 sprite at the position the table gives for entry n |
| `format_selected_item_text` | The text for D_0023BFBC's selectedRecord (formatted from its string at 8, or D_0070DDE8 when there is none) in D_007204E0; clears unk3073 |
| `count_found_files` | Counts how many of the room's files the player has found: the first byte of the file texts (D_0023BFB4) is the number of files, and the count of that many ... |
| `draw_menu_backdrop` | Draws the menu backdrop: a full-screen colour and the scrolling background, then queues the Loading request, each with its render states |

### [files_and_map_f2.c](files_and_map_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `prepare_message_demo_stream_f2` | Starts the stream channel for the scene named by the current scenario and scene key, when it has a sound file |
| `Enemy_RunActionAndRestorePos` | Runs the handler for the enemy's action, sets flag 4 when it has no unk1A8 or no health left, and puts it back where it was this frame after queueing it |
| `Enemy_RunVariantHandler` | Runs the handler for the enemy's variant and, when its health is gone, sends it to action 2 and passes event 2 on |
| `Actor_KillOnEventFlag` | Kills the actor (health 0) when we own its room and the event flag in its byte at 0xBCC is up |
| `func_006B5390` | Empty function |
| `start_files_background` | Clears the 0x594-byte block whose address is in D_0076A70C, remembers it in gFilesBackground and starts init_files_background on the 64-aligned end of the block |
| `scenario_silences_map_close` | Tells whether the current scene is none of 0, 6, 0xA, 0xF, 0x14, 0x1A and 0x28 |
| `map_view_differs_from_current` | Whether map view id is not the current one: 1 for id 0xB in room 0xA, when the view's entry differs from the current one (0x68), or when it has none (0xFF) |
| `is_jim_in_underbelly_room_4` |  |
| `append_item_icon_clut_upload_reference` | Appends upload packets for an item icon's palettes, one 16 by 16 block each, and returns the next packet |
| `append_file_clut_upload_reference` | Appends upload packets for a file's palettes, one 16 by 16 block each, and returns the next packet |
| `append_sprite_blend_state` |  |
| `append_sprite_texture_setup` |  |
| `get_first_screen_pack` | Returns the start of the loaded scenario data: the first of its ten entries |
| `test_room_seen` | Tells whether the map is loaded and has seen the given room |
| `copy_map_room_name` | Copies the name of the scene sound entry whose key matches gOptionsRoom (the second form when D_003065CD is set) into the buffer; an empty name when the table ... |
| `copy_controller_to_menu_input_f2` | Copies the local player's held buttons (or the first player's when the session is not mode 1 or 2) and the current controller state into the menu's input record |
| `func_006BBCB0` | Returns the 16-bit value at offset 6 of the current map view record when its check passes and gOpenMenuPage is 2, otherwise -1 |
| `Char_PlayVoiceStream` | Calls start_object_stream with the D_00740AD0 entry of the actor's character, or with 0xBD when it has an NPC model (0xBC8) other than 0x5B |
| `split_text_at_tag` | Finds the first &lt;xy> tag of the text that equals tag, copies the text after it to out and cuts the text there; out is empty when no tag matches |
| `func_006BDE30` | Clears 0x174 bytes of an object, marks it as in use and sets its id to -1 |
| `item_shows_count` | Whether an inventory entry's detail is shown (File 1's version of the same name, plus item 0x13, which never is, and 0x9B) |
| `draw_menu_border` | Draws four opaque black 16-pixel border rectangles (top, bottom, left, right) around the 640x448 screen |
| `draw_menu_backdrop_and_border` | Runs draw_menu_backdrop, then draws the 16 pixel border of the screen |
| `empty_context_callback` | Empty function |
| `mark_own_items_changed` | Marks the local player's item work: sets bit 0x80 of what it did with items this frame and the byte at 0x491340 |
| `clear_position_records_f2` | Clears a 0x200-byte work area |
| `collect_item_positions` | Collects the positions of the room's flagged items that nobody owns |

### [files_and_map_2.c](files_and_map_2.c)

| Function | What it does |
|---|---|
| `set_item_icon_drawing` | Switches the item icon drawing on (1) or off (0); it stays off when the icon buffer was never allocated |
| `find_npc_floor` | Looks up the floor that shows the NPC's room at its height |
| `find_next_map_view` | Returns the index of the next map view that is set and differs from the current one, or -1 |
| `write_background_scroll_uv` |  |
| `advance_background_scroll` | Scrolls the item message background by 16 and wraps it at 0x200 |
| `build_file_icon_packet` | Builds the packet that uploads a file icon's 128 by 128 texture and draws it; clutIndex picks the palette |
| `write_dma_tag` | Fills in a DMA header for n quadwords: a cnt tag and a DIRECT command |
| `update_files_background_tint` | Sets the tint for the local player's virus level and recolours the palette only when the tint steps changed |
| `reset_files_background_tint` | Sets the background's tint steps and colour for the local player's virus level and restarts the sparks' count |
| `load_door_records` | Loads the scenario's door file (door%03d.dat, by gOptions.scenario) into gOptions.door and makes its offsets pointers |
| `reset_item_screen_marks` | Clears three bytes and three halfwords of the screen state; when `reset` is 0 it first turns byte 0x303B of D_0023BFBC from 3 into 2 and anything else into 0 |
| `show_obtained_file` | Calls func_006AE420 in mode 3 for our player, with the argument in the upper half |
| `end_item_selection` | Ends the inventory screen's selection mode |
| `reset_item_screen_state` | Resets the inventory screen's state and plays a menu sound |
| `draw_local_extra_storage_icon` | Draws the icon of the first extra storage cell when the character is ours and no selection is being made |
| `is_item_page_ready` | Tells whether the inventory screen is in its main mode with all its flags set |
| `is_countable_item` | Whether a content id is one of the numeric ones the detail view takes (ranges and singles) |
| `draw_item_message` | Draws the inventory screen's temporary message and clears it when its time runs out |
| `draw_menu_page_five` | Draws the interface's sprites and solid rectangles from a table and sets the render mode for what follows |
| `draw_item_file_pages` | Draws the inventory page the screen is on and its border rectangles |
| `unregister_menu_draw` | Removes the interface page's draw callback when it is registered and clears the flag |
| `remove_first_position_record_id` | Removes the first position record with the given id from the list of 64 and shifts the rest up |

### [files_and_map_3.c](files_and_map_3.c)

| Function | What it does |
|---|---|
| `project_integer_world_xz` | Turns a world position into the map view's units, from the scale and origin of the map it shows; returns 0 when the map screen is off or that map has no origin |
| `append_sprite_geometry` | Writes the drawing packet of an item message sprite from its geometry and returns the end of the packet |
| `get_or_mark_marker_group` | Finds the index-th marker group |
| `mark_room_seen` |  |
| `draw_message_subtitle` | Draws the current message as subtitles: one or two centred lines at the bottom, the second text in vertical layout on the right, fading out in the last 20 ... |
| `load_storage_cells` | Copies the local player's thirty-two storage items into the panel's cells, with their item information |
| `test_same_content_inventory_pair` | Tells whether the two inventory entries hold the same content in a way that lets them stack or pair up |
| `func_006B4C70` | Draws the bottom info area of the item screen: the picked item's name, the highlighted item's name, count or ammo, the combine or exchange prompt (including ... |
| `count_sprites` | How many sprites there are in the list (it ends with a negative id) |
| `draw_options_screen` | Draws the options screen: the frame, the row labels and each setting's value, the row under the cursor in bright colours |
| `deactivate_type_four_position_records` | Frees every type-four record, then packs the pool so that the used records come first |
| `update_options_screen` | Runs one frame of the options screen: moves between rows, changes the selected setting, resets all settings to their defaults, and handles the quit question ... |
| `update_suspend_screen` | Runs one frame of the suspend question (menu screen 5): asks whether to suspend the game; on yes, saves it to the memory card and marks it suspended, on no, ... |

### [files_and_map_3_port_f2.c](files_and_map_3_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `project_integer_world_xz` |  |
| `append_sprite_geometry` |  |
| `get_or_mark_marker_group` |  |
| `draw_message_subtitle` |  |
| `load_storage_cells` |  |
| `test_same_content_inventory_pair` |  |
| `draw_options_screen` |  |
| `deactivate_type_four_position_records` |  |
| `update_options_screen` |  |
| `SuspendScreen_Run` | Runs one frame of the suspend question (menu screen 5): asks whether to suspend the game; on yes, saves it to the memory card, clears it and closes the menu, ... |

Drafts that do not match the game yet: `mark_room_seen`.

### [files_and_map_4.c](files_and_map_4.c)

| Function | What it does |
|---|---|
| `init_in_game_menu` | Clears a work area and resets the pointers and flags of the first player's state |
| `clear_item_message` | Clears the scene text counter and its first byte |
| `register_menu_draw` | Once: set_item_icon_drawing 1 and the per-frame hook draw_menu_page |
| `draw_ui_sprites` | Draws n sprites in color |
| `run_item_action_handler` | Runs handler i for o; an item event it left (unkD92) is passed on (serialize_actor_state_message_candidate 7) and cleared |
| `mark_own_items_changed` | For our own player: item event 0x80 and D_0048C000 set |
| `clear_position_records` | Clears the pool of 64 position records |
| `set_item_message` | Keeps v (scaled down by gOptions.unkC) and 0x80 bytes of text from src, ending it with 0 |
| `find_room_message_block` | The record of D_0023BFC4's four whose first byte is id; NULL when none (or no records) |
| `decode_message_text_range` | String_CopyInverted with a and the text src[from..to) as a string |
| `set_window_text_jp` | Like set_window_text_en for the Japanese text: the text after the marker line gets a bar in front of it |
| `deactivate_first_position_record` | Clears bit 0x80 of the first of gPositionRecords's 0x40 entries that has it with id in its byte 1 |

### [files_and_map_5.c](files_and_map_5.c)

| Function | What it does |
|---|---|
| `send_item_icon_packets` | Sends the buffered item icon map packet to the drawing hardware and swaps the packet buffers |
| `enqueue_file_icon_packet` | Sends the buffered file icon packet to the drawing hardware and swaps the packet buffers |
| `append_item_icon_sprite` | Appends the draw packet of an item icon: the upload of its texture, then one textured sprite scaled to the screen width and placed from the icon's own position |
| `reset_selected_player_if_unlisted` | Keeps the inventory screen's owner on the selected player, unless the current owner is still one of its four listed players |
| `close_menu_if_not_usable` | Tells whether the selected player's screen must close, and closes it when it must |
| `update_item_page` | Draws the player status screen: rebuilds its list and draws the page the screen is on |
| `move_bounded_byte_cursor` | Moves a menu cursor by the pressed direction (steps of 2 vertically, 1 horizontally) within a limit; returns 1 if it moved |
| `move_item_cursor` | Moves the cursor over the selected player's two-column item grid with the direction buttons, stepping over both halves of a wide slot, and plays the cursor ... |
| `Menu_LoadPlayerItems` |  |

### [files_and_map_6.c](files_and_map_6.c)

| Function | What it does |
|---|---|
| `center_map_view_on_player` | Sets the view's scale from its map and centres it on our player |
| `func_006B6690` | Puts player's place on the view's map in out (x, y); 0 when no map is loaded or the map is not placed |

### [files_and_map_7.c](files_and_map_7.c)

| Function | What it does |
|---|---|
| `get_file_icon_row` | The pixel row y of the file icon's picture |
| `append_file_icon_sprite` | Appends the packets that upload file icon row y and draw it, and marks the icon ready |

### [files_and_map_8.c](files_and_map_8.c)

| Function | What it does |
|---|---|
| `update_special_item_list_page` | Runs one step of the file list page: sets the list up (step 0), waits for its entries (1), moves the selection and scrolls after row 5 (2), and goes back or on ... |

### [files_and_map_9_f1.c](files_and_map_9_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `place_inventory_cursor` | Works out where the item menu's cursor sits on screen for list entry `entry` of player `player` and stores it, with the entry's double-width flag, in one of ... |

### [files_and_map_10_f1.c](files_and_map_10_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_menu_border` | Draws four opaque black 16-pixel border rectangles (top, bottom, left, right) around the 640x448 screen |
| `show_item_use_message` | Shows the local player's character name and an inventory help text (0x13, or 0x16 when the flag is set) as a centred message |

### [files_and_map_11.c](files_and_map_11.c)

| Function | What it does |
|---|---|
| `refresh_player_ui_status_bytes` | Sets a player's pose icon, health level and virus level from the actor's status bits |
| `rebuild_menu_player_list` | Rebuilds the menu's player list: our player first, then the others who are shown, 0xFF for the rest |

### [files_and_map_12_f1.c](files_and_map_12_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `setup_image_packet_buffers` | Lays out the map screen's picture upload buffer from `base`: two GS packet lists (one per display buffer) that upload the picture's colour tables, whose alpha ... |
| `setup_file_image_packet_buffers` | The same for the file screen's picture: its sizes, the halved palette alpha and the two packet lists; returns the first free address after the buffer, aligned ... |
| `project_player_to_map_view` | Puts player's place on the view's map in out (x, y); 0 when no map is loaded or the map is not placed |
| `cycle_ui_subpage` | Steps the current sub-page forward (input 1) or back (input 2) with wrap-around over 0..2: remembers the old page, resets the state of the page it leaves, ... |
| `show_local_player_obtained_item_text` | Shows the "obtained &lt;item>" line, centred, when the item went to the local player |
| `draw_item_atlas_icon` | Draws one icon of the item atlas (five icons per row, 0x30 pixels each) from the icon id, n cells wide, at (x, y); mode 1 draws it fully opaque white, any ... |
| `draw_item_icon_entry` | For an entry in use whose record (the pointer at 0x94) names an icon (its byte 1 is not 0xFF): draws that icon with append_consecutive_item_icon_uploads, or ... |
| `draw_player_item_grid` | Draws a player's panel on the item screen, in panel slot `slot`: the player's name and its pockets, two to a row (a cell flagged 0x80 takes a whole row), ... |
| `draw_item_count_digits` | Draws a row of digit sprites from a zero-terminated string of digit codes, skipping leading zeros; an all-zero string still draws one zero |
| `draw_item_counts` | Draws, for the local player, the item count next to each of its listed slots (and the extra storage slot), marking the slot of the item in hand |
| `draw_item_action_buttons` | Draws the item action popup: a background and a label for each action of the open menu, and a highlight behind the chosen one |
| `draw_inventory_screen` | Draws the whole inventory screen (backdrop pieces, the player tabs and every list) when a player is selected |
| `open_found_file` | Like open_file_by_number, but it counts only the entries whose byte-bank flag is set (the feature 0x5B query always returns 0 here, so that branch is the one ... |
| `open_file_by_number` | Selects entry n of the bank at D_0023BFB4 (each entry holds the offset of the next) and hands its text range to decode_message_text_range; returns 0 when no ... |

### [files_and_map_13_f1.c](files_and_map_13_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `test_room_seen` | Tells whether the map is loaded and has seen the given room |
| `load_item_message_files` | Loads the map display's pictures and message table, with the map definition when which is 1 and the files screen's otherwise; -1 loads again whichever was ... |
| `func_006AB9D0` | Returns the first string of entry n of the special items' message table, stored with every byte inverted, decoded into D_00720770; NULL when the table is not ... |
| `copy_special_item_description` | The same for the entry's second string (at 0x18), decoded into D_00720680 |
| `Char_PlayVoiceStream` | Starts the character's voice stream, picked by its kind |
| `remember_far_player_position` | Records another player's room, position and a 90-frame wait for the map display |
| `func_006AE0F0` | Fills player n's item cells of the item screen from the player's pockets: the first four and, for a player in character 6 (Yoko) who is not us, the extra ones ... |
| `func_006AE3D0` | Clears 0x174 bytes of an object and marks it as in use |
| `func_006AE410` | Returns a counter minus one |
| `func_006AE420` | Opens the status menu in `mode` (the low half of a; the high half is the file to show in mode 3) for `player`: 0 the items, 1 the map (only in scenarios 1, 2, ... |
| `func_006AEE70` | Stores in D_00723F98 the byte at offset 0x10 of the item info for an inventory slot (0 when the slot is empty); base == NULL selects the current inventory's ... |
| `item_shows_count` | Decides from the mode flags and the content id whether an inventory entry's detail is shown: the low ids and a few special ones follow the flags, some id ... |
| `draw_menu_backdrop_and_border` | Draws the interface background and its four 16-pixel border rectangles |
| `empty_context_callback` | (empty) |
| `store_position_record` | Puts a position record into the table of 64 position records: a type 5 record is stored as type 4, a used slot with the same id is replaced, and when the table ... |
| `collect_item_positions` | Calls collect_unowned_flagged_item_positions |

### [files_and_map_15_f1.c](files_and_map_15_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `update_item_prompt` | The item pickup prompt |
| `setup_item_preview_model` | Sets up the model slot that shows an item: its bone matrices, scale, tilt and turn from the item's properties |

### [files_and_map_19_f1.c](files_and_map_19_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_file_text_page` | Draws the open file's text page: the title, the page counter, then the page body with its line breaks and the &lt;c0> and &lt;c1> colour tags, and the arrows for the ... |
| `draw_file_reader_page` | Draws the file reader page: the frame, then the open file's icon and text, or else up to six names from the text bank at D_0023BFB4 with the selection bars on ... |
| `Inventory_DrawVirusPercent` | Draws the selected player's virus percentage as sprite digits, unless the player's flag 0x1000 is set or the item message textures are missing |
| `update_file_reader_page` | Runs one step of the file reader page: sets the list up (step 0), waits for its entries (1), moves the selection and scrolls after row 5 and opens the chosen ... |
| `draw_special_item_list_page` | Draws the file list page: the frame, then either the chosen entry's name and description or up to six names of the list from the scroll position with the ... |

### [files_and_map_21_f1.c](files_and_map_21_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `draw_menu_page_five`, `draw_item_file_pages`, `draw_menu_backdrop`.

### [files_and_map_23_f1.c](files_and_map_23_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `get_item_name_text` | Looks up the name of an item number in the scene or default tables and returns it decoded in a shared buffer |
| `fill_item_cell_text` | Fills an item text record from an item entry: its id, its count or position, its name and its description |
| `show_item_notice_lines` | Builds the notice lines for an item picked up by a player (the player's name and the item's name) and queues them as on-screen messages |

### [files_and_map_26_f2.c](files_and_map_26_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `update_item_prompt` | The item pickup prompt |

### [files_and_map_27_f2.c](files_and_map_27_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_menu_page` | Every frame while the menu is open: draws the backdrop (not on page 5), loads the four textures (resources 0x2600 to 0x2603) and, once all are there, draws the ... |

### [files_and_map_28.c](files_and_map_28.c)

| Function | What it does |
|---|---|
| `U8Val` | Returns v |
| `load_menu_icon_images` | Loads the menu's two icon pictures (D_0070D9E0 for the item icons, D_0070DA10 for the file icons) into the memory at D_00306620 the first time and sets up ... |
| `append_item_icon_clut_upload_reference` | Appends upload packets for an item icon's palettes, one 16 by 16 block each, and returns the next packet |
| `append_file_clut_upload_reference` | Appends upload packets for a file's palettes, one 16 by 16 block each, and returns the next packet |
| `func_006AB010` | Clears a 0x800-byte record and fills it with a snapshot of the three inventory menu data blocks, the first capped at 0x5C0 bytes |
| `func_006AB0C0` | Copies three blocks of inventory menu data from a record into their work areas |
| `set_window_text_en` | Puts the message text into the speaker line |
| `run_item_confirm_screen_a` | Handles the item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on cancel and 1 otherwise |
| `run_item_confirm_screen_b` | Handles the second item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on cancel and 1 otherwise |
| `run_room_item_take_request` | Steps of the item pickup choice that goes through the server: step 0 records the item and sends the request, then waits up to 600 or 1200 frames; step 1 waits ... |
| `find_next_listed_player` | Returns the next player in the menu's player list (forward when button bit 3 is held, else backward, skipping empty entries) after the selected one, or -1 when ... |
| `draw_item_screen_item_model` | When byte 0 of the menu state is 0: picks the record at 0x1CA0 of the menu state (or D_00720B84 when the local player's byte 0x54F is not 9), and if its first ... |

### [files_and_map_port_f2.c](files_and_map_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `on_text_window_ended` |  |
| `Map_LoadFile` |  |
| `open_map_view` | Opens the map when the player looks at it: loads the map file (once per room), reads its header, notes which floors the player may see, and starts on the floor ... |
| `list_room_map_parts` |  |
| `copy_up_to_sixteen_map_view_identifier` |  |
| `read_selected_map_view_float_scale` |  |
| `append_palette_uploads` |  |
| `append_map_psm4_texture_upload_reference` |  |
| `set_files_background_draw_list` |  |
| `find_npc_model_name_index` |  |
| `func_006AB010` |  |
| `reload_map_if_loaded` |  |
| `String_CopyInverted` |  |
| `load_loading_message` |  |
| `clear_text_window` |  |
| `copy_controller_to_menu_input` |  |
| `reset_ui_state_for_previous_subpage` |  |
| `func_006AC490` |  |
| `Menu_IsOptionsPageOpen` |  |
| `hide_virus_meter` |  |
| `update_virus_meter` |  |
| `close_status_menu` |  |
| `get_item_cell_text` |  |
| `count_row_entries_in_use` |  |
| `start_item_selection` |  |
| `selected_cell_differs` |  |
| `draw_held_item_marker` |  |
| `format_selected_item_text` |  |
| `count_found_files` |  |
| `draw_menu_backdrop` |  |

Drafts that do not match the game yet: `load_files_screen_data`, `init_files_background`, `initialize_map_texture_three_palettes`, `find_floor_of_room`, `gameplay_ui_update_dispatch`.

### [files_background_f2.c](files_background_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `append_sprite_blend_state` | Writes the graphics chip's see-through settings for the menu's background picture: blend (0 to 5) picks how the picture mixes with what is behind it, and mode ... |
| `append_sprite_texture_setup` | Writes the graphics chip's picture settings for a picture of width w and height h: where the picture is in the chip's memory (tbp) and where its colour list is ... |
| `append_sprite_geometry` | Writes the two corners of a sprite, and in uv where its texture coordinates are |
| `write_dma_tag` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `append_background_sprite` | Appends one sprite of the background to its packet: how it blends, its texture and its corners, scaled to the screen's width |
| `write_background_scroll_uv` | Writes the scrolling texture coordinates of the open tab |
| `draw_screen_tab_strip` | Draws the strip of three tabs across the top of the screen, then the open one over it with its scrolling picture |
| `Menu_DrawItemPagePanels` | Draws the panels of the item page: the moving stripes in the colour of the health, a panel for each player, the frame round the chosen cell, and the list of ... |
| `bounce_spark_in_box` | Keeps spark i of the files screen's background inside its box (x 522 to 580, y 334 to 392 on screen): a spark that reaches an edge is put back on it and turns ... |
| `Menu_MoveVirusSparks` | Lets the 32 sparks of the virus picture drift for a frame: each sways across its way, takes another way every 64 frames, and stays in the box |
| `Menu_DrawVirusPicture` | Draws the virus picture: its background, the colour of the virus level, as many sparks as the level has, and its frame |

### [files_sparks_f1.c](files_sparks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `append_sprite_blend_state` | Sets the alpha blend for the item message: mode selects the clamp/test setup, blend (0 to 5) the ALPHA register value |
| `append_sprite_texture_setup` | Writes the TEX0 and TEX1 registers for a picture of width w and height h at texture base tbp, with its palette at cbp, optionally preceded by a texture flush; ... |
| `append_sprite_geometry` | Writes the drawing packet of an item message sprite from its geometry and returns the end of the packet |
| `write_dma_tag` | Fills in a DMA header for n quadwords: a cnt tag and a DIRECT command |
| `append_background_sprite` | Appends one sprite of the files background to its draw packet: the alpha mode, the texture setup and the textured quad, scaled to the screen width |
| `write_background_scroll_uv` | Writes the scrolling texture coordinates of the item message background |
| `draw_screen_tab_strip` | Draws the item message window's three column backgrounds, then the chosen column's highlight, and updates the background's scrolling picture |
| `func_006AA210` | Queues the inventory screen's background sprites: the ECG scrolling strip tinted for the local player's health level, the four player pocket backdrops, the ... |
| `bounce_spark_in_box` | Keeps spark i of the files background inside its box, x 522 to 580 and y 334 to 392: a spark that reaches an edge is put back on it and turns round on that axis |
| `update_files_background_sparks` | Steps the 32 sparks of the files background unless the local player is busy in D_00477974: turns and rescales each spark's step every 16 frames, picks a new ... |
| `func_006AAE20` | Queues the files screen's four background sprites (D_006FFB70) after update_files_background_sparks, unless D_0048C00E is clear or this player's flag 0x1000 is ... |

### [find_floor_of_room_f2.c](find_floor_of_room_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `is_jim_in_underbelly_room_4` | Returns 1 in the Underbelly scenario's room 4 when the local player is Jim (character 2), else 0 |
| `is_room` | Whether a room of the map is the given one |
| `find_floor_of_room` | Finds which floor of the map a room is on, given a height y (game units): it looks only at floors lower than the floor above y, and gives the first of them ... |

### [gameplay_ui_update_dispatch_f2.c](gameplay_ui_update_dispatch_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `gameplay_ui_update_dispatch` | Runs the page that is open: items, files, map, options or the suspend screen |

### [init_files_background_f2.c](init_files_background_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `init_files_background` | Sets up the moving background of the file screen in the memory at `img`: its colours, the lists that load its pictures, and 32 sparks that drift |

### [inventory_drawing_f2.c](inventory_drawing_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_item_count_digits` | Draws a row of digit sprites from a zero-terminated string of digit codes, skipping leading zeros; an all-zero string still draws one zero |
| `draw_item_atlas_icon` | Draws one icon of the item atlas (five icons per row, 0x30 pixels each) from the icon id, n cells wide, at (x, y); mode 1 draws it fully opaque white, any ... |
| `combine_selected_items` | Combines the item in \*slot with the one in the selected storage slot and reacts to Item_Combine's answer: 0 they do not combine (error sound), 1 a result ... |
| `draw_inventory_screen` | Draws the whole inventory screen (backdrop pieces, the player tabs and every list) when a player is selected |
| `draw_item_counts` | Draws, for the local player, the item count next to each of its listed slots (and the extra storage slot), marking the slot of the item in hand |

### [item_asking_notices_f2.c](item_asking_notices_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemNotice_ShowCharacterLine` | Shows help line 0x13 (mode 0) or 0x16 with the character's name in it, in the middle of the screen |
| `ItemNotice_SendOrShow` | Tells another player about an item: with a message online, on this machine's own screen otherwise |

### [item_icon_uploads.c](item_icon_uploads.c)

| Function | What it does |
|---|---|
| `flAdjustScreen` | Sets the screen position adjustment |
| `set_item_icon_palette` | Sets the palette choice for item message packets |
| `set_item_icon_color` | Sets the colour word for item message packets |
| `get_item_icon_row` | Returns the address of row y of a texture's pixels |
| `append_consecutive_item_icon_uploads` | Adds the packets for a run of item icons to the item message, one after the other |
| `Map_DrawFloor` | Draws floor `floor` of the map at (x, y), its rooms' sizes times `scale` (`size` is not used): the rooms seen, the one we are in lit, and the others when the ... |

### [item_list_draw_f2.c](item_list_draw_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemScreen_DrawPlayerItems` | Draws a player's items in a column of the item screen, under that player's name: the icons two by two, and the item carried apart |

### [item_menu_control.c](item_menu_control.c)

| Function | What it does |
|---|---|
| `end_item_selection` | Ends the inventory screen's selection mode |
| `reset_selected_player_if_unlisted` | Keeps the inventory screen's owner on the selected player, unless the current owner is still one of its four listed players |
| `takes_two_cells` | Whether what is in a cell takes the next one as well |
| `ItemMenu_Run` | Runs the item page of the in-game menu, a frame: the cursor over the carried items and over the bag, and the actions of the item chosen |

### [item_menu_fill_cells_f2.c](item_menu_fill_cells_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemMenu_FillCells` | Fills the cells of a player's side of the menu with what the player carries, and our own box with what is in it |

### [item_msg_step_background.c](item_msg_step_background.c)

| Function | What it does |
|---|---|
| `queue_menu_background` | Scrolls and draws the item-message or file-screen background packet, submits it to VIF1, and flips its buffer |

### [item_notices_f2.c](item_notices_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `show_item_notice_lines` | Online session (mode 1) only: removes the two lines it showed before, then shows two new ones, one naming the player and one naming the item, centred by the ... |
| `fill_item_cell_text` | Fills an item text record from an item entry: its id, its count or position, its name and its description |
| `close_status_menu` | Closes the open item menu page: frees the picked-up item, clears the screen flag and resets the shared menu state |

### [item_screen_f2.c](item_screen_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_actor_visible_a` | Makes the actor visible |
| `set_actor_visible_b` | Makes the actor visible |
| `copy_file_title_text` | Copies the first string of a message table entry into a buffer (an empty one when there is none) and returns the buffer |
| `copy_file_description_text` | Copies the second string of a message table entry into a buffer (an empty one when there is none) and returns the buffer |
| `get_item_name_text` | Returns the readable name of an item in a shared buffer (an empty string when it has none) |
| `update_file_pages_menu` | Pad control of both file pages, the list (page 1) and the open file (page 2): step 0 sets the list up, step 1 waits for the entry count, step 2 moves the row ... |
| `draw_item_action_buttons` | Draws the item screen's action buttons: a box for each action of the item (a list ended by 0xFF), a highlight on the chosen one and the action's label centred ... |
| `draw_yes_no_question` | Draws a two-line question with Yes and No, the picked answer (D_00720BE1) in red |
| `open_found_file` | Opens the n-th file found so far (its byte-bank flag set; the feature 0x5B query always returns 0, so that is the branch that runs): keeps its number at ... |

Drafts that do not match the game yet: `draw_screen_tab_strip`, `place_inventory_cursor`.

### [item_screen_actions_f2.c](item_screen_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `U8Val` | Returns v |
| `bounce_spark_in_box` |  |
| `remember_far_player_position` | Stores another player's room and position in the table of remembered positions with a 90-frame wait (the map shows it) |
| `run_item_confirm_screen_a` | Item confirm screen, kind A (the item screen asks it for the first of the two kinds of confirmation; the one that also refreshes the local player's notice): ... |
| `run_item_confirm_screen_b` | Item confirm screen, kind B: like kind A but with the helper's last argument 1 and no refresh of the local player's notice |
| `run_room_item_take_request` | Online pickup of a room item (step 0 asks the server for the chosen item, 1 waits for the answer or the timeout, 2 and 3 let the player pick the slot to put it ... |
| `find_next_listed_player` | Returns the next player in the menu's player list after the selected one (forward when pad bit 8 is held, else backward, skipping empty entries), or -1 when ... |
| `draw_item_screen_item_model` | While byte 0 of the work block is 0, draws the model of the selected item: the screen's extra cell when the local player's motion kind is 9, else the cell ... |

### [item_screen_control.c](item_screen_control.c)

### [loading_message_window_f1.c](loading_message_window_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `advance_msg_hdr` | advance_msg_hdr: reads the load-message count before advancing past the 8-byte header |
| `func_006ABD70` | Opens the text window with a load message: mode 0 picks the text of this room and kind from the load message file (shown for 0x17 frames), any other mode the ... |

### [map_doors_draw.c](map_doors_draw.c)

### [map_init_texture_f2.c](map_init_texture_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Map_InitTexture` | Makes the two lists that send the map's picture and its three palettes to the screen's memory |

### [map_screen_control.c](map_screen_control.c)

| Function | What it does |
|---|---|
| `stick_speed` | How fast a stick moves the map |
| `Map_RunScreen` | Runs the map screen, a frame: the buttons change the floor or the level and close it, one stick changes its size and the other moves it, not further than its ... |

### [map_screen_draw.c](map_screen_draw.c)

| Function | What it does |
|---|---|
| `Map_DrawScreen` | Draws the map screen, a frame: the lines through its middle, the floor shown with its doors and the icons on it, our player's arrow when it is on that floor, ... |

### [map_screen_loading_f2.c](map_screen_loading_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `load_screen_data_packs` | Reads pit_comn.dat and the scenario's pit_s%03d.dat (packs of the item messages, documents, doors, map and load messages) into one buffer, indexes their ... |
| `load_door_records_f2` | Copies the pack's door entry into the door buffer and indexes its records, as File 1's door reader does for the door%03d.dat file |
| `select_loading_message_pack` | Chooses the pack entry stored in D_0023BFC8 (what reads it is not known) and clears a 0xE8-byte block and sets D_0023BFCC. Mode 0 reads the packs with ... |
| `cycle_ui_subpage` | Steps the current sub-page forward (input 1) or back (input 2) with wrap-around over 0..2: remembers the old page, resets the state of the page it leaves, ... |
| `draw_item_icon_entry` | For an entry in use whose record names an icon (its byte 1 is not 0xFF): draws that icon with append_consecutive_item_icon_uploads, or with ... |
| `setup_image_packet_buffers` | Lays out the map screen's picture upload buffer from `base`: two GS packet lists (one per display buffer) that upload the picture's colour tables, whose alpha ... |
| `start_screen_data_load` | Starts loading the common item messages (mode 0) or the room's map (mode 1), marking the other as gone, unless it is loaded already; returns 1 if it started |
| `reload_map_if_loaded` | Reloads the map when a map definition is set: points the loader at the file buffer and runs it |

Drafts that do not match the game yet: `setup_file_image_packet_buffers`.

### [map_screen_loading_port_f2.c](map_screen_loading_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `load_screen_data_packs` |  |
| `load_door_records_f2` |  |
| `select_loading_message_pack` |  |
| `cycle_ui_subpage` |  |
| `draw_item_icon_entry` |  |
| `setup_image_packet_buffers` |  |
| `setup_file_image_packet_buffers` | The same for the files page's picture: 128 high, 7 rows of 16 KB, seven colour lists (to clutBase), their see-through part halved while the packs load, and the ... |
| `start_screen_data_load` |  |
| `reload_map_if_loaded` |  |

### [menu_draw_player_items_f2.c](menu_draw_player_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Menu_DrawPlayerItems` | Draws the items of one player: the frame, the name, the state of health and the picture of each item |

### [menu_load_player_items_f2.c](menu_load_player_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Menu_LoadPlayerItems` | Fills the cells of a player's page with the items carried: the name of the character, each item with its picture, and where the cursor starts |

### [menu_run_combine_step_f2.c](menu_run_combine_step_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Menu_RunCombineStep` | Combines the item with the one under the cursor: finds what the two make, lets the character do it, and puts the result back in its place |

### [menu_run_pick_up_question_f2.c](menu_run_pick_up_question_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Menu_RunPickUpQuestion` | Runs the question whether an item is taken: yes takes it into the chosen place or a free one of the bag, no leaves extern union { extern union { extern union { ... |

### [message_files_f2.c](message_files_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_ReservePictureBuffers` | Makes room for the item and file pictures in memory; returns the first address after them |
| `Menu_GetOpenPageNumber` | Which page of the in-game menu is open: 1 to 3 the parts of the first page, 4, 5 and 6 pages 2, 4 and 5; 0 none |
| `load_item_message_files` | Loads the item pictures and texts: of the map screen when which is 1, with the map back in the middle, else of the item screen |
| `FileReader_Open` | Opens file n in the file reader: finds it in the chain of files, decodes its title and sets its page list and page count |

### [obtained_item_notice_f2.c](obtained_item_notice_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `get_open_file_page` | While a file is open on the item screen's page 2, returns the file's number (the screen state's byte 0x3077, in the high half) and the page being read (low ... |
| `show_local_player_obtained_item_text` | Shows the "obtained &lt;item>" line, centred, when the item went to the local player |

### [place_inventory_cursor_f2.c](place_inventory_cursor_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `row_of` | Counts the players before a player in this room: the place of its list on the screen (0 for this machine's own) |
| `place_inventory_cursor` | Works out where the item cursor sits on the item screen, for an entry of a player's list, and stores it with the entry's double-width mark (an item that takes ... |

### [player_item_panel_f1.c](player_item_panel_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_player_item_panel` | Draws one character's status card, item slot frames, cursor highlights, item icons and special slot on the item screen |

### [position_record_store_f2.c](position_record_store_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `store_position_record` | Keeps a mark of the map: in the place of the one with its number, in a free one, or as the last after the oldest has gone |

### [registered_ui_render_callback_acquire_f1.c](registered_ui_render_callback_acquire_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_menu_page` | Draws the current item-window page once its four resources are loaded |

### [status_menu_open_f2.c](status_menu_open_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006AE420` | As File 1's: opens the status menu in `mode` (the low half of a; the high half is the file to show in mode 3) for `player`. File 2 also clears D_0048BF7E when ... |

### [timer_draw_f2.c](timer_draw_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Timer_Draw` | Draws the clock of the scenario: minutes, seconds and hundredths, or a sign that fades in and out when it has extern union { u8 _non_gp[16]; struct { u8 ... |

### [virus_meter.c](virus_meter.c)

| Function | What it does |
|---|---|
| `show_virus_meter` | Starts the stat notification for the local player or extends its time to 300 frames |

Made by `tools/signs.py`.
