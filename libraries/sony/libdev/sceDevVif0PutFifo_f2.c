// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVif0PutFifo_f2.c */
/* Sony's device library (libdev): writing to VIF0's FIFO.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/game/libdev/sceDevVif0PutFifo.c. */
#include "sdk/libdev/common_6.h"
#include "sdk/libdev/libdev_internal.h"

typedef u32 u_long128 __attribute__((mode(TI)));

/* Writes quadwords to VIF0's FIFO and returns how many were written. */
// src: KFIV src/game/libdev/sceDevVif0PutFifo.c sceDevVif0PutFifo
int sceDevVif0PutFifo(u_long128 *source, int quadword_count) {
    int written = 0;

    while (quadword_count--) {
        /* @bug: bit 28 is VIF1's "FIFO full" (16 quadwords); VIF0's count field ends at bit 27, so this never stops. */
        if (LIBDEV_REG32(VIF0_STAT) & VIF_STAT_FIFO_FULL) {
            return written;
        }
        *(volatile u_long128 *)VIF0_FIFO = *source++;
        written++;
    }
    return written;
}
