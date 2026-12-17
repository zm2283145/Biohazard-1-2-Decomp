# Rooms and floors

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **rooms and floors**

**This folder:** Choosing an area and a room, and waiting in it.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [arealist.c](arealist.c)

Drafts that do not match the game yet: `RoomSearch_UpdateRanges`, `RoomSearch_StepChoice`.

### [avatar_scene_f1.c](avatar_scene_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `AvatarGrid_CheckPosition` | The cell at pos: 2 outside the grid, 1 blocked, 0 clear; -1 without a cell or position |
| `AvatarScene_StepStart` | One step of the avatar scene start-up: audio ramp, short delays, sprites and models; 1 once the last step ran |
| `Avatar_Get` | Returns where a lobby avatar's record is (the eight records are 4,320 bytes each) |
| `Sum` | Adds two numbers; Avatar_LoadAll uses it to keep the original's order of address sums |
| `Avatar_LoadAll` | Sets up the lobby's eight avatars once: loads each model and motion table and places them in a row |
| `Avatar_LoadModelFile` | Loads an avatar's model file from the COMMON folder (a player character by character and costume, or an NPC), unpacks its textures and builds its model and ... |
| `Avatar_SetMotion` | Puts the lobby avatar's five animation layers on a new motion from its own motion rows |
| `Avatar_HoldAction` | Holds an avatar action for at least 30 frames: a new request starts it (forward_avatar_event(target, 0)), the 30-frame timer starts over whenever the request ... |
| `Avatar_StickToButtons` | Turns the stick's camera-relative heading into a forward button plus a left or right one in the controls, then refreshes the newly pressed and released masks |
| `Avatar_ShowTextLines` | Plays a lobby avatar's text lines one after another: each is drawn centred near the bottom of the screen until its frame count runs out, or at once when the ... |

Drafts that do not match the game yet: `AvatarScene_LoadFog`, `AvatarScene_LoadLights`, `AvatarScene_MoveDebugCamera`.

### [character_choice_f1.c](character_choice_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CharChoice_MoveCursor` | Moves the cursor one step (left goes back, any other direction goes on), passing over the choices another player holds |

### [character_choice_f2.c](character_choice_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CharChoice_IsTaken` | 1 when one of the room's four members already plays the character in entry idx: the same kind and number (entry 6 also counts as taken by a member of the other ... |
| `CharChoice_AllTaken` | 1 when every character of the list is taken by one of the room's four members (CharChoice_IsTaken for each) |

Drafts that do not match the game yet: `CharChoice_Build`.

### [character_portrait_f1.c](character_portrait_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CharSelect_SetPortraits` | Takes each of the eight pictures' texture place (u, v) from the characters in rotated order (starting two before the first slot), up to the first empty one, ... |
| `CharSelect_Step` | Reads the pad, then runs the screen's steps: wait for the movie (or its timeout), then the input controller |

### [class_question_f2.c](class_question_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FloorEntry_AskQuestion` | Asks the question about the floor's class (kind picks the wording) by pad or keyboard, then runs begin_resource_root_switch and shows its result; returns 1 to ... |

### [enter_levels_steps_f2.c](enter_levels_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_StepEnterLevels` | Shows the "entering" message for 46 frames, asks the server to enter the levels and waits; on the answer it either starts the front end's phase again or enters ... |

### [game_start.c](game_start.c)

