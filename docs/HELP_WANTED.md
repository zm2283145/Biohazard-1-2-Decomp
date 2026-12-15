# Help wanted

Most functions now rebuild byte for byte from C. What is left is the hard part, and the code that is done needs people
who will read it and make it better. Current numbers are in [PROGRESS.md](../PROGRESS.md).

## Jobs

1. **Name and explain functions.** Thousands are still called `func_XXXXXXXX`. Work out what one does, give it a real
   name with your evidence, and say in a line what it does. No decompiling skill is needed to start.
2. **Tidy matched code.** Replace casts and `goto`s with structs and normal control flow, keeping the match.
   [STYLE.md](STYLE.md) has the target.
3. **Finish near matches.** Several hundred functions have C that is a few instructions off (under
   `#ifdef NON_MATCHING`). Try a different variable order, a temporary or a static helper until `tools/try.py` shows no
   difference.
4. **Decompile what is left.** Mostly Capcom's gameplay code: enemies, items, scenarios and rooms. Many File 2
   functions are the same code as a File 1 function that is already done (`python -I tools/xmatch.py --list`).
5. **Merge the borrowed headers** by library ([include/README.md](../include/README.md)).

## How to take a function

[UNFINISHED.md](UNFINISHED.md) lists every function that is left, by subject, with what each seems to do. The game's own
code is open to everyone. [Decompiling a function](DECOMPILING.md) goes step by step from a fresh copy of the project to
your first matched function.

A function that behaves correctly but isn't byte-exact goes under `#ifdef NON_MATCHING` with a line saying what differs.
That is useful too: someone else can finish it.

## What a pull request needs

- The build prints OK for both games.
- No game data: no disc images, executables, extracted files, disassembly or prebuilt binaries.
- Code you may give away: the repository is CC0, and code copied from another project keeps its licence.
- Each new function name says how sure it is ([CHECKS.md](CHECKS.md#how-sure-is-a-name)); if you can't tell what a
  function does, keep `func_XXXXXXXX`.
- `python3 -I tools/checks.py` passes: it is what the pre-commit hook and GitHub run.

## Talk first

Open an issue saying which function or area you are taking, so two people don't do the same one. If something here is
confusing or wrong, open an issue for that too.
