# Collection

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **collection**

**This folder:** The Collection menu, its list screens and unlock flags.

Built into DEMO.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [charsync_f2.c](charsync_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CollectionFlagsA_IsSetByte` | Tells whether bit n of a row of the first flag table (flags_f2.c) is set |
| `CollectionFlagsB_IsSetByte` | Tells whether bit n of a row of the second flag table is set |

### [collection_f1.c](collection_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_collection_background_and_heading` | Draws the collection menu's background sprites and its heading text |
| `return_collection_to_interactive` | A menu cursor's reset: state 2, step 2, frame 0 |
| `draw_collection_reward_points_decimal` | value as decimal digits (strings 0x15 on), right to left from D_0055CF08's place |
| `draw_collection_layout_sprites` | Draws n menu items: pictures from font, or boxes, in color |
| `func_0054BFE0` | Clears the music stream pointer and stops the three stream channels |
| `func_0054A700` | A menu cursor moved by up (4) or down (8) step at a time within 0..max-1; a sound when it moves |
| `run_collection_menu_task` | Collection menu task: clears the text queue and runs the menu's current state |
| `func_00549AC0` | Clears the sub-screen's step and cursor, back to the menu (static, defined before its callers: they keep v0 free of their own temporaries across the call) |
| `step_disc_source_screen` | The disc or hard disk screen (where the game reads its files): fades in, Circle (0x10) takes the choice, left and right (4, 8) switch it, fades out and leaves; ... |
| `func_00552410` | The records menu drawn: its boxes, the picked line lit, title and prompts (as File 2's draw_records_menu) |
| `clear_collection_menu_context` | Clears the collection menu's state |
| `begin_collection_catalogue_ten_update` | Steps of the menu's state machine |
| `finish_collection_catalogue_delay` | Counts a wait down and moves the collection menu to its next step when it ends |
| `initialize_collection_purchase_dialogue` | Moves the collection menu to the next step and sets a one-frame wait |
| `finish_collection_purchase_delay` | Counts a wait down and, when it ends, moves the purchase dialogue on with "no" as the default answer |
| `finish_collection_insufficient_points` | Counts a wait down and then returns the menu to step 3 once the not-enough-points notice has been shown |
| `finish_collection_purchase_close_delay` | Counts a wait down and moves the purchase dialogue on to its next step |
| `tick_collection_cursor_blink_countdown` | Counts the cursor's blink timer down to zero |
| `animate_collection_modal_open_or_close` |  |
| `func_0054BFF0` |  |
| `func_00549690` | The options screen: sets its work up from the task (picking itemCount and extended by flag 0x52 and D_003065A1), runs it (step_options_menu); while unk15C is ... |
| `step_options_menu` |  |
| `step_pad_settings_screen` | The controller settings screen: Circle (0x10) accepts, 0x4000 restores the defaults, up and down pick a line, left and right change it (turning vibration on ... |
| `MarkerTravel` | How far the brightness marker moves for v steps |
| `step_brightness_screen` | The brightness screen: left and right (4, 8) set the brightness (two a step below 0x80 and from it, one above), shown as it goes; Circle (0x10) keeps it, ... |
| `step_position_screen` | The screen position screen: the directions (held: 8 right, 4 left, 2 down, 1 up) move the picture, 0x4000 centres it, Circle (0x10) keeps it |
| `step_save_data_screen` | The save data screen: save, load, or auto save on and off (left and right on the third line); Circle (0x10) leaves |
| `func_0054CBB0` | The demo screen's pages: sets its work up, runs the pages (func_0054C370) until page 100, then goes back to the title |
| `func_0054CDD0` | Draws the page's boxes (6 once past page 10, 15 before) and its heading centred |
| `func_0054CEC0` | A page of the demo: its boxes, the bar (page 10 has none), the two prompts and the heading |
| `PageCount` | A count as a page shows it (at most 9999) |
| `PlayPage` |  |
| `func_0054D8D0` | Returns the first play-record page (calls PlayPage with 1) |
| `ScenarioPage` | Each of the five scenarios' two counts, its records' nine counts in four columns, and its items |
| `format_single_play_scenario_clear` | Returns the single-player scenario clear records page |
| `ItemPage` | The use of items (func_0034D3C0's shares) and the file's six counts |
| `format_single_play_battle` | Returns the single-player battle records page |
| `format_single_play_special_achievement` | Page 4 of file 1's records: the scenarios with either set of flags, their four times and four amounts |
| `FoundPage` | The descriptions found: each scenario's 20 (from 160), then the first 160 in eight groups |
| `format_single_play_special_item` | Returns the single-player special item records page |
| `func_0054F660` |  |
| `format_network_play_scenario_clear` | Returns the network-play scenario clear records page |
| `format_network_play_battle` | Returns the network-play battle records page |
| `format_network_play_special_records` | Page 4 of file 0's records: as format_single_play_special_achievement, with each time and amount in two columns |
| `format_network_play_special_item` | Returns the network-play special item records page |
| `test_collection_entry_available_bit` | 1 when who (-1: the first) has bit in D_00305DF4 |
| `handle_collection_grid_category` | The records list's controls: up and down move the entry (a page of 16 from unk10), left and right jump eight, L1 and R1 change the list; 0x20 opens the record ... |
| `run_collection_purchased_soundtrack` | The record window: opens, picks a record (unk2D from unk2E) and turns its pages (D_005A4082), shows one (a movie or a picture) with 0x20, and closes |
| `apply_purchased_collection_unlocks` | Leaving the records: marks what the records seen unlock (the second and fifth lists), then saves |
| `test_collection_entry_purchased_bit` | The same in D_00305E54 (the records seen) |
| `func_00557AF0` | Draws a coloured rectangle for each of n menu text boxes |
| `draw_collection_return` | The yes/no window over the records (unk35 2: with the cursor and the question) |
| `draw_collection_animated_modal_frame` |  |
| `build_single_play_record_page` | Builds the records page of a single-play category and sets its scroll bar from the number of lines |
| `draw_collection_segmented_scrollbar` | Draws the collection screen's scrollbar as a stack of segments at the scroll position |
| `draw_record_page_fraction` | A record's page drawn, with the page's number and the pages in all |
| `draw_collection_purchase_yes_no_price` | The record's window over the records (unk35 2: with the yes/no cursor, the question, the record's text and cost), and the not-enough-points message (unk36) |
| `draw_collection_costume_preview` | The record window drawn (unk35 1: without its text) |
| `draw_collection_sound_browser_track_rows` |  |
| `build_network_play_record_page` | Builds the records page of a network-play category and sets its scroll bar from the number of lines |
| `func_00552840` |  |
| `func_00551F80` | The records screen: the menu of the three record kinds (left and right pick, 0x20 opens, Circle (0x10) leaves), then the chosen page: 0x400 and 0x800 change ... |
| `open_collection_purchase_modal_animation` | A menu screen's step: fades in (state 0x30), then goes on |
| `close_collection_purchase_modal` | Fades out, then resets the cursor |
| `draw_collection_catalogue_navigation` | The help line: three texts and three button pictures |
| `update_collection_catalogue` | The record's page: its step, the menu's drawing, the record's text when it is bought or seen, a note when seen, and otherwise its cost in full width digits (up ... |
| `dispatch_collection_state` | Runs the screen's step, and while it shows the records (screens 2-7) restarts the movie every 30 minutes |
| `initialize_collection_menu_points` | Screen 0: starts the records: 30 frames, the save's number, sound and movie |
| `advance_collection_opening_delay` | Screen 1: draws while the wait runs |
| `dispatch_collection_purchase_dialogue` | Runs the purchase dialogue's current step and draws the menu: background, heading, entry grid, points and, from step 2, the yes/no price box |
| `animate_collection_points_deduction` | Counts value down to low (button 0x20 at once); then marks the record picked as seen |
| `handle_collection_purchase_yes_no` | The records' buying question: left/right moves, 0x20 buys the entry when the points cover it (setting the count down's speed) or says they don't, 0x20 on "no" ... |
| `run_collection_costume_information_modal` | The records' message window: opens, waits for 0x10, closes, then back to screen 2 |
| `draw_collection_movie_group_or_clip_list` | The grouped records' window (unk35 2): while picking a group (steps 3 and 10), four groups' names, the cursor and the two prompts; while picking a record (step ... |
| `run_collection_purchased_movie_group` | The records' list window: opens, picks a list (unk28, shown from unk2A), then one of its records (unk29 from unk2B), plays it ... |
| `run_collection_prerecorded_movie` | The records' sound and movie player: stops the menu's movie, plays record unk28/unk29's, waits for it (or buttons 0x10 or 0x20), then restarts the menu's ... |
| `run_collection_exit_yes_no_modal` | The records' yes/no screen: opens, moves between the answers, on "yes" goes on (else plays the leaving sound and goes back to screen 9 after 30 frames), closes ... |
| `run_collection_purchased_picture_viewer` | The records list: up (8) and down (4) move, 0x10 goes back |
| `set_collection_entry_purchased_bit` | Marks record bit as seen by who (-1: all three) |
| `build_purchased_picture_page_counts` | Counts the pages of the records seen (unk20), and places the page shown (unk22) and record (unk24) on entry unk6, or on the first one seen |
| `step_purchased_picture_pages` | Turns to the page before (up) or after, moving to the next record seen when the record's pages run out |
| `build_purchased_movie_groups` | Groups the unlocked entries of D_0055BA50, and places the cursor on entry unk6's line, four groups and four lines shown |
| `build_purchased_sound_collection_rows` | Lists the unlocked entries of D_0055BEF0 and places the cursor on unk6, four lines shown |
| `draw_collection_sixteen_entry_grid_with_lock_and_price_state` | The pictures list's page: sixteen cells (two rows of eight) from entry unk10, each with its picture (a lock until it is open), its number and its price, under ... |
| `draw_collection_category_tabs` | The list tabs: all five dim, then the picked list's two pictures lit |

### [collection_f2.c](collection_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Collection_Start` | Starts the Collection menu in the task's memory: the shop's work, then its own (gCollectionWork) with the draw buffers, and the list file loaded after them ... |
| `CollectionChoice_Draw` | The Collection menu's screen: its title and two entries (the one not picked is greyed), the frame and the centred heading, then the four lines about the picked ... |
| `CollectionChoice_RunTask` | The task of the choice screen (COLLECTION or DATA CONVERT): fades in, waits for a choice (left or right picks, confirm takes it, cancel leaves) and fades out, ... |
| `Collection_RunTask` | The Collection's task: sets the menu's work up, waits until the task is ready before going to the list (Collection_ReturnToList), then runs the screen the mode ... |
| `Collection_RequestExit` | Asks the task to shut down: clears the effect work, sets the task's step to 4 and loads font 6 |
| `CollectionPictures_Enter` | Moves the collection menu to mode 2 with the given selection and removes its two draw callbacks |
| `CollectionPreview_Enter` | Moves the collection menu to mode 3 with the given selection |
| `Collection_ReturnToList` | Goes back to the list screen (mode 1, nothing picked) and sets the task's step to 2 |
| `func_00544B50` | The small title and the two plain lines COLLECTION and DATA CONVERT, the picked one lit; CollectionChoice_Draw draws the full choice screen with its sprites |
| `CollectionPictures_Setup` | Sets up the collection screen's work area: clears its counters and reserves its video memory |
| `Collection_SwitchScreen` | L1 goes to the previous screen number and R1 to the next one; R1 wraps from 6 to 2, and L1 from 2 goes to the list (1) |
| `Collection_BuildPictureFileName` | Builds the file name of entry i's picture from its name, or leaves it empty |
| `Collection_ReadStick` | The left stick as d-pad bits into stick |
| `LimitHigh` | Keeps \*v from going past max, or below min |
| `SetFloored` |  |
| `KeepCovered` | Moves a picture's place \*v so that its size size still reaches edge |
| `PullBack` |  |
| `CollectionPicture_ZoomAboutCentre` |  |
| `CollectionPictures_Leave` | Hands the picked entry back to the list screen (the shop list shows it again), swaps the draw callbacks back and frees the picture's video memory |
| `CollectionPictures_Draw` | Draw callback of the picture screen: in its steps 5, 10 and 11 draws the picture, then the frame unless the player hid it |
| `DrawMenuLines` | The NULL-ended lines from (x, y), 0x16 apart |
| `CollectionFrame_Draw` | The menu's frame at (x, y): its boxes, the first w by h, then its lines |
| `CollectionPreview_Draw` | Draw callback of the preview screen (CollectionPreview_Setup registers it): the list behind it, black bars, in step 4 the entry's 3D parts, the arrows and the ... |
| `CollectionPreview_Setup` | Sets up the collection menu's entry list and registers its draw callback |
| `CollectionPreview_Leave` | Hands the picked entry back to the list screen (the shop list shows it again), removes the preview's two draw callbacks and clears the palette entry |
| `CollectionPreview_LoadItems` | Takes the picked entry's parts (four bytes each, at most 8) into the menu; returns how many |
| `CollectionPreview_Run` | The Collection's preview screen: shows the picked entry's items, loading them one model at a time, then lets the player turn them, show or hide the help, move ... |
| `CollectionEntry_DrawText` | Prints the picked entry's text |
| `Collection_PumpFileRequest` | Moves the queued file request on: opens the file, reads it in the background and copies it when done |
| `CollectionPicture_PrepareSlot` | Takes slot's loaded picture: its size and pixels, halving the CLUT's alphas to the GS's range |
| `CollectionPicture_DrawPackets` | Draws the picture's GS packet (two buffers in turn) when there is one |
| `Collection_RequestFile` | Starts a request for a slot, unless one is already running |
| `Collection_FileStatus` | Returns the state of a slot's request: 0 loading, 1 loaded and -1 for none or unknown |
| `Collection_CancelPressed` | Tells whether the cancel button (the one that leaves a Collection screen) was pressed |
| `func_00546420` | Closes the Collection menu: saves the shop's points, frees its memory, stops the music streams and resets its pointer |
| `CollectionPicture_AddClutPacket` | The GS packet that sends the picture's 256-colour CLUT |
| `CollectionPicture_AddPixelsPacket` | The GS packet that sends the picture's pixels (8 bits each) |
| `func_00546870` | Writes the picture's draw packet at p: the texture set-up and one textured sprite of the picture, scaled to the screen width, placed from the picture's own x ... |
| `CollectionPicture_BuildPackets` | Builds both draw packets for the loaded picture |
| `CollectionPicture_SetTint` | Sets the tint colour of the picture in both of its draw packets |

### [collection_subtitles_f2.c](collection_subtitles_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0054E9F0` | Loads the picture file of the chosen scenario into the buffer; 0 when it fails |
| `MovieSubtitles_Start` |  |
| `SubtitlePack_Append` | Appends the source's records to the destination, moving their offsets (65535 means none) to the destination's base; an empty last record of the destination is ... |
| `SubtitlePack_ReadHeader` | Reads a packed file's header into a table: its base, then past the blocks of chunk lists to the record count and the records |
| `MovieSubtitles_RunFrame` | Once a frame while a movie plays: shows the next subtitle on its frame and ends the box |
| `MovieSubtitles_Tick` | Once a frame: counts frames (two at 30 fps) and runs the notice's timer |
| `CardMessageBox_Draw` | The message box (its 15 pieces) and its three lines, one of two sets of lines by the box's kind |

### [collection_unlocks_f2.c](collection_unlocks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0054D140` | Copies the second list's row i's two texts into the screen's |
| `func_0054D770` | Marks entry i's picture as unlocked in the picture table |
| `CollectionEntry_MarkUnlockedFiles` | Marks the files that entry i's items unlock in the system save |
| `func_0054D8C0` | Sets bit n of the second unlock byte |
| `func_0054D8F0` | Sets bits in the first unlock byte |
| `func_0054DC70` | The same as the row text copy for the second list, for the first list |
| `UnlockList_Build` | Lists the unlocked items of the second screen, keeping the picked one in view |

### [costume_caption_tables_f1.c](costume_caption_tables_f1.c)

**File 1 only.**

### [demo_ptr_tables_f1.c](demo_ptr_tables_f1.c)

**File 1 only.**

### [demo_ptr_tables_f2.c](demo_ptr_tables_f2.c)

**File 2 only.**

### [demo_table_data_f1.c](demo_table_data_f1.c)

**File 1 only.**

### [demo_table_data_f2.c](demo_table_data_f2.c)

**File 2 only.**

### [flags_f2.c](flags_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CollectionFlagsA_IsSet` | Tells whether bit n of a row of the first flag table is set |
| `Collection_IsFlagSet` | Tells whether bit n of a row of the second flag table is set |
| `Collection_SetFlagBit` | Sets bit n of a row of the second flag table |
| `Collection_ClearFlag` | Clears bit n of a row of the second flag table |

### [gallery_caption_tables_f1.c](gallery_caption_tables_f1.c)

**File 1 only.**

### [lists_f2.c](lists_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005518F0` | Sets element e up from picture d, kept as its starting place too |
| `CollectionFlagsD_Test` | Returns the masked word of bit n of a flag array: non-zero when the bit is set |
| `func_00551840` | Makes the screen's work (0xAD00 bytes, 64-byte aligned past the loaded file), with task's pointer and two saved values, and starts its textures |
| `func_00551690` | Bit `bit` of row `row` of a bit table (0x964 bytes a row) |
| `CollectionFlagsC_Test` | Returns the masked word of bit n of a row of the third flag table: non-zero when the bit is set |
| `CollectionRecord_GetEntryValue` | Returns a halfword from a record, picked by row, block, entry and index |
| `CollectionRecord_GetValue` | Returns a value from a record, picked by row, block and index |
| `func_00551980` | Sets the select screen up: clears the picks in gBootInfo, reads three unlock bits, builds the pick, costume and item lists, sets the screen's elements up from ... |
| `func_00552060` | The sum of the eight counters at 0x8B40 |
| `func_005520A0` | Adds id to row's picked list unless it is there; full lists stay |
| `func_00552120` | Flag n of D_00311D40 |
| `func_00552160` | Empties the pick lists and, unless step 0xA with nothing, lists the opened entries |
| `build_row_entry_lists` | Lists each character's costumes: 0 always, then 1 to 7 for the bits the system save's byte 8 + character has; all lists are first emptied, and state 10 keeps ... |
| `build_extra_item_lists` | Fills each file's second item list: for files 1 to 11 the opened ones of its own twenty messages (from id 0xA0), then for files 1 to 5 every opened message of ... |
| `func_00552B50` | Sends the select screen to state 8, the scenario step, at its first step |
| `func_00552B70` | Sets a menu entry's step to 9 and clears its two counters |
| `func_00552B90` | Sets a menu entry's step to 10 and clears its two counters |
| `func_00552BB0` | Sends the select screen to state 0xB, the mode list, at its first step |
| `func_00552BD0` | Sets a menu entry's step to 12 and clears its two counters |
| `func_00552BF0` | Puts the actor in action 13, substate 0 |
| `func_00552C60` | Sends the list screen to state 0xF, at its first step |
| `func_005533E0` | Which item list the scenario step shows: 1 for the first (select step 3), 2 for the second (step 6), else 0 |
| `func_00553420` | Draws the scenario step (a render callback): the wheel of files, and either the picked file's description or one of its two item lists with their scroll bars |
| `func_00553C30` | The select screen's character step (state 9): turns the character wheel, picks a costume, shows the scenario's two item lists, goes on with the picked ... |
| `func_00554830` | Which item list the character and partner steps show: 1 for the first (select step 6), 2 for the second (step 7), else 0 |
| `func_00554870` | Runs the list screen's draw step when it is at step 9, 10 or 15; both steps take the task and the screen work |
| `func_005548E0` | Draws the character step and the partner step (select states 9 and 10): the wheel with the entry at the cursor lit, that character's profile lines and costume ... |
| `get_pick_list_entry` | Returns entry i of a row of the picked lists |
| `find_unlock_file_index` | Which unlock file's id is n - 1 (-1: none) |
| `func_00555450` | Draws select step 15 (the extra characters): the wheel, the picked character's name over the profile lines and under the wheel, or one of the scenario's two ... |
| `func_005562C0` | Runs select state 10, the partners' step: the character step's wheel again, once for the second character and once for the third (gBootInfo.partnerCount counts ... |
| `wait_scene_stream_ready` | Waits until the scene's music or movie has loaded and can start, by D_0024B084 (0 or 1: until Movie_GetState gives 2; 2: until the stream's start is ready, ... |
| `func_0055C590` | Saves the options for the screen (File 2's Title_RestoreDemoOptions puts them back), keeping them in range, then puts them back |
| `copy_options_from_screen` | Puts the options the screen saved back (File 2's Title_RestoreDemoOptions) |
| `draw_install_overlay` | Draws the hard disk install screens: runs one of two draw steps, by the list's page, when the title screen is past its first step |
| `func_00549690` | File 2's options screen: sets its work up from the task (keeping the option language and picking itemCount and extended by flag 0x52 and D_003137B1), runs it ... |
| `func_0054CBB0` | File 2's demo screen pages: sets its work up, runs the pages (func_0054C370) until page 100, then goes back to the title; the background scrolls meanwhile |
| `func_00549AC0` | Clears the screen work's counters (the same function as in the shared title.c, which File 2 leaves out) |
| `step_screen_position_screen` | The screen position screen: Circle (0x10) accepts, 0x4000 centres; held left and right (4, 8) move it across, up and down (1, 2) down in twos; on leaving, a ... |
| `step_sound_screen` | The sound screen: Circle (0x10) accepts, 0x4000 restores the defaults; up and down pick output, music and effect volume, left and right change them (applied at ... |
| `step_pad_settings_screen` | The two-line settings screen: Circle (0x10) accepts, 0x4000 restores the defaults, up and down pick a line, left and right change it (turning vibration on ... |
| `draw_screen_position_screen` | The screen position screen: its boxes, a centred title and two lines, then the position across and down (down shown halved) |
| `LowerBrightness` | One step down or up for a value off (its distance from 0x80), kept within 0x39..0xA3: below the centre a step is two, above it one; at the centre down is two ... |
| `RaiseBrightness` | Raises the brightness in \*v by 1, or by 2 when off is negative, never going past 0xA4 unless off is 0 |
| `step_brightness_screen` | The brightness screen: Circle (0x10) accepts, 0x4000 centres; left and right (4, 8) move the value; on leaving, a changed brightness is kept and applied |
| `Travel` | How far the brightness marker moves for v steps |
| `func_0055D0C0` | The brightness screen: its boxes (the sixth lit brighter), the marker moved by the brightness being set (shown as it goes), seven lines of text (the first ... |
| `step_data_screen` | The three-line data screen: Circle (0x10) leaves; 0x20 on line 0 or 1 asks about it (func_001C2A50), up and down move, and line 2 is a switch (gAutosaveOn) ... |
| `func_0055DF80` | The sound screen: its boxes (the picked line's lit), the two volume bars (lit up to each volume), the last two boxes, then the lines (mono or stereo, as sound ... |
| `draw_data_screen` | The data screen: in the menu steps its two answer boxes (the picked line's lit) and lines 0-2 and 6; in the asking steps the frame and the question for the ... |
| `func_0055EF20` | The confirmation prompt: draws it (draw_file_source_prompt) once faded in, picks with left and right (gFilesFromHddOption), Circle (0x10) accepts; then fades ... |
| `draw_file_source_prompt` | A confirmation prompt's boxes and lines (gFilesFromHddOption picks the second set) |
| `CentreX` | Where msg starts to stand centred, 10 pixels a character |
| `draw_quit_confirm_screen` | The question screen: three title lines, the two answers (the picked one by yes) and four lines under them |
| `step_quit_confirm_screen` | The yes/no steps of the quit screen: fade in, choose (8 and 4 switch, 0x20 takes it), fade out, then act: Yes runs yn_scecom_reboot, which leaves the game for ... |
| `yn_scecom_reboot` | Leaves the game: shuts the machine's services down and loads another program (the disc's guide, cdrom0:\NTGUI2\YN_FILEJ) |
| `draw_install_prompt` | An install page's boxes (six past page 10, else fifteen) and its title (get_hdd_install_msg_group 0x10) |
| `draw_install_progress` | An install page: its boxes, the progress bar (page 10 has none), the two prompts and the heading (as File 1's HddInstall_DrawProgress) |
| `Shop_DrawPoints` | Draws value in digits (gCollectionLayout[22]'s picture ids from 0x15), right to left |
| `StartWheelMove` | Starts the wheel moving to the new entry |
| `skip_empty_wheel_row` | When the wheel's row has no picks, steps to the next row (back: the previous one) and, if it moved, switches to it: 1 then |
| `remove_picked_id` | Takes id out of row's picked list, closing the gap |
| `setup_wheel_element` | Sets wheel element n up (as CharScreen_PlacePictures for File 2's list screen): entries 0-8 hidden off the wheel's third place, 9-0x12 hidden on their own ... |
| `set_choice_picture` | Sets choice element 0x5F's picture for kind k from its definition, when that element is in use |
| `setup_rank_elements` | As setup_choice_rank_elements, for the screen's own elements (from D_00568C70): hides 0x23-0x3D, 0-0xC and 0x24-0x3A, then sets 0x3E-0x62 and 0x63 up for the ... |
| `setup_choice_rank_elements` | Sets the choice screen's elements 0x39-0x5D and 0x6A up for the picked entry's rank, and hides 0x4E-0x52 |
| `func_0055B3B0` | Starts each wheel entry's move to the next place (back: the previous one): from and to on the wheel (680 around, entries 40 apart past the end), the step per ... |
| `step_wheel_off_entry` | Steps the wheel off an entry that shouldn't stay picked (9 never moves; 8 only with picks): off one of the two entries the options name once their ids are ... |
| `draw_screen_pieces` | Draws D_0056A030's pieces (u1 and v1 given as sizes) with the resource cache's picture 0xC |
| `start_scene_music` | Starts the music for kind (0 and 1 under the movie, 2 an ADX file picked by pick[1]'s language) and notes how in D_0024B084 (for finish_scene_when_movie_ends) |
| `func_0055BC70` | The pick screen's task step: fades in, runs func_001C2A50 until func_001C2E20 is done, then leaves (or, with gSaveJustLoaded set, sets D_00308092 and the ... |
| `start_recorded_scene` | Starts a recorded scene (rec: stage, two numbers, a letter; stage -1: none, -1): early stages play their music (start_scene_music), later ones show the line's ... |
| `finish_scene_when_movie_ends` | 1 once the screen's movie is over (Movie_IsRunning is 0); it stops the screen's music then |
| `CountRows` | Eight rows, and one more for the picked entries' total when there are any |
| `rebuild_pick_lists` | Rebuilds the pick lists for mode (0 a plain count; 1-3 also take out the ids the options name, and id 0x5B from row 6 while unkACF4 is set), then counts the ... |
| `HasBit` | Returns bit i of a word |
| `func_00561230` | Fills the menu with the player's play time, the points held, nine shares of the counts, the distance, two values the records screen keeps and five shares of ... |
| `fill_character_records_menu` | Fills the menu with the player's records for character id, entry; how many lines |
| `fill_character_entries_menu` | Fills the menu with character id's name line and the entry titles the player has opened; how many lines |
| `func_00561E20` | Fills the menu with the opened items of character id's range and those listed under it, and picks them into the work's rows; how many lines |
| `fill_player_records_menu` | Fills the menu with the player's record counts and the four values of func_350A70; how many lines |
| `list_opened_entries` | Lists player's opened entries (1-0xB) into the work's list; how many |
| `SetScroll` | A scroll bar's knob (len long) and step for n entries, rows shown (most without scrolling) |
| `fill_picked_list` | Fills the picked list (kind) and sets its scroll bar |
| `func_005627B0` | The records menu: back, or one of the two lists (0x20), picked with 1 and 2 |
| `func_00562A20` | A records list's controls, by the page it is on (RW->unk6): pages 0 to 2 are the lists (left and right change the page, up and down scroll or move the cursor, ... |
| `draw_records_menu` | The records menu drawn: its boxes, the picked line lit, title and prompts |
| `func_00563450` | The records list's last page drawn: its boxes, the title, the two prompts, six lines of the list from the top shown, the picked entry's text and the scroll knob |
| `func_005638A0` | The record lists drawn: the frame, the tabs with the picked one lit, the scroll bar, the title, the prompts for the page, then the page's lines (the character ... |
| `LeaveList` | Starts the entries sliding out: the last entry first, as many as the list has |
| `step_main_menu_list` | Runs the main menu's list screen for one frame: the entries slide in one by one, up and down move the cursor, and a button slides them out and picks the next ... |
| `func_00559050` | Select step 15: the wheel of the extra entries (eight places, each with a row of opened entries): turns it, moves along the row, and on confirm takes the ... |

### [listscreen_f2.c](listscreen_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemId` | Returns the id of entry i of a list |
| `Collection_LoadPictures` | Loads the screen's pictures (rescache 0x2600 on) from its packed file |
| `Collection_FreeModels` | Frees the screen's models (those it made when keep is 0) and its textures |
| `Collection_ResetView` | The view's start: the eye 550 back, looking at 105 up |
| `func_00549BB0` | Starts the count from the points (at most 999999999), then runs it |
| `Shop_RunState` | The shop screen's frame: opens (its drawing turned on), waits, then runs its state |
| `Shop_DrawScreen` | The shop screen's drawing callback: its frame, then by state the lists, the picked entry's text and cost, or the windows over them |
| `Shop_ChangeList` | Moves to the next or previous list (five of them), keeping the picked row and its page in range |
| `Shop_BrowseStep` | The browsing state: the left stick's directions move the pick (4, 8 by one, 1, 2 by a row of eight), 0x800 and 0x400 the list, 0x20 opens the picked entry, ... |
| `Shop_BuyStep` | The buying screen: opens its window, asks, counts the points down, closes |
| `Shop_ConfirmPurchase` | The yes/no prompt: buys when the points cover the cost (the count down's speed from it), else says no |
| `Shop_CountPointsDown` | One step of the points counting down to unk34; button 0x20 jumps there |
| `Shop_AnimateWindow` | The window's opening (closing 0) or closing animation; 1 when done |
| `Shop_DrawPrompts` |  |
| `Shop_DrawScrollBar` | A scroll bar: a knob of rows - steps blocks (at least one) at x, placed pos of the way down h from y |
| `Shop_DrawLeavePrompt` |  |
| `Shop_DrawTabs` | The list tabs: all five dim, then the picked one's two pictures lit |
| `func_0054B2A0` | The shop's list drawn: the window, the tabs, the list's title, the scroll bar, the cursor, and the page's sixteen entries in two rows of eight, each with its ... |
| `Shop_DrawBuyWindow` |  |
| `func_0054BC60` |  |
| `Shop_PicturesStep` | The items' screen: opens, picks a group, then one of its rows, shows it, closes |
| `Shop_ShowItem` |  |
| `At16` | Returns halfword i of a table |
| `Shop_SoundPlayerStep` | The unlocked items' screen: picks one and its setting, and applies it (those below 6 after a fade) |
| `Shop_LeaveStep` | The leaving prompt: yes fades out and leaves the shop, no goes back |
| `Shop_ApplyAndLeave` | Leaving the shop: applies the bought items (rows 1 and 4), saves if anything changed, then fades out |
| `Shop_DrawPictures` |  |

### [record_tables_f1.c](record_tables_f1.c)

**File 1 only.**

### [record_tables_f2.c](record_tables_f2.c)

**File 2 only.**

### [wheel_pictures_f2.c](wheel_pictures_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `fill_wheel_pictures` | Fills the wheel's pictures, elements 9 on, from two entries before the picked one around to it, and the one in the middle (element 19); hides elements 0-8 |

Made by `tools/signs.py`.