| Function | What it does |
|---|---|
| `start_game_start_screen` | Opens the screen shown before the game starts: closes the keyboard and any message box, and clears the match buffer |
| `wait_then_next_phase` | Counts the timer down, then goes on to the next phase with 150 frames on it |
| `run_game_start_screen` | The room scene's phases, by s[0xE] |
| `TakeMatchInfo` | Takes the match information read from the lobby into the screen's room list and moves to the next phase |
| `read_match_info` | Shows a message, reads the match information and takes it |
| `close_intro_message` | Waits a moment, closes the message and waits again before the next phase |
| `take_match_characters` | Lists each match player's character and loads their pictures |
| `leave_lobby_for_game` | Fades the sound out, closes the windows, logs out of the lobby server and starts the game |
| `reread_match_info` | Reads the match information again and takes it |
| `leave_lobby_after_reread` | Does the same as leave_lobby_for_game after the match information was read again |
| `run_member_notice` | Runs the member notice screen's current step |
| `start_member_notice` | First step of the member notice: stops the music and plays the opening sound |
| `open_member_notice_text` | Shows the member notice: the game's own message, or the server's text |
| `wait_member_notice` | Keeps the member notice up for five seconds, or until a button is pressed after about a second |
| `end_member_notice` | Waits a moment, then closes the member notice's windows |
| `leave_member_notice` | Leaves the member notice for the screen that enters the lobby's levels |
| `leave_member_notice_late` | Does the same as leave_member_notice, as the notice's last step |
| `open_member_notice_screen` | Opens the member notice screen; arg chooses between the game's message and the server's text |
| `reset_to_frontend_mode_11` | Closes the keyboard and goes to the screen that enters the lobby's levels |
| `enter_lobby_levels` | Screen 11: enters the lobby's levels (the answer in unk967 from on_enter_levels_answer), fades out for 16 frames, then returns to the mode 1 entry (1) or ... |
| `spawn_screen_widgets` | Creates the screen's widgets from its widget list |
| `draw_big_text` | Draws s at (x, y), scaled by 1.25; centred shifts it left by half its width of width per byte |
| `on_match_info_answer` | The answer to the match information request: goes on when it worked, else reads the server's message |
| `on_logout_answer` | The log-out request's callback: when its answer is still awaited, moves the screen to its next step |
| `on_enter_levels_answer` | The callback of entering the lobby's levels: when its answer is still awaited, goes to step 4 with unk967 set to 1 on success, else 2 |
| `reset_card_screen` | Puts a memory card screen's work back to its first step and prepares the card work for save layout 0 |

Drafts that do not match the game yet: `func_005D0330`.

### [hit_geometry_f1.c](hit_geometry_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `hit_cap_pk` | Sets up dst for the tests from capsule src: its ends and radius, the direction, the middle, and len = half the length plus the radius (the radius of a sphere ... |
| `hit_sphr_sphr` | 1 if spheres (a, ra) and (b, rb) touch |
| `Capsule_TouchSphere` | Sphere (p, r) against capsule cap: 1 and the nearest point of the capsule's surface in out if they touch |

### [list_line.c](list_line.c)

| Function | What it does |
|---|---|
| `UserList_DrawLine` | @bug: when the list is hidden, the line's x position is set from a local that was never written |

### [list_scroll_f1.c](list_scroll_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `PagedList_Scroll` | One frame of scrolling a list: up and down move it a row at a time, left and right two rows at a time, and the cancel button closes it |

### [lobby_dialogs_f2.c](lobby_dialogs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MsgDialog_DrawCaptions` | Widget task: draws the two captions under a list while the dialog is of the first two kinds |
| `Mailbox_StepList` | Steps the list of received mails (8), then write mail and user search; OK on a mail opens its menu |
| `Mailbox_StepMessageMenu` | The menu on the mail picked: block the sender, reply (writes a mail to them) or add the sender as a friend; cancel goes back to the list |
| `MsgDialog_TakeResult` | Once the request's result is in, picks the dialog's next step and sound: 1, 2 or another failure |
| `MsgDialog_ShowResult` | The dialog's timed message: waits, shows the message for 136 frames, then leaves; sub 3 shows the result's own text |
| `Lobby_FindBlocker` | What stops the player entering the chosen lobby: 0 nothing, 1 to 4 a reason from its records and the options |
| `MsgDialog_PlaceFrame` | Widget task: places and sizes the frame around the dialog's chosen line; the second widget scrolls it |
| `MsgDialog_DrawButtons` | Widget task: draws the two button captions at the foot of the screen until the screen changes to 4 |
| `FriendList_StepQuestion` | Steps the yes/no question about the friend list (up to 50 entries); returns 1 when it is cancelled |
| `FriendPicker_Step` | Steps the friend picker: moves the cursor, and on confirm copies the friend's id and name into to |
| `Room_StepLeave` | Screen step: asks the server to let the player leave the room, waits for the answer, then starts the next part of the screen with a one-minute countdown |

### [lobby_entry_f2.c](lobby_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_StepEnter` | Screen step: asks the server for the plaza, enters the lobby the floor order names, shows the server's message and waits for the confirm or cancel button |
| `Notice_StepCountdown` | Notice step: shows message 1, then counts down 300 frames (ten seconds) printing the seconds left, then moves on |
| `Notice_StepConfirm` | Notice step: waits for the confirm button, then sends cnLBS_AnswerAdminMessage(1) and moves on |
| `Download_StepFiles` | Download step: asks for the files (Download_KeepFiles unpacks them); goes on when the player may read them |
| `Notice_StepMessage` | Notice step: shows message 0x14 and waits for the confirm button |
| `Download_KeepFiles` | Copies the downloaded files into the first 8,448 bytes of the script buffer, each on a 64-byte boundary, and keeps where each one is |

