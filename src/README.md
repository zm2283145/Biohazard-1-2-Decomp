# Start here: what do you want to look at?

One tree for both games. Folders are sorted by subject.

| Folder | What it is |
|---|---|
| **[game/](game)** | Playing the game: enemies, characters, the partners' AI, items, rooms. **Most people want this one** |
| **[engine/](engine)** | Drawing, sound, files, memory, controllers, movies |
| **[menus/](menus)** | The screens you see: title screen, character select, inventory, map and files, results |
| **[online/](online)** | Everything for playing online: the lobby, the game session, the connection, the disc check |
| **[offline_mode/](offline_mode)** | Playing offline: the game's messages without a network |

A folder called `not_sorted_yet/` is code whose place nobody has worked out yet. Help is welcome.

Other companies' code the games were built with is not here but in [libraries/](../libraries). You can ignore it to work on
the games.

## Which game is a file for?

The file's name says it, and so does its first line.

| Name ends in | First line | Built for |
|---|---|---|
| `_f1` (`moth_f1.c`) | `/* FILE 1 ONLY ... */` | Biohazard Outbreak (File 1) |
| `_f2` (`movie_f2.c`) | `/* FILE 2 ONLY ... */` | Biohazard Outbreak File 2 |
| neither (`movie.c`) | `/* BOTH GAMES ... */` | Both. Where the two differ, the code says `#ifdef VERSION_F2` |

The files of the disc check installer have no ending, but only File 2 has that program, so they are File 2's.

So to read one game's code, read the files with no ending and the files with that game's ending.

## Things with no folder of their own

**Difficulty** has no code of its own: each part of the game looks its numbers up by the difficulty.

| What changes with the difficulty | Where |
|---|---|
| Which enemies a room gets, and their hit points | [game/enemies/placement/placement_enemy_list.c](game/enemies/placement/placement_enemy_list.c) |
| How long an enemy waits between actions | `EnemySet_StartRandomTimer` in [game/enemies/common_update/common_update.c](game/enemies/common_update/common_update.c); [game/enemies/targeting/targeting_3.c](game/enemies/targeting/targeting_3.c) |
| The items in a room | [game/items/room_items/room_items.c](game/items/room_items/room_items.c) |
| How much damage a player takes | `D_006F9BE0` in [game/player/player.c](game/player/player.c) |
| A player's health (File 2) | [game/player/player_16.c](game/player/player_16.c) |
| How far a lock-pick gets, by difficulty | `Lockpick_RollProgress` in [game/game_flow/flags_and_messages/door_flags.c](game/game_flow/flags_and_messages/door_flags.c) |
| The difficulty's name on screen | `get_mode_and_difficulty_label` in [engine/text/text.c](engine/text/text.c) |

**Mixing herbs and other items** is in [game/items/inventory/carried_items_and_combining.c](game/items/inventory/carried_items_and_combining.c).
**Weapons** are in `game/weapons/`; the partners' use of ammunition is in [game/partner_ai/picking_up_items.c](game/partner_ai/picking_up_items.c).

## Finding one thing

- **One function:** `python tools/where.py Moth_LeaveWall` gives its file and what is next to it. Part of a name or an address
  works too.
- **Clicking around:** `python -I tools/map.py`, then open `build/map.html`. Pick File 1 or File 2 and go on from there.
- **Learning how the game works:** [follow one enemy](../docs/FOLLOW_ONE_ENEMY.md) from the room loading to it dying.

After moving or adding files, run `python -I tools/signs.py`. It rewrites every folder's page and the sign at the top of each
file. A new file is built into the program its folder is listed with in `tools/folders.py`.
