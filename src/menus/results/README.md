# Results

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **results**

**This folder:** The results and stats screens, and the collected text pages (offline).

Built into SINGLE.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [item_list_bars_f1.c](item_list_bars_f1.c)

**File 1 only.**

### [item_list_bars_f2.c](item_list_bars_f2.c)

**File 2 only.**

### [offline_screens_f2.c](offline_screens_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ResultsScreen_LoadTextures` | Loads the results screen's textures from result.tex (gResultTexturePath): each one is unpacked and put in the rescache from TEXTURE_FIRST_ID on, and its handle ... |
| `ResultsScreen_Init` | Opens the results screen: clears its work, loads the chapters' lines and the notes (two message files, the notes straight after the lines) and the textures, ... |
| `ResultsScreen_Draw` | The render callback of the results screen: draws what the work's state asks for |
| `has_single_script` | Whether the first word of D_008534C0 is not 0 |

### [results_f1.c](results_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_single_stats_page` | Draws the stats page: its pictures, the six headings and two more by whether they are on, and nine values |
| `run_results_screen` |  |

### [results_f2.c](results_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_single_item_list_page_f2` | Draws the results screen: as File 1's draw_single_item_list_page, with the share's line by language, boxes under the facts for chapters 6-11 and the chapter's ... |
| `run_results_screen_f2` | Runs one frame of the results screen after a game (File 2's run_results_screen; the render callback ResultsScreen_Draw draws it) |
| `draw_single_stats_page_f2` | Draws the stats page (File 2's draw_single_stats_page): as File 1's, with the pictures one at a time, the headings and values by chapter, and the chapter's two ... |

### [results_sprites.c](results_sprites.c)

### [sgltext.c](sgltext.c)

| Function | What it does |
|---|---|
| `load_result_texture_six_views` | Loads the screen's six pictures (result.tex) |
| `init_single_text_screen` | Sets the screen up: its work, pictures and the three message files |
| `draw_single_item_list_page` | Draws the results screen: its pictures, the share of items found, the five items from the top one with the arrows, and the new facts |
| `get_results_chapter_line` | Line of chapter, decoded into the work's line buffer |
| `Centred` | The x that centres n characters (10 wide) on the 0x280 wide screen |
| `draw_results_note` | Draws the note shown, centred line by line |
| `get_results_note_text` | Note k (below NOTES), decoded into the work's buffer |
| `draw_single_sprites` | Draws n sprites with their pictures (D_0083A2A0), tinted color (opaque: the other blend); as GAME.BIN's ScreenSprites_Draw |
| `draw_single_sprites_one_picture` | The same with one picture for all of them |
| `find_single_picture_index` | The index of id in D_00358F00; 999 when it is not there (as GAME.BIN's NpcRecord_FindIndex) |
| `draw_animated_cursor` | The animated cursor: the next 32-pixel frame of picture 5 |

Made by `tools/signs.py`.
