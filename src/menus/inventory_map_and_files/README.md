# Inventory map and files

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **inventory map and files**

**This folder:** The file, map, message and inventory screens.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [files_and_map.c](files_and_map.c)

| Function | What it does |
|---|---|
| `timed_message_expiry_cleanup_original` | (empty) |
| `Map_LoadFile` | Loads the room's map file into buf: its size, or 0 if it is missing or over 0x78000 bytes |
| `load_map_definition_bind_relative` | Opens the map: loads its file (once per room), reads its header, and sets up the floors with the one we are on shown |
| `func_006A7BE0` | The map parts (byte 1 of each) of the floor room is on that belong to this scenario's variant of it, for the rooms with such parts |
| `copy_up_to_sixteen_map_view_identifier` | The floors' levels, at most 16 |
| `read_selected_map_view_float_scale` | Floor n's scale |
| `append_item_message_16_color_clut_upload` | Packets uploading the map's palettes |
| `append_map_psm4_texture_upload_reference` | And its texture |
| `func_006AA0E0` | Points a pointer at 0x50 bytes into the map block |
| `func_006AAFC0` | The index of id in D_00358F00; -1 when it is not there |
| `func_006AB4B0` | Reloads the map, when there is one |
| `func_006AB960` | likely: Str_CopyInverted (high; copies a string with every byte inverted; not applied: src/online/lobby/chat/pl78.c mentions it) |
| `func_006ABBA0` | Clears the text window |
| `func_006AC230` |  |
| `reset_ui_state_for_previous_subpage` | In modes 0 to 2 (D_00723F9F): clears the map screen's first four bytes and its unk33B4 |
| `func_006AC490` | likely: Map_IsScreenUp (high; reads the map screen state; not applied: src/engine/text/font.c calls it) |
| `QuestNet_IsRunning` | Whether the options screen is the open menu page |
| `reset_ui_aux_flags_and_callback` | Removes the interface callback and clears two interface flags |
| `tick_actor_stat_threshold_notification` |  |
| `func_006AE930` | likely: Map_Close (high; closes the map screen; not applied: src/engine/text/font.c calls it) |
| `func_006AEF10` | func_006ADE30 into D_007205E0; returns that buffer's part at 0x54 |
| `count_four_non_sentinel_action_table` | How many of row n's first four entries of D_006FFC30 are in use (not -1) |
| `enable_inventory_ui_selection_flag` | Clears D_00720B98 and sets D_00720B81 |
| `func_006B1CB0` | Whether D_00720B84's record differs from (a, b, c): its bytes 0 and 1 and its word at 2 |
| `func_006B5440` | Draws a 40 by 16 sprite at the position the table gives for entry n |
| `format_inventory_item_use_confirmation_in_shared_buffer_candidate` | The text for D_0023BFBC's unk3040 (formatted from its string at 8, or D_0070DDE8 when there is none) in D_007204E0; clears unk3073 |
| `func_006B6C00` | Takes the count from D_0023BFB4's first byte into the map work's unk3078 and counts how many of that many flags are set (all of them while flag 0x5B is) |
| `func_006B9390` | Draws the map work (ItemMsg_StepBackground) and the loading request with their render states |

Drafts that do not match the game yet: `func_006A5A30`, `func_006A6140`, `initialize_map_texture_three_palettes`, `find_map_view_containing_room_with_height_layer_admission_candidate`, `admit_map_room_and_mark_its_door_record_groups_candidate`, `func_006AB4E0`, `gameplay_ui_update_dispatch`.

