# Japanese data linking handoff (2026-12-27)

The goal is to have all data in the two Japanese games linked: every table defined in the source file that owns it. This
page says how far that is, what is left, and how to carry on. All code and all data already match the discs, so nothing
here changes the built games.

## Where it stands

| | File 1 (`SLPM_654.28`) | File 2 (`SLPM_656.92`) |
|---|---|---|
| Data | 965,120 bytes | 1,028,224 bytes |
| Matched | 100% | 100% |
| **Linked** | **873,261 (90.48%)** | **925,753 (90.03%)** |
| Not linked | 91,859 | 102,471 |

The linked figure includes two things that did not come from moving tables: the VU1 microcode that is built from our
source (66,432 bytes in each game), and the gaps the linker leaves for alignment (about 50,000 bytes in each). The project
owner agreed to count both. [BYTEMATCH.md](BYTEMATCH.md) has the full rule.

## The rule for a move

A table counts as linked only in a file that evidence says owns it. Do not attach a table to a file just because the
number would go up, and do not add filler arrays. If a table's owner cannot be shown, leave it in its data file.

Evidence that has been good enough so far:

- One source file of the same program is the only one that uses the table.
- The table sits between two tables of the same file in the disc's data, and that file uses it.

A reference to the **middle** of a table is weak evidence: it may belong to the table before it.

## What is left

The bytes below come from the lists described under [The tool](#the-tool). They add up to a little less than "not linked"
above, because the lists leave out the DNAS programs and small gaps.

| State | File 1 | File 2 | What to do |
|---|---|---|---|
| Ready | 11,064 | 26,253 | Moved once with the code unchanged, then dropped with the stopped batch. Run the tool again |
| Ready to try | 968 | 1,176 | One owner, no attempt yet |
| Move failed | 10,319 | 14,054 | One owner. The list says what went wrong, most often a wrong size or type in the `extern` |
| Owner was held | 5,936 | 6,952 | One owner, in a file another agent was changing. Free now if nobody is working there |
| Shared by several files | 36,505 | 30,324 | Needs a decision, see below |
| Used only by another program | 15,367 | 10,523 | Needs a tool change, see below |
| Weak evidence | 1,556 | 800 | Find what uses the start of the table |
| No user found | 7,918 | 5,054 | May be unused leftovers |

Three groups are worth knowing about:

- **Enemy motion tables** (`src/game/enemy_motion_tables_f1.c` and `_f2.c`). `gEnemyMotionTables` is indexed by enemy type.
  A table that this array gives to one enemy, and that sits beside that enemy's other data, has two kinds of evidence. This
  has not been tried yet.
- **`gWeapons`** (`src/game/weapons/weapon_tables.c`, 4,420 and 4,896 bytes). The best owner is `item_actions.c`. The move
  failed because the file did not compile with the table in it.
- **Small tables in the main program that only an overlay uses** (from about `0x0023A100` in File 1 and `0x00249690` in
  File 2). The original linker put small variables of the overlays' files into the main program. To link them, the build
  would have to place part of an overlay's source file in the main program, and it cannot do that yet.

## The tool

The branch `jp-data-linking-tools` holds the scripts in `tools/dev/data_linking/`, with a README that lists the steps. It
also holds the lists of tables that are left (`evidence/`), with each table's address, size, owner and the reason it was
not moved, and the result of the stopped batch (`moved_13.json`). The scripts are not merged into `main` because they are
rough and tied to one PC.

The source changes of the stopped batch are not on any branch. They left some programs unable to build, and the tool
makes them again. The README lists what went wrong.

## Things that cost time

- One address has one name in a symbol list. The test `test_an_address_has_one_name_in_a_list` catches a second one, which
  an incremental build does not.
- In a gameplay file, a table of 8 bytes or less that is defined before the code is reached through `$gp`. If the original
  does not do that, define the table after the code.
- Library files built with ee-gcc need `-fdata-sections` on their `// cc:` line once they define data.
- A table of two words in a library data file is often two separate variables.
- netdnas links its own copy of the RSA files, so moving an RSA table can define it twice there.
- These cannot move into code yet: `dvci_vtbl` and `htci_vtbl` in File 2, and the tables of `vfprintf_r.c` and
  `crypto_access.c`.

## US and PAL functions that lost their match

A run of all five discs, made just before the last fix in this batch, compared `main` as recorded at `cfffd9d0` with this
batch and the File 1 and File 2 lobby batches together. Each disc gained 77 to 154 matches from `region_objects.py` and
lost 2 to 6. One loss, `func_0054D050` in `title.c` on the US discs, was a changed order of locals. It is fixed, and its
code was compared with the disc again, but the five-disc run was not repeated.

The other 11 **still compile to the disc's exact code**. `region_objects.py` rejects them, because it also has to confirm
the address of every name a function uses. The table moves changed none of the files these functions are in.

| Function | Discs | What is known |
|---|---|---|
| `collect_contact_identities` | US File 1 (both), US and PAL File 2 | `D_008B9120` is used at two addresses 0x10 apart. On File 2 nothing else confirms `MatchPlayer_Get` either |
| `show_three_line_notice` | US File 1 (both), US File 2 | `gPressCircleText` is used at two addresses 0x20 apart |
| `RoomSearch_EditText` | US File 1 (both) | `Chat_CanSend` is used at two addresses |
| `CharSelect_Step` | US File 1 (both) | `gMenuPadHeld` is used at two addresses |
| `func_003478F0` | PAL File 2 | `D_00281DBC` is used at two addresses, and nothing else confirms `D_0024B004` |
| `on_user_mini_data_answer` | US and PAL File 2 | Not looked into |
| `func_00542F40`, `choose_config_and_route`, `Ncm_menu_disp_req` | PAL File 2 | Not looked into |
| `func_0034CF90`, `restore_saved_players` | PAL File 1 | Not looked into |

Where one name has two addresses, one of the two functions probably uses a different variable on that disc. Give that
variable its own name there, and both functions should count. The details were read on US File 1 v1.01, US File 2 and the
PAL discs, not on US File 1 v2.00.

## Checks before a push

1. Set up from nothing: delete `asm/`, `build/` and `assets/`, then `python configure.py f1 f2`. An old setup hides errors.
2. `python -I tools/build.py f1 f2`: 19 of 19 programs OK.
3. `python -m unittest discover -s tests`, and `python -I tools/bugs.py --check`.
4. `python -I tools/bytematch.py build`, `verify`, then `stage`. Do this last: any later change to a source or a symbol list
   makes the staged result stale.
5. For each US and PAL disc: `tools/region_objects.py`, `tools/us_gameplay.py` and `tools/region_only.py`, then
   `tools/region_progress.py --stage-us --stage-pal`. Compare with `main`. No function may lose its match.

`tools/ratchet.py` and `tools/game_lines.py` already failed on `main` before this work.
