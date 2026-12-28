# Handoff: start here

This page is the starting point for whoever takes the project over. It says what the project is for, how progress is
counted, where each game stands and what is left. Three other pages go deeper:

- [FILE2_HANDOFF.md](FILE2_HANDOFF.md): File 2's lobby and gameplay on the US and PAL discs
- [FILE1_HANDOFF.md](FILE1_HANDOFF.md): File 1's lobby and gameplay on the US and PAL discs
- [JP_DATA_LINKING_HANDOFF.md](JP_DATA_LINKING_HANDOFF.md): building the Japanese games' data from C

## The goal

1. Both Japanese games rebuild byte for byte from C, code and data. Both code and data are now 100.00% linked.
2. Every US and PAL function matches, on all five discs.
3. The US and PAL programs link from C and their data matches too. This has not been started.

The [data and function counts](#where-each-game-stands) below and on ByteMatch measure how close that is.

## Rules that were decided

Zach decided these on 27 December 2026. Do not change them without asking him.

- **DNAS stays out.** Sony's online disc check (`netdnas`, `insdnas`) is not decompiled and no report counts it.
- **Everything else stays in the totals**, including the VU1 microcode and zero padding. The VU1 microcode may be
  committed as readable, commented source. That exception covers this microcode only ([LEGAL.md](LEGAL.md)).
- **Twins stay uncounted.** When the same code fits two or more places on a US or PAL disc, neither place counts by
  the code alone. A function under 32 bytes is not placed by what it calls.
- **Never commit game data or disassembly.** `tools/firewall.py` catches the obvious cases only.

[BYTEMATCH.md](BYTEMATCH.md) has the full counting rules.

## Where each game stands

Both Japanese games are 100.00% linked in code, functions and data: all 19 programs rebuild identical to the discs.
File 1 (`SLPM_654.28`) links all `965,120 / 965,120` data bytes (`822,977` C unit bytes, `16,963` `cross_program` bytes,
`66,432` VU1 microprogram bytes, `51,757` linker alignment bytes and `6,991` verified unreferenced `unused_data` bytes).
File 2 (`SLPM_656.92`) links all `1,028,224 / 1,028,224` data bytes (`895,018` C unit bytes, `10,477` `cross_program`
bytes, `66,432` VU1 microprogram bytes, `50,340` linker alignment bytes and `5,957` verified unreferenced `unused_data`
bytes). See [JP_DATA_LINKING_HANDOFF.md](JP_DATA_LINKING_HANDOFF.md).

All five US and PAL discs are freshly recounted and staged in [PROGRESS.md](../PROGRESS.md) (`14,253 / 14,613` = `97.5%`
on US File 1 v1.01, `14,255 / 14,623` = `97.5%` on US File 1 v2.00, `9,689 / 9,880` = `98.1%` on PAL File 1,
`15,007 / 15,664` = `95.8%` on US File 2 and `14,079 / 15,293` = `92.1%` on PAL File 2), with zero lost functions across
all five discs.

## What is left in the smaller programs

The smaller programs are `demo` (title, options, collection), `submain` (helpers), `single` (offline mode), `netaq`
(in-game network) and `nethttp` (secure web). Nearly every open function in them now fits. These do not. "Off by" counts
instructions that differ once the addresses are ignored.

| Function | Where | State |
|---|---|---|
| `func_00563450` in `src/menus/collection/lists_f2.c` | `demo`: US File 2 0x5AE4F0, PAL File 2 0x5CC900 | Registers only: off by 36 and 25 at best, with different forms best on each disc |
| `func_005548E0` in `src/menus/collection/` | `demo`: US File 2 0x59ECA0, PAL File 2 0x5BE540 | Registers only. The disc sets `white` to -1 again in both branches |
| `func_005627B0` | `demo`: PAL File 2 0x5CBB30 | Registers only |
| `Shop_ApplyAndLeave` | `demo`: PAL File 2 0x5B7580 | Off by 6 at best |
| `CollectionPicture_ZoomAboutCentre` | `demo`: PAL File 2 0x5AE480 | Off by 5 at best |
| `MovieSubtitles_Tick` | `demo`: US File 2 0x599550 | Off by 10. The PAL version matches |
| `run_select_state_machine` in `src/menus/title_screen/title.c` | `demo`: PAL File 1 0x53B6D0, US File 1 v2.00 0x582230 | PAL: right size, 143 registers. US v2.00: 124 bytes too long |
| ten more select and title functions | `demo`: US File 1 v2.00 0x586690, 0x5857E0, 0x586070, 0x583E40, 0x5744C0, 0x5847F0, 0x57F240, 0x581590, 0x57FCE0, 0x571190 | Not matched |
| `choose_weighted_admitted_room_node` | `single`: PAL File 2 0x7E3140 | Three stack slots are in another order |
| `build_movie_sprite_packet` in `src/engine/movies/movie.c` | `submain`: PAL File 2 0x3ABB80 | Not matched |
| `func_00347D60` in `src/engine/drawing/ingame.c` | `submain`: PAL File 2 0x3B5F90 | Not matched |
| `Character_QueueHeldItemParts` | `submain`: all five discs (US File 1 0x373F40, PAL File 1 0x334F40, US File 2 0x3906B0) | Not matched |
| Sony's libhttp alarm handler, 120 bytes | `nethttp`: US File 1 0x6E5C58, US File 2 0x6F2C58, PAL File 2 0x11C5C58 | Looks like a twin of its neighbour. Not confirmed |

`Collection_RunTask` fits US File 2's `demo` at 0x58E420, but may not count yet. That disc keeps second copies of two
constants (`D_00249198` at 0x5B73C8 and 0x5B7C80, `D_002491EC` at 0x5B73C0 and 0x5B7C78), and one name cannot have two
addresses.

In the main program:

| Function | State |
|---|---|
| `SnapOptions_Size` (`regional/network/snap_options.c`), four discs | Off by 3: the disc loads the count, doubles it, then loads it again. ee-gcc folds every form tried into one load first |
| `App_OnList`, `App_OnPlayers` (`regional/network/app_client_f2.c`), US and PAL File 2 | `App_OnList` is off by 15. The disc stores `gAppServer.stopped = 1` before it loads anything from `gAppPlayers` |
| `UsGame_ReadSettings2` (`regional/online/lobby_us_f1.c`), US and PAL File 2 | Listed, not matched |
| `_extensionAndUserData`, PAL File 1 | Left for the change to `tools/us_gameplay.py` described in File 1's page |

`UsLobby_OnRoomEntry`, `UsLobby_OnLobbyList`, `UsLobby_OnGameList` and `UsLobby_OnPlayerLeft` belong to File 1's page.

The eleven functions that had dropped out before the recount are all restored across all five regional discs
([JP_DATA_LINKING_HANDOFF.md](JP_DATA_LINKING_HANDOFF.md)).

Two questions were left open:

- On both US File 1 discs, `spawn_linked_effects_72_73_74` and `tick_upward_falling_pose_work`
  (`src/game/not_sorted_yet/not_sorted_yet_12.c`) use one name, `D_00239D7C`, for two addresses. It works on PAL. On US,
  `tools/us_gameplay.py` picks one setting for the whole file and keeps the plain one. This was not tested further.
- PAL File 1's game code inside the main program (0x1BEE80 to 0x1C4700) may recur in PAL File 2's main program. Nobody
  has checked.

## How the last register differences usually fall

- **Give each part of a function its own variable.** The compiler colours registers by how long a value lives, not by
  the order of declarations. Splitting one reused variable, or reusing one for a value that dies early, solved most
  "registers only" cases. `App_ReadText` fell this way: `sum` also holds the first number that is read.
- **Name the address of a struct member** (`s16 *px = &part.x;`) when the original keeps it in a register.
- **PAL File 2 was built with `mwcps2-3.0b52-030722`.** It keeps `*p++` as separate steps where the Japanese build folds
  them. Put the stepping form under `#ifdef VERSION_F2_PAL`.
- **Empty delay slots before a `switch`** come from a `return;` in its last case.
- **Repeat a cast at each use.** `(u16)length` in the test and in the call is not the same as narrowing once.

## Checker changes that were measured and not applied

Three changes to `tools/region_objects.py` were each run alone on all five discs. None lost a function. None is in the
code, because each changes what counts. **Zach decides.**

**1. Entry points.** Also accept as a function start an address that only a table in the program's data points at, when
it is 16-byte aligned and follows the end of another function. It adds 5 functions on each US disc and 4 on PAL File 2. The others in
the table fit several places, so they stay uncounted, and `BsPosterQuit` is under 32 bytes. Each of the counted ones is
referred to by one word in a data table of the lobby program.

| Function | US File 1 v1.01 | US File 1 v2.00 | PAL File 1 | US File 2 | PAL File 2 |
|---|---|---|---|---|---|
| `BsPosterInit` in `page_poster.c` | 0x58BFF0 | 0x58BFF0 |  | 0x5A5480 | 0x5C88F0 |
| `BsPosterMain` in `page_poster.c` | 0x58C040 (fits elsewhere) | 0x58C040 (fits elsewhere) |  | 0x5A54D0 (fits elsewhere) | 0x5C8940 (fits elsewhere) |
| `BsPoster00_PostData0` in `page_poster.c` | 0x58C070 | 0x58C070 |  | 0x5A5500 | 0x5C8970 |
| `BsPosterQuit` in `page_poster.c` | 0x58C300 | 0x58C300 |  |  |  |
| `func_005619A0` in `page_poster.c` | 0x58C310 (fits elsewhere) | 0x58C310 (fits elsewhere) |  | 0x5A57C0 (fits elsewhere) | 0x5C8C30 (fits elsewhere) |
| `func_005619D0` in `page_poster.c` | 0x58C340 | 0x58C340 |  | 0x5A57F0 | 0x5C8C60 |
| `func_00561A20` in `page_poster.c` | 0x58C3A0 | 0x58C3A0 |  | 0x5A5850 | 0x5C8CC0 |
| `Page_RequestStep` in `page_steps.c` | 0x58CD20 | 0x58CD20 |  | 0x5A61D0 |  |

**2. Regional names.** Also try the functions that only the US or PAL compile of a file has when the file keeps its
Japanese layout. It changes nothing on any disc.

**3. Shared text strings.** Accept a text string that several functions of a file share when its contents match and a
second function uses it. The patch is `literal.patch` on the branch `handoff-scratch-tools`.

| Function | US File 1 v1.01 | US File 1 v2.00 | PAL File 1 | US File 2 | PAL File 2 |
|---|---|---|---|---|---|
| `load_demo_shared_textures` in `bootinit.c` | 0x1D1860 | 0x1D2170 | 0x1BC4B0 |  |  |
| `load_demo_common_textures` in `bootinit.c` | 0x1D19A0 | 0x1D22B0 | 0x1BC5B0 |  |  |
| `Character_DrawBlobShadow` in `ingame.c` | 0x373380 | 0x373380 | 0x334380 | 0x38FAF0 | 0x3B1310 |
| `func_0054D8D0` in `collection_f1.c` | 0x574CA0 | 0x574DD0 |  |  |  |
| `func_0054F660` in `collection_f1.c` | 0x576A40 | 0x576B70 |  |  |  |
| `build_single_play_record_page` in `collection_f1.c` | 0x579110 (fits elsewhere) | 0x579240 (fits elsewhere) |  |  |  |
| `DispSoftkeyboard` in `f_sk_d.c` | 0x581D70 | 0x581D70 |  |  |  |
| `pick_partner_item_for_request` in `helping_the_player_f2.c` |  |  |  | 0x829ED0 | 0x7F5810 |
| `func_00546870` in `collection_f2.c` |  |  |  | 0x590CF0 |  |
| `func_00549650` in `objmot_f2.c` |  |  |  | 0x593C40 | 0x5B3040 |
| `func_00561230` in `lists_f2.c` |  |  |  | 0x5AC050 | 0x5CA410 |
| `Page_Navigate` in `back_forward_and_reload.c` |  |  |  | 0x5AC740 |  |
| `func_0054FAD0` in `title_f2.c` |  |  |  |  | 0x5B96D0 (fits elsewhere) |
| `run_attract_movies` in `title.c` |  |  |  |  | 0x5B9700 |
| `func_0054FE60` in `title.c` |  |  |  |  | 0x5B9AA0 |

"(fits elsewhere)" means the same code fits another place on that disc, so the function would stay uncounted. These were
measured on `cfffd9d0`. Work that landed later may already count some of them.

## Running the checks

Without a disc:

```sh
python3 -I tools/checks.py
python3 -I tests/test_bytematch.py
python3 -I tools/bytematch.py ci
```

**`tools/checks.py` failed on `main` before this handoff.** At `cfffd9d0`, `ratchet.py` and `game_lines.py` refuse and the
other four pass. The ratchet mostly objects to data tables that came in with the Japanese data work: declarations inside
`.c` files, names like `D_005F28E8` and lines over 120 characters, for example in
`src/online/lobby/web_pages/reading_html/parser.c`. `game_lines.py` reports 92 functions with no comment, 103 without its
line and 32 with the wrong one, in 114 files. GitHub's `ci` job runs only the firewall and compiles the scripts, so a green
tick there does not mean `checks.py` passes. The code still builds identically. Run `game_lines.py --mark` and tidy the
declarations in a commit of their own, then rebuild all 19 programs.

`tools/bugs.py --write` has to run after any change that moves lines in `src/`. `tools/format.py --check` was not run,
because clang-format 22 is not installed on this PC.

## Rebuilding and recounting

You need the discs' files under `orig/`, WSL and the setup in the [README](../README.md). Run these in order. The third
step must report all 19 programs identical before you go on. The whole run takes most of an hour.

```sh
rm -rf asm
python3 configure.py f1 f2
python3 tools/bytematch.py build
python3 tools/bytematch.py stage
python3 -I tools/bytematch.py ci
python3 -I tools/region_objects.py
python3 -I tools/us_gameplay.py --all-regions
python3 -I tools/region_only.py
python3 -I tools/region_progress.py --stage-us --stage-pal
python3 -I tools/region_progress.py --verify
```

- Any edit under `src/`, `include/` or to these tools makes the US and PAL results stale. ByteMatch then keeps the old
  US and PAL numbers, and GitHub shows a warning, not a failure. Recount before a push that should move the numbers.
- Compare the names in `config/progress/` before and after. A total can rise while a function is lost.
- `build.py` must keep calling `name_table_references` right after `name_gnu_rodata`. Without it, US and PAL lose 400 to
  530 GCC library functions per disc.
- When two branches conflict in `config/progress/`, take either side and recount. In `config/regional/*.csv`, keep the rows
  of both sides. A name may appear once per list.

## Adding a function only the US or PAL disc has

Put its C under `regional/` and add rows to `config/regional/<disc>.csv`: one for the function, one for each `.rodata`
section it uses, and one label for every name it refers to. The top of `tools/region_only.py` explains the format, and the
tool prints the first address that differs.

The scripts used for the near misses are on the branch `handoff-scratch-tools`, in `tools/dev/regional_try/`. They are
unpolished. Its README says what each one does.

## What to do next

1. Land File 1's and File 2's remaining US and PAL lobby and gameplay work (their own pages).
2. Try the near misses above, closest first.
3. Link the US and PAL programs from C and match their data.
