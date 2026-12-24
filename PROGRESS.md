# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,647 | 164 | 14,282 (98.6%) | 201 |
| File 2 | 15,628 | 167 | 14,550 (94.1%) | 911 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,194 / 5,197 (99.9%) | 3 | 5,286 / 5,294 (99.8%) | 8 | 164 / 167 |
| game | gameplay: enemies, items, scenarios | 4,370 / 4,560 (95.8%) | 190 | 4,360 / 5,254 (83.0%) | 894 | 0 / 0 |
| netwk | online lobby and networking | 2,385 / 2,386 (100.0%) | 1 | 2,395 / 2,396 (100.0%) | 1 | 0 / 0 |
| nethttp | HTTPS library | 1,550 / 1,552 (99.9%) | 2 | 1,550 / 1,552 (99.9%) | 2 | 0 / 0 |
| single | offline mode | 328 / 329 (99.7%) | 1 | 347 / 348 (99.7%) | 1 | 0 / 0 |
| submain | helper code | 189 / 190 (99.5%) | 1 | 190 / 191 (99.5%) | 1 | 0 / 0 |
| demo | title and demo screens | 171 / 172 (99.4%) | 1 | 311 / 312 (99.7%) | 1 | 0 / 0 |
| netaq | network extras | 67 / 68 (98.5%) | 1 | 71 / 72 (98.6%) | 1 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 8 / 9 (88.9%) | 1 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 9,128 / 9,323 (97.9%) | 195 | 9,314 / 10,207 (91.3%) | 893 | 2 / 4 |
| CRI ADX and Sofdec | 2,889 / 2,890 (100.0%) | 1 | 2,891 / 2,893 (99.9%) | 2 | 2 / 2 |
| HTTPS library | 1,550 / 1,552 (99.9%) | 2 | 1,550 / 1,552 (99.9%) | 2 | 0 / 0 |
| Sony runtime libraries | 652 / 654 (99.7%) | 2 | 650 / 655 (99.2%) | 5 | 162 / 165 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 40 / 42 (95.2%) | 2 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 105 / 112 (93.8%) | 7 | 0 / 0 |
<!-- /progress -->

### US and PAL

<!-- region progress -->
| Disc | Functions (estimate) | Matching | Left (estimate) | Gameplay matching | Gameplay left (estimate) |
|---|---|---|---|---|---|
| US File 1 v1.01 | 14,659 | 12,161 (83.0%) | 2,498 | 4,048 (88.8%) | 511 |
| US File 1 v2.00 | 14,669 | 12,022 (82.0%) | 2,647 | 4,042 (88.7%) | 517 |
| US File 2 | 15,710 | 11,323 (72.1%) | 4,387 | 3,684 (70.0%) | 1,581 |
| PAL File 1 | 9,926 | 8,242 (83.0%) | 1,684 | 3,715 (82.0%) | 817 |
| PAL File 2 | 15,339 | 10,285 (67.1%) | 5,054 | 3,438 (65.2%) | 1,831 |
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
