# Accounts and records

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **accounts and records**

**This folder:** Accounts, players' records and results.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [account_page_f2.c](account_page_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AccountPage_Draw` | Draws the account page of the account chosen in the menu: its text, the account's name centred at the top and its two amounts with their labels |

### [front_prefs.c](front_prefs.c)

| Function | What it does |
|---|---|
| `save_personal_data_and_load_dictionary` | Saves a copy of the personal data, runs its steps (LobbyPage_RunBrowserStep) and, if the data changed, sends it to the server; then shows message 0x14 for up ... |

### [lobby_server_connect.c](lobby_server_connect.c)

| Function | What it does |
|---|---|
| `receive_lobby_packet` | Reads one lobby message from sock: the 12 header bytes into hdr, then the payload (hdr bytes 4-5, big-endian, long) into data, part by part when it is longer ... |
| `LobbyConnect_Reset` | Clears the state of the steps that connect to the lobby server |
| `poll_lobby_connect` | Runs one step of the connection to the lobby server; returns 1 once it is connected, 0 while it is still working and -1 on failure |
| `LobbyServer_Connect` | Connects to the lobby server of the chosen account: reads the account's "host:port" text, looks the host up, opens the connection and waits up to 20 seconds ... |
| `LobbyConnect_ResetRetries` | Clears the retry counters of the connection to the game server |
| `LobbyConnect_StepStart` | Connection step 0: counts the attempt, resets the wait counters and closes the old socket |
| `LobbyConnect_StepOpenSocket` | Connection step 1: opens a connection to the game server's address and waits 300 frames for it; after more than three tries it gives up (step 99) |
| `LobbyConnect_StepStartMessages` | Connection step 3: starts the lobby's message exchange on the new socket (LobbyToMcsInit) and allows 1,800 frames for the server's challenge |
| `LobbyConnect_StepAnswerChallenge` | Connection step 4: waits for the server's challenge (message 0x1031) and answers it with the account's secret text encoded with the server's number |
| `LobbyConnect_StepAdvance` | Connection step 5: moves on to the next step |
| `LobbyConnect_StepStartGame` | Connection step 6: the connection is ready, so it starts the game from the lobby |
| `LobbyConnect_StepFailed` | Connection failed (step 99): sets the lobby's avatars, widgets and keyboard up again and returns the account screens to their first state |
| `LobbyConnect_RunStep` | Runs the connection step the retry counter names; returns 1 after the last step (6) has run |
| `func_005BBD90` | Waits for the TCP connection to open, stepping back to retry after a pause when it fails or takes too long |

### [lobby_values_for_other_parts.c](lobby_values_for_other_parts.c)

| Function | What it does |
|---|---|
| `Lobby_GetTimeLimit` | Stores the match time limit: 54,000 frames (15 minutes) in File 1; File 2 stores the value of a variable instead |
| `Match_TakeRoomMembers` | Hands the room's member data to the match: clears netaq's entries and adds one for each member, then stores the room's three list settings and its rule for the ... |
| `func_005BE100` | Returns the second lobby flag byte when the first is set, otherwise the third |
| `func_005BE130` | Returns the fourth lobby flag byte (File 1 only) |

### [mail_account_screens.c](mail_account_screens.c)

