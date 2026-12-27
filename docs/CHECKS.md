# Checks

Every change has to pass two kinds of check. `tools/build.py` proves that the C still rebuilds the games byte for byte; it
needs your disc. The checks on this page keep the code readable; they need no disc and run in a few seconds. The
pre-commit hook and GitHub run them all:

```sh
python3 -I tools/checks.py
```

To run them before every commit, install the hook once: `python3 -I tools/firewall.py --install`.

## The ratchet: nothing gets harder to read

`tools/ratchet.py` counts the problems below in each folder and refuses a change that raises any count. The allowed counts
are in `config/ratchet.tsv`. They only go down: when you clean something up, `python3 -I tools/ratchet.py --update` keeps the
lower number, so nobody can bring the problem back later.

It counts per folder, so a clean-up in one folder cannot hide new damage in another. Library code (`libraries/`, and the
subfolders of `include/`) is left out: other companies wrote it, and we keep it as it was.

When it refuses, it prints the problem, the folder and the new lines, like this:

```
src/game/enemies/crow: unnamed field (unk54): 579, and 578 allowed. Instead: name it with evidence; for a newly finished function, use --add.
  src/game/enemies/crow/crow.c:14: t->unk54 = 2;
```

| Problem | What to do instead |
|---|---|
| Name over 40 letters, or one ending in `_candidate`. Capcom's own names, proven by a symbol table, may be longer | Find a short name that says what it does in the game |
| Function with no description | Say above it, in one sentence, what it does in the game |
| Comment naming something that no longer exists | Use the name it has now |
| Raw offset: `*(s32 *)(p + 0x54)`, `FIELD(...)` | Add the member to the shared struct and use it |
| Unnamed field: `t->unk54` | Name it, with evidence |
| Data or a function known only by address: `D_0071A030`, `func_005CB470` | Name it, with evidence |
| Name a decompiler made up: `temp_v0`, `var_s1`, `sp20` | Name it for what it holds |
| `#pragma` or `asm` with no `match:` note | Try without it; if it must stay, say what it forces |
| Hex for a loop's limit or an array's size | Write it in decimal |
| Declaration that disagrees with its function | Make them agree: `tools/duplicates.py NAME` shows every one |
| Numbered file: `crow_2.c` | Name the file for what is in it |
| File that holds one tiny function | Put the function in the file of its part |
| File that does not open with what it holds | Say in a comment at the top how it works |
| Tab, trailing space or line over 120 characters | See [STYLE.md](STYLE.md) |
| Declaration (`extern`, a prototype) inside a .c file | Put it in the header of its part, or include the header that has it |
| Second definition of a type | Use the one in the shared header: `tools/duplicates.py TYPE` shows them |
| Declaration that nothing in the file uses | Delete it |
| `#if` for one game that cuts a block in half | Put whole statements or whole functions under the `#if` |
| In the game's code, a name with a word [GLOSSARY.md](GLOSSARY.md) replaces: `Crow_SetState` | Use the glossary's word: `Crow_SetAction`. Old words with a note, such as "object (for items)", are left to a reader |
| Library file that does not say where it comes from | Name its source and its licence at the top |

### Moving files

Moving code is not damage. The ratchet compares with the commit that last changed `config/ratchet.tsv`, sees which code
moved, and moves its share of each count with it. After a move, `--update` writes the new folders' counts. It needs the
project's history for this, so a shallow clone has to `git fetch --unshallow` first.
A function that only its address named (`func_005C0080`) counts as the same function once a symbol list names it.

### A function you have just finished

A newly finished function often uses fields and data that nobody has named yet. Name what you can. For the rest, run
`python3 -I tools/ratchet.py --add YOUR_FUNCTION`: it allows that function's unnamed fields and addresses, and nothing
else. It refuses a function that was already in the code.

### After a merge

Two branches can each lower a folder's count. After merging them, run `--update` once so that the file holds the lower
numbers of both.

## The readable score

The finished count says how much C gives the game's bytes. It cannot say whether a person can follow that C. The readable
score can, roughly: it is the share of the games' own finished functions that pass every test below.

```sh
python3 -I tools/readable.py               # the score, and what stops the rest
python3 -I tools/readable.py --games       # for each game
python3 -I tools/readable.py --by-folder   # for each folder
python3 -I tools/readable.py --file moth_f1.c # what stops each function of one file
```

A function is readable when it has:

