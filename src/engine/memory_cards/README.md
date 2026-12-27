# Memory cards

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **memory cards**

**This folder:** Saving to and loading from memory cards.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [card_jobs.c](card_jobs.c)

| Function | What it does |
|---|---|
| `mc_sync` | 0 when the last memory card command has finished, -1 while it runs |
| `mc_check_card` | Is there a card in the port? Returns -1 while checking, else the card state: 0 none, 1 there, 2 just put in, 3 not formatted (then it counts the card as empty, ... |
| `mc_check_file` | Looks for the save's file: 0 found, 1 not there, 3 no save directory, 2 error |
| `mc_read_file` | Reads the save's file into mc->buf: 0 done, 1 error |
| `mc_mkdir` | Makes the save directory (an existing one is fine), then sets its attributes when the save's layout asks for it (McJob.setAttributes) |
| `mc_create_file` | Creates the file mc->path: 0 done, 1 failed, -1 while busy |
| `mc_write_file` | Writes mc->size bytes at mc->buf to the file mc->path |
| `mc_delete_file` | Deletes the file mc->path |
| `mc_format` | Formats the card: 0 done, 1 failed, -1 while busy |
| `mc_unformat` | Unformats the card |
| `mc_delete_dir` | Deletes the save directory: its files one at a time (while deleteFiles is set), then the directory |
| `mc_get_dir` | Lists the directory mc->path into mc->buf: 0 done, 1 the call or the command failed, -1 while busy |
| `McActInit` | File 2 also keeps the layout's fifth file's name (the directory it works in) |
| `McActMain` | Runs one step of the current memory card job |
| `McActStopSet` | Ends the current memory card job |
| `mc_act_stop` | Job 0: idle |
| `mc_act_return` | Ends the memory card job once its result is set (a result of -1 means still running) |
| `McActCheckSet` | Starts job 1 (check the card in port 0) |
| `mc_act_check` | Job 1: checks the card in each port in turn |
| `McActLoadSet` | Starts job 2: load the save from the card in port into buf |
| `mc_act_load` | Job: checks that the save file is there with the right size and reads it |
| `McActSave0Set` | Starts job 3: check for the save and read it into buf |
| `mc_act_read_or_check_room` | Job (File 2): reads the save file if there is one, and if not, checks that the card has room to make it |
| `mc_act_save0` | Job 3: load the save (with flags 0 only check it's there) |
| `McActSaveSet` | Starts job 4, which writes each used file of the save layout to the card (mc_act_save) |
| `mc_act_save` | Job 4: writes the save: the directory, then each of the layout's files (replacing one of the wrong size) |
| `McActFormatSet` | Starts job 5: format the card in port |
| `mc_act_format` | Job 5: formats the card; the result is 0 when done, MC_BROKEN when it failed |
| `mc_act_unformat` | Job 6: unformats the card; the result is 0 when done, MC_BROKEN when it failed |
| `mc_act_delete` | Job 7: deletes a save: checks the card, finds the save's file and deletes its directory |
| `mc_act_remove` | Memory card job that deletes the save directory and reports success or failure |
| `McActListSet` | Starts job 9: list the directory dir of the card in port into buf |
| `mc_act_list` | Job step: lists the directory once the card is there; the result is the number of entries |
| `McActResult` | Returns the result code of the current memory card job |
| `McActConChk` | The state of the card in a port: 0 none, 1 ok, 2 just put in, 3 unformatted |
| `McActNewClr` | Forgets which ports had a card put in |
| `McActNewChk` | Nonzero when the card in a port was changed since McActNewClr |
| `compute_card_clusters_needed` | Takes the file offsets and sizes from a packed file (a count, then {offset, size} pairs) into the current layout's files 1-4 (File 2: 0-3) and returns the ... |
| `fill_card_icon_sys` | When the layout uses file 4, fills in the save's icon.sys (file 4 in File 1, file 0 in File 2): title, icon file names, background and lights |
| `close_card_sockets` | Deletes each port's sceMc2 socket and ends the library |

### [card_sockets_f1.c](card_sockets_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `MemcardInit` | Clears the memory card work and opens a card socket for each port |

### [card_sockets_f2.c](card_sockets_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MemcardInit` | Clears the memory card work and opens a card socket for each port |

### [save_data.c](save_data.c)

| Function | What it does |
|---|---|
| `BcdToDec` | Binary-coded decimal to a number |
| `pack_card_timestamp` | The console's clock (BCD) as a save stamp: weekday, second, minute, hour, day, month, year |
| `fill_save_header` | Copies the options and the autosave switch into the save image's header |
| `reset_save_image` | Clears the first 64 KB of the save image's sections and copies the game records to their start |
| `write_suspended_game_to_save` | Copies the suspended game, and whether there is one, into the save image |
| `write_update_patch_to_save` | Copies the update patch and its header into the save image |
| `build_save_image` | Builds the save image in buf1 (time stamp, options, game records, suspended game, update patch) and scrambles it |
| `read_options_from_save` | Puts the saved options back and applies them, with the autosave switch and whether there is a suspended game |
| `read_game_records_from_save` | Puts the saved game records back |
| `read_suspended_game_from_save` | Puts the saved suspended game back |
| `read_update_patch_from_save` | Puts the saved update patch and its header back |
| `unscramble_and_read_save_image` | Unscrambles the save image in buf2 and puts each of its sections back; -1 when it is not a good save |
| `clear_suspended_game_from_menus` | Clears the suspended game when the save screen was opened from the boot check or the title menus (modes 0 and 1); the other modes keep it |
| `scramble_save_image` | Scrambles the save image: header (magic 0x6756, key, sum of the plain halfwords), then each halfword xored with a key that steps through key \* 0xB0 mod 0xFF53 |
| `unscramble_save_image` | Unscrambles the save image: 0 good, -1 not a save, -2 the sum is wrong |

### [save_screens.c](save_screens.c)

| Function | What it does |
|---|---|
| `func_001C2A50` | Clears the card work area in the load buffer, lays out its sub-buffers and places the screen's text |
| `func_001C2E20` |  |
| `func_001C0940` | Clears the card work area in the load buffer and lays out its sub-buffers |
| `save_screen_overwrite` | Saves over what is on the card: takes the card's extra sections over first, asks before writing or formatting |
| `save_screen_load_take_over` | Loads the save from the card and, after asking, takes its extra sections over |
| `func_001C0C20` | File 1's save screen runner, once a frame: first picks the screen for the work's mode (0 to 4) and kind, then runs it; returns 0 when the screen ends |
| `save_screen_check_memory_card` | Save-data screen, mode 0 (boot): check the memory card in slot 1 |
| `save_screen_loading` | Screen 3: loading: reads the save, asks, loads it and takes it in |
| `save_screen_load_and_rewrite` | File 1's screen 7: checks the card and loads the save |
| `save_screen_load_from_select` | File 1's screen 6: loads the save from the select screen |
| `decide_button_pressed` | 1 when the decide button (PAD_OK) is pressed: the menu buttons in mode 3, otherwise the work's own |
| `func_001C4810` | File 2's screen 2, saving (case 2 of SaveScreen_RunF2; File 1's is SaveScreen_Saving): checks the card, asks, formats as needed, writes and signs the save ... |
| `save_screen_load_flags` | Loads the flag block from the card and takes its flag sets over |
| `save_screen_rewrite` | Loads the save block from the card, asks, and writes it back |
| `draw_card_screen_message` | File 2's form of draw_card_message, for the card screen on show: it also takes the %t mark, and draws every line of the text that follows |
| `draw_save_summary_panel` | Draws the panel about the save being asked about: who, what it holds, three comment lines and the play time |
| `save_screen_ask_quit_unsaved` | File 1's screen 8: asks whether to leave without saving |
| `save_screen_ask_quit_unloaded` | File 1's screen 9: asks whether to leave without loading |
| `draw_card_message` | Draws the current message |
| `draw_yes_no_choice` | Draws the yes/no choice, the chosen one in red |
| `clear_loaded_save` | Empties the save read from the card: its first part and the block at 0x8390 |
| `save_screen_clear_name` | Clears the name in the save on the card: reads the save, says so when it holds no name, asks, and writes the save back without it |
| `check_save_name_settings` | Returns -1 when one of the 16 settings beside the save's name is out of range (0 to 2), otherwise 0 |
| `count_save_name_bytes` | Counts the bytes in use in the save's name |
| `load_network_card_icon_asset` | Reads the save pack (gSaveIconPackName) into buf, waiting for it, and takes the save's files from it |
| `read_card_icon_asset` | Loads file name into buf through ADXF, waiting for it, then takes the save's files from it |

### [save_screens_saving.c](save_screens_saving.c)

| Function | What it does |
|---|---|
| `save_screen_checked_save` | File 2's screen 5 (its screen runner, func_001C2E20, is still unfinished): saving: checks the card, asks before writing or formatting, then writes the save |
| `save_screen_saving` | File 1's screen 2: saving: checks for a save to replace, asks, formats or deletes as needed, and writes |
| `save_screen_confirmed_save` | File 1's screen 5: saving with the player's confirmation: checks the card, asks one of three questions, then formats and writes |
| `save_screen_automatic_save` | File 1's screen 4: the automatic save: reads the save first, then writes it back; failures turn it off |

Made by `tools/signs.py`.
