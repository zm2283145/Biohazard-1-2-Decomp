# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,638 | 164 | 14,473 (100.0%) | 1 |
| File 2 | 15,622 | 167 | 15,454 (100.0%) | 1 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,196 / 5,196 (100.0%) | 0 | 5,289 / 5,289 (100.0%) | 0 | 164 / 167 |
| game | gameplay: enemies, items, scenarios | 4,558 / 4,559 (100.0%) | 1 | 5,260 / 5,261 (100.0%) | 1 | 0 / 0 |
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
| Capcom game code | 9,316 / 9,317 (100.0%) | 1 | 10,207 / 10,208 (100.0%) | 1 | 2 / 4 |
| CRI ADX and Sofdec | 2,890 / 2,890 (100.0%) | 0 | 2,892 / 2,892 (100.0%) | 0 | 2 / 2 |
| HTTPS library | 1,551 / 1,551 (100.0%) | 0 | 1,551 / 1,551 (100.0%) | 0 | 0 / 0 |
| Sony runtime libraries | 653 / 653 (100.0%) | 0 | 652 / 652 (100.0%) | 0 | 162 / 165 |
| Sony DNAS | 28 / 28 (100.0%) | 0 | 40 / 40 (100.0%) | 0 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 112 / 112 (100.0%) | 0 | 0 / 0 |
<!-- /progress -->

### US and PAL

<!-- region progress -->
| Disc | Functions (estimate) | Matching | Left (estimate) | Gameplay matching | Gameplay left (estimate) |
|---|---|---|---|---|---|
| US File 1 v1.01 | 14,659 | 12,787 (87.2%) | 1,872 | 4,250 (93.2%) | 309 |
| US File 1 v2.00 | 14,669 | 12,650 (86.2%) | 2,019 | 4,244 (93.1%) | 315 |
| US File 2 | 15,710 | 12,702 (80.9%) | 3,008 | 4,520 (85.8%) | 745 |
| PAL File 1 | 9,926 | 8,744 (88.1%) | 1,182 | 3,970 (87.6%) | 562 |
| PAL File 2 | 15,339 | 11,519 (75.1%) | 3,820 | 4,197 (79.7%) | 1,072 |
<!-- /region progress -->

These discs have no function list, so the totals are estimates. `tools/region_functions.py` finds where each function
starts by following the code. On the Japanese discs the same method lands within 20 functions of the lists above.
Hand-written functions and the second copies of the HTTPS library inside DNAS are left out here too. DNAS's own functions
(at most 38 per disc) are taken from the Japanese lists, because that code is scrambled. PAL File 1 has no online programs.
`tools/region_progress.py` writes the table when both regions are staged.

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
