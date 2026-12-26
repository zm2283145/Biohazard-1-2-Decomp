# Type 60

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **type 60**

**This folder:** Enemy type 60; which creature it is, is not known yet. It stays unseen, then appears with a light, a burst and a sound.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [type_60.c](type_60.c)

| Function | What it does |
|---|---|
| `tick_actor_6ffca0_saved_pose_primary` | Saves the actor's previous pose, updates its target relation and runs the handler for its action |
| `init_admitted_actor_state` | Sets up an enemy when its room is entered: rebuilds its matrix, clears the shape and motion fields and enters the state the room's scenario selects |
| `Enemy60_Move` | Runs the handler for the actor's current substate |
| `Enemy60_CountDownStep` | Counts the actor's timer down and, when it runs out, enters its next state |
| `func_006CCBC0` | Runs the handler for the actor's current substate |
| `Enemy60_HideStep` | Hides the actor and sets the flags that keep it out of play |

### [type_60_f1.c](type_60_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy60_RunStep` | Runs the function of its current step |
| `Enemy60_AppearStep` | Starts effect 0x54, an orange light and one of two sounds where it stands; after 10 frames attaches a contact descriptor (the step clears and sets hit bit 0 ... |
| `Enemy60_UnusedActionThree` | Empty function |
| `Enemy60_UnusedActionFour` | Empty function |
| `Enemy60_SetStepTimers` | Sets how long action 1 step 0 waits: ten times a count held in the enemy, or 240 frames when that is 0 |

### [type_60_2.c](type_60_2.c)

| Function | What it does |
|---|---|
| `Enemy60_StartAction` | Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36 1) |

Made by `tools/signs.py`.