### [lobby_frame_f2.c](lobby_frame_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Lobby_RunFrame` | The lobby's frame: takes the pad words, then runs the current lobby screen (0 to 10, or 23) |

### [lobby_reload_f2.c](lobby_reload_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomList_ShiftShown` | Shows the next or the previous member with the page-down and page-up buttons; returns 1 when another member is now shown |
| `LobbyPage_Reload` | Loads the lobby's web page (the KDDI CRS top page) again and goes on when it has loaded |

### [member_leave_f1.c](member_leave_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Room_RemoveLeaver` | Takes the member who left off the list, moving the ones below up a place |

### [msg_lines_f2.c](msg_lines_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MsgText_DrawLine` | Draws a message line; a "%s" in it is replaced by the text "1" (passed through the text converter unless an option turns that off), between two wrapper strings |
| `MsgText_DrawCentred` | Draws the lines (a list ended by NULL) centred, 20 pixels apart, from y down |

### [plaza_and_lobby_lists_f2.c](plaza_and_lobby_lists_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_Open` | Goes to the plaza list with plaza cls selected |
| `PlazaList_RunStep` | Runs one frame of the plaza list |
| `PlazaList_Step` | Runs one frame of the plaza list: asking, the answer, choosing and entering |
| `PlazaList_StepRequest` | Empties the plaza, lobby and room lists and asks the server for the plazas |
| `PlazaList_TakeAnswer` | Takes the server's answer about the plazas: fills the ten plaza records |
| `PlazaList_TakeEntryAnswer` | Takes the server's answer to entering a plaza: goes on, or shows the server's message |
| `LobbyList_TakeAnswerTexts` | Takes the server's answer with the lobbies' names and explanations |
| `PersonalData_Open` | Goes to the personal data screen |
| `PlazaScreen_Open` | Goes back to the screen inside a plaza, at the remembered plaza |
| `PlazaExplain_Draw` | Widget callback: the explanation of the plaza the cursor is on |
| `PlazaList_Restart` | Puts the plaza list back to its first step |
| `LobbyList_TakeAnswer` | Takes the server's area list: numbers the areas and reads each one's status, player count and name, or shows the server's message |
| `Lobby_LeaveForChosen` | After a short wait, leaves for the list the user being joined needs: the plaza list, or the room list of that lobby |
| `Lobby_EnterChosenClass` | Enters the plaza of the user being joined |
| `Lobby_TakeEnterAnswer` | Takes the server's answer to entering a lobby: the three lobby levels entered, or the server's message |
| `LobbyListScreen_Open` | Goes to the lobby list screen and builds the character choices |
| `Room_StepEnterPickedLobby` | Asks the server to enter the lobby picked, then waits |
| `RoomEntry_Run` | Runs the step of the room screen: list, quick pick, make and enter, and the two waits after them |
| `RoomList_Open` | Asks the server for the thirty rooms of the lobby and waits for them |

