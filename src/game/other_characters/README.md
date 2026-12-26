# Other characters

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **other characters**

**This folder:** Characters the computer plays.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [command_steps/](command_steps) | The steps a computer-run character goes through to carry out each command | 38 |
| [commands/](commands) | What the computer-run characters are told to do, and the state each command is in | 100 |
| [scripted_jobs/](scripted_jobs) | Jobs a room's script gives the computer-run characters | 54 |

## Files here

### [npc_follow_player_f2.c](npc_follow_player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_way` | Gives the character a way to go, from its first step, unless it is being moved by a script |
| `start_way` | Starts a way to go, from its first step |
| `Npc_WaitForCharacterWithin300` | An NPC goes to someone it is looking for, when they are near |

### [npc_run_room_steps_f2.c](npc_run_room_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_ShowInStep` | Shows an NPC, and has it begin its action afresh when `n` is a new step |
| `Npc_RunRoomStep` | Runs the step an NPC is in: following, waiting, being shown when an event flag is set, or leaving |

### [npc_send_action_f2.c](npc_send_action_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_SendActionToOthers` | Sends the others what NPC `o` does, unless its record says not to, and keeps the same in its record; what goes in depends on `kind`. Runs when ... |

### [npc_table_and_talk_f2.c](npc_table_and_talk_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_way` | Gives the character a way to go, from its first step, unless it is being moved by a script |
| `Npc_SetUpFromTable` | Sets up an extra character from its row: health, virus, speed, damage and size |
| `Command_RouteResult` |  |
| `Talk_AnswerOrStart` | Answers who spoke to the character, or for a player starts the first line whose conditions are met |

### [npc_wait_for_flag_f2.c](npc_wait_for_flag_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_way` | Starts a way to go, from its first step |
| `Npc_WaitForFlagThenWalk` | Waits until the NPC's event flag is set, then walks to a spot, or does what its record says |

### [npc_walk_route_f2.c](npc_walk_route_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Npc_WalkRouteToNextRoom` | Walks an NPC to the end of its way and on through the door to the next room |

### [npc_way_to_player_f2.c](npc_way_to_player_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_way` | Gives the character a way to go, from its first step, unless it is being moved by a script |

### [other_characters_f2.c](other_characters_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00559620` | Runs the job's handler for its kind; offline (is_session_offline) the partners' jobs have a table of their own |
| `func_00601D80` | Ends in action 1 step 0x6E. An offline partner waits out the timer at 0x12; a player waits for flag 0x20 in the buttons pressed, and any press sets byte 0xD14 ... |
| `func_006A07D0` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `func_006A09A0` | Shows the actor, sets its state to 2 and steps its retry sequence |
| `func_006A09F0` | Steps the actor's retry sequence |
| `func_006A0A90` | Sets flag 0x10000000 on the actor and runs func_006A0AB0 |
| `func_00712E00` | Flags the actor's slot record, clears its counters and puts it in action 0 |
| `func_00712EB0` | File 2's second copy of admit_and_publish_actor_command_state_two_then_route_motion_candidate (the shared one in scripted_jobs.c is at 0x6F8240): online, for ... |
| `func_00712FA0` | Sets unk32 to 0xFF and steps its saved-position restore sequence |
| `func_00712FD0` | Steps the actor's retry sequence |
| `func_007131A0` | Clears the actor's transition bytes and counts one more transition |
| `func_007131C0` | Holds the actor in state 0 facing its link, and starts the next transition once the linked actor has settled |
| `func_00713260` | Walks the actor to the first route point; within 20 units it hides, returns to state 0 and starts the next transition |
| `func_007133F0` | When the local player owns the actor's registry entry, steers it to the next route node and sends the new transition (1 when a node was found, 2 when the route ... |
| `func_007134E0` | Walks the actor to the current route node; within 40 units it moves on to the next node and sends the transition |
| `func_007135B0` | Walks the actor to the fixed point D_00750EB8; within 40 units it starts the next transition and sends it |
| `func_00713670` | Puts an NPC into state 0 |
| `func_00713C90` | Shows the actor, sets its state to 2 and steps its retry sequence |
| `func_00713CC0` | Calls func_00600A70 |
| `func_00713CE0` | Steps the actor's retry sequence |
| `func_00714160` | Moves the job to step 2 when test_selected_control_lock_byte_or_player_BA0_mask80000_candidate passes, sets D_0048C019 to 3 for a player who is not a partner, ... |

### [other_characters_2_f2.c](other_characters_2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A08C0` | Resets an NPC: sets flags 9 on its record, clears its action and state bytes, enters state 0 and sets the value at 0x1168 by the word at 0x105C (40 for 9, 20 ... |
| `func_006A09C0` | State 5 of an NPC: steps its return to the saved place |
| `func_006A09D0` | State 6 of an NPC: steps its walk to the end of its route and into the next room |
| `func_006A09E0` | State 3 of an NPC (dying): looks for a change of its command |
| `func_006A0A00` | Empty function |
| `func_00712FB0` | State 6 of an NPC: steps its walk to the end of its route and into the next room |
| `func_00712FC0` | State 3 of an NPC (dying): looks for a change of its command |
| `func_00712FE0` | Empty function |
| `func_00713380` | Marks the NPC's record as not placed, puts it into state 0 unless it is frozen, and hides it |
| `func_00713CB0` | State 5 of an NPC: steps its return to the saved place |
| `func_00713CD0` | State 3 of an NPC (dying): looks for a change of its command |
| `func_00713CF0` | Empty function |

Drafts that do not match the game yet: `func_006A0AB0`.

### [other_characters_3_f2.c](other_characters_3_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006A0A10` | State 2 of an NPC: runs its commands and its retry sequence while it lives; dying, it goes to state 3, dead, to state 4 with no health |
| `func_00712D10` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `func_00713AC0` | Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it |
| `func_00713EA0` | Clears the actor's bytes 0xFEC, 0xFEE and 0xFEF and adds one to its counter at 0x1168 |

### [other_characters_4_f2.c](other_characters_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00713BB0` | Sets up the actor's record and returns it to state 0; the first transition's length depends on its mode |
| `func_00713D80` | Waits for global flag 0x40 to start the actor's single transition (pose 0x65E), then hides the actor once the flag 0x10 it set is seen |

### [other_characters_5_f2.c](other_characters_5_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00712FF0` | While the NPC is well, runs its own step and its retry record; otherwise sets its state (3 hurt, 4 dead, with event flag 0x50 and its health cleared) and tells ... |

### [other_characters_6_f2.c](other_characters_6_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00713D00` | Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change |

Made by `tools/signs.py`.
