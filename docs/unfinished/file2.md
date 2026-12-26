# File 2: functions that are left

3 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00605140` | `game` 006137F0 | 211 | [draft](../../src/game/enemies/targeting/targeting.c#L457) | Scores a visible target in D\_0070F540[group][slot] and adds the clamped delta (0 to 0x1FFF) to t->interest[group][slot], weighting 400 - 2 \* dist / D\_006FB4A0[a] by character/NPC preference, ... |

## Libraries: engine

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `memcpy` | `main` 00107AB8 | 44 | [draft](../../libraries/open_source/newlib/libc_125660.c#L40) | Its name says: memcpy |
| `func_001840A8` | `main` 001840A8 | 157 | [draft](../../libraries/sony/not_identified/func_002B8260_f2.c#L23) | Called by func\_00184320. Calls strcmp, strlen, func\_00182B88 |

Made by `tools/todo.py`.
