# Doors

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **doors**

**This folder:** Doors. Not yet: File 2's doors_f2.c holds one step of an enemy following its target (func_00678720), not door code, and stays here for now.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [doors_f2.c](doors_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00678720` | Last step of following a target that has status flag 0x800: keeps near the point at 0xC60 while the door ahead (probed 120 units out at height 110) is in lock ... |

Made by `tools/signs.py`.
