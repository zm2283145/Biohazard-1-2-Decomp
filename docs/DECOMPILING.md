# Decompiling a function

These steps take you from a fresh copy of the project to your first matched function: C that the game's own compiler
turns into exactly the bytes on the disc. Allow an hour the first time, most of it for the first build. The examples use
`func_005CB470`, one of the giant moth's unfinished functions in File 1.

## 1. Set up and build once

Follow [Start here](../README.md#start-here) in the README, to the end. The last command, `python -I tools/build.py f1
f2`, prints one line for each of the 19 programs, and every line starts with `OK`, for example:

```
[f1.game] OK   933d47e5...  1,892,992 bytes  (3827 functions from C, 925,672 bytes)
```

If a line says `MISMATCH` or the command stops with an error, stop there and open an issue with the output: the steps
below need a working build.

Then turn on the checks that run before each commit:

```sh
python3 -I tools/firewall.py --install
```

It prints `installed` and the path of the hook. From now on `git commit` refuses a change that adds game data or makes
the code harder to read. [CHECKS.md](CHECKS.md) says what it looks for.

## 2. Pick a function

```sh
python3 -I tools/todo.py --game f1           # how much is left, by subject
python3 -I tools/todo.py enemies --game f1   # the enemies' unfinished functions, shortest first
```

Each function shows its program, address, length, the file it goes in, and what it seems to do. For your first one, take
a function of 40 instructions or fewer. One with a draft (C that someone wrote but that does not match yet) is a good
start too. [UNFINISHED.md](UNFINISHED.md) is the same list as pages.

Say in an issue which function you are taking, so that nobody else does it at the same time.

To see where the function sits, what is next to it, what calls it and what it calls:

```sh
python3 -I tools/where.py func_005CB470
```

## 3. Write a first draft

```sh
python -I tools/draft.py f1.game func_005CB470
```

This needs [m2c](https://github.com/matt-kempster/m2c) cloned next to this project (`git clone
https://github.com/matt-kempster/m2c ../m2c`). It prints C that m2c made from the machine code, and lists the functions
it calls and the data it uses, with the names we already have. The draft is a starting point: it does not match yet, and
it is not yet code a person would write.

Many File 2 functions are the same code as a File 1 function that is done already. `python -I tools/xmatch.py game
--list` lists them. Such a function goes in a file for both games (no `_f1` or `_f2`) and needs no new C.

## 4. Make it match

Put the draft in the file that `tools/todo.py` named, after the function that comes before it in the game.
[STYLE.md](STYLE.md) describes the file's layout. While it does not match, keep it under a guard, so that the build
still uses the original:

```c
#ifdef NON_MATCHING /* 9 words differ: the original keeps t in a saved register */
/* One sentence saying what it does in the game. */
void func_005CB470(Thing *t) {
    ...
}
#endif
```

Then compare it with the original. This takes a few seconds and needs no full build, so run it as often as you like:

```sh
python -I tools/try.py f1.game src/game/enemies/giant_moth/moth_f1.c func_005CB470 -v
```

It prints one line: `OK` when the function matches, `XX` when it does not, or `draft` while it is under
`#ifdef NON_MATCHING`, with how many instructions differ. With `-v` it shows both sides and marks each word that differs
with `<`. When it cannot compare the function, it says why: the name is not in the file, the draft does not compile (with
the compiler's message), or the game does not use this copy.

What usually helps, in this order: the types of the arguments and locals, the order the locals are declared in, the
shape of the loops, and `if` conditions written another way. [Notes from matching](#notes-from-matching) lists what we
have learnt. When about 10 different tries bring nothing, stop and leave the draft under its guard with a line that says
what differs. Someone else may see it.

When `try.py` says the draft is the same, take away the `#ifdef NON_MATCHING` and its `#endif`.

## 5. Name it and describe it

- **Name:** a verb and a noun, 40 letters at most, that say what it does in the game. If it turns out to make the moth
  climb a wall, `Moth_ClimbWall`. If you cannot tell, keep `func_005CB470`.
- **Description:** one sentence above it, in the game's terms.
- **How sure the name is:** in the symbol list (`config/<ELF>/*symbol_addrs.txt`), either a `// src:` line above the
  name with your evidence, or the word `guess` at the end of its line:

  ```
  // src: BEHAVIOUR sets the climbing motion and moves the moth up the wall until it reaches the top
  Moth_ClimbWall = 0x005CB470; // type:func
  ```

  `python3 -I tools/names.py --check` refuses a new name that has neither.
- **Declarations** go in the header of the part, or in `include/`, never at the top of the .c file. A struct member
  you need goes into the shared struct; don't read memory by offset.

## 6. Check and commit

```sh
python -I tools/build.py f1 f2                    # 19 lines, all OK, one more function from C than before
python3 -I tools/ratchet.py --add Moth_ClimbWall  # only if it uses fields or data nobody has named yet
python3 -I tools/checks.py                        # what the hook runs
```

A new function often uses fields and data that nobody has named yet. Name what you can. `ratchet.py --add` allows the
rest for that function, and nothing else. If you moved or renamed files, run `python -I tools/signs.py` first.

Commit one function, or a few close ones, with a message that says what they do. Then open a pull request.

## Other cases

- **A different compiler or flags for one file:** put `// cc: mwcps2-3.0b52-030722 -O3` on its first line. `try.py` and
  the build both read it.
- **A shared function that matches in one game but not the other:** add it to `config/<ELF>/<target>.shared_skip.txt`
  of the game where it does not match, with the reason after a `#`. Then run `python3 -I tools/skipped.py --mark`, which
  adds a line above the shared copy saying which game does not use it.
- **Hardware access** goes through `HW_REG32` and `HW_REG64` (`include/ps2mem.h`), interrupt-handler endings through
  `SYNC_EI()` (`include/system.h`), and quadword clears through `U128_ZERO`, so that the same C builds on PC.
- **Data defined in C** (`.data`, `.sdata`, `.bss`, or read-only data other than a function's own jump tables and float
  constants) is not linked yet: the build stops and says so. Declare the data `extern` in a header and keep it in the
  assembly for now.
- **English targets** (`f1en.*`) compile the same sources with `-DENGLISH`.
- **decomp.me** works too: the PS2 platform, with the compiler named in `config/versions.json`.

## Notes from matching

- **Switch jump tables** work in C: `tools/mwo_sections.py` names a function's `.rodata` after it, and
  `tools/build.py` links it at the original table's address.
- **Names the C uses for things outside its own program** (another overlay's variable or entry point) get their address
  through a linker `PROVIDE`, so no hand-written definition is needed.
- **Register allocation follows declaration order.** When only register numbers differ, try changing the order of the
  local declarations before anything else.
- `if (len > 4)` and `if (len >= 5)` compile differently (`slti $at` against `slti $v0`).
- An empty `case 0:` placed **last** in a switch is what produces the leading `beqz` the original has.