### [files_and_map_f1.c](files_and_map_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `U8Val` | Returns v |
| `func_006A5BA0` | Decodes the map screen's two pictures into the memory at D_00306620 the first time, sets up their image packets and builds the files screen's textures; returns ... |
| `append_item_icon_clut_upload_reference` | Appends upload packets for an item icon's palettes, one 16 by 16 block each, and returns the next packet |
| `append_file_clut_upload_reference` | Appends upload packets for a file's palettes, one 16 by 16 block each, and returns the next packet |
| `append_item_message_alpha_mode_state` | Sets the alpha blend for the item message: mode selects the clamp/test setup, blend (0 to 5) the ALPHA register value |
| `append_item_message_texture` | Writes the TEX0 and TEX1 registers for a picture of width w and height h at texture base tbp, with its palette at cbp, optionally preceded by a texture flush; ... |
| `func_006AAA50` |  |
| `func_006AB010` |  |
| `func_006AB0C0` | Copies three blocks of inventory menu data from a record into their work areas |
| `set_window_text_en` | Puts the message text into the speaker line |
| `set_window_text_jp` | Like set_window_text_en for the Japanese text: the text after the marker line gets a bar in front of it |
| `start_or_extend_actor_stat_notification_candidate` | Starts the stat notification for the local player or extends its time to 300 frames |
| `handle_inventory_item_confirm_or_cancel` | Handles the item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on cancel and 1 otherwise |
| `handle_inventory_alternate_confirm` | Handles the second item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on cancel and 1 otherwise |
| `func_006AF7A0` |  |
| `func_006B3200` | Returns the next player in the menu's player list (forward when button bit 3 is held, else backward, skipping empty entries) after the selected one, or -1 when ... |
| `func_006B6F00` | When byte 0 of the menu state is 0: picks the record at 0x1CA0 of the menu state (or D_00720B84 when the local player's byte 0x54F is not 9), and if its first ... |

### [files_and_map_f2.c](files_and_map_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006B49C0` | Starts the stream channel for the scene named by the current scenario and scene key, when it has a sound file |
| `func_006B4CA0` | Runs the handler for the enemy's action, sets flag 4 when it has no unk1A8 or no health left, and puts it back where it was this frame after queueing it |
| `func_006B4F70` | Runs the handler for the enemy's variant and, when its health is gone, sends it to action 2 and passes event 2 on |
| `func_006B50A0` | Kills the actor (health 0) when we own its room and the event flag in its byte at 0xBCC is up |
| `func_006B5390` | Empty function |
| `func_006B53D0` | Clears the 0x594-byte block whose address is in D_0076A70C, remembers it in D_24B244 and starts func_006B5960 on the 64-aligned end of the block |
| `func_006B6A80` | Tells whether the current scene is none of 0, 6, 0xA, 0xF, 0x14, 0x1A and 0x28 |
| `func_006B8070` | Whether map view id is not the current one: 1 for id 0xB in room 0xA, when the view's entry differs from the current one (0x68), or when it has none (0xFF) |
| `func_006B80C0` | Returns 1 in room 0xA variant 4 when the local player is character 2 |
| `func_006B8780` | Appends upload packets for an item icon's palettes, one 16 by 16 block each, and returns the next packet |
| `func_006B8810` | Appends upload packets for a file's palettes, one 16 by 16 block each, and returns the next packet |
| `append_item_message_alpha_mode_state` | Sets the alpha blend for the item message: mode selects the clamp/test setup, blend (0 to 5) the ALPHA register value |
| `append_item_message_texture` | Writes the TEX0 and TEX1 registers for a picture of width w and height h at texture base tbp, with its palette at cbp, optionally preceded by a texture flush; ... |
| `func_006BA8B0` | Returns the start of the loaded scenario data: the first of its ten entries |
| `func_006BB080` | Tells whether the map is loaded and has seen the given room |
| `func_006BB4C0` | Copies the name of the scene sound entry whose key matches D_003137BC (the second form when D_003137DD is set) into the buffer; an empty name when the table is ... |
| `func_006BBA00` | Copies the local player's held buttons (or the first player's when the session is not mode 1 or 2) and the current controller state into the menu's input record |
| `func_006BBCB0` | Returns the 16-bit value at offset 6 of the current map view record when its check passes and D_00720BE4 is 2, otherwise -1 |
| `func_006BC750` | Calls func_1B98F0 with the D_00740AD0 entry of the actor's character, or with 0xBD when it has an NPC model (0xBC8) other than 0x5B |
| `func_006BC7B0` | Finds the first &lt;xy> tag of the text that equals tag, copies the text after it to out and cuts the text there; out is empty when no tag matches |
| `func_006BDE30` | Clears 0x174 bytes of an object, marks it as in use and sets its id to -1 |
| `test_item_detail_shown` | Whether an inventory entry's detail is shown (File 1's version of the same name, plus item 0x13, which never is, and 0x9B) |
| `draw_four_sixteen_pixel_ui_border_rectangles_candidate` | Draws four opaque black 16-pixel border rectangles (top, bottom, left, right) around the 640x448 screen |
| `func_006C8F70` | Runs func_006B9390, then draws the 16 pixel border of the screen |
| `func_006C9480` | Empty function |
| `mark_selected_actor_context_notification` | Marks the local player's item work: sets bit 0x80 of what it did with items this frame and the byte at 0x491340 |
| `func_006C9550` | Clears a 0x200-byte work area |
| `func_006C9810` | Collects the positions of the room's flagged items that nobody owns |

