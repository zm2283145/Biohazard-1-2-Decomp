# Pinning the compiler

A matching decomp needs the exact compiler and flags. Nobody has published which ones Outbreak used, so we
prove it ourselves.

## What we know (2026-10-11)

- **Game code is Metrowerks CodeWarrior for PS2 3.0.x.** Seven File 1 `game` functions match exactly with
  every 3.0 build from `mwcps2-3.0-011126` to `mwcps2-3.0.1b87-031208` (`tools/try.py`). The 2.3/2.4 builds
  can't match: they emit MMI register moves (`padduw`-style) where the games use `daddu`.
- The main ELF's `.comment` `MW MIPS C Compiler (2.4.1.01)` (decomp.me's `mwcps2-2.4-001213` writes exactly
  this) comes from some object linked into the ELF, probably a runtime/library object, not the game code.
- `-O4,p` (DMC3's setting) **rules out 3.0b38, 3.0b50 and 3.0b52** for File 1: they schedule `actor_update.c` (a file name of that time)
  differently. `-O3` and `-O4,s` match with all of them, so flags aren't pinned yet either.
- **Then the main ELF's disc helper `get_file_length` ruled out every 3.0.1 build:** only 3.0b38, 3.0b50 and
  3.0b52 compile it correctly, with `-O3`, `-O3,s` or `-O4,s`.
- **Current default: `mwcps2-3.0b52-030722` with `-O3`** (`config/versions.json`), the build Capcom used for
  DMC3. All 10 decompiled functions (main ELF and `game` overlay) match with it. b38/b50 and the `,s`
  variants still need a function that tells them apart.
- Every overlay is in Metrowerks' `MWo3` format, so the Metrowerks linker built them.
- **Some files are 3.0b38 (2026-12-01).** Where a `switch`'s cases start above 0, 3.0b38 (and the older 3.0
  builds) index the jump table with a trapping `addi` (splat marks it "handwritten instruction"); b50 and b52
  use `addiu`. The game has both, and b38 and b52 also schedule and allocate differently elsewhere (two
  `scriptops.c` functions match only with b52). So the files whose functions all still match with b38 and
  where some draft matches only with it start with `// cc: mwcps2-3.0b38-030307 -O3 -str readonly`:
  `title.c`, `roomitems.c`, `hits.c`, `charmove.c`, `scene_f2.c`, `script.c`, `collision.c` (file names of that time); also the partners' AI
     (`game/partner_ai/`), whose
  two route drafts come within one operand order of matching with b38 (58 instructions off with b52).

## Step 1: read the fingerprints

`configure.py` writes `config/<ELF>/survey.json`. Look at:
- `gcc_comments`: `GCC: (GNU) 2.9x …` strings → which ee-gcc built the libraries.
- `counters.mw_*`: Metrowerks markers, `__ct__`/`__dt__` C++ names, MW-only sections.
- `counters.sn_markers`: SN Systems ProDG.
- `sdk_versions` (`PsII…` strings) and `cri` (CRI ADX/Sofdec versions): match against other decomps for free
  library code.

## Step 2: prove it on small functions

1. Pick 10–20 small leaf functions from `asm/<ELF>/text.s` (getters, setters, short loops); some from the
   library range, most from game code.
2. For each, write a C guess. [m2c](https://github.com/matt-kempster/m2c) gives a first draft
   (`git clone` it, then `python m2c/m2c.py asm/<ELF>/text.s --function func_XXXXXXXX`).
3. Try it on [decomp.me](https://decomp.me) (PS2 preset) with each candidate compiler, or locally with
   `python configure.py --compilers` and the compilers in `tools/compilers/` (Metrowerks runs on Linux/WSL
   through `wibo`).
4. A compiler that matches several unrelated functions with the same flags is the one. Record it below and set
   `compiler:` in `config/<ELF>/splat.yaml` (MWCCPS2 or EEGCC).

## Result

| Game | Range | Compiler | Flags | Evidence |
|---|---|---|---|---|
| f1 | game code (main ELF + `game` overlay) | MW 3.0b38/b50/b52, using `mwcps2-3.0b52-030722` | `-O3` (or `-O3,s`/`-O4,s`) | 10 functions match |
| f1 | Sony SDK 2.8 | Sony ee-gcc 2.9-991111-01, assembled with ee-gcc 2.96's ee-as 2.10 (`ee-gcc2.9-991111-01+as210`); a few objects with 2.9's own assembler; libc/newlib-style objects ee-gcc 2.96 | `-O2 -G0` | Digimon World 4's and DMC3's SDK C match byte for byte |
| f1 | CRI ADX, Sofdec | Sony ee-gcc 2.96 (`ee-gcc2.96`) | `-O2 -G0` | 938 CRI functions match only with 2.96 |
| f2 | game code | ? | ? | |
| f2 | libraries | the same as File 1's | | the same library code, at File 2's addresses |

## Running Sony's ee-gcc (the libraries)

The libraries' C files start with `// cc: ee-gcc2.96 -O2 -G0` (or `ee-gcc2.9-991111-01`, with `+as210` for 2.96's
assembler). `python configure.py --compilers` fetches decomp.me's builds into `tools/compilers/`. They are 32-bit x86
Linux programs, which `tools/eegcc.py` runs for build.py:

- **Linux:** directly. Install the 32-bit C library (`sudo dpkg --add-architecture i386; sudo apt install libc6:i386`
  on Ubuntu x86-64; on arm64 also `qemu-user` and a binfmt entry for i386, as below).
- **macOS:** in a Lima VM that mounts this folder at the same path (`$EEGCC_VM`, default `bh-linux`; build.py starts
  it when it is stopped). Set it up once, inside the VM (Ubuntu arm64):

  ```sh
  sudo dpkg --add-architecture i386 && sudo apt update && sudo apt install -y libc6:i386 qemu-user
  echo ':qemu-i386:M::\x7fELF\x01\x01\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x03\x00:\xff\xff\xff\xff\xff\xfe\xfe\x00\xff\xff\xff\xff\xff\xff\xff\xff\xfe\xff\xff\xff:/usr/bin/qemu-i386:F' \
      | sudo tee /etc/binfmt.d/qemu-i386.conf && sudo systemctl restart systemd-binfmt
  ```

  (Rosetta runs only 64-bit x86 programs; qemu-user runs the 32-bit compilers.) The first full build compiles
  about 2,000 library files and takes a few minutes; later builds recompile only changed files.
