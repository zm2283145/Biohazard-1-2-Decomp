# Friends and mail

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **friends and mail**

**This folder:** Friend lists and messages.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [add_friend_f2.c](add_friend_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Mailbox_StepAddSenderToFriends` | Adds the sender of the message being read to the friend list, one step a frame |

### [friend_list_screens.c](friend_list_screens.c)

| Function | What it does |
|---|---|
| `update_unread_marker` | Shows the mark beside a row (one of two pictures by the row's flag) when the list has that row, otherwise hides it |
| `FriendList_PutName` | Puts name and comment in a list of 50 rows: 0 if the name was there, 1 if a free row was taken, -1 if none |
| `FriendList_CountName` | Adds one to the counter of the friend with this name unless it is at -1; returns 1 if the friend is in the list, else -1 |
| `FriendList_IsNewName` | Returns 0 when the name is among the 50 pending names or is our own name, otherwise 1 |
| `count_nonempty_names` | Counts the rows in use from the start of a list; it stops at the first unused row |
| `find_first_name_row` | Returns the first row whose name matches the first 8 characters of the given name, or -1 |
| `find_empty_name_slot` | Returns the first unused row of the list, or -1 when every row is in use |
| `classify_pending_names` | Returns 1 when any of the 50 pending names is in state 1, else 2 when any is in state 3, else 0 |
| `spawn_friend_list_widgets` | The friend list's widgets: its frame, a mark and a cursor for each of up to 7 friends (the front work's count, 0x8D5), the two scroll arrows and, with friends, ... |
| `animate_friend_cursor` | The friend list's pulsing cursor beside the chosen row: hidden when that friend is busy, shown otherwise; its brightness follows a sine wave |
| `draw_friend_list_heading` | Draws the friend list's captions: the count of names shown, the page and the number of friends saved; its second widget is the shine that pulses over the ... |
| `show_friend_row` | Shows the row's picture |

### [friend_list_screens_f1.c](friend_list_screens_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `alloc_message_browser_text_cb` | Makes the widget that draws the message list (MailList_DrawTexts) for a channel |
| `draw_message_browser_resource` | Draws the message list's display list |
| `MailList_DrawTexts` | The mail list's texts, by the widget's kind: 0 the list (each mail's sender id and name, the chosen one larger and lit; "no mail" when empty) with the count of ... |
| `MailView_Draw` | Draws a message's screen: the sender, the date and subject, then the body, four lines of 48 columns or the page draw_tagged_text_default_font draws |
| `FriendList_DrawSaved` | Draws the friend list's saved friends: its title and up to seven rows of number, name, comment and counter from the row shown first, the chosen row lit |
| `func_005B9290` | Places the friend list's cursor widgets: the arrow and the shine at the chosen row, and a mark at each row's place; hidden when the list is empty |
| `FriendWidget_Light` | Lights the widget when the lobby selection is on its entry (widget 0 for selection 3 and 1, widget 2 for 4, 2 and 1) |
| `update_friend_selection_frame` | Places the row's cursor beside the chosen row and scrolls its shine |

### [friend_picker_f2.c](friend_picker_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FriendPicker_DrawRows` | Widget task: draws seven rows of the friend list from the first row shown: each friend's id, name, row number, a count (at most 9999) and state; a list with no ... |

### [friend_timers_f2.c](friend_timers_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FriendTimers_Fill` | Starts a re-check timer for each friend: the status of a friend is asked again when the timer runs out |
| `FriendTimers_Find` | The first of 50 entries of 12 bytes named name (8 bytes), or -1 |
| `FriendTimers_CountDown` | Counts the friends' status re-check timers down |
| `FriendCheck_SetNext` | Marks the next friend whose timer ran out as the one whose status is asked |
| `FriendCheck_Reset` | Puts the friend status check back to its first step |

### [lb_bz05.c](lb_bz05.c)

| Function | What it does |
|---|---|
| `cpn_GetCNData` | Copies the friend list from the save data into the lobby's list and into a second copy to edit |

### [mailbox_f2.c](mailbox_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Mailbox_Open` | Opens the received mail screen from the floor menu, at its first step |
| `Mailbox_Run` | Runs one frame of the received mail screen: the step it is on |
| `Mailbox_Close` | Leaves the received mail screen for the floor menu |
| `Mailbox_StepBuildList` | Puts the cursor on the first mail, or on the write mail row when there is none, and builds the list |
| `Mailbox_StepBuildMessageMenu` | After a short wait, builds the menu for the mail picked |
| `Mailbox_ClampCursor` | Keeps the cursor on a kept mail or a row below the list: up from there goes to the last mail, down past the last mail leaves the list |
| `Mailbox_StepWriteMail` | Runs the write mail screen; when it ends, goes back to the menu of the mail picked |
| `Mailbox_StepUserSearch` | Runs the user search screen; when it ends, goes back to the mail list |
| `Mailbox_BuildWidgets` | Builds the widgets of the received mail screen from one of its two tables |
| `Mailbox_DrawCursor` | Widget callback: the cursor beside the chosen row (8 is write mail, 9 is user search), with its scrolling shine |

### [member_list.c](member_list.c)

| Function | What it does |
|---|---|
| `MemberList_FillFromChat` | Fills the member list with everyone who has a line in the chat window, once each, leaving the player out, then draws its rows |
| `MemberPage_AddFriends` | The member page's steps: the player marks listed members to add as friends (left and right on a row; a full friend list refuses), cancel asks whether to add ... |

### [member_lookup_screens_f1.c](member_lookup_screens_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `init_member_lookup_modal` | Starts the user search: clears its text, copies the friend data to the working list and builds the four-entry menu |
| `func_005B6B00` | The user search's four-entry menu (pick a saved member, type an ID, send a message, find the member): confirm opens the chosen entry after 8 frames (the last ... |
| `dispatch_saved_member_list` | Runs the saved member list's step: 0 sets it up, 1 moves through it, 2 takes the chosen member, 3 deletes it |
| `init_saved_member_list` | Starts the saved member list: counts the saved names (up to 50) and builds its menu |
| `dispatch_member_id_keyboard` | Runs the ID keyboard's step: 0 opens it, 1 reads it |
| `init_member_id_keyboard` | Opens the soft keyboard for a member ID of 6 characters |
| `func_005B7590` | Reads the ID keyboard: when the ID is confirmed it looks it up in the saved list and copies that member's comment; either way it goes back to the menu and ... |
| `func_005B7680` | Runs the message entry's step: 0 builds its menu, 1 the three-way choice, 2 types the text, 3 the send question and request, 4 goes back to the menu |
| `func_005B7720` | Builds the message entry's three-entry menu with the cursor on the second entry |
| `func_005B7970` | The send question: asks yes or no; yes shows the sending message for 76 frames, sends the ID and text, waits for the answer and shows the result; no goes back ... |
| `func_005B7D30` | Goes back to the four-entry menu with its cursor on the third entry |
| `func_005B7DB0` | Runs the member search's step: 0 shows the searching message, 1 waits for the answer, 2 ends the search, 3 shows an error |
| `func_005B7E40` | Shows the searching message for 46 frames, then asks the server where the member is (UserSearch_RequestMember) |
| `func_005B7EC0` | Waits for the search answer: a failure goes to the error step with a refusal sound, a result to the end step with its sound |
| `func_005B7F60` | The search found the member: moves on to the join phase (phase 6) |
| `func_005B7F80` | Waits, shows the server's error message for 76 frames, then goes back to the menu |
| `func_005B8030` | Runs the join's step: 0 and 1 ask whether to follow the member, 2 shows the progress message, 3 sends the request, 4 waits for the answer, 5 shows a failure ... |
| `func_005B80E0` | Returns 1 when the member found stands on the same level as we do, in an area of kind 3 and in an area or floor other than ours, so that we can follow them |
| `func_005B8150` | Starts the join question: builds its two-entry menu, a different one when we cannot follow the member |
| `func_005B81C0` | Moves the join question's cursor; confirm on the first entry follows the member when we can (else a refusal sound), confirm on the second backs out to the ... |
| `show_member_join_progress` | After a wait, shows the entering message for 46 frames |
| `request_found_member_join` | After a wait, asks the server to enter the member's level, area and floor (UserSearch_RequestEnter) |
| `poll_member_room_join_async_result` | Waits for the enter request's answer: a failure goes to the failure step, a success to the room check |
| `validate_found_member_room` | Asks for the member's room details and checks its rules against this disc and scenario file, then waits up to 1,800 frames for the answer; any refusal shows a ... |
| `func_005B87F0` | Answer to the room details request: on success moves to the next step; on failure goes to the message step and shows the server's message |
| `func_005B8890` | Answer to the enter request: on success takes the level and area it gives, on failure goes to error screen mode 4 |
| `UserSearch_IsIdLengthValid` | Returns 1 when the typed member ID is exactly 6 characters long |
| `UserSearch_SendMessage` | Sends the typed message to the typed member ID (request 0x1C) and waits for the answer |
| `func_005B89C0` | Answer to the send message request: records success or failure and, on failure, the server's message |
| `UserSearch_RequestMember` | Asks the server where the member with the typed ID is (LobbyReq_SearchUser, request 0x1D) and waits for the answer |
| `func_005B8AA0` | Answer to the member search: on success records the member's level, area, floor and message, on failure the server's message |
| `UserSearch_RequestEnter` | Asks the server to enter the level, area and floor of the member found (LobbyReq_EnterLevels, request 0x1E) |
| `func_005B8BC0` | Answer to the enter request: on success takes the level, area and floor it gives; on failure keeps the server's message |
| `UserSearch_OpenMemberFloor` | Takes over the member's level, area and floor and opens the lobby front end for it: the floor list when the floor is zero, else the joined room |
| `MatchEntry_Reset` | Clears the state of the match entry request |
| `MatchEntry_Cancel` | Cancels our match entry (Lobby_AskMatchEntry with 0, request 0x17) once on screen 4 and waits for the answer; returns 1 when it worked, -1 when it failed, 2 ... |
| `MatchEntry_Enter` | Enters the match (Lobby_AskMatchEntry with 1, request 0x16) once on screen 4 and waits for the answer; returns 1 when it worked, -1 when it failed, 2 when not ... |
| `func_005B9610` | The answer to request 0x16: counts it, noting whether it worked |
| `func_005B9680` | The answer to request 0x17, counted the same way |
| `run_member_page` | Runs the member page: sets it up, then runs it until it ends and returns to the screen it was opened from |
| `show_join_failure` | Shows the server's failure message after a wait, then goes back to the menu with its cursor on the fourth entry |
| `func_005B7880` | Types the message text (up to 96 characters) with the soft keyboard; confirming or cancelling closes it |
| `func_005B8CE0` | Makes the room header's widgets from the list of its kind, which ends with a negative entry |
| `navigate_saved_members` | Moves through the saved members; confirm takes the chosen one after 8 frames, cancel goes back to the menu |
| `func_005B7750` | The message entry's three-way choice: the first entry sends (step 3), the second types the text (step 2), the third goes back (step 4); cancel jumps to the ... |
| `apply_saved_member_selection` | After a short wait, takes the picked friend's ID and name, or goes on to the next step |
| `service_member_lookup_modal` | Runs the user search: the first call clears its state, then its phases run until one returns -2, which returns to the screen the search was opened from |
| `dispatch_member_lookup_phases` | Runs the user search's phase: 0 sets up, 1 the menu, 2 the saved member list, 3 the ID keyboard, 4 the message, 5 the search and 6 the join |

### [message_dialogs_f2.c](message_dialogs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FriendCheck_Run` | Asks the server where a friend is (the picker starts this for a shown row with no answer from the last 90 seconds) and marks the row with the result |
| `FriendPage_Run` | Runs the friends page (unk1 9): its state picks the part to run (start, friend picker, menu, and four more), and a part that returns 1 closes it |
| `MsgDialog_StepMenu` | Dialog part: shows the dialog's menu; confirm goes on to part 4 after 8 frames, cancel goes back to the start |
| `FriendPage_StepDelete` | Dialog part: the question whether to delete the chosen friend |
| `MsgDialog_DrawList` | Widget task of the dialog's list: the first two widgets mark the chosen line (the second one scrolls), the others are the lines, hidden past the end of the ... |
| `f2_func_005CFBF0` | Starts the user search: clears where the user was found and the kept results, reloads the friend list copy, builds the screen's widgets and moves on |
| `UserSearch_StepAsk` | Target search step: asks the server which lobby the next of the three targets is in, then marks the target's row by the answer; with no target left it goes ... |
| `UserSearch_StepKeepPlace` | Keeps the place the server found for the current target and goes on to the next target |
| `LobbyChoice_TakeEntry` | Takes the picked entry back as the chosen lobby with its target, and asks the yes/no question |

### [message_lines_f2.c](message_lines_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MsgPage_DrawShifted` | Draws message page id moved down by dy, for the pages listed |
| `MsgLine_Draw` | Draws a message line |
| `MessageLine_SetDrawOrder` | Sets the second font's draw order by kind: 0 at -0x22, 1 at -0x12, 2 at -2 |
| `func_005511B0` | Widget task: a message box's text |

### [message_targets_f2.c](message_targets_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MsgTarget_StepFriendPicker` | Steps the friend picker of the message screen |
| `func_005CF030` | Takes the name entry's result: updates the friend names of the targets, or fills the chosen one |
| `MsgDialog_DrawLineFrame` | Widget task: places the frame on the chosen line of the dialog; the fourth line has a different, faint frame |
| `func_005D0380` | Takes the name entry's result for the user search's ids, as func_005CF030 does for the message screen |
| `name_entry_kbd_menu3` | Steps the yes or no question about the picked target's lobby, by pad or USB keyboard; yes waits 8 frames and shows its message |
| `func_005CDE80` | Widget task of the mail screens' texts, by the widget's number: 0 the received list (number, sender's id and name, the unread count and the two rows below), 1 ... |

### [player_list_f2.c](player_list_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PlayerList_Leave` | Leaves the screen: writes the changed flags back into the player list, by the player id |
| `func_005A42B0` | Builds the shown player list: adds the players the player flagged, then the others that have been seen |
| `func_005A43A0` | Steps the player list screen: up and down move the cursor, left or right flags or unflags the chosen player, and cancel leaves the screen (returns 1) |
| `PlayerList_AddShown` | @bug: the loop never moves its pointers on, so e goes up by one place at most and the list is not fully sorted |
| `PlayerList_DrawCaptions` | Widget task of the players page: two widgets at the cursor line's height, shown when a player is listed; the first also draws the page's captions, the second ... |
| `PlayerList_ShowRowMark` | Widget task of a row on the players page: shows the row's mark from the first call on |
| `PlayerList_Build` | Builds the players page's widgets: its frame, a line and a mark for each of up to 7 players, the two widgets at the cursor line's height and, with players ... |
| `PlayerList_DrawCursorMark` | Widget task: a blinking mark beside the list's chosen line |
| `PlayerList_DrawLine` | @bug: with nothing shown, the line's x position takes an unset value |
| `SeenName` |  |
| `PlayerList_MarkSeen` |  |
| `PlayerList_Reset` | Puts the player list screen back to its first step and clears its state |
| `PlayerList_UiDispatch` | Runs one frame of the player list screen: the step it is on |
| `FriendPage_Open` | Makes the friends page the plaza screen's page |
| `FriendPage_BuildRows` | Builds the friend list page's rows |
| `FriendRows_Build` | Builds the widgets of a friend list or recipient list, under header 0 or 1 |

### [user_search_f2.c](user_search_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `UserSearch_OpenFromMenu` | Opens the user search from the plaza menu: restarts it and makes it the screen's page |
| `UserSearch_TakeResults` | Takes the server's answer to a search that comes without a message: keeps where the user is |
| `UserSearch_RunInDialog` | Runs the user search inside another screen's dialog; when it ends, that dialog goes back to its first state |
| `UserSearch_TakeAnswer` | Takes the server's answer to a user search: where the user is and their message, or the server's own message |
| `UserSearch_Open` | Puts the user search back to its first step |
| `UserSearch_Step` | Runs one frame of the user search: its menu, the search, and joining a found user |
| `UserSearch_StepMenu` | The search menu, three ids and send: confirm edits an id or starts the search, cancel leaves, and on a found user in another lobby the join button (0x200) asks ... |
| `UserSearch_IsJoinable` | Returns 1 when the chosen result was found in a lobby other than the current one, so the player can join them there |
| `UserSearch_RunSearch` | Looks for the three ids one after another: the step the dialog is on |
| `UserSearch_StepStartSearch` | Empties the results, shows the searching box and waits a moment |
| `UserSearch_StepKeepFailure` | Keeps the server's failure text as the row of the id just searched, then goes to the next id |
| `List_BuildSearchRows` | Makes the rows of the user search list, with its own heading |
| `JoinFound_Run` | Goes to a found user: the step the dialog is at (question, check, enter) |
| `JoinFound_StepCheckEntry` | After a short wait, checks what bars entry to the found user's plaza; enters when nothing does |

### [user_search_request.c](user_search_request.c)

| Function | What it does |
|---|---|
| `LobbyReq_SearchUser` | Asks the server to search for the user with the given id (server request 0x6703); done gets the reply |

### [write_mail_f2.c](write_mail_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `WriteMail_RunInDialog` | Runs write mail inside another screen's dialog; when it ends, that dialog goes back to its first state |
| `WriteMail_Open` | Puts write mail back to its first step |
| `WriteMail_Step` | Runs one frame of the write mail screen: its menu, a recipient, the text, sending |
| `WriteMail_StepMenu` | The write mail menu: rows 0 to 2 are the recipients, 3 the text, 4 send (refused with no recipient); cancel leaves, the 0x200 button opens more on a filled ... |
| `WriteMail_TypeText` | Types the mail's text on the software keyboard |
| `WriteMail_TakeSendAnswer` | Takes the server's answer to sending the mail: adds a sent or a failed line to the result message |
| `List_BuildOwnedRows` | Builds the widgets of the write mail screen from one of its two tables |
| `Footer_DrawMessages` | Widget callback: the two button hints at the bottom of the write mail screen |
| `MsgTarget_AnySet` | 1 when any of the three message targets has an id |
| `MsgTarget_Reset` | Puts the choice of a message target (Recipient_Pick) back to its first part and clears the target |
| `Recipient_Pick` | Fills one recipient id: asks from the friend list or typed, then runs that way |
| `Recipient_PickFriend` | @bug: r is not set when the step is neither 0 nor 1 |
| `Recipient_StepOpenFriendList` | Builds the friend list rows and widgets for picking |
| `Recipient_TypeId` | Types the recipient's id: opens the software keyboard, then follows it |
| `MsgTarget_OpenKeyboard` | Opens the software keyboard on a message target's id and goes on a step |
| `MsgTarget_TakeFriend` | Takes the friend picked from the list as the recipient |
| `WriteMail_RunThenRestart` | The same as WriteMail_RunInDialog, for a second caller |
| `WriteMail_StepSetup` | First step of write mail: clears the widgets and builds the screen's rows |

Made by `tools/signs.py`.
