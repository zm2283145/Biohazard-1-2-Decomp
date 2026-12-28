# Retail progress

| Title | Release | ByteMatch | Files |
| --- | --- | --- | ---: |
| Biohazard Outbreak | Japan 1.04 | [SLPM_654.28](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLPM_654.28) | 9 |
| Resident Evil Outbreak | USA 1.01 | [SLUS_207.65_v1.01](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLUS_207.65_v1.01) | 10 |
| Resident Evil Outbreak | USA 2.00 | [SLUS_207.65_v2.00](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLUS_207.65_v2.00) | 10 |
| Resident Evil Outbreak | Europe / Australia 1.01 | [SLES_515.89](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLES_515.89) | 5 |
| Biohazard Outbreak File #2 | Japan 1.03 | [SLPM_656.92](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLPM_656.92) | 10 |
| Resident Evil Outbreak File #2 | USA 1.05 | [SLUS_209.84](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLUS_209.84) | 10 |
| Resident Evil Outbreak File #2 | Europe 1.02 | [SLES_533.19](https://bytematch.dev/zm2283145/Biohazard-1-2-Decomp/SLES_533.19) | 15 |

The Japanese builds share C. A function earns credit only in a target that linked it and
rebuilt the full retail file byte for byte.

The US and PAL reports track the main executable and every program overlay on each disc.
Both US revisions of the first game share a serial. Their version suffixes keep them separate.
Each regional build reuses Japanese C where the linked bytes match at the regional address.
The verifier checks the entire unpacked gameplay overlay and the loaded text and initialized data
of the main executable and each other linked overlay. A link can include bytes from the original disc to fill gaps.
Only live C sections with matching addresses and sizes earn credit. The PAL release of File #2
also includes five language overlays. Files without a verified link retain their measured size
and zero credit.

For these versions, the main executable's text ends at the first VU program. The rest of
the file-backed load segment counts as data. Overlay sizes come from the MWo3 headers
after decompression. The pairs in `config/bytematch.json` list code and data bytes in that order.
Run `python -I tools/region_progress.py --verify` with the five discs' program files under
`orig/<version>/` to check every SHA-1 and size against that inventory.

## Reading the reorganized tree

The report follows the same folders and filename suffixes as the build. A file ending in
`_f1.c` or `_f2.c` belongs to that game. The shared category includes files built for both.
Source links use `src/` and `libraries/`. A move or split can change which files are fully
linked even when the same functions still match.

Every Japanese switch table now comes from its C. A switch whose instructions match but whose
table entries differ can be listed in `ASM_GAME_TABLES` in `tools/build.py`. It then keeps the
original table, earns no data credit and leaves its source file incomplete.

## What is left out: DNAS

DNAS is Sony's online disc check. It is middleware, not game code, so no report counts it. Its two programs,
`netdnas` and `insdnas`, have no units, functions, code or data in ByteMatch on any of the seven discs. The
*Syphon Filter: The Omega Strain* decompilation leaves its DNAS overlay out the same way.

These are the bytes in the programs left out:

| Disc | Programs | Code bytes | Data bytes |
| --- | --- | ---: | ---: |
| Biohazard Outbreak, Japan 1.04 | `netdnas` | 540,860 | 221,572 |
| Resident Evil Outbreak, USA 1.01 | `netdnas`, `insdnas` | 633,856 | 228,992 |
| Resident Evil Outbreak, USA 2.00 | `netdnas`, `insdnas` | 633,856 | 228,992 |
| Resident Evil Outbreak, Europe / Australia 1.01 | none on this disc | 0 | 0 |
| Biohazard Outbreak File #2, Japan 1.03 | `netdnas`, `insdnas` | 633,600 | 228,992 |
| Resident Evil Outbreak File #2, USA 1.05 | `netdnas`, `insdnas` | 634,112 | 228,992 |
| Resident Evil Outbreak File #2, Europe 1.02 | `netdnas`, `insdnas` | 634,112 | 228,992 |

The Japanese programs are still built and compared with the disc byte for byte, and their verified functions stay in
the CSV files under `config/progress/`. They are not finished. Besides the verified functions they hold ordinary
compiled functions that nobody has listed or matched (354 in File 1 and 528 in File 2 by a scan of the Japanese discs, most of them
the same library routines repeated) and scrambled code and data. The function lists in
[PROGRESS.md](../PROGRESS.md) still count DNAS's own listed functions.

