// cc: ee-gcc2.96 -O1 -G0
/* BOTH GAMES | libraries > sony > not identified > obj_001049E0.gcc.c */
/* Sony's DMA library (libdma): waiting for a channel to finish.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001049E0.gcc.c. */
#define func_00104338 WaitDma
#define func_00104A60 sceDmaSync
#include "sdk/libdma_2.h"

void func_00104338(sceDmaChan *chan);

/* With mode 1, tells whether the channel still runs; otherwise waits for it and returns 0. timeout is not used. */
// src: DMC3 src/lib/sdk/obj_001049E0.gcc.c func_00104A60
int func_00104A60(sceDmaChan *chan, int mode, int timeout) {
    if (mode == 1) {
        return chan->chcr.f.STR;
    }
    func_00104338(chan);
    return 0;
}
