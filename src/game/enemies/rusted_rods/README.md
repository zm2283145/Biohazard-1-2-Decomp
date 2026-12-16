# Rusted rods

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **rusted rods**

**This folder:** Cluster of rusted steel rods (type 56).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [rusted_rods.c](rusted_rods.c)

| Function | What it does |
|---|---|
| `func_0055EAB0` | When the current actor (D_0023BF98) is a thing of kind 0x13, sets the flags of t, runs the handler for its current action and passes its event on to the other ... |
| `init_actor_variant_placement` | Sets up an actor spawned from another one (D_0023BE58): when its first byte is 0 it shows with the shared motion setup; otherwise it is hidden, turned to its ... |
| `func_0055EC70` | Runs the actor's step from D_0023A808 while the actor D_0023BE58 is shown; otherwise hides it and starts action 5 |
| `RustedRods_SyncMotion` | Enters action 4 when Queen Leech does, or switches to and advances the rod motion matching Queen Leech's frame |
| `func_0055EF10` | Hides the actor |
| `func_0055EF20` | The same with the steps in D_0023A80C |
| `RustedRods_FallAndStrike` | Counts down, drops a visible rod cluster with hit collision 0x48 and landing sound while Queen Leech stays in phase 1, then hides it again in action 3 |

### [rusted_rods_f1.c](rusted_rods_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_0055F130` | In step 1 counts the timer down; when it runs out, starts the effect for floor kind 0x81 120 units ahead of the rods and goes on to step 2 |

### [rusted_rods_f2.c](rusted_rods_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00562B40` | Runs the handler for the actor's substate, or hides the actor and puts it in action 5 when D_0023BE58's is hidden |
| `func_00562DE0` | Hides the actor |
| `func_00562DF0` | Runs the handler for the actor's substate, or hides the actor and puts it in action 5 when D_0023BE58's is hidden |

### [rusted_rods_3.c](rusted_rods_3.c)

| Function | What it does |
|---|---|
| `RustedRods_StartDropAhead` | Places a waiting rod cluster ahead of Queen Leech during phase 2, spawns surface effect 89 and sound 15, and starts action 2 |
| `func_0055F430` | Online, tells the others about this frame's event (unkC36) |

Made by `tools/signs.py`.
