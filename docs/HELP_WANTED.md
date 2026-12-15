# Help wanted: finishing the decomp

About 90% of File 1's eligible functions and 85% of File 2's compile to the original bytes.
This page lists the remaining work and explains how to take a piece.

## Where we are

| | Functions | Matching | Left |
|---|---|---|---|
| File 1 (SLPM-65428) | 14,645 | 13,162 (90.8%) | 1,329 |
| File 2 (SLPM-65692) | 15,621 | 13,244 (85.6%) | 2,222 |

[PROGRESS.md](../PROGRESS.md) explains the counts. The build uses the original assembly for functions
that still need matching, so the executables already rebuild byte for byte.

## What is left, by part of the program

Capcom's game code is most of it: gameplay, enemies, items, rooms and scenarios.

| Part | What it is | File 1 left | File 2 left |
|---|---|---|---|
| game | gameplay: enemies, items, scenarios, rooms | 828 | 1,593 |
| main | engine, sound, video, system libraries | 217 | 324 |
| netwk | the online lobby and networking | 211 | 189 |
| demo | title and demo screens | 19 | 47 |
| single | offline mode | 13 | 22 |
| submain | helper code | 17 | 20 |
| nethttp | the HTTPS library | 20 | 20 |
| netaq, netdnas, insdnas | network extras and Sony's DNAS | 4 | 7 |

## The jobs, in the order that helps most

1. **Near matches.** About 353 functions in File 1 and 416 in File 2 already have C that is correct but a few
   instructions off: the registers are coloured differently, an instruction is in another order, or a loop is shaped
   differently. These are the quickest wins. Pick one, change the C (a different local variable order, a temporary,
   a static helper, another optimisation level for that file), and run it through `tools/try.py` until the diff is
   empty. See [DECOMPILING.md](DECOMPILING.md).
2. **163 library matches from other PS2 decomps** (72 for File 1, 91 for File 2) that are not brought in yet: the
   same Sony or CRI library function is already matched in another public decomp, so it needs porting and checking, not
   writing from scratch. `tools/xmatch.py` finds functions that are the same code in both games.
3. **File 2's game code.** File 2 has 1,593 functions left in `game`, and many are the same code as a File 1 function that
   is already matched (`python -I tools/xmatch.py --list`). Move the matching C into the shared tree and check that File 2
   rebuilds too.
4. **The unmatched Capcom game code in both games.** Enemies' AI, items, scenarios, rooms, the status screens. Start
   small; a function that calls only matched functions is a good first pick.
5. **File 2's own online data layout.** File 2 uses File 1's layout for now; the real one needs working out from its
   network overlay.

## How to take a function

The whole loop is in [DECOMPILING.md](DECOMPILING.md). In short:

1. `python configure.py` with your own disc image (we never ship game data; see [LEGAL.md](LEGAL.md)).
2. Pick a function from `asm/<ELF>/<target>/text.s`. Draft it with `python -I tools/draft.py f1.main func_XXXXXXXX`.
3. Iterate with `python -I tools/try.py f1.game scratch.c -v` until every instruction matches.
4. Move the C into `src/shared/<target>/<file>.c` (or `src/<ELF>/...` when only one game has it).
5. `python -I tools/build.py f1 f2` must still print OK for every target.
6. Open a pull request. One function (or one small group) per pull request is easiest to review.

A function that is correct but not byte-exact yet goes under `#ifdef NON_MATCHING` with a one-line note of what differs.
That is useful too: someone else can finish it.

## Using AI

AI is welcome here as long as you understand the code and it reads like something a person would write. [AI_POLICY.md](AI_POLICY.md)
explains it, and the repository includes instructions and skills for your AI (`AGENTS.md`, `.claude/skills/`).

## What we will check in a pull request

- The build still prints OK for every target of both games.
- No game data: no disc images, executables, extracted files, disassembly or prebuilt binaries (`tools/firewall.py`
  checks the obvious cases).
- Your code is yours to give: the repository is CC0, and code you copy from another project must carry that project's
  licence and credit.
- Names stay `func_XXXXXXXX` until we know a function's real purpose; add a name only with evidence.

## Why it matters

The matched C is what the PC port [OpenOutbreak](https://github.com/HAB3X/OpenOutbreak) is built on: every function
that matches can be checked against the original and replace recompiled machine code in the port. It is also the base for
a combined File 1 and File 2 game with all of the content.

## Talk to us

Open an issue here, say which function or area you are taking, and we will not both do it. If you are stuck on a
function, say so with the function's address; chances are someone has seen that shape of code before.
