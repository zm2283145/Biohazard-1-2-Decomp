# In game

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **in game**

**This folder:** The map screen's code and File 2's code entry, from GAME.BIN, not yet sorted by screen.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [game_const_tables_f1.c](game_const_tables_f1.c)

**File 1 only.**

### [game_const_tables_f2.c](game_const_tables_f2.c)

**File 2 only.**

### [game_extra_tables_f1.c](game_extra_tables_f1.c)

**File 1 only.**

### [game_extra_tables_f2.c](game_extra_tables_f2.c)

**File 2 only.**

### [game_ptr_tables_f1.c](game_ptr_tables_f1.c)

**File 1 only.**

### [game_ptr_tables_f2.c](game_ptr_tables_f2.c)

**File 2 only.**

### [game_table_data_f1.c](game_table_data_f1.c)

**File 1 only.**

### [game_table_data_f2.c](game_table_data_f2.c)

**File 2 only.**

### [hud_param_tables_f1.c](hud_param_tables_f1.c)

**File 1 only.**

### [hud_param_tables_f2.c](hud_param_tables_f2.c)

**File 2 only.**

### [item_name_tables_f1.c](item_name_tables_f1.c)

**File 1 only.**

### [item_name_tables_f2.c](item_name_tables_f2.c)

**File 2 only.**

### [menus_f2.c](menus_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006E6A20` | Builds the three entries of a menu table: a mark that shows the selected one and a glyph for each |
| `func_00711910` | Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit |

### [npc_item_tables_f1.c](npc_item_tables_f1.c)

**File 1 only.**

### [npc_item_tables_f2.c](npc_item_tables_f2.c)

**File 2 only.**

### [screens.c](screens.c)

Menu screens: files, item messages, map; also music loading.

| Function | What it does |
|---|---|
| `prepare_current_scene_adx_stream_from_scenario_name_table_candidate` | Looks up the current scene's music file name and starts preparing its stream |
| `lookup_scene_adx_basename_by_scenario` | The demo stream for key in this room (NULL: none) |

### [sprite_tables.c](sprite_tables.c)

Made by `tools/signs.py`.
