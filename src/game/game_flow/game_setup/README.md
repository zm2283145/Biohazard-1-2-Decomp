# Game setup

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **game setup**

**This folder:** Starting a game, loading and releasing models, messages.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [configure_scene_actor_f2.c](configure_scene_actor_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `configure_scene_actor` | Sets up a character of a scene: takes over the player who plays that character when there is one, and clears the extern union { u8 _non_gp[16]; struct { u8 ... |

### [event_message_cues.c](event_message_cues.c)

| Function | What it does |
|---|---|
| `Msg_RunFrame` | Runs what is due this frame in the messages being shown (a cue, actions, vibrations), counts the cue down and advances the message clock by one frame, or by ... |
| `S32Val` | Read through a call so the argument is loaded first |
| `Msg_StartDueCues` | Starts the next cue of the loaded messages once the message clock reaches its time: its caption lines are shown for the cue's duration |
| `Msg_RunDueActions` | Runs each action of the loaded messages whose time has come, once: kind 0 retires the entry, kind 1 sets the scene flag table and the camera's two words, kind ... |
| `MsgPlay_RunDueActions` | Same as Msg_RunDueActions, timed by the message work that gMsgWorkPtr points to (no caller has been found yet, so it is not proven to be the message played in ... |
| `Msg_StartDueVibrations` | Starts the controller vibration of each vibration entry whose time has come, once |
| `MsgPlay_StartDueVibrations` | Same as Msg_StartDueVibrations, timed by the message work that gMsgWorkPtr points to (no caller has been found yet) |
| `Msg_TickCue` | Counts the running cue's duration down and clears the cue when it reaches 0 |
| `MsgPlay_StartDueCues` | Same as Msg_StartDueCues, timed by the message work that gMsgWorkPtr points to and reading the lines from the room's speech data |

### [event_message_scene.c](event_message_scene.c)

| Function | What it does |
|---|---|
| `MsgPlay_UpdateActors` | Links the faces and runs the frame step of the 8 actors of the player actor table (D_00360100) that are in use and of the NPCs in use; the argument is not used |
| `MsgPlay_GetModelNode` | Returns model node `node` of entity `idx`: with `flag` set, from the model of the thing in the pool of 0x11A0 byte things (gMsgWork.things), otherwise from the ... |

### [event_message_scene_f2.c](event_message_scene_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Msg_MarkPlayerAcknowledged` | Marks a player's acknowledgement of a message: finds the message's slot by its file name and sets the player's bit in the slot's byte (our own player bit 0, ... |

Drafts that do not match the game yet: `configure_scene_actor`.

### [event_message_scene_end.c](event_message_scene_end.c)

| Function | What it does |
|---|---|
| `MsgPlay_End` | Ends a played message: releases the models of its characters, gives the room and our player back to the scenario and clears the staging, the text queue and the ... |
| `MsgSet_LoadMoves` | Copies up to 15 (value, extra) entries of a character's list into the message set of the same slot and counts them |
| `configure_scene_actor` |  |
| `Msg_MarkPlayerAcknowledged` | Marks a player's acknowledgement of the message that is up: our own player sets bit 0, any other the first free bit, but only when the record is the one being ... |

### [event_messages.c](event_messages.c)

| Function | What it does |
|---|---|
| `Msg_Queue` | Adds an event message to the queue of 16 that Msg_ShowNext reads; the queue wraps around |
| `Msg_GetSpeaker` | Turns a message's speaker code into a character: 2 is our own character, 3 the character that holds the item (ours when nobody does); 1 and 5 give 1 when the ... |
| `Msg_ShowNext` | Takes the next message from the queue and the ones queued after it (up to the first with kind 0) and starts the first: kind 1 (kind 3 is made 1) opens the text ... |
| `Msg_StartCuePlayback` | Starts the cue playback of the messages Msg_ShowNext has just taken: clears the message work, loads their cue tables (Msg_LoadShown mode 1) and sets the ... |
| `MsgFile_GetTables` | Finds the three tables of a message file (cues, actions, vibrations) by stepping over the sections before them, and returns their counts and positions in `f` |
| `MsgFile_Append` | Appends a message file's tables (src) to the ones gathered so far (acc): a table's closing entry (0xFFFF) is dropped first, and the new entries' indices (field ... |
| `Msg_LoadShown` | Loads the files of the messages being shown (gGame.msgs, one file per message), merges their tables in work memory and copies them to the message data; mode 0 ... |
| `Msg_ClearQueue` | Empties the message queue and clears the message work |

### [event_messages_f2.c](event_messages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `StreamChannel0_Resume` | Restores the level of sound stream channel 0 and resumes it |
| `StreamChannel0_Stop` | Stops sound stream channel 0 |
| `Msg_ClearQueue` | Empties the message queue, clears the message work and the players' acknowledgement bits |
| `func_005C25E0` | Empty function |
| `func_005C5670` | Empty function |

### [game_setup.c](game_setup.c)

| Function | What it does |
|---|---|
| `Game_ClearAllSubsystems` | Empties the game's data tables, clears every subsystem (actors, items, effects, scripts, routes, crowd, sound) and sets the three music numbers to -1 |
| `func_005BA2B0` | Clears the model and motion caches, the scenario and room numbers and the game state, then everything else, as a new game needs |
| `Scenario_SetFromBootInfo` | Sets the scenario from the boot information (what the menus chose) and the room to 0 |
| `Scenario_LoadAllResources` | File 1: loads what a scenario needs before it starts: the players' voices, models and motions, the scenario's enemy, route, message and door files and its ... |
| `Loading_ShowStatusOnce` | Draws the loading status sprite once; the flag is cleared again when the load ends |
| `Effects_LoadTextureLists` | Loads the effect textures and the default textures, compacting memory before and after |
| `Scenario_LoadPlayerAndRoomAssets` | Gives each player a model slot (and the room it starts in) and voice, then loads the common and scenario motions, the effects and the room's textures and model |
| `Room_ReloadResources` | Loads a room's resources again (for the scenario, room and variant numbers) and gives each player a model slot |
| `Room_FinishLoading` | Last step of loading a room: motions, enemy caches, NPC models, doors and items, players and sound, then the room's overlay and doors |
| `Room_ClearForLeaving` | Leaving a room: hides the players, saves the enemy sets and releases models, then clears the callbacks, routes, crowd and contacts |

### [game_start.c](game_start.c)

| Function | What it does |
|---|---|
| `Players_SetUpFromBootInfo` |  |
| `Game_InitSession` |  |
| `Scenario_LoadData` | Loads a scenario's data: sound bank, archive names, NPC set, enemy list, room script and single-player script |

### [load_characters_f2.c](load_characters_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scenario_LoadCharacterModels` | Loads the models of the characters and what they share: the players' motions, the scenario's own motions, effects, textures and object models |

### [model_loading.c](model_loading.c)

| Function | What it does |
|---|---|
| `CharModel_ReleaseSlotAssets` | Frees the model nodes of a character slot and its range of assets, hides the character and clears its model buffer |
| `CharModel_ReleaseMotionSet` | Releases the motion set of one character |
| `CharModel_LoadSlot` | Loads a character's model into its slot: sets the asset key, picks the texture list and prepares the model |
| `CharModel_LoadMotionsUnlessMsg` | Loads a character's motion set unless a message is up |
| `CharModel_EnsureSlot` | Makes sure a character slot holds the model of the character it is asked for: keeps it when the character and detail match, otherwise releases the slot and ... |
| `Room_LoadResourcesIfChanged` | Frees the old models and loads the room's textures, objects, effects and collision when the loaded room, or its two sub-numbers, differ from the requested ones |
| `CharModel_ClearSlot` | Releases the model and the motion set held in a character slot and marks the slot empty |
| `Room_ReleaseEnemyModels` | Releases the model of every enemy in the enemy list (only when called with 1 and 1 or -1), then the motion store |
| `Room_ReleaseModelsForChange` | Releases the enemy models, then calls func_005BB110 with range 4 when `a` is 0 and 1 otherwise; what the two ranges are is not known |
| `Npc_LoadModelSlot` | Loads the model of an NPC slot (its slot, model and two options) between two memory compactions |
| `Player_RunPendingInteraction` | Passes our player's pending request (mode unk37, argument unk35) to the interaction update unless a message is being played: when unk64 is set it is replaced ... |

### [model_release.c](model_release.c)

| Function | What it does |
|---|---|
| `Room_ReleaseModels` | Releases the room's model and the object model, then assets 0x1800 to 0x1FFF |
| `Npcs_ReleaseModels` | Releases the models of the 10 NPCs (and the models the held ones carry), assets 0x1600 to 0x17FF and the model caches (4 modes, or 1 when told so), then ... |
| `func_005BB110` | Releases the models and textures that mode 1, 4 or 2 covers (and for 4 and 2 the enemy motions), then compacts memory |
| `Room_ReleaseSpecialModels` | In mode 1 releases three models and assets 0x1800 to 0x1FFF and sets three ids to 0xFF; does nothing in other modes |

### [scenario_load_f2.c](scenario_load_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scenario_LoadAllResources` | Loads everything a scenario needs before it starts: the players' voices, models and motions, the item and room placements, the scenario's enemy, route and ... |

### [transition_players.c](transition_players.c)

| Function | What it does |
|---|---|
| `Players_RunTransition` | Runs Character_PoseSkeleton on each active one of the 8 pool players |
| `Players_FinishFaces` | Finishes the head turn and the face of every visible player and NPC |

Made by `tools/signs.py`.
