// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libipu > libipu_1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libipu/libipu.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define setD4_CHCR write_ipu_to_dma_control_for_initialization_with_interrupt_guard_candidate
#include "sdk/libipu.h"
#include "sdk/libkernl.h"
#define D4_CHCR (*(volatile unsigned int *)0x1000b400)
#define D_ENABLER (*(volatile unsigned int *)0x1000f520)
#define D_ENABLEW (*(volatile unsigned int *)0x1000f590)
#define D_ENABLE_CPND 0x10000

// src: DW4 src/sony/libipu/libipu.c setD4_CHCR
void setD4_CHCR(unsigned int chcr)  {
    int intr = DIntr();

    D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
    D4_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
    if (intr) EIntr();
}
