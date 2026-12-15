// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tlbfunc_4.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/tlbfunc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "sdk/libkernl.h"

typedef unsigned int u_int;

// src: DW4 src/sony/libkernl/tlbfunc.c iGetTLBEntry
int iGetTLBEntry(int index, u_int *pagemask, u_int *hi, u_int *lo0, u_int *lo1)  {
    __asm__("li $3, -87\n\tsyscall");
}
