# Menus

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **menus**

**This folder:** The lobby's menus and options.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [afs_files.c](afs_files.c)

| Function | What it does |
|---|---|
| `clear_effect_work_callback` | Clears the effect work area; the connect task registers it as its cleanup callback |
| `load_single_resource` | Loads the picture named at D_005F80F0 as texture 0x4100, unless that one is already there |

### [avatar_motion_f1.c](avatar_motion_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Avatar_StartMotionTrack` | The same code as GAME.BIN's configure_actor_animation_track_candidate, for the lobby's characters: starts motion (in ms) on layer of o from frame start, ... |

### [boottask_f2.c](boottask_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00594050` | A network task: runs Lobby_WaitThenStartOnline, then NetTask_Frame |
| `func_00594220` | The task func_001B7A10 puts in slot 4: connects (func_00594270), then runs Obj_FreeAll |
| `func_00594270` | The task's first step: sets the network up, connects, then keeps the result in D_0031F868 and goes on |
| `NetTask_Frame` | Step 1 of the boot task's network task, every frame: reads the USB keyboard (kbdExecServer_flag_clear lets kbdExecServer read it again), then runs the network ... |

### [character_select_f1.c](character_select_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `init_sprite_layout` | Sets picture n's shown flag and where it starts: the eight marks hidden at one place, the eight carousel pictures at their slots; pictures 23 and 24 only get ... |
| `CharSelect_SetPortraits` | Takes each of the eight pictures' texture place (u, v) from the characters in rotated order (starting two before the first slot), up to the first empty one, ... |
| `init_char_carousel` | Starts the carousel's slide by one slot: each room's old and new x (D_005ED2C0) and its speed for 8 frames; the one going round the end also crosses its own ... |
| `advance_char_carousel` | One frame of the carousel's slide: moves each room by its speed times the sine of its swing, wrapping the end one round the screen, and stops each at its new ... |
| `restore_char_carousel` | Restores the carousel of eight characters: puts them in order from the saved first one and sets each one's x position from a table |
| `TitlePictures_Glow` | Pictures 0x17 and 0x18 glow in a sine: up to full, held for 16 frames, down to nothing, and again |
| `CharSelect_HideGlow` | Stops the glow of the two arrows and the eight marks and hides them (the lobby's Title_HideArrowsAndHighlights) |
| `CharSelect_RunChoice` | The character screen's choosing step: left and right turn the carousel, up and down pick a costume, cancel goes back and confirm (or 9000 frames without a ... |
| `CharSelect_Draw` | Draws the character screen: the pictures (the chosen character's lit, the others grey), the chosen character's five lines of text with a shadow, the frame ... |

### [cng01.c](cng01.c)

| Function | What it does |
|---|---|
| `request_modal_close_by_id_or_all_marker` | Asks for the modal box with this id to be closed (-1: none) |

### [config_name_entry.c](config_name_entry.c)

| Function | What it does |
|---|---|
| `run_configuration_name_editor_then_two_update_finish_delay` | Runs the name editor for one configuration: builds its page, shows the keyboard, stores the accepted name after censoring it, and returns 1 two frames later |
| `run_named_configuration_confirmation_and_name_edit_candidate` | Asks to confirm a configuration (yes or back), then opens its name editor when it can be renamed |
| `run_default_configuration_name_and_confirmation_candidate` | Names a new configuration from scratch: name it, choose to keep or retype it, and on cancel ask what to do with the ones already saved |

### [connection_text_f1.c](connection_text_f1.c)

**File 1 only.**

### [connection_text_f2.c](connection_text_f2.c)

**File 2 only.**

### [countdown_and_sprites.c](countdown_and_sprites.c)

| Function | What it does |
|---|---|
| `Net_DrawCountdown` | Draws the countdown (seconds left, two digits at most) centred on the lower screen |
| `SaveNetFile_ForLobby` | Saves the network settings (CNFile) to the memory card from the lobby, one step a frame, with the lobby's own message boxes; returns 1 once saved, -1 when the ... |
| `SaveNetFileBr` | Saves the network settings (CNFile) to the memory card from the web browser, one step a frame, with the browser's message box; returns 1 once saved, -1 when ... |
| `emit_scaled_sprite` | A textured rectangle at depth z (0 is the far plane, negative wraps to the near end), x scaled to the screen's width, sent with the given packet header |
| `emit_scaled_sprite_with_depth` | Draws a scaled browser sprite at the depth the caller gives, with the browser's own sprite settings |
| `Browser_EmitSolidRect` | Draws a scaled browser rectangle in one colour at the depth the caller gives (0 is the far plane, negative wraps to the near end) |
| `Prim_Tri` | Draws a flat triangle at the far plane (zMax), x scaled to the screen's width; always 1 |
| `Sprite_DrawScaledAlt` | The same rectangle with the second packet header; only File 1 has this copy |

### [end_of_netwk_short.c](end_of_netwk_short.c)

| Function | What it does |
|---|---|
| `func_005D1AE0` | Step 2 of the quick entry (screen 13): sends our short record, enters the chosen room (up to 0x708 frames for the answer in unk979), asks for ... |
| `show_notice_then_return_to_menu` |  |
| `init_auto_frontend_mode13` | Restarts the front end on screen 13 at its first step, clearing its step counters, the background, the lobby area and floor and the plaza list |
| `enter_auto_frontend_mode13` | Moves the front end to screen 13 at step 1 (the lobby area stays), clearing the step counters, the floor and the plaza list |
| `init_auto_room_exit` | Sets up the room exit: clears the background and the busy flag, closes the keyboard and marks state 2; with reopen it also sets two more flags |
| `func_005D2AF0` |  |
| `PlazaList_OnResult` | As consume_room_browse_results, for the plaza list shown with a wait: done or failed, it goes on to the next screen step (gNetFrontStep2) with D_0062EBA0 at ... |
| `func_005D2D10` | As PlazaList_OnResult, reading less of each plaza's entry, and clearing gNetFrontStep4 too |
| `on_user_mini_data_answer` |  |
| `on_room_entry_answer` |  |
| `func_005D2F90` |  |
| `func_005D3010` |  |
| `RoomRules_OnResult` |  |
| `func_005D3170` |  |
| `func_005D31C0` |  |
| `RoomMembers_TakeAllRooms` |  |
| `RoomMembers_TakeAnswer` |  |
| `MatchEntry_TakeJoinAnswer` |  |
| `on_match_entry_answer` |  |
| `func_005D3450` |  |
| `CharSelect_Init` | Sets up the character screen: the sound bank and font, clears the boot settings and the work, loads the 0x1B textures and copies the pictures from their tables ... |
| `release_char_selection_assets` | Stops the three music streams, frees the character selection's textures and reloads the lobby font |
| `DemoWork_Setup` |  |
| `StartFadeOut` |  |
| `func_005D4A70` | A screen's steps: waits for its menu (unless skipped) to choose 5, plays out for 0x78 frames and returns 1 |
| `func_005D4BD0` | The same code as draw_title_picture, other symbols |
| `DemoWork_StepPictures` | The opening pictures (unk16 the step): sets up four sprites from the loaded textures, opens the second one out upwards, fades a copy of it out while it ... |
| `BsMcSetupIDPW` | Sets up the new account fields from the typed ones for the page chosen (unk68E7A); page 0x52 clears them all |
| `Account_SaveChanged` | Writes the changed account into the save file (at 0x960 and 0x96B), keeping the old fields to put back if the save (SaveNetFileBr) fails |
| `func_005D5B30` |  |
| `upsert_pending_contact_rows` |  |
| `collect_contact_identities` | Takes in the four players of the match: their comment into the friend list (counting the meeting), or, for a new one that MatchPlayer_Get allows, a row of the ... |
| `presence_list_net_tick` | Waits for SaveNetFile_ForLobby and closes the window as it answered; 1 once done |
| `show_notice_one_second` | Shows modal message 0x7A, waits 60 frames, closes the modal (id 0x4C) and moves on to the next step |
| `func_005D29E0` | The lobby list's reply: asks for each lobby's status, name and explanation, or shows the server's message |
| `request_dir2_then_join_option` | The lobby list screen: asks for the lobbies, waits, then enters the chosen one |
| `initialize_thirty_rooms_and_start_browse` | Opens the plaza list: clears the 30 entries, numbers them and asks the server for them |

### [end_of_netwk_small.c](end_of_netwk_small.c)

| Function | What it does |
|---|---|
| `do_nothing_a` | Does nothing in the released game |
| `init_auto_frontend_mode12` | Starts the front end's screen 12 at its first step |
| `do_nothing_b` | Does nothing in the released game |
| `dispatch_contact_reconcile` | The friend list: runs the step held in its work (gNetFront) |
| `presence_list_reset` | The friend list's first step: removes the old widgets, darkens the screen and starts the sound |
| `leave_joined_room_after_fade` | Waits for the sound, asks the server to let the player leave the room (Room_RequestLeave), then goes back to the front end's step 1 |

### [error_html_tables_f1.c](error_html_tables_f1.c)

**File 1 only.**

### [error_html_tables_f2.c](error_html_tables_f2.c)

**File 2 only.**

### [front_end_menu_widgets_f1.c](front_end_menu_widgets_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `FrontMenu_NextState` | Moves the front end menu to its next state and builds the widgets of the next screen kind (Screen_MakeKindWidgets) |
| `func_005C0490` | Draws a caption above the widget |
| `func_005C0E70` | Draws a caption above the widget (the same text as func_005C0490) |
| `func_005C1060` | Hides the widget and draws two captions |
| `FrontEnd_GoToScreen10` | Sets the front end to screen 10 and clears its steps |
| `Screen_MakeKindWidgets` | Makes screen kind's widgets from its list, which ends with a negative entry |

### [front_end_setup_f2.c](front_end_setup_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Screen_GfxReset` | Resets the screen's graphics and turns the font back on |
| `menu_state3_step` | Runs the connecting screen |
| `FrontEnd_ClearFlags` | Clears the online front end's two state flags |
| `FrontEnd_Setup` | Sets the online front end up from scratch: clears its work, sets up sound, palette, avatars and overlay callbacks, and installs draw_overlay_pool_and_avatars ... |
| `FrontEnd_Restart` | Sets the online front end up again without reloading the lobby connection's data |
| `FrontEnd_LoadAssets` | Loads the front end's picture, font and conversion dictionary, a step a frame |
| `Lobby_RunFrontEnd` | Runs one frame of the lobby front end |
| `FrontEnd_OpenGameStart` | Frees the lobby's pictures and effects and goes to the game start screen |
| `read_boot_state_byte` | Returns the low byte of the main program's boot state |
| `draw_two_overlay_chains` | Updates and draws the two overlay chains |
| `get_boot_state` | Returns the main program's boot state |
| `Effect_ClearWork` | Clears the effect work |
| `LobbyPage_RequestReload` | Goes to the screen that reloads the lobby page, at its first step |
| `ImageHeap_Init` | Initializes the image heap |
| `gs_free_texture_handle` | Frees a texture: both its halves when it has two |
| `SoftkeyTextureSet` |  |

### [front_subscreen_f1.c](front_subscreen_f1.c)

**File 1 only.**

### [frontend_text_tables_f1.c](frontend_text_tables_f1.c)

**File 1 only.**

### [frontend_text_tables_f2.c](frontend_text_tables_f2.c)

**File 2 only.**

### [item_label.c](item_label.c)

| Function | What it does |
|---|---|
| `lookup_item_label` | The label of item id: a fixed text from 10000 up, else the name found in the label file; 0 when the file is not loaded or has no such item |

### [lobby_caption_tables_f1.c](lobby_caption_tables_f1.c)

**File 1 only.**

### [lobby_caption_tables_f2.c](lobby_caption_tables_f2.c)

**File 2 only.**

### [lobby_const_tables_f1.c](lobby_const_tables_f1.c)

**File 1 only.**

### [lobby_const_tables_f2.c](lobby_const_tables_f2.c)

**File 2 only.**

### [lobby_lights_and_grid_f1.c](lobby_lights_and_grid_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `LobbyLights_PickTwo` | The two strongest of the lobby's eight lights at p become the renderer's second and third lights (commands 0x5B and 0x5C), each colour scaled to its strength ... |
| `AvatarGrid_SlideStep` | Where an avatar that wants to step from prev to want ends up on the fifty-unit grid g: want itself when the step is clear, else the step is walked cell edge by ... |

### [lobby_music_f2.c](lobby_music_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_PlayMusic` | Plays music 10 on stream 0 (request_stream_or_prior_transition keeps it going if it already plays) |

### [lobby_param_tables_f1.c](lobby_param_tables_f1.c)

**File 1 only.**

### [lobby_param_tables_f2.c](lobby_param_tables_f2.c)

**File 2 only.**

### [lobby_ptr_tables_f1.c](lobby_ptr_tables_f1.c)

**File 1 only.**

### [lobby_ptr_tables_f2.c](lobby_ptr_tables_f2.c)

**File 2 only.**

### [lobby_small_layouts_f1.c](lobby_small_layouts_f1.c)

**File 1 only.**

### [lobby_small_tables_f1.c](lobby_small_tables_f1.c)

**File 1 only.**

### [lobby_small_tables_f2.c](lobby_small_tables_f2.c)

**File 2 only.**

### [lobby_table_data_f1.c](lobby_table_data_f1.c)

**File 1 only.**

### [lobby_table_data_f2.c](lobby_table_data_f2.c)

**File 2 only.**

### [menu_cursor_f2.c](menu_cursor_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00546CA0` | Widget task: the cursor beside the chosen row; widget 0 scrolls it |
| `widget_cb_row_highlight` | Widget task: a row's highlight, bright while it is the chosen row |
| `widget_alpha_fade_out` | Once the row is left, fades the highlight out over 16 frames |
| `widget_alpha_fade_in` | Once the row is chosen, fades the highlight in over 16 frames |
| `func_00547640` | Widget task: the backdrop, scrolled up one line every frame |
| `Menu_SetUpBackdropWidgets` | Sets up File 2's two backdrop widgets at D_006357F0 |
| `func_005499C0` | Widget task: scrolls its texture by D_0024A630 for its row each frame, back to 0 past 0x200 |

### [menu_input_f2.c](menu_input_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `test_requested_held_menu_input_mask` | 1 when a pad bit of mask is held (gNetPad), or the key that stands for the button is down: gNetUsbKey holds a key code that reads as a USB keyboard usage code ... |

### [menu_page_lines.c](menu_page_lines.c)

| Function | What it does |
|---|---|
| `draw_menu_page_lines` | Draws a page's lines |

### [menu_screens_f2.c](menu_screens_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005AF620` | Builds the menu screen from D_005E8520 with its cursor (rows 0xE or 0xD when unk976) |
| `func_005AF780` | Builds the menu screen from D_005E8610 with its cursor (rows 0x1E or 0x1D when unk976) |
| `func_005B00C0` | Builds the menu screen from D_005E8760, with the cursor at the first row |
| `RoomDetail_DrawText` | The room detail page's text: the page title with the room's number, the heading, the two name lines with the names beside them, the entry line with the ... |
| `FrontMenu_FirstStep` | Starts a list screen: sets its list widget up and makes the widgets of its first list |
| `MenuScreen_Open` | Goes to screen 10, at its first step |

### [menu_sounds.c](menu_sounds.c)

| Function | What it does |
|---|---|
| `request_net_menu_sound_2a` | Plays sound 2 of bank 0 |
| `request_net_menu_sound_2b` | Plays sound 2 of bank 0 |
| `request_net_menu_sound_0a` | Plays sound 0 of bank 0 |
| `request_network_menu_sound_event_three` | Plays sound 3 of bank 0 |
| `request_network_menu_sound_event_one` | Plays sound 1 of bank 0 |
| `eft26_e` | Plays sound 0 of bank 0 |
| `skip_net_frontend_audio_init` | Empty |

### [message_boxes.c](message_boxes.c)

| Function | What it does |
|---|---|
| `create_predefined_modal_text_callback` | Starts the message widget with message n |

### [message_markup.c](message_markup.c)

| Function | What it does |
|---|---|
| `is_kanji_lead` | a lead byte of a two-byte Shift-JIS character |
| `copy_markup_tag` | Copies the text up to the next closing angle bracket into D_0064A9E0 and steps past the bracket; with no bracket within 0x19 bytes or at a two-byte character ... |
| `apply_markup_tag` | Finds which tag the text in D_0064A9E0 is and records it in run: its flag bit and its colour, size or line count |

### [message_tags_f2.c](message_tags_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Message_StripTags` | Copies the message text src to dst, dropping the tags that only format it (tags 0, 1, 5, 6 and 7) and stopping at the end tag (tag 8) |
| `Message_ReadTag` | Copies the tag at src, up to and including its closing bracket, into the tag buffer and returns the character after it |

### [netwk_textures_f2.c](netwk_textures_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `NetScreens_LoadTextures` | Loads netwk.tex (D_005F6C50) into the work memory, unpacks its nine pictures into the resource cache (ids from 0x4000 on) and gives the first seven handles to ... |

### [obj_pools.c](obj_pools.c)

| Function | What it does |
|---|---|
| `Obj_FreeAll` | The front end task's frame once it is set up: clears D_0064AFCB, reads the USB keyboard and runs the lobby |

### [online_front_end_short.c](online_front_end_short.c)

| Function | What it does |
|---|---|
| `Lobby_LoadFontAndDictionary` | Loads what the lobby needs: the font, its textures and the dictionary for the soft keyboard (File 2 loads an image in place of the font) |
| `func_005402C0` | The front end's first screen: loads the font, then the dictionary for the soft keyboard, and goes on to screen 1 with its countdown set |
| `Lobby_RunFrame` | The lobby's frame: takes the pad words, then runs the screen gLobbyScreen names (0 to 9) |
| `func_005404B0` | Releases the scene and the widgets and goes to screen 5 |
| `mark_mode_five_session_notice_state_one` | Sets D_0062EB91 while the front end is in screen 5 of its work |
| `progress_gauge_advance` | Moves the progress bar on by its step, up to 100 |
| `Download_TakeList` | The download list's reply: keeps its rows and the file they describe |

### [online_front_end_small.c](online_front_end_small.c)

| Function | What it does |
|---|---|
| `func_00540080` |  |
| `enter_lobby_screen_mode_4` | Sets the lobby screen mode (gLobbyScreen, the one Lobby_RunFrame switches on) to 4 and clears gLobbyScreenStep |
| `func_005400D0` |  |
| `FrontEnd_Reset` |  |
| `func_005404A0` |  |
| `func_00540500` | The online front end's frame: waits on the network (FrontEnd_WaitTimers), runs the screen's task (w->unk0) or, while a dialog is up (unk42C), the dialog's, and ... |
| `reset_screen_object_and_close_keyboard` |  |
| `func_005407D0` |  |
| `func_005407E0` |  |
| `FrontEnd_RunFirstStep` |  |
| `func_00540820` | The plaza list's task: clears the plaza info, asks for the list (func_005409C0) and then enters the plaza the floor order gives (func_00540AD0) |
| `func_005409C0` |  |
| `func_00540AD0` |  |
| `screen_obj_init_kind7` | Makes the screen object o a kind-7 screen and clears its step counters |
| `return_to_front_end_mode_11` | Returns the front end to its screen 11 |
| `func_00540CC0` | The personal data screen: saves a copy of the data, runs its steps (LobbyPage_RunBrowserStep) and, if the data changed, sends it to the server; then shows ... |
| `func_00540F30` |  |
| `LobbyPage_RunBrowserStep` | Runs the step byte 0x963 of o selects |
| `func_00541050` |  |
| `func_00541080` |  |
| `start_browser_from_front_end` | Moves the screen on a step, starts a screen fade and opens the in-game browser |
| `wait_for_fade_then_advance` | Moves the screen on one step once no screen fade is running |
| `func_00541180` |  |
| `advance_screen_step` | Moves the front end screen on one step |
| `func_00541210` |  |
| `func_00541270` | Runs the step byte 0xe of o selects |
| `func_00541340` |  |
| `func_00541380` | The front end's top menu: step 0 opens its four-entry list (at 0x8D0); step 1 waits for func_00541D60 and goes to screen 2 or 6, FrontEnd_GoToScreen10 or ... |
| `func_005414B0` |  |
| `func_00541560` | A front end screen's task: opens CharSelect_Step's dialog; when it is accepted, remembers the room's settings and goes on through func_005D4A70's, when ... |
| `CharList_RunTask` | A front end screen's task: fades out, lists the slots resolve_current_selection_entry finds (none goes back to the first screen) and lets the player pick one; ... |
| `RoomSettings_AskReturn` | A front end screen's task: asks yes or no (message -0x61); yes goes back to the room's settings and on through func_005D4A70, no and cancel leave for the first ... |
| `func_00541D60` |  |
| `func_00541D90` |  |
| `func_00541ED0` | The four-line screen's widgets: for each line its mark (type 0x11) and two blinking marks (0x10, 0x19) over w->unk8D0, then the frame and its task |
| `func_00542070` |  |
| `func_00542140` |  |
| `SubMenu_BuildWidgets` |  |
| `func_00542270` | Draws a friend row's name (w->0x10 byte 7 picks the id): the name resolve_profile_record_name gives or a blank, then the count ... |
| `func_005423E0` |  |
| `func_00542540` | The overlay dialog's countdown: opens it (create_modal_for_tagged_text on the text at 0xB58E), waits for the flag 0xB897, then counts 300 frames down on screen ... |
| `func_005426D0` |  |
| `func_00542800` |  |
| `NetFront_ResetBackground` | Clears the background request flags in the front end work and restarts the lobby background and its burst effect |
| `FrontEnd_HandleRequests` |  |
| `FrontEnd_WaitTimers` | Counts down the screen's two timers while it waits on the network: leaves for another screen mode (returning 1) once one runs out, the connection drops or ... |
| `func_00542B70` |  |
| `draw_lobby_text` | Draws the string s at (x, y) in one of three text layers chosen by align (0, 1 or 2) |
| `Lobby_DrawTextAlignedPlain` |  |
| `ui_draw_set_color` |  |
| `ui_draw_set_size` | Sets the width and height of the lobby text to a |
| `fade_screen_in` | Starts the screen fade id lasting a1 frames in mode 0 |
| `fade_screen_out` | Starts the screen fade id lasting a1 frames in mode 1 |
| `is_fade_idle` | Returns 1 when no screen fade is running |
| `FrontEnd_ClearFade` |  |
| `copy_temp_friends_to_cnfile` |  |
| `restore_friends_from_temp` |  |
| `FriendData_CopyToTemp` | Copies the friend list into the temporary friend buffer |
| `func_00542E90` |  |
| `add_name_to_first_free_slot` |  |
| `func_00542F10` |  |
| `func_00542F40` | Screen 15: two arrows, a list over w->unk8D0 and a frame, with the screen's text; func_005431D0 finishes it and keeps the choice in D_008B90A3 |
| `func_005431D0` |  |
| `SoftkeyTextureSet` |  |
| `SetBlendingMode` | A lobby hook that does nothing |
| `Lb_eat_to_eat` | Keeps the lobby's system menu shut for 4 frames, so the button press that closed the keyboard does not open it too (it "eats" the press; Capcom's name, from ... |
| `read_profile_signed_mode_byte` |  |
| `cursor_nav_byte` | Moves the cursor of a list of entries 0 to max with the pad (axis 0 and 2: up and down, else left and right; the key codes of gNetUsbKey too): axis 0 and 1 ... |
| `cursor_nav_short` | cursor_nav_byte for a halfword cursor |
| `Cursor_NavRepeat` | cursor_nav_byte with auto repeat: a fresh press waits 0x14 frames, a held one steps every 10 (D_0023C038 counts the up and down axis, D_0023C03A the other) |
| `Cursor_NavRepeatKeyboard` |  |
| `Menu_MoveListCursor` |  |
| `input_confirm_pressed` | 1 when the confirm button (pad 0x20) or the Enter key is pressed |
| `input_cancel_pressed` | 1 when the cancel button (pad 0x10) or the Escape key is pressed |
| `input_pressed` | 1 when one of the pad bits in mask was pressed, or the keyboard key that stands for the first of them |
| `test_requested_held_menu_input_mask` | NOT USED BY FILE 2: its own is in online/lobby/menus/menu_input_f2.c |
| `is_typing_key_pressed` | 1 when a typed key is a character: not a control key (below 4), not a function or editing key, or on the pad's 0x200 |
| `clear_lobby_avatar_slots` |  |
| `activate_lobby_avatar_slot` | Starts the lobby avatar id in the given state: in slot, or when slot is negative in the first free slot from 1 to 7 (it stops early when an avatar with that id ... |
| `init_lobby_avatar` |  |
| `clear_lobby_avatar` | Clears the lobby avatar whose id is kind and keeps its slot number |
| `update_lobby_avatars` | Runs the lobby's up to 8 characters: moves each, lets the walls push it back (not while step 7 of act 1), and prints its position while the debug flag 0x76 is ... |
| `publish_avatar_scale_and_root` |  |
| `dispatch_avatar_init_or_action` |  |
| `init_avatar_idle` |  |
| `dispatch_avatar_action` | Runs the avatar's control step for its action mode (only mode 0 exists) |
| `dispatch_eight_lobby_avatar_action_modes` | Runs the step byte 0x54f of o selects |
| `run_avatar_idle_action` | While the avatar stands: starts an interaction, half turn, walk or turn from the pad, else steers its heading |
| `run_avatar_walk_action` |  |
| `run_avatar_turn_action` | While the avatar turns: starts an interaction, half turn or walk from the pad, else stops the turn once left and right are released and steers its heading |
| `run_avatar_half_turn` |  |
| `run_avatar_direction_action` | While the avatar walks: chooses walk action 1 or 2 from the pad, stops it when no direction bit is left and steers its heading |
| `Avatar_WalkToPlace` | An avatar's entry (step): one that comes in walking (walksIn) starts at the area's first place, holds for 8 frames, walks to its own place (slot) and then ... |
| `select_avatar_walk_action` | Starts walk action 1 or 2 when pad bit 1 or 2 is set (in the held bits when held is set, else in the new bits); returns 1 if it did |
| `select_avatar_turn_action` |  |
| `select_avatar_half_turn` | Starts the half-turn action (4) when pad bit 2 is new and bit 0x10 is held; returns 1 if it did |
| `select_avatar_interaction` | Starts the interaction action (6) when the confirm button is held and an interaction trigger is near; returns 1 if it did |
| `find_nearby_interaction_trigger` |  |
| `distance_between_points_ignoring_y` | the distance between a and b in the horizontal plane (y ignored) |
| `rotate_avatar_heading` | Turns the avatar's heading one step: pad bit 8 turns it one way, bit 4 the other |
| `change_avatar_anim_default` | Switches the avatar to motion mot (from frame 0, blended over 15 frames) unless it plays it already, and restarts its animation layers |
| `change_avatar_anim` | Switches the avatar to motion mot from frame a, blended over b frames, unless it plays it already, and restarts its animation layers |
| `update_avatar_anim_and_motion` |  |
| `Avatar_RunMotionEvents` | Plays the avatar's step sounds for its walk and turn motions (by character kind at 0xB98) and latches the event frame 30 of motions 0xC1, 0xC4 and 0xC7 |
| `latch_anim_target_frame_cross` | Sets the avatar's event latch once its animation passes frame a |
| `apply_root_motion_to_position` | The same code as GAME.BIN's Char_RotatedDisplacement: turns the character's root travel into the world and adds it to the character's position |
| `commit_avatar_displacement` | Moves the lobby character by its pending moves: unkD8 turned by its rotation and unkE4 as it is; then rebuilds its matrix and its forward vector (unkA8) |
| `consume_model_root_translation_delta` | The same code as consume_model_root_translation_delta, other symbols |
| `blend_actor_motion_track` | The same code as GAME.BIN's blend_actor_animation_track: advances layer's blend, mixing the motion in (and, on layer 0, the root position) |
| `copy_track_node_transforms` |  |
| `advance_anim_track_frame` | The same code as advance_animation_track_frame_and_boundary_flags, other symbols |
| `Value` | Returns x unchanged |
| `advance_avatar_anim_track` | The same code as GAME.BIN's advance_actor_animation_track_and_extract_motion_candidate: steps layer's motion by speed and, on layer 0, adds the root's travel |
| `advance_avatar_tracks` | Moves the avatar's animation layers on by speed frames (layer 0 last) and returns layer 0's result |
| `set_animation_layer_flags` | Sets two flags (bytes 0x1F0 and 0x370 of each 0x20-byte block) on each of the avatar's animation layers |
| `animation_event_crosses_frame` | The same code as GAME.BIN's animation_event_crosses_frame_candidate_00543460: whether layer's motion passes frame in this step |
| `play_random_sound_at_frame` | Plays a random actor sound for the avatar when its motion on layer 1 passes frame n |
| `play_actor_sound_unless_dialog` | Plays sound a0 at the avatar unless gLobbyDialogGrow is 1 or 3 |
| `func_005469A0` | The same code as get_yaw_between_points, other symbols |
| `request_avatar_hold` | Sets the request flag and the value a in the task made by create_avatar_hold_task, if there is one |
| `create_avatar_hold_task` |  |
| `run_popup_item_if_chosen` | Runs the popup menu's chosen item once the cursor widget has set byte 0x438 |
| `run_popup_menu_cursor` | The popup menu's cursor widget (w->unk10 the front work): lets the cursor move over the menu's items (select_popup_menu_items: their count, then each item's ... |
| `clear_task_busy_flag` | Clears flag 0x42C of the front end work, which is set while the popup menu or one of its message boxes is open |
| `select_popup_menu_items` |  |
| `func_00547D10` |  |
| `msgbox_task_yesno` | A yes/no box over the screen (message 0x21, cursor unk435, 1 first): waits 4 frames, then circle answers (unk43F) and cross cancels; with 0 (yes) chosen it ... |
| `clear_overlay_callback_pool` |  |
| `allocate_first_free_overlay_callback` |  |
| `release_overlay_callback_record` | Clears one overlay callback record so the pool can use it again |
| `invoke_overlay_callbacks` |  |
| `draw_overlay_pool_and_avatars` |  |
| `draw_overlay_rectangles` | Draws the entries of an overlay's list as textured sprites or solid rectangles |
| `draw_black_overlay_chain` | Draws the black boxes of the list D_005DA054 |
| `submit_visible_lobby_avatars` |  |
| `prepare_avatar_bone_matrices_and_submit_visible_submeshes` | Draws a lobby avatar's model with its skin matrices (kept in the lobby work area at +0x12A40): each part that has a packet group and is shown, with its ... |
| `load_lobby_dictionary_into_workspace` | Reads the lobby dictionary's image file into the workspace (File 1: +0x47640, File 2: +0x32100) |
| `select_lobby_song` | Selects lobby song i: keeps its table entry (D_005DB040) in the work at +0x8C8 and loads sound bank i |
| `load_lobby_scene_files` |  |
| `init_lobby_avatar_workspace` |  |
| `func_00548CD0` |  |
| `load_avatar_model_resources` | Sets up the model slot of a lobby character (w[3] the slot, w[0xB98] the kind) and starts loading it |
| `load_mp80_motion_table` |  |
| `LobbyCamera_LoadSpot` |  |
| `update_camera` | Each frame: with debug display 0x2B on, lets the debug camera move and prints the camera's values on lines 0x30 to 0x33; otherwise sends the camera to the ... |
| `populate_lobby_keyboard_snapshot_adapter` |  |
| `start_music_if_idle` | Starts archive member a0 on stream channel 0 when that channel's status is 0 or 5 |
| `stop_music` | Stops stream channel 0 |
| `create_overlay_draw_item_26` | Adds an overlay callback record of kind 38 and switches it on |
| `func_00549B30` |  |
| `NodePool_AddRecord` |  |
| `func_00549C10` | The same code as evaluate_cosine_radial_light_weight, other symbols |
| `Light_ClearBytes` |  |
| `xz_to_grid_coords` | Turns a world position (x and z) into a cell of the 50-unit scene grid g; stores the cell and returns 1 when it lies inside the grid |
| `load_scene_grid_header_and_fixed_bitmap` |  |
| `run_startup_step` | Runs the start-up step that byte 0xE of o selects (identity request, notice, configuration choice, timed message, connection mode and the later steps up to 9) |
| `show_three_line_notice` |  |
| `test_notice_priority` | Whether a notice of the given level (0 to 4) may be shown for the account state in gLobbyEntryKind (0 to 3): level 0 always, level 4 for every state, the ... |
| `show_timed_message` |  |
| `choose_connection_mode` |  |
| `dispatch_config_selection_modes` | Runs the step of the configuration chooser: 0 sets it up, 1 chooses, 2 confirms a named configuration, 3 a default one; -1 for any other step |
| `init_config_chooser` |  |
| `choose_config_and_route` |  |
| `show_notice_then_finish` | Shows an error notice for 60 frames, closes the modal with id 0x4C, waits 60 more frames, then returns 1 |
| `run_confirm_choice_box` | A box of count buttons over the front end (cursor unk43C): circle confirms (unk43F), cross by kind: 0 closes the box at once, 1 moves the cursor to the last ... |
| `create_overlay_layout_lists` |  |
| `FrontEnd_OnAnswerSubStepOn` |  |
| `ServerMessage_BlockOnScreens` |  |
| `flag_server_notice_1` | The answer to a request: sets gServerNoticeFlag to 1 and reads the server's message |
| `Chat_FetchMessage` |  |
| `capture_session_text_notice` |  |
| `mark_mode5_notice_state2` |  |
| `flag_server_notice_2` | The answer to a request: sets gServerNoticeFlag to 2 and reads the server's message |
| `store_plaza_joined_users` | Stores the joined-users record of the room just received (cnet's last receive number) in the plaza list |
| `store_lobby_joined_users` | Stores the joined-users record of the room just received in the lobby list |
| `store_room_name` | Stores the name of the room just received in its PlazaInfo entry |
| `store_room_joined_users` | Stores the joined users of the room just received in its PlazaInfo entry |
| `store_lobby_status` | Stores the lobby status of the room just received in its PlazaInfo entry |
| `empty_registered_session_callback` | A session callback that does nothing |
| `latch_mode3_event` |  |
| `latch_mode_3_4_13_event` |  |
| `MatchEntry_ReadJoin` |  |
| `ChatBinary_OnReceive` |  |
| `CallBack_Event_Login` | The lobby server's answers while logging in (res.val -1 for a refusal, res.id which answer) |
| `FrontEnd_OnAnswerSubStepOr7` |  |
| `Annex_ReadPlayerCount` |  |
| `Room_OtherLeftCallback` | A lobby callback: someone else left the room |
| `PersonalRecord_OnAnswer` |  |
| `FrontEnd_OnAnswerSubStep8` |  |
| `start_request_timeout` | Starts a wait of 0xE10 frames and clears its time-out flag |
| `wait_request_or_leave` | Counts the wait down by one frame; when it runs out sets the flag, enters screen mode 4 and returns 1 |
| `record_battle_result` | Fills in the record of the match just played (BattleResult) and hands it to the lobby client to send; also copies the stage numbers to the screen (w) and sets ... |
| `func_0054EFD0` | Which kinds the accounts (gAccountList, 0x104 bytes each, gAccountCount of them) have: 1 for state 1 or 3, 2 for state 2 or 3 |
| `Caption_Spawn` |  |
| `func_0054F0E0` |  |
| `draw_caption_text` | Draws caption text number index of table at the place of D_005DE510 (x) and D_005DE514 (y), while D_0062E680 is set |
| `IsSjisLead` | a Shift-JIS lead byte |
| `draw_tagged_text_default_font` | Draws up to 26 pieces of text from (x, y), if it starts with a single-byte character (not a Shift-JIS lead) |
| `draw_tagged_text_sized` | draw_tagged_text_default_font with the glyph size (a) and the line height (b) given |
| `spawn_menu_widgets_from_table` | Opens list page id's widgets from its two tables, each watching obj, until the widget pool runs out |
| `alloc_menu_widget_obj` | Takes a free overlay pool entry and fills it from the widget definition d (kind, update function, channel); NULL when the pool is full |
| `animate_choice_arrow_visibility_and_alpha_phase` | A list page's pulsing arrow: shown unless the list it watches is at its start (arrow 0, unk3 0) or its end (arrow 1); its brightness follows a sine wave |
| `draw_choice_row` | A line of a list page (w->channel the page, w->unk3 the line), lit while the page has chosen it; page 8 only has gLobbyCount lines |
| `draw_scrolled_choice_row` | A line of a list page's text: w[2] the page, w[3] the line; lit (w[1]) while it is the chosen one (D_0062E677) |
| `widget_cb_icon_anim` | The animated icon beside a list page's lines: lit while the page has chosen its line, its frame moving back by unk3A each frame |
| `draw_choice_labels` | A label of a list page (w[2] the page, w[3] the label); labels 2 to 8 are the names of the found players' rows |
| `create_modal_with_choice_cursor` | Opens a modal message with a choice cursor for message a (b goes to the choice callbacks); File 2 picks another choice variant for messages 0x86, 0x88 and 0xAF |
| `create_modal_with_payload` |  |
| `create_two_modal_choice_cursor_callbacks` | NOT USED BY FILE 2: its own is in online/lobby/menus/screen_widgets_f2.c |
| `create_modal_for_tagged_text` |  |
| `Widget_ChannelMatches` |  |
| `draw_tagged_text_modal` | A widget showing the page at w->unk10 (w->channel == 1: with the received handle above it) until the page's channel changes |
| `draw_text_items` | Draws the text items starting at e one after another up to the item marked as last |
| `draw_text_item` | Draws the text item e with the string p in place of its own |
| `spawn_room_header_widget` | Adds an overlay entry on channel chan that draws the room header label |
| `draw_header_label` | NOT USED BY FILE 2: its own is in online/lobby/rooms_and_floors/room_header_f2.c |
| `enable_special_black_overlay_pass` |  |
| `create_progress_overlay` |  |
| `progress_gauge_dismiss` |  |
| `ProgressBar_Draw` | The bar and percentage shown while D_0062EB9C counts up to 200: widget 0 the frame, widget 1 the bar, its width D_00239EB4 per unit, and the number in full ... |
| `resolve_session_profile_blob_workspace` | Returns the work area at gScreenWorkMem[0] + 0x15540, which the functions below read as 0x48-byte records with names and labels |
| `resolve_profile_record_name` |  |
| `resolve_profile_record_resource` |  |
| `read_profile_record_byte_two_when_valid` |  |
| `read_profile_record_byte_one_when_valid` | Returns byte 1 of profile record i when the record is in use, else 0 (File 2 has no such byte and always returns 0) |
| `resolve_profile_label_record` | Returns the address of label record i inside the session profile blob |
| `read_profile_blob_signed_mode_byte` | Returns the profile blob's signed mode byte (File 2 has none and returns 0) |
| `read_session_selection_count` | Returns the count byte of selection entry i in the system save |
| `resolve_current_selection_entry` | The chosen entry of slot i's list; with none chosen, 4 if the list is not empty and -1 if it is |
| `read_first_selection_entry_signed_byte` | Returns a signed byte of selection entry i in the system save |
| `set_lobby_text_colour` | Sets the lobby text colour to kind (the switch passes every kind on unchanged) |
| `set_text_cell_20` | Sets the lobby text size to 20 by 20 |
| `func_us_00580420` | When the room holds a match, passes each listed room that has a second name field to func_us_0059AD20 (SLUS_207.65 0x580420) |
| `Softkey_free_0` | Does nothing and returns 0 |
| `Softkey_free_1` | Does nothing and returns 0 |
| `Lobby_InitKeyboard` |  |
| `sk_key_repeat` | Key repeat for the on-screen keyboard: the buttons newly pressed (trig), or, after 10 frames and then every 3 (File 2: 2), those of them still held |
| `sk_cmd_input` | Types a key: while the pad has the keyboard (skbActive 1), the on-screen key goes to the symbol list's own input (symbolMode), or to sk_moji_input while ... |
| `sk_reibun_input` | Types the example phrase of the keyboard's phrase palette into the text; File 2 sounds 5 when the phrase is empty |
| `show_unchosen_entry_marker` | A marker beside a list line: set up, then each frame shown (drawn flag 1) while the watched page's chosen line (page[0]) is not this widget's line (w[3]), and ... |
| `open_popup_menu_on_button` | Opens the popup menu when the pad's 0x8000 button is pressed (and none is open, no keyboard, the page has items): allocates its two widgets, which run ... |
| `set_avatar_action` | Sets the avatar's action number to kind and starts that action's motion |
| `run_chosen_popup_item` | Carries out the popup menu's chosen item (byte 0x42D): the member page, user search, mailbox, a message box, a transaction or a screen change; a message box ... |
| `msgbox_task_notice` | A message that waits, takes a button and closes |
| `update_modal_choice_cursor` | A marker beside a list widget: lights up and scrolls its shine until the page closes |
| `classify_member_field` | The fewest of the n players' three flags set against the entry that mode picks, at most 3 |
| `draw_popup_menu_and_help` | Draws the popup menu's list of items, the chosen one highlighted, and item n's two lines of help |
| `draw_text_segments` | Draws the parsed segments (up to 30): applies each one's layout flags (alignment, size, colour, line breaks), then the text |
| `draw_id_and_handle_windowsF2` | Draws the windows for choosing and confirming the player's ID and handle name (File 1's draw_id_and_handle_windows, with the chosen row at the selection's byte ... |

### [option_screen_f2.c](option_screen_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_area_marker_colour` | Widget task: sets the widget's colour from the table D_005E89A0, by the chosen area (area[7]) |
| `apply_option_flags` | Copies the option screen's choices into the game's options and sends netaq the last two |
| `Lobby_RunScrollBar` | Widget task: a scroll bar, its length the share of the lines shown and its top at the first line |
| `func_005B8E60` | Widget task: prints the area number at the top right |

### [options_f2.c](options_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `cnLBS_Answer_PatchFinish` | The server's end of patch command: answers it |
| `tagAct_140` | The server's layout tag 140: tells the layout an input field ends |

### [overlay_box_tables_f1.c](overlay_box_tables_f1.c)

**File 1 only.**

### [overlay_box_tables_f2.c](overlay_box_tables_f2.c)

**File 2 only.**

### [overlay_dialogs_f2.c](overlay_dialogs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `NoticeDialog_Run` | Runs the server notice box when one is waiting and the screen allows it |
| `Dialog_ClearSteps` | Closes the notice box: clears its request flag and its steps |
| `DownloadDialog_Run` | Runs the file download box when one is waiting and the screen allows it |
| `Dialog_EndToFrontEnd` | Ends the dialogs over the screen and goes back to the front end's lobby state |
| `tick_minute_flag` | While on, counts 1800 frames (a minute at 30 a second), then raises a flag and starts again |

### [plaza_scene_tables_f1.c](plaza_scene_tables_f1.c)

**File 1 only.**

### [ported_end_of_netwk.c](ported_end_of_netwk.c)

| Function | What it does |
|---|---|
| `QuickEntry_MakeRoom` | The quick entry's own room, File 2's order: makes a room on the floor, reads the floor's room rules and copies them to the found rooms, sends our short record ... |
| `MatchStart_Run` | The match-start steps (unk10): fades out, asks the server, plays the floor's music, brings the other players' avatars into the room ... |

### [ported_front_end_small.c](ported_front_end_small.c)

| Function | What it does |
|---|---|
| `LobbyLogin_RunStep` | The start-up's login step: registers the lobby server's notice handlers and the first data the login sends (the game's version and the network device's state), ... |
| `LoginWarning_RunStep` | The start-up's login warning step: shows the server's warning message when its level calls for it (after the seconds it asks to wait, until the confirm ... |
| `LobbyPatch_RunStep` | The start-up's patch step: reads the patch information, fades out, runs the network screens that apply the patch until they finish (or fail), then reports the ... |
| `AccountChoice_RunStep` | The start-up's account step: reads the accounts the login server returned (ids, handles and mini data) into the configuration list, lets the player choose one ... |
| `RoomMembers_TakeJoiner` | Takes a player who joins our room (File 1's Room_TakeJoiner): on screen 5 it only tells the joiner 2 |
| `BattleResult_RecordF2` | File 2's record_battle_result: fills in the record of the match just played and hands it to the lobby client to send |
| `IsSjisLead` | Splits the text at the cursor into at most 30 segments of start pointer and byte length; returns the next free segment |
| `split_text_into_segments` |  |

### [quit_input.c](quit_input.c)

| Function | What it does |
|---|---|
| `QuitMenu_ReadInput` | Takes the confirm, cancel and direction input of the quit menu; a held direction repeats every 8th frame |

### [ranking_line_f1.c](ranking_line_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Lobby_RunRankingLine` | Widget task: one line of the ranking list, by slot |
| `func_005C04F0` | Widget task: one line of the full ranking list, by slot as Lobby_RunRankingLine |

### [ranking_line_f2.c](ranking_line_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005B8390` | Widget task: one line of the ranking list, by slot |

### [screen_widgets_f2.c](screen_widgets_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TextLine_Draw` | Widget callback: the plaza list's title, "AREA select" (Japanese on screen) |
| `ServerMessageBox_Run` | Shows the server's message, or a fixed one when there is none, until a button closes it |
| `PlazaSettings_TakeChanged` | Takes the server's answer: when the plaza settings changed, raises a flag and fetches the server's message |
| `draw_yes_no_cursor` | Widget callback: the cursor of a yes/no box, beside the answer chosen |
| `spawn_clock_widget` | Starts the clock widget |
| `clock_widget_cb` | Draws the time at the bottom of the screen |
| `ListWidget_Setup` | Sets a list widget up for its kind of list: which rows it shows and how far it can scroll |
| `Screen_BuildWidgets` | Makes a screen's widgets from its list, with its heading |
| `Widget_DrawTitle` | Widget callback: the "NO RECORD" line above the widget |
| `Widget_SetOffset` | Moves the widget up a little from where it would be drawn |
| `Widget_DrawDisplayList` | Draws the picture of the widget's number |
| `ui_alloc_render_record` | Starts a widget that draws a picture for the target on the given channel |
| `ui_task_anim_reset` | Resets the widget's animation: how fast it moves back, its colour and its visibility |
| `create_two_modal_choice_cursor_callbacks` | Makes the two cursor widgets of a yes/no box; owner 2 uses the other pair of pictures |
| `spawn_message_widget_with_data` | Makes a message box widget with its yes/no cursor; ids 0x86, 0x88 and 0xAF use other pictures or cursors |
| `frames_to_clock_time` | Splits a play time in frames, at 30 a second, into hours (99 at most), minutes and seconds |

### [scroll_bar_f1.c](scroll_bar_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Lobby_RunScrollBar` | Widget task: a scroll bar, its length the share of the rows shown and its top at the first row shown |

### [select_pictures_f1.c](select_pictures_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `NetSelect_DrawPictures` | The same code as DEMO.BIN's draw_select_pictures: draws n elements' pictures, the blend mode by kind (b), mirrored (c) or drawn as two triangles (d); an ... |

### [title_wait_f2.c](title_wait_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_WaitThenStartOnline` | Waits 30 frames, then starts the online side: sets the cleanup callback of slot 4, loads the font and its text list and the assets, sets NETAQ's network mode ... |

Made by `tools/signs.py`.
