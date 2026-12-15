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
