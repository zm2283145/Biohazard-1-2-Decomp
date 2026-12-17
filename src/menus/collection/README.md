# Collection

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **collection**

**This folder:** The Collection menu, its list screens and unlock flags.

Built into DEMO.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [charsync_f2.c](charsync_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00549B10` | Tells whether bit n of a row of the first flag table (flags_f2.c) is set |
| `func_00549B40` | Tells whether bit n of a row of the second flag table is set |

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
| `step_disc_source_screen` |  |
| `func_00552410` | The records menu drawn: its boxes, the picked line lit, title and prompts (as File 2's func_00563000) |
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
| `build_purchased_sound_collection_rows` | Lists the unlocked entries of D_0055BEF0 and places the cursor on unk6, four lines shown |
| `draw_collection_category_tabs` | The list tabs: all five dim, then the picked list's two pictures lit |

Drafts that do not match the game yet: `MarkerTravel`, `step_brightness_screen`, `build_purchased_movie_groups`, `draw_collection_sixteen_entry_grid_with_lock_and_price_state`.

### [collection_f2.c](collection_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005448B0` | Starts the Collection menu in the task's memory: the shop's work, then its own (D_0024B074) with the draw buffers, and the list file loaded after them with the ... |
| `func_00543C40` | The Collection menu's screen: its title and two entries (the one not picked by sel greyed), the frame (D_005685E0, u1 and v1 given as sizes), the centred ... |
| `func_00543F50` | The Collection menu's task (its step at 2; the work from 0x228): fades in, waits for a choice (buttons 1 and 2 pick, 0x20 takes it, 0x10 leaves), fades out ... |
| `f2_func_00544370` | The Collection's task (its step at 2): sets the menu's work up at 0x228, waits for the task's unk68 before going to the menu (func_00544690), then runs the ... |
| `func_005445A0` | Clears the effect work, sets a collection menu field and loads font 6 |
| `func_005445E0` | Moves the collection menu to mode 2 with the given selection and removes its two draw callbacks |
| `func_00544630` | Moves the collection menu to mode 3 with the given selection |
| `func_00544690` | Moves the collection menu to mode 1 with no selection and marks entry 0 of w as 2 |
| `func_00544B50` | The menu: "COLLECTION" or "DATA CONVERT", the picked one highlighted |
| `func_00544C40` | Sets up the collection screen's work area: clears its counters and reserves its video memory |
| `func_005446C0` | L1 and R1 move between the screens 2 to 6: 1 when one was changed to |
| `func_00544DA0` | Asks for entry i's file: name2118 from D_0056BC80 and the entry's name, or empty |
| `func_00544E20` | The left stick as d-pad bits into stick |
| `LimitHigh` | Keeps \*v from going past max, or below min |
| `SetFloored` |  |
| `KeepCovered` | Moves a picture's place \*v so that its size size still reaches edge |
| `PullBack` |  |
| `func_00544D10` | Moves the second collection list to the first one's selection and starts its draw callbacks |
| `func_005458B0` | Draws collection menu parts picked by its step |
| `DrawMenuLines` | The NULL-ended lines from (x, y), 0x16 apart |
| `func_00545700` | The menu's frame at (x, y): its boxes, the first w by h, then its lines |
| `func_00545F80` | Draws the collection menu: the list (func_0054B0A0), the frame, in step 4 its picture, and unless unk3D is 2 the menu's boxes for unk3C and (unless unk3D is 1) ... |
| `func_00545940` | Sets up the collection menu's entry list and registers its draw callback |
| `func_005459A0` | Moves the second collection list to the first one's selection and removes two draw callbacks |
| `func_00545A20` | Takes the picked entry's items (four bytes each) into the menu; how many |
| `func_00545B20` | The Collection's preview screen (D_0024B074->unk8 is its step): shows the picked entry's items, loading them one model at a time, then turns them (buttons 0x40 ... |
| `func_00545EE0` | Prints the picked entry's text |
| `func_00546290` | Moves the queued file request on: opened, read in the background, copied unless unk20F4 |
| `func_00546480` | Takes slot's loaded picture: its size and pixels, halving the CLUT's alphas to the GS's range |
| `func_005466E0` | Draws the picture's GS packet (two buffers in turn) when there is one |
| `func_005461D0` | Starts a request for a slot, unless one is already running |
| `func_00546240` | Returns the state of a slot's request: 0 loading, 1 loaded and -1 for none or unknown |
| `func_005463F0` | Tells whether the confirm button was pressed in the collection menu |
| `func_00546420` | Closes the collection menu: frees its memory, stops the music streams and resets its pointer |
| `func_005467E0` | The GS packet that sends the picture's 256-colour CLUT |
| `func_00546820` | The GS packet that sends slot unk54's pixels (PSMT8) |
| `func_00546590` | Builds both draw packets for slot unk54's picture once it is loaded |
| `func_005467A0` | Applies the same step to each of the two lists of the collection menu |
| `func_0054D140` | Copies the second list's row i's two texts into the screen's |
| `func_0054D770` | Marks entry i's picture (its bytes 0xC and 0xD) in D_00311D38 |
| `func_0054D7E0` | Marks the files that entry i's items unlock in the system save (bits from 0x10) |
| `func_0054D8C0` | Sets bit n of the second unlock byte |
| `func_0054D8F0` | Sets bits in the first unlock byte |
| `func_0054DC70` | The same as func_0054D140 for the first list |
| `func_0054E2C0` | Lists the unlocked items of D_00565450 (row 3 of D_0031313C), keeping the picked one in view |
| `func_0054E9F0` | Loads the picture file D_0056C030 names with D_003137BA (D_0056C040) to \*out, 0 when it fails |
| `func_0054EA60` |  |
| `func_0054ED50` | Appends src's records to dst, moving their offsets (0xFFFF: none) to dst's base; an empty last record of dst's is dropped first |
| `func_0054EE50` | Reads a packed file's header into t: its base at 0x20, then past n blocks of two chunk lists each to the record count and records |
| `func_0054EED0` | Once a frame while a movie plays: shows the next subtitle on its frame and ends the box |
| `func_0054F130` | Once a frame: counts frames (two at 30 fps) and runs the notice's timer |
| `func_0054F480` | The message box (D_00568AE0's pieces, u1 and v1 given as sizes) and its three lines (unkC: the second three) |

Drafts that do not match the game yet: `func_00544EB0`.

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
| `func_005499D0` | Tells whether bit n of a row of the first flag table is set |
| `func_00549A20` | Tells whether bit n of a row of the second flag table is set |
| `func_00549A70` | Sets bit n of a row of the second flag table |
| `f2_func_00549AC0` | Clears bit n of a row of the second flag table |
| `func_00551700` | Returns bit n of a row of the third flag table |
| `func_00551740` | Returns a halfword from a flag record, picked by row, block, entry and index |
| `func_00551780` | Returns a value from a flag record, picked by row, block and index |
| `func_005517C0` | Returns bit n of a flag array |

### [gallery_caption_tables_f1.c](gallery_caption_tables_f1.c)

**File 1 only.**

### [lists_f2.c](lists_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005518F0` | Sets element e up from picture d, kept as its starting place too |
| `func_00551840` | Makes the screen's work (0xAD00 bytes, 64-byte aligned past the loaded file), with task's pointer and two saved values, and starts its textures |
| `func_005520A0` | Adds id to row's picked list unless it is there; full lists stay |
| `func_005533E0` | Returns 1 or 2 for list modes 3 and 6, and 0 otherwise |
| `func_00554830` | Returns 1 or 2 for list modes 6 and 7, and 0 otherwise |
| `func_005553D0` | Returns entry i of a row of a list |
| `func_005553F0` | Which unlock file's id is n - 1 (-1: none) |
| `func_0055C210` | Stops the sound, by D_0024B084 (0 or 1: waits for func_0034A290, stopping with restore_channel_level_and_unpause when 1; 2: stops by D_0024B088's steps); 1 ... |
| `func_0055C590` | Saves the options for the screen (File 2's func_00549A50 puts them back), keeping them in range, then puts them back |
| `func_0055C710` | Puts the options the screen saved back (File 2's func_00549A50) |
| `func_00560350` | Runs one of two draw steps, by the list's page, when the title screen is past its first step |
| `func_00549690` | File 2's options screen: sets its work up from the task (keeping the option unk3D and picking itemCount and extended by flag 0x52 and D_003137B1), runs it ... |
| `func_0054CBB0` | File 2's demo screen pages: sets its work up, runs the pages (func_0054C370) until page 100, then goes back to the title; the background scrolls meanwhile |
| `step_options_menu` |  |
| `func_00549AC0` | Clears the screen work's counters (the same function as in the shared title.c, which File 2 leaves out) |
| `func_0055CB80` |  |
| `func_0055E310` | The screen position screen: Circle (0x10) accepts, 0x4000 centres; held left and right (4, 8) move it across, up and down (1, 2) down in twos; on leaving, a ... |
| `func_0055DC20` | The sound screen: Circle (0x10) accepts, 0x4000 restores the defaults; up and down pick output, music and effect volume, left and right change them (applied at ... |
| `func_0055D520` | The two-line settings screen: Circle (0x10) accepts, 0x4000 restores the defaults, up and down pick a line, left and right change it (turning vibration on ... |
| `func_0055E5B0` | The screen position screen: its boxes, a centred title and two lines, then the position across and down (down shown halved) |
| `LowerBrightness` | One step down or up for a value off (its distance from 0x80), kept within 0x39..0xA3: below the centre a step is two, above it one; at the centre down is two ... |
| `RaiseBrightness` |  |
| `func_0055CE10` | The brightness screen: Circle (0x10) accepts, 0x4000 centres; left and right (4, 8) move the value; on leaving, a changed brightness is kept and applied |
| `func_0055E7F0` | The three-line data screen: Circle (0x10) leaves; 0x20 on line 0 or 1 asks about it (func_001C2A50), up and down move, and line 2 is a switch (D_00313866) that ... |
| `func_0055EB50` | The data screen: in the menu steps its two answer boxes (the picked line's lit) and lines 0-2 and 6; in the asking steps the frame and the question for the ... |
| `func_0055EF20` | The confirmation prompt: draws it (func_0055F0D0) once faded in, picks with left and right (D_00313867), Circle (0x10) accepts; then fades out and leaves ... |
| `func_0055F0D0` | A confirmation prompt's boxes and lines (D_00313867 picks the second set) |
| `CentreX` | Where msg starts to stand centred, 10 pixels a character |
| `func_0055F250` | The question screen: three title lines, the two answers (the picked one by yes) and four lines under them |
| `func_0055F4C0` | The yes/no steps: fade in, choose (8 and 4 switch, 0x20 takes it), fade out, then act |
| `func_0055F650` | Shuts the machine's services down and loads another program |
| `func_00560630` | A page's boxes (six past page 10, else fifteen) and its title (get_hdd_install_msg_group 0x10) |
| `func_00560730` | A page of the demo: its boxes, the bar (page 10 has none), the two prompts and the heading (as File 1's func_0054CEC0) |
| `func_0054B8E0` | Draws value in digits (D_005658C0[22]'s picture ids from 0x15), right to left |
| `func_00552250` | Lists, per row, the entries (1-7) whose bit the system save's byte 8 + row has; all rows are first emptied, and step 10 keeps them empty until something was ... |
| `StartWheelMove` | Starts the wheel moving to the new entry |
| `func_00558EB0` | When the wheel's row has no picks, steps to the next row (back: the previous one) and, if it moved, switches to it: 1 then |
| `func_00558FB0` | Takes id out of row's picked list, closing the gap |
| `func_0055B570` |  |
| `func_0055AF60` | Sets wheel element n up (as func_00544FA0 for File 2's list screen): entries 0-8 hidden off the wheel's third place, 9-0x12 hidden on their own places, and the ... |
| `func_0055B7C0` |  |
| `func_00551FC0` | Starts choice element 0x5F's picture for kind k, when that element is in use |
| `func_0055ABE0` | As func_0055ADF0, for the screen's own elements (from D_00568C70): hides 0x23-0x3D, 0-0xC and 0x24-0x3A, then sets 0x3E-0x62 and 0x63 up for the picked entry's ... |
| `func_0055ADF0` | Sets the choice screen's elements 0x39-0x5D and 0x6A up for the picked entry's rank, and hides 0x4E-0x52 |
| `func_0055B260` | Fills the wheel's pictures, elements 9 on, from two entries before the picked one around to it, and the one in the middle (element 19); hides elements 0-8 |
| `func_00552060` | The sum of the eight counters at 0x8B40 |
| `func_00555E70` | Steps the wheel off an entry that shouldn't stay picked (9 never moves; 8 only with picks): off one of the two entries the options name once their ids are ... |
| `func_0055BB20` | Draws D_0056A030's pieces (u1 and v1 given as sizes) with the resource cache's picture 0xC |
| `func_0055BE10` | Starts the music for kind (0 and 1 under the movie, 2 an ADX file picked by pick[1]'s language) and notes how in D_0024B084 (for func_0055C190) |
| `func_0055BF40` | Starts a recorded scene (rec: stage, two numbers, a letter; stage -1: none, -1): early stages play their music (func_0055BE10), later ones show the line's ... |
| `func_0055C190` | Stops the screen's music once its movie is over (func_0034A2F0 is 0): 1 then |
| `func_00552120` | Flag n of D_00311D40 |
| `func_00552160` | Empties the pick lists and, unless step 0xA with nothing, lists the opened entries |
| `CountRows` | Eight rows, and one more for the picked entries' total when there are any |
| `func_00556020` | Rebuilds the pick lists for mode (0 a plain count; 1-3 also take out the ids the options name, and id 0x5B from row 6 while unkACF4 is set), then counts the ... |
| `HasBit` | Returns bit i of a word |
| `func_00561850` | Fills the menu with the player's records for character id, entry; how many lines |
| `func_00561C30` | Fills the menu with character id's name line and the entry titles the player has opened; how many lines |
| `func_005620F0` | Fills the menu with the player's record counts and the four values of func_00350A70; how many lines |
| `func_00562490` | Lists player's opened entries (1-0xB) into the work's list; how many |
| `SetScroll` | A scroll bar's knob (len long) and step for n entries, rows shown (most without scrolling) |
| `func_00562550` | Fills the picked list (kind) and sets its scroll bar |
| `func_005627B0` | The records menu: back, or one of the two lists (0x20), picked with 1 and 2 |
| `func_00563000` | The records menu drawn: its boxes, the picked line lit, title and prompts |
| `func_00552B70` | Sets a menu entry's step to 9 and clears its two counters |
| `func_00552B90` | Sets a menu entry's step to 10 and clears its two counters |
| `func_00552BD0` | Sets a menu entry's step to 12 and clears its two counters |
| `func_00552BF0` | Puts the actor in action 13, substate 0 |
| `LeaveList` | Starts the entries sliding out: the last entry first, as many as the list has |
| `step_main_menu_list` | Runs the main menu's list screen for one frame: the entries slide in one by one, up and down move the cursor, and a button slides them out and picks the next ... |

Drafts that do not match the game yet: `func_00554870`, `Travel`, `func_0055D0C0`, `func_0055DF80`, `func_0055B3B0`, `func_0055BC70`, `func_00561E20`.

### [listscreen_f2.c](listscreen_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemId` | Returns the id of entry i of a list |
| `func_005447E0` | Loads the screen's pictures (rescache 0x2600 on) from its packed file |
| `func_005485F0` | Frees the screen's models (those it made when keep is 0) and its textures |
| `func_00548840` | The view's start: the eye 550 back, looking at 105 up |
| `func_00549BB0` | Starts the count from the points (at most 999999999), then runs it |
| `func_00549C50` | The shop screen's frame: opens (its drawing turned on), waits, then runs its state |
| `func_00549DA0` | The shop screen's drawing callback: its frame, then by state the lists, the picked entry's text and cost, or the windows over them |
| `func_0054A000` | Moves to the next or previous list (five of them), keeping the picked row and its page in range |
| `func_0054A460` | The browsing state: the left stick's directions move the pick (4, 8 by one, 1, 2 by a row of eight), 0x800 and 0x400 the list, 0x20 opens the picked entry, ... |
| `func_0054A7F0` | The buying screen: opens its window, asks, counts the points down, closes |
| `func_0054A950` | The yes/no prompt: buys when the points cover the cost (the count down's speed from it), else says no |
| `func_0054AAF0` | One step of the points counting down to unk34; button 0x20 jumps there |
| `func_0054AB90` | The window's opening (closing 0) or closing animation; 1 when done |
| `func_0054AD70` |  |
| `func_0054AE10` | A scroll bar: a knob of rows - steps blocks (at least one) at x, placed pos of the way down h from y |
| `func_0054AF20` |  |
| `func_0054B150` | The list tabs: all five dim, then the picked one's two pictures lit |
| `func_0054B990` |  |
| `func_0054C590` | The items' screen: opens, picks a group, then one of its rows, shows it, closes |
| `func_0054C930` |  |
| `At16` | Returns halfword i of a table |
| `func_0054CCB0` | The unlocked items' screen: picks one and its setting, and applies it (those below 6 after a fade) |
| `func_0054D550` | The leaving prompt: yes fades out and leaves the shop, no goes back |
| `func_0054DA50` | Leaving the shop: applies the bought items (rows 1 and 4), saves if anything changed, then fades out |
| `func_0054DCE0` |  |

Drafts that do not match the game yet: `func_0054BC60`, `func_0054C2F0`.

### [record_tables_f1.c](record_tables_f1.c)

**File 1 only.**

### [record_tables_f2.c](record_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