### [files_and_map_2.c](files_and_map_2.c)

| Function | What it does |
|---|---|
| `set_item_message_cache_control_word_when_allocated_candidate` | Sets the item message cache control word, or zero when the cache is not allocated |
| `set_item_message_packet_palette_selection_candidate` | Sets the palette the item message's packet uses |
| `set_item_message_packet_rgba_word_candidate` | Sets the colour the item message's packet uses |
| `address_item_icon_pixels_by_texture_stride` | The pixel row y of an item icon's picture |
| `find_map_view_for_actor_room_and_rounded_height_candidate` | Finds the map view that shows the NPC's room at its height |
| `find_next_map_view` | Returns the index of the next map view that is set and differs from the current one, or -1 |
| `write_item_message_background_uv_scroll` | Writes the scrolling texture coordinates of the item message background |
| `advance_item_message_background_uv` | Scrolls the item message background by 16 and wraps it at 0x200 |
| `build_file_icon_packet` | Builds the packet that uploads a file icon's 128 by 128 texture and draws it; clutIndex picks the palette |
| `patch_guest_dma` | Fills in a DMA header for n quadwords: a cnt tag and a DIRECT command |
| `func_006AA8A0` | Sets the tint for the local player's virus level and recolours the palette only when the tint steps changed |
| `func_006AA980` | Sets the background's tint steps and colour for the local player's virus level and restarts the sparks' count |
| `load_scenario_door_records_and_initialize_admission_bytes_candidate` | Loads the scenario's door file (door%03d.dat, by D_00306590.scenario) into D_00306590.door and makes its offsets pointers |
| `func_006AE370` | Clears three bytes and three halfwords of the screen state; when `reset` is 0 it first turns byte 0x303B of D_0023BFBC from 3 into 2 and anything else into 0 |
| `func_006AE910` | Calls func_006AE420 in mode 3 for our player, with the argument in the upper half |
| `clear_inventory_ui_selection_flag_candidate` | Ends the inventory screen's selection mode |
| `func_006B1C60` | Resets the inventory screen's state and plays a menu sound |
| `draw_local_extra_storage_icon` | Draws the icon of the first extra storage cell when the character is ours and no selection is being made |
| `test_inventory_primary_modal_action` | Tells whether the inventory screen is in its main mode with all its flags set |
| `test_numeric_inventory_content_subset` | Whether a content id is one of the numeric ones the detail view takes (ranges and singles) |
| `draw_and_count_down_inventory_transient` | Draws the inventory screen's temporary message and clears it when its time runs out |
| `func_006B92B0` | Draws the interface's sprites and solid rectangles from a table and sets the render mode for what follows |
| `func_006B9300` | Draws the inventory page the screen is on and its border rectangles |
| `disable_shared_ui_render_callback_when_registered_flag_one_candidate` | Removes the interface page's draw callback when it is registered and clears the flag |
| `remove_first_position_record_id` | Removes the first position record with the given id from the list of 64 and shifts the rest up |
| `ItemMsg_StepBackground` | Scrolls and draws the item-message or file-screen background packet, submits it to VIF1, and flips its buffer |

### [files_and_map_3.c](files_and_map_3.c)

