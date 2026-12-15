// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > kprintf2_0_deci2Putchar.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/kprintf2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl.h"
#define DECI2_LINE_MAX 128

extern int count;

extern char linebuf[DECI2_LINE_MAX];

// src: DW4 src/sony/libkernl/kprintf2.c deci2Putchar
void deci2Putchar(int c)  {
    int n = count;

    if (n >= DECI2_LINE_MAX - 2) {
        count = 0;
        linebuf[DECI2_LINE_MAX - 1] = 0;
        kputs(linebuf);
        n = count;
    }
    if (c == '\n') {
        count = 0;
        linebuf[n] = c;
        linebuf[n + 1] = 0;
        kputs(linebuf);
        return;
    }
    count = n + 1;
    linebuf[n] = c;
}