### [plaza_cursor_f2.c](plaza_cursor_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_DrawBar` | Widget task: the bar behind the chosen floor row, eased to a new row over 8 frames and pulsing while it stays |
| `PlazaList_DrawCursorLine` | Widget task: one of the two cursor lines (widget 0 follows the row's y, widget 1 its x), eased over 8 frames |

### [plaza_enter_f2.c](plaza_enter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_StepChoose` | Screen step of the floor list: moves the cursor over the ten floors (two columns of five), enters the chosen one (PlazaList_CheckEntry) and waits for the ... |
| `PlazaList_CheckEntry` | Checks whether floor n may be entered: 1 yes (and sets the class), -1 no, 0 while it still asks the player (the class question, the two kind questions, or the ... |

### [plaza_list_f2.c](plaza_list_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_StepEnterChosen` | Screen step: reads the floor list from the server, enters the chosen floor and shows the server's message |
| `PlazaList_Build` | Builds the floor list screen's widgets |
| `PlazaList_DrawRow` | Widget task of one floor row: its name, rank text and how many players are in it (greyed unless open) |

### [plaza_menu_f2.c](plaza_menu_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaMenu_TakeChoice` | Takes the menu choice: row 0 asks the server to enter the first lobby; the other lobby rows go to LobbyListScreen_Open; the rows after them open the mailbox, ... |
| `PlazaMenu_Build` | Builds the floor menu's widgets |
| `PlazaMenu_DrawPlayerCounts` | Widget task: the first widget prints the plaza's two player counts, the second is shown on screens 2 and 14 |
| `PlazaMenu_DrawLobbyTab` | Widget task of the menu's tabs |
| `FriendMarks_Update` | Moves the friend marks to their friend's new place in the list and gives new friends a mark |

### [plaza_select_f2.c](plaza_select_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaMenu_StepEnter` | Screen step: asks the server for the plaza and waits, then asks for its players and fills D_0024B480 with each lobby row's scenario: 0 for a lobby with none, ... |

### [plaza_table_f2.c](plaza_table_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaTable_Get` | Returns one of the plaza settings tables: 0 is the live one, 2 the saved copy |
| `PlazaTable_GetKind` | Returns plaza i's kind (the entry's first byte) |
| `PlazaTable_GetScenarioMask` | Returns the first word of plaza i's allowed scenarios |
| `PlazaTable_GetScenarioMask2` | Returns the second word of plaza i's allowed scenarios |
| `PlazaTable_GetCharacterMask` | Returns plaza i's allowed characters, a bit mask |
| `PlazaTable_GetNpcMask` | Returns plaza i's allowed NPCs, 16 bytes of bits |
| `PlazaTable_GetEntryBar` | Returns the value that says what bars entry to plaza i |
| `PlazaTable_GetByte2` | Returns the third byte of plaza i's entry; what it sets is not known |
| `PlazaTable_GetName` | Returns plaza i's name |
| `PlazaTable_GetTrailingByte` | Returns the fourth byte after the ten entries; what it sets is not known |
| `PlazaTable_IsChanged` | Returns 1 when the live plaza settings differ from the saved copy |
| `PlazaTable_IsEntryChanged` | Returns 1 when plaza i's live entry differs from the saved one |

### [room_entry_f2.c](room_entry_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `UserSearch_Close` | Closes the user search and restarts the page it was opened from: from its first step (how 0) or at its step 6 (how 1) |
| `RoomEntry_Restart` | Goes back into the room screen at its third step, or at its fourth when how is 0 |
| `Room_StepMakeAndEnter` | File 2's steps for making and entering a room: sends the room's settings, enters it, waits for the answer, then asks for the match entry and the room's place |
| `Room_RunWaiting` | Runs the step of the wait in a room: reading the members, the start choice, going back to the plaza, leaving |
| `func_005D2B80` | Does nothing: an empty function the game keeps |
| `func_005D2B90` | Does nothing: an empty function the game keeps |
| `Room_TakeEnterLevelsAnswer` | Takes the server's answer to a room request: moves on and records whether it worked |
| `room_ui_build_tasks` | Makes the room screen's widgets for owner: one, then two numbered ones |

### [room_header_f2.c](room_header_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_header_label` | The room header's task: takes its header number from the header table (0 ends it), then draws each frame what the number's top bits ask: 0x8000 the room's text ... |

### [room_label_tables_f1.c](room_label_tables_f1.c)

**File 1 only.**

### [room_list_records_f2.c](room_list_records_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaList_ReadPlayerCounts` | Reads a plaza's two player counts, which the plaza list adds up |
| `RoomScreen_NoteUpdate` | On the room screens, notes that a member joined or room data arrived; while noted, no server message is fetched |
| `PlazaRecord_ReadPlayerCount` | Reads a plaza's player count |
| `LobbyRecord_ReadPlayerCount` | Reads a lobby's player count |
| `RoomRecord_ReadName` | Copies a room's name into its row |
| `RoomRecord_ReadStatus` | Reads a room's status byte |
| `RoomRecord_ReadPlayerCount` | Reads a room's player count |
| `RoomRecord_ReadPasswordInfo` | Reads a room's password information |
| `PlazaScreen_TakeNotice` | Takes the server's answer on the screen inside a plaza: the first time, fetches the server's message |
| `RoomScreen_AskJoinCount` | On screens 4 and 14, copies the two counts of players entered for the match, held for the room whose number the server sent last, into D_0062E682 and D_0062E684 |
| `Panel_StartRow` | Starts a widget that draws one row of the side panel |
| `RoomScreen_DrawCaption` | Widget callback: the caption line for the chosen row |

### [room_page_f2.c](room_page_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlazaMenu_Return` | Goes back to the plaza menu and closes the message box |
| `PlazaMenu_Run` | Runs one frame of the menu inside a plaza (choose a lobby, mail, friends, players, search): the step it is on |
| `unused_screen_check` | Does nothing |
| `Levels_TakeEnterAnswer` | Takes the server's answer to entering the plaza and lobby levels |
| `PlazaMenu_StepEnterFirstLobby` | Menu row 0: asks the server to enter the first lobby and waits |
| `PlazaMenu_TakeLobbyEntryAnswer` | Takes the server's answer to entering a lobby: opens its room list, or stays on the menu |
| `Panel_Setup` | Widget callback: sets up the left or right panel (byte 3) |
| `Match_TakeEntryAnswer` | Takes the server's answer to entering the match: goes on, or shows the failure |
| `lobby_page_dispatcher` | Runs the lobby page: the sub-page it is on, then the row cursor when there is a list |
| `room_subpage_dispatcher` | Runs the part of the room page it is on |
| `RoomPage_StepAskMembers` | The room page's second part: asks for the four slots' players, waits 16 frames and goes on to the next part |
| `RoomSlots_TakePlayers` | Takes the server's list of the four slots' players and fills in their name rows |
| `RoomSlots_DrawMark` | Places the member list's cursor mark and sizes its scroll bar |
| `RoomIcon_SetLabel` | Widget callback: picks the label for the picked room's scenario or rule, and where it goes |
| `MemberPage_Open` | Makes the member page the screen's page |
| `MemberPage_Run` | Runs the member page; when it closes, goes back to the page it was opened from |

### [room_slots_f2.c](room_slots_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomSlots_DrawMember` | Widget task: draws the heading and the chosen member's name (with its title), until the screen closes it |
| `RoomSlots_DrawBlinkMark` | Widget task: a blinking mark whose transparency follows a sine wave, starting over when asked |
| `RoomSlots_DrawSlot` | Widget task of one of the three slots; the third slot blinks and moves to the chosen row |
| `RoomSlots_DrawCount` | Widget task of the slot counts: widget 0 marks the next free place, widget 1 prints the count |
| `RoomSlots_Blink` | Advances the blink: the mark's transparency follows a sine wave, from the top again when asked |

Drafts that do not match the game yet: `RoomSlots_Build`.

### [room_steps_f1.c](room_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Room_EnterScreen` | Enters the room screen (screen 4) and asks the server for the chosen room's members, its name and three more lists |
| `Room_RequestLists` | Moves to screen part 2 and asks for the room's lists: members, name and two more |

Drafts that do not match the game yet: `QuickEntry_PickRoom`, `SavedMembers_StepDelete`.

### [room_steps_f2.c](room_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LobbyList_DrawCursor` | Widget task: the cursor over the area list, hidden unless the first area is chosen |
| `RoomList_Enter` | Enters the room list screen at page n (1 up; 5 and over are the fifth row's later pages) |
| `Room_EnterScreen` | Enters the room screen (screen 4) and asks the server for the chosen room's members, its name and three more lists |
| `MsgTarget_StepNameEntry` | Handles the answer of the name entry for a message's target: on 1 fills in the name from the friend list and clears the three entries; returns 1 once the entry ... |
| `LobbyList_StepChoose` | Screen step: picks an entry of the area list; the cancel button leaves |
| `QuickEntry_PickRoom` | Picks the room to enter by itself: a waiting room (state 3) the player's kind may join, else an open one (state 1); after a set number of frames without ... |
| `Room_StepReadMembers` | Screen step: reads the chosen room's member list and name, asks the server for one more list, then restarts the countdown for the next part |
| `Room_StepStartChoice` | Screen step: the room's yes/no choice (always yes from four members); yes goes to part 2, and start sends the match start |
| `Room_StepReturnToPlaza` | Screen step: goes back from the room to the chosen plaza and follows the server's answer |
| `Room_RequestLists` | Moves to screen part 3 and asks for the room's lists: members, name and two more |

### [scenario_pick_f2.c](scenario_pick_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ScenarioPick_Fill` | Fills the pick list with the scenarios 1 to 11 the player's records and the lobby allow, and picks the first |

### [search_cursor.c](search_cursor.c)

| Function | What it does |
|---|---|
| `RoomSearch_SettleCursor` | Settles the search screen's cursor after it moved from prev to at (0 the name field, 1 the password field, 2 to 7 the areas), stepping on past the places that ... |

Made by `tools/signs.py`.