Everything else stays in the totals, including alignment padding and the VU1 microcode.

## Reading the bars

* **Code** covers the byte sizes of all C functions in each target, matching the scope of
  [PROGRESS.md](../PROGRESS.md) outside DNAS.
  Linked C earns its actual section size. Drafts, skipped shared definitions and unmatched
  original functions keep their full size in the denominator and earn zero C bytes. Handwritten
  assembly, `nop` padding and alignment gaps between functions are
  left out of the denominator. A version-specific C replacement can still match when the shared
  copy is skipped. Modules without a function list keep their measured text size and zero credit.
* **Fully linked code** is the subset from source files whose known C functions in that target all
  come from matching C. A file with a draft, skipped C function or unlinked switch fallback gets
  credit for its matching functions but no fully linked bytes; handwritten assembly routines in the
  same file are counted apart and do not block its C functions from counting as complete. Source
  files approximate the original compilation units. Unknown functions without a source stay in
  separate units.
* **Data** covers initialized, file-backed data ranges in the split configurations. These include
  the VU1 microcode. Each executable and overlay earns credit for live C `.rodata`,
  `.data` and `.sdata` sections (switch tables, lookup tables, string literals and initialized
  globals) linked into `.load0` at the retail address that survive the full file comparison. The source that owns the section gets those
  bytes. They count as fully linked data when that source also has matched functions and all of its
  known functions match; an unverified standalone data-only unit earns matched data without counting as a complete unit.
  Four kinds of verified sections have no C function in the same program and count as fully linked under their own unit
  groups and categories:
  1. **VU1 microprograms** built from `.vu` sources (`vu` category, 66,432 bytes in each Japanese game).
  2. **Linker alignment** zeros verified from the next object's alignment (`alignment` category, `linker/alignment` units).
  3. **Cross-program tables** (`cross_program` category, `cross_program/<source>` units): either small overlay C data
     that the original Metrowerks linker pooled into `main`, or a data table in one program that ELF relocation scanning
     proves is referenced by a complete C unit in a non-coexisting or resident program and never by code in its own program.
  4. **Unused retail data** (`unused_data` category, `unused_data/<source>` units): data-only C sections that full-disc
     ELF relocation and transitive pointer scanning prove have zero code or live-data references anywhere in the game.
  Original assembly and constants checked in NOLOAD sections earn no data credit.
* **Alignment** between C data objects earns data credit only where the linker makes it. The link script then holds
  `ALIGN(n)` instead of the original's bytes, where `n` is the alignment the compiler gave the next object (capped to the
  address's actual power-of-two alignment when a section sits inside an aligned translation unit, and at least 4 for
  Metrowerks `.sdata` in `main`). For
  Metrowerks read-only data `n` is at least 8, as the games' own link script had it (`linked_alignment` in
  `tools/mwo_sections.py` has the evidence). The
  gap must be zeros with no symbol or pointer inside, and the next object must land on its original address. The
  zeros that round a program's file up to 128 bytes follow the same rule. These bytes are in the
  `linker/alignment` units. Any other gap is copied from the disc and earns nothing. The US and PAL reports do not
  measure alignment yet. In the overlays all Metrowerks data is on 8 bytes, and the read-only section starts on a
  multiple of 128. A library variable that needs more than 8 says so in its C (`aligned(16)`), and the build stops if
  the compiler placed it elsewhere.
* **Unexplained zeros**: none. The last 8 were in File 2's lobby (0x5E8110), after `yn_spell_tbl_2236`, the characters
  a name may hold. The table is one text, so it ends in a zero, and the next table starts on a multiple of 8. File 1
  shows the same: 16 zeros follow the table there, up to a table on a multiple of 16. The main program's table of
  full-width characters ends that way too. The function that reads the table compiles to the same code.
* **VU1 microprograms** (`src/engine/models_and_animation/vu1/*.vu`) earn data credit when `tools/vu1asm.py` turns
  the commented source into the original bytes. They never count as code or functions.
