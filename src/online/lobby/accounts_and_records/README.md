# Accounts and records

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **accounts and records**

**This folder:** Accounts, players' records and results.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [account_page_f2.c](account_page_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005BDAC0` | Draws the page of the row chosen in D_0062EB00 (byte 7): its two long texts, its name centred at the top, two address fields with their labels and the page's ... |

### [front_prefs.c](front_prefs.c)

| Function | What it does |
|---|---|
| `update_prefs_and_rebind_dictionary` | Saves a copy of the personal data, runs its steps (func_00540FA0) and, if the data changed, sends it to the server; then shows message 0x14 for up to 300 ... |

### [name_entry_f2.c](name_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Mailbox_StepBlockSender` | Blocks the sender of the mail picked: asks yes or no, then adds the name to the refused senders (D_008B5440), whose mail is dropped; says so when the name is ... |
| `name_entry_kbd_menu` | Name entry dialog with message -0x7A: yes sends the three targets' files (func_005CECD0) |
| `func_005CECD0` | Fetches the three targets' files one after another (request 0x1D) into the message, then waits for a button; returns 1 when done |
| `name_entry_kbd_menu2` | Name entry dialog with message -0x78: no clears the chosen target |

### [online_results_and_rankings_short.c](online_results_and_rankings_short.c)

| Function | What it does |
|---|---|
| `func_005A7C90` | Opens the chat line when a character key or the pad's 0x200 was pressed; returns whether it did |
| `SendChat` | Sends what the keyboard holds as a chat line |
| `func_005A7CE0` | The chat line: while the keyboard is up, sends the line on OK (Enter also checks it first) and returns 1; else button 0x100 turns the chat window on and off ... |
| `func_005A7F60` | Goes on to the next of the chat window's 50 lines, dropping the oldest when they are used up |
| `func_005A7FF0` | The list's "next" key with key repeat: 1 for a step of one, 5 for a page, 0 for nothing |
| `func_005A98C0` | The answer to logging out or leaving (func_005A9690): goes on to its caption |
| `func_005ABC10` | Puts up the lobby list: its widgets, its header and the black background |
| `func_005ABC90` | The room list's widgets: the cursor bar and marks (by unk2), and with unk2 0 the selected floor's name and number under their captions |
| `func_005AC030` | The answer to entering a lobby: opens the room list, or goes back to the first step |
| `init_dir3_room_frontend` |  |
| `route_directory_errors` | Goes to step 4 of the room list, at the place how names, and closes every dialog and the keyboard |
| `set_prompt_state` | Shows a dialog (unk15) in step 4 of the room list |
| `gate_dir3_frontend_dispatch` | A frame of the room list: unless func_00542890 takes it, runs the screen unk1 names |
| `roomlist_page_router` | Runs the room list's step unkE |
| `join_room_router` | Runs the step unkF of step 3 of the room list |
| `select_room_as_host` | The first step of making a room: asks the server for the one picked and waits |
| `func_005AF8D0` | The answer to making a room: goes on as its host, or shows the server's message |
| `func_005AF970` | The answer to request 0xA of unk42B (File 2: 0xB): goes on to the next step, or shows message 0x48 |
| `func_005AF9F0` | The answer to sending the new room's settings: goes on to the next step |
| `func_005AFA40` | The answer to setting the room's attributes: goes on to the next step |
| `func_005AFA90` | The answer to sending our short record: goes on to the next step, whether it arrived or not |
| `func_005AFB00` | The answer to asking for the room's rules: goes on to the next step, or shows message 0x48 |
| `func_005AFB80` | The answer to asking for the room's members: goes on to the next step |
| `func_005AFBD0` | The answer to leaving the lobby: goes back to the lobby list, or to the first step when it failed |
| `func_005AFC50` | The answer to leaving the room: opens the room list again, or goes to screen mode 4 when it failed |
| `func_005AFCC0` | The answer to leaving the room (request 0x13): goes back to the room list's first step, or to screen mode 4 when it failed |
| `func_005AFD40` | The answer to entering a room: goes on to the next step, or shows the server's message |
| `func_005B3180` | Goes on to the next sub-step, unk12 |
| `func_005B3900` | The next room slot from i that is listed and is not D_00631CF4's, going up when dir is set and down when not; i itself when there is none |
| `func_005B3B30` | Shows message 0x14 for 0x4C frames and then runs func_005407B0; its third step leaves the annex (request 0x6211) and waits |
| `func_005B3C00` | The answer to asking for a room's members: reads the four slots' ids, names and records |
| `func_005B3C90` | The answer to asking for the property of the room picked: keeps it, and its first byte in gLobbyDialogGrow; 0 when it failed |
| `func_005B3D30` | The answer to asking for the number of users in the room picked: keeps it, 0 when it failed |
| `func_005B3E10` | The answer to asking who has entered a room's match: keeps the two counts, 0 when it failed |
| `func_005B3E70` | The answer to asking for our room's name: keeps it, empty when it failed |
| `func_005B3F00` | The answer to asking for our room's join information: keeps its five counts, 0 when it failed |
| `func_005B3FE0` | The answer to asking for the room's rules: goes on to the next step, whether it came or not |
| `func_005B4060` | The answer to setting the room's property to 1: goes on to the next step, or to step 2 of unkF 7 when it failed |
| `func_005B40E0` | The answer to setting the room's property to 0: goes on to the next step, or to unkF 6 when it failed |
| `func_005B4150` | The answer to leaving the room: opens the room list again, or goes back to the first step when it failed |
| `func_005B41E0` | The answer to asking for the timing value: goes on to the next screen, or shows the server's message |
| `reset_lobby_sm_flags` | Goes to screen 9 from its first step |
| `func_005BC370` | Screen 9: goes on to screen 6 when D_0023BD3C is set, else releases the pictures, effects, shells and items |
| `init_dir3_browse_phases` |  |
| `func_005ABE10` | The answer to asking for the plazas: numbers them and takes their status and name, or the server's message |
| `func_005B4290` | The reply with the four slots' players: reads them and fills their name rows |
| `func_005ABF20` | The answer to asking for the lobbies: numbers them and takes their status, name and explanation, or the server's message |
| `cycle_scenario_choices` | Moves the row cursor left and right over the entries that exist, wrapping round |
| `func_005D3320` | A room's number request (func_0055C6A0's callback): asks for the count of D_0062DCC0's room into D_0062EB80, or clears it |

