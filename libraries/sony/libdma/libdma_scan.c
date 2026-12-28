// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libdma > libdma_scan.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libdma/libdma.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libdma_2.h"
#include "sdk/libkernl.h"
#define D_CHCR_STR 0x100

unsigned int sceDmaPause(sceDmaChan *d);

/* Spins while the channel runs; after about 16M polls it reports and pauses it. */

char D_00219378[24] = "libdma: sync timeout\n";

// src: DW4 src/sony/libdma/libdma.c WaitDma
void WaitDma(sceDmaChan *d)  {
    int n = 0x1000000;

    while (*(volatile unsigned int *)&d->chcr.word & D_CHCR_STR) {
        if (--n < 0) {
            scePrintf(D_00219378 /* "libdma: sync timeout\n" */);
            sceDmaPause(d);
        }
    }
}

unsigned int sceDmaPause(sceDmaChan *d);