- a name, not only an address, of 40 letters or fewer (unless it is Capcom's own, from a symbol table) and with no
  `_candidate`
- a comment above it that says what it does
- no raw offsets and no unnamed fields (`unk54`)
- no data and no calls known only by address (`D_0071A030`, `func_005CB470`)
- no assembly, except instructions the compiler cannot write (the VU0's and other coprocessors') with a `match:` note
  that says why. A function written wholly in assembly never counts.

The 29 VU1 microprograms are the one exception. They run on the graphics vector unit, are data to the main CPU, and can
only be written in its assembly. A program counts toward the data total, never toward code or functions, once its `.vu`
source has named registers, labels and comments and `tools/vu1asm.py` turns it into the original bytes.

Library code and drafts are left out. The progress pages and the map show the score beside the finished count, because
either number alone misleads.

What it cannot tell: whether a name or a comment is true, whether the code reads naturally, and whether a constant should
have a name. A function can pass every test and still be hard to follow, or fail one test for a single unknown field and
be clear. Read it as a trend, not a grade. It is also stricter than the first count we made by hand: a line that only
names where a function came from (`// src: ...`) does not count as a description.

## How sure is a name?

Every function name says how sure we are of it, in the symbol list (`config/<ELF>/*symbol_addrs.txt`):

```
// src: STRING its own driver message says "SDR: SdrInit: Error: ..."
SdrInit = 0x001A66A0; // type:func
// src: BEHAVIOUR script op 0x00 and the unused ops (table D_006E3870): only returns 0
Scr_Nop = 0x0065AE90; // type:func
Moth_GlideToSentPose = 0x005CA710; // type:func guess
```

`tools/names.py` sorts every named function into three levels:

- **proven**: the game itself, another Capcom game's symbol table, or a library's published source names it
- **good guess**: what the code and its callers do, or the same function in the other game
- **weak guess**: marked `guess` with no reason, a fan's label nobody has checked, or nothing recorded at all.

`python3 -I tools/names.py Moth_` shows the level and the reason for each name that matches. `--write` puts the whole list
in `build/name_evidence.tsv`. `--check`, which the hook runs, refuses a new name that says nothing: give it a `// src:`
line or the word `guess`. Older names that say nothing are listed in `config/names_without_evidence.txt`; that list can
only get shorter.

## Labels over a function's comment

Two tools write one line into the comment above each function of the games' own C (library code is left as it was):

- `tools/game_lines.py` ends the comment with `Both games.`, `File 1 only.` or `File 2 only.` It reads which games build the
  function from the games' function lists (`config/<ELF>/functions.tsv`), the preprocessor lines (`#ifdef VERSION_F2`)
  and the shared functions a game does not use ([below](#shared-functions-one-game-does-not-use)). It never goes by the
  name or folder of the file. A function with no comment gets one.
- `tools/name_lines.py` starts the comment with a line that spells the name out when it carries a short form, a tag or a
  Japanese word, using only the words in [GLOSSARY.md](GLOSSARY.md). A name with a part nobody explains gets no line:
  nothing is guessed. A name that already reads as plain words gets none either. Run it without options to list the
  parts nobody explains; add them to the glossary first, then to the tool.

Both take `--mark` to write the lines and `--check` to fail when one is missing or wrong, and both print counts. The
order does not matter. Only comments change. `tools/signs.py` and the readable score leave both lines out of a
description. After `--mark`, run `tools/bugs.py --write` (line numbers move) and `tools/signs.py`.
`tools/test_labels.py` tests them.

## Duplicates: one type, one prototype

`python3 -I tools/duplicates.py` lists the types defined in more than one file and the functions declared in ways that
disagree with each other or with the function itself. `--types` and `--functions` show one list; give a name to see
every place that name is declared. A disagreeing declaration matters: the compiler builds each call from the declaration
it sees, so a wrong one changes what a call passes.

## Shared functions one game does not use

A function in a file without `_f1` or `_f2` is built for both games, except where a game's skip list
(`config/<ELF>/<program>.shared_skip.txt`) leaves it out because that game has its own version.
`python3 -I tools/skipped.py` lists those functions and where each game's own version is. `--mark` writes a line above
each one, such as `/* NOT USED BY FILE 2: its own is in game/enemies/licker/licker_3_f2.c. */`, so that nobody
changes the shared copy and wonders why the other game did not change. `--check` fails when a line is missing or out of
date. Only comments change; rebuild all 19 programs after `--mark` all the same.

## Tools that need no disc

Everything below works from a fresh copy, before `configure.py`. The function table each game has,
`config/<ELF>/functions.tsv`, holds every function's program, address, length, and which functions it calls; the
names come live from the symbol lists. `python3 -I tools/functions.py --from-disc` writes it again after `configure.py`.

| Command | What it shows |
|---|---|
| `tools/where.py NAME_OR_ADDRESS` | where a function is, its neighbours, what calls it and what it calls |
| `tools/map.py` | `build/map.html`: every part of the game, how much is C and how much is readable |
| `tools/todo.py [WORDS] [--game f1]` | the unfinished functions, shortest first, with a hint of what each does; `--write` makes [UNFINISHED.md](UNFINISHED.md) |
| `tools/part.py FOLDER_OR_FILE [-v]` | what a part still needs, by the lines of the list below, and which lines need a person |
| `tools/readable.py` | the readable score |
| `tools/names.py NAME` | how sure a name is, and why |
| `tools/game_lines.py`, `tools/name_lines.py` | the lines over each function's comment: which games build it, and what its name spells out (`--mark` writes, `--check` fails when one is missing) |
| `tools/bugs.py` | the original games' bugs that the C marks with `@bug:`; `--write` makes [ORIGINAL_BUGS.md](ORIGINAL_BUGS.md), and the checks fail when that page is out of date |
| `tools/export_names.py` | our names for PCSX2's debugger (`build/names/<game>/<program>.sym`) and for Ghidra's ImportSymbolsScript.py (`.ghidra.txt`) |

These need the disassembly that `configure.py` makes from your disc: `tools/build.py`, `tools/try.py`, `tools/draft.py`,
`tools/xmatch.py`, and `functions.py --from-disc`.

## What finished means

A part of the game (an enemy, a screen, an engine system) is finished when nobody has to go over it again unless
something new turns up. That takes every line of this list. The numbers are the ones the tools print.

Every function:

1. The build gives the original bytes for all 19 programs, and no finished function is lost.
2. Its name says what it does in the game: a verb and a noun, 40 letters at most (Capcom's own names from a symbol
   table may be longer), no address, no `_candidate`. The code
   and its callers show it, not only its comment. The symbol list says how sure the name is.
3. One plain sentence above it says what it does and why. Every name, file and address in it still exists.
4. Data is reached through named members and named globals: no raw offsets.
5. What nobody can name yet stays an honest unknown (`unk54`), never a guess passed off as fact.
6. Plain C that a person would write: loops, early returns, locals with meaningful names, no needless casts or `goto`s.
7. Every compiler trick had an honest try without it. If it must stay, a `match:` note says what it forces.
8. Decimal for counts, sizes, times, distances and health; hex for addresses, offsets, masks, flags and angles. Named
   constants for states, flags, items, enemies and rooms.
9. Every call passes the right arguments and uses the right return type. One prototype, in a header.
10. Bugs of the original game are marked `@bug`, and a second person has checked them.

Every file:

11. Named for what is in it. No numbers and no files holding one tiny function, unless Capcom's own file was like that.
12. It opens with how it works: the steps or states, and where to start.
13. It follows [STYLE.md](STYLE.md); the same thing is done the same way as in other files.
14. No type or declaration that a header already has; no private copy of a shared struct; nothing borrowed that
    nobody uses.
15. It is in the right game's folder. A shared function that one game does not use says so where it is written.
16. An `#if` for File 1 or File 2 holds whole statements or whole functions.
17. File 1's and File 2's versions of a function carry the same names and comments, and are shared where the bytes
    allow.

Every part:

18. Every proposal from a review of it is taken, or refused with a reason.
19. It has a guide page: what it does, where it starts, its data on the disc, and what a modder can change.
20. Its unfinished functions are on the list in [UNFINISHED.md](UNFINISHED.md).
21. Every old name has its new name recorded, so that notes and other projects can follow.
22. Somebody who did not write it has read every function and could say what each does.
23. Its writer and its reader have signed it off.

The whole project:

24. These checks run on every change.
25. Progress shows two numbers side by side: finished and readable.
26. Library code stays in `libraries/` as it was, with its source and its licence named.
27. The setup steps work from a clean copy.
28. Few documents, short, written for people.
29. Each commit makes one kind of change and says what changed.
30. No game data, no leaked code, credits kept.
31. Other releases of the game (American, European) fit without restructuring.
32. New readers can do the tasks a newcomer would try.

The ratchet covers the parts of lines 2, 3, 4, 5, 6, 7, 8, 9, 11, 12, 13, 14, 16 and 26 that a script can judge. It
cannot tell whether a name or a sentence is true, whether code reads naturally, or whether a trick was really needed.
Those take a reader.