* Headers, ELF tails and BSS are outside both bars.
* **Functions** counts every C function in the target outside DNAS. Handwritten assembly routines (including inline assembly functions in C
  files) and `nop` padding are excluded from both numerator and denominator, matching
  [PROGRESS.md](../PROGRESS.md).

The US and PAL function totals are estimates. `tools/region_functions.py` follows each
function to the last return that no branch or switch passes, and verified links override what
it finds. Unnamed functions appear as `us_func_` or `pal_func_` with their address. A range may
include padding. `python -I tools/region_functions.py` compares the method with the Japanese
lists. Part of the DNAS code is scrambled, so the DNAS programs' lists hold verified functions only, including
their copies of the HTTPS library. The table in [PROGRESS.md](../PROGRESS.md) leaves those
copies out and shows the functions left.

A regional source file earns fully linked credit only when every known function in the
corresponding Japanese unit links in that release. The regional linkers also verify each
relocated switch destination and read-only literal against the disc before placing the section in
the output. Identifying the
address of a constant alone earns no data credit.

Choose an executable or overlay to see its code and data together. Game code, Sony SDK,
middleware, runtime and subsystem filters use source paths and symbol families. Mixed files
use the most common classification in the unit. These are estimates. The filters overlap,
so adding their totals would double-count code. Shared and reused library filters show where
the measured code comes from. The same library can occupy bytes in several different overlays.

## Updating Japanese progress

With the normal Linux build prerequisites and both Japanese games configured, run from the root
of a clean build environment with the project virtual environment active.

```sh
python configure.py f1 f2 --compilers
python -I tools/bytematch.py build
python -I tools/bytematch.py stage
python -I tools/bytematch.py ci
python -I tests/test_bytematch.py
python -I tests/test_region_objects.py
python -I tests/test_game_tables.py
python -I tools/firewall.py
```

From a Windows checkout, `bash tools/verify_retail.sh` in WSL runs the private build in a
fresh Linux directory and copies the verified results back to `build/bytematch/`. Run
`stage` and `ci` in the checkout using the project's Python environment. Review and commit
the two CSVs and manifest under `config/progress/` with the source changes.

The private build checks all retail SHA-1s and byte comparisons. It records a source digest,
function names, addresses, sizes, source paths, flags and hashes. The draft flag comes from
scanning conditional blocks. It helps locate work and never awards credit. The skip flag
applies to the shared definition even when another source supplies the function.

## Updating US and PAL progress

First build both Japanese versions and stage their progress in the same Linux checkout.
Keep the Japanese link maps, objects and original files in place. Put each regional disc's
program files under its own `orig/<version>/` directory, then run the following commands.

```sh
python -I tools/region_objects.py
python -I tools/us_gameplay.py --all-regions
python -I tools/region_only.py
python -I tools/region_progress.py --stage-us --stage-pal
python -I tools/region_progress.py --verify
```

The first command reuses the object sections in the Japanese link maps
for the other modules. It also writes the addresses that its relinks of the resident
modules (main, submain, single) confirmed to `build/regions/<version>/confirmed.json`. The
second command builds C for GAME.BIN. It checks switch destinations, external references
and the final linked bytes. An address in that file counts as
confirmed. Run in the other order, it finds fewer functions, never different ones.
An address inferred from a reference does not give the referenced function any credit. For
short or repeated functions,
the verifier also checks direct calls from uniquely placed routines. One caller suffices for
an exact body with no relocations that occurs only once. Repeated bodies or bodies with
relocations need two distinct callers for this check. Conflicting names, overlapping ranges
and unsupported relocations stay uncredited.

A repeated or short body can also be placed by the order of the Japanese overlay. Its two
nearest Japanese neighbours must already be placed, and the body must fit at exactly one
entry point between their regional copies. That entry point must lie at the same distance
from one of the neighbours as in Japan. Two functions claiming one address are both dropped.

