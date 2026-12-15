// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > obj_001049E0.gcc_f2.c */
/* Sony's DMA library (libdma): sceDmaSync.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001049E0.gcc.c. */
#include "sdk/libdma_2.h"

void WaitDma(void);

/* Mode 1 tells whether the channel's transfer still runs (its STR bit); any other mode waits for its end and
   gives 0. */
// src: DMC3 src/lib/sdk/obj_001049E0.gcc.c func_00104A60
int sceDmaSync(sceDmaChan *chan, int mode, int timeout) {
    int running;
    if (mode == 1) {
        running = (chan->chcr.word >> 8) & 1;
    } else {
        WaitDma(); /* match: called without the channel; passing it on gives longer code */
        running = 0;
    }
    return running;
}
