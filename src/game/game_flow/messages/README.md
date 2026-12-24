# Messages

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [game flow](..) > **messages**

**This folder:** Messages (the cutscenes that play when players change rooms): loading, playing and their actors.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [message_actors_f1.c](message_actors_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Msg_ApplyActorCommand` | Applies one cutscene command to an actor: 0 places and turns it, 1 sets its animation and size, 2 its aim, 3 binds a face motion by file name, 4 whether it ... |

Drafts that do not match the game yet: `ReserveListedCharacter`, `ReserveFirstFreeCharacter`, `Msg_ReserveCharacters`.

### [message_actors_f2.c](message_actors_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Msg_ApplyActorCommand` | Applies one cutscene command to an actor: 0 places and turns it, 1 sets its animation and size, 2 its aim, 3 binds a face motion by file name, 4 whether it ... |
| `Msg_LoadAckFlags` | Online, looks up the name made from the bytes at 0x361810 and 0x361811 in the group the byte at 0x36180F names, and keeps that entry's D_00755BA0 value in ... |

Drafts that do not match the game yet: `ReserveListedCharacter`, `ReserveFirstFreeCharacter`, `Msg_ReserveCharacters`.

### [message_attach_f1.c](message_attach_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `Msg_AngleToRadians`, `Msg_AttachThing`.

### [message_characters.c](message_characters.c)

| Function | What it does |
|---|---|
| `Players_FindFreeSlot` | Returns the first of the 8 pool players that is not active, and sets its kind to its number |
| `Msg_AddReservedCharacter` | Adds a character id to the list D_0070E4F0, without checking its size |
| `Msg_IsCharacterReserved` | Returns 1 for 0xFF or an id that is in either of the two character lists |
| `Msg_SetCharacterLists` | Empties both character lists (filling them with 0x88), then copies n ids into the second |
| `Msg_TestLocalAck` | Returns bit 0 of byte 0x3E of the game state |

### [message_data.c](message_data.c)

| Function | What it does |
|---|---|
| `Msg_ReadEventFile` | Reads a message's dm event file p: the room it plays in, then each table, as a count and the entries, pointing the message's table pointers at them |
| `Msg_FindCameraChunk` | Returns the address of record idx in the table D_0023BE88 of 32 length-prefixed records, or 0 |
| `Msg_AllSeenToEnd` | Returns 1 when every player has seen the message to its end (offline: when we have) |
| `Msg_RunNothing` | Does nothing; called when a message ends in a split-screen or network session |
| `Msg_ReleaseSceneResources` | Releases models of players outside the message's room, frees cutscene NPC and thing models/motions, and resets room pools |

### [message_frame.c](message_frame.c)

| Function | What it does |
|---|---|
| `Msg_RunSectionMoves` | Each frame of a message: moves to the message's next section when its time comes (or both its move lists have ended), then runs that section's moves that are ... |
| `Msg_RunSetMoves` | Runs the set moves that are due on this frame of a message |
| `Msg_RunThingMoves` |  |
| `Msg_RunEffects` | Each frame of a message: starts the effects whose time has come |
| `Msg_RunLightChanges` | Each frame of a message: runs the light changes that are due now |
| `Msg_RunCameraCuts` | Each frame of a message: installs the camera chunk of each cut whose time has come |
| `Msg_RunRoomLights` | Each frame of a message: sets the room light of each entry whose time has come |
| `Msg_RunEmptySlot` | Does nothing; it fills one of the 16 slots of the per-frame function table D_006D8A70 |

### [message_frame_steps_f2.c](message_frame_steps_f2.c)

**File 2 only.**

### [message_load.c](message_load.c)

| Function | What it does |
|---|---|
| `Msg_ClearActors` | Clears the message's work memory and its 8 actors |
| `Msg_LoadResources` | Loads the message's room, textures, motions and event file |
| `Msg_ReleasePlayerModels` | Releases the model slots of players 0 to 3 and the first motion family |
| `Msg_ClaimThingSlot` | Takes the first free one of the message's 16 things: sets its type to 10 and marks it taken |

### [message_play.c](message_play.c)

| Function | What it does |
|---|---|
| `Msg_ResumeStream` | File 1: resumes stream channel 1 (File 2's twin is StreamChannel0_Resume in event_messages_f2.c) |
| `Msg_StopStream` | File 1: stops stream channel 1 (File 2's twin is StreamChannel0_Stop in event_messages_f2.c) |
| `Msg_CheckSkipRequest` | Each frame of a message: START, pressed outside its first and last 32 frames, asks to skip the message |
| `Msg_Play` | Plays a message, one step per call: (0) starts the stream or movie, (1) waits for the stream, (2) waits for the movie to start, (3) runs each frame until the ... |
| `Msg_PlayQueued` | During a room change: plays the queued messages one after the other |
| `Msg_BeginNext` |  |

Made by `tools/signs.py`.