A reference with only one caller can also be confirmed from the discs' own bytes. For a data
label, a run of 8 to 64 Japanese bytes at or just before the label must occur once in that
Japanese image and once in the regional one, at exactly the referenced address. Zero runs
and fills are skipped. A function needs its whole shape, ignoring jump and address bits, to
be unique in its module on both discs, or a unique head of at least 32 bytes at an entry
point. Code with no function row, such as undecompiled library code, uses the head check.
For the gameplay overlay, the images checked are the overlay, the main executable and the
two overlays loaded beside it, `submain` and `single`.
Borrowed library code (`*.lib.txt`) is looked up under its `lib__` names. These checks give
an address only and earn no credit.

Japan pools some float constants, such as 2π, in the main executable. The regional discs
keep copies beside the gameplay code instead. When placed code refers to one such label at
several addresses, all in the overlay's data, the verifier gives each source file its own
copy of the symbol (in a renamed copy of its object). Each copy then needs its own
corroboration.
`region_objects.py` applies both rules to the main executable and the other overlays,
comparing each module with its Japanese counterpart and the main executable. It relinks
the resident modules (main, submain, single) first. An address one of them confirms in its
own code or data also confirms a later module's reference there. So does a function body
one of those relinks verified: when a later module's only reference to a function lands on
the address where that function's body linked byte for byte, it counts as the second use,
as a second caller would. The name and the address must both agree. The body itself was
credited only by the exact link, and the later module's code still has to link to the
retail bytes.

The US and PAL builds load small globals with absolute addresses where Japan uses GP, as
their gameplay overlays do. `region_objects.py` therefore also rebuilds each Metrowerks
source with `-sdatathreshold 0`, without changing the C. It takes the rebuilt object for a
source only when that adds placements and keeps every placement, size and reference of the
Japanese object. Such a function can be longer than its Japanese twin. It earns credit only
through the same placement, reference and link checks.

Neighbour placement normally needs exactly one fitting entry point between the two nearest
placed neighbours. Library wrappers often look alike, so several fit. Such a body is then
placed at its Japanese distance only when the gap is exactly as long as in Japan and every
Japanese candidate in the gap fits at its own Japanese distance.

A short body, such as a system call stub, is too small for the shape checks. Its exact
bytes locate it instead when they are unique in the code of both discs, contain at least
six different byte values and sit at the referenced address. The system call number makes
each stub unique.

A lone reference into the main executable's uninitialized data is confirmed when the
nearest confirmed labels on both sides, at most 0x100 bytes apart in Japan, moved by the
same distance as it did. Equal distances leave no room for a variable added or removed
between them. A lone reference into initialized data passes the same test when, in
addition, every byte from the lower label to the end of the upper one is the same on both
discs. Like the other checks, these give an address only.

A lone pointer table, such as a jump table, a list of step functions or a list of records,
is confirmed by its entries. The one placed function that uses it must be a Japanese
function row. The table is read up to its first zero word on either disc, at most 256
words, and only words that point into the Japanese image count as entries. An entry inside
that function must point to the same place in its regional copy, and an entry at another
placed function to that function's regional copy. An entry into data counts when it moved
as far as the table did, or as far as the nearest label below it that two callers confirm.
At least two entries must check out, and no code entry may disagree. Japan keeps some
gameplay tables in the main executable's data. Such a table is read from there.

Japan also pools some gameplay constants in the main executable, where a regional object
keeps its own copy in the overlay. Such a lone constant is confirmed when its regional
address holds the same non-zero word as the Japanese original. When the Japanese word
points into the gameplay overlay, the regional word must instead have moved as far as the
nearest label two callers confirm. That label may sit at the Japanese target or at most
0x100 bytes below it.

Lone data in the gameplay overlay, the main executable or another overlay can also be
confirmed by the words around it. Every word
that points into its own image is masked on both discs, so pointer tables compare equal
although their targets moved. A window of 2, 4 or 8 words on each side of the label, with
at least four different words and three that are neither masked nor zero, must occur once
in that module's data on each disc, around the referenced regional address.

A lone pointer variable, such as the one to a CRI library's version text, is confirmed when the text it points to is
the same on both discs, at least 16 characters long and there only once, with one pointer to it.

A function of the main executable counts as handwritten, and so stays out of the total, when its code is that of a
routine that is handwritten on the Japanese discs (less what the linker fills in). A short routine must be the same to
the bit, and at least 5 instructions long. Four routines per disc have no such twin in Japan and are listed by the hash
of their code in `tools/region_functions.py` (`ASSEMBLY`), with the evidence that they were written in assembly:
a later version of Sony's `_copyRefImage`, and three sine and cosine routines for the vector unit.