### [online_results_and_rankings_short_f2.c](online_results_and_rankings_short_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00545B30` | The file download's answer (Download_StepFiles in lobby_entry_f2.c): moves its sub-step on |
| `func_005AA770` | Request 0xC's answer: moves the screen's step (D_0062E240) on |
| `func_005AA7C0` | Request 0xE's answer: moves the screen's step on |
| `func_005AE320` | Moves the screen's sub-step (D_0062E242) on |
| `func_005D2EA0` | As func_005AA770, for another screen |
| `func_005D2EF0` | As func_005AA7C0, for another screen |

### [online_results_and_rankings_small.c](online_results_and_rankings_small.c)

| Function | What it does |
|---|---|
| `func_005A80E0` |  |
| `IsLead0` |  |
| `func_005A81D0` | Adds a chat message to the window: a line of at most 0x40 columns counting the sender's name, the rest on the next line |
| `Lb_shop_tag_init` |  |
| `func_005A8490` | Sets the colour of a line of the list at D_003065F4 + 0xD7640: kind 0 its entry i's mark (a digit picks one of D_0023B7C8), kind 1 its name (D_0062FC0C's ... |
| `alloc_chat_row_marker_cbs` |  |
| `play_transition_sfx` |  |
| `connect_flow_router` | Runs the step byte 0x10 of o selects |
| `func_005A9050` | The connection-lost steps (unk11): fades, plays the reason's sound, leaves the lobby and closes the socket, then goes back by the reason: to the memory card ... |
| `func_005A9280` |  |
| `reset_wait_overlay_state` |  |
| `func_005A9690` | Leaves the lobby from the screen's "leave" question (steps by unk429): logs out (kind 0, 2 and 7) or leaves the lobby (1 to 5), waits up to 0x384 frames, then ... |
| `check_confirm_input` |  |
| `func_005A9900` |  |
| `func_005A9920` |  |
| `func_005AAA10` |  |
| `alloc_message_browser_text_cb` |  |
| `draw_message_browser_resource` |  |
| `update_unread_marker` |  |
| `func_005AB210` | Puts name and comment in a list of 50 rows: 0 if the name was there, 1 if a free row was taken, -1 if none |
| `func_005AB2F0` | Bumps unk18 of the friend row named name (of 50), unless it is -1; 1 if there is such a row, else -1 |
| `func_005AB360` |  |
| `func_005AB3B0` |  |
| `func_005AB490` |  |
| `func_005AB530` |  |
| `func_005AB5C0` |  |
| `func_005AB620` |  |
| `func_005AB9D0` |  |
| `func_005ABAB0` | The member list's widgets: with unk2 0 the floor's name and how many of its members are marked; with unk2 1 the chat window's arrow |
| `select_room_status_route` |  |
| `func_005ACA70` | Step 2 of joining a room: the search screen's cursor (unk8D0[7]: 0 name, 1 password, 2 to 7 the areas, 8 and 9 the page controls, 10 the search button); first ... |
| `func_005ACCE0` |  |
| `func_005ACEE0` |  |
| `dispatch_room_join_frontend_seven_phases` |  |
| `func_005AD680` | The chosen room's page: keeps its names, asks for its rules and the found rooms (copied to D_005FFF40 as refresh_joined_room_directory does), then its four ... |
| `func_005AD980` |  |
| `lookup_id_to_byte` | the id table D_00358F00 ends with id 999; ids there are stored minus 1 |
| `wrap_index_mod` |  |
| `func_005AE130` |  |
| `check_selected_room_region` | File 2 goes straight on: its rooms are not tied to a scenario file |
| `check_room_mode_compat` | Checks the chosen room's restrictions (attribute bits 0x10000 and 0x20000) against D_003065A1 and goes on, asks (confirm_resident_mode_switch) or refuses with ... |
| `confirm_resident_mode_switch` | Asks yes or no before entering a restricted room (message -0x55 or -0x54), then runs the dialog of begin_resource_root_switch and its answer; kind picks the ... |
| `guard_selected_room_status` |  |
| `dispatch_room_leave_modal` | Runs the step byte 0xf of o selects |
| `schedule_leave_after_error` |  |
| `acknowledge_room_error` | Shows message w->unk15 until 0x20 or 0x10, then goes on by the entry chosen (unk94C) |
| `func_005AEDA0` |  |
| `alloc_room_browser_rows` | The five-row room list's widgets: the frame, then for each row its three texts, its marker and its cursor (update_room_mode_icon); the page's table widgets last |
| `update_room_mode_icon` | The cursor of the five-row room list (row w->unk3 from the list's first, unk444): beside the room's name, its shape by the room's attribute bits 20-23; lit ... |
| `roomlist_row_marker_widget_cb` |  |
| `consume_room_browse_results` | The plaza list's answer (cnLBS_Read_RoomAllocation): while it runs (val 2), moves the progress gauge; done (val 0), reads every plaza's entry into PlazaInfo; ... |
| `rebuild_room_views` |  |
| `enable_frontend_record` |  |
| `place_scenario_icon_in_config` |  |
| `draw_editable_room_name_password_rules_and_character_summary` |  |
| `place_room_config_field_frames` | The room entry dialog's frames (w->unk2 0: the question, by D_0062EB07; 2: the texts, by D_0062EB08), lit ones cycling their colour; 1: the chosen scenario's ... |
| `func_005B0E70` |  |
| `place_scenario_icon_in_summary` |  |
| `CharChoice_Build` | NOT USED BY FILE 2: its own is not finished yet |
| `lookup_id_to_index` |  |
| `dispatch_joined_room_modes` |  |
| `lobby_substate_dispatch` | Runs the step byte 0xf of o selects |
| `reset_joined_room_selection` |  |
| `refresh_joined_room_directory` | Searches the plaza's rooms: asks for their names, members and rules, copies the snapshot's rooms and members to D_005FFF40 and picks up the chosen plaza's name |
| `screen_advance_step` |  |
| `service_room_ready_menu` |  |
| `request_ready_action` |  |
| `wait_ready_callback` |  |
| `func_005B2040` |  |
| `func_005B2380` | The room list's menu (4 entries when unk94E, else 3): joining checks the room has a free place, "turn" swaps the member and detail views (unk11) and 0x10 jumps ... |
| `func_005B2660` |  |
| `func_005B2730` |  |
| `enter_room_leave_flow` |  |
| `init_joined_room_frontend_plain` |  |
| `init_handoff_frontend_14` |  |
| `dispatch_handoff_frontend` |  |
| `dispatch_handoff_phases` | Runs the step byte 0xe of o selects |
| `func_005B2AD0` |  |
| `func_005B2B70` |  |
| `func_005B2C10` | The room list's choice: finds our own room among the four, fills our player record with its name and match data and goes on to the next step |
| `func_005B39B0` |  |
| `func_005B3DB0` | A room's number request (func_0055C6A0's callback): asks for the count of D_0062DCC0's room into D_0062EB80, or clears it |
| `func_005B4390` |  |
| `complete_handoff_exit` |  |
| `build_joined_room_summary` | The room menu (member view): its text, the 4 or 3 entry menu and the cursors |
| `build_joined_room_detail_panels_and_menu` | The room menu (detail view): as build_joined_room_summary with the two detail pages |
| `func_005B4D60` |  |
| `func_005B4EB0` | The match details page: its text, the two panels and the 3 entry menu |
| `func_005B5330` |  |
| `copy_name_padded17` |  |
| `emit_display_list_line` |  |
| `draw_scrolling_name_list` | Draws up to nine names of the list from the first one shown, each in its colour |
| `select_preview_icon` |  |
| `reset_frontend_phases_and_set_mode_two` |  |
| `init_member_lookup_modal` |  |
| `func_005B6B00` | The friend screen's four-entry menu: 0x20 opens the chosen entry after 8 frames (the third and fourth only when func_005B8930 allows), 0x10 leaves with -2; -1 ... |
| `dispatch_saved_member_list` |  |
| `init_saved_member_list` |  |
| `dispatch_member_name_keyboard` |  |
| `init_member_name_keyboard` |  |
| `func_005B7590` |  |
| `func_005B7680` |  |
| `func_005B7720` |  |
| `func_005B7970` |  |
| `func_005B7D30` |  |
| `func_005B7DB0` |  |
| `func_005B7E40` |  |
| `func_005B7EC0` |  |
| `func_005B7F60` |  |
| `func_005B7F80` |  |
| `func_005B8030` |  |
| `func_005B8150` |  |
| `func_005B81C0` |  |
| `show_member_join_progress` |  |
| `request_captured_member_join` |  |
| `poll_member_room_join_async_result` |  |
| `validate_captured_member_room` | Asks for the chosen room's allocation and checks its attributes against this disc and scenario file, then waits up to 0x708 frames for the answer; refusals ... |
| `func_005B87F0` |  |
| `func_005B8890` |  |
| `func_005B8930` |  |
| `func_005B8970` |  |
| `func_005B89C0` |  |
| `func_005B8A50` |  |
| `func_005B8AA0` |  |
| `func_005B8B60` |  |
| `func_005B8BC0` |  |
| `func_005B8C80` |  |
| `func_005B8DD0` | Draws a message's screen: the sender, the date and subject, then the body, four lines of 0x30 columns or the page draw_tagged_text_default_font draws |
| `func_005B9040` |  |
| `func_005B9290` |  |
| `func_005B93E0` |  |
| `func_005B9490` |  |
| `func_005B94A0` |  |
| `func_005B9550` |  |
| `func_005B9610` | The answer to request 0x16: counts it, noting whether it worked |
| `func_005B9680` | The answer to request 0x17, counted the same way |
| `txn_set_action_1` |  |
| `txn_set_action_7` |  |
| `txn_set_action_6` |  |
| `restore_frontend_after_member_modes` |  |
| `service_chat_member_selection` |  |
| `func_005BA160` |  |
| `count_nonempty_names` |  |
| `find_first_name_row` |  |
| `find_empty_name_slot` |  |
| `classify_pending_names` |  |
| `alloc_chat_member_rows` | The friend list's widgets: its frame, a mark and a cursor for each of up to 7 friends (the front work's count, 0x8D5), the two scroll arrows and, with friends, ... |
| `animate_chat_member_selection` | The friend list's pulsing cursor beside row D_0062EB06: shown unless that friend is busy (the state at D_006A7348 over 1) or the list is full ... |
| `draw_chat_member_counts` |  |
| `enable_chat_member_row_visual` |  |
| `alloc_draw_node` |  |
| `func_005BAD00` | The room list page's widgets by kind: its frame and tabs, then a line and mark for each room listed (kind 0) or the room's two head lines, its members' lines ... |
| `func_005BB050` | One line of the room list (room w->unk2, row w->unk3): its comment and name, then its scenario (a random one's title, or get_default_char_name_table_2's and ... |
| `func_005BB350` | The found rooms page (drawn by its first widget): the headings, the plaza's name and rule, each room found with its first member, and the chosen scenario's name |
| `func_005BB620` | Reads one lobby message from sock: the 12 header bytes into hdr, then the payload (hdr bytes 4-5, big-endian, long) into data, part by part when it is longer ... |
| `func_005BB800` |  |
| `lobby_resolve_step_wrapper` |  |
| `func_005BB870` | Connects to the lobby server (D_0023C200's steps): takes the account's server entry ("host:port") from gAccountTexts, resolves it (InetDnsGetIPAddress), ... |
| `func_005BBB80` |  |
| `func_005BBC90` |  |
| `func_005BBCD0` |  |
| `func_005BBE70` |  |
| `func_005BBEC0` | A lobby connect step: answers the server's 0x1031 challenge (recv_header) with D_008B5BC1 encoded by its number; gives up (step 0x63) once D_0023C1F8.b runs ... |
| `func_005BC0B0` |  |
| `func_005BC0C0` |  |
| `func_005BC0D0` |  |
| `internet_connect_minimum_cleanup` |  |
| `func_005BC160` |  |
| `func_005BC170` |  |
| `func_005BC1B0` |  |
| `func_005BC1E0` | The lobby's disconnect task (front work's unkE by D_0062E23E): drops the connection, waits for InetDisconnectAll (func_005BC170; D_0023C1E8 holds why), shows ... |
| `cnLbc_Init_NgServerId` |  |
| `func_005BC500` | Builds the account list (D_008B8FD0, up to 10): kind 0 from the account records, sorted by what is left; kind 1 moves the current account (D_008B8EE0) to the ... |
| `func_005BC860` |  |
| `func_005BC9E0` |  |
| `arm_screen_state1_mode7` |  |
| `func_005BCA60` |  |
| `set_substate5_with_val` |  |
| `func_005BCAB0` | The mail screen's entry (D_008B90A5 says why it opened): reads the account, shows the account menu, or retries after D_0023C290's result |
| `func_005BCE10` |  |
| `func_005BCF80` |  |
| `func_005BD590` | File 2's folder cursor is the byte after File 1's |
| `confirm_endpoint_picker_cancel` | The friend screen's confirmation: asks (message 0x21) with a yes/no cursor; yes sends (unk43F) and answers after 16 frames, no goes back |
| `build_menu_node_list` |  |
| `switch_endpoint_picker_marker` |  |
| `register_render_callback` |  |
| `func_005BDAC0` | The mail account page of the folder chosen (D_006A7CD0 by the menu's cursor): its mail's text, the account's name centred at the top and its two address fields |
| `func_005BDD00` |  |
| `func_005BDD20` | The mail settings' upload (D_006A7D50 the step): writes them (func_005749A0), uploads them to D_008B5BCC or D_008B5CCD by D_0023BD3C, retries (0x63) and shows ... |
| `func_005BE050` |  |
| `func_005BE060` |  |
| `func_005BE100` |  |
| `func_005BE130` |  |
| `sk_conv_init` |  |
| `cmd_henkan` |  |
| `cmd_muhenkan` |  |
| `sk_henkan_sub` |  |
| `kbd_yn_kigou_kakutei` |  |
| `func_005BF9A0` |  |
| `func_005C0490` |  |
| `func_005C0E70` |  |
| `func_005C1060` |  |
| `func_005C10D0` |  |
| `roomlist_screen_tick` |  |
| `txn_substate_dispatch` |  |
| `enter_screen_mode` |  |
| `func_005A8E20` | 1, after mask_dictionary_terms on the text, unless it holds only full-width spaces |
| `txn_state3_recover_resend` | Waits about five seconds, cut short by the confirm button after half a second |
| `func_005BD4D0` |  |
| `func_005BD3A0` |  |
| `func_005BB280` | Places the cursor beside the player in slot w[2] |
| `show_join_failure` |  |
| `func_005B6670` | Sizes and places a scroll bar for D_0023C1C4 entries, six to a page, scrolled to D_0023C1C8 |
| `func_005B7880` | Types a name with the soft keyboard; confirming or cancelling closes it |
| `func_005B8CE0` | Makes the room header's widgets from the list of its kind, which ends with a negative entry |
| `func_005B30A0` | Appends a received chunk to the slot with this name, starting the slot's state by whether more follows |
| `navigate_saved_members` |  |
| `func_005B7750` | A three-way choice: confirm picks one, cancel jumps to the third |
| `func_005BBB90` | The step named by D_0023C1F8: 1 once the sixth has finished |
| `kata_kouho_set` | After a kana-to-katakana conversion, steps through the candidates until one reads differently |
| `func_005BFC60` | Makes screen kind's widgets from its list, which ends with a negative entry |
| `draw_room_time_or_short_time_warning` | Draws the time left, up to 99:59, with its label while more than ten seconds remain and another after |
| `func_005B6540` | Places a mark beside slot w[2], and for slot 1 sizes its scroll bar, nine entries to a page |
| `apply_saved_member_selection` | After a short wait, takes the picked friend's ID and name, or goes on to the next step |
| `get_kouho_suu` | Counts the conversion candidates until they come round to the first; for a kana row the count is fixed |
| `service_member_lookup_modal` |  |
| `func_005BBD90` | Waits for the TCP connection to open, stepping back to retry after a pause when it fails or takes too long |
| `func_005BAF50` | Draws the lines of the kind's caption; a lit one scrolls a shine across it |
| `update_message_browser_marker` | Places the row's cursor for choice D_0062EB06 and scrolls its shine |
| `func_005A9570` |  |
| `func_005982C0` | Opens the netcnf library and reads the settings list; -1 on failure, 1 once done |
| `update_chat_row_markers` | Shows the row's button beside it, lower for the second kind, while the pad hint is up |
| `text_censor_entry` | Clears a line that starts with a full-width space; keeps any other |
| `func_00597410` | Closes the netcnf screens and, once the network is ready, resets the sequence's state |
| `dispatch_member_lookup_phases` |  |
| `prepare_ctx_state_machine` | One step of the room's two-button prompt (w->0xE is its phase, a signed byte): phase 0 sets the prompt up, phase 1 leaves on confirm or cancel, or on a ... |

Drafts that do not match the game yet: `mask_dictionary_terms`.

Made by `tools/signs.py`.
