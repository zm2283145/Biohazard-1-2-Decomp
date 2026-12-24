# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,638 | 164 | 14,347 (99.1%) | 127 |
| File 2 | 15,618 | 167 | 14,598 (94.5%) | 853 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,194 / 5,196 (100.0%) | 2 | 5,286 / 5,293 (99.9%) | 7 | 164 / 167 |
| game | gameplay: enemies, items, scenarios | 4,434 / 4,559 (97.3%) | 125 | 4,407 / 5,253 (83.9%) | 846 | 0 / 0 |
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
| Capcom game code | 9,192 / 9,317 (98.7%) | 125 | 9,361 / 10,201 (91.8%) | 840 | 2 / 4 |
| CRI ADX and Sofdec | 2,889 / 2,890 (100.0%) | 1 | 2,891 / 2,893 (99.9%) | 2 | 2 / 2 |
| HTTPS library | 1,551 / 1,551 (100.0%) | 0 | 1,551 / 1,551 (100.0%) | 0 | 0 / 0 |
| Sony runtime libraries | 652 / 653 (99.8%) | 1 | 650 / 654 (99.4%) | 4 | 162 / 165 |
| Sony DNAS | 28 / 28 (100.0%) | 0 | 40 / 40 (100.0%) | 0 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 105 / 112 (93.8%) | 7 | 0 / 0 |
<!-- /progress -->

### US and PAL

<!-- region progress -->
| Disc | Functions (estimate) | Matching | Left (estimate) | Gameplay matching | Gameplay left (estimate) |
|---|---|---|---|---|---|
| US File 1 v1.01 | 14,659 | 12,207 (83.3%) | 2,452 | 4,093 (89.8%) | 466 |
| US File 1 v2.00 | 14,669 | 12,068 (82.3%) | 2,601 | 4,087 (89.6%) | 472 |
| US File 2 | 15,710 | 11,360 (72.3%) | 4,350 | 3,720 (70.7%) | 1,545 |
| PAL File 1 | 9,926 | 8,278 (83.4%) | 1,648 | 3,751 (82.8%) | 781 |
| PAL File 2 | 15,339 | 10,310 (67.2%) | 5,029 | 3,462 (65.7%) | 1,807 |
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