A function that the skip list keeps out of the files both games share still counts when a game's own file builds it.
DNAS is the exception: it is in no report.

Two functions can hand one symbol two addresses when a version's own branch calls something else but gives the same
instructions. The build whose references agree with the other functions is then the one that counts.

The US and PAL builds of File 1 have 0x20 more bytes in each item cell of the in-game menu
(`include/menu_ver.h`), so the menu state past its 81 cells is 0xA20 bytes further on. The
PAL layout build includes it. The gameplay C is also compiled with `-DVERSION_F1_US` for
the two US discs. As for PAL, a whole source file takes that build only when it adds
placements and keeps every earlier one.

The US and PAL builds of File 2 have the same larger item cell. Their gameplay C is also
compiled with `-DVERSION_F2_US` or `-DVERSION_F2_PAL`, and a whole source file takes that
build under the same rule. PAL File 2 script handlers that read their arguments once each
and in order step through the list (`SCR_NEXT` in `include/script_args.h`), where the other
builds index it from the start. The PAL disc is also the later build: where a Japanese gameplay
file needs the March 2003 compiler (`mwcps2-3.0b38`), the PAL code fits the July one (`3.0b52`) at the
same options, so `us_gameplay.py` tries each such file with it under the same whole-file rule.

Many gameplay files view an enemy through their own padding. Where a pad runs across 0xB1C,
its ends are written `VER(o, o)`, so the PAL enemy variant (`PAL_ENEMY_VER`) moves them as
it moves the shared enemy fields. Every other build reads the same numbers as before. The
File 1 player and partner files do the same for characters with `CHR(o)` (`include/ver.h`),
which follows the PAL character layout: 0x18 more after 0xB1C, 0x10 from 0xBE8.

The menus use `include/menu_ver.h` for what the regions changed. `PAD_OK` and `PAD_BACK` are the
confirm and back buttons, which differ in all three regions. `JP_US(jp, us)` is a US-only
constant, mostly a text position, and `JP_WEST(jp, west)` is one that the US and PAL builds share.

The gameplay checks take a label's Japanese address from the symbol lists, or, for a label
the C defines, from the Japanese link map.

The disc checks run up to four passes. A label confirmed in one pass counts like a label
with two callers in the next, so it can bracket or anchor a neighbour.

MW writes each address as a high half and a low half relocated side by side. GCC follows
the MIPS ABI instead: several high halves can share the next low half, and a later low half
can reuse the high half before it. The verifier reads both forms. Every high half must be
paired, and each pair gives the same address for its symbol as every other reference.

The GCC libraries call static helpers through a section symbol such as `.text.helper`.
The verifier reads that as a call to the helper in the same object. The caller then
counts only if the helper is placed and linked from that same object.

For US File 1 the rebuild also defines `VERSION_F1_US`. The US network front-end record
has 8 more bytes after offset 0x457 and 0x50 more before 0xF0A (`include/netwk_front.h`).
The File 2 US and PAL front-end records have the same 8 extra bytes and 0x70 more before
0xF0A. Their rebuilds define `NETFRONT_REGIONAL`. `NETFRONT_US()` in `include/netwk_ver.h`
applies the same gaps to the other views of that work area (the room list and rankings). PAL File 1 rebuilds define
`VERSION_F1_PAL` the same way. Only the regional rebuild uses
these defines, so the Japanese objects do not change.

The File 2 US and PAL rebuilds also define `VERSION_F2_US` or `VERSION_F2_PAL`. Their lobby
sends File 1's server command numbers (`LBS_CMD`), keys a member by a 16-byte id and a
target by its name, and keeps the tail of the File 2 front-end work at other offsets
(`NF2()` in `include/netwk_f2.h`; `F2_WEST`, `F2_REG` and `F2_US` in `include/netwk_ver.h`
choose a value by disc).

For a field with only one caller, the verifier checks selected offsets in the enemy, options,
game state and scene flag records. The record base and a second member must each have one
address supported by at least two other callers. Their spacing and the field offset must
agree with the Japanese layout for that game, including File #2’s larger options record.
This check can verify a relocation in code. It earns no data credit.

