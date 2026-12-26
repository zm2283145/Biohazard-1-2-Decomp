# Room change

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **room change**

**This folder:** Changing rooms, and the results screen.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [game_phase_play_message.c](game_phase_play_message.c)

| Function | What it does |
|---|---|
| `GamePhase_PlayMessage` | Phase 4, a message that is played: fades out, collects the characters, runs the staged message until it ends, then reloads the room and goes back to phase 2 ... |

### [game_phase_playing.c](game_phase_playing.c)

| Function | What it does |
|---|---|
| `GamePhase_LeavePlay` | Clears the playing phase's screen work: the message queue, the vibration and the render callbacks |
| `Map_IsBlocked` | Whether the map cannot be opened: never when the map state byte (0xC7) is set; otherwise it is blocked when gGame.unkA7 or unkBD is set, bit 0 of unkB9 is set, ... |
| `Game_UpdateFrame` | Runs one frame of the game world: script, players, enemies, collisions, camera, sound and screen work |
| `Msg_IsUp` | Whether a message is up (gGame.unk28) |
| `PlayTime_Count` | Adds one frame (two on half rate) to the play time clock of hours, minutes, seconds and frames |
| `ScenarioEnd_Countdown` | Once a frame: when gGame.unkA7 is set, fades the screen and the two sound streams out, counts 80 frames, then sets the scenario-ending flag (online it tells ... |

### [game_phase_playing_f1.c](game_phase_playing_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GamePhase_Playing` | Phase 2: plays the game, or the map while it is open: runs the frame, counts the play time, and leaves for the message (4), the room change (3), the end of the ... |
| `Game_IsScenarioEnding` | Whether the scenario is ending (gGame.unkA6) |

### [game_phase_playing_f2.c](game_phase_playing_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Map_OpenIfPadNotDualShock` | Outside session mode 1, opens the map (which pauses the game) when the pad in port 0 is not a DualShock 2 |
| `Map_UpdateOpenClose` | Outside session mode 1, and while D_0024ADA8 is 0, opens or closes the map: it stays open while byte 0xC7 of the game state is 1 and closes while Map_IsBlocked ... |
| `Game_IsScenarioEnding` | Returns the game state's byte 0xA6 |

### [game_phase_resume_f2.c](game_phase_resume_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GamePhase_ResumeSuspendedGame` | Loads the room of the suspended game, puts back what was saved of it, fades in and goes on to phase 2 |

### [game_phase_run_ending_f2.c](game_phase_run_ending_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GamePhase_RunEnding` | Runs the end of a game played alone: the film for being dead, for going on or for the ending with its names, then the result |

### [game_phase_run_ending_online_f2.c](game_phase_run_ending_online_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GamePhase_RunEndingOnline` | Runs the end of a game played online: like the one alone, but waits for the others and goes back to their room |

### [game_phase_scenario_intro_f1.c](game_phase_scenario_intro_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GamePhase_ScenarioIntro` | Phase 14, how a scenario begins: sets the scenario up, plays Outbreak's opening movie unless session mode 1 is on (a button press skips it), runs the room's ... |
| `IsMarkInGame` | Whether Mark is one of the players (online it reads the roster of four) |
| `ScenarioIntro_StartMusic` | Starts an opening tune on stream channel 1: Outbreak has one set of tunes by our character when Mark is not playing and another when he is; The Hive, Below ... |

### [game_phase_scenario_intro_f2.c](game_phase_scenario_intro_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GamePhase_ScenarioIntro` | Loads the scenario, plays its intro and the messages of its start until they end or everyone skips them, then goes to phase 1 |

### [game_phase_show_results_port_f2.c](game_phase_show_results_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GamePhase_ShowResults` | Phase 13, the end of a scenario |

### [game_phases.c](game_phases.c)

| Function | What it does |
|---|---|
| `Room_Reload` | Loads the current room again: model slots, scene, characters and their resources, with the loading flag set meanwhile |
| `GamePhase_BeforeOnlineWait` | Phase 5: clears gGame.unk29 (the start phase and the load flag also set it), steps through and goes on to phase 7, the wait for the other players |
| `OnlineStart_SendPlayerInfo` | Tells the other players our player number and three boot-info bytes (message 1) |
| `OnlineStart_SendRandomSeed` | When the session is up, tells the other players the game's random seed (message 0) |
| `GamePhase_WaitForOnlinePlayers` | Phase 7: starts an online game: waits for the other players, telling them about ours every 32 frames, sends the random seed and goes on to phase 14; after 3600 ... |
| `GamePhase_WaitForExitRequest` | Phase 6: when D_0048BF89 is set, sets D_0048BF8B, calls the session's end call and leaves for phase 12 |
| `GamePhase_ChangeRoom` | Phase 3, a door to the next room: fades out and stops the sound (steps 0 to 2), takes the next scenario and room, reloads the room (3, 4), then fades in and ... |

### [game_phases_f1.c](game_phases_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GamePhase_ReturnToRoom` | Phase 8: puts the players back in the room: reloads the scene, fades in and goes to phase 2 |
| `Game_LoadItemMessagesAndMap` | Loads the item message lists and the map file into the message buffer one after the other, each starting at a multiple of 64 bytes |
| `GamePhase_LeaveGame` | Phase 15: clears the screen after the scenario; online it loads the item messages and the map and goes to the network screens, offline it releases the shell's ... |

### [game_phases_f2.c](game_phases_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Game_LoadMapAfterSpeech` | Passes the next multiple of 64 bytes after the speech data's block to the map loader |
| `GamePhase_LeaveGame` | Phase 15: clears the screen after the scenario and goes to the network screens (online) or to the front end |
| `ScenarioIntro_StartMusic` | Starts the opening music, on stream channel 0, of End of the Road, Wild Things, Underbelly, Desperate Times and Flashback, from a file named by the scenario ... |

### [game_task.c](game_task.c)

| Function | What it does |
|---|---|
| `GameTask_RunPhase` | Runs the current game phase (gGame.state) once a frame, between the session's start-of-frame and end-of-frame work (phase 15 returns before the end-of-frame ... |
| `GameTask_Run` | The game task's callback: step 0 starts the task (GameTask_Init), step 1 runs the game phase each frame (GameTask_RunPhase) |
| `GamePhase_Enter` | Switches to a game phase and clears its step counters and timer |
| `GamePhase_Start` | Phase 0, the start of the game: offline it goes to phase 8 when byte gBootInfo[0x20] (File 2: 0x22) is set and to phase 14 otherwise (what the byte means is ... |
| `GamePhase_EnterRoom` | Phase 1: loads the current room, fades in and goes on to phase 2 (playing) |
| `Players_RestoreRooms` | Clears the model slots and interaction records and, from the room saved for each player (or the current room), sets the room of our player and of the four ... |

### [game_task_f1.c](game_task_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GameTask_Init` | Starts the game task: clears the two scene blocks, marks the game as in play, enters phase 0, sets up the model part arena and registers the cleanup function |
| `GameTask_Cleanup` | The game task's cleanup function; it does nothing in File 1 |

### [game_task_f2.c](game_task_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GameTask_Init` | Starts the game task: clears the two scene blocks, marks the game as in play, enters phase 0, sets up the model part arena and registers the cleanup function |
| `GameTask_Cleanup` | The game task's cleanup function; it does nothing in File 2 |

### [result_screen_draw_event_list_port_f2.c](result_screen_draw_event_list_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ResultScreen_DrawEventList` | Draws a page of the results screen's events list once a frame while you look at it (ResultScreen_RunOnline calls it): the panels, arrows when there are events ... |
| `ResultScreen_DrawFrame` | Draws the results screen: its background and border, its sprites, two lines of text, and the name of the page |

### [result_screen_draw_stats_page_port_f2.c](result_screen_draw_stats_page_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ResultScreen_DrawStatsPage` | Draws the results screen's stats page once a frame while you look at it (ResultScreen_RunOnline calls it): the panels, fourteen headings, twelve numbers and ... |

### [results.c](results.c)

| Function | What it does |
|---|---|
| `ResultScreen_DecodeLine` | Decodes one line of one page of the event text (0x1000 bytes a page, 0x40 a line, every byte inverted) into the line buffer and returns it |

### [results_f1.c](results_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GamePhase_ShowResults` | Phase 13, after a scenario: in session mode 1 it hands over to GamePhase_ShowResultsOnline; otherwise it only fades the save picture in and out and goes to ... |
| `ErrorPicture_Release` | Releases the error picture (resource 0x4000) |
| `ResultScreen_LoadPictures` | Loads the results screen's six pictures (result.tex) as resources 0x2600 to 0x2605 and clears the bytes that say what is loaded |
| `ResultScreen_Init` | Sets up the results screen's work: its pictures, then the event list, the special items and the new facts files one after the other |
| `ResultScreen_DrawFrame` | Draws the results screen: its background and border, its sprites, the page mark and two lines of text |
| `SaveNotice_ReleasePicture` | Releases resource 0x2600, the picture SaveNotice_Draw shows |
| `SaveNotice_Draw` | Draws the picture in resource 0x2600 (probably the save picture, or in session mode 1 results picture 0, as the results pictures are loaded first) and, in ... |
| `GamePhase_ShowResultsOnline` | Phase 13 in session mode 1: loads the results files and pictures, shows the results screen and the save notice, fades and goes on to phase 15 |
| `ResultScreen_DrawStatsPage` | Draws the stats page: its panels, fourteen headings (the fifth and sixth only while their flag is clear), twelve values (five counts func_34CE90 fills in, the ... |
| `ResultScreen_DrawEventList` | Draws a page of the events list: its panels, a heading with the completion rate, and up to eight event names from the first one shown |

### [results_f2.c](results_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ResultScreen_Init` | Sets up the results scene's work in the script buffer, decodes its two text files one after the other and loads its pictures |
| `ResultScreen_LoadPictures` | Reads the results scene's picture archive and, for each picture, decompresses it and registers it in the resource cache |
| `ResultScreen_Update` | Runs the results scene once a frame: mode 1 calls the handler of the current step (0 to 2), mode 2 draws the note |
| `ResultScreen_DrawNote` | Draws the note line by line, each line centred on the 640 pixel wide screen from y = 144, with a dim backdrop behind it |
| `SaveNotice_Draw` | Draws the picture in the cached texture 0x2600 (probably the save picture) with its render states |
| `ResultScreen_DecodeNote` | Decodes note `n` of the second text file (every byte inverted) into the note buffer and returns it |
| `ErrorPicture_Release` | Releases the error picture (resource 0x4000) |
| `SaveNotice_ReleasePicture` | Releases the save picture (resource 0x2600) |
| `GamePhase_ShowResultsOnline` | Phase 13 in session mode 1: loads the results files and pictures, shows the results screen and the save notice, fades and goes on to phase 15 |

### [results_players_f1.c](results_players_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `ResultScreen_RunOnline` | Runs an online game's results screen, a step a call: 0 sets the work up (time, events, players) and starts the music; 1 runs the pages (players, stats, events) ... |
| `ResultScreen_DrawPlayersPage` | Draws the first page of an online game's results: our name, the share of events found, the time with its rank, the facts and the points, with a mark on a new ... |
| `ResultScreen_DrawPlayersDifficulty` | Draws the first page of an online game's results as ResultScreen_DrawPlayersPage does, with a row more for the mode and the difficulty |

### [results_players_f2.c](results_players_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ResultScreen_RunOnline` | Runs an online game's results screen, a step a call: 0 sets the work up (time, events, players) and starts the music and the drawing; 1 runs the pages ... |
| `ResultScreen_DrawPlayersDifficulty` | Draws the first page of an online game's results: our name, the mode and difficulty, the share of events found, the time with its rank, the facts and the ... |

### [results_sprites.c](results_sprites.c)

### [room_change.c](room_change.c)

| Function | What it does |
|---|---|
| `RoomChange_DrawSprites` |  |

### [screen_pictures.c](screen_pictures.c)

| Function | What it does |
|---|---|
| `ScreenSprites_Draw` | Draws n entries of a sprite table in one colour: a picture from the results textures, or a plain box when the entry's kind is not 0 |
| `NpcRecord_FindIndex` | Returns the index of an id in D_00358F00, the list of custom NPC records (initialize_custom_actor reads it too; the single overlay has the same loop as ... |
| `ResultScreen_CountEntries` | Counts the first three entries that are set in the entry bits and whose state is not 2, into entryCount |
| `SaveNotice_LoadPicture` | Loads save.tm2 as resource 0x2600 unless that resource is already loaded (in session mode 1 the results pictures have taken it by then) |
| `ErrorPicture_Draw` | Draws the error picture when its texture (resource 0x4000) is loaded |
| `ResultScreen_DrawCursor` | Draws the results screen's cursor picture and its two sprites and steps the cursor's animation |
| `ResultScreen_DrawPictureCursor` | Draws a 32 by 32 picture of the picture table with the cursor's animation and steps it |
| `ErrorPicture_Load` | Loads the error picture (Error.tm2) as resource 0x4000 unless it is loaded already |
| `GamePhase_ScenarioEnd` | Phase 12, how a scenario ends: online delegates to GamePhase_ScenarioEndOnline; offline plays the game-over, continue or ending movies (skippable with a button ... |
| `GamePhase_ScenarioEndOnline` | Online scenario-end phase: handles disconnection error screens (Error.tm2) as well as the game-over, continue and ending movies before advancing to results ... |

Made by `tools/signs.py`.
