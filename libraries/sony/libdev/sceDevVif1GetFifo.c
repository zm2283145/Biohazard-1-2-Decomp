// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libdev > sceDevVif1GetFifo.c */
/* From King's Field IV's decomp (Voicedrew11/kfiv-decomp, MIT; its licence is in the LICENSE of this library's folder): src/game/libdev/sceDevVif1GetFifo.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#include "sdk/libdev/common_6.h"
#include "sdk/libdev/libdev_internal.h"

typedef u32 u_long128 __attribute__((mode(TI)));

// src: KFIV src/game/libdev/sceDevVif1GetFifo.c sceDevVif1GetFifo
int sceDevVif1GetFifo(u_long128 *destination, int quadword_count) {
    int read_count = 0;

    while (quadword_count--) {
        if (!(LIBDEV_REG32(VIF1_STAT) & VIF_STAT_FIFO_COUNT_MASK)) {
            return read_count;
        }
        *destination++ = *(volatile u_long128 *)VIF1_FIFO;
        read_count++;
    }
    return read_count;
}