File 1 PAL uses a later layout for some actors. For example, the zone check reads the
enemy scene flag at offset 0xBC1 instead of 0xBA9. With `VERSION_F1_PAL`, `include/enemy.h`
moves every File 1 enemy field after 0xB1C by 0x18 and pads the record to 0xDB0, the
stride of the PAL enemy pool. The old-name view of the same record
(`include/old_names/thing.h`) moves the same way. For shared gameplay files the verifier
also tests the same functions compiled with File #2’s layout. It uses one object per file
and keeps the later layout only when it adds a placement and preserves every previous
placement, size and reference in that file. Every credited function must already match
Japanese File 1 and pass the final PAL link.

File 1 PAL also has a distinct player array. The room count script advances 0x10F0 bytes
per character. Relative to Japan, the character ID and status move by 0x18 and the item in
hand by 0x10. The verifier tries this layout (`VERSION_F1_PAL`) on every File 1 gameplay
file, and `region_objects.py` uses it in the PAL rebuild of the other modules, such as the
computer partner's code in SINGLE.BIN. Both views of the player structure have
compile-time offset checks. The same whole-file placement rules apply. The NPCs share the
player's fields and move with them: the PAL NPC pool advances by 0x1180 and keeps `held`
at 0xFC4.

Some File 1 code reaches enemy fields through `VER(f1, f2)` offsets instead of the record.
Enemy types often do this in their own header. For PAL File 1 the verifier therefore also
builds every gameplay file with `PAL_ENEMY_VER`, which moves every `VER` value between
0xB1C and 0xD90 by 0x18. A file keeps this third build only under the same whole-file
rule, and a file that does not compile this way keeps its other builds.

Both tools accept individual release IDs. Without arguments, `us_gameplay.py` builds the
three US versions and `region_objects.py` checks all five regional versions.

PAL File #2 advances the message pointer while reading the four state bytes of a room
mark. The verifier builds the whole `player_4.c` file with `VERSION_F2_PAL` for that disc.
It checks the mark queue address against the eight face motion slots before the queue
and the mark registry after it. Both must have at least two other callers. The queue
occupies 0x148 bytes on both discs. Only the linked code earns credit for this check.

The private evidence is under `build/us/`, `build/pal/` and `build/regions/`. Staging reads
the corresponding discs and evidence. It writes function metadata and hashes to the regional
CSVs, `*.functions.csv`, `*.objects.json`, `*.regional.json`, `us.json` and `pal.json` under `config/progress/`. The Japanese and
regional manifests record each linked switch table by function, address and size. A function
can own more than one table. The verifier checks the bounds and excludes overlaps.
The two staging flags can run separately. Rebuild both regions whenever the shared inputs
change. To reproduce the five reports without discs, run `python -I tools/region_progress.py`.

For a fresh Linux build from a Windows checkout in WSL, run
`bash tools/verify_retail.sh --all-regions`. It copies the private evidence back to the checkout.
There, run `python tools/bytematch.py stage` followed by
`python tools/region_progress.py --stage-us --stage-pal`. The older `--us` option still
checks just the Japanese and US releases.

### Functions that rest on a lone reference

The checks above want every address a function refers to confirmed a second time: by another placed
function, by the function that lives there, or by the disc's own bytes. Since 27 December 2026 one
case is credited without that second use. The project's owner chose this after seeing the numbers below.

A function is credited on a lone reference when all of this holds:

- Its compiled code fits exactly one place on the disc. Every bit outside the address fields agrees there,
  and nowhere else.
- No other placed function puts the same label at a different address. A label seen at two addresses is
  a conflict, and earns nothing, as before.
- It links to the disc's bytes with the addresses read from that one place, like every other credited function.

Code that fits several places keeps the stricter check. That covers repeated and short bodies, and
everything placed by its callers or its neighbours. A lone reference also confirms nothing for anyone
else: it is not written to `confirmed.json` and is no evidence for another function or module.

