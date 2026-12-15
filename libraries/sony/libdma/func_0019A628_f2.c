// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > func_0019A628_f2.c */
/* Sony's DMA library (libdma): sceDmaReset.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/ntgui2eu/sdk/libusbkb/func_0019A628.c. */
#include "sdk/libdma_2.h"
#define D_CTRL (*(volatile int *)0x1000E000)
#define D_STAT (*(volatile int *)0x1000E010)

extern sceDmaChan *dch[10];
extern int isclr[10];

void memclr(void *p, int n);
int sceDmaPutEnv(sceDmaEnv *env);

/* Clears the registers of every channel that isclr marks, the interrupt flags and the settings. Mode 1 switches the
   controller on again. Returns whether it was on. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019A628.c func_0019A628
int sceDmaReset(int mode) {
    sceDmaEnv env;
    int old;
    int i;

    old = D_CTRL & 1;
    for (i = 0; i < 10; i++) {
        if (isclr[i] != 0) {
            sceDmaChan *ch = dch[i];
            ch->chcr.word = 0;
            ch->tadr = 0;
            ch->madr = 0;
            ch->as1 = 0;
            ch->as0 = 0;
            ch->sadr = 0;
        }
    }

    D_STAT = 0xFF1F;
    *(int *)&D_STAT = D_STAT & 0xFF1F0000; /* match: this one write is not volatile */
    memclr(&env, sizeof(env));
    sceDmaPutEnv(&env);
    if (mode == 1) {
        D_CTRL = D_CTRL | 1;
    }
    return old;
}
