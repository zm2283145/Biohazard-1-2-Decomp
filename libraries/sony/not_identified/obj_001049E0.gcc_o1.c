// cc: ee-gcc2.96 -O1 -G0
/* BOTH GAMES | libraries > sony > not identified > obj_001049E0.gcc_o1.c */
/* Sony's DMA library (libdma): waiting for a channel to reach an address.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_001049E0.gcc_o1.c. */
#define func_001043A8 WatchDma
#define func_00104A98 sceDmaWatch
#include "sdk/libdma_2.h"

void func_001043A8(sceDmaChan *chan, unsigned int addr, int timeout);

/* With mode 1, tells whether the channel is still below addr; otherwise waits until it is there and returns 0. */
// src: DMC3 src/lib/sdk/obj_001049E0.gcc_o1.c func_00104A98
int func_00104A98(sceDmaChan *chan, unsigned int addr, int mode, int timeout) {
    if (mode == 1) {
        return chan->madr < addr;
    }
    func_001043A8(chan, addr, timeout);
    return 0;
}