These functions are counted apart, so the step in the numbers reads as a change of rule and not as new
matches. `us_gameplay.py` lists their names under `lone` in `matches.json`, `region_objects.py` under `lone`
in each module of `objects.json`, and staging copies both to `config/progress`. The PROGRESS.md table shows
their number per disc in its own column, inside the matching count. Nothing marks them by hand: when a
second use turns up, the function leaves the list on the next run and stays matched.

What the rule can and cannot get wrong:

- It cannot credit code that differs. The function's own bytes are compared in full.
- It could name a label wrongly: the code would be right, and the address real, but the Japanese name given
  to that address would belong to something else. That needs a function whose whole body matches while one
  of its references points at a different thing than in Japan.
- To see how likely that is, `tools/gameplay_uncredited.py` takes every label that two or more placed
  gameplay functions refer to, and asks how often one use, taken alone, names another address than the rest.
  On the gameplay of the three File 1 discs, 1 or 2 uses of about 8,100 to 8,750 per disc disagree (PAL File 1: 2 of 8,103; US File 1 v1.01: 1 of 8,752; v2.00: 1 of 8,735).
  Every disagreement is a case the tools already treat on purpose: a float constant that Japan pools and the
  regional builds keep in two copies, and a second copy of `strlen` in another library.
- The test has a limit. The labels it can measure are the ones with several uses, mostly common globals. The
  labels this rule accepts have one use, mostly a file's own data or a helper called once, and nothing
  measures those directly.

`python -I tools/gameplay_uncredited.py <version>` sorts the gameplay functions a disc does not credit by
reason and prints that test.

### Functions that only the US or PAL discs have

Some regional code has no Japanese counterpart, such as the lobby client of the US discs, which talks to another
server. The first two commands above cannot credit it, because they place Japanese functions. Its source is in
`regional/`, outside the Japanese build, and `config/regional/<version>.csv` says where its functions are on a disc:

```
module,address,name,source
netwk,0x5866D0,SomeFunction,regional/online/some_file.c
netwk,0x622040,.rodata.SomeFunction,regional/online/some_file.c
netwk,0x643E10,CnetSys_w,
```

A row with a source is a function of that file, or a data section of its object when the name starts with a dot.
A row without one gives a label an address. One source can be listed for several discs.

`tools/region_only.py` compiles each source as that disc's build does (`VERSION_F1_US`, `VERSION_F1_PAL`,
`VERSION_F2_US` or `VERSION_F2_PAL` is defined) and links the listed sections at the listed addresses. A function
counts when all of this holds:

- Its address is the start of a function the disc's lists already have without a match, so no total moves.
- The linked bytes equal the disc's for the whole function, with only zero padding up to the next function.
- Every data section of the object that the function refers to is listed and equals the disc's bytes too.

A reference resolves to the address the list gives the name, or else to the address where the verified links put a
Japanese-named function or label. A name with neither links as address zero, so the function cannot match. The
tool prints each listed function that did not verify, with the first address that differs.

A source whose first line is `// cc: ee-gcc2.96 -O0 ...` is compiled with that ee-gcc and those flags. The US and
PAL discs' network library in `regional/network/` is built this way. Its `$gp`-relative references use the disc's own
`$gp`. A variable the source declares without a value has no bytes on the disc, so it takes the address of its label.

Staging writes the verified functions to `config/progress/<version>.regional.json`, apart from the functions with
Japanese names in `<version>.csv` and `<version>.objects.json`. The record holds hashes of the list, each source
with the `regional/` headers it includes, and the build's inputs, so a change to any of them needs a new run. In the reports these functions count as matched,
their source file is never reported as complete, and the PROGRESS.md table shows their number in its own column.

### How the US and PAL functions are counted

There are two function counts, and they differ on purpose.

- **ByteMatch** counts every function in the report, as it does for Japan. That includes
  hand-written routines. DNAS is left out.
- **The US and PAL table in [PROGRESS.md](../PROGRESS.md)** follows the rules of the Japanese
  tables beside it. It leaves out hand-written routines and those library copies.

| Number | Where it comes from |
| --- | --- |
| Matching | Measured. Each function is linked and compared with the disc. |
| Total outside DNAS | Estimated. `tools/region_functions.py` finds the starts by following the code. |
| DNAS total | Assumed from the Japanese lists: 29 in netdnas (File 1) and 9 in insdnas (File 2). |
| Left | The total less the matching functions, so also an estimate. |
| Resting on a lone reference | Measured. Part of the matching count, shown apart because it comes from a rule and not from new source. |