| Function | What it does |
|---|---|
| `project_integer_world_xz` | Turns a world position into the map view's units, from the scale and origin of the map it shows; returns 0 when the map screen is off or that map has no origin |
| `append_item_message_sprite_geometry` | Writes the drawing packet of an item message sprite from its geometry and returns the end of the packet |
| `select_marker_group` | Finds the index-th marker group |
| `draw_message_subtitle` | Draws the current message as subtitles: one or two centred lines at the bottom, the second text in vertical layout on the right, fading out in the last 20 ... |
| `snapshot_local_actor_thirty_two_storage` | Copies the local player's thirty-two storage items into the panel's cells, with their item information |
| `test_same_content_inventory_pair` | Tells whether the two inventory entries hold the same content in a way that lets them stack or pair up |
| `count_cbyte_ui_descriptors` | How many sprites there are in the list (it ends with a negative id) |
| `draw_options_screen` | Draws the options screen: the frame, the row labels and each setting's value, the row under the cursor in bright colours |
| `deactivate_type_four_position_records` | Frees every type-four record, then packs the pool so that the used records come first |
| `tick_original_options_edit_defaults_quit` | Runs one frame of the options screen: moves between rows, changes the selected setting, resets all settings to their defaults, and handles the quit question ... |

Drafts that do not match the game yet: `admit_map_room_and_mark_its_door_record_groups_candidate`.

### [files_and_map_4.c](files_and_map_4.c)

| Function | What it does |
|---|---|
| `func_006AC300` | Clears a work area and resets the pointers and flags of the first player's state |
| `clear_scene_text_counter_and_first_byte_candidate` | Clears the scene text counter and its first byte |
| `enable_shared_ui_render_callback_once` | Once: set_item_message_cache_control_word_when_allocated_candidate 1 and the per-frame hook registered_ui_render_callback_acquire |
| `draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate` | Draws n sprites in color |
| `dispatch_actor_context_callback` | Runs handler i for o; an item event it left (unkD92) is passed on (serialize_actor_state_message_candidate 7) and cleared |
| `mark_selected_actor_context_notification` | For our own player: item event 0x80 and D_0048C000 set |
| `clear_sixty_four_position_record_pool_candidate` | Clears the pool of 64 position records |
| `copy_fixed_scene_text_and_set_clock_scaled_counter_candidate` | Keeps v (scaled down by D_00306590.unkC) and 0x80 bytes of text from src, ending it with 0 |
| `find_four_entry_scene_record_by_first_byte_candidate` | The record of D_0023BFC4's four whose first byte is id; NULL when none (or no records) |
| `func_006B6330` | func_006AB960 with a and the text src[from..to) as a string |
| `deactivate_first_position_record` | Clears bit 0x80 of the first of D_00724030's 0x40 entries that has it with id in its byte 1 |

### [files_and_map_5.c](files_and_map_5.c)

| Function | What it does |
|---|---|
| `enqueue_item_icon_map_packets` | Sends the buffered item icon map packet to the drawing hardware and swaps the packet buffers |
| `enqueue_file_icon_packet` | Sends the buffered file icon packet to the drawing hardware and swaps the packet buffers |
| `retain_selected_inventory_player` | Keeps the inventory screen's owner on the selected player, unless the current owner is still one of its four listed players |
| `func_006AEF40` | Tells whether the selected player's screen must close, and closes it when it must |
| `func_006AF010` | Draws the player status screen: rebuilds its list and draws the page the screen is on |
| `move_bounded_byte_cursor` | Moves a menu cursor by the pressed direction (steps of 2 vertically, 1 horizontally) within a limit; returns 1 if it moved |
| `move_inventory_cursor_across_single_and_double_cell_items_candidate` | Moves the cursor over the selected player's two-column item grid with the direction buttons, stepping over both halves of a wide slot, and plays the cursor ... |

Drafts that do not match the game yet: `append_item_icon_texture_upload_and_textured_sprite_packet_candidate`.

### [files_and_map_6.c](files_and_map_6.c)

| Function | What it does |
|---|---|
| `initialize_map_view_scale_origin_and_player_center_candidate` | Sets the view's scale from its map and centres it on our player |
| `func_006B6690` | Puts player's place on the view's map in out (x, y); 0 when no map is loaded or the map is not placed |

### [files_and_map_7.c](files_and_map_7.c)

| Function | What it does |
|---|---|
| `address_file_icon_pixels_by_texture_stride` | The pixel row y of the file icon's picture |
| `append_file_icon_sprite` | Appends the packets that upload file icon row y and draw it, and marks the icon ready |

### [files_and_map_8.c](files_and_map_8.c)

