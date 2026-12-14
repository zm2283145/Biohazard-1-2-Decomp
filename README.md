# Biohazard 1 & 2 Decomp

[![File 1 matched code](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp.svg?version=SLPM_654.28&measure=matched_code_percent&label=File%201%20code)](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLPM_654.28)
[![File 2 matched code](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp.svg?version=SLPM_656.92&measure=matched_code_percent&label=File%202%20code)](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLPM_656.92)

The badges measure [matched code bytes](docs/BYTEMATCH.md) for the Japanese releases.
The progress tables below count functions.

| ByteMatch reports | Japan | USA | PAL |
| --- | --- | --- | --- |
| Biohazard / Resident Evil Outbreak | [1.04](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLPM_654.28) | [1.01](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLUS_207.65_v1.01) · [2.00](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLUS_207.65_v2.00) | [1.01](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLES_515.89) |
| Biohazard / Resident Evil Outbreak File #2 | [1.03](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLPM_656.92) | [1.05](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLUS_209.84) | [1.02](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLES_533.19) |

A matching decompilation of **Biohazard Outbreak** and **Biohazard Outbreak File 2** for the PlayStation 2. The
source rebuilds both Japanese executables byte for byte, from one shared source tree.

* Games: Biohazard Outbreak (SLPM-65428), Biohazard Outbreak File 2 (SLPM-65692)
* Progress: File 1 90.5%, File 2 85.0% of functions ([PROGRESS.md](PROGRESS.md))
* PC port: [OpenOutbreak](https://github.com/HAB3X/OpenOutbreak) (macOS, Windows, Linux)
* License: CC0 1.0 ([LICENSE](LICENSE)); see [Credits and licences](#credits-and-licences)

> [!IMPORTANT]
> No game code or data is included. You need your own discs; the build disassembles them locally.
> See [docs/LEGAL.md](docs/LEGAL.md).

## Every version is coming

The Japanese games come first, because every other release is a variation of them. After that we will decompile
every release of both games (US, Europe and the prototypes), each as its own byte-identical build that shares its C
with the Japanese one. The aim is a version that runs from any disc and plays online with every other version, in
each player's own language. The plan is Phase 8 of the [roadmap](docs/ROADMAP.md).

## Help wanted

About a tenth of File 1 and a seventh of File 2 is left, and it is the hard part. [docs/HELP_WANTED.md](docs/HELP_WANTED.md) says exactly what is left, where, and how to take a function.

AI-assisted contributions are welcome if you understand the code and it is readable: see [docs/AI_POLICY.md](docs/AI_POLICY.md).

## Current status

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,645 | 154 | 13,115 (90.5%) | 1,376 |
| File 2 | 15,619 | 155 | 13,150 (85.0%) | 2,314 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 4,989 / 5,206 (95.8%) | 217 | 4,982 / 5,306 (93.9%) | 324 | 154 / 155 |
| game | gameplay: enemies, items, scenarios | 3,684 / 4,559 (80.8%) | 875 | 3,561 / 5,246 (67.9%) | 1,685 | 0 / 0 |
| netwk | online lobby and networking | 2,175 / 2,386 (91.2%) | 211 | 2,206 / 2,395 (92.1%) | 189 | 0 / 0 |
| nethttp | HTTPS library | 1,532 / 1,552 (98.7%) | 20 | 1,532 / 1,552 (98.7%) | 20 | 0 / 0 |
| single | offline mode | 316 / 329 (96.0%) | 13 | 326 / 348 (93.7%) | 22 | 0 / 0 |
| submain | helper code | 173 / 190 (91.1%) | 17 | 171 / 191 (89.5%) | 20 | 0 / 0 |
| demo | title and demo screens | 153 / 172 (89.0%) | 19 | 265 / 312 (84.9%) | 47 | 0 / 0 |
| netaq | network extras | 65 / 68 (95.6%) | 3 | 68 / 72 (94.4%) | 4 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (â€”) | 0 | 7 / 9 (77.8%) | 2 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 8,075 / 9,322 (86.6%) | 1,247 | 8,082 / 10,198 (79.3%) | 2,116 | 0 / 0 |
| CRI ADX and Sofdec | 2,819 / 2,892 (97.5%) | 73 | 2,806 / 2,898 (96.8%) | 92 | 0 / 0 |
| HTTPS library | 1,532 / 1,552 (98.7%) | 20 | 1,532 / 1,552 (98.7%) | 20 | 0 / 0 |
| Sony runtime libraries | 628 / 661 (95.0%) | 33 | 602 / 663 (90.8%) | 61 | 154 / 155 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 39 / 42 (92.9%) | 3 | 0 / 0 |
| Other | 33 / 35 (94.3%) | 2 | 89 / 111 (80.2%) | 22 | 0 / 0 |
<!-- /progress -->

**Done**
- All 19 executables and overlays rebuild byte for byte.
- One source tree for both games: shared code is written once and built for each.
- Sony runtime libraries, CRI ADX/Sofdec and the HTTPS library: most of File 1's functions matching.
- Online lobby and networking: about 40% of File 1's functions matching.
- File 2 shares the HTTPS library with File 1: 680 functions in each.

**Left**
- Capcom's game code (gameplay, enemies, items, rooms): most of what's left (see "By kind of code").
- File 2's own online data layout.
- Near matches and draft C that need small fixes to match exactly.

"Left" includes functions with draft C that isn't byte-exact yet.

## Building

Linux, macOS or WSL2 on Windows, with Python 3.12+ and MIPS binutils.

```sh
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements.txt
python3 -I tools/firewall.py --install     # pre-commit hook that keeps game data out of git
```

Put your Redump-verified images in place:

```
orig/SLPM_654.28/<anything>.iso     # Biohazard Outbreak
orig/SLPM_656.92/<anything>.iso     # Biohazard Outbreak File 2
```

Then:

```sh
python configure.py f1 f2            # extract, verify, disassemble
python configure.py --compilers      # Metrowerks and ee-gcc compilers (decomp.me builds)
python -I tools/build.py f1 f2       # rebuild all 19 binaries and compare byte for byte
```

Every target must print `OK` before a commit. The library code builds with Sony's ee-gcc, which runs directly on
Linux and in a small Linux VM on macOS ([docs/COMPILER.md](docs/COMPILER.md)).

## Repository layout

| Folder | Contents |
|---|---|
| `src/shared/<target>/` | C both games build |
| `src/SLPM_654.28/<target>/` | C only File 1 has |
| `src/SLPM_656.92/<target>/` | C only File 2 has |
| `include/` | headers |
| `config/` | splat configs, symbol lists, per-game skip lists |
| `tools/` | build, compare and decompiling tools |

Where the games differ, the C uses `#ifdef VERSION_F2`. Details: [docs/LAYOUT.md](docs/LAYOUT.md).

## Documentation

* [Decompiling](docs/DECOMPILING.md): workflow and compiler habits
* [Layout](docs/LAYOUT.md): what's in the binaries and how the source is arranged
* [Compilers](docs/COMPILER.md): which compilers built the games and how to run them
* [Network](docs/NETWORK.md): the online protocol
* [Translation](docs/TRANSLATION.md): the English fan patch
* [Roadmap](docs/ROADMAP.md)

## Credits and licences

Capcom framework code shared with Monster Hunter 2 comes from
[mh2-decomp](https://github.com/Batenkaitos-dev/mh2-decomp) (CC0). Code under the MIT licence keeps its notice beside
it (`include/mh1/LICENSE` and the `LICENSE` files under `src/*/lib/`).
