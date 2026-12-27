# What's in the executables

Facts about the Japanese discs, from `tools/survey.py` and splat (2026-10-11). Function counts here are
from that first pass; current counts are in PROGRESS.md.

## Main executable + Metrowerks overlays

The boot ELF is small: crt0, the engine core, the Sony SDK and CRI middleware. Most of the game sits in
**overlays** in Metrowerks' `MWo3` format, which the main program loads from disc into fixed slots. Each
overlay file is a 0x40-byte header (magic `MWo3`, id, load address, .text/.data/.bss sizes, static-init range,
name), then .text and .data, loaded verbatim at the load address. The ELF lists every slot as an empty
`PT_LOAD` (file size 0).

| Target | File 1 file | id | Load | Functions | File 2 file | id | Load | Functions | F2 bytes also in F1 |
|---|---|---|---|---|---|---|---|---|---|
| main | `SLPM_654.28` | - | 0x100000 | 5,357 | `SLPM_656.92` | - | 0x100000 | 5,447 | 88.8% |
| submain | `PROG/SUBMAIN.BIN` | 1 | 0x340000 | 190 | `BIN/0.DAT` | 1 | 0x343000 | 191 | 54.6% |
| demo | `PROG/DEMO.BIN` | 2 | 0x540000 | 172 | `BIN/1.DAT` | 2 | 0x543000 | 312 | 10.0% |
| game | `PROG/GAME.BIN` | 3 | 0x540000 | 4,412 | `BIN/2.DAT` | 3 | 0x543000 | 5,098 | 31.1% |
| netwk | `PROG/NETWK.BIN` | 4 | 0x540000 | 2,381 | `BIN/3.DAT` | 4 | 0x543000 | 2,391 | 61.5% |
| netdnas | `PROG/NETDNAS.BIN` | 5 | 0x6c0000 | 30 | `BIN/4.DAT` | 5 | 0x6af000 | 34 | 2.3% |
| nethttp | `PROG/NETHTTP.BIN` | 6 | 0x6c0000 | 1,549 | `BIN/5.DAT` | 6 | 0x6af000 | 1,549 | 100% |
| insdnas | - | | | | `BIN/6.DAT` | 7 | 0x6af000 | 9 | - |
| single | `PROG/SINGLE.BIN` | 8 | 0x820000 | 328 | `BIN/8.DAT` | 9 | 0x7d2000 | 347 | 49.9% |
| netaq | `PROG/NETAQ.BIN` | 9 | 0x820000 | 68 | `BIN/9.DAT` | 10 | 0x7d2000 | 72 | 35.5% |
| **total** | | | | **14,487** | | | | **15,450** | **~49%** |

"F2 bytes also in F1" = share of File 2's code whose function has an identical instruction sequence in File 1
(addresses masked), from `tools/xmatch.py`. Those functions are decompiled once and built for both games.
`nethttp` is the same library in both; `netdnas` is Sony's DNAS code (few, very large, obfuscated functions).

Names come from the overlay headers. Guesses to confirm: `submain` (front end/menus), `game` (scenario
gameplay), `netwk` (online lobby + game-session code: the Obsrv-critical one), `nethttp` (HTTP/TLS client for
the KDDI login pages), `netdnas`/`insdnas` (DNAS authentication/installation), `single` and `netaq` (offline
mode and network setup helpers).

## Main ELF layout

| | File 1 | File 2 |
|---|---|---|
| Entry | 0x100008 | 0x100008 |
| `$gp` (set by crt0 via `move $gp, $a0`) | 0x241c70 | 0x2510f0 |
| EE code | 0x100000 - 0x1d9b00 | 0x100000 - 0x1ddb80 |
| VU microcode, EE kernel-patch code, data | 0x1d9b00 - 0x23ba00 | 0x1ddb80 - 0x24ac00 |
| .bss | 0x23ba00 + 0xf8c00 | 0x24ac00 + 0xf7100 |
| Overlay slots cleared by crt0 | up to 0x8b9180 | up to 0x86be00 |

