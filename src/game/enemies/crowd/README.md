# Crowd

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **crowd**

**This folder:** The crowds of far-off zombies: flat pictures of zombies (enemy type 17) that fill out a crowd cheaply.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [crowd.c](crowd.c)

| Function | What it does |
|---|---|
| `Crowd_ClearFigures` | Empties the table of figures and the four work areas beside it, and their counters |

### [crowd_figures_f1.c](crowd_figures_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Crowd_SwayFigures` | Sways every figure of the crowd along x, by a sine of its phase |
| `Crowd_TakeFigure` | Takes the next of the 32 figures, cleared and with its type set; NULL when all are used |

### [crowd_layout_f1.c](crowd_layout_f1.c)

**File 1 only.**

### [crowd_layout_f2.c](crowd_layout_f2.c)

**File 2 only.**

### [crowd_light.c](crowd_light.c)

### [crowd_update_f1.c](crowd_update_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Crowd_Update` | Runs the crowd enemy for a frame: the first time it takes a figure for each place in its row of the table and starts each at a random point of its sway; after ... |

Made by `tools/signs.py`.
