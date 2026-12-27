# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,638 | 164 | 14,474 (100.0%) | 0 |
| File 2 | 15,622 | 167 | 15,455 (100.0%) | 0 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,196 / 5,196 (100.0%) | 0 | 5,289 / 5,289 (100.0%) | 0 | 164 / 167 |
| game | gameplay: enemies, items, scenarios | 4,559 / 4,559 (100.0%) | 0 | 5,261 / 5,261 (100.0%) | 0 | 0 / 0 |
| netwk | online lobby and networking | 2,385 / 2,385 (100.0%) | 0 | 2,395 / 2,395 (100.0%) | 0 | 0 / 0 |
| nethttp | HTTPS library | 1,551 / 1,551 (100.0%) | 0 | 1,551 / 1,551 (100.0%) | 0 | 0 / 0 |
| single | offline mode | 328 / 328 (100.0%) | 0 | 347 / 347 (100.0%) | 0 | 0 / 0 |
| submain | helper code | 189 / 189 (100.0%) | 0 | 190 / 190 (100.0%) | 0 | 0 / 0 |
| demo | title and demo screens | 171 / 171 (100.0%) | 0 | 311 / 311 (100.0%) | 0 | 0 / 0 |
| netaq | network extras | 67 / 67 (100.0%) | 0 | 71 / 71 (100.0%) | 0 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 28 (100.0%) | 0 | 32 / 32 (100.0%) | 0 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 8 / 8 (100.0%) | 0 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 9,317 / 9,317 (100.0%) | 0 | 10,208 / 10,208 (100.0%) | 0 | 2 / 4 |
| CRI ADX and Sofdec | 2,890 / 2,890 (100.0%) | 0 | 2,892 / 2,892 (100.0%) | 0 | 2 / 2 |
| HTTPS library | 1,551 / 1,551 (100.0%) | 0 | 1,551 / 1,551 (100.0%) | 0 | 0 / 0 |
| Sony runtime libraries | 653 / 653 (100.0%) | 0 | 652 / 652 (100.0%) | 0 | 162 / 165 |
| Sony DNAS | 28 / 28 (100.0%) | 0 | 40 / 40 (100.0%) | 0 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 112 / 112 (100.0%) | 0 | 0 / 0 |
<!-- /progress -->

### US and PAL

<!-- region progress -->
| Disc | Functions (estimate) | Matching | Of those, only on this region's discs | Of those, resting on a lone reference | Left (estimate) | Gameplay matching | Gameplay left (estimate) |
|---|---|---|---|---|---|---|---|
| US File 1 v1.01 | 14,623 | 14,011 (95.8%) | 503 | 403 | 612 | 4,479 (98.2%) | 80 |
| US File 1 v2.00 | 14,633 | 13,890 (94.9%) | 503 | 406 | 743 | 4,475 (98.2%) | 84 |
| US File 2 | 15,674 | 14,640 (93.4%) | 556 | 543 | 1,034 | 5,080 (96.5%) | 185 |
| PAL File 1 | 9,890 | 9,479 (95.8%) | 116 | 265 | 411 | 4,397 (97.0%) | 135 |
| PAL File 2 | 15,303 | 13,616 (89.0%) | 606 | 519 | 1,687 | 4,850 (92.0%) | 419 |
<!-- /region progress -->

These discs have no function list, so the totals are estimates. `tools/region_functions.py` finds where each function
starts by following the code. On the Japanese discs the same method lands within 20 functions of the lists above.
Hand-written functions and the second copies of the HTTPS library inside DNAS are left out here too. DNAS's own functions
(at most 38 per disc) are taken from the Japanese lists, because that code is scrambled. PAL File 1 has no online programs.
The fourth column counts the matching functions that have no Japanese counterpart (`tools/region_only.py`).
The fifth counts the matching functions that refer to an address nothing else confirms. They are credited because
their code fits exactly one place on the disc (see [docs/BYTEMATCH.md](docs/BYTEMATCH.md)).
`tools/region_progress.py` writes the table when both regions are staged.

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