| Function | What it does |
|---|---|
| `cnLbc_Init_NgServerId` | Forgets which accounts have been tried already: clears the list and its count |
| `AccountList_Build` | Builds the list of up to ten accounts |
| `AccountList_ChooseCurrent` | Makes the account chosen in the list the current one and returns 1 |
| `AccountScreens_Restart` | Starts the account screens again from their first state |
| `arm_screen_state1_mode7` | Starts the account screens again at their second state |
| `AccountPage_StartSecondMode` | Starts the account web page in its second mode |
| `set_substate5_with_val` | Sets the screen's state to 5 and stores a value for it |
| `AccountScreens_FirstState` | First state of the account screens |
| `MailScreen_NextAccount` | Moves the mail screen on to the next stored account, by why the screen opened: tries the next account, opens the account menu when there is a choice, or ends ... |
| `AccountScreens_NextAndWait` | Moves the account screens to their next state and starts a wait: 5 minutes of frames in File 1, a stored length in File 2 |
| `AccountScreens_RunMenu` | Account screens, state 3: runs the account menu |
| `AccountScreens_OpenPage` | Account screens, state 4: waits until the sound has stopped, then clears the widgets and starts the account web page in its second mode |
| `AccountScreens_Leave` | Account screens, state 5: leaves them for a reason (set_substate5_with_val: 0 the connection failed, 1 the idle count ran out) |
| `AccountFolder_RunMenu` | The account folder menu: moves the cursor through the accounts; confirm opens the chosen one when its total is not zero, cancel switches to the leave question |
| `confirm_leave_account_menu` | Asks yes or no before leaving the account menu: yes leaves (the folder menu then returns -2), no goes back to the folder list |
| `build_menu_node_list` | Makes the account menu's widgets from their table, then the screen header and the black backdrop |
| `register_render_callback` | Makes the widget that draws the account page (AccountPage_Draw) |
| `AccountPage_Draw` | Draws the account page of the account chosen in the menu: its text, the account's name centred at the top and its two amounts with their labels |
| `AccountPage_Start` | Starts the account web page: sets the account screens to the page state and clears the page's steps |
| `AccountPage_Run` | Runs the account web page: starts the built-in web browser on the address of the account (the page for mode 1 or mode 2), runs it each frame and, when it ends, ... |
| `run_account_screens_frame` | Runs one frame of the account screens by their state, then runs the widgets |
| `run_account_menu_step` | Runs the account menu's current step: 0 lists the accounts, 1 builds the menu, 2 the folder menu, 3 the wait and 4 the leave question; -1 when there is no step |
| `wait_for_account_notice` | Waits about five seconds, cut short by the confirm button after half a second |
| `AccountMenu_BuildStep` | Account menu, step 1: builds the menu's widgets and, after 21 frames, moves on (to the wait step when asked) |
| `AccountMenu_Start` | Starts the account menu: lists the accounts of the first kind (1 or 3) and then those of the second kind (2 or 3) for the two-column menu, then builds the ... |

### [mail_account_screens_f1.c](mail_account_screens_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `switch_account_marker` | Picks the marker's picture by which of the two lists the chosen account is in (File 1 only) |

### [name_entry_f2.c](name_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Mailbox_StepBlockSender` | Blocks the sender of the mail picked: asks yes or no, then adds the name to the refused senders (D_008B5440), whose mail is dropped; says so when the name is ... |
| `WriteMail_StepConfirmSend` | Asks yes or no (message -0x7A) before the mail is sent; on yes runs send_mail_to_targets |
| `send_mail_to_targets` | Sends the written mail to each of the three recipients in turn, shows how many arrived and waits for a button; returns 1 when finished |
| `WriteMail_StepConfirmRemoveRecipient` | Asks yes or no (message -0x78) before the chosen recipient is removed; on yes empties that recipient |

### [online_results_and_rankings_short.c](online_results_and_rankings_short.c)