The data region starts with the 29 VU1 microprograms, 66,432 bytes that are the same in both games
(`src/engine/models_and_animation/vu1/`). After them come .data, .rodata and .sdata, with an EE kernel-mode block
(`mfc0`/`mtc0`, addresses 0x8007xxxx) ending at 0x1ed8a8 (F1).

## Toolchain and middleware

- `.comment`: **`MW MIPS C Compiler (2.4.1.01)`** (both games); overlays in Metrowerks `MWo3` format.
- Sony SDK 2.8 (`PsIIlibcdvd 2800` etc.; File 2's memory-card library is 3.0.2).
- CRI Sofdec/MPEG (`SFD 1.862`, `MPV 1.862`, `M2V/MPS 1.860`, `SFX 1.30`, `SFH 1.15`, `CFT 1.33`).
- IOP modules on disc: Sony's network stack (INET, PPP/PPPoE, SMAP, DEV9, modem drivers), HDD/PFS,
  USB keyboard, DNAS (`DNAS280.IMG`), plus NTGUI2 (Sony's network-configuration GUI).

## Source layout: one decomp for both games

About half of File 2's code is File 1's code, so the C for it is written once and built for both games. There is one tree,
sorted by subject first; which game a file is for is in its name.

| Folder | What's in it |
|---|---|
| `src/game/` | Playing the game: enemies, characters, items, rooms |
| `src/engine/` | Drawing, sound, files, memory, controllers, movies |
| `src/menus/` | The screens a player sees: title, collection, character select, inventory, map and files, in game, results |
| `src/online/` | Lobby, game session, connection, secure web, disc check |
| `src/offline_mode/` | Playing offline |
| `libraries/<company>/<library>/` | Other companies' code |

| File name | Built for |
|---|---|
| `movie.c` | Both games (most of the C) |
| `moth_f1.c` | File 1 |
| `movie_f2.c` | File 2 |

The files of the disc check installer have no ending, but only File 2 has that program, so they are File 2's.

A folder says which program its files are built into: `SRC_PROGRAMS` and `LIBRARY_PROGRAMS` in `tools/folders.py` are the
one list. Most of the engine is in the main executable, `src/game/` is `GAME.BIN`, the lobby is `NETWK.BIN`, and so on.
Where one folder holds files of two programs, the list names the file: `game/partner_ai`, the partners' AI, is part of
`SINGLE.BIN`. A library's files are built into its usual program; a copy built into another one is in a folder named
`copy_in_` and the program (`copy_in_netdnas/` is the disc check's). `asm/`, `config/` and the build's targets keep the
disc's names.

The game code is sorted by `config/<ELF>/game.parts.tsv`, which gives every stretch of `GAME.BIN` a category and a part.
[src/README.md](../src/README.md) is the way in.

- **One name in both games.** A function or variable both games have carries the same name in both games' asm: its
  real name where one is known (`config/<ELF>/symbol_addrs.txt`, each under a `// src:` line saying where the name
  comes from), otherwise `func_<File 1 address>` / `D_<File 1 address>`, in File 2 too. File 2's lists of those names,
  `config/SLPM_656.92/*shared.symbol_addrs.txt`, are generated from the two games' asm. File 2's own symbols keep
  their File 2 addresses (`func_00543040`), with the prefix `f2_` when File 1 uses the same name for something else.
- **What each game links:** of the files for both games, every function whose name is in that game's asm, less those in
  `config/<ELF>/<target>.shared_skip.txt` (each with the reason it doesn't match there yet). A file can hold
  functions only one game has; the other game leaves them out.
- **Where File 2 differs** (its structs are often bigger), the shared headers and C use `#ifdef VERSION_F2`.
  `tools/build.py` compiles every file with `-DVERSION_F1` or `-DVERSION_F2`.
- Names in shared C are File 1's, so `func_001AF000` means File 1's address 0x1AF000. In File 2 such a name only
  resolves through File 2's symbol lists; one File 2 doesn't have stays undefined, and the link says which function
  needs it.
