// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > kprintf2_0_kputchar.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/kprintf2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl.h"
#define SIO_ISR (*(volatile int *)0x1000F130)
#define SIO_TXFIFO (*(volatile char *)0x1000F180)
#define SIO_ISR_TX_FULL 0x8000

// src: DW4 src/sony/libkernl/kprintf2.c kputchar
int kputchar(int c)  {
    while (SIO_ISR & SIO_ISR_TX_FULL)
        ;
    SIO_TXFIFO = c;
    return c;
}