| Function | What it does |
|---|---|
| `func_006B3600` | Runs one step of the file list page: sets the list up (step 0), waits for its entries (1), moves the selection and scrolls after row 5 (2), and goes back or on ... |

### [files_and_map_9_f1.c](files_and_map_9_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `func_006AEA40`, `func_006AA100`.

### [files_and_map_10_f1.c](files_and_map_10_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_four_sixteen_pixel_ui_border_rectangles_candidate` | Draws four opaque black 16-pixel border rectangles (top, bottom, left, right) around the 640x448 screen |
| `func_006AD3A0` | Shows the local player's character name and an inventory help text (0x13, or 0x16 when the flag is set) as a centred message |

### [files_and_map_11_f1.c](files_and_map_11_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `refresh_player_ui_status_bytes` | Sets a player's pose icon, health level and virus level from the actor's status bits |
| `rebuild_visible_player_ui_list_with_local_player_first_candidate` | Rebuilds the menu's player list: our player first, then the others who are shown, 0xFF for the rest |

### [files_and_map_12_f1.c](files_and_map_12_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `setup_image_packet_buffers` | Lays out the item icon upload buffer from `base` and fills in the two packet lists that upload the icon colour tables (their alpha is halved first unless the ... |
| `setup_file_image_packet_buffers` | The same for the file icon upload buffer: its sizes, the halved palette alpha and the two packet lists; returns the first free address after the buffer |
| `project_actor_xz_to_selected_map_coordinates_candidate` | Puts player's place on the view's map in out (x, y); 0 when no map is loaded or the map is not placed |
| `cycle_ui_subpage` | Steps the current sub-page forward (input 1) or back (input 2) with wrap-around over 0..2 |
| `show_local_player_obtained_item_text` | Shows the "obtained &lt;item>" line, centred, when the item went to the local player |
| `func_006B42E0` | Draws one icon of the item atlas (five icons per row, 0x30 pixels each) from the icon id, n cells wide, at (x, y); mode 1 draws it fully opaque white, any ... |
| `func_006B4400` | For an entry in use whose record (the pointer at 0x94) names an icon (its byte 1 is not 0xFF): draws that icon with append_consecutive_item_icon_uploads, or ... |
| `func_006B5330` | Draws a row of digit sprites from a zero-terminated string of digit codes, skipping leading zeros; an all-zero string still draws one zero |
| `func_006B54B0` | Draws, for the local player, the item count next to each of its listed slots (and the extra storage slot), marking the slot of the item in hand |
| `draw_inventory_action_popup_from_ff_terminated_numeric_action_list_candidate` | Draws the item action popup: a background and a label for each action of the open menu, and a highlight behind the chosen one |
| `func_006B60E0` | Draws the whole inventory screen (backdrop pieces, the player tabs and every list) when a player is selected |
| `func_006B69D0` | Like func_006B6B20, but it counts only the entries whose byte-bank flag is set (the feature 0x5B query always returns 0 here, so that branch is the one that ... |
| `func_006B6B20` | Selects entry n of the bank at D_0023BFB4 (each entry holds the offset of the next) and hands its text range to func_006B6330; returns 0 when no bank is loaded |

### [files_and_map_12_f2.c](files_and_map_12_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006B4F30` | Shows the actor |
| `func_006B4F40` | Shows the actor |
| `setup_image_packet_buffers` |  |
| `func_006BAB40` | Starts loading the common item messages (mode 0) or the room's map (mode 1), marking the other as gone, unless it is loaded already; returns 1 if it started |
| `func_006AB4B0` | Points the map loader at the file buffer and passes it to func_006B5E40 |
| `func_006BB160` | Copies the first string of a message table entry into a buffer (an empty one when there is none) and returns the buffer |
| `func_006BB1B0` | Copies the second string of a message table entry into a buffer (an empty one when there is none) and returns the buffer |
| `resolve_and_decode_item_name_for_obtained_notification_candidate` | Returns the decoded name of an item number in the shared buffer D_00723FA2; an empty string when it has none |
| `func_006C2D90` |  |
| `draw_inventory_action_popup_from_ff_terminated_numeric_action_list_candidate` | Draws the item action popup: a box for each action in the 0xFF-terminated list, a highlight on the chosen one and the action's name centred in the box |
| `func_006CA1C0` | Draws a two-line question with a yes and a no, the picked one (D_00720BE1) in red |

Drafts that do not match the game yet: `f2_func_006B5740`, `func_006AA100`, `func_006BE460`.

### [files_and_map_13_f1.c](files_and_map_13_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `test_map_room_admission_byte` | Tells whether the map is loaded and has seen the given room |
| `func_006AB4E0` | Loads the map display's pictures and message table, with the map definition when which is 1 and the files screen's otherwise; -1 loads again whichever was ... |
| `func_006AB9D0` | Returns the first string of entry n of the special items' message table, stored with every byte inverted, decoded into D_00720770; NULL when the table is not ... |
| `func_006ABA20` | The same for the entry's second string (at 0x18), decoded into D_00720680 |
| `configure_actor_ui_text` | Starts the character's voice stream, picked by its kind |
| `func_006AD4C0` | Records another player's room, position and a 90-frame wait for the map display |
| `func_006AE3D0` | Clears 0x174 bytes of an object and marks it as in use |
| `func_006AE410` | Returns a counter minus one |
| `func_006AEE70` | Stores in D_00723F98 the byte at offset 0x10 of the item info for an inventory slot (0 when the slot is empty); base == NULL selects the current inventory's ... |
| `test_item_detail_shown` | Decides from the mode flags and the content id whether an inventory entry's detail is shown: the low ids and a few special ones follow the flags, some id ... |
| `draw_ui_background_then_fixed_border_candidate` | Draws the interface background and its four 16-pixel border rectangles |
| `scene_context_noop_entry_6ec9f0` | (empty) |
| `collect_world_resource_positions_adapter` | Calls collect_unowned_flagged_item_positions |

Drafts that do not match the game yet: `insert_or_replace_bounded_position_record_by_byte_id_candidate`.

### [files_and_map_14_f2.c](files_and_map_14_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `U8Val` | Returns v |
| `func_006AAA50` |  |
| `func_006BCE70` | Stores another player's room and position in the table of remembered positions with a 90-frame wait |
| `func_006BEF50` | Handles the item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on cancel and 1 otherwise |
| `func_006BF0C0` | Handles the second item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on cancel and 1 otherwise |
| `func_006BF200` | Runs the handover of the chosen item from another player: request, wait for the reply, pick the slot, take it |
| `func_006B3200` | Returns the next player in the menu's player list (forward when button bit 3 is held, else backward, skipping empty entries) after the selected one, or -1 when ... |
| `func_006B6F00` | While the item screen is at its first step, draws the item in the cell at 0x1CA0 (local player in state 9) or the one D_00720B84 points at, if that cell is in ... |

### [files_and_map_15_f1.c](files_and_map_15_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_006AFA90` | Runs the item pickup prompt: mode 0 waits for the confirm button and reports whether it was pressed, mode 1 takes the chosen extra item through the pickup ... |
| `func_006B6CA0` | Sets up the model slot that shows an item: its bone matrices, scale, tilt and turn from the item's properties |

Drafts that do not match the game yet: `append_item_message_alpha_mode_state`, `append_item_message_texture`, `append_item_message_sprite_geometry`, `patch_guest_dma`, `func_006A9E20`.

### [files_and_map_16_f2.c](files_and_map_16_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `load_scene_text_packs` | Reads pit_comn.dat and the scenario's pit_s%03d.dat (packs of the item messages, documents, doors, map and load messages) into one buffer, indexes their ten ... |
| `load_door_recordsF2` | Copies the pack's door entry into the door buffer and indexes its records, as File 1's door reader does for the door%03d.dat file |
| `load_loading_messageF2` | Points the load message area at its pack entry (mode 0), or at the map entry (mode 1, unless the scenario is the one func_0034E530 refuses), once the pack is ... |
| `cycle_ui_subpage` | Steps the current sub-page forward (input 1) or back (input 2) with wrap-around over 0..2 |
| `func_006B4400` | For an entry in use whose record names an icon (its byte 1 is not 0xFF): draws that icon with append_consecutive_item_icon_uploads, or with func_006B42E0 when ... |

### [files_and_map_17_f1.c](files_and_map_17_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `flAdjustScreen`, `set_item_message_packet_palette_selection_candidate`, `set_item_message_packet_rgba_word_candidate`, `address_item_icon_pixels_by_texture_stride`, `Value`, `append_consecutive_item_icon_uploads`.

### [files_and_map_18_f2.c](files_and_map_18_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006B5330` | Draws a row of digit sprites from a zero-terminated string of digit codes, skipping leading zeros; an all-zero string still draws one zero |
| `func_006B42E0` | Draws one icon of the item atlas (five icons per row, 0x30 pixels each) from the icon id, n cells wide, at (x, y); mode 1 draws it fully opaque white, any ... |
| `func_006B3000` | Combines the item in \*slot with the one in the selected storage slot and answers the result: 0 nothing, 1 both stay, 2 the first is gone, 3 the second is gone; ... |
| `func_006B60E0` | Draws the whole inventory screen (backdrop pieces, the player tabs and every list) when a player is selected |
| `func_006B54B0` | Draws, for the local player, the item count next to each of its listed slots (and the extra storage slot), marking the slot of the item in hand |

### [files_and_map_19_f1.c](files_and_map_19_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_file_text_page` | Draws the open file's text page: the title, the page counter, then the page body with its line breaks and the &lt;c0> and &lt;c1> colour tags, and the arrows for the ... |
| `func_006B66F0` | Draws the file reader page: the frame, then the open file's icon and text, or else up to six names from the text bank at D_0023BFB4 with the selection bars on ... |
| `func_006B7020` | Draws the selected player's virus percentage as sprite digits, unless the player's flag 0x1000 is set or the item message textures are missing |
| `func_006B32D0` | Runs one step of the file reader page: sets the list up (step 0), waits for its entries (1), moves the selection and scrolls after row 5 and opens the chosen ... |
| `func_006B8670` | Draws the file list page: the frame, then either the chosen entry's name and description or up to six names of the list from the scroll position with the ... |

### [files_and_map_20_f2.c](files_and_map_20_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006ACE70` | Shows the two item notice lines, one naming the player and one naming the item, both centred by the item line's width |
| `func_006ADE30` | Fills an item screen cell from an item slot: its id, count, name and description |
| `func_006AE930` | Closes the map screen |

### [files_and_map_21_f1.c](files_and_map_21_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `registered_ui_render_callback_acquire` | Draws the current item-window page once its four resources are loaded |

### [files_and_map_22_f2.c](files_and_map_22_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006B66F0` | Draws the file reader page: the frame, then the open file's icon and text, or else up to six names from the text bank at D_0023BFB4 with the selection bars on ... |
| `func_006B7020` | Draws the local player's virus percentage as sprite digits, unless the player's flag 0x1000 is set or one of the four textures is missing |
| `func_006B8670` | Draws the file list page: the frame, then either the chosen entry's name and description or up to six names of the list from the scroll position with the ... |

### [files_and_map_23_f1.c](files_and_map_23_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `resolve_and_decode_item_name_for_obtained_notification_candidate` | Looks up the name of an item number in the scene or default tables and returns it decoded in a shared buffer |
| `func_006ADE30` | Fills a notice record from a message: the item's position, its name and its description text |
| `func_006ACE70` | Builds the notice lines for an item picked up by a player (the player's name and the item's name) and queues them as on-screen messages |

### [files_and_map_24_f2.c](files_and_map_24_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006BBD10` | Returns the byte at 0x3077 of the menu state (in the high half) and the page being read (0x307F) while a file is open, otherwise -1 |
| `show_local_player_obtained_item_text` | Shows the "obtained &lt;item>" line, centred, when the item went to the local player |

### [files_and_map_25_f2.c](files_and_map_25_f2.c)

**File 2 only.**

Drafts that do not match the game yet: `store_item_in_free_slot`, `func_006BF640`, `close_item_screen`, `func_006C0520`.

### [files_and_map_26_f2.c](files_and_map_26_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006AFA90` | Runs the item pickup prompt: mode 0 waits for the confirm button and reports whether it was pressed, mode 1 takes the chosen extra item through the pickup ... |

### [files_and_map_27_f2.c](files_and_map_27_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `registered_ui_render_callback_acquire` | Draws the current item-window page once its four resources are loaded |

Made by `tools/signs.py`.
