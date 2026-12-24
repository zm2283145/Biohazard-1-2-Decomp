# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,647 | 164 | 14,223 (98.2%) | 260 |
| File 2 | 15,628 | 167 | 14,498 (93.8%) | 963 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,192 / 5,197 (99.9%) | 5 | 5,284 / 5,294 (99.8%) | 10 | 164 / 167 |
| game | gameplay: enemies, items, scenarios | 4,336 / 4,560 (95.1%) | 224 | 4,340 / 5,254 (82.6%) | 914 | 0 / 0 |
| netwk | online lobby and networking | 2,373 / 2,386 (99.5%) | 13 | 2,382 / 2,396 (99.4%) | 14 | 0 / 0 |
| nethttp | HTTPS library | 1,548 / 1,552 (99.7%) | 4 | 1,548 / 1,552 (99.7%) | 4 | 0 / 0 |
| single | offline mode | 326 / 329 (99.1%) | 3 | 345 / 348 (99.1%) | 3 | 0 / 0 |
| submain | helper code | 184 / 190 (96.8%) | 6 | 184 / 191 (96.3%) | 7 | 0 / 0 |
| demo | title and demo screens | 169 / 172 (98.3%) | 3 | 306 / 312 (98.1%) | 6 | 0 / 0 |
| netaq | network extras | 67 / 68 (98.5%) | 1 | 70 / 72 (97.2%) | 2 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 7 / 9 (77.8%) | 2 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 9,071 / 9,323 (97.3%) | 252 | 9,265 / 10,207 (90.8%) | 942 | 2 / 4 |
| CRI ADX and Sofdec | 2,889 / 2,890 (100.0%) | 1 | 2,891 / 2,893 (99.9%) | 2 | 2 / 2 |
| HTTPS library | 1,548 / 1,552 (99.7%) | 4 | 1,548 / 1,552 (99.7%) | 4 | 0 / 0 |
| Sony runtime libraries | 652 / 654 (99.7%) | 2 | 650 / 655 (99.2%) | 5 | 162 / 165 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 39 / 42 (92.9%) | 3 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 105 / 112 (93.8%) | 7 | 0 / 0 |
<!-- /progress -->

### US and PAL

<!-- region progress -->
| Disc | Functions (estimate) | Matching | Left (estimate) | Gameplay matching | Gameplay left (estimate) |
|---|---|---|---|---|---|
| US File 1 v1.01 | 14,659 | 12,121 (82.7%) | 2,538 | 4,024 (88.3%) | 535 |
| US File 1 v2.00 | 14,669 | 11,982 (81.7%) | 2,687 | 4,018 (88.1%) | 541 |
| US File 2 | 15,710 | 11,299 (71.9%) | 4,411 | 3,675 (69.8%) | 1,590 |
| PAL File 1 | 9,926 | 8,215 (82.8%) | 1,711 | 3,695 (81.5%) | 837 |
| PAL File 2 | 15,339 | 10,277 (67.0%) | 5,062 | 3,434 (65.2%) | 1,835 |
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
