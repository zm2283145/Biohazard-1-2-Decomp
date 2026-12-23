# Network settings

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **network settings**

**This folder:** Setting up the network connection.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [help_layout_tables_f1.c](help_layout_tables_f1.c)

**File 1 only.**

### [help_layout_tables_f2.c](help_layout_tables_f2.c)

**File 2 only.**

### [help_page_tables_f1.c](help_page_tables_f1.c)

**File 1 only.**

### [help_page_tables_f2.c](help_page_tables_f2.c)

**File 2 only.**

### [isp_label_tables_f1.c](isp_label_tables_f1.c)

**File 1 only.**

### [isp_label_tables_f2.c](isp_label_tables_f2.c)

**File 2 only.**

### [net_err_label_tables_f1.c](net_err_label_tables_f1.c)

**File 1 only.**

### [net_err_label_tables_f2.c](net_err_label_tables_f2.c)

**File 2 only.**

### [network_front_end.c](network_front_end.c)

| Function | What it does |
|---|---|
| `func_00596D80` | Always 1 |
| `connect_to_network` | Brings the network up: shows the connecting window, then connects until it is up or has failed |
| `set_network_start_flags` | Sets the network screens' start-up flags from the saved network byte, and returns it |
| `open_portal_page` | Opens the portal's top page in the browser and runs the browser until it ends: 1 or 2 when it was left with or without a reason in page, -1 when it failed |
| `go_to_lobby` | Goes on to the lobby: after the wait its caller set, in frames, releases the network screens' pictures and starts the lobby, then runs the lobby's frame each ... |
| `func_00598800` | Always 1 |
| `disconnect_from_network` | Leaves the menus (a fade, the small movie behind them stopped), then disconnects from the network; 1 once the disconnection has finished |
| `leave_net_menus` | Leaves the menus: starts fade 7, stops the small movie after 20 frames and ends the fade 10 frames later; 1 once done |
| `init_card_work` | Sets the memory card work up, with 1 |
| `start_card_save` | Starts saving `data` to the memory card in slot 1, as a new save (libmc's McActSave0Set) |
| `run_card_job` | Runs the memory card job for a frame |
| `start_card_load` | Starts loading from the memory card in slot 1 into `data` (McActLoadSet) |
| `save_net_settings` | Copies the network settings to dst, puts their flags right and starts saving them |
| `start_card_check` | Starts the check of the memory card |
| `step_card_check` | Runs one step of the memory card job and returns the card check's result for slot 1 |
| `start_card_format` | Starts formatting the memory card in slot 1 |
| `measure_save_size` | Works out how much room the save needs |
| `open_lobby_afs` | Opens the archive lobby.afs |
| `run_front_end_task` | The front end's task: its set-up, then its frames |
| `init_front_end_task` | The front end task's set-up: fonts, textures, network, sound archive, dictionary and the browser's work, with the network settings cleared |
| `run_front_end_frame` | The front end task's frame: reads the USB keyboard and runs the network screens |
| `dispatch_net_frontend_reentry` | The task for coming back to the front end: its set-up, then its frames |
| `init_net_frontend_reentry` | The set-up of coming back to the front end: loads what it needs, closes the connection, then starts the lobby |
| `load_net_pictures` | Loads the eight pictures of the network screens from one packed file, six into the first cache and two into the second, reusing any already cached |
| `clr_set_work` | Releases the network screens' pictures |
| `start_game_from_lobby` | Starts the game from the online lobby: copies the room's scenario and settings into the start-up cache the offline game reads, releases the lobby's pictures ... |
| `start_frontend_movie` | Starts the small movie behind the menus, unless it is on |
| `restart_frontend_movie` | Starts the small movie behind the menus and its frame count |
| `stop_frontend_movie` | Stops the small movie, if it is on |
| `pause_frontend_movie` | Stops the small movie but leaves it marked as on, so that run_front_end_frame starts it again; with none on, clears its frame count |

### [network_save_dialog.c](network_save_dialog.c)

| Function | What it does |
|---|---|
| `func_00591C00` | Always 1 |
| `func_00591C10` | Empty |
| `func_00591C20` | Empty |
| `save_and_check_net_settings_card` | Saves the network settings block to the memory card, loads it back, checks its option flags and copies it to the settings; shows the card error's message on failure. 1 when done, -1 after an error (File 1 only) |
| `func_00593730` | Always 1: the card in `port` is taken to be ready |
| `dnas_connect_state_machine` | The memory card part of the DNAS connection: saves the icon and the settings block and checks the card again; when the card is missing, full or changed it says why and waits for a card before trying again. 1 when saved, -1 when given up (File 1 only) |
| `run_card_screen` | Runs the main program's memory card check and save screens for the network: 0 while they run, 1 when they ended well, -1 when the card reported an error |
| `dialog_open_set` | Opens a dialog on the save screen: remembers which step comes afterwards and which message to show, then moves to the step that opens the dialog |
| `dialog_close_set` | Closes the save screen's dialog, then goes on to `step` |
| `save_net_settings_lobby_screen` | The lobby's save of the network settings: copies them into the save buffer, checks the card and saves the icon and the settings, with the lobby's message windows for each stage and each card error; 1 when saved, -1 when given up |
| `run_net_settings_menu` | The four-way network settings menu: each device entry needs its device loaded, the third needs the network to have been up, the fourth edits the name (checked before it is kept) and opens the save menu; the entry plus 1 when the screen closes, -1 for cancel |
| `check_card_and_save_net_settings` | Checks the memory card before the network settings are saved: offers to create the save, format an unformatted card or free space, and says when there is no card; 1 when saved, -1 when given up |
| `run_net_settings_save_menu` | The network settings save menu: picks the save slot, then saves through the main program's card job, asking whether to format, overwrite or try again after each card error; 1 when saved, -1 when given up |
| `save_net_settings_card_screen` | The network settings save screen: checks the card, saves the icon and the settings with a dialog for each stage, and shows the card error's message when one fails; 1 when saved, -1 when given up (File 1 only) |
| `mc_bs_chg` | Turns a message number of the save screen's dialog into the browser's error number; 0 for the messages that have none |

### [network_screens.c](network_screens.c)

| Function | What it does |
|---|---|
| `close_net_screens_when_ready` | Once the network screens are set up, stops drawing all their parts and returns 1; returns 2 before that |
| `net_ready_flag_get` | 1 once the screens are ready, 2 before that |
| `run_net_start_menu` | The network start screen's three-way menu: the cursor skips the entries that are off; returns the entry picked plus 1, -1 for cancel (File 1 only) |
| `run_dnas_reconnect_yes_no` | Asks yes or no and, on yes, clears 20 bytes of the settings block (kept, and put back on failure) and runs the DNAS connection; 1 when done, -1 otherwise (File 1 only) |
| `run_join_yes_no` | The join screen's yes or no question: opens the dialog once the screens are ready, with the cursor on no, moves it with up and down, and fades the screen out ... |
| `run_network_start_steps` | Brings up the network before its screens |
| `run_net_patch_screen` | The update patch screen at the network start: loads the settings and the patch from the card and checks and applies it; when the card has none, or another disc's, offers to fetch it over DNAS, check it, save it to the card and apply it; 1 once the patch is in, -1 when given up |
| `ms_net_patch_set_init` | Clears two steps of the network screens and marks the screens as ready |
| `is_fade_step_done` | Always 1 |
| `play_cursor_sound` | Plays the sound of a moved cursor |
| `play_confirm_sound` | Plays the sound of confirm |
| `read_pad_presses` | Every button pressed this frame, with the repeats of held ones |
| `LoginPad_Held` | The buttons pressed this frame on controller 1 (both of its pressed words), or 0 for another controller |
| `net_shot_ok_ck` | Whether confirm (circle) was pressed this frame; plays the confirm sound when it was |
| `net_shot_ng_ck` | Whether cancel (cross) was pressed this frame; plays the cancel sound when it was |
| `is_confirm_pressed` | Whether confirm was pressed, with its sound |
| `is_cancel_pressed` | Whether cancel was pressed, with its sound |
| `cursor_index_step` | The cursor after the directions in pad: 1 moves it up and 2 down, from 0 to max |
| `net_yesno_operation_move` | Moves the cursor of a yes or no list with up and down |
| `Net_work_move` | Empty |
| `Net_trans_set` | The network screens' draw step for one frame |
| `Net_fade_check` | Whether the full-screen fade is still going on |
| `Net_fade_kill` | Clears the fade state and the pause work |
| `Net_fade_execute` | Starts a full-screen fade of one of two colours, picked by id: `in` 1 fades towards the colour and 0 away from it, over half of `frames` |
| `load_text_page` | Releases the scene and loads font 6 for a page of text |
| `Net_all_reset` | Draws no part of the network screens any more |
| `reset_net_screens` | Clears everything the network screens draw with (Net_all_reset) |
| `Net_work_init_all` | Empty |
| `Net_setBGcolor` | Empty |
| `Net_McWorkInit` | Sets the memory card work up, with 1 |
| `func_0058D760` | Empty |
| `Net_demo_camera_set` | Empty |
| `NetScreens_DrawField` | Draws text field id of the network settings screens: the name, the ID and a star for each character of the password, the mode, the ID number, the countdown, the server's message, the name being edited, the error code and the patch version |
| `Ncm_spr_kill_all` | Draws nothing more |
| `Ncm_spr_kill_all_ex_BG` | Draws nothing but the background |
| `Ncm_spr_kill` | Stops drawing the parts in flag |
| `Ncm_spr_kill2` | Stops drawing the parts in mask |
| `Ncm_spr_BG_set` | Empty |
| `Ncm_spr_TITLE_set` | Draws the title |
| `Ncm_spr_set_diarog_b` | Draws the large dialog |
| `Ncm_spr_set_diarog_m` | Draws the middle dialog |
| `Ncm_spr_set_diarog_s` | Draws the small dialog |
| `Ncm_spr_MESS_SET` | Draws the messages |
| `Ncm_spr_MENU_SET` | Opens the first menu's window from the start of its opening animation; a and b are kept for the draw step, and what they set in the window is not worked out |
| `open_first_window` | Draws part 0x200, the first window, from the start of its opening |
| `Ncm_spr_D_MENU_set` | Opens the second menu's window from the start of its opening animation, keeping a and b for the draw step as Ncm_spr_MENU_SET does for the first menu |
| `Ncm_spr_CON_AN_set` | Draws the connecting window from its start |
| `Ncm_spr_PRG_BAR_set` | Shows the progress bar |
| `Ncm_spr_DNAS_set` | Shows the DNAS disc check's screen, with its animations restarted |
| `Ncm_spr_DNAS_ERR_set` | Shows the DNAS disc check's error |
| `Ncm_spr_SVAE_GAME_set` | Shows the screen's save-game part (Capcom spells it SVAE) |
| `set_unused_net_part` | Sets a part bit (0x20) that the draw routine never tests, so it shows nothing |
| `Ncm_mssage_disp_req` | Has message id drawn this frame, as kind 0: 0x1F and 0x29 to 0x38 go to the first list, the others up to 0x98 (File 2: 0x99) to the second |
| `Ncm_err_mssage_disp_req` | Has error message id, 1 to 13, drawn this frame: kind 3 in the second list |
| `Ncm_menu_disp_req` | Has item id drawn this frame as kind 1: 0 to 2 go to the first list, 3 to 12 to the second |
| `queue_net_item_kind2` | Queues menu item id to be drawn this frame as kind 2: items 3, 4 and 6 go in the first list, the others up to 11 in the second |
| `func_0058E1D0` | Always 0 |
| `func_0058E1E0` | Always 1 |
| `func_0058E1F0` | Empty |
| `func_0058E200` | Empty |
| `clear_settings_load_buffer` | Clears the load buffer's copy of the saved network settings, 7148 bytes |
| `end_net_fade` | Ends the screens' fade at once: the test it asks, is_fade_step_done, always says the fade is done |
| `use_net_picture` | Makes picture i of the network screens the texture drawn with; returns 0 when it is not loaded |

Drafts that do not match the game yet: `func_0058B3D0` (the DNAS disc check screen, 1 word off)
(the settings screens' text fields, 3 words long).

### [network_screens_f2.c](network_screens_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `net_screens_start_stop` | Mode 0 resets the network screens and loads the web page program; modes 1 and 2 call the main program's load_overlay_4_or_6 with 0 or 1 |
| `count_held_button` | Returns 1 once one button (bit 0x8000, not identified) has been held for 30 calls in a row; frames counts them |
| `stub_return_zero` | Always returns 0: a stand-in the game keeps |
| `start_net_screens` | Clears the network screens' work and loads their pictures: File 2's start_net_screens |

### [network_screens_start_and_close_f1.c](network_screens_start_and_close_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_005982C0` | Opens the netcnf library and reads the settings list; -1 on failure, 1 once done |
| `func_00597410` | Closes the netcnf screens and, once the network is ready, resets the sequence's state |
| `run_net_settings_save_screen` | The settings screen's save path: a test save to check the card, then asks whether to save, saves and checks the settings, or says why it cannot; 1 when done, -1 when given up (File 1 only) |

### [network_text.c](network_text.c)

| Function | What it does |
|---|---|
| `ncm_char_length` | The bytes of the first character of s: 2 for a double-byte one, 1 for others, 0 at the end |
| `ncm_get_char_size_num` | Counts the two-byte and the one-byte characters of s, looking at no more than 128 characters |
| `ncm_center_x` | The x that centres s on the 640-dot screen, where a two-byte character is `width` dots wide and a one-byte one half of that |
| `start_net_screens` | Clears the network screens' work and loads their pictures |
| `run_net_screens` | One frame of the network screens: the first call sets them up for task a, the next ones run NetScreens_RunFrame until it returns non-zero, and after ... |
| `NetScreens_RunFrame` | One frame of the network screens: runs the current screen's step and, when it ends, picks the next screen from its result; then moves and draws the menus unless D_0068C5FE stops them |
| `draw_help_page` | Draws help page n's lines |
| `draw_short_help_page` | Draws the lines of short help page n (1 to 13), each at the page's x, or centred when the page gives no x |

### [print_text.c](print_text.c)

| Function | What it does |
|---|---|
| `yn_printf` | Draws s at x, y |
| `yn_set_pal` | Sets the colour of the text printed after it (the second font entry, palette 0) |

### [saved_settings_block.c](saved_settings_block.c)

| Function | What it does |
|---|---|
| `load_net_settings_from_card` | Finds a usable memory card (a test save on port 0, then port 1), loads the saved network settings block and unpacks it; shows the card error's message on failure. 1 when loaded, -1 after an error (File 1 only) |
| `check_option_flags` | Returns -1 when one of the 16 option bytes from 0xC7D of the saved network settings is not 0, 1 or 2, else 0 |
| `NetSettings_Unscramble` | Undoes the scrambling of a saved data block in place; returns -1 for a wrong mark and -2 for a wrong sum |
| `NetSettings_Unpack` | Unscrambles the save data loaded into the work memory and copies its parts into the game's settings and caches; -1 when the block is bad |

### [settings_drawing.c](settings_drawing.c)

| Function | What it does |
|---|---|
| `yn_button_font` | Prints the names of the buttons the screen shows |
| `yn_title_font` | Draws the current screen's title, centred at the top in the title colour |
| `yn_message_font` | Draws the current screen's fields, chosen by the screen's number (the work's byte 0x4D), then that screen's own lines |
| `yn_message_font_sub` | Prints the current screen's lines |
| `yn_connect_font_sub` | The rows of the connection settings list, and the entry in use |
| `yn_hard_font_sub` | Prints the network devices from the first one shown, the ones that are ready |
| `yn_hard_more_font_sub` | Prints the three kinds of connection the list shows |
| `yn_memcard_font_sub` | Prints the two memory card slots, dark when no card is in them |
| `yn_userid_font_sub` | Prints the user ID, and the password as asterisks, each cut at 22 characters with two dots |
| `yn_ipadrs_font_sub` | The four numbers of an address, each in three columns with leading blanks, separated by dots |
| `yn_port_font_sub` | Prints a port number: right-aligned, or all five digits while it is being edited |
| `yn_prname_font_sub` | Prints row n of the settings list: its number and name (cut to len bytes), or that it is not set |
| `yn_adname_font_sub` | Prints text at (x, y) cut to w bytes, or label when text is empty |
| `yn_dialog_draw` | Draws the current dialog's box and, where it has a choice, the cursor on it |
| `yn_dialog_font_sub` | Prints the current dialog's text; yn_dialog_font_memcard gets the line that names the memory card slot |
| `print_message_lines` | Prints the current message's lines |
| `yn_dialog_font_without_yesno` | Prints the dialog's lines without the last three, its buttons |
| `yn_dialog_font_once` | Prints one line of the dialog |
| `yn_dialog_font_memcard` | Prints the current message's lines; File 1 puts the memory card slot's number (1 or 2) in line sel |
| `yn_dialog_font_setting` | The summary of the chosen connection settings: its name, kind, login or addresses |
| `yn_dialog_font_ip_sub` | Copies the dotted address src to dst with each of its four numbers right-aligned in three characters |
| `yn_help_font` | Prints the current help text's lines |
| `yn_set_size` | Sets the width and height of the glyphs printed after it |
| `yn_set_z` | Sets the draw order of the text printed after it |
| `yn_set_halftype` | Takes a half-width type and ignores it: it only runs a font routine that does nothing |
| `yn_get_halftype` | Always 1: the half-width type the text routines ask for |
| `yn_center_x` | The x that centres the Shift-JIS string str on the 640-pixel screen: w pixels for each two-byte character and w / 2 for each one-byte character |
| `yn_strlen` | The length of s |
| `Yn_CopyForPrint` | Copies src to dst for printing: doubles each % sign, keeps two-byte characters whole and, when src is over max bytes, cuts it near max - 3 and ends it with ... |
| `yn_strcpy` | strcpy that gives an empty dst when src is NULL |
| `yn_port_init` | Starts editing a port number: keeps a pointer to it and a copy of its value, with the cursor on the first digit |
| `yn_keep_repeat` | Keeps this frame's repeating button presses in the settings screens' work (what for is not worked out) |
| `yn_keyboard_init` | Opens the soft keyboard on a copy of text; kind picks its character set |
| `run_soft_keyboard` | One frame of the on-screen keyboard over the settings screens |
| `clear_keyboard_shown` | Marks the on-screen keyboard as not up, so that it is not drawn this frame |
| `to_half_width` | Full-width symbols, digits and letters become their half-width forms; the long-vowel dash and others stay |
| `draw_screen_pictures` | Draws the current screen's picture parts: the backdrop (File 1), the parts and buttons, and the dialog over them |
| `set_yn_state` | Sets the work's state |
| `func_005CD370` | Does nothing: an empty function the sprite step calls |
| `yn_sprite_draw_sub` | A screen part: its sprites, then the ones that pulse |
| `yn_setup_allwork` | Clears the start-up's settings, then copies the chosen ones: how the address is got with its login, host name or fixed addresses, the name servers, the kind of ... |
| `yn_backup_allwork` | Copies the chosen settings, with their proxy settings, into the work the start-up code keeps |
| `yn_proxy_wk_load` | Copies the saved proxy settings into the settings screens' work |
| `yn_proxy_wk_save` | Copies the screens' proxy settings back into the saved ones |
| `yn_scecom_reboot` | Shuts the game down (sound, pads, card sockets, interrupts, movies, the IOP link) and starts the disc's guide to the network settings |

Drafts that do not match the game yet: `draw_sprites`.

### [settings_drawing_f2.c](settings_drawing_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `yn_connect_font_sub` | Draws the two settings entries shown (greyed when not usable) and, once there are two or more, the device chosen |
| `yn_dialog_font_setting` | The summary of the chosen connection settings: its name, kind, login or addresses |
| `yn_print_slot_line` | Draws a message line; a D_005FC9A8 mark in it is replaced by the card slot's number (converted unless gOptions.unk3D is set) between two wrappers |
| `yn_copy_shortened` | Copies src to dst for display, doubling %, and ends it with ".." once it passes max - 3 characters |

### [settings_files.c](settings_files.c)

| Function | What it does |
|---|---|
| `check_sum_set_cn_file` | Sets to 0 each of the 16 option bytes from 0xC7D of the saved network settings that is not 0, 1 or 2 |
| `load_netcnf_modules` | Loads the two network configuration modules and starts Sony's netcnfif library on a memory card thread, giving it room in the settings screens' work for its ... |
| `yn_netcnf_exit` | Stops netcnfif's thread and module use and unloads the two network configuration modules |
| `yn_netcnf_search_usr_name` | The display name of the interface setting whose internal name is `name`, or NULL |
| `yn_netcnf_work_to_ifc` | Fills Sony's interface data from the screens' work: PPPoE (user, password, packet size 1454), DHCP or a fixed address, and the DNS servers, given or left to ... |
| `yn_netcnf_ifc_to_work` | Fills the screens' work, cleared first, from Sony's interface data: the PPPoE user and password, or the DHCP host name or fixed addresses, and the DNS servers ... |
| `yn_netcnf_work_to_dev` | Fills Sony's device data from the screens' work: the adapter's vendor and product, the kind of device and the Ethernet speed setting |
| `yn_netcnf_dev_to_work` | Copies the adapter's vendor and product from the device data into the screens' work, and the Ethernet speed setting (0 for automatic or unknown) |
| `yn_netcnf_setup_devwork` | For each combination setting on the card, records its data, vendor and product, what kind of device that is and which attached device matches |
| `yn_netcnf_pastdata_check` | Returns the index of the first combo whose data matches the work settings' device identity, login and addresses, or -1 |
| `yn_netcnf_pastproxy_check` | 0 when two proxy settings are the same (in use, both addresses and both ports), else -1 |
| `Yn_IsAddressSet` | 1 when any of the four bytes of the IP address is not 0 |
| `yn_netcnf_set_current` | Selects which of the card's three lists of settings the calls that follow read: 0 combinations, 1 interfaces, 2 devices |
| `yn_netcnf_get_num` | Asks netcnfif how many settings of the selected kind the file on the card holds, waits and stores the count; returns it, or netcnfif's error |
| `yn_netcnf_get_list` | Reads the selected kind's list of settings, waiting for it; returns the count, or netcnfif's result when that is 0 or less |
| `yn_netcnf_net_allload` | Reads every combination setting on the card into the work: counts and lists them, then loads each one |
| `yn_netcnf_magicno_check` | Checks the game's mark in the settings file: tries the first entry of the first list that has one (interfaces, then devices, then combinations) and returns -1 ... |
| `yn_netcnf_magicno_check_sub` | Loads the first entry of the selected list and returns -1 when netcnfif answers -15 (wrong magic number), else 0; then selects the list that was selected before |
| `yn_netcnf_get_filename` | Writes into n the path of the network settings file on the memory card in `slot` (mc0: or mc1:, /BWNETCNF/BWNETDCNF) |
| `Yn_ParseAddress` | Parses a dotted address string into its four bytes (no checks) |
| `yn_netcnf_num_to_ip` | Writes the four bytes of an IP address as text, "a.b.c.d" |
| `shutdown_net_interface` | Stops the network device in use, if any, and looks for the devices again |
| `find_device_slot` | The slot of the attached device with this vendor and product name, or -1 |
| `yn_hard_status_check` | The state of the device with this vendor and product name: 0 not present, 1 ready, 2 present but not ready |
| `yn_hard_type_check` | Takes device n into use and loads its driver, despite the name's "check". Returns 1 when it did, -2 when the device is not ready, and, with a device already in ... |
| `utf8_kana_to_sjis` | The Shift-JIS kana for a UTF-8 kana's last two bytes |
| `yn_utf8_to_sjis` | Copies src to dst, turning three-byte UTF-8 kana into Shift-JIS. Any other three-byte character becomes the long-vowel dash |
| `sjis_kana_to_utf8` | The last two bytes of the UTF-8 kana for a Shift-JIS kana |
| `yn_sjis_to_utf8` | Copies src to dst, turning Shift-JIS kana into UTF-8, and cuts the result off before it reaches 256 bytes |
| `unload_iop_module` | Stops and unloads a module |
| `load_iop_module` | Loads a module, starting it too when result is given; tries == 0 retries for ever |
| `set_yn_font` | Sets how the settings screens start (mode), resets their step and makes font 1 active |

### [settings_line_tables_f1.c](settings_line_tables_f1.c)

**File 1 only.**

### [settings_line_tables_f2.c](settings_line_tables_f2.c)

**File 2 only.**

### [settings_list.c](settings_list.c)

| Function | What it does |
|---|---|
| `end_settings_screens` | Leaves the settings screens: resets their step and unloads the network configuration modules |
| `go_to_settings_screen` | Goes to settings screen step `v`, remembering the step it came from, with the confirm sound |
| `is_card_slot_lost` | 1 when the memory card being read is no longer in its slot |
| `draw_step_part` | Draws the picture of the current screen's button set |
| `read_settings_list` | One frame of reading the settings list: finds a memory card, reads its settings files and fills the entries |
| `draw_settings_screen` | Draws the parts of the screen that the current screen number shows |

Drafts that do not match the game yet: `offer_stored_settings`.

### [settings_memory_card.c](settings_memory_card.c)

| Function | What it does |
|---|---|
| `periph_async_poll_sm` | Polls the memory card work behind the network settings: starts it, reads its result into two flag bytes, then keeps checking the card is there |
| `yn_mc_format` | Formats the card in the chosen slot: -2 while it runs or the card is busy, then the result's code |
| `yn_mc_set_current` | Chooses the memory card slot |
| `yn_mc_get_current` | The card slot that yn_mc_set_current chose |
| `yn_mc_ynfile_check` | Looks for the network settings (BWNETCNF) on the card in the chosen slot: -2 while it runs, -1 when it is done, otherwise an error code |
| `yn_mc_gmfile_current_set` | An empty function in the original |
| `yn_mc_gmfile_check` | Looks for the game's network settings file on the card in the chosen slot: -2 while it runs or the card is busy, -1 once done, otherwise an error code |
| `yn_mc_gmfile_save` | Saves nothing and answers that it is done |
| `yn_mc_error_conv` | Maps the card task's error codes to the settings screens' own |

### [settings_menu_steps.c](settings_menu_steps.c)

| Function | What it does |
|---|---|
| `run_settings_screens` | One frame of the network settings screens: sets them up, offers the stored settings, runs the settings list and the questions on leaving |

Drafts that do not match the game yet: `SelectFirstCardSlot`, `yn_netcnf_menu_move`.

### [short_help_tables_f1.c](short_help_tables_f1.c)

**File 1 only.**

### [short_help_tables_f2.c](short_help_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
