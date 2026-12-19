# Guide to the game's parts

One section for each part of the game: what it does, where to start reading, the tables it reads, and what a modder can
change.

## Files, memory and saves (engine)

**What it does.** This part gets data into memory and keeps the player's progress:
- it reads files from the disc, or from the hard disk when the game is installed there;
- it loads the game's code overlays (GAME, NETWK, NETDNAS, NETHTTP and others) into fixed memory ranges;
- it hands out memory from the engine's heaps;
- it runs the memory card: the save screens, the card jobs behind them and what a save holds.

**Where to start.**

| To find | Open |
|---|---|
| How a file is read from the disc | `src/engine/files_and_disc/disc_files.c`, `flFileRead` |
| The AFS archives (ROMDATA.AFS, room archives, sound, movies) | `files_and_disc/archives.c` and `archive_files.c` |
| A room's, player's or NPC's models and textures (NBD files) | `files_and_disc/nbd_loading.c` |
| Code overlays | `files_and_disc/overlays.c`, `load_overlay` |
| The HDD install and the HDD check at boot | `files_and_disc/hdd_install.c` and `hdd_source.c` |
| Turning the console off safely | `files_and_disc/power_off.c` |
| Memory: copies, heaps, handles | `src/engine/memory/` (start with `system_heap.c`) |
| The save screens (load, save, automatic save) | `src/engine/memory_cards/save_screens.c` |
| Memory card jobs (check, load, save, format, delete) | `memory_cards/card_jobs.c`, the job table `mc_act_jmp` |
| What a save holds and how it is scrambled | `memory_cards/save_data.c` |
| The card messages, with what each says in English | `include/mcjob.h`, `enum CardMessage` |

**Tables it reads.** In the executable: the overlay file names and load addresses (`gOverlayPaths`, `gOverlayAddrs`), the
files the HDD install copies (`gHddInstallFiles`), the save layouts (`mc_file_tbl`), the memory card messages
(`gCardMessages`) and the HDD messages (`gHddStatusMessages`, `gHddInstallMessages`). On the disc: each file system's file
list (`0flist.dir` and the numbered `rNNN.dir`), the AFS archives, the NBD bundles and `CNICON.BIN` (the save icons).
File 2 loads its card texts from the disc.

**What a modder can change.**
- Without the PC port: file names and paths in the tables above, which files the HDD install copies, the save icons
  (CNICON.BIN) and the message texts.
- Needs the PC port: the save format, where saves go (a PC has no memory card), the HDD install (a PC reads files
  directly), overlay loading (a PC build links everything) and memory sizes.

**Not finished.** `python3 -I tools/todo.py --drafts memory_cards` (or `files_and_disc`, `models_and_animation`) lists
the functions here that still have only a draft, with what blocks them.

## The screen and the draw lists (engine/drawing)

**What it does.** Each frame the game builds a list of GS packets (sprites, triangles, state changes), puts it on a DMA
queue and sends it to the graphics chip; a v-blank handler flips to the finished frame buffer. Five covers can lie over the
picture: the full-screen fade, the area fade, the letterbox bars, the message backdrop and the level fade that room changes
use. The boot logos and the "now loading" picture use the same 2D sprite calls.

**Where to start.**

| To find | Open |
|---|---|
| Setting up the display and showing a frame | `src/engine/drawing/gs_setup.c`, `display.c` |
| The draw lists and what is sent each frame | `drawlist.c` |
| Queueing packets for the graphics chip | `dmaq.c`, `dma_packets.c` |
| Rectangles, sprites and triangles on the screen | `sprite2d.c` |
| The renderer's state commands (blend, depth, textures, lights) | `gfxstate.c`, with the names in `include/capcom/render_state.h` |
| The fades, the letterbox bars and the message backdrop | `fade.c` (its opening names the five covers) |
| The draw-callback pool for 3D parts | `pool.c` |
| The projection and viewport matrices | `projection.c` |
| The boot logos and the loading picture | `logo.c` |

