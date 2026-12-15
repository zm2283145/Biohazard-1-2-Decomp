// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdev > sceDevVif1PutFifo_f2.c */
/* Sony's device library (libdev): writing to VIF1's FIFO.
   From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in LICENSE beside this file):
   src/game/libdev/sceDevVif1PutFifo.c. */
#include "sdk/libdev/common_6.h"
#include "sdk/libdev/libdev_internal.h"

typedef u32 u_long128 __attribute__((mode(TI)));

/* Writes quadwords to VIF1's FIFO until it is full and returns how many were written. */
// src: KFIV src/game/libdev/sceDevVif1PutFifo.c sceDevVif1PutFifo
int sceDevVif1PutFifo(u_long128 *source, int quadword_count) {
    int written = 0;

    while (quadword_count--) {
        if (LIBDEV_REG32(VIF1_STAT) & VIF_STAT_FIFO_FULL) {
            return written;
        }
        *(volatile u_long128 *)VIF1_FIFO = *source++;
        written++;
    }
    return written;
}
