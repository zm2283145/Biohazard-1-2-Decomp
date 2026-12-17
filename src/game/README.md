# Game

**You are in:** [start](../README.md) > [src](..) > **game**

**This folder:** Playing the game: enemies, characters, items, rooms.

Built into GAME.BIN, SINGLE.BIN, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [camera/](camera) | The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera | 13 |
| [combat/](combat) | Hit shapes and damage | 18 |
| [doors/](doors) | Doors. Not yet: File 2's doors_f2.c holds one step of an enemy following its target (func_00678720), not door code, and stays here for now | 1 |
| [effects/](effects) | Smoke, sparks, blood and other effects | 106 |
| [enemies/](enemies) | One folder or file per enemy, and what they share | 2,055 |
| [game_flow/](game_flow) | Starting a game, changing rooms, event flags, record points, the results | 271 |
| [items/](items) | Items in the room and in the inventory | 229 |
| [not_sorted_yet/](not_sorted_yet) | Code whose place nobody has worked out yet | 794 |
| [other_characters/](other_characters) | Characters the computer plays | 185 |
| [partner_ai/](partner_ai) | The partners the computer plays offline: choosing a goal, walking, fighting, using items, talking | 280 |
| [player/](player) | The players' characters: moving, getting hurt, struggling free, pushing things | 1,309 |
| [rooms/](rooms) | Collision, room objects and lighting | 261 |
| [scripts/](scripts) | The scripts that run a room's events | 480 |
| [sound/](sound) | Sound effects | 39 |
| [talk/](talk) | Spoken lines and when they are said | 139 |
| [weapons/](weapons) | Weapons and ammunition: a character aiming, firing, firing again and putting the weapon away | 19 |

## Files here

### [motion_tables.c](motion_tables.c)

Made by `tools/signs.py`.
