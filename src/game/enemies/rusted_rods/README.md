# Rusted rods

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **rusted rods**

**This folder:** The rusted steel rods of the Queen Leech fight (enemy type 56): some follow the Queen Leech, others fall and can hit a player.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [rusted_rods.c](rusted_rods.c)

| Function | What it does |
|---|---|
| `RustedRods_Update` | When the thing that spawned the rods is a thing of the right kind, sets the rods' flags, runs the handler for their current action and passes the event on to ... |
| `RustedRods_SetUpFromParent` | Sets up a rod spawned from another thing: it is shown with the shared motion setup, or hidden, turned to its own angles, given random variant numbers and the ... |
| `RustedRods_RunFirstStepTable` | Runs the step of the first step table while the thing that spawned the rods is shown; otherwise hides the rods and starts action 5 |
| `RustedRods_Hide` | Hides the rods |
| `func_0055EF20` | Runs the step of the second step table while the thing that spawned the rods is shown; otherwise hides the rods and starts action 5 |

### [rusted_rods_f1.c](rusted_rods_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RustedRods_SpawnLandingEffect` | In step 1 counts the timer down; when it runs out, starts the effect for floor kind 0x81 120 units ahead of the rods and goes on to step 2 |

### [rusted_rods_f2.c](rusted_rods_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RustedRods_RunFirstStepTable` | Runs the step of the first step table while the thing that spawned the rods is shown; otherwise hides the rods and starts action 5 |
| `RustedRods_Hide` | Hides the rods |
| `RustedRods_RunSecondStepTable` | Runs the step of the second step table while the thing that spawned the rods is shown; otherwise hides the rods and starts action 5 |

### [rusted_rods_3.c](rusted_rods_3.c)

| Function | What it does |
|---|---|
| `RustedRods_StartDropAhead` | Places a waiting rod cluster ahead of Queen Leech during phase 2, spawns surface effect 89 and sound 15, and starts action 2 |

### [rusted_rods_fall_and_strike.c](rusted_rods_fall_and_strike.c)

| Function | What it does |
|---|---|
| `RustedRods_SyncMotion` | Enters action 4 when Queen Leech does, or switches to and advances the rod motion matching Queen Leech's frame |
| `RustedRods_FallAndStrike` | Counts down, drops a visible rod cluster with hit collision 0x48 and landing sound while Queen Leech stays in phase 1, then hides it again in action 3 |

### [rusted_rods_hold_motion.c](rusted_rods_hold_motion.c)

| Function | What it does |
|---|---|
| `RustedRods_PlayHoldMotionStep` | While the thing that spawned the rods is shown, plays motion 2 at its speed; otherwise hides the rods and starts action 5 |

### [rusted_rods_send_action.c](rusted_rods_send_action.c)

| Function | What it does |
|---|---|
| `RustedRods_SendActionOnline` | In an online session, tells the other players about the rods' new action |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
