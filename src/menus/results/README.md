# Results

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **results**

**This folder:** The results and stats screens, and the collected text pages (offline).

Built into SINGLE.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [offline_screens_f2.c](offline_screens_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `load_single_textures` | Loads the offline mode's textures (rescache 0x2600 on, kept at D_0024B518 + 0xC) from D_007F2650 |
| `init_single_work_and_textures` | Clears the offline mode's work and loads its images and textures |
| `run_single_screen_step` | Runs the step D_0024B518 asks for: 1 draw_single_stats_page_f2 or draw_single_results_screen_f2, 2 draw_results_note |
| `has_single_script` | Whether the offline script is loaded (its first word is not 0) |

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
| `draw_single_results_screen_f2` | Draws the results screen: as File 1's draw_single_results_screen, with the share's line by language, boxes under the facts for chapters 6-11 and the chapter's ... |
| `run_results_screen_f2` |  |
| `draw_single_stats_page_f2` | Draws the stats page (File 2's draw_single_stats_page): as File 1's, with the pictures one at a time, the headings and values by chapter, and the chapter's two ... |

### [sgltext.c](sgltext.c)

| Function | What it does |
|---|---|
| `load_result_texture_six_views` | Loads the screen's six pictures (result.tex) |
| `init_single_text_screen` | Sets the screen up: its work, pictures and the three message files |
| `draw_single_results_screen` | Draws the results screen: its pictures, the share of items found, the five items from the top one with the arrows, and the new facts |
| `get_results_chapter_line` | Line of chapter, decoded into the work's line buffer |
| `Centred` | The x that centres n characters (10 wide) on the 0x280 wide screen |
| `draw_results_note` | Draws the note shown, centred line by line |
| `get_results_note_text` | Note k (below NOTES), decoded into the work's buffer |
| `draw_single_sprites` | Draws n sprites with their pictures (D_0083A2A0), tinted color (opaque: the other blend); as GAME.BIN's func_005D1B20 |
| `draw_single_sprites_one_picture` | The same with one picture for all of them |
| `find_single_picture_index` | The index of id in D_00358F00; 999 when it is not there (as GAME.BIN's func_005D1FF0) |
| `get_single_cursor_frame` | The animated cursor: the next 32-pixel frame of picture 5 |

Made by `tools/signs.py`.