An estimated total is fixed for a disc, apart from a start that a new match shows to be wrong.
`--stage-us --stage-pal` together update the matching numbers, write the unmatched functions to
`config/progress/<version>.functions.csv` and rewrite the PROGRESS.md table. Commit all of them.
In a rebase conflict, take either side of the generated files and run the staging steps again.
The evidence records a hash of the tools, so rerun `us_gameplay.py` after changing
`region_functions.py` or `region_progress.py`.

To check the method itself, run `python -I tools/region_functions.py` with both Japanese discs
in `orig/`. It prints the functions missed and the extra ones for each program. Most of the
extra ones in File 2 follow a jump through a table, where the Japanese list seems to count two
functions as one.

### Where the regional gaps are

What still keeps US and PAL functions that match in Japan from earning credit, largest
first:

- The US lobby client (`include/online/cnet_outbreak.h`, the cnlbs code in netwk) has a
  very different work area in US, with member sizes such as 0x160 against 0x440. About 250
  functions wait on a mapped US layout. It is a newer library build: its function order and
  bodies differ too, so it needs fresh decompilation of the US code, not a layout macro.
  Many lobby screens already link exactly in US but stay uncredited because their only
  call into this library has no second witness (cnLBS_Send_ChatBinaryTU for
  send_match_data_to_members, cnLBS_Get_RoomMemberList for func_005AD680, the
  cnLBS_RoomEntry and func_0055B020 calls of func_005AE130).
- The US File 1 lobby screens are mapped with `NFU()`, `US_F1()`, `NETFRONT_US()` and the
  layout macros of `include/netwk_ver.h`, `netwk_front.h` and `capcom/net_save.h`. In
  SLUS_207.65, ids are 0x10 bytes and keyed by their second half (`NET_ID_LEN`,
  `NET_KEY_OFS`), friend rows are 0x38 bytes, room records 0x3B0, the save is 0x1D7C bytes,
  results are passed by address (`NET_RES`), and a new step runs before each leave request
  (`func_us_00580420`, `NET_ROOMS_STEP`). To find the next candidates, look for lobby
  functions whose shape matches in US but are not yet credited. Then diff each against the
  US code and read why the placement refused it. Some known near misses still differ in
  code, not layout:
  - func_00540240 calls another function in US.
  - start_game_from_lobby and clr_move_work call main's 0x1B4A20, which has no US name yet.
  - init_member_id_keyboard passes different SoftKeyboard_set arguments.
  - LoginPad_Held reads its pad at 0x10, not 0x8.
  - SessionSlot_RunPick, draw_settings_screen, func_005429B0, run_chat_line and Html_Comment
    are 7 to 20% longer.
  - Avatar_RunEntry has a different switch.
  - func_005A3A40 differs only in its register allocation.
- Lobby passes that built exactly but gained nothing on their own: the match-data hand-off
  layout (waiting on its library call) and centring the US text in draw_tagged_text_modal
  and func_00552880 (`* US_F1(0xA, 0x14) / 2 / 2`; set aside).
- PAL main replaces the memory card, libmc2 and font code. The US and PAL demo overlay
  (menus, collection screens) differs in code, and its string tables moved by uneven
  amounts.
- Lone references remain where the code fits several places. A function whose code fits one
  place only is now credited on a lone reference and counted apart (see "Functions that rest
  on a lone reference").
- The remaining PAL gameplay differences are enemy and character fields declared as named
  members in local views, not padding. Those views need `VER()` or `CHR()` member by member.

## Continuous integration

On a push to this fork's `main`, GitHub Actions checks the metadata against the inputs,
regenerates the Japanese objdiff v2 JSON and compares both SHA-256 hashes with the local results.
CI has no discs and cannot independently verify the retail link. It checks all three US and both
PAL reports against their hashes and uploads only
`report.json` in each of seven `<version>_report` artifacts, following the
[ByteMatch artifact format](https://bytematch.dev/docs/getting-started). A stale source digest,
unexpected fields, overlapping functions or a changed report hash stop publication.
