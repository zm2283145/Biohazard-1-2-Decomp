// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libdma > func_0019AAD0_f2.c */
/* Sony's DMA library (libdma): sceDmaRecvN.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/ntgui2eu/sdk/libusbkb/func_0019AAD0.c. */

typedef struct {
    volatile int chcr;
    int p0[3];
    volatile unsigned int madr;
    int p1[3];
    volatile unsigned int qwc;
    int p2[3];
    volatile unsigned int tadr;
} DmaChan;

void WaitDma(DmaChan *d);
unsigned int CheckAddress(void *addr);

/* Waits for the channel, then starts a plain transfer of qwc quadwords to addr: chcr gets its mode and direction
   bits cleared and its start bit (0x100) set. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/func_0019AAD0.c func_0019AAD0
void sceDmaRecvN(DmaChan *d, void *addr, int qwc) {
    unsigned int madr = CheckAddress(addr);
    int chcr;

    WaitDma(d);
    if (d->madr != 0xFFFFFFFF) {
        d->madr = madr;
    }
    chcr = d->chcr;
    d->qwc = qwc;
    chcr &= ~0xC;
    chcr &= ~1;
    chcr |= 0x100;
    d->chcr = chcr;
}
