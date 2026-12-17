# Movies

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **movies**

**This folder:** Playing the movies (CRI Sofdec).

Built into SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [movie.c](movie.c)

| Function | What it does |
|---|---|
| `func_003479A0` |  |
| `func_00347950` | Frees the movies' GS memory |
| `func_003478F0` | GS memory for a full-width 448-line picture |
| `func_00348DA0` | Drops the textures cached in GS memory |
| `alloc_movie_gs_memory` | GS memory for a w x h movie |
| `release_movie_gs_memory` | Frees the movies' GS memory when it is held (File 2 first waits for the DMA); with D_00306590.unk0 set it takes the full-width picture memory again |
| `build_movie_upload_packet` | The upload packet: a w x h picture of psm to dbp, as 16x16 IMAGE transfers of 0x40 quadwords each, column by column (their source addresses are filled in per ... |
| `point_movie_upload_at_frame` | Points the upload packet's macroblock transfers at a frame |
| `rebuild_movie_packets` | (Re)builds the packets for the current picture size |
| `upload_and_draw_movie_frame` | Uploads frame (unless it's 0, or justDraw) and draws the picture |
| `draw_movie_frame` | Uploads movie frame `frame` and draws it at w x h, rebuilding the movie's packets first when the size changed |
| `redraw_movie_frame` | The same, but draws the last picture again without uploading a frame |
| `get_movie_player_memory` | The player's memory for movie kind D_003065CC |
| `create_movie_player` | Creates the player for movies up to w x h |
| `func_00349D00` |  |
| `func_003418C0` | The AFS file id of this room's message movie name (-1: none; room 6: 0) |
| `func_00349AF0` | Queue the continue movie |
| `func_00349B40` |  |
| `func_00349DE0` | Stops the movie (it ends at its end) |
| `func_00349E20` | Stops and destroys the player |
| `show_next_movie_frame` | Every frame while a movie plays: show its next frame |
| `func_0034A290` | 2 when no movie is playing, else its Sofdec state |
| `func_0034A2F0` | A movie is loaded and running |
| `func_0034A7E0` | The title movie (D_003065CD picks the language): part 1, then part 2 five times, without looping |
| `func_0034A970` | The menu background: part 2 of the title movie, looping |
| `func_0034A320` | Stops the movie, the streams and the DMA |
| `func_0034A380` |  |
| `func_0034A3D0` | The select screen's background movie, looping |
| `func_0034AA60` | The small movie (256 x 224), looping AFS file 5 of archive 2 |
| `func_0034AAE0` |  |
| `func_0034AB10` | The options screen's movie (small), looping |
| `func_0034ABE0` | Stops the movie player |
| `func_0034ABF0` | A 512 x 128 movie, looping AFS file fid of archive 2 |
| `func_0034AE10` | As create_movie_player with a fixed 3 Mbps player held (unk91) at the start; -1 when it can't be made |
| `func_0034AFB0` | An attract-mode movie |
| `func_0034A480` | Plays the opening movie once: full size (D_0035BB58), or with english the 0x140-high one (D_0035BB68) |
| `start_movie_once` | Starts the movie D_0035BB78 once (not while slot 0xE runs) |
| `start_continue_movie` | The same with D_0035BA50 ("PS2continue.sfd") |
| `write_movie_frame_to_texture` | Writes a frame into texture h (1 up) and drops it from VRAM |

Drafts that do not match the game yet: `GsXyz`, `build_movie_sprite_packet`.

### [movie_f2.c](movie_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `play_game_over_movie` | Plays the game-over movie (PS2youdead.sfd) once, full screen, with its sound (Died.adx) |
| `play_continue_movie` | Plays the continue movie (PS2continue.sfd) once, with its sound (continue.adx) |
| `play_survivor_movie` | Plays the survivor movie (PS2ys.sfd) once, full size, with its sound (Survive.adx) |
| `func_0034E310` | As File 1's func_0034AB10, without looping |
| `play_title_movie` | Starts the title movie: PS2title1_jpn.sfd, then PS2title2_jpn.sfd five times, without looping |
| `play_ending_movie` | Plays an ending movie once, full size: n picks PS2end02NN.sfd by number (9 after D_0024B044 is set), 0 the default PS2ending.sfd |

Drafts that do not match the game yet: `IsOnline`, `func_0034D220`.

### [room_movie_tables_f1.c](room_movie_tables_f1.c)

**File 1 only.**

### [room_movie_tables_f2.c](room_movie_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
