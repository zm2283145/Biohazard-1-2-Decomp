// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > libdma.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libdma/libdma.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libdma_2.h"
#include "sdk/libkernl.h"

// src: DW4 src/sony/libdma/libdma.c memclr
void memclr(char *p, int size) __asm__("bzero");

void memclr(char *p, int size)  {
    int n = size - 1;

    if (size != 0) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != -1);
    }
}
