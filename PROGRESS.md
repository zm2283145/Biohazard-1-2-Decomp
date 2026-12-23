# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,646 | 155 | 13,960 (96.3%) | 531 |
| File 2 | 15,609 | 155 | 14,075 (91.1%) | 1,379 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,125 / 5,206 (98.4%) | 81 | 5,188 / 5,304 (97.8%) | 116 | 154 / 155 |
| game | gameplay: enemies, items, scenarios | 4,275 / 4,559 (93.8%) | 284 | 4,195 / 5,238 (80.1%) | 1,043 | 0 / 0 |
| netwk | online lobby and networking | 2,278 / 2,386 (95.5%) | 108 | 2,269 / 2,395 (94.7%) | 126 | 0 / 0 |
| nethttp | HTTPS library | 1,534 / 1,552 (98.8%) | 18 | 1,534 / 1,552 (98.8%) | 18 | 0 / 0 |
| single | offline mode | 320 / 329 (97.3%) | 9 | 331 / 348 (95.1%) | 17 | 0 / 0 |
| submain | helper code | 174 / 190 (91.6%) | 16 | 174 / 191 (91.1%) | 17 | 0 / 0 |
| demo | title and demo screens | 161 / 172 (93.6%) | 11 | 277 / 312 (88.8%) | 35 | 0 / 0 |
| netaq | network extras | 65 / 68 (95.6%) | 3 | 68 / 72 (94.4%) | 4 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 7 / 9 (77.8%) | 2 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 8,845 / 9,320 (94.9%) | 475 | 8,889 / 10,186 (87.3%) | 1,297 | 2 / 4 |
| CRI ADX and Sofdec | 2,866 / 2,892 (99.1%) | 26 | 2,868 / 2,895 (99.1%) | 27 | 0 / 0 |
| HTTPS library | 1,534 / 1,552 (98.8%) | 18 | 1,534 / 1,552 (98.8%) | 18 | 0 / 0 |
| Sony runtime libraries | 649 / 661 (98.2%) | 12 | 636 / 663 (95.9%) | 27 | 154 / 155 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 39 / 42 (92.9%) | 3 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 105 / 112 (93.8%) | 7 | 0 / 0 |
<!-- /progress -->

### US and PAL

<!-- region progress -->
| Disc | Functions (estimate) | Matching | Left (estimate) | Gameplay matching | Gameplay left (estimate) |
|---|---|---|---|---|---|
| US File 1 v1.01 | 14,659 | 11,925 (81.3%) | 2,734 | 3,965 (87.0%) | 594 |
| US File 1 v2.00 | 14,669 | 11,786 (80.3%) | 2,883 | 3,959 (86.8%) | 600 |
| US File 2 | 15,710 | 11,008 (70.1%) | 4,702 | 3,542 (67.3%) | 1,723 |
| PAL File 1 | 9,926 | 8,107 (81.7%) | 1,819 | 3,655 (80.6%) | 877 |
| PAL File 2 | 15,339 | 10,046 (65.5%) | 5,293 | 3,309 (62.8%) | 1,960 |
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
