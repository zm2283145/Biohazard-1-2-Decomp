# File 1: functions that are left

4 functions, shortest first in each subject. [How to take one](../DECOMPILING.md). [Both games' subjects](../UNFINISHED.md).

**Goes in** is the file that has the function before it in the game. A *draft* is C that does not give the
game's bytes yet.
*The other game's C* is finished there, but differs here.

## Game: enemies

One folder or file per enemy, and what they share.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `func_00663560` | `game` 00663560 | 125 | [draft](../../src/game/enemies/low_detail_zombie_f1.c#L58) | Debug tool for the crowd: unless the session is in submode 1 or 2, the held pad bits 4/8 and 1/2 move the chosen figure's place in D\_00710A80 by 10 along x and z, a press of 0x20 picks the next ... |
| `func_00605140` | `game` 00605140 | 211 | [draft](../../src/game/enemies/targeting/targeting.c#L457) | Scores a visible target in D\_0070F540[group][slot] and adds the clamped delta (0 to 0x1FFF) to t->interest[group][slot], weighting 400 - 2 \* dist / D\_006FB4A0[a] by character/NPC preference, ... |

## Game: player

The players' characters: moving, getting hurt, struggling free, pushing things.

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate` | `game` 0055CEF0 | 87 | [draft](../../src/game/player/player_29.c#L36) | Returns the first nonzero entry of an actor's motion variant list, or the entry read last |

## Libraries: engine

| Function | Address | Instructions | Goes in | What it seems to do |
|---|---|---|---|---|
| `memcpy` | `main` 00107B50 | 44 | [draft](../../libraries/open_source/newlib/libc_125660.c#L40) | Its name says: memcpy |

Made by `tools/todo.py`.
