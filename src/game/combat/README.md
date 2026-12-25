# Combat

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **combat**

**This folder:** Hit shapes and damage.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [hit_shapes/](hit_shapes) | Hit shapes: overlaps and pushing apart | 23 |

## Files here

### [contact_tables_f1.c](contact_tables_f1.c)

**File 1 only.**

### [contact_tables_f2.c](contact_tables_f2.c)

**File 2 only.**

### [hit_shape_bank_tables_f1.c](hit_shape_bank_tables_f1.c)

**File 1 only.**

### [hit_shape_bank_tables_f2.c](hit_shape_bank_tables_f2.c)

**File 2 only.**

### [hit_sweeps_f1.c](hit_sweeps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Hit_SweepBall` | Moves a ball from one point to another past the targets, and hits those it touches: each once when the attack hits all, else only the nearest |
| `Hit_SweepAngle` | Hits the targets in a part of a ball: within a distance and two opening angles of a direction |
| `Hit_SweepLine` | Follows a line, or a ball along it when the radius is above 0, and hits what it meets first: in each target when the attack hits all, else in the nearest |

Made by `tools/signs.py`.