**Tables it reads.** In the executable: the GS packet templates each sprite function copies (`gFlatRectPacket` and its
neighbours), the fade areas and colours (`gFadeAreas`, `gFadeColours`), the DMA channel registers (`gDmaChannelChcr`) and the
logo sprites. The screen is 640 by 448 (480 high for the fades' full area).

**What a modder can change.**
- Without the PC port: the fade colours and times, the letterbox bar heights, the logo pictures (demo_com.tex) and the
  screen offset.
- Needs the PC port: new draw primitives, anything about DMA and the GS packets, the display modes.

## The results screen and item requests (menus/results, offline_mode)

**What it does.** After a game in File 2 the results screen shows the stats page, the item pages and the notes the players
found. Its work is one record (`SglText`, the same one File 1 uses) in memory SINGLE.BIN sets up when the screen opens; the
screen's states advance in `run_results_screen_f2` and a render callback draws the page the state asks for. Separately, while
players share a room, another console's request for an item or a room object (reserve it, release it, count it up or down) is
answered by the item request handler, and another player's control message is wrapped and handed to the host sync.

**Where to start.**

| To find | Open |
|---|---|
| Opening the results screen, its work and its textures | `src/menus/results/offline_screens_f2.c`, `ResultsScreen_Init` |
| How the screen steps and when it ends | `src/menus/results/results_f2.c` (File 1: `results_f1.c`) |
| What an item request asks and how it is answered | `src/offline_mode/item_request_f2.c`, `include/offline_item_request.h` |
| A player's control message reaching the host | `src/offline_mode/aq09.c`, `include/control_message.h` |

**Tables it reads.** On the disc: `result.tex` (the screen's textures), `evelist.dat` (the chapters' lines) and `newfact.dat`
(the notes). In the executable: the paths of those three files (`gResultTexturePath`, `gChapterTextPath`, `gNotesPath`).

**What a modder can change.**
- Without the PC port: the three files' texts and pictures.
- Needs the PC port: how the work is laid out and how requests travel between consoles (a PC port has its own network).

## The lobby's menus: scroll bar, ranking list and start-up (online/lobby/menus)

**What it does.** The lobby's screens are built from small widget tasks. The scroll bar sizes itself by how many rows of a
list are shown at once and sits at the first row shown. The ranking list draws one widget for each line: the profile name,
the rank (1st, 2nd, 3rd, then a number, or OUT OF RANKING), the character and either the points or the time. File 2 also has
a short start-up step that waits 30 frames (a second) and then starts the online side, and a loader for the online screens'
pictures (netwk.tex).

**Where to start.**

| To find | Open |
|---|---|
| The scroll bar | `src/online/lobby/menus/scroll_bar_f1.c`, `Lobby_RunScrollBar` (File 2: `option_screen_f2.c`) |
| One line of the ranking list | `ranking_line_f1.c`, `Lobby_RunRankingLine`; the types are in `include/netwk_ranking.h` |
| The account screen's waiting state | `mail_wait_f1.c` (a draft; File 2's copy is in `accounts_and_records/online_results_and_rankings_small.c`) |
| The wait before the online side starts (File 2) | `title_wait_f2.c`, then `boottask_f2.c` |
| The online screens' pictures (File 2) | `netwk_textures_f2.c` |
| The lobby's music (File 2) | `lobby_music_f2.c` |

**Tables it reads.** In the executable: the ranking text formats (`gRankFormat1st` and the others, `gPointsFormat`,
`gTimeFormat`) and the lines' positions (`gRankLineY`). On the disc: `data\rom\netwk\netwk.tex`.

**What a modder can change.**
- Without the PC port: the ranking texts, the lines' positions and the pictures in netwk.tex.
- Needs the PC port: the scroll bar's size and everything about the widgets and the idle time-out (18,000 frames).

## Hit shapes, pushing actors apart and the push wall (game/combat/hit_shapes)

**What it does.** Every frame, each character, partner, NPC and enemy registers itself in a list of at most 32 (a kind: 1
character or NPC, 2 enemy; and a mask of the kinds it checks itself against). `update_all_hit_shapes` (the lead will
rename it update_all_hit_shapes) then does four things: it builds each actor's hit
shape (a sphere or a capsule, from its shadow definition and bones), keeps the shape for the shadow code, finds the actors
whose shapes overlap and pushes the lighter one away (weights: human players 10, partners 2 to 9, NPC 30 in File 1 and 90 in
File 2, enemies by type), and finally runs the push wall. The push wall is one wall that Queen Leech sets while it is in the
room: it keeps players whose y is below -870 at least 200 units in front of the leech.

**Where to start.**

| To find | Open |
|---|---|
| The four steps each frame, the weights, the overlap loop | `src/game/combat/hit_shapes/actor_pushing.c` |
| Building the sphere or capsule from a shadow definition | `hit_shape_building.c`, `build_hit_shape` |
| The overlap tests (sphere, capsule) and the push-out maths | `overlap_tests.c` |
| The push wall | `push_walls.c`; the types are in `include/hit_shapes.h` |

