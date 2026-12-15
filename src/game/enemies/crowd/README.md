# Crowd

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **crowd**

**This folder:** Flat zombies that fill out crowds (type 17).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [crowd.c](crowd.c)

| Function | What it does |
|---|---|
| `func_006631B0` | Empties the table of figures and the four work areas beside it, and their counters |

### [crowd_f1.c](crowd_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `tick_simple_component_sinusoidal_x_displacements` | Sways every figure of enemy t along x, by a sine of its phase |
| `func_00663240` | Takes the next of the 32 figures, cleared and with its type set; NULL when all are used |

### [crowd_2_f1.c](crowd_2_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `tick_table_sway_actor`.

Made by `tools/signs.py`.
