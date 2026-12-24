# Menus

**You are in:** [start](../README.md) > [src](..) > **menus**

**This folder:** The screens you see: the title screen, character select, the inventory, map and files, the results.

Built into GAME.BIN, DEMO.BIN, SINGLE.BIN, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

See also:

- [src/online/lobby/menus](../online/lobby/menus): the online lobby's own menus and options
- [src/online/lobby/keyboard](../online/lobby/keyboard): the on-screen keyboard

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [character_select/](character_select) | Character select: the lookups behind the select screen and the record pages | 22 |
| [collection/](collection) | The Collection menu, its list screens and unlock flags | 237 |
| [in_game/](in_game) | The map screen's code and File 2's code entry, from GAME.BIN, not yet sorted by screen | 5 |
| [inventory_map_and_files/](inventory_map_and_files) | The file, map, message and inventory screens | 221 |
| [results/](results) | The results and stats screens, and the collected text pages (offline) | 20 |
| [title_screen/](title_screen) | The title screen, the menus before a game, the demos | 179 |

Made by `tools/signs.py`.
