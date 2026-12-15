// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libgraph > sceGsResetGraph_f2.c */
/* Sony's graphics library (libgraph): resetting the graphics chip.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/sony/libgraph/sceGsResetGraph.c. */
#define gp D_001F0270
#include "sdk/libgraph_2.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#define GS_CSR (*(volatile unsigned long long *)0x12001000)
#define GS_CSR_RESET 0x200
#define GS_CSR_FLUSH 0x100
#define INTC_VBLANK_START 2

extern GsGParam gp;

int GsPutIMR(unsigned long long imr);
void SetGsCrt(short interlace, short omode, short ffmode);

/* Mode 0 resets the GS and sets the screen mode; mode 1 only flushes the GS's drawing; mode 5 sets the screen mode
   without a reset. The mode is kept for the library's other calls. */
// src: DW4 src/sony/libgraph/sceGsResetGraph.c sceGsResetGraph
void sceGsResetGraph(short mode, short inter, short omode, short ffmode) {
    GsGParam *g;

    switch (mode) {
    case 0:
        g = sceGsGetGParam();
        GS_CSR = GS_CSR_RESET;
        g->inter = inter;
        g->omode = omode;
        g->version = (GS_CSR >> 16) & 0xff;
        GsPutIMR(0xff00);
        g->ffmode = ffmode ? 1 : 0;
        if (g->vsync_set) {
            DisableIntc(INTC_VBLANK_START);
            RemoveIntcHandler(INTC_VBLANK_START, g->vsync_id);
            g->vsync_set = 0;
            g->vsync_id = 0;
        }
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
    case 1:
        GS_CSR = GS_CSR_FLUSH;
        break;
    case 5:
        g = sceGsGetGParam();
        g->ffmode = ffmode ? 1 : 0;
        g->inter = inter;
        g->omode = omode;
        g->version = (GS_CSR >> 16) & 0xff;
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
    }
}

/* The library's record of the screen mode. */
// src: DW4 src/sony/libgraph/sceGsResetGraph.c sceGsGetGParam
GsGParam *sceGsGetGParam(void) {
    return &gp;
}
