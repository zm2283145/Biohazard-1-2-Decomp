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

### [game_small_layouts_f1.c](game_small_layouts_f1.c)

**File 1 only.**

### [game_small_layouts_f2.c](game_small_layouts_f2.c)

**File 2 only.**

### [game_small_tables_f1.c](game_small_tables_f1.c)

**File 1 only.**

### [game_small_tables_f2.c](game_small_tables_f2.c)

**File 2 only.**

### [game_table_data_f1.c](game_table_data_f1.c)

**File 1 only.**

### [game_table_data_f2.c](game_table_data_f2.c)

**File 2 only.**

### [glyph_menus_f2.c](glyph_menus_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `update_three_digit_menu_glyphs` | Writes the mark (selected or not) and the glyph of the digit into each of the three entries of the menu's table |
| `update_code_menu_glyphs` | Writes the mark (selected or not) and the glyph of the digit into each of the four entries of the code menu's table |

### [hud_param_tables_f1.c](hud_param_tables_f1.c)

**File 1 only.**

### [hud_param_tables_f2.c](hud_param_tables_f2.c)

**File 2 only.**

### [item_name_tables_f1.c](item_name_tables_f1.c)

**File 1 only.**

### [item_name_tables_f2.c](item_name_tables_f2.c)

**File 2 only.**

### [message_demo_streams.c](message_demo_streams.c)

| Function | What it does |
|---|---|
| `prepare_message_demo_stream` | Starts the demo stream of the message that plays: builds its key from the message numbers and speaker, finds the stream's file name and prepares channel 1 to ... |
| `find_demo_stream_name` | Returns the file name of the demo stream for a message key in the current scenario (NULL when there is none) |
| `select_demo_streams_for_messages` | Selects the demo stream of every message in the game's message list on one stream channel (1 in File 1, 0 in File 2), then restarts the channel and pauses it ... |

### [message_demo_streams_port_f2.c](message_demo_streams_port_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `prepare_message_demo_stream` |  |
| `find_demo_stream_name` |  |
| `select_demo_streams_for_messages` |  |
| `Msg_FindDemoStreamIndex` | Which demo stream of this scenario belongs to a message key (its first five letters count): its place in the list, or -1 when there is none |

### [npc_item_tables_f1.c](npc_item_tables_f1.c)

**File 1 only.**

### [npc_item_tables_f2.c](npc_item_tables_f2.c)

**File 2 only.**

### [sprite_tables.c](sprite_tables.c)

Made by `tools/signs.py`.
