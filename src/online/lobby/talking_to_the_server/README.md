# Talking to the server

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **talking to the server**

**This folder:** The messages to and from the lobby server.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [automatic_room_choice.c](automatic_room_choice.c)

| Function | What it does |
|---|---|
| `service_auto_room_flow` | Each frame while nothing else holds the screen: runs the automatic room choice |
| `dispatch_auto_room_flow` | Runs the stage of the automatic room choice that its work says |
| `dispatch_auto_room_search` | Shows the status and runs the step of the room search: list thirty rooms, pick one, then join it |
| `func_005D2210` | Each frame while nothing else holds the screen: runs the step after the room was joined, then updates the lobby's players |
| `func_005D2570` | Starts the match from the joined room, then waits before starting over |

### [cnf_work_f1.c](cnf_work_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `TitleNotice_Run` | One frame of a notice dialogue over the title picture: after 10 frames it waits for the player to accept it (is_confirm_pressed) or to cancel it |
| `NetFile_RunScreen` | The settings file screen of File 1's network start, one step a frame: looks for the network settings file on the memory card; when it is there, asks whether to ... |
| `ConnError_Show` | One frame of the connection error message: after 20 frames it puts up the dialogue box and shows the message for the error code in gConnErrorKind (-2, -3, -5 ... |

### [cnf_work_f2.c](cnf_work_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `CnfWork_Start` | Points the work at net_common_w, then clears it, sets it up and runs its page |
| `CnfWork_SetMode` | Switches the work to a new mode, step 0 |
| `CnfWork_Draw` | The front end's draw callback, set while its pages are up: draws the scrolling background while scrollBgOn is set, and the menu text (Net_trans_set) unless bit ... |
| `NetFront_RunModes` | The front end's mode runner (File 2), one mode a frame: runs the start, the first page, the card read, the network menu, joining, the connection, the network ... |
| `NetFront_ModeStart` | Mode 0, the start: waits for the network screens to be ready, clears the front end's results and puts in the default name (D_005FCFC0) if the name is empty; 1 ... |
| `CnfWork_AskFirstPage` | Mode 1: opens the first yes/no page (message 0x37) and waits; 1 when the player says yes (the front end goes on to read the memory card, mode 2), -1 when they ... |
| `CnfWork_ReadCard` | Mode 2: after a short wait, reads and checks the network settings file on the memory card (CnfWork_SetupCardJob, then CnfWork_RunCardJob each frame until it ... |
| `func_005CA3D0` | Mode 6, after the player chose to join: starts the yes/no screen with unk10 (set_yn_font) and waits for its answer |
| `CnfWork_Connect` | Mode 7: connects to the network (the same steps as File 1's connect_to_network) |
| `func_005CA660` | Mode 0x1A: reads byte 0xC81 of the network settings file (one of the sixteen choice bytes check_option_flags checks; what it chooses is not known) and marks ... |
| `CnfWork_OpenStartPage` | Mode 0x23: opens KDDI's start page (CRS-top.jsp, the address at f2_D_005FCFE0) in the web browser and waits for the browser to finish |
| `CnfWork_RunLobby` | Mode 0x25: after the unk2 frames' wait, clears the settings work (clr_set_work) and runs the lobby, returning Lobby_RunFrame's answer each frame: 1 ends the ... |
| `NetFront_ModeLeave` | Modes 0x28, 0x2A and 0x2B: leaves the front end |
| `CnfWork_ShowConnectError` | The connection error page: after 20 frames shows the error dialog with the message for the network library's error code (gConnErrorKind); the page closes after ... |
| `CnfWork_SetupCardJob` | Sets the front end up for a memory card job: clears the card job's state, keeps the job's kind (only kind 0 is run by CnfWork_RunCardJob), and points the ... |
| `CnfWork_RunCardJob` | One frame of the memory card job: for kind 0, starts loading the card icon, then runs the card steps (CnfWork_RunCardSteps: the card checks, and taking the ... |
| `CnfWork_RunCardSteps` | The memory card steps of the front end's card job, one step a frame (cardStep): reads the network settings file from the card (steps 0 and 1 start and check ... |
| `CnfWork_CopyOutSettings` | Copies the settings file out to the work's write buffer and sets its checksum |
| `CnfWork_TakeReadSettings` | Takes the network settings file just read from the memory card, if its sixteen choice bytes are valid (check_option_flags); 1 when they are not, and the file ... |

### [cnlbs.c](cnlbs.c)

| Function | What it does |
|---|---|
| `cnetGet_Login_UserID` | Copies a login user's id |
| `cnetGet_Login_UserHandle` | Copies a login user's handle name |
| `cnetGet_Login_UserMiniData` | Copies a login user's mini data |
| `cnetGet_Login_DecideUserMiniData` | Copies out the details of the player chosen to log in with (the chosen user's entry of the login users) |
| `cnLBS_RecvData` | One frame of the lobby connection: takes up to four packets from the socket and runs the requests; 1 when a packet came in |
| `cnLBS_Get_ServerMessage` | Copies the server's last message |
| `cnLBS_RequestPersonalDataChange` | Asks the server to change the player's personal data; cb gets the answer |
| `_cnet_CallBack_Result_PersonalDataChange` | Burst job 9's callback: the answer to changing or registering the personal data moves the job on |
| `__cnet_bgProg_RegistPersonalData` | Burst job 9's steps: asks to change the personal data, sends each part of it, then tells the job's callback how it went |
| `Lbs_StartPlazaBurst` | Starts burst job 2, which reads what was asked for (val's bits) about every plaza; cb hears each step |
| `_cnet_RecvFromLbs_AnswerPlazaNumOfPlaza` | The server answers with the number of plazas |
| `Lobby_ReadPlazaJoinedUsers` | Copies out the number of players in a plaza |
| `_cnet_RecvFromLbs_BothPlazaJoinUser` | The server tells how many users a plaza has |
| `Lbs_RefreshLobbyList` | Refreshes the lobby list: starts burst job 3 for the items the bit mask asks for; the callback gets the result |
| `_cnet_RecvFromLbs_AnswerLobbyNumOfLobby` | The server answers with the number of lobbies |
| `Lobby_ReadLobbyJoinedUsers` | Joined users of a lobby from its table entry (n - 1) |
| `_cnet_RecvFromLbs_BothLobbyJoinUser` | The server tells how many users a lobby has |
| `Cnet_GetLobbyStatusAt` | A lobby's status from its table entry (n - 1) |
| `Lobby_CopyExplanation` | Copies out a lobby's explanation text |
| `_cnet_RecvFromLbs_AnswerRoomNumOfRoom` | The server answers with the number of rooms |
| `Lobby_ReadRoomJoinedUsers` | Joined users of a room from its table entry (n - 1) |
| `_cnet_RecvFromLbs_BothRoomJoinUser` | The server tells how many users a room has |
| `cnLBS_Get_RoomStatus` | cnLBS_Get_RoomStatus: lobby server request, read plaza name |
| `Lobby_ReadRoomName` | Copies a room's name from its table entry (n - 1) |
| `cnLBS_Read_RoomJoinInfo` | Asks the server how full a room is (its five counts); the callback gets the answer |
| `cnLBS_Set_RoomProperty` | Asks the server to set the property of the room the player made; the callback gets the answer |
| `cnLBS_Read_RoomRuleCount` | Asks the server how many rules a room has; the callback gets the answer |
| `cnLBS_Read_RoomNamePermission` | Asks the server whether a room's name may be changed; the callback gets the answer |
| `cnLBS_Get_RoomPasswordInfo` | cnLBS_Get_RoomPasswordInfo: lobby server request, get lobby status |
| `_cnet_RecvFromLbs_BothRoomPasswordInfo` | A room's password information from the lobby server: kept in the room's entry (marked received with flag 0x10) and as the last item received |
| `cnLBS_Get_RoomMemberList` | Copies member idx of the room's list: id, handle name and mini data |
| `_cnet_RecvFromLbs_AnswerRoomMember` | The server's answer with a room's members: reads them and reports to the request's callback |
| `RoomRule_RequestCaption` | Asks the server for the caption of one of a room's rules; the callback gets the answer |
| `RoomRule_RequestChoiceCount` | Asks the server how many choices one of a room's rules has; the callback gets the answer |
| `RoomRule_RequestChoice` | Asks the server which choice one of a room's rules has now; the callback gets the answer |
| `_cnet_RecvFromLbs_AnswerRoomNumOfRule` | The answer with the number of rules in the room: keeps it and reports to the request's callback |
| `_cnet_RecvFromLbs_AnswerRuleListHeadWord` | The server's answer with a rule's caption: keeps it in the rule table and reports to the request's callback |
| `_cnet_RecvFromLbs_AnswerRoomSetFinish` | The server's answer to finishing a new room's settings: gives the result to the request's callback |
| `Lobby_AskRoomTimeLeft` | Asks the server how much time a room has left; the callback gets the answer |
| `__cnet_SendReq_RoomRestTime` | Asks how much time the room has left (0x6409); returns the packet's sequence number |
| `__cnet_CallBack_Result_Plaza_NumOfPlaza` | Burst job 2's callback for the plaza count: moves the job on |
| `Cnet_GetAnnexMember` | Copies member idx of the annex's list: id, handle name and mini data |
| `__cnet_Recv_AnnexMember` | Receives the annex's member list |
| `__cnet_Recv_LobbyMember` | Receives the lobby's member list |
| `__cnet_Recv_MemberSub` | Reads a member list: up to 4 members of 0x110 bytes (id, handle name, mini data), skipping fields past the third |
| `_cnet_RecvFromLbs_NoticeMailMessage` | Mail has come for the player: reads it and raises event 3 |
| `cnLBS_Read_PlazaJoinUser` | Asks the server how many users a plaza has; the callback gets the answer |
| `cnLBS_Read_PlazaStatus` | Asks the server for a plaza's status; the callback gets the answer |
| `cnLBS_Get_PlazaStatus` | Copies out the status the server last gave for a plaza |
| `cnLBS_Read_PlazaExplain` | Asks the server for a plaza's explanation; the callback gets the answer |
| `cnLBS_Read_LobbyJoinUser` | Asks the server how many users a lobby has; the callback gets the answer |
| `cnLBS_Read_LobbyStatus` | Asks the server for a lobby's status; the callback gets the answer |
| `_cnet_RecvFromLbs_AnswerLobbyExit` | The server's answer to leaving a lobby: forgets the lobby the player was in when it went well, and reports to the request's callback |
| `cnLBS_Read_RoomAllocation` | Starts burst job 4, which reads what was asked for (val's bits) about every room; cb hears each step |
| `cnLBS_Read_RoomName` | Asks the server for a room's name; the callback gets the answer |
| `cnLBS_Read_RoomExplain` | Asks the server for a room's explanation; the callback gets the answer |
| `_cnet_RecvFromLbs_BothRoomExit` | The server's answer to leaving a room: forgets the room the player was in when it went well, and reports to the request's callback |
| `Mail_RequestSend` | Sends a mail message to another player; the answer goes to the request's slot |
| `__cnet_SendReq_MatchEntry` | Sends the request to enter the room's match (enter 1) or take the entry back (enter 0); returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerSetRoomProperty` | The server's answer to setting a room's property: reports it to the request's callback |
| `_cnet_RecvFromLbs_NoticeRoomCommer` | Someone came into the player's room: reads who it was |
| `_cnet_RecvFromLbs_NoticeRoomLeaver` | Someone left the player's room: reads who it was |
| `cnLBS_Read_RoomRuleAllocation` | Starts burst job 5, which reads all of the given room's rules; cb hears each step |
| `__cnet_SendReq_RoomMember` | Sends the request for a room's member list; returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerSearchUser` | The server's answer to a player search: reads where the player is and reports to the request's callback |
| `_cnet_RecvFromLbs_AnswerTopPageJump` | The server's answer to jumping back to the top page: forgets the plaza, lobby and room the player was in, and reports to the request's callback |
| `_cnet_RecvFromLbs_BothGameJoin` | The server's notice or answer about joining a game: reports it with event 13 |
| `_cnet_RecvFromLbs_NoticePlazaRemove` | The server took a plaza away: keeps its message and raises event 9 |
| `_cnet_RecvFromLbs_NoticeLobbyRemove` | The server took a lobby away: keeps its message and raises event 10 |
| `_cnet_RecvFromLbs_NoticeRoomRemove` | The server took a room away: keeps its message and raises event 11 |
| `_cnet_CallBack_Result_Plaza_PlazaStatus` | The answer to one of burst job 2's plaza requests: tells the job's callback and marks the step done (1) or failed (2) |
| `_cnet_CallBack_Result_LobbyCount` | The answer to burst job 3's lobby count request: marks the step done (1) or failed (2) |
| `_cnet_CallBack_Result_LobbyAllocation` | The answer to one of burst job 3's lobby requests: tells the job's callback and marks the step done (1) or failed (2) |
| `_cnet_CallBack_Result_Room_NumOfRoom` | The answer to burst job 4's room count request: marks the step done (1) or failed (2) |
| `_cnet_CallBack_Result_RoomJoinJoinUser` | The answer to one of burst job 4's room requests: tells the job's callback and marks the step done (1) or failed (2) |
| `_cnet_RecvFromLbs_MatchEntry` | The server's answer to entering a match: gives the result to the request's callback |
| `Lobby_PlayCancelSound` | Plays the cancel sound (sound 2 of bank 12) |
| `_cnet_RecvFromLbs_AnswerRuleControl` | The server's answer with which choices of a rule go with which: keeps them in the rule table and reports to the request's callback |
| `_cnet_RecvFromLbs_MatchOpponentInfo` | The answer with one player of the match: keeps their id, handle and details, then asks for the next player; after the last one it asks for the players' status |
| `_cnet_RecvFromLbs_MatchOpponentStatus` | The answer with one player's status in the match: keeps it and asks for the next player's; after the last one it asks for the battle code |
| `__cnet_bgProg_ReadRoomAllocation` | Burst job 4: reads the number of rooms, then asks about each room, one request at a time, for each item the bit mask asks for (name, status, users...), and ... |
| `__cnet_bgProg_ReadPlazaAllocation` | Burst job 2: reads the number of plazas, then asks about each plaza, one request at a time, for each item the bit mask asks for, and reports the result |
| `__cnet_bgProg_ReadLobbyAllocation` | Burst job 3's steps: counts the lobbies, then asks for what was wanted about each one, a few at a time, and reports when all have answered |
| `_cnet_RecvFromLbs_AnswerAnnexExit` | The server's answer to leaving the annex: gives the result to the request's callback |
| `Annex_RequestPlayerCount` | Asks how many players are in the annex; the callback gets the answer |
| `__cnet_SendReq_MatchBattleCode` | Asks for the game session (0x6915 GAMESESSION) |
| `__cnet_SendReq_AnnexExit` | Sends the request to leave the annex (0x6211); returns the packet's sequence number |
| `__cnet_SendReq_RoomProperty` | Asks for a room's property; returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerPersonalDataRegisted` | The answer to the registration of the personal data: reports the result to the request's callback |
| `cnLBS_Read_RoomStatus` | Asks for a room's status; cb is the callback |
| `Room_RequestLeave` | Sends request 0x6501, which leaves the room; cb is the callback |
| `cnLBS_Read_RoomProperty` | Asks for a room's property; cb is the callback |
| `cnLBS_Read_RoomPasswordInfo` | Asks for a room's password information; cb is the callback |
| `_cnet_RecvFromLbs_AnswerRuleListName` | The name of one choice of a room's rule: stores it in the rule table and marks it received |
| `Room_GetRestTime` | Gives the time the room has left; a is not used |
| `__cnet_SendReq_SendMail` | Sends a mail to the user with the 6-byte id user_id (request 0x6704); returns the packet's sequence number |
| `__cnet_SendReq_SearchUser` | Searches for the user with the 6-byte id user_id (request 0x6703); returns the packet's sequence number |
| `__cnet_SendSet_PersonalDataName` | Sends the name of the personal data (0x6182) |
| `__cnet_SendSet_PersonalDataZip` | Sends the postcode of the personal data (0x6183) |
| `__cnet_SendSet_PersonalDataAddress` | Sends the address of the personal data (0x6184) |
| `__cnet_SendSet_PersonalDataTelephone` | Sends the telephone number of the personal data (0x6185) |
| `__cnet_SendSet_PersonalDataAge` | Sends the age of the personal data (0x6186) |
| `__cnet_SendSet_PersonalDataMailAddress` | Sends the mail address of the personal data (0x6187) |
| `__cnet_SendReq_PersonalDataRegisted` | Ends the registration of the personal data (request 0x6188); returns the packet's sequence number |
| `__cnet_ClearEntryFloorInfo` | Forgets the plaza (kind 0), lobby (1) or room (2) the player is in |
| `__cnet_SetEntryFloorInfo` | The plaza (kind 0), lobby (1) or room (2) the player asked to enter is now the one the player is in |
| `_cnet_RecvFromLbs_AnswerPlazaName` | A plaza's name: stores it in the plaza table and as the last received item |
| `_cnet_RecvFromLbs_BothPlazaStatus` | A plaza's status: stores it in the plaza table and as the last received item |
| `_cnet_RecvFromLbs_BothPlazaExplain` | A plaza's explanation: stores it in the plaza table |
| `_cnet_RecvFromLbs_AnswerLobbyName` | A lobby's name: stores it in the lobby table and as the last received item |
| `_cnet_RecvFromLbs_BothLobbyStatus` | A lobby's status: stores it in the lobby table and as the last received item |
| `cnLBS_Read_LobbyExplain` | Asks for a lobby's explanation; cb is the callback |
| `_cnet_RecvFromLbs_AnswerLobbyExplain` | A lobby's explanation: stores it in the lobby table |
| `_cnet_RecvFromLbs_BothRoomStatus` | A room's status: stores it in the room table and as the last received item |
| `_cnet_RecvFromLbs_BothRoomName` | A room's name: stores it in the room table and as the last received item |
| `_cnet_RecvFromLbs_BothRoomExplain` | A room's explanation: stores it in the room table |
| `cnLBS_Get_RoomProperty` | Gives a room's property |
| `_cnet_RecvFromLbs_BothRoomProperty` | A room's property: stores it in the room table |
| `cnLBS_Get_RoomLeaveUser` | Copies out the record of the user who left the room |
| `__cnet_SendReq_RoomPasswordPermission` | Asks whether the room's password may be set (0x6602); returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerAppointJump` | The answer to a jump to a chosen place: the player is now in its plaza, lobby and room |
| `cnLBS_Send_ChatBinaryTU` | Sends a binary message to one user (to is the user's 6-byte id); cb is the callback |
| `_cnet_RecvFromLbs_AnswerRuleListPermission` | The permission of a room's rule: stores it in the rule table |
| `_cnet_RecvFromLbs_AnswerRuleListNow` | The current choice of a room's rule: stores it in the rule table |
| `_cnet_RecvFromLbs_AnswerRuleListNumOf` | The number of choices of a room's rule: stores it in the rule table |
| `_cnet_RecvFromLbs_AnswerRoomRestTime` | The time a room has left: stores it |
| `__cnet_SendSet_ChatBinaryTU` | Sends a binary message to the user with the 6-byte id to (request 0x670D); returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerChatBinaryTU` | The answer to a binary message to one user: reports the result to the request's callback |
| `_cnet_RecvFromLbs_NoticeChatBinaryTU` | A binary message from one user: keeps the sender and the data and raises event 0xC |
| `__cnet_SendReq_MatchMcsIpAddr` | Asks for the game session's information (0x6916 GSINFO) |
| `__cnet_SendReq_AnnexJoinUser` | Asks for the number of players (0x6212 AGLPLAYERCNT); returns the request's command index |
| `__cnet_SendReq_SetRoomProperty` | Sets the room's property; returns the packet's sequence number |
| `_cnet_RecvFromLbs_BothRoomJoinInfo` | A room's join information: stores its five halfwords in the room table |
| `_cnet_RecvFromLbs_AnswerLobbyMatchEntry` | The server's answer to entering a lobby's match entry: gives the result to the request's callback |
| `__cnet_SendReq_MatchGameRule` | Asks for the match's game rule (request 0x6914) |
| `__cnet_SendReq_RoomSetFinish` | Ends the settings of a new room (request 0x660C); returns the packet's sequence number |
| `__cnet_SendReq_RoomJoinInfo` | Asks for a room's join information (request 0x640B); returns the packet's sequence number |
| `__cnet_Recv_RoomMember` | Clears the room's member list and reads it from the received packet |
| `__cnet_SendReq_AnnexMember` | Asks for the members of the annex (request 0x6213); returns the packet's sequence number |
| `__cnet_SendReq_RoomNamePermission` | Asks whether the room's name may be changed (0x6601); returns the packet's sequence number |
| `__cnet_Send_PatchFinish` | Answers the server's 0x6125, the end of a patch; returns the packet's sequence number |
| `__cnet_SendReq_RoomPasswordInfo` | Asks for a room's password information (request 0x6405); returns the packet's sequence number |
| `__cnet_SendReq_RuleListHeadWord` | Asks for the caption of a room's rule (request 0x6604); returns the packet's sequence number |
| `__cnet_SendReq_RuleNumOfChoice` | Asks how many choices a room's rule has (request 0x6607); returns the packet's sequence number |
| `__cnet_SendReq_RuleListNow` | Asks for the current choice of a room's rule (request 0x6606); returns the packet's sequence number |
| `LobbyPkt_Level1SetGroupInfo` | Asks whether one of a room's rules may be changed (0x6605); returns the packet's sequence number |
| `Lbs_RequestFileList` | Asks the server for the list of files to download (0x6881); returns the packet's sequence number |
| `__cnet_SendReq_NumOfRule` | Asks how many rules a room has (request 0x6603); returns the packet's sequence number |
| `cnLBS_Get_RecvMessage` | Copies out the received mail: a, b and c may each be 0 when not wanted |
| `_cnet_RecvFromLbs_AnswerSendMail` | The answer to a sent mail: reports the result to the request's callback |
| `__cnet_Recv_MailMessage` | Reads a mail's three strings from the received packet |
| `cnLBS_Get_SerchUserPlace` | Gives the place of the user a search found: three ids and a byte |
| `cnLBS_Get_SerchUserPlaceMessage` | Copies out the text that came with the user a search found |
| `__cnet_Recv_SearchUser` | Reads a user search's answer: the place of the user and a text; the leading string is dropped |
| `_cnet_RecvFromLbs_RequestAdminMessage` | A message from the server's administrator: keeps its two strings and raises event 4 |

### [cnlbs_f2.c](cnlbs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_0055F6D0` | File 2's answer to its player search: when the server reports success, reads where the searched player is (UserSearch_ReadPlace: the plaza, lobby and room ... |
| `UserSearch_RequestByIdF2` | File 2's own request to search for a player by their 6-byte id (0x6707); returns the packet's sequence number |
| `func_00557770` | File 2's own sender of message 0x61A1, which carries no data |
| `Cnet_GetPlazaCountF2` | Copies out the number of plazas (File 2's own copy) |

### [cnlbsd.c](cnlbsd.c)

| Function | What it does |
|---|---|
| `_cnet_CallBack_Result_Rule_NumOfRule` | Burst job 5's callback for a count, and for the name and password permission answers: moves the job on |
| `_cnet_CallBack_Result_RoomRuleCaption` | Reports one more answered room rule request to the caller |
| `__cnet_bgProg_ReadRoomRule` | Burst job 5: reads one room's rules, rule by rule and choice by choice (their count, caption, choices and the choice made), then reports the result |

### [cnlbse.c](cnlbse.c)

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_AnswerMiniDataRegist` | The server's answer to registering the player's details (mini data): gives the result to the request's callback |
| `_cnet_CallBack_Result_RoomSetFinish` | The answer to burst job 6's last room setting: marks the step done (1) or failed (2) |
| `__cnet_Recv_GameJoin` | Reads the game being joined; there is nothing to read |
| `__cnet_Recv_NumOfPiece` | Reads a count of plazas, lobbies or rooms from the packet |
| `_cnet_RecvFromLbs_AnswerAnnexEntry` | The server's answer to entering the annex: gives the result to the request's callback |
| `_cnet_RecvFromLbs_AnswerAnnexMember` | The server's answer with the annex's members: reads them and reports to the request's callback |
| `_cnet_RecvFromLbs_NoticeAnnexCommer` | Someone came into the annex: reads who it was |
| `_cnet_RecvFromLbs_AnswerLobbyMember` | The server's answer with the lobby's members: reads them and reports to the request's callback |
| `_cnet_RecvFromLbs_NoticeLobbyLeaver` | Someone left the lobby: reads who it was |
| `_cnet_RecvFromLbs_NoticeLobbyCommer` | Someone came into the lobby: reads who it was |
| `cnLBS_Read_TimingValue` | Enters the annex (message 0x6210); the callback gets the server's answer |
| `__cnet_SendReq_AnnexEntry` | Sends the request to enter the annex (0x6210); returns the packet's sequence number |
| `_cnet_RecvFromLbs_RequestConnectionPair` | The server asks for the login key: keeps its number and answers with the encoded key and password |
| `_cnet_RecvFromLbs_RequestFirstData` | The server asks for the login's first data: sends echoes first when the line is to be timed, else the data |
| `cnLBS_Send_UserMiniData` | Registers the player's mini data with the server |
| `cnLBS_Read_MatchEntryJoinUser` | Asks the server which users wait to enter a room's match; the callback gets the answer |
| `__cnet_bgProg_RoomSetRule` | Burst job 6's steps: sends the new room's name, its password (when there is one and the server allows it) and each rule the server allows to be set, then says ... |
| `LobbyPkt_TownMsgTo` | Asks for the name of one of a rule's choices (0x6608); returns the packet's sequence number |
| `__cnet_SendReq_RoomSetPassword` | Sends the new room's password (request 0x660A); returns the packet's sequence number |
| `__cnet_SendReq_RoomSetRule` | Sends the choice for one rule of the new room (request 0x660B); returns the packet's sequence number |
| `__cnet_SendReq_AppointJump` | Jumps to a chosen plaza, lobby and room (request 0x6209); returns the packet's sequence number |
| `__cnet_SendReq_RoomSetName` | Sends the new room's name (request 0x6609); returns the packet's sequence number |
| `__cnet_SendReq_RuleControl` | Asks for the values of one choice of a room's rule (request 0x660E); returns the packet's sequence number |
| `__cnet_SendReq_DlData` | Asks for one part of a downloaded file (request 0x6882): the file's number, where the part starts in the file and how many bytes it holds |
| `__cnet_Recv_ByteString` | Reads a byte and a string from the received packet |
| `__cnet_SendReq_RoomEntry` | Enters a room with a password (request 0x6406); returns the packet's sequence number |
| `__cnet_Recv_PieceName` | Reads an id and a name from the received packet |
| `__cnet_Recv_PieceStatus` | Reads an id and a status byte from the received packet |
| `__cnet_Recv_PieceExplain` | Reads an id and an explanation from the received packet |
| `__cnet_SendReq_RoomCreate` | Creates a room (request 0x6407); returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerLobbyMatchEntryUser` | The answer to or notice of 0x640F: keeps its three halfwords |
| `_cnet_RecvFromLbs_BothAnnexJoinUser` | The number of users in the annex: keeps it |
| `Annex_RequestMemberList` | Clears the annex's member list and asks for it; cb is the callback |
| `_cnet_RecvFromLbs_AnswerMatchEntryUser` | A room's two counts of users entered for the match: stores them in the room table |
| `_cnet_RecvFromLbs_NoticeMatchEntryUser` | The counts of users entered for the match changed in the player's room: stores them in the room table |
| `_cnet_RecvFromLbs_NoticeRoomMatchEntryTypeList` | A user of the player's room entered for the match: keeps the user's id and type as the room's one member |
| `cnLBS_Init_LoginLobbyServer` | Clears the request and burst slots, the place the player is in and the battle result |
| `cnLBS_LoginLobbyServer` | Starts a login to the lobby server in burst slot 0; -1 when one is already running |
| `cnLBS_Set_LoginFirstData` | Sets the first data sent after the login |
| `cnetGet_Login_NoOfUserAccount` | The number of users the login server returned |
| `cnetGet_Login_DecideUserID` | Copies out the id of the user who logs in (the fourth entry of the user list) |
| `cnetGet_Login_DecideUserHandle` | Copies out the handle of the user who logs in |
| `_cnet_RecvFromLbs_AnswerEchoPacket` | An echo came back: sends the next one, and after the fourth sends the first data with the average time |
| `_cnet_RecvFromLbs_AnswerUserId` | The answer to the user id: gives the decided id and handle to the login's callback (result 2, or 7 on an error) |
| `_cnet_RecvFromLbs_NoticePatchData` | A part of a patch: appends it to the download while a login is running |
| `_cnet_RecvFromLbs_AnswerRoomMatchEntryTypeList` | The entry types of the room's members (the answer to 0x6413): sets the type of each member listed, found by id |

### [cnlbsf.c](cnlbsf.c)

| Function | What it does |
|---|---|
| `__cnet_SendAns_WarningMessage` | Answers the server's warning message at the login (0x6105) |
| `__cnet_SendReq_TopInformation` | Asks for the top information (request 0x614C); returns the packet's sequence number |
| `cnLBS_Get_LoginWarningMessage` | Copies out the login's warning message |
| `_cnet_RecvFromLbs_AnswerUserBinary` | The answer to request 0x6143: reports the result to the request's callback |
| `cnLBS_Get_TopInformation` | Copies out the top information |
| `__cnet_SendReq_MatchOpponentStatus` | Asks for the status of one player of the match (request 0x6917) |

### [cnlbsg.c](cnlbsg.c)

| Function | What it does |
|---|---|
| `__cnet_SendSet_ConnectionPair` | Answers the server's 0x6101 with the encoded key and the password of the login |
| `__cnet_SendSet_LoginFinish` | Tells the server that the login is done (0x6141) |
| `__cnet_SendSet_TelephoneNumber` | Answers the server's 0x6102 with the telephone number |
| `__cnet_SendSet_MiniDataRegist` | Registers the user's mini data (request 0x6190); returns the packet's sequence number |
| `__cnet_SendReq_EchoPacket` | Sends an echo (request 0x600E) and restarts the count until it comes back |
| `__cnet_Recv_UserIDandHandle` | Reads the users the login server returned, three at most: the id, handle and mini data of each |
| `_cnet_RecvFromLbs_AnswerPersonalDataChange` | The answer to request 0x6181: reports the result to the request's callback |
| `Lobby_AskMatchEntry` | Enters the room's match (enter 1) or takes the entry back (enter 0); the callback gets the server's answer |
| `_cnet_RecvFromLbs_MatchBattleCode` | The match's answer 0x6915: keeps its string and asks for the game rule |
| `_cnet_RecvFromLbs_MatchGameRule` | The match's game rule (0x6914): keeps its string and asks for the game server |
| `_cnet_RecvFromLbs_AnswerChatMessageTU` | The answer to a chat message to one user: reports the result to the request's callback |
| `_cnet_RecvFromLbs_MatchStart` | The match starts: raises event 1 |
| `__cnet_SendReq_PersonalDataChange` | Asks to change the personal data (request 0x6181); returns the packet's sequence number |
| `_cnet_RecvFromLbs_NoticePatchStart` | The server starts to send a patch: reads what it is and starts at the beginning of the download buffer |
| `__cnet_Recv_PatchStart` | Reads a patch's two names, version and size from the received packet |
| `__cnet_Recv_PatchData` | Appends a part of a patch to the download buffer |
| `_cnet_RecvFromLbs_RequestPatchFinish` | The patch is complete: checks its sum and gives the login's callback result 3, or 9 when it is wrong |
| `cnLBS_Get_PatchInformation` | Gives the patch's version and its two names |
| `cnLBS_Init_LobbyBgBurstProcess` | Clears the burst slots |
| `__cnetSub_Return_BgProcess` | US File 1 takes the result by address, copies it, and matches the reply's command as well as its sequence |
| `__cnetSub_Run_BgProcess` | Runs the requests and burst jobs that have work to do each frame |
| `__cnet_SendReq_MatchRejection` | Refuses the match (0x6918); returns the packet's sequence number |
| `_cnet_RecvFromLbs_AnswerPersonalRecordHeader` | The header of the player's record: how many parts it has, 2 at least, and their types |
| `_cnet_RecvFromLbs_AnswerPersonalRecordData` | One entry of the player's record: its numbers and, for part 1, the ids and handles of two groups of three users |
| `_cnet_RecvFromLbs_AnswerPersonalRecordVide` | The text and six bytes of one entry of the player's record |
| `__cnet_SendSet_FirstData` | Answers the server's 0x6103 with the first data of the login |
| `__cnet_SendReq_UserID` | Sends the id and handle of the user who logs in (request 0x6132) |
| `__cnet_Recv_UserID` | Reads the id the server gives the user who logs in |
| `__cnet_SendSet_ChatMessage` | Sends a chat line: len bytes of text, then its kind |
| `cnLBS_MatchStart` | Asks the server to start the match (0x6508) |
| `cnLBS_Read_MatchInfomation` | Starts to read the match's information in burst slot 7; -1 when it is already running |
| `_cnet_RecvFromLbs_MatchJoin` | The number of players in the match (0x6911): keeps it and asks for the player's own side |
| `_cnet_RecvFromLbs_MatchPlSide` | The player's side in the match (0x6912), from 1: keeps it from 0 and asks about the first player |
| `_cnet_RecvFromLbs_MatchGameServerAddr` | The game server's address and port (0x6916): keeps them and ends the match information |
| `__cnet_SendReq_MatchJoin` | Asks how many players the match has (request 0x6911); returns the packet's sequence number |
| `__cnet_SendReq_MatchPlSide` | Asks for the player's side in the match (request 0x6912) |
| `__cnet_SendReq_MatchOpponentInfo` | Asks for the information of one player of the match (request 0x6913) |
| `cnLBS_Get_MatchInfomation` | Copies out the match's information |
| `cnLBS_Get_GameServerAddress` | Gives the game server's address and its port, the port in network byte order |
| `cnLBS_Get_ChatMessage` | Copies out the received chat message |
| `_cnet_RecvFromLbs_NoticeChatMessage` | A chat message: keeps the sender, the text and its last four bytes and raises event 5 |
| `cnLBS_Get_ChatBinary` | Copies out the received binary message |
| `_cnet_RecvFromLbs_NoticeChatBinary` | A binary message: keeps the sender and the data and raises event 0xC |
| `_cnet_RecvFromLbs_NoticeChatMessageTU` | A chat message from one user: keeps the sender, the text and its last four bytes and raises event 0x2A |
| `__cnet_Return_MatchInformation` | Ends the match information and calls its callback; on an error the match is refused first |

### [cnlbsh.c](cnlbsh.c)

| Function | What it does |
|---|---|
| `cnLBS_LogoutLobbyServer` | Logs out of the lobby server; cb is the callback |
| `_cnet_RecvFromLbs_AnswerLogOut` | The answer to request 0x6002: gives the result to the request's callback |
| `_cnet_RecvFromLbs_AnswerShutDown` | The answer to the shutdown request (0x6006): gives the result to the request's callback |
| `_cnet_RecvFromLbs_NoticeShutDown` | The server shuts down: keeps its message and raises event 2 |
| `_cnet_RecvFromLbs_NoticeShutDownOpponent` | Notice 0x6004, another player was cut off: raises event 6 |
| `_cnet_RecvFromLbs_NoticeMatchCancel` | The match is cancelled: keeps the server's message and raises event 7 |
| `_cnet_RecvFromLbs_NoticeLobbyFull` | The lobby is full: keeps the server's message and raises event 8 |
| `cnLBS_Set_RoomRuleFinish` | Ends the settings of a new room; cb is the callback |
| `__cnet_Recv_ServerMessage` | Reads the server's message from the received packet |

### [file_download.c](file_download.c)

| Function | What it does |
|---|---|
| `async_request_begin` | Starts the job that gets the list of files and downloads them one after another to base, reporting to cb; -1 while it is already going on |
| `cnLBS_Get_FileDownloadInfo` | The files of the download: how many and their list |
| `func_005D0F80` | Asks for the list of files (request 0x6881); done gets the reply |
| `read_file_sizes_answer` | The answer to request 0x6881: the size of each file |
| `Download_RunJob` | Burst job 11's steps: asks for the list of files, then downloads each file 0x200 bytes at a time to where it goes, moving to the next file once the last part ... |

### [front_end_menu_screen.c](front_end_menu_screen.c)

| Function | What it does |
|---|---|
| `FrontMenu_Run` | Runs front-end screen 10: its first step sets it up, the second runs it |
| `FrontMenu_Setup` | Sets the menu screen up: clears the widgets and the screen's work, then runs its first step |
| `FrontMenu_RunStep` | The running step of front-end screen 10: runs the menu's current step; when the player backs out (-2), FrontEnd_GoToScreen2 leaves for front-end screen 2 (in ... |
| `func_005BF800` | Runs the step held in the menu screen's work (File 2 has only the first two); -1 for any other step |
| `FrontMenu_FirstStep` | Screen 10's first step: puts up the widgets of menu table 0x1F with the cursor on the choice made last time |
| `FrontMenu_MoveCursor` | The list screen's running step (File 2's screen 10): the two shoulder buttons (0x800, 0x400) switch between its two lists (three when ... |

### [lb_bz23.c](lb_bz23.c)

| Function | What it does |
|---|---|
| `cnLbc_Set_NgServerId` | Notes the server of this connection as tried, so it is not chosen again; at most 10 are kept |
| `Lobby_StartOver` | Starts the lobby over: clears the lobby's work and goes to lobby screen 3, the screen that connects to the lobby server again (func_005400D0 in File 1, ... |

### [lb_cli.c](lb_cli.c)

| Function | What it does |
|---|---|
| `cnLbc_CheckInFloorOrder` | Returns the number chosen at a lobby level: 0 plaza, 1 lobby, 2 room |
| `get_selected_room_field` | Returns one of the three values the offline game takes back when the online play ends (start_game_from_lobby keeps them at D_002F88B8, D_002F88C0 and ... |
| `CallBack_Event_RoomProperty` | Notice: reads the property of the room the server has just named into its PlazaInfo entry |
| `CallBack_Event_RoomCapacity` | Notice: reads the five counts of the room the server has just named into its PlazaInfo entry |
| `check_top_information_level` | True when the lobby was entered in a way (gLobbyEntryKind) that level lets through: 1 only way 1, 2 ways 1 and 3, 3 all three |

### [lb_cli_f1.c](lb_cli_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `CallBack_Event_RoomStatus` | Stores the status byte of the room the server has just told about in that room's PlazaInfo entry |

### [lbs_send_rule.c](lbs_send_rule.c)

| Function | What it does |
|---|---|
| `Lbs_AnswerMatchRecord` | Answers the server's 0x6138 with the match record, or with result 0xFF when there is none |

### [lobby_callbacks_f2.c](lobby_callbacks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LobbyEnter_TakeAnswerF2` | The answer to entering a lobby: on success the lobby screen goes on to its next part, else it closes message 0x4C and returns to front-end screen 11 |
| `RoomMembers_TakeList` | The answer to the room's member list: clears the four member slots, then fills each with a member's id, handle and details |
| `RoomPlayers_TakeCount` | The answer to asking how many players are in a room: stores the count in that room's PlazaInfo entry, or 0 when it failed |

### [lobby_client_cnet_short.c](lobby_client_cnet_short.c)

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_RequestBattleResult` | The server's request 0x6138: sends the record of the match just played, during the login only |
| `cnLBS_Read_PersonalRecord` | Asks for up to 48 entries (File 2: 11) of the player's record by their numbers, reporting to cb; -1 while this is already going on |
| `__cnet_SendReq_PersonalRecord` | Asks for one entry of a part of the player's record (request 0x6145) |
| `reset_net_session_state` | Clears the start of the lobby work, the request slots and the jobs |
| `_cnet_RecvFromLbs_AnswerPlazaEntry` | The answer to request 0x6207: the player is in the plaza asked for |
| `_cnet_RecvFromLbs_AnswerPlazaExit` | The answer to request 0x6306: the player has left the plaza |
| `_cnet_RecvFromLbs_AnswerLobbyEntry` | The answer to request 0x6305: the player is in the lobby asked for |
| `_cnet_RecvFromLbs_AnswerRoomCreate` | The answer to request 0x6407: the player is in the room made |
| `create_slot_sm_arm` | Keeps the settings of the room to make and starts the job that sends them, reporting to cb; -1 while it is already going on |
| `_cnet_RecvFromLbs_AnswerRoomEntry` | The answer to request 0x6406: the player is in the room asked for |
| `_cnet_RecvFromLbs_AnswerRoomNamePermission` | The answer to request 0x6601: keeps its byte as the permission for a room's name |
| `_cnet_RecvFromLbs_AnswerRoomPasswordPermission` | The answer to request 0x6602: keeps its byte as the permission for a room's password |
| `__cnet_bgProg_ReadPersonalRecord` | The job cnLBS_Read_PersonalRecord starts |

### [lobby_client_cnet_small.c](lobby_client_cnet_small.c)

| Function | What it does |
|---|---|
| `cnLBS_Answer_LoginWarningMessage` | Answers the server's message at the login (0x6105) with the player's answer |
| `cnLBS_Send_LoginFinish` | Tells the server that the login is done (__cnet_SendSet_LoginFinish) |
| `_cnet_RecvFromLbs_RequestTelephoneNumber` | The server's request 0x6102: sends the telephone number |
| `_cnet_RecvFromLbs_RequestPersonalDataRegist` | The server's request 0x6189: nothing to do |
| `cnLBS_Set_BattleResult` | Keeps the record of the match just played until the server asks for it (0x6138) |
| `Cnet_GetPlazaCount` | The number of plazas |
| `Cnet_GetLobbyCount` | The number of lobbies |
| `Cnet_GetRoomCount` | The number of rooms |
| `cnetGet_Room_LastRecvNumber` | The number of the plaza, lobby or room received last |
| `snapshot_area_data_block` | Copies the room's rules, names and choices |
| `_cnet_RecvFromLbs_AnswerRoomSetName` | The answer to request 0x6609: nothing to do |
| `_cnet_RecvFromLbs_AnswerRoomSetRule` | The answer to request 0x660B: nothing to do |
| `cnLBS_Get_AllocationProgressCount` | How many answers the list being read takes in all (cnlbs.c and cnlbsd.c work it out) |
| `Cnet_GetAnnexPlayerCount` | Copies out the number of players in the annex |
| `__cnet_Send_PatchLineCheck` | Answers 0x6124 with a halfword; returns the packet's sequence number |
| `_cnet_RecvFromLbs_NoticePatchFooter` | The server's notice 0x6123: nothing to do |
| `_cnet_RecvFromLbs_RequestRegurationVersion` | The server's request 0x6110: nothing to do |
| `_cnet_RecvFromLbs_NoticeRegurationAddress` | The server's notice 0x6111: nothing to do |
| `_cnet_RecvFromLbs_AnswerRegurationData` | The answer with the server's regulation data |
| `_cnet_RecvFromLbs_AnswerRegurationAgree` | The answer to request 0x6112: nothing to do |
| `cnLBS_Send_ChatMessage` | Sends a chat line: its kind, its text and the text's length |
| `func_00560F80` | An empty step |

### [lobby_connect.c](lobby_connect.c)

| Function | What it does |
|---|---|
| `connect_ps2` | Opens a TCP connection to addr and port and clears the receive state |
| `LobbyRecv_Reset` | Clears the receive state: the next message starts with its header |

### [lobby_events_f1.c](lobby_events_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_id_and_handle_windows` | Draws the windows for choosing and confirming the player's ID and handle name: their rows of text ("ID:", "HN:", and 未登録, "not registered", for an empty one), ... |
| `func_0054DA20` | A message from another player: unless the sender is in D_008B5440, moves the kept message lines down one (up to 8) and puts the new one first |
| `RoomMember_Leave` | A member leaving the room (screen 0xE): removes it from the room's member list and from the 0x820-byte records at 0xD8588 of the data gScreenWorkMem points to, ... |
| `Raised` | A text line drawn above its place in the table |
| `draw_message_box_text` | Draws the text of the message box with the given number, then the extra lines of the boxes that have them |
| `func_005511B0` | Widget task: a message box's text |

### [lobby_events_f2.c](lobby_events_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Chat_ShowPushedLine` | Shows a pushed chat line unless its kind does not belong on the screen: on screen 4 only a line of kind 4 from one of the four listed players |
| `func_0054CAC0` | A message from another player: unless the sender is in D_008B5440, moves the kept message lines down one (up to 8), puts the new one first and plays the ... |
| `RoomMembers_DropLeaver` | A player left: drops them from the four member slots, moves the others up and clears the last |
| `RoomMember_Leave` | A member leaving the room (screen 0xC): removes it from the room's member list and from the 0x820-byte records at 0xC3048 of the data gScreenWorkMem points to, ... |

### [lobby_modal_tables_f1.c](lobby_modal_tables_f1.c)

**File 1 only.**

### [lobby_modal_tables_f2.c](lobby_modal_tables_f2.c)

**File 2 only.**

### [lobby_net.c](lobby_net.c)

| Function | What it does |
|---|---|
| `cnLBS_Set_CallBackNoticeEvent` | Keeps the handler of event route |
| `_cnetEvent_JumpCallBack` | Calls the handler of event route, if there is one, with kind 1 and the event |
| `cnLBS_Init_LobbyBgProcess` | Frees every request slot |
| `__cnetSub_Set_BgProcess` | Takes a free request slot for a request about to be sent, with the callbacks of its reply; returns the slot, -1 if none is free |
| `__cnetSub_Get_RestBgWork` | The number of free request slots |
| `__cnet_SendSet_Logout` | Logs out of the lobby server (0x6002); returns the packet's sequence number |
| `__cnet_SendSet_ShutDown` | Asks the server to shut the connection down (0x6006); returns the packet's sequence number |
| `_cnet_RecvFromLbs_RequestLineCheck` | The server's request 0x6001, whether the line still holds: answers it and notes that it did |
| `__cnet_SendSet_LineCheck` | Answers 0x6001 (no payload) |
| `_cnet_RecvFromLbs_NoticeAnnexLeaver` | The server's notice 0x6214: event 5 for its handler |
| `LobbyMsg_GetU8` | Reads a byte of a message; returns the next field |
| `LobbyMsg_GetU16` | Reads a big-endian u16 of a message; returns the next field |
| `LobbyMsg_GetU32` | Reads a big-endian u32 of a message; returns the next field |
| `GetRecvDataString` | Reads a string (a big-endian u16 length, then the characters) and ends it with a 0; returns the next field |
| `GetRecvDataOption` | Reads n bytes; returns the next field |
| `GetRecvDataOption3` | Reads a big-endian u16 length and that many bytes, of which at most max are kept; returns the next field |
| `LobbyMsg_RecvU16` | Reads the first field of the message received, a u16 |
| `__cnet_Recv_ByteByteString` | Reads the message received as two bytes and a string |
| `LobbyPkt_Begin` | Starts a message with its code rather than a command index, with the sequence number of the message received |
| `LobbyPkt_SetError` | Sets a reply's error byte: 255 refuses the server's request |
| `LobbyPkt_End` | Ends the message: puts the payload's size in its header |
| `LobbyPkt_PutU8` | Appends a byte to the payload |
| `LobbyPkt_PutU16` | Appends a big-endian u16 to the payload |
| `LobbyPkt_PutU32` | Appends a big-endian u32 to the payload |
| `LobbyPkt_PutBytes` | Appends n bytes to the payload as they are |
| `__cnet_RecvFromLbs` | Runs the handler of a message: the first entry of the command tables that is one to receive, with this code and category |
| `LobbyReq_LobbyLeave` | Shuts the connection down (0x6006); onReply gets the answer |
| `Annex_RequestExit` | Annex_RequestExit: lobby server request, read current place |

### [lobby_record.c](lobby_record.c)

| Function | What it does |
|---|---|
| `LobbyRecord_CopyPersonal` | Copies the player's record, as cnLBS_Read_PersonalRecord asked for it, into table: the number of entries, each entry's parts (kind, values and state; two in ... |

### [lobby_server_requests_f2.c](lobby_server_requests_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Download_TakeFiles` | Copies the files already received into one buffer |
| `copy_lobby_halfword` | Copies a halfword of the lobby work to gAnnexPlayerCount |
| `Cnet_SendConnPair` | Reads the connection pair from the reply, sends it back and asks for the next step |
| `Cnet_TakeEcho` | Takes the server's echo, as Monster Hunter's network library does, then answers it |
| `_cnet_RecvFromLbs_AnswerBillEstimate` | Does nothing: an empty function the game keeps |
| `Cnet_SendPhone` | Sends the telephone number (cnet) |
| `func_005565B0` | Does nothing: an empty function the game keeps |
| `Lbs_SendMatchRecord` | Answers the server's request 0x6138 with the match record |
| `Record_ReadPersonal` | Reads a personal record from the reply, with the option lists read for every row (the shared copy is _cnet_RecvFromLbs_AnswerPersonalRecordData, in cnlbsg.c) |
| `Record_ReadPersonalText` | Reads a personal record's text and six bytes from the reply (the shared copy is _cnet_RecvFromLbs_AnswerPersonalRecordVide, in cnlbsg.c) |
| `func_00557670` | Sends the lobby server the command that follows the connection pair |
| `Notice_Read` | Reads a server notice, or reports the server's message |
| `ServerNotice_GetFirst` | Gives the first value of the last server notice |
| `func_00557760` | Gives the second value of the last server notice |
| `Lbs_RecvServerMsg` | Receives the server's message and signals event 2 |
| `Request_SetResult` | Records the result of a send request |
| `func_00559300` | Reads how many pieces a reply has, when it has no error, and returns to its caller |
| `Cnet_GetPlazaName` | Copies plaza n's name into dst |
| `Cnet_GetPlazaPlayerCounts` | Copies the first n player counts of a plaza into out |
| `Cnet_GetPlazaExplanation` | Copies plaza n's explanation into dst |
| `Lbs_GetLobbyCount` | Gives the number of lobbies received |
| `Cnet_GetLobbyName` | Copies lobby n's name into dst |
| `Cnet_GetLobbyStatus` | Gives lobby n's status byte |
| `Cnet_GetLobbyExplanation` | Copies lobby n's explanation into dst |
| `Cnet_RecvLobbyCount` | Reply handler: reads how many lobbies there are |
| `func_0055B2B0` | Reads one setting from the reply, when it has no error, and returns to its caller |
| `func_0055B3E0` | Reads a second setting from the reply, when it has no error, and returns to its caller |
| `func_0055BDF0` | Reads a third setting from the reply, when it has no error, and returns to its caller |
| `func_0055C220` | Does nothing: an empty function the game keeps |
| `func_0055C230` | Does nothing: an empty function the game keeps |
| `Reply_ReadIdAndValues` | Reads an id and then n values from the reply |
| `UserSearch_GetPlace` | Writes where the user searched for was found: the three lobby levels and the kind |
| `UserSearch_Send` | Sends the user search request to the lobby server |
| `UserSearch_CopyPlace` | Gives the found user's plaza, lobby, room and kind |
| `UserSearch_ReadPlace` | Reads where a searched user was found from the reply: the three lobby levels and the kind |
| `Patch_Recv` | Receives the patch data when the server has a patch |
| `func_005607A0` | Does nothing: an empty function the game keeps |
| `func_00560960` | Does nothing: an empty function the game keeps |
| `func_00560970` | Does nothing: an empty function the game keeps |
| `func_00560980` | Runs a network library hook |
| `func_00560990` | Does nothing: an empty function the game keeps |
| `Chat_Send` | Sends a chat message (cnet) |
| `func_00560B80` | Reads a two-part reply and signals that a server notice has come |
| `func_00560DE0` | Reads a two-part reply and signals that a server notice has come, for the second kind of notice |
| `func_00561B20` | Does nothing: an empty function the game keeps |
| `Lbs_RecvServerMsgCb` | Receives the server's message and returns to the caller waiting for it |

### [net_downloads.c](net_downloads.c)

| Function | What it does |
|---|---|
| `cnLBS_Read_DlData` | Asks for n bytes of a file from off on (request 0x6882); done gets the reply |
| `_cnet_RecvFromLbs_AnswerDlData` | The answer to request 0x6882: puts the part of the file in its place and counts it |
| `__cnet_CallBack_Result_DlFileList` | The answer to the request for the list of files to download: tells the download job the list has arrived (1), so it goes on to download the files, or that the ... |
| `__cnet_CallBack_Result_DlData` | The answer to one part of a file being downloaded: counts the part, or sets the count to 100 when it failed |

### [net_level0_list.c](net_level0_list.c)

| Function | What it does |
|---|---|
| `__cnet_Recv_ByteByte` | Reads the message received as two bytes |
| `cnLBS_Read_PlazaCount` | Asks for the number of plazas (request 0x6203); onReply gets the reply |
| `LobbyReq_Level0Kind` | Asks for a plaza's name; onReply gets the answer |

### [net_level1_list.c](net_level1_list.c)

| Function | What it does |
|---|---|
| `cnLBS_Read_LobbyCount` | Asks for the number of lobbies (0x6301); onReply gets the answer |
| `cnLBS_Read_LobbyName` | Asks for the name of lobby id (request 0x6302); onReply gets the reply |

### [net_level1_settings.c](net_level1_settings.c)

| Function | What it does |
|---|---|
| `LobbyReq_Level1SetGroupInfo` | Asks whether one of a room's rules may be changed; onReply gets the answer |

### [net_level1_settings_f2.c](net_level1_settings_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PersonalData_RequestSendF2` | File 2's own request that sends the player's details (0x6190); onReply gets the answer |
| `Mail_RequestSendF2` | File 2's own request that sends a mail (0x6704); onReply gets the answer |

### [net_level2_list.c](net_level2_list.c)

| Function | What it does |
|---|---|
| `cnLBS_LobbyExit` | Leaves the lobby (request 0x6408); onReply gets the reply |
| `cnLBS_Read_RoomCount` | Asks for the number of rooms (request 0x6401); onReply gets the reply |
| `__cnet_SendReq_MatchEntryUser` | Asks who has entered a room's match; returns the packet's sequence number |
| `LobbyReq_Level2Name` | Asks how many players are in a room; onReply gets the answer |

### [net_level2_records.c](net_level2_records.c)

| Function | What it does |
|---|---|
| `cnLBS_Read_RoomPasswordPermission` | Asks whether the room's password may be changed; onReply gets the answer |
| `__cnet_Recv_RuleControl` | Reads the message received as a rule's number and one of its choices; \*rest is what follows |

### [net_levels_enter.c](net_levels_enter.c)

| Function | What it does |
|---|---|
| `__cnet_KeepEntryFloorInfo` | Keeps id as the plaza (level 0), lobby (1) or room (2) being entered |
| `cnLBS_PlazaEntry` | Enters plaza id (request 0x6207); done gets the reply |
| `cnLBS_LobbyEntry` | Enters lobby id (request 0x6305) |
| `cnLBS_RoomCreate` | Creates room id (request 0x6407) |
| `cnLBS_RoomEntry` | Enters room id with a password (request 0x6406) |
| `LobbyReq_EnterLevels` | Jumps to a plaza, lobby and room at once (request 0x6209) |

### [net_login.c](net_login.c)

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_NoticeUserId` | The server's notice 0x6131, with the account's users: event 1 for the login's callback |
| `LobbyNotify_LoginDone` | The server's notice 0x6104: the login is over |
| `__cnet_Login_Return` | Ends the login, with event 0 for its callback |
| `_cnet_RecvFromLbs_AnswerTopInformation` | The answer to request 0x614C: gathers its parts (up to 1,536 bytes each; the last is marked) and, once it is whole, takes a byte and a string out of it |
| `_cnet_RecvFromLbs_RequestWarningMessage` | The server's request 0x6105 during the login: gathers its parts as above and, once it is whole, takes a byte, a halfword and two strings out of it, the second ... |

### [net_login_f1.c](net_login_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_AnswerBillEstimate` | The answer to the server's bill estimate (command 0x6189): File 1 does nothing with it |
| `LoginFinish_RunStep` | The login's last steps: fades out and sends our short record (build_play_statistics, with the chosen lobby entry and the scenario), asks for the lobby's ... |

### [net_login_f2.c](net_login_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `LoginFinish_RunStep` | The login's last steps, as File 1's: fades out (unless the boot state says not to) and sends our short record, asks for the lobby's setting, reads the personal ... |

### [net_party.c](net_party.c)

| Function | What it does |
|---|---|
| `cnLBS_AnswerAdminMessage` | Answers the server's message to the players (0x6706) |
| `_cnet_RecvFromLbs_AnswerUserSearch` | The answer to requests 0x6709 and 0x670A: the id, handle and mini data of each user found |

### [net_patch.c](net_patch.c)

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_ReqestPatchLineCheck` | The server's request 0x6124 during the login: sends the same halfword back |
| `__cnet_CheckCheckSum` | 1 when the n bytes of buf add up to sum |

### [net_patch_f1.c](net_patch_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `cnLBS_Answer_PatchFinish` | Tells the server (command 0x6125) that the patch download is finished |

### [net_setup_patch_f1.c](net_setup_patch_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `start_cancel_check` | Counts the frames Start is held on the first pad (back to 0 once it is let go) |
| `NetSetup_Dnas` | The DNAS check of the network start, one step a frame: loads the DNAS overlay, fades in, shows the DNAS window and progress bar, and runs the connection ... |

### [page_poster.c](page_poster.c)

| Function | What it does |
|---|---|
| `BsPosterQuit` | Ends the page poster with success (the same code as MH1's BsPosterQuit) |
| `func_00561A70` | Waits for the browser's answer: on success keeps the page it points to and goes on a step, else ends the page reader with a failure |
| `func_00561B10` | Starts reading the page the answer pointed to and goes on a step |
| `func_00561B50` | Waits for the page to be read; when it says so, moves the page reader to its last stage |
| `func_00561BB0` | Waits for the browser's answer, then ends the page reader with a failure |
| `func_00561BF0` | Ends the page reader with success (the same code as MH1's BsPosterQuit) |
| `func_005616A0` | Runs the page poster's stage (the first of its two step counters) |
| `BsPosterInit` | Starts the page poster: clears the form and goes on to its next stage |
| `BsPosterMain` | Runs the step within the page poster's first stage |
| `BsPoster00_PostData0` | Fills the post's two fields and sends it to its address; when a field or the address is empty, goes to the last stage instead |
| `func_005619A0` | The browser's mode 2 (the third entry of gBrowserTopModes, the browser's mode table; the page poster is mode 1): runs the current stage of the page reader, a ... |
| `func_005619D0` | The page reader's first stage: clears gBrowserResult and goes on to its next stage, step 0 |
| `func_005619F0` | The page reader's second stage: runs its current step |
| `func_00561A20` | The page reader's first step: asks the browser for the page whose address the browser keeps at offset 0x4F7A0 of its work, then goes on a step |

### [picked_room_property.c](picked_room_property.c)

| Function | What it does |
|---|---|
| `LobbyDialog_GetGrow` | Returns the first property byte of the room picked, which the return to the offline game uses |

### [received_message_header.c](received_message_header.c)

| Function | What it does |
|---|---|
| `__cnetSub_RecvThreeData` | Takes the code, category, sequence number, size and result out of the header received and runs the code's handler |

### [recv_times_f2.c](recv_times_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `_cnet_RecvFromLbs_AnswerTimeLimits` | When two lobby flags allow it (meaning not known yet), reads two times in sixtieths of a second from the reply: how long the send window may stall before the ... |

### [top_information_notice.c](top_information_notice.c)

| Function | What it does |
|---|---|
| `TopInfo_StepNotice` | Steps the top information notice: asks the server for it, shows its message when this player's level says so, and waits for the confirm (circle) button |

Made by `tools/signs.py`.