**What a modder can change.** Without the PC port: the weights (the tables at `gPartnerWeights`, `gEnemyWeightsOffline` and
`gEnemyWeightsOnline`) and the shadow definitions (sizes and bones) in the actors' data. Needs the PC port: the kinds, the
limit of 32 and the push wall's numbers.

## The web browser's page loading and drawing (online/lobby/web_pages)

**What it does.** The lobby's browser shows the portal's pages. Each frame it runs one step. While a page loads, a
"wait for the page" step (`Browser_WaitForPage`) asks what has arrived: it shows the network error dialog when the request
failed, retries the page's route, lets the player cancel the load when the page allows it (the `<GAME-STYLE>` CANCEL
keyword), or goes on to the parse step (`BsBody03_PrsSrc`), which runs the HTML parser a step a frame. Both steps call
`MoveAndTransSet`, which queues the draw layers: background picture, page objects, scroll bars and title, tool menu,
soft keyboard, then the dialog box and the pointer. The dialog box object also draws the pulsing loading mark. An error
code the portal answers with becomes an error page (`Portal_ShowErrorPage`). `Page_New` empties the page before a new one
loads. In File 2, `Message_StripTags` cleans formatting tags out of a message's text.

**Where to start.**

| To find | Open |
|---|---|
| Waiting for the page, reading it | `web_pages/browser_steps/waiting_for_the_page.c` |
| Emptying the page | `browser_steps/clearing_the_page.c` |
| The draw layers each frame | `drawing/queueing_the_passes.c` |
| Dialog box, status bar, scroll bars | `drawing/windows_and_scroll_bars.c`; the object and state names are in `include/capcom/browser.h` |
| One line of text | `drawing/one_line_of_text.c` |
| The sign-in error page | `dialogs/signin_error.c` |
| The tag parser's text hand-off | `page_layout/text_before_a_tag.c`; the work is `include/tag_parser.h` |
| The picture heap | `pictures/image_heap.c` |

**What a modder can change.** Without the PC port: the texts of the pages and messages, and the 15 error codes the portal can answer with.
Needs the PC port: the order of the draw layers, the browser's states and the cancel rule.

## Typing Japanese on the lobby keyboard (online/lobby/japanese_typing)

**What it does.** The lobby's on-screen keyboard (and the USB keyboard) lets the player type kana and turn it into kanji.
The convert key runs `cmd_henkan`: it hands the typed kana to ACCESS's ASK engine (libraries/access/ask_kana_kanji), which returns
the candidates for the first clause (a word or phrase of the sentence). `get_kouho_suu` counts them and
`load_first_page_of_choices` fills the window's three candidate lines; the space bar, Shift and the arrow keys then step
through the candidates (`cmd_next_kouho`, `cmd_prev_kouho`, with `load_page_of_choices` turning the page) and between
clauses (`cmd_next_bun`, `cmd_prev_bun`). The no-conversion key (`cmd_muhenkan`) goes back to plain hiragana. On a symbol
board the same lists hold symbols from a table instead (`kbd_yn_kigou_kakutei` settles the chosen symbol). `handle_convert_key` is
what the convert key itself does (the space key and the soft keyboard's convert command call it).

**Where it starts.** `sk_conv_init` runs when the keyboard opens (keyboard/f_sk.c); the keys are in keyboard/f_hk_2.c and
keyboard/usb_keys.c. All of the keyboard's state is one struct, `SoftKeyboard` (include/keyboard.h), whose members sit 4
bytes further on in File 2; use the member names, never offsets.

**Names.** Capcom's romanised Japanese: henkan = convert, muhenkan = no conversion, kouho = candidate, kigou = symbol,
kakutei = settle, bun (bunsetu) = clause, zenkaku = full-width. Two names that said the wrong thing were changed: `load_page_of_choices` and
`load_first_page_of_choices` (were `Set_KouhoTableSub` and `Set_KouhoTable`). The convert key's own function is
`handle_convert_key` (Monster Hunter's name for it is `sk_henkan_sub`).

**What a modder can change.** The symbols to pick from (the table `yn_kigou_tbl`); nothing here needs the PC port. What is
not yet known: the text a symbol board starts with, and why the symbol board has 35 symbols for first names and 31 elsewhere
(unknowns.tsv).
