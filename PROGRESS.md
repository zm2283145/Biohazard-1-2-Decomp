# Progress

A function counts as matching when its C rebuilds the original machine code byte for byte. Functions that were written in assembly
from the start are counted apart. "Left" includes
functions with draft C that isn't byte-exact yet. DNAS, Sony's online disc check, is
partly decompiled; its code is reproduced as it is, with nothing bypassed or changed.

<!-- progress -->
| Game | Functions | Hand-written | Matching | Left |
|---|---|---|---|---|
| File 1 | 14,645 | 154 | 13,907 (96.0%) | 584 |
| File 2 | 15,609 | 155 | 13,997 (90.6%) | 1,457 |

Hand-written functions were never C (Sony's kernel call stubs, kernel-register routines, the start code).
They're counted apart: percentages are of the other functions, so 100% can be reached.

### By part of the program

| Part | Contents | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|---|
| main | engine, sound, video, system libraries | 5,124 / 5,206 (98.4%) | 82 | 5,188 / 5,304 (97.8%) | 116 | 154 / 155 |
| game | gameplay: enemies, items, scenarios | 4,257 / 4,559 (93.4%) | 302 | 4,130 / 5,238 (78.8%) | 1,108 | 0 / 0 |
| netwk | online lobby and networking | 2,245 / 2,386 (94.1%) | 141 | 2,257 / 2,395 (94.2%) | 138 | 0 / 0 |
| nethttp | HTTPS library | 1,534 / 1,552 (98.8%) | 18 | 1,534 / 1,552 (98.8%) | 18 | 0 / 0 |
| single | offline mode | 319 / 329 (97.0%) | 10 | 330 / 348 (94.8%) | 18 | 0 / 0 |
| submain | helper code | 174 / 190 (91.6%) | 16 | 174 / 191 (91.1%) | 17 | 0 / 0 |
| demo | title and demo screens | 161 / 172 (93.6%) | 11 | 277 / 312 (88.8%) | 35 | 0 / 0 |
| netaq | network extras | 65 / 68 (95.6%) | 3 | 68 / 72 (94.4%) | 4 | 0 / 0 |
| netdnas | DNAS online disc check (Sony) | 28 / 29 (96.6%) | 1 | 32 / 33 (97.0%) | 1 | 0 / 0 |
| insdnas | DNAS installer (Sony, File 2) | 0 / 0 (—) | 0 | 7 / 9 (77.8%) | 2 | 0 / 0 |

### By kind of code

| Kind | File 1 matching | File 1 left | File 2 matching | File 2 left | Hand-written (File 1 / File 2) |
|---|---|---|---|---|---|
| Capcom game code | 8,793 / 9,320 (94.3%) | 527 | 8,811 / 10,186 (86.5%) | 1,375 | 2 / 4 |
| CRI ADX and Sofdec | 2,866 / 2,892 (99.1%) | 26 | 2,868 / 2,895 (99.1%) | 27 | 0 / 0 |
| HTTPS library | 1,534 / 1,552 (98.8%) | 18 | 1,534 / 1,552 (98.8%) | 18 | 0 / 0 |
| Sony runtime libraries | 649 / 661 (98.2%) | 12 | 636 / 663 (95.9%) | 27 | 154 / 155 |
| Sony DNAS | 28 / 29 (96.6%) | 1 | 39 / 42 (92.9%) | 3 | 0 / 0 |
| Other | 35 / 35 (100.0%) | 0 | 105 / 112 (93.8%) | 7 | 0 / 0 |
<!-- /progress -->

## Left to do

1. Capcom's game code: gameplay, enemies, items, rooms and scenarios. Most of the remaining work.
2. 163 further library matches found in other PS2 decomps (72 for File 1, 91 for File 2), not yet brought in.
3. Near matches needing small fixes: 353 in File 1, 416 in File 2.
4. File 2's own online data layout (it uses File 1's for now).
