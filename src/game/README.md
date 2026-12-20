# Game

**You are in:** [start](../README.md) > [src](..) > **game**

**This folder:** Playing the game: enemies, characters, items, rooms.

Built into GAME.BIN, SINGLE.BIN, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [camera/](camera) | The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera | 13 |
| [combat/](combat) | Hit shapes and damage | 18 |
| [effects/](effects) | Smoke, sparks, blood and other effects | 107 |
| [enemies/](enemies) | One folder or file per enemy, and what they share | 2,106 |
| [game_flow/](game_flow) | Starting a game, changing rooms, event flags, record points, the results | 195 |
| [items/](items) | Items in the room and in the inventory | 230 |
| [not_sorted_yet/](not_sorted_yet) | Code whose place nobody has worked out yet | 805 |
| [other_characters/](other_characters) | Characters the computer plays | 230 |
| [partner_ai/](partner_ai) | The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking | 274 |
| [player/](player) | The players' characters: moving, getting hurt, struggling free, pushing things | 1,339 |
| [rooms/](rooms) | Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks | 270 |
| [scripts/](scripts) | The scripts that run a room's events | 484 |
| [sound/](sound) | Sound effects | 40 |
| [talk/](talk) | Spoken lines and when they are said | 139 |
| [weapons/](weapons) | Weapons and ammunition: a character aiming, firing, firing again and putting the weapon away | 20 |

## Files here

### [enemy_motion_tables_f1.c](enemy_motion_tables_f1.c)

**File 1 only.**

### [enemy_motion_tables_f2.c](enemy_motion_tables_f2.c)

**File 2 only.**

### [ik_npc_tables_f1.c](ik_npc_tables_f1.c)

**File 1 only.**

### [ik_npc_tables_f2.c](ik_npc_tables_f2.c)

**File 2 only.**

### [motion_tables.c](motion_tables.c)

### [paired_motions_f1.c](paired_motions_f1.c)

**File 1 only.**

### [paired_motions_f2.c](paired_motions_f2.c)

**File 2 only.**

### [player_task_tables_f2.c](player_task_tables_f2.c)

**File 2 only.**

### [scenario_sebank_tables_f1.c](scenario_sebank_tables_f1.c)

**File 1 only.**

### [scenario_sebank_tables_f2.c](scenario_sebank_tables_f2.c)

**File 2 only.**

### [snd_def_tables_f1.c](snd_def_tables_f1.c)

**File 1 only.**

### [snd_def_tables_f2.c](snd_def_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
