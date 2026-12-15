# Type 60

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **type 60**

**This folder:** Enemy type 60, not identified.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [type_60.c](type_60.c)

| Function | What it does |
|---|---|
| `tick_actor_6ffca0_saved_pose_primary` | Saves the actor's previous pose, updates its target relation and runs the handler for its action |
| `init_admitted_actor_state` | Sets up an enemy when its room is entered: rebuilds its matrix, clears the shape and motion fields and enters the state the room's scenario selects |
| `func_006CC9C0` | Runs the handler for the actor's current substate |
| `func_006CC9E0` | Counts the actor's timer down and, when it runs out, enters its next state |
| `func_006CCBC0` | Runs the handler for the actor's current substate |
| `func_006CCBE0` | Hides the actor and sets the flags that keep it out of play |

### [type_60_f1.c](type_60_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_006CCA20` | Runs the function of its current step |
| `func_006CCA40` | Starts effect 0x54, an orange light and one of two sounds where it stands; plays sound 0x6F after 10 frames and starts action 1 after 90 |
| `func_006CCBA0` | Empty function |
| `func_006CCBB0` | Empty function |
| `func_006CCC80` | Sets how long action 1 step 0 waits: ten times byte 0xBAC, or 240 frames when that is 0 |

### [type_60_2.c](type_60_2.c)

| Function | What it does |
|---|---|
| `func_006CCC10` | Starts action act at step step, keeping the old pair in unkBE8, with that step's wait, and tells the others (unkC36 1) |

Made by `tools/signs.py`.
