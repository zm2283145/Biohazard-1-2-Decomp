# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,646 | 164 | 14,023 (96.8%) | 459 |
| File 2 | 15,626 | 167 | 14,314 (92.6%) | 1,145 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,171 / 5,197 (99.5%) | 26 | 5,261 / 5,294 (99.4%) | 33 | 164 / 167 |
| game | gameplay: enemies, items, scenarios | 4,275 / 4,559 (93.8%) | 284 | 4,316 / 5,253 (82.2%) | 937 | 0 / 0 |
| netwk | online lobby and networking | 2,278 / 2,386 (95.5%) | 108 | 2,269 / 2,395 (94.7%) | 126 | 0 / 0 |
| nethttp | HTTPS library | 1,534 / 1,552 (98.8%) | 18 | 1,534 / 1,552 (98.8%) | 18 | 0 / 0 |
| single | offline mode | 325 / 329 (98.8%) | 4 | 344 / 348 (98.9%) | 4 | 0 / 0 |
| submain | helper code | 181 / 190 (95.3%) | 9 | 182 / 191 (95.3%) | 9 | 0 / 0 |
| demo | title and demo screens | 166 / 172 (96.5%) | 6 | 301 / 312 (96.5%) | 11 | 0 / 0 |
| netaq | network extras | 65 / 68 (95.6%) | 3 | 68 / 72 (94.4%) | 4 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 7 / 9 (77.8%) | 2 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 8,892 / 9,320 (95.4%) | 428 | 9,102 / 10,201 (89.2%) | 1,099 | 2 / 4 |
| CRI ADX and Sofdec | 2,880 / 2,890 (99.7%) | 10 | 2,882 / 2,893 (99.6%) | 11 | 2 / 2 |
| HTTPS library | 1,534 / 1,552 (98.8%) | 18 | 1,534 / 1,552 (98.8%) | 18 | 0 / 0 |
| Sony runtime libraries | 651 / 654 (99.5%) | 3 | 648 / 655 (98.9%) | 7 | 162 / 165 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 39 / 42 (92.9%) | 3 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 105 / 112 (93.8%) | 7 | 0 / 0 |
<!-- /progress -->

### US and PAL

<!-- region progress -->
| Disc | Functions (estimate) | Matching | Left (estimate) | Gameplay matching | Gameplay left (estimate) |
|---|---|---|---|---|---|
| US File 1 v1.01 | 14,659 | 11,985 (81.8%) | 2,674 | 3,969 (87.1%) | 590 |
| US File 1 v2.00 | 14,669 | 11,847 (80.8%) | 2,822 | 3,963 (86.9%) | 596 |
| US File 2 | 15,710 | 11,196 (71.3%) | 4,514 | 3,650 (69.3%) | 1,615 |
| PAL File 1 | 9,926 | 8,158 (82.2%) | 1,768 | 3,657 (80.7%) | 875 |
| PAL File 2 | 15,339 | 10,207 (66.5%) | 5,132 | 3,413 (64.8%) | 1,856 |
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
