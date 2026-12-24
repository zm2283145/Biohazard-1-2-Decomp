# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,646 | 164 | 14,150 (97.7%) | 332 |
| File 2 | 15,627 | 167 | 14,448 (93.5%) | 1,012 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,171 / 5,197 (99.5%) | 26 | 5,261 / 5,294 (99.4%) | 33 | 164 / 167 |
| game | gameplay: enemies, items, scenarios | 4,291 / 4,559 (94.1%) | 268 | 4,321 / 5,253 (82.3%) | 932 | 0 / 0 |
| netwk | online lobby and networking | 2,373 / 2,386 (99.5%) | 13 | 2,382 / 2,396 (99.4%) | 14 | 0 / 0 |
| nethttp | HTTPS library | 1,548 / 1,552 (99.7%) | 4 | 1,548 / 1,552 (99.7%) | 4 | 0 / 0 |
| single | offline mode | 325 / 329 (98.8%) | 4 | 344 / 348 (98.9%) | 4 | 0 / 0 |
| submain | helper code | 181 / 190 (95.3%) | 9 | 182 / 191 (95.3%) | 9 | 0 / 0 |
| demo | title and demo screens | 166 / 172 (96.5%) | 6 | 301 / 312 (96.5%) | 11 | 0 / 0 |
| netaq | network extras | 67 / 68 (98.5%) | 1 | 70 / 72 (97.2%) | 2 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 7 / 9 (77.8%) | 2 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 9,007 / 9,322 (96.6%) | 315 | 9,225 / 10,206 (90.4%) | 981 | 2 / 4 |
| CRI ADX and Sofdec | 2,880 / 2,890 (99.7%) | 10 | 2,882 / 2,893 (99.6%) | 11 | 2 / 2 |
| HTTPS library | 1,548 / 1,552 (99.7%) | 4 | 1,548 / 1,552 (99.7%) | 4 | 0 / 0 |
| Sony runtime libraries | 652 / 654 (99.7%) | 2 | 649 / 655 (99.1%) | 6 | 162 / 165 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 39 / 42 (92.9%) | 3 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 105 / 112 (93.8%) | 7 | 0 / 0 |
<!-- /progress -->

### US and PAL

<!-- region progress -->
| Disc | Functions (estimate) | Matching | Left (estimate) | Gameplay matching | Gameplay left (estimate) |
|---|---|---|---|---|---|
| US File 1 v1.01 | 14,659 | 12,059 (82.3%) | 2,600 | 3,983 (87.4%) | 576 |
| US File 1 v2.00 | 14,669 | 11,921 (81.3%) | 2,748 | 3,977 (87.2%) | 582 |
| US File 2 | 15,710 | 11,261 (71.7%) | 4,449 | 3,657 (69.5%) | 1,608 |
| PAL File 1 | 9,926 | 8,169 (82.3%) | 1,757 | 3,668 (80.9%) | 864 |
| PAL File 2 | 15,339 | 10,247 (66.8%) | 5,092 | 3,419 (64.9%) | 1,850 |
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