| Function | What it does |
|---|---|
| `open_chat_line_on_key` | Opens the chat line when a character key or the pad's 0x200 was pressed; returns whether it did |
| `SendChat` | Sends what the keyboard holds as a chat line |
| `run_chat_line` | The chat line: while the keyboard is up, sends the line on OK (Enter also checks it first) and returns 1; else button 0x100 turns the chat window on and off ... |
| `advance_chat_window_line` | Goes on to the next of the chat window's 50 lines, dropping the oldest when they are used up |
| `List_ReadUpKey` | The list's "next" key with key repeat: 1 for a step of one, 5 for a page, 0 for nothing |
| `handle_logout_answer` | The answer to logging out or leaving (ConnectionEnded_RunLeaveSteps): goes on to its caption |
| `func_005ABC10` | Puts up the lobby list: its widgets, its header and the black background |
| `func_005ABC90` | The room list's widgets: the cursor bar and marks (by unk2), and with unk2 0 the selected floor's name and number under their captions |
| `handle_lobby_enter_answer` | The answer to entering a lobby: opens the room list, or goes back to the first step |
| `init_dir3_room_frontend` |  |
| `switch_front_subscreen` | Goes to step 4 of the room list, at the place how names, and closes every dialog and the keyboard |
| `show_lobby_message` | Shows a dialog (unk15) in step 4 of the room list |
| `run_lobby_subscreen` | A frame of the room list: unless FrontEnd_HandleRequests takes it, runs the screen unk1 names |
| `run_room_list_phase` | Runs the room list's step unkE |
| `run_room_entry_steps` | Runs the step unkF of step 3 of the room list |
| `select_room_as_host` | The first step of making a room: asks the server for the one picked and waits |
| `handle_room_create_answer` | The answer to making a room: goes on as its host, or shows the server's message |
| `func_005AF970` | The answer to request 0xA of unk42B (File 2: 0xB): goes on to the next step, or shows message 0x48 |
| `RoomSettings_OnResult` | The answer to sending the new room's settings: goes on to the next step |
| `RoomAttributes_OnResult` | The answer to setting the room's attributes: goes on to the next step |
| `handle_short_record_send_answer` | The answer to sending our short record: goes on to the next step, whether it arrived or not |
| `handle_room_rules_answer` | The answer to asking for the room's rules: goes on to the next step, or shows message 0x48 |
| `handle_room_members_answer` | The answer to asking for the room's members: goes on to the next step |
| `handle_leave_lobby_answer` | The answer to leaving the lobby: goes back to the lobby list, or to the first step when it failed |
| `func_005AFC50` | The answer to leaving the room: opens the room list again, or goes to screen mode 4 when it failed |
| `func_005AFCC0` | The answer to leaving the room (request 0x13): goes back to the room list's first step, or to screen mode 4 when it failed |
| `handle_room_enter_answer` | The answer to entering a room: goes on to the next step, or shows the server's message |
| `advance_screen_sub_step` | Goes on to the next sub-step, unk12 |
| `RoomSlot_FindNextListed` | The next room slot from i that is listed and is not D_00631CF4's, going up when dir is set and down when not; i itself when there is none |
| `func_005B3B30` | Shows message 0x14 for 0x4C frames and then runs reset_screen_object_and_close_keyboard; its third step leaves the annex (request 0x6211) and waits |
| `handle_room_member_slots_answer` | The answer to asking for a room's members: reads the four slots' ids, names and records |
| `handle_room_property_answer` | The answer to asking for the property of the room picked: keeps it, and its first byte in gLobbyDialogGrow; 0 when it failed |
| `handle_room_user_count_answer` | The answer to asking for the number of users in the room picked: keeps it, 0 when it failed |
| `handle_match_entry_answer` | The answer to asking who has entered a room's match: keeps the two counts, 0 when it failed |
| `handle_room_name_answer` | The answer to asking for our room's name: keeps it, empty when it failed |
| `handle_room_join_info_answer` | The answer to asking for our room's join information: keeps its five counts, 0 when it failed |
| `Room_TakeRulesAnswer` | The answer to asking for the room's rules: goes on to the next step, whether it came or not |
| `RoomPropertyOn_OnResult` | The answer to setting the room's property to 1: goes on to the next step, or to step 2 of unkF 7 when it failed |
| `RoomPropertyOff_OnResult` | The answer to setting the room's property to 0: goes on to the next step, or to unkF 6 when it failed |
| `Room_TakeLeaveAnswer` | The answer to leaving the room: opens the room list again, or goes back to the first step when it failed |
| `handle_timing_value_answer` | The answer to asking for the timing value: goes on to the next screen, or shows the server's message |
| `go_to_screen_9` | Goes to screen 9 from its first step |
| `func_005BC370` | Screen 9: goes on to screen 6 when gBrowserKeepAccount is set, else releases the pictures, effects, shells and items |
| `start_room_list_request` |  |
| `handle_plaza_list_answer` | The answer to asking for the plazas: numbers them and takes their status and name, or the server's message |
| `handle_room_member_names_answer` | The reply with the four slots' players: reads them and fills their name rows |
| `handle_lobby_list_answer` | The answer to asking for the lobbies: numbers them and takes their status, name and explanation, or the server's message |
| `cycle_scenario_choices` | Moves the row cursor left and right over the entries that exist, wrapping round |
| `handle_room_count_answer` | A room's number request (Lobby_AskRoomTimeLeft's callback): asks for the count of gLobbyFloor's room into gRoomRestTime, or clears it |

### [online_results_and_rankings_short_f2.c](online_results_and_rankings_short_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `advance_download_sub_step` | The file download's answer (Download_StepFiles in lobby_entry_f2.c): moves its sub-step on |
| `func_005AA770` | Request 0xC's answer: moves the screen's step (gNetFrontStep3) on |
| `func_005AA7C0` | Request 0xE's answer: moves the screen's step on |
| `advance_lobby_sub_step` | Moves the screen's sub-step on |
| `func_005D2EA0` | As func_005AA770, for another screen |
| `func_005D2EF0` | As func_005AA7C0, for another screen |

### [ported_results_short.c](ported_results_short.c)

| Function | What it does |
|---|---|
| `RoomEntry_ReadRules` | Reads the chosen plaza's room rules from the server, then copies the rooms found into the room list and fills the scenario pick list |
| `Handoff_RunMemberScreen` | The hand-over screen's member page: builds the room's detail or the match details, shows the picked member's record (copied from the four members' records ... |

Made by `tools/signs.py`.
